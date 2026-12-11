/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdtb.cpp
// Purpose:     DTB writer for wxRTC
// Author:      Julian Smart
// Modified by:
// Created:     2015-09-12
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "wx/arrimpl.cpp"
#include "wx/tokenzr.h"
#include "wx/hashmap.h"
#include "wx/textfile.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextdtb.h"
#include "fileutils/fileutils.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/sstream.h"
#include "imageutils/imageblock.h"
#include "imageutils/imageutils.h"
#include "datautils/datautils.h"
#include "uiutils/progressnotifier.h"
#include "wx/fontenum.h"
#include "tts/tts.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#include "language/encodings.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtexthtmlobject.h"
#endif

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtexthtml_properties.h"
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawing.h"
#endif

#include "tts/tts_lexicon.h"

IMPLEMENT_DYNAMIC_CLASS(wxRichTextDTBHandler, wxRichTextHTMLAdvHandler)

wxRichTextDTBHandler::wxRichTextDTBHandler(const wxString& name, const wxString& ext, int type)
    : wxRichTextHTMLAdvHandler(name, ext, type)
{
    Init();
}

wxRichTextDTBHandler::~wxRichTextDTBHandler()
{
}

void wxRichTextDTBHandler::Init()
{
    SetDTBVersion(300);

    m_textToSpeech = NULL;
    m_lexicons = NULL;
    m_replacePronuncicationsInline = false;
    m_ignoreText = 0;

    m_frontMatterStartId = -1;
    m_frontMatterEndId = -1;

    m_rearMatterStartId = -1;
    m_rearMatterEndId = -1;

    m_bodyStartId = -1;
    m_bodyEndId = -1;

    // Set these as enhancements so we can save/load/set all relevant details at once
    GetTextEnhancementProperties().SetProperty(wxSSML_PARAGRAPH_PAUSE_DURATION, (long) 500);
    GetTextEnhancementProperties().SetProperty(wxSSML_EMULATION_OPTIONS, wxT("(all)"));
}

int wxRichTextDTBHandler::GetPauseAfterParagraph() const
{
    if (GetTextEnhancementProperties().HasProperty(wxSSML_PARAGRAPH_PAUSE_DURATION))
        return (int) GetTextEnhancementProperties().GetPropertyLong(wxSSML_PARAGRAPH_PAUSE_DURATION);
    else
        return 500;
}

void wxRichTextDTBHandler::Reset()
{
    //// *** For loading ***
    
    wxRichTextHTMLAdvHandler::Reset();
}

/// Can we handle this filename (if using files)? By default, checks the extension.
bool wxRichTextDTBHandler::CanHandle(const wxString& filename) const
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    return (ext.Lower() == wxT("dtb") || ext.Lower() == wxT("dtbook"));
}

// Is this speech property in the stack?
bool wxRichTextDTBHandler::IsPropertyActive(int speechProperty) const
{
    size_t i;
    for (i = 0; i < m_speechPropertiesStack.GetCount(); i++)
    {
        if ((m_speechPropertiesStack[i].GetFlags() & speechProperty) != 0)
            return true;
    }
    return false;
}

void wxRichTextDTBHandler::BeginIgnoreText()
{
    if (m_ignoreText == 0)
        m_savedText = wxEmptyString;

    m_ignoreText ++;
}

/*
 * We need to output only _changes_ in character formatting.
 */

bool wxRichTextDTBHandler::DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream)
{
    // Prepare lexicons
    if (GetReplacePronuncicationsInline() && GetLexicons())
    {
        size_t i;
        for (i = 0; i < GetLexicons()->GetCount(); i++)
        {
            (*GetLexicons())[i]->CompileHashMap();
        }
    }
   
#if wxUSE_UNICODE
    wxCSConv* customEncoding = NULL;
    wxMBConv* conv = NULL;
    if (!GetEncoding().IsEmpty())
    {
        customEncoding = new wxCSConv(GetEncoding());
        if (!customEncoding->IsOk())
        {
            delete customEncoding;
            customEncoding = NULL;
        }
    }
    if (customEncoding)
        conv = customEncoding;
    else
        conv = & wxConvUTF8;
#endif

#if wxUSE_UNICODE
    wxTextOutputStream str(stream, m_eolMode, *conv);
#else
    wxTextOutputStream str(stream, m_eolMode);
#endif

    bool success = SaveTextStream(buffer, str);

#if wxUSE_UNICODE
    if (customEncoding)
        delete customEncoding;
#endif

    return success;
}

// Save to a text stream
bool wxRichTextDTBHandler::SaveTextStream(wxRichTextBuffer *buffer, wxTextOutputStream& str)
{   
    m_buffer = buffer;

    Reset();

    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
        str << GenerateHeader();

    OutputBuffer(buffer, str);
    
    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
        str << GenerateFooter();

    m_buffer = NULL;

    return true;
}

// Generates an SSML header
wxString wxRichTextDTBHandler::GenerateHeader() const
{
    wxString text;
    wxString styleSheet;
    wxString lang = GetLanguage();
    text << wxT("<?xml version='1.0' encoding='utf-8'?><!DOCTYPE dtbook PUBLIC \"-//NISO//DTD dtbook 2005-3//EN\" \"http://www.daisy.org/z3986/2005/dtbook-2005-3.dtd\"");
#if 0
    // Not sure if this is necessary
    text << wxT("\n[\n");
    text << wxT("   <!ENTITY % MATHML.prefixed \"INCLUDE\" >\n");
    text << wxT("   <!ATTLIST w\n");
    text << wxT("       gh:voiceS   CDATA        #IMPLIED\n");
    text << wxT("       gh:voiceR   CDATA        #IMPLIED\n");
    text << wxT("       gh:pronR   CDATA        #IMPLIED\n");
    text << wxT("     >\n");
    text << wxT("   <!ATTLIST w\n");
    text << wxT("       gh:pronS   CDATA        #IMPLIED\n");
    text << wxT("     >\n");
    text << wxT("   <!ATTLIST dtbook\n");
    text << wxT("       xmlns:gh   CDATA        #IMPLIED\n");
    text << wxT("     >\n");
    text << wxT("   <!ATTLIST list\n");
    text << wxT("       style   CDATA        #IMPLIED\n");
    text << wxT("     >\n");
    text << wxT("      <!ATTLIST td\n");
    text << wxT("       style   CDATA        #IMPLIED\n");
    text << wxT("     >\n");
    text << wxT("]");
#endif        
    text << wxT(">\n");

    // Daisy 3.0 doesn't seem to need style sheets.
#if 0
    size_t i;
    for (i = 0; i < GetStyleSheetNames().GetCount(); i++)
    {
        wxString styleSheet(GetStyleSheetNames()[i]);
        text << wxT("<?xml-stylesheet href=\"") << styleSheet << wxT("\" type=\"text/css\"?>\n");
    }
#endif

    text << wxT("<dtbook xmlns=\"http://www.daisy.org/z3986/2005/dtbook/\" version=\"2005-3\" xml:lang=\"") << lang << wxT("\">\n");

    wxString author = GetBookMetadata().GetAuthor();
    DataUtilities::ConvertTextToHTML(author);
    
    wxString title = GetBookMetadata().GetTitle();
    DataUtilities::ConvertTextToHTML(title);

    wxString id = GetBookMetadata().GetId();
    DataUtilities::ConvertTextToHTML(id);

    wxString date = GetBookMetadata().GetDate();
    DataUtilities::ConvertTextToHTML(date);

    wxString subject = GetBookMetadata().GetSubject();
    DataUtilities::ConvertTextToHTML(subject);

    wxString publisher = GetBookMetadata().GetPublisher();
    DataUtilities::ConvertTextToHTML(publisher);

    text << wxT("<head>\n");
    // TODO
    // This seems to be essential for AMIS to work:
    // <meta content="the title" name="dc:Title" />

    if (!title.IsEmpty())
        text << wxT("<meta content=\"") << title << wxT("\" name=\"dc:Title\"/>\n");
    if (!author.IsEmpty())
        text << wxT("<meta content=\"") << author << wxT("\" name=\"dc:Creator\"/>\n");
    if (!subject.IsEmpty())
        text << wxT("<meta content=\"") << subject << wxT("\" name=\"dc:Subject\"/>\n");
    if (!publisher.IsEmpty())
        text << wxT("<meta content=\"") << publisher << wxT("\" name=\"dc:Publisher\"/>\n");
    if (!date.IsEmpty())
        text << wxT("<meta content=\"") << date << wxT("\" name=\"dc:Date\"/>\n");
    if (!id.IsEmpty())
    {
        text << wxT("<meta content=\"") << id << wxT("\" name=\"dc:Identifier\"/>\n");
        text << wxT("<meta content=\"") << id << wxT("\" name=\"dtb:uid\"/>\n");
    }

    if (!lang.IsEmpty())
        text << wxT("<meta content=\"") << lang << wxT("\" name=\"dc:Language\"/>\n");

    text << wxT("</head>\n");
    text << wxT("<book showin=\"blp\">\n");

/*
xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\n
xsi:schemaLocation=\"http://www.w3.org/2001/10/synthesis http://www.w3.org/TR/speech-synthesis11/synthesis.xsd\"\n
*/
#if 0
    // ??
    size_t i;
    for (i = 0; i < m_lexiconFiles.GetCount(); i++)
    {
        wxString f(m_lexiconFiles[i]);
        if (wxIsAbsolutePath(f))
            f = wxFileNameFromPath(f);
        f.Replace(wxT("\\"), wxT("/"));
        text << wxT("<lexicon uri=\"") << f << wxT("\" type=\"application/pls+xml\"/>\n");
    }
#endif

    return text;
}

// Generates an SSML footer
wxString wxRichTextDTBHandler::GenerateFooter() const
{
    wxString text;
    text << wxT("</book>\n");
    text << wxT("</dtbook>\n");

    return text;
}

// Output the buffer
bool wxRichTextDTBHandler::OutputBuffer(wxRichTextBuffer* buffer, /* wxOutputStream& stream, */ wxTextOutputStream& str)
{
    m_buffer = buffer;

    FindSectionBoundaries(buffer);

#ifdef wxHAVE_RICHTEXT2
    wxRichTextDrawingContext context(buffer);
    context.EnableVirtualAttributes(false);
    buffer->Defragment(context);
#else
    buffer->Defragment();
#endif
    buffer->UpdateRanges();

    // First, check for bookmark ids so we don't generate duplicate image ids
    wxRichTextIterator it(buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetAttributes().HasURL())
        {
            wxString actualURL = wxRichTextSpecialObject::GetActualURL(obj);
            wxRichTextURLParser urlParser(actualURL);
            if (urlParser.HasBookmark())
            {
                wxString bookmark = urlParser.GetBookmark();
                MakeBookmarkValid(bookmark);
                m_usedIds.Add(bookmark);
            }
        }
        else if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObj(obj);
            wxString url = specialObj.GetProperty(wxT("URL"));
            wxRichTextURLParser urlParser(url);
            if (urlParser.HasBookmark())
            {
                wxString bookmark = urlParser.GetBookmark();
                MakeBookmarkValid(bookmark);
                m_usedIds.Add(bookmark);
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Also mark those box definitions that are used by images or media objects,
        // so we can generate code appropriately
        if (obj->IsKindOf(CLASSINFO(wxRichTextImage)) ||
            obj->IsKindOf(CLASSINFO(wxRichTextImageField)) ||
            wxRichTextSpecialObject::IsSpecialObject(obj, wxT("media-object")))
        {
            wxRichTextAttr attr(RichTextUtilities::GetBoxAttributes(obj));
            if (attr.GetTextBoxAttr().HasBoxStyleName())
            {
                wxRichTextBoxStyleDefinition* boxStyle = buffer->GetStyleSheet()->FindBoxStyle(attr.GetTextBoxAttr().GetBoxStyleName());
                if (boxStyle)
                {
                    long imageCount = 0;
                    if (boxStyle->GetProperties().HasProperty(wxT("ImageUseCount")))
                        imageCount = boxStyle->GetProperties().GetPropertyLong(wxT("ImageUseCount"));
                    imageCount ++;
                    boxStyle->GetProperties().SetProperty(wxT("ImageUseCount"), imageCount);
                }
            }
        }
#endif

        it.NextObject();
    }

    int paragraphCount = 1;

    return OutputContainer(buffer, * buffer, /* stream, */ str, paragraphCount);
}
    
/// Write an object
bool wxRichTextDTBHandler::OutputObject(int phaseNo, wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                   wxTextOutputStream& str, int& paragraphCount, wxList& processedObjects, wxRichTextHTMLContainerData& containerData, int level)
{
    // TODO: in phase one and three, possibly output objects such as tags.
    //if (phaseNo == 1 || phaseNo == 3)
    //    return true;

    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
    wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
    wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
    bool ignoreThisObject = false;
    bool processedObject = false;
    if (obj && !processedObjects.Find(obj))
    {
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
        if (!textObj &&
#ifdef wxHAVE_RICHTEXT2
            !image &&
#endif
            wxRichTextSpecialObject::IsSpecialObject(obj) &&
            obj->GetRange().GetLength() > 0)
        {
            // Process special object
            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(obj);
                if (specialObject.IsValid() && specialObject.GetName() != wxT("image-properties"))
                {
                    if (specialObject.FindAndApplyTemplate(GetSpecialObjectTemplates()) && specialObject.GetTemplate())
                    {
                        int parseBehaviour = specialObject.GetTemplate()->GetParseBehaviour(specialObject, obj, wxRichTextSpecialObjectTemplate::Format_HTML);
                        long codeFlags = GetCodeGenerationFlags();
                        wxUnusedVar(codeFlags);

                        // See what phase the object specifies. If none, assume phase 2 only
                        bool ok = false;
                        if (phaseNo == 1)
                            ok = (parseBehaviour & (wxRichTextSpecialObjectTemplate::Parse_PhaseOneOnly)) != 0;
                        else if (phaseNo == 3)
                            ok = (parseBehaviour & (wxRichTextSpecialObjectTemplate::Parse_PhaseThreeOnly)) != 0;
                        else if ((parseBehaviour & (wxRichTextSpecialObjectTemplate::Parse_PhaseOneOnly|wxRichTextSpecialObjectTemplate::Parse_PhaseThreeOnly)) == 0)
                            ok = true;

                        bool inSpan = false;

                        if (ok && (phaseNo == 2) && !obj->GetAttributes().IsDefault() && para && specialObject.GetTemplate()->CanApplyOwnAttributes(obj))
                        {
                            wxTextAttrEx currentCharStyle = buffer->GetAttributes();
                            wxTextAttrEx paraStyle(para->GetCombinedAttributes());
                            // Note that this is the combined style
                            wxTextAttrEx charStyle(para->GetCombinedAttributes(obj->GetAttributes()));

                            // TODO: don't output character formatting in SSML, but consider emphasis etc.
                            BeginCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);
                        }

                        // TODO for DTB
#if 0
                        if (ok && specialObject.GetTemplate()->CanGenerateSSML(specialObject, obj))
                        {
                            // Parse_ProvideBuffer not currently used in HTML, but is for ODT generation.
                            // You can use it if the special object creates a sub-container of content
                            // to be output at this point.
                            if (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_ProvideBuffer)
                            {
                                wxRichTextBuffer localBuffer;
                                str << specialObject.GetTemplate()->GenerateSSMLStart(specialObject, obj, codeFlags, & localBuffer, this);

                                if (localBuffer.GetChildCount() > 0)
                                {
                                    if (!localBuffer.GetStyleSheet())
                                        localBuffer.SetStyleSheet(m_buffer->GetStyleSheet());

                                    OutputContainer(buffer, localBuffer, /* stream, */ str, paragraphCount, level+1);

                                    localBuffer.SetStyleSheet(NULL);
                                }
                            }
                            else
                                str << specialObject.GetTemplate()->GenerateSSMLStart(specialObject, obj, codeFlags, buffer, this);

                            // Now generate the closing code
                            str << specialObject.GetTemplate()->GenerateSSMLEnd(specialObject, obj, codeFlags);

                            processedObject = true;
                        }
#endif

                        if (ok && (phaseNo == 2) && !obj->GetAttributes().IsDefault() && para && specialObject.GetTemplate()->CanApplyOwnAttributes(obj))
                        {
                            wxTextAttrEx currentCharStyle = buffer->GetAttributes();
                            wxTextAttrEx paraStyle(para->GetCombinedAttributes());
                            // Note that this is the combined style
                            wxTextAttrEx charStyle(para->GetCombinedAttributes(obj->GetAttributes()));

                            // TODO: don't output character formatting in SSML, but consider emphasis etc.
                            EndCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);
                        }

                        if (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_IgnoreObject)
                        {
                            ignoreThisObject = true;
                        }
                    }
                }
            }
        }
#endif
        // Only output the remaining non-special objects in phase 2
        if (!ignoreThisObject && !processedObject && phaseNo == 2)
        {
            wxTextAttrEx currentCharStyle = buffer->GetAttributes();
            wxTextAttrEx paraStyle(para->GetCombinedAttributes());

            // Note that this is the combined style
            wxTextAttrEx charStyle(para->GetCombinedAttributes(obj->GetAttributes()));

            if (textObj)
            {
                wxString text = textObj->GetText();
                if (!text.IsEmpty() || textObj->GetAttributes().HasURL())
                {
                    ProcessText(text, obj, charStyle, currentCharStyle, paraStyle, str);
                }
                processedObject = true;
            }
            else if (image)
            {
                if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_USE_IMAGE_ALT_TEXT) &&
                    m_textEnhancementProperties.GetPropertyBool(wxSSML_ENH_USE_IMAGE_ALT_TEXT))
                {
                    wxString altText = image->GetProperties().GetPropertyString(wxT("Alt"));
                    if (!altText.IsEmpty())
                    {
                        ProcessText(NULL, altText);
                        str << wxT(" ") << altText << wxT(" ");
                    }
                }
#if 0
                // Don't need character formatting for an image - we would repeat styles and attributes.
                //BeginCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str);
                wxString url = wxRichTextSpecialObject::GetActualURL(obj);
                if (!url.IsEmpty())
                {
                    containerData.m_objectHasLink = true;
                    BeginURL(obj, url, str, true /* remove underline */);
                }

                bool imageSuccess = WriteImage( image, str /* stream */, containerData);

                if (!url.IsEmpty())
                {
                    EndURL(obj, url, str);
                    containerData.m_objectHasLink = false;
                }

                //EndCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str);
#endif
                processedObject = true;

                //if (!imageSuccess)
                //    return false;
            }
#ifdef wxHAVE_RICHTEXT2
            else
            {
                wxRichTextBox* box = wxDynamicCast(obj, wxRichTextBox);
                wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
                if (table)
                {
                    OutputTable(buffer, * table, str, paragraphCount);
                    processedObject = true;
                }
                else if (box)
                {
                    OutputBox(buffer, * box, str, paragraphCount);
                    processedObject = true;
                }
            }
#endif
        }

        if (!processedObjects.Find(obj) && processedObject)
            processedObjects.Append(obj);
    }

    return true;
}

// Begin paragraph formatting
void wxRichTextDTBHandler::BeginParagraphFormatting(wxRichTextObject* obj, wxString& divOrP, const wxString& containerId, wxRichTextParagraph* para, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& str,
    wxAutomaticStylesHelper& helper, bool& endExtraDiv, wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    wxRichTextHTMLAdvHandler::BeginParagraphFormatting(obj, divOrP, containerId, para, currentStyle, thisStyle, 
        str, helper, endExtraDiv, paraData, containerData);
}

// End paragraph formatting
void wxRichTextDTBHandler::EndParagraphFormatting(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    wxRichTextHTMLAdvHandler::EndParagraphFormatting(obj, divOrP, currentStyle, thisStyle, stream,
        paraData, containerData);
}

/// Called before paragraph is emitted
void wxRichTextDTBHandler::BeforeParagraph(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    if (obj->GetProperties().HasProperty(wxT("START_SECTION_ID")))
    {
        long id = obj->GetProperties().GetPropertyLong(wxT("START_SECTION_ID"));
        if (id == m_frontMatterStartId)
        {
            stream << wxT("<frontmatter>\n");

            wxString title = GetBookMetadata().GetTitle();
            DataUtilities::ConvertTextToHTML(title);

            wxString author = GetBookMetadata().GetAuthor();
            DataUtilities::ConvertTextToHTML(author);

            if (!title.IsEmpty())
                stream << wxT("<doctitle>") << title << wxT("</doctitle>\n");

            if (!author.IsEmpty())
                stream << wxT("<docauthor>") << author << wxT("</docauthor>\n");
        }
        else if (id == m_bodyStartId)
            stream << wxT("<bodymatter>\n");
        else if (id == m_rearMatterStartId)
            stream << wxT("<rearmatter>\n");
    }
}

/// Called after paragraph is emitted
void wxRichTextDTBHandler::AfterParagraph(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    if (obj->GetProperties().HasProperty(wxT("END_SECTION_ID")))
    {
        long id = obj->GetProperties().GetPropertyLong(wxT("END_SECTION_ID"));
        if (id == m_frontMatterEndId)
            stream << wxT("</frontmatter>\n");
        else if (id == m_bodyEndId)
            stream << wxT("</bodymatter>\n");
        else if (id == m_rearMatterEndId)
            stream << wxT("</rearmatter>\n");
    }
}

// Find section boundaries
void wxRichTextDTBHandler::FindSectionBoundaries(wxRichTextBuffer* buffer)
{
    m_frontMatterStartId = -1;
    m_frontMatterEndId = -1;
    m_bodyStartId = -1;
    m_bodyEndId = -1;

    wxRichTextParagraph* firstPara = RichTextUtilities::GetFirstParagraph(* buffer);
    wxRichTextParagraph* lastPara = RichTextUtilities::GetLastParagraph(* buffer);

    if (!firstPara || !lastPara)
        return;

    // Store array of section ids so we can find the one after the last front matter
    wxArrayInt sectionIds;

    wxRichTextIterator it(buffer, wxRichTextIterator::NORECURSE);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* p = it.GetCurrentParagraph();
        wxRichTextParagraph* previousPara = wxDynamicCast(RichTextUtilities::GetPreviousSibling(p), wxRichTextParagraph);

        if (p->GetProperties().HasProperty(wxT("START_SECTION_GUIDE_TYPE")))
        {
            long sectionId = -1;
            if (p->GetProperties().HasProperty(wxT("START_SECTION_ID")))
            {
                sectionId = p->GetProperties().GetPropertyLong(wxT("START_SECTION_ID"));
                sectionIds.Add(sectionId);
            }

            wxArrayString guideTypes = DataUtilities::StringToArray(p->GetProperties().GetPropertyString(wxT("START_SECTION_GUIDE_TYPE")), wxT(" ,"));
            wxString epubType;
            if (p->GetProperties().HasProperty(wxT("Epub type")))
            {
                epubType = p->GetProperties().GetPropertyString(wxT("Epub type"));
            }
            if (!epubType.IsEmpty())
                guideTypes.Add(epubType);

            wxArrayString tags = DataUtilities::StringToArray(p->GetProperties().GetPropertyString(wxT("START_SECTION_TAGS")), wxT(","));
            if (
                 (tags.Index(wxT("rearmatter")) == wxNOT_FOUND && m_rearMatterStartId == -1 && m_bodyStartId == -1 &&
                    (guideTypes.Index(wxT("toc")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("print_toc")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("acknowledgements")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("copyright-page")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("cover")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("dedication")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("foreword")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("preface")) != wxNOT_FOUND ||
                     guideTypes.Index(wxT("title-page")) != wxNOT_FOUND)) ||
                tags.Index(wxT("frontmatter")) != wxNOT_FOUND
                )
            {
                if (sectionId != -1)
                {
                    m_frontMatterStartId = sectionIds[0];
                    m_frontMatterEndId = sectionId;
                }
            }
            else if (m_rearMatterStartId == -1 && m_bodyStartId == -1 &&
                     (guideTypes.Index(wxT("text")) != wxNOT_FOUND ||
                      tags.Index(wxT("bodytext")) != wxNOT_FOUND))
            {
                // If we have sections before the first chapter, mark as front matter.
                if (firstPara != p && previousPara)
                {
                    if (firstPara->GetProperties().HasProperty(wxT("START_SECTION_ID")) && previousPara->GetProperties().HasProperty(wxT("END_SECTION_ID")))
                    {
                        m_frontMatterStartId = firstPara->GetProperties().GetPropertyLong(wxT("START_SECTION_ID"));
                        m_frontMatterEndId = previousPara->GetProperties().GetPropertyLong(wxT("END_SECTION_ID"));
                    }
                }

                if (p->GetProperties().HasProperty(wxT("START_SECTION_ID")) && lastPara->GetProperties().HasProperty(wxT("END_SECTION_ID")))
                {
                    m_bodyStartId = p->GetProperties().GetPropertyLong(wxT("START_SECTION_ID"));
                    //m_bodyEndId = lastPara->GetProperties().GetPropertyLong(wxT("END_SECTION_ID"));
                }
            }
            else if (m_rearMatterStartId == -1 && tags.Index(wxT("frontmatter")) == wxNOT_FOUND &&
                       (guideTypes.Index(wxT("bibliography")) != wxNOT_FOUND ||
                        guideTypes.Index(wxT("glossary")) != wxNOT_FOUND ||
                        guideTypes.Index(wxT("appendix")) != wxNOT_FOUND ||
                        tags.Index(wxT("rearmatter")) != wxNOT_FOUND))
            {
                m_rearMatterStartId = sectionId;
            }
        }

        it.NextParagraph();
    }

    if (m_rearMatterStartId != -1 && m_rearMatterEndId == -1)
    {
        if (sectionIds.GetCount() > 0)
            m_rearMatterEndId = sectionIds[sectionIds.GetCount()-1];
    }
    
    // Use the last front matter we recognised to determine the front matter start and end
    if (m_frontMatterStartId != -1 && m_frontMatterEndId != -1 && m_bodyStartId == -1 && m_bodyEndId == -1)
    {
        int idx = sectionIds.Index(m_frontMatterEndId);
        if ((idx != -1) && (idx < (int) (sectionIds.GetCount()-1)))
        {
            // We can now determine the body start and end, if we don't yet have it
            m_bodyStartId = sectionIds[idx+1];

            if (m_rearMatterStartId != -1)
            {
                int idx2 = sectionIds.Index(m_rearMatterStartId);
                if (idx2 != -1 && idx2 > 0)
                    m_bodyEndId = sectionIds[idx2-1];
            }
            if (m_bodyEndId == -1)
                m_bodyEndId = sectionIds[sectionIds.GetCount()-1];
        }
    }

    // We have a body start id, but no body end id - find the start
    if (m_bodyStartId != -1 && m_bodyEndId == -1)
    {
        if (m_rearMatterStartId != -1)
        {
            int idx = sectionIds.Index(m_rearMatterStartId);
            if (idx > 0)
                m_bodyEndId = sectionIds[idx-1];
        }
        if (m_bodyEndId == -1 && sectionIds.GetCount() > 0)
            m_bodyEndId = sectionIds[sectionIds.GetCount()-1];
    }

    // Fallback: assume whole buffer is body text, but take into account any front or rear matter sections found
    if (m_bodyStartId == -1 || m_bodyEndId == -1)
    {
        if (m_bodyStartId == -1)
        {
            if (m_frontMatterEndId != -1)
            {
                int idx = sectionIds.Index(m_frontMatterEndId);
                if (idx != -1 && idx < (int)(sectionIds.GetCount()-1))
                    m_bodyStartId = sectionIds[idx+1];
            }
            else if (sectionIds.GetCount() > 0)
                m_bodyStartId = sectionIds[0];
        }

        if (m_bodyEndId == -1)
        {
            if (m_rearMatterStartId != -1)
            {
                int idx = sectionIds.Index(m_rearMatterStartId);
                if (idx > 0)
                    m_bodyEndId = sectionIds[idx-1];
            }
            else if (sectionIds.GetCount() > 0)
                m_bodyEndId = sectionIds[sectionIds.GetCount()-1];
        }

        // Ensure they're both -1 if one is.
        if (m_bodyStartId == -1 || m_bodyEndId == -1)
        {
            m_bodyStartId = -1;
            m_bodyEndId = -1;
        }
    }
}

void wxRichTextDTBHandler::ProcessText(wxString& text, wxRichTextObject* obj, wxTextAttrEx& charStyle,
                                          wxTextAttrEx& currentCharStyle, wxTextAttrEx& paraStyle, wxTextOutputStream& str)
{
    if (charStyle.HasCharacterStyleName() && DataUtilities::MatchesWild(m_verbatimHTMLCharacterStyle, charStyle.GetCharacterStyleName()))
    {
        str << text;
    }
    else
    {
        bool inSpan = false;
        // TODO: don't output character formatting in SSML, but consider emphasis etc.
        BeginCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);

        wxString url = wxRichTextSpecialObject::GetActualURL(obj);    
        if (!url.IsEmpty())
            BeginURL(obj, url, str);
        
        if (charStyle.HasTextEffects() &&
            ((charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_CAPITALS) ||
             ((charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS) && GetEmulateSmallCaps())))
        {
            text.MakeUpper();
        }
        
        ProcessText(obj, text);
        
        str << text;
        
        if (!url.IsEmpty())
            EndURL(obj, url, str);

        // TODO: don't output character formatting in SSML, but consider emphasis etc.
        EndCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);
    }
}

#if 0
static bool wxIswhitespace(wxChar ch)
{
    return (ch == wxT('\n') || ch == wxT(' ') || ch == wxT('\t') || ch == (wxChar) 160 ||
        ch == (wxChar) 8201 || ch == (wxChar) 8198 || ch == (wxChar) 8239);
}
#endif

#define wxRichTextAddReplacement(a, b) { targets.Add((int) a); replacements.Add(b); }

// Convert to HTML-friendly format
void wxRichTextDTBHandler::ProcessText(wxRichTextObject* obj, wxString& text)
{
    // Do at least this processing before saving/ignoring text
    wxString toReplace = wxRichTextLineBreakChar;
    text.Replace(toReplace, wxT(" "));

    if (GetIgnoreText() > 0)
    {
        m_savedText << text;
        text = wxEmptyString;
        return;
    }

    if (GetSoftHyphenationTable())
        wxRichTextBufferManipulation::DoSoftHyphenation(text, GetSoftHyphenationTable());

    if (GetAbbreviationTable())
        wxRichTextBufferManipulation::DoAbbreviations(text, GetAbbreviationTable());
 
#if 0
    size_t i,j;

    // Lexical substitutions
    // Note: this assumes that word boundaries haven't been disrupted by tags or formatting.
    // Checks if within a pronounce tag, don't do substitution then.
    if (GetReplacePronuncicationsInline() && GetLexicons() && GetLexicons()->GetCount() > 0 &&
        !IsPropertyActive(wxRichTextSpeechProperties::Phonemes))
    {
        wxStringMatch alphabetMatch(GetValidAlphabets(), wxT(","), true /* ignore spaces */);
        wxArrayString tokens;
        wxArrayInt types;
        wxTTSLexicon::Tokenize(text, tokens, types);
        bool didSubstitutions = false;
        for (i = 0; i < tokens.GetCount(); i++)
        {
            if (types[i] == 1)
            {
                const wxString& token(tokens[i]);
                bool usedLexicon = false;
                for (j = 0; j < GetLexicons()->GetCount(); j++)
                {
                    wxTTSLexicon* lexicon = (*GetLexicons())[j];
                    int idx = lexicon->GetHash(token.Lower());
                    if (idx != wxNOT_FOUND)
                    {
                        // Look at alias first.
                        const wxTTSLexiconEntry& entry(lexicon->GetEntries()[idx]);
                        if (entry.GetAliases().GetCount() > 0)
                        {
                            tokens[i] = entry.GetAliases()[0].GetValue();
                            if (IsXML())
                                DataUtilities::ConvertTextToHTML(tokens[i]);
                            didSubstitutions = true;
                            usedLexicon = true;
                        }
                        else if (!GetValidAlphabets().IsEmpty() &&
                                 (GetSpeechFormat() == Format_SSML ||
                                  GetSpeechFormat() == Format_SAPI ||
                                  GetSpeechFormat() == Format_AppleSpeech
                                  ))
                        {
                            size_t p;
                            for (p = 0; entry.GetPhonemes().GetCount(); p++)
                            {
                                const wxTTSLexiconEntryPhoneme& phoneme(entry.GetPhonemes()[p]);
                                size_t a;
                                for (a = 0; a < phoneme.GetPhonemeAlternatives().GetCount(); a++)
                                {
                                    // TODO: try to convert to supported phonemes if alphabet not supported. Hard!
                                    const wxTTSLexiconEntryData& data(phoneme.GetPhonemeAlternatives()[a]);
                                    wxString alphabet = wxTTSLexicon::GetAttribute(data.GetAttributes(), wxT("alphabet"));
                                    if (!alphabet.IsEmpty() &&
                                        alphabetMatch.Matches(alphabet) &&
                                        MatchesSpeechEngineAlphabets(alphabet, GetTextToSpeech()))
                                    {
                                        if (GetSpeechFormat() == Format_SSML)
                                        {
                                            didSubstitutions = true;
                                            usedLexicon = true;

                                            wxString str;
                                            str << wxT("<phoneme alphabet=\"") << alphabet << wxT("\" ph=\"") << data.GetValue() << wxT("\">");
                                            str << token << wxT("</phoneme>");
                                            tokens[i] = str;
                                        }
                                        else if (GetSpeechFormat() == Format_SAPI)
                                        {
                                            didSubstitutions = true;
                                            usedLexicon = true;

                                            wxString str;
                                            str << wxT("<pron sym=\"") << data.GetValue() << wxT("\">");
                                            str << token << wxT("</pron>");
                                            tokens[i] = str;
                                        }
                                        else if (GetSpeechFormat() == Format_AppleSpeech)
                                        {
                                            didSubstitutions = true;
                                            usedLexicon = true;

                                            wxString str;
                                            str << wxT("[[inpt PHON]] ") << data.GetValue() << wxT(" [[inpt TEXT]]");
                                            tokens[i] = str;
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (IsXML())
                                DataUtilities::ConvertTextToHTML(tokens[i]);
                        }
                    }

                    // Don't loop around further lexicons if we've done it.
                    if (usedLexicon)
                        break;
                }
            }
        }

        // Reconstitute the string
        if (didSubstitutions)
        {
            text.clear();
            for (j = 0; j < tokens.GetCount(); j++)
            {
                text += tokens[j];
            }
        }
    }
    else
#endif

    if (IsXML())
        DataUtilities::ConvertTextToHTML(text);

    if (m_characterSubstitutionsFrom.GetCount() > 0)
    {
        size_t i;
        for (i = 0; i < m_characterSubstitutionsFrom.GetCount(); i++)
        {
            text.Replace(m_characterSubstitutionsFrom[i], m_characterSubstitutionsTo[i]);
        }
    }
}

void wxRichTextDTBHandler::ProcessLexicalSubsitutions(wxRichTextObject* obj, wxString& text)
{
}

#if 0
static void wxRichTextDTBHandlerEatSpace(const wxString& text, int& i)
{
    int len = text.Length();
    while (i < len && !wxIsalnum(text[i]) && text[i] != wxT(' '))
        i ++;
}

static void wxRichTextDTBHandlerEatText(const wxString& text, int& i)
{
    int start = i;
    int len = text.Length();
    while (i < len && (wxIsalnum(text[i]) || text[i] == wxT('-')))
        i ++;
    if (i > start)
        i --;
}
#endif

// Can we use named entities? Not in HTML5/XML... HTML5 does not include a DTD reference in the doctype statement.
bool wxRichTextDTBHandler::CanUseNamedEntities() const
{
    return false;
}
    
// Retrieve relevant speech properties for this object
bool wxRichTextDTBHandler::GetSpeechProperties(wxRichTextObject* obj, wxRichTextSpeechProperties& properties)
{
    wxRichTextProperties props = obj->GetProperties();

    if (m_buffer->GetStyleSheet())
    {
        // Merge with style properties
        if (obj->GetAttributes().HasParagraphStyleName())
            RichTextUtilities::MergeStyleProperties(obj->GetAttributes().GetParagraphStyleName(), CLASSINFO(wxRichTextParagraphStyleDefinition), m_buffer->GetStyleSheet(), props);
        if (obj->GetAttributes().HasCharacterStyleName())
            RichTextUtilities::MergeStyleProperties(obj->GetAttributes().GetCharacterStyleName(), CLASSINFO(wxRichTextCharacterStyleDefinition), m_buffer->GetStyleSheet(), props);
        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
            RichTextUtilities::MergeStyleProperties(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName(), CLASSINFO(wxRichTextBoxStyleDefinition), m_buffer->GetStyleSheet(), props);
        if (obj->GetAttributes().HasListStyleName())
            RichTextUtilities::MergeStyleProperties(obj->GetAttributes().GetListStyleName(), CLASSINFO(wxRichTextListStyleDefinition), m_buffer->GetStyleSheet(), props);
    }

    wxString value = props.GetPropertyString(wxT("Phoneme"));
    if (!value.IsEmpty())
    {
        properties.m_phonemes = value;
        properties.SetFlag(wxRichTextSpeechProperties::Phonemes);
    }

    value = props.GetPropertyString(wxT("Alphabet"));
    if (!value.IsEmpty())
    {
        properties.m_alphabet = value;
        properties.SetFlag(wxRichTextSpeechProperties::Alphabet);
    }

    value = props.GetPropertyString(wxT("Pause"));
    if (!value.IsEmpty())
    {
        properties.m_pause = value;
        properties.SetFlag(wxRichTextSpeechProperties::Pause);
    }

    value = props.GetPropertyString(wxT("Cue"));
    if (!value.IsEmpty())
    {
        properties.m_cue = value;
        properties.SetFlag(wxRichTextSpeechProperties::Cue);
    }

    value = props.GetPropertyString(wxT("Rest"));
    if (!value.IsEmpty())
    {
        properties.m_rest = value;
        properties.SetFlag(wxRichTextSpeechProperties::Rest);
    }

    value = props.GetPropertyString(wxT("Voice family"));
    if (!value.IsEmpty())
    {
        properties.m_voice = value;
        properties.SetFlag(wxRichTextSpeechProperties::Voice);
    }

    value = props.GetPropertyString(wxT("Voice variant"));
    if (!value.IsEmpty())
    {
        properties.m_variant = value;
        properties.SetFlag(wxRichTextSpeechProperties::Variant);
    }

    value = props.GetPropertyString(wxT("Voice emotion"));
    if (!value.IsEmpty())
    {
        properties.m_emotion = value;
        properties.SetFlag(wxRichTextSpeechProperties::Emotion);
    }

    value = props.GetPropertyString(wxT("Vocal gesture"));
    if (!value.IsEmpty())
    {
        properties.m_gesture = value;
        properties.SetFlag(wxRichTextSpeechProperties::Gesture);
    }

    value = props.GetPropertyString(wxT("Voice rate"));
    if (!value.IsEmpty())
    {
        properties.m_speed = value;
        properties.SetFlag(wxRichTextSpeechProperties::Speed);
    }

    value = props.GetPropertyString(wxT("Voice emphasis"));
    if (!value.IsEmpty())
    {
        properties.m_emphasis = value;
        properties.SetFlag(wxRichTextSpeechProperties::Emphasis);
    }

    value = props.GetPropertyString(wxT("Voice volume"));
    if (!value.IsEmpty())
    {
        properties.m_volume = value;
        properties.SetFlag(wxRichTextSpeechProperties::Volume);
    }

    value = props.GetPropertyString(wxT("Voice pitch"));
    if (!value.IsEmpty())
    {
        properties.m_pitch = value;
        properties.SetFlag(wxRichTextSpeechProperties::Pitch);
    }

    value = props.GetPropertyString(wxT("Voice pitch contour"));
    if (!value.IsEmpty())
    {
        properties.m_pitchContour = value;
        properties.SetFlag(wxRichTextSpeechProperties::PitchContour);
    }

    value = props.GetPropertyString(wxT("Speak as"));
    if (!value.IsEmpty())
    {
        properties.m_speakAs = value;
        properties.SetFlag(wxRichTextSpeechProperties::SpeakAs);
    }

    value = props.GetPropertyString(wxT("Say as"));
    if (!value.IsEmpty())
    {
        properties.m_sayAs = value;
        properties.SetFlag(wxRichTextSpeechProperties::SayAs);
    }

    value = props.GetPropertyString(wxT("Say as format"));
    if (!value.IsEmpty())
    {
        properties.m_sayAsFormat = value;
        properties.SetFlag(wxRichTextSpeechProperties::SayAsFormat);
    }

    value = props.GetPropertyString(wxT("Say as detail"));
    if (!value.IsEmpty())
    {
        properties.m_sayAsDetail = value;
        properties.SetFlag(wxRichTextSpeechProperties::SayAsDetail);
    }

    value = props.GetPropertyString(wxT("Language"));
    if (!value.IsEmpty())
    {
        properties.m_language = value;
        properties.SetFlag(wxRichTextSpeechProperties::Language);
    }

    value = props.GetPropertyString(wxT("Alias"));
    if (!value.IsEmpty())
    {
        properties.m_alias = value;
        properties.SetFlag(wxRichTextSpeechProperties::Alias);
    }

    if (props.HasProperty(wxT("Sentence")))
    {
        if (props.GetPropertyBool(wxT("Sentence")))
        {
            properties.m_sentence = true;
            properties.SetFlag(wxRichTextSpeechProperties::Sentence);
        }
    }

    return true;
}

// Generate code for the given speech properties, for start and end parts.
bool wxRichTextDTBHandler::EmitSpeechProperties(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (!speechProperties.IsEmpty())
    {
        if (start)
            m_speechPropertiesStack.Add(speechProperties);

        // TODO

        if (!start && m_speechPropertiesStack.GetCount() > 0)
            m_speechPropertiesStack.RemoveAt(m_speechPropertiesStack.GetCount()-1);
    }

    return true;
}

// Emit bookmark
bool wxRichTextDTBHandler::EmitBookmark(const wxString& id1, wxString& str, bool start)
{
    wxString id(id1);
    MakeBookmarkValid(id);

    if (start)
        str << wxT("<mark name=\"") << id << wxT("\">");
    else
        str << wxT("</mark>");
    return true;
}

#if 0
// A handler called by richtexthtml_properties.cpp when processing tag such as span, div, etc.
wxString wxRichTextDTBHandler::GenerateSSMLTagStart(const wxRichTextHTMLElementTemplate* templ, wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer)
{
    wxString html;

    wxString tag = richObj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    //if (!descr)
    //    return html;

    wxRichTextField* tagToUse = wxDynamicCast(richObj, wxRichTextField);

    // If we have the end tag, we need to get the speech properties from the corresponding start tag.
    if (richObj->GetProperties().GetPropertyString(wxT("StartTag")) != wxT("yes"))
        tagToUse = wxRichTextHTMLElementTemplate::FindStartTagById(tagToUse);

    if (!tagToUse)
        return html;

    wxRichTextSpeechProperties speechProperties;
    GetSpeechProperties(tagToUse, speechProperties);

#ifdef wxHAVE_RICHTEXT2
    if (!RichTextUtilities::GetId(richObj).IsEmpty())
    {
        EmitBookmark(RichTextUtilities::GetId(richObj), html, true);
        EmitBookmark(RichTextUtilities::GetId(richObj), html, false);
    }
#endif

    if (!speechProperties.IsEmpty())
    {
        if (richObj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
        {
            EmitSpeechProperties(speechProperties, true, html, richObj);
            if (descr && !descr->GetNeedsEndTag())
            {
                EmitSpeechProperties(speechProperties, false, html, richObj);
            }
        }
        else
        {
            if (!descr || descr->GetNeedsEndTag())
                EmitSpeechProperties(speechProperties, false, html, richObj);
        }
    }

    return html;
}
#endif

#endif
    // wxHAVE_RICHTEXT2
