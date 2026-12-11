/////////////////////////////////////////////////////////////////////////////
// Name:        richtextssml.cpp
// Purpose:     SSML writer for wxRTC
// Author:      Julian Smart
// Modified by:
// Created:     2015-07-20
// RCS-ID:      $Id$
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

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextssml.h"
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

// If this is 1, add an id to the container instead of using a separate a tag, where
// possible.
#define wxUSE_IDS_FOR_BOOKMARKS_WHERE_POSSIBLE 1

#if 0
static wxString wxToCLocale(const wxString& str)
{
    wxString str2(str);
    str2.Replace(wxT(","), wxT("."));
    return str2;
}
#endif

WX_DEFINE_OBJARRAY(wxRichTextSpeechPropertiesArray);

IMPLEMENT_DYNAMIC_CLASS(wxRichTextSSMLHandler, wxRichTextHTMLAdvHandler)

wxRichTextSSMLHandler::wxRichTextSSMLHandler(const wxString& name, const wxString& ext, int type)
    : wxRichTextHTMLAdvHandler(name, ext, type)
{
    Init();
}

wxRichTextSSMLHandler::~wxRichTextSSMLHandler()
{
}

void wxRichTextSSMLHandler::Init()
{
    m_speechFormat = Format_SSML;
    m_speechVersion = 10;
    m_textToSpeech = NULL;
    m_lexicons = NULL;
    m_replacePronuncicationsInline = false;
    m_ignoreText = 0;
    // Set these as enhancements so we can save/load/set all relevant details at once
    GetTextEnhancementProperties().SetProperty(wxSSML_PARAGRAPH_PAUSE_DURATION, (long) 500);
    GetTextEnhancementProperties().SetProperty(wxSSML_EMULATION_OPTIONS, wxT("(all)"));
}

int wxRichTextSSMLHandler::GetPauseAfterParagraph() const
{
    if (GetTextEnhancementProperties().HasProperty(wxSSML_PARAGRAPH_PAUSE_DURATION))
        return (int) GetTextEnhancementProperties().GetPropertyLong(wxSSML_PARAGRAPH_PAUSE_DURATION);
    else
        return 500;
}

void wxRichTextSSMLHandler::Reset()
{
    //// *** For loading ***
    
    wxRichTextHTMLAdvHandler::Reset();
}

/// Can we handle this filename (if using files)? By default, checks the extension.
bool wxRichTextSSMLHandler::CanHandle(const wxString& filename) const
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    return (ext.Lower() == wxT("ssml") || ext.Lower() == wxT("sml"));
}

// Is this speech property in the stack?
bool wxRichTextSSMLHandler::IsPropertyActive(int speechProperty) const
{
    size_t i;
    for (i = 0; i < m_speechPropertiesStack.GetCount(); i++)
    {
        if ((m_speechPropertiesStack[i].GetFlags() & speechProperty) != 0)
            return true;
    }
    return false;
}

void wxRichTextSSMLHandler::BeginIgnoreText()
{
    if (m_ignoreText == 0)
        m_savedText = wxEmptyString;

    m_ignoreText ++;
}

/*
 * We need to output only _changes_ in character formatting.
 */

bool wxRichTextSSMLHandler::DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream)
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
bool wxRichTextSSMLHandler::SaveTextStream(wxRichTextBuffer *buffer, wxTextOutputStream& str)
{   
    m_buffer = buffer;

    Reset();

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

    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
        str << GenerateHeader();

    if (IsXML())
        str << wxT("<!-- SPEECH START -->\n");

    // TESTING
    //str << wxT("<lex phonemes=\"ii0 n ii0 e1 s t @0\">Iniesta</lex> ");
    // Works in SAPI!
    //str << wxT("<spurt audio=\"g0001_004\">cough</spurt>");

    OutputBuffer(buffer, str);
    
    if (IsXML())
        str << wxT("<!-- SPEECH END -->\n");

    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
        str << GenerateFooter();

    m_buffer = NULL;

    return true;
}

// Generates an SSML header
wxString wxRichTextSSMLHandler::GenerateHeader() const
{
    wxString text;
    if (GetSpeechFormat() == Format_SSML)
    {
        wxString ssmlVer(wxT("1.0"));
        if (GetSpeechVersion() == 11)
            ssmlVer = wxT("1.1");
        wxString language = GetLanguage();
        if (language.IsEmpty())
            language = wxT("en");
        text << wxT("<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
        text << wxT("<speak version=\"") << ssmlVer << wxT("\"");
        text << wxT(" xmlns=\"http://www.w3.org/2001/10/synthesis\"");
        text << wxT(" xml:lang=\"") << language << wxT("\">\n");

/*
xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\n
xsi:schemaLocation=\"http://www.w3.org/2001/10/synthesis http://www.w3.org/TR/speech-synthesis11/synthesis.xsd\"\n
*/

        size_t i;
        for (i = 0; i < m_lexiconFiles.GetCount(); i++)
        {
            wxString f(m_lexiconFiles[i]);
            if (wxIsAbsolutePath(f))
                f = wxFileNameFromPath(f);
            f.Replace(wxT("\\"), wxT("/"));
            text << wxT("<lexicon uri=\"") << f << wxT("\" type=\"application/pls+xml\"/>\n");
        }
    }
    else if (GetSpeechFormat() == Format_SAPI)
    {
        text << wxT("<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<sapi>\n");
    }

    return text;
}

// Generates an SSML footer
wxString wxRichTextSSMLHandler::GenerateFooter() const
{
    wxString text;
    if (GetSpeechFormat() == Format_SSML)
    {
        text << wxT("</speak>\n");
    }
    else if (GetSpeechFormat() == Format_SAPI)
    {
        text << wxT("</sapi>\n");
    }

    return text;
}


// Output the buffer
bool wxRichTextSSMLHandler::OutputBuffer(wxRichTextBuffer* buffer, /* wxOutputStream& stream, */ wxTextOutputStream& str)
{
    int paragraphCount = 1;

    return OutputContainer(buffer, * buffer, /* stream, */ str, paragraphCount, 1);
}
    
bool wxRichTextSSMLHandler::OutputContainer(wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                                               /* wxOutputStream& stream, */ wxTextOutputStream& str,
                                               int& paragraphCount, int level)
{
    wxRichTextHTMLContainerData containerData;

    wxTextAttrEx currentParaStyle = buffer->GetAttributes();
    wxTextAttrEx currentCharStyle = buffer->GetAttributes();

    wxAutomaticStylesHelper helper(buffer);
    
    wxRichTextObjectList::compatibility_iterator node = container.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);

        containerData.m_optimizedImage = NULL;
        wxString divOrP = wxT("p");

        // wxASSERT (para != NULL);
        
        if (para)
        {
            // Data that may get passed from BeginParagraphFormatting to EndParagraphFormatting; we
            // can't use global variables because we may recurse.
            wxRichTextHTMLParagraphOutputData paraData;

            if (ContainsContainers(para) || m_useDivForParagraphs)
                divOrP = wxT("div");

            bool hasExtraDiv = false;

            if (node->GetNext())
            {
                wxRichTextParagraph* nextPara = wxDynamicCast(node->GetNext()->GetData(), wxRichTextParagraph);
                if (nextPara && nextPara->GetAttributes().HasParagraphStyleName())
                    containerData.m_nextParagraphStyle = nextPara->GetAttributes().GetParagraphStyleName();
                else
                    containerData.m_nextParagraphStyle = wxEmptyString;
            }

            if (para->GetAttributes().HasParagraphStyleName() && DataUtilities::MatchesWild(m_verbatimHTMLStyle, para->GetAttributes().GetParagraphStyleName()))
            {
                //Notify(_("Writing verbatim HTML"));
                
                long end;
                para->CalculateRange(0, end);
                //wxString text = para->GetTextForRange(para->GetRange());
                wxString text = GetTextForParagraph(para);
                str << text << wxT("\n");
            }
            else
            {
                wxRichTextSpeechProperties speechProperties;

                // Keep a list of processed objects. Don't process twice.
                wxList processedObjects;
                
                wxTextAttrEx paraStyle(para->GetCombinedAttributes());
                
                // SSML: actually, don't omit paragraph tags unless objects tell us to.
                // If we're at a lower level, we'll omit them.
                bool suppressParaTags = false;
                //bool suppressParaTags = ShouldOmitParagraphTags(para);

                // Check if there are HTML objects that force p tag omission
                if (!suppressParaTags && wxRichTextHTMLObjectTemplate::GetHTMLObjectsEnabled() && ContainsHTMLObjectsWithNoParagraphWrapper(para))
                    suppressParaTags = true;

                if (suppressParaTags)
                {
                    // Assume that if it's not a list paragraph, we should close all
                    // lists now rather than after the object. This should be the case
                    // for hrule (usually) but it's just possible that this will break
                    // HTML placed within a list - but in that case use a special HTML object instead.
                    if (!para->GetAttributes().HasListStyleName())
                    {
                        containerData.CloseLists(this, -1000, str, false, false /* don't output text */);
                    }
                }

                // PHASE 1: before outputting the paragraph tags
                wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 1: during overall paragraph output
                    OutputObject(1, obj, buffer, container, str, paragraphCount, processedObjects, containerData, level);
                    
                    node2 = node2->GetNext();
                }                

                if (para->GetAttributes().HasParagraphStyleName() && IsPreformatted(para->GetAttributes().GetParagraphStyleName()))
                {
                    m_preformatted = 1;

                    if (!IsPreformatted(containerData.m_previousParagraphStyle))
                    {
                        // SSML
                        //wxString name = RichTextStyleToHTMLStyleName(para->GetAttributes().GetParagraphStyleName(), wxT("P_"));
                        //str << wxT("<pre class=\"") << name.c_str() << wxT("\">\n");
                    }
                }
                else
                {
                    if (!suppressParaTags)
                        BeginParagraphFormatting(para, divOrP, para, currentParaStyle, paraStyle, str, helper, hasExtraDiv, paraData, containerData,
                                        speechProperties, level);
                }
                
                paragraphCount ++;

                // PHASE 2: between paragraph tags
                node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 2: during overall paragraph output
                    OutputObject(2, obj, buffer, container, str, paragraphCount, processedObjects, containerData, level);
                    
                    node2 = node2->GetNext();
                }
                
                if (IsPreformatted())
                {                        
                    if (!IsPreformatted(containerData.m_nextParagraphStyle) || !node->GetNext())
                    {
                        m_preformatted = 0;
                        
                        // SSML
                        str << wxT("</pre>\n");
                    }
                }
                else
                {
                    if (!suppressParaTags)
                    {
                        EndParagraphFormatting(para, divOrP, currentParaStyle, paraStyle, str, paraData, containerData,
                            speechProperties, level);

                        // SSML
                        //if (hasExtraDiv)
                        //    str << wxT("\n</div>");

                        str << wxT("\n");
                    }
                }

                // PHASE 3: after outputting the paragraph tags
                node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 3: after overall paragraph output
                    OutputObject(3, obj, buffer, container, str, paragraphCount, processedObjects, containerData, level);
                    
                    node2 = node2->GetNext();
                }
            }
        }
            
        if (para && para->GetAttributes().HasParagraphStyleName())
            containerData.m_previousParagraphStyle = para->GetAttributes().GetParagraphStyleName();
        else
            containerData.m_previousParagraphStyle = wxEmptyString;
        
        node = node->GetNext();
    }

    containerData.CloseLists(this, -1000, str, false, false /* don't output text */);

    return true;
}

/// Write an object
bool wxRichTextSSMLHandler::OutputObject(int phaseNo, wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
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
                    OutputTable(buffer, * table, str, paragraphCount, level+1);
                    processedObject = true;
                }
                else if (box)
                {
                    OutputBox(buffer, * box, str, paragraphCount, level+1);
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

#ifdef wxHAVE_RICHTEXT2
// Outputs a table
bool wxRichTextSSMLHandler::OutputTable(wxRichTextBuffer* buffer, wxRichTextTable& table1,
                                               wxTextOutputStream& str, int& paragraphCount, int level)
{
    bool useHeadersFooters = HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && m_emitTableHeadersAndFooters;
    bool useHTML5 = (GetHTMLVersion() >= 5);

    wxString simpleHTMLTableAttributes;
    m_tableCounter ++;

    // Take a copy of the table so we can manipulate it
    wxRichTextTable table(table1);

    // Temporarily set the parent, needed to find the buffer for an arbitrary object.
    table.SetParent(table1.GetParent());

    RichTextUtilities::ComputeTableSpanning(& table);

    wxAutomaticStylesHelper helper(buffer);

    // Create a new table so we can calculate spanning differently from normal.

    int headerRows = 0, footerRows = 0;
    int headerStart = -1, headerEnd = -1, footerStart = -1, footerEnd = -1, bodyStart = -1, bodyEnd = -1;
    wxUnusedVar(bodyStart); wxUnusedVar(bodyEnd); 
    int row, col;
    // For use with Epub 3 accessibility optimization: we get all the ids of the header cells
    // and use them for data cells.
    wxArrayString headerCellIdentifiers;
    headerCellIdentifiers.Add(wxEmptyString, table.GetColumnCount());

    // TODO: we may wish to make use of knowledge about headers and footers in future.

    if (useHeadersFooters)
    {
        if (table.GetProperties().HasProperty(wxT("HeaderRows")))
            headerRows = (int) table.GetProperties().GetPropertyLong(wxT("HeaderRows"));
        if (headerRows > 0)
        {
            headerRows = wxMin(headerRows, table.GetRowCount());
            headerStart = 0;
            headerEnd = headerRows - 1;
        }

        if (table.GetProperties().HasProperty(wxT("FooterRows")))
            footerRows = (int) table.GetProperties().GetPropertyLong(wxT("FooterRows"));
        if (footerRows > 0)
        {
            footerRows = wxMin(footerRows, table.GetRowCount());
            // If we have more header and footer rows than there are table elements,
            // it's an error. Ignore the footer.
            if ((footerRows + headerRows) > table.GetRowCount())
                footerRows = 0;
        }

        {
            if (footerRows > 0)
            {
                footerStart = headerRows;
                footerEnd = footerStart + footerRows - 1;

                int insertFooterBefore = headerRows;
                if (insertFooterBefore < table.GetRowCount())
                {
                    int existingFooterStartRow = table.GetRowCount() - footerRows;

                    int i;
                    for (i = 0; i < footerRows; i++)
                    {
                        wxRichTextObjectPtrArray rowArray = table.GetCells()[existingFooterStartRow];
                        table.GetCells().RemoveAt(existingFooterStartRow);
                        table.GetCells().Insert(rowArray, insertFooterBefore);

                        insertFooterBefore ++;
                    }
                }
            }

            // Run a simplified spanning computation because the wxRichTextTable::Layout version takes into
            // account dimensions and that doesn't match the way cells are specified or omitted in HTML.
            RichTextUtilities::ComputeTableSpanning(& table);

            if (footerEnd != -1)
            {
                bodyStart = footerEnd + 1;
                bodyEnd = table.GetRowCount() - 1;
            }
            else if (headerEnd != -1)
            {
                bodyStart = headerEnd + 1;
                bodyEnd = table.GetRowCount() - 1;
            }
        }

        // EXPERIMENTAL
        // If writing Epub 3, we should identify which header cells refer to which normal cells.
        // So compute an array of identifiers in order to do this.
        if (useHTML5)
        {
            for (row = 0; row < table.GetRowCount(); row ++)
            {
                bool inHeader = false;
                if (row >= headerStart && row <= headerEnd)
                    inHeader = true;
                if (inHeader)
                {
                    for (col = 0; col < table.GetColumnCount(); col ++)
                    {
                        wxRichTextCell* cell = table.GetCell(row, col);
                        if (cell->IsShown())
                        {
                            wxString id = cell->GetProperties().GetPropertyString(wxT("Id"));
                            if (id.IsEmpty())
                            {
                                // Generate an id
                                id = wxString::Format(wxT("cell%d_%d_%d"), m_tableCounter, (row+1), (col+1));
                                cell->GetProperties().SetProperty(wxT("Id"), id);
                            }
                            else
                                MakeBookmarkValid(id);

                            if (!id.IsEmpty())
                            {
                                int colSpan = cell->GetColSpan();

                                // Make a record of this identifier being relevant for all these columns.
                                int i;
                                for (i = col; i < col+colSpan; i++)
                                {
                                    wxArrayString colIds = DataUtilities::StringToArray(headerCellIdentifiers[i], wxT(" "));
                                    if (colIds.Index(id) == wxNOT_FOUND)
                                    {
                                        colIds.Add(id);
                                        headerCellIdentifiers[i] = DataUtilities::ArrayToString(colIds, wxT(" "));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Output text box attributes.
    wxString tableClassName;
    wxRichTextAttr tableAttr = table.GetAttributes();
    wxString extraTableHTMLAttributes;
    wxRichTextHTMLOptimizations optimizations;
    wxTextAttrDimensionConverter converter(GetPPI());

    wxString id = RichTextUtilities::GetId(& table);
    if (!id.IsEmpty())
    {
        MakeBookmarkValid(id);
        extraTableHTMLAttributes << wxT(" id=\"") << id << wxT("\"");
    }

    // TODO: image and table captions. Parse caption tags intended for HTML/Epub 3.

    if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_USE_TABLE_DESCRIPTION) &&
        m_textEnhancementProperties.GetPropertyBool(wxSSML_ENH_USE_TABLE_DESCRIPTION))
    {
        wxString title(table.GetProperties().GetPropertyString(wxT("TableTitle")));
        if (title.IsEmpty())
            title = table.GetProperties().GetPropertyString(wxT("Title"));
        wxString description(table.GetProperties().GetPropertyString(wxT("Description")));

        if (!title.IsEmpty())
        {
            bool hasPunctuation = RichTextUtilities::IsPunctuation(title[title.Length()-1]);
            ProcessText(NULL, title);
            str << wxT(" ") << title;
            if (!hasPunctuation)
                str << wxT(".");
            str << wxT(" ");
        }
        if (!description.IsEmpty())
        {
            bool hasPunctuation = RichTextUtilities::IsPunctuation(description[description.Length()-1]);
            ProcessText(NULL, description);
            str << wxT(" ") << description;
            if (!hasPunctuation)
                str << wxT(".");
            str << wxT(" ");
        }
    }
    
    if (!table.GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
    {
        tableClassName = table.GetProperties().GetPropertyString(wxT("Class"));
    }
    // Use classes
    else if (tableAttr.GetTextBoxAttr().IsDefault() && !tableAttr.HasBackgroundColour())
    {
        // nothing
    }
    else if (tableAttr.GetTextBoxAttr().HasBoxStyleName())
        tableClassName = RichTextStyleToHTMLStyleName(tableAttr.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));
    else
    {
        bool createdNewStyle = false;
        int tableCounter = 1;
        wxRichTextBoxStyleDefinition* def = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), tableAttr, wxT("Table"), createdNewStyle, tableCounter);
        if (def)
        {
            if (optimizations.m_interpretPaddingAsBorderSpacing)
                def->GetProperties().SetProperty(wxT("InterpretPaddingAsBorderSpacing"), true);

            tableClassName = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));
        }
    }
    
    wxString rowPrefix, colPrefix;
    if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_TABLE_ROW_PREFIX) && table.GetProperties().GetPropertyString(wxT("Role")) != wxT("presentation"))
    {
        rowPrefix = m_textEnhancementProperties.GetPropertyString(wxSSML_ENH_TABLE_ROW_PREFIX);
        ProcessText(NULL, rowPrefix);
    }
    if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_TABLE_COLUMN_PREFIX) && table.GetProperties().GetPropertyString(wxT("Role")) != wxT("presentation"))
    {
        colPrefix = m_textEnhancementProperties.GetPropertyString(wxSSML_ENH_TABLE_COLUMN_PREFIX);
        ProcessText(NULL, colPrefix);
    }

    for (row = 0; row < table.GetRowCount(); row ++)
    {
        bool inHeader = false;
    // SSML
#if 0
        if (useHeadersFooters)
        {
            if (headerStart != -1 && headerStart == row)
                str << wxT("\n<thead>");
            if (footerStart != -1 && footerStart == row)
                str << wxT("\n<tfoot>");
            if (bodyStart != -1 && bodyStart == row)
                str << wxT("\n<tbody>");

            if (row >= headerStart && row <= headerEnd)
                inHeader = true;
        }

        str << wxT("\n<tr>");
#endif
        if (!rowPrefix.IsEmpty())
        {
            str << rowPrefix << wxString::Format(wxT(" %d"), (row+1)) << wxT(": ");
        }

        for (col = 0; col < table.GetColumnCount(); col ++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell->IsShown())
            {
                bool isHeaderCell = false;
                // TODO: why are we not using this variable?
                wxUnusedVar(isHeaderCell);

                // From HTML5, only th can be used within a header, so enforce it.
                if (((GetHTMLVersion() > 4) && inHeader) || (cell->GetProperties().HasProperty(wxT("CellHeader")) && cell->GetProperties().GetPropertyBool(wxT("CellHeader"))))
                    isHeaderCell = true;

                if (!colPrefix.IsEmpty())
                    str << colPrefix << wxString::Format(wxT( "%d"), (col+1)) << wxT(": ");

                OutputContainer(buffer, * cell, str, paragraphCount, level+1);
            }
        }
    }

    table.SetParent(NULL);

    // Why was this here??
    //OutputContainer(buffer, table, str, paragraphCount);
    return true;
}

// Outputs a box
bool wxRichTextSSMLHandler::OutputBox(wxRichTextBuffer* buffer, wxRichTextBox& box,
                                               wxTextOutputStream& str, int& paragraphCount, int level)
{
    wxAutomaticStylesHelper helper(buffer);

    wxRichTextAttr boxAttr = box.GetAttributes();
    //SetSizeToMinSize(boxAttr);

    wxString extraDivHTMLAttributes;
    wxString id = RichTextUtilities::GetId(& box);
    if (!id.IsEmpty())
    {
        MakeBookmarkValid(id);
        extraDivHTMLAttributes << wxT(" id=\"") << id << wxT("\"");
    }

    // Allows the table to be centred, etc.
    box.UpdateRanges();

    bool willOmitSurroundingParagraph = false;
    wxRichTextParagraph* p = wxDynamicCast(box.GetParent(), wxRichTextParagraph);
    if (p && ShouldOmitParagraphTags(p))
        willOmitSurroundingParagraph = true;
    if (willOmitSurroundingParagraph && p)
    {
        wxRichTextParagraphStyleDefinition* paraStyle = m_buffer->GetStyleSheet()->FindParagraphStyle(p->GetAttributes().GetParagraphStyleName());
        if (paraStyle)
        {
            wxRichTextAttr paraAttr = paraStyle->GetStyleMergedWithBase(m_buffer->GetStyleSheet());
            if (paraAttr.HasParagraphSpacingBefore())
            {
                wxTextAttrDimension dim(paraAttr.GetParagraphSpacingBefore(), wxTEXT_ATTR_UNITS_TENTHS_MM);
                AddDimensions(boxAttr.GetTextBoxAttr().GetMargins().GetTop(), dim);
            }
            if (paraAttr.HasParagraphSpacingAfter())
            {
                wxTextAttrDimension dim(paraAttr.GetParagraphSpacingAfter(), wxTEXT_ATTR_UNITS_TENTHS_MM);
                AddDimensions(boxAttr.GetTextBoxAttr().GetMargins().GetBottom(), dim);
            }
        }
    }

    wxString extraStyle;

    if (!box.IsFloating() && box.GetParent() && box.GetParent()->GetAttributes().HasAlignment() && box.GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
    {
        if (boxAttr.GetTextBoxAttr().GetWidth().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE || boxAttr.GetTextBoxAttr().GetWidth().GetValue() != 100)
        {
            extraStyle << wxT("margin-left:auto;margin-right:auto;");
        }
    }

    // Output text box attributes.
    wxString divClassName;
    if (!box.GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
    {
        divClassName = box.GetProperties().GetPropertyString(wxT("Class"));
    }
    else if (boxAttr.GetTextBoxAttr().IsDefault() && !boxAttr.HasBackgroundColour())
    {
        // nothing
    }
    else if (boxAttr.GetTextBoxAttr().HasBoxStyleName())
        divClassName = RichTextStyleToHTMLStyleName(boxAttr.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));
    else
    {
        bool createdNewStyle = false;
        int boxCounter = 1;
        wxRichTextBoxStyleDefinition* def = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), boxAttr, wxT("Box"), createdNewStyle, boxCounter);
        if (def)
            divClassName = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));
    }
    
    // TODO: SSML. If an aside, may treat differently.
#if 0
    wxString tag = wxT("div");
    if ((GetHTMLVersion() > 4) && box.GetProperties().HasProperty(wxT("Aside")) && box.GetProperties().GetPropertyBool(wxT("Aside")))
        tag = wxT("aside");

    str << wxT("\n<") << tag << extraDivHTMLAttributes;
    if (!divClassName.IsEmpty())
        str << wxT(" class=\"") << divClassName << wxT("\"");

    // Write epub:type and more
    str << WriteAdditionalAttributes(& box);

    extraStyle << GetCSSExtraPropertiesInline(& box);

    if (!extraStyle.IsEmpty())
    {
        str << wxT(" style=\"") << extraStyle << wxT("\"");
    }

    str << wxT(">");
#endif

    OutputContainer(buffer, box, str, paragraphCount, level);

    // SSML
#if 0
    str << wxT("</") << tag << wxT(">");
#endif

    return true;
}
#endif

void wxRichTextSSMLHandler::ProcessText(wxString& text, wxRichTextObject* obj, wxTextAttrEx& charStyle,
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
void wxRichTextSSMLHandler::ProcessText(wxRichTextObject* obj, wxString& text)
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
    else if (IsXML())
        DataUtilities::ConvertTextToHTML(text);

    if (m_characterSubstitutionsFrom.GetCount() > 0)
    {
        for (i = 0; i < m_characterSubstitutionsFrom.GetCount(); i++)
        {
            text.Replace(m_characterSubstitutionsFrom[i], m_characterSubstitutionsTo[i]);
        }
    }
}

void wxRichTextSSMLHandler::ProcessLexicalSubsitutions(wxRichTextObject* obj, wxString& text)
{
}

#if 0
static void wxRichTextSSMLHandlerEatSpace(const wxString& text, int& i)
{
    int len = text.Length();
    while (i < len && !wxIsalnum(text[i]) && text[i] != wxT(' '))
        i ++;
}

static void wxRichTextSSMLHandlerEatText(const wxString& text, int& i)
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
bool wxRichTextSSMLHandler::CanUseNamedEntities() const
{
    return false;
}
    
void wxRichTextSSMLHandler::BeginCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& str, bool& inSpan)
{
#ifdef wxHAVE_RICHTEXT2
    if (!RichTextUtilities::GetId(obj).IsEmpty())
    {
        wxString s;
        EmitBookmark(RichTextUtilities::GetId(obj), s, true);
        str << s;
    }

    wxRichTextSpeechProperties speechProperties;
    GetSpeechProperties(obj, speechProperties);
    
    if (!speechProperties.IsEmpty())
    {
        wxString s;
        EmitSpeechProperties(speechProperties, true, s, obj);
        str << s;
    }
#endif
}

void wxRichTextSSMLHandler::EndCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream, bool inSpan)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextSpeechProperties speechProperties;
    GetSpeechProperties(obj, speechProperties);
    
    if (!speechProperties.IsEmpty())
    {
        wxString s;
        EmitSpeechProperties(speechProperties, false, s, obj);
        stream << s;
    }

    if (!RichTextUtilities::GetId(obj).IsEmpty())
    {
        wxString s;
        EmitBookmark(RichTextUtilities::GetId(obj), s, false);
        stream << s;
    }
#endif
}

void wxRichTextSSMLHandler::BeginURL(wxRichTextObject* obj, const wxString& url1, wxTextOutputStream& str, bool removeTextDecoration)
{
    wxString url(url1);
    if (!url.IsEmpty())
    {
        // Special syntax for bookmarks

        wxRichTextURLParser urlParser(url);
        wxString bookmarkCode;
        if (urlParser.HasBookmark())
        {
            wxString bookmark = urlParser.GetBookmark();

            // Make sure we don't duplicate the same bookmark in one paragraph
            // (which might happen if we marked up several child fragments with
            // the bookmark)
            if (m_paragraphBookmarks.Index(bookmark) == wxNOT_FOUND)
            {
                wxString s;
                EmitBookmark(bookmark, s, true);
                EmitBookmark(bookmark, s, false);
                str << s;
                m_paragraphBookmarks.Add(bookmark);
            }
        }

        // TODO in SSML
#if 0
        if (urlParser.HasURL())
        {
            url = urlParser.GetURL();
            
            if (url.Find(wxT("&amp;")) == wxNOT_FOUND)
                url.Replace(wxT("&"), wxT("&amp;"));
            
            if (url.Find(wxT("#")) != wxNOT_FOUND && url.Find(wxT("href=\"")) == wxNOT_FOUND &&
                url.Find(wxT("http:")) == wxNOT_FOUND && url.Find(wxT("https:")) == wxNOT_FOUND
                ) // Don't process if contains href= or other elements that should be passed directly, e.g. with special characters
            {
                wxString left = url.BeforeFirst(wxT('#'));
                wxString right = url.AfterFirst(wxT('#'));
                
                MakeBookmarkValid(right);
                
                url = left + wxT("#") + right;
            }

            wxString epubType;
#ifdef wxHAVE_RICHTEXT2
            if (obj->GetProperties().HasProperty(wxT("noteref")) && GetEpubVersion() >= 200) // iBooks/Epub 2 allows this
            {
                epubType = wxT(" epub:type=\"noteref\"");
            }
            else if (urlParser.HasEpubType() && (GetEpubVersion() > 200))
            {
                epubType << wxT(" epub:type=\"") << urlParser.GetEpubType() << wxT("\"");
            }
#endif
            
            if (url.Find(wxT("href=\"")) != wxNOT_FOUND)
            {
                // Advanced: include all parts of the link
                str << wxT("<a") << bookmarkCode << epubType << wxT(" ") << url << wxT(">");
            }
            else
            {
                str << wxT("<a") << bookmarkCode << epubType << wxT(" href=\"") << url << wxT("\"");
                if (removeTextDecoration)
                    str << wxT(" style=\"text-decoration: none !important;\"");
                str << wxT(">");
            }
        }
#endif
    }
}

void wxRichTextSSMLHandler::EndURL(wxRichTextObject* obj, const wxString& url, wxTextOutputStream& str)
{
#if 0
    if (!url.IsEmpty())
    {
        wxRichTextURLParser urlParser(url);
        if (urlParser.HasURL())
        {
            str << wxT("</a>");
        }
    }
#endif
}

#define USE_CLASS_IN_LIST_ITEM_ALWAYS 1

// http://www.pigsgourdsandwikis.com/2012/03/centering-in-ebooks-across-ereaders.html
#define USE_OUTER_DIV_ALIGNMENT_SOLUTION 1

/// Begin paragraph formatting
void wxRichTextSSMLHandler::BeginParagraphFormatting(wxRichTextObject* obj, wxString& divOrP, wxRichTextParagraph* para, const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& str,
    wxAutomaticStylesHelper& helper, bool& endExtraDiv, wxRichTextHTMLParagraphOutputData& paraData,
    wxRichTextHTMLContainerData& containerData, wxRichTextSpeechProperties& speechProperties, int level)
{
    wxString paraId = para->GetProperties().GetPropertyString(wxT("Id"));
    if (!paraId.IsEmpty())
    {
        wxString s;
        EmitBookmark(paraId, s, true);
        EmitBookmark(paraId, s, false);
        str << s;
    }

    GetSpeechProperties(obj, speechProperties);

    wxString extraParagraphStyle; // Further styles for iBooks optimizations, if any

    wxString startTag = wxString(wxT("<")) + divOrP;
    
    // SSML
    //if (!HasFlags(wxRICHTEXT_HANDLER_XHTML)&& thisStyle.HasAlignment() && thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTER)
    //    str << wxT("<center>\n");

    if (thisStyle.HasLeftIndent() && /* thisStyle.GetLeftIndent() != 0 && */ thisStyle.HasBulletStyle())
    {
        int indent = thisStyle.GetLeftIndent();

        bool isContinuationItem = ((thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION) != 0);
        wxRichTextListStyleDefinition* listDef = NULL;
        int originalListLevel = -1;
        wxRichTextParagraphStyleDefinition* paraDef = m_buffer->GetStyleSheet()->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());

        listDef = m_buffer->GetStyleSheet()->FindListStyle(para->GetAttributes().GetListStyleName());

        originalListLevel = para->GetAttributes().GetOutlineLevel();
        bool haveListItem = para->GetAttributes().HasBulletStyle() && para->GetAttributes().HasListStyleName();

        // Safety check
        if (para->GetAttributes().HasOutlineLevel() && originalListLevel < 0)
            originalListLevel = 0;

        // Try to guess the outline level, if it's not explicitly provided by the paragraph attributes
        if (haveListItem && listDef && !para->GetAttributes().HasOutlineLevel())
            originalListLevel = listDef->FindLevelForIndent(para->GetAttributes().GetLeftIndent()); // todo - should find indent of overall style            

        // 2013-05-08: only close all lists if we're encountering a different list stye on the same level.
        // Otherwise, allow nested lists of different types.
        if ((originalListLevel == (int) (containerData.m_indents.GetCount()-1)) &&
            containerData.m_currentListStyle != thisStyle.GetListStyleName())
        {
            containerData.CloseLists(this, -1000, str, false, false /* don't output text */);
        }
        else
        {
            // Close levels deeper than this
            containerData.CloseLists(this, originalListLevel, str, isContinuationItem, false);
        }

        containerData.m_currentListStyle = thisStyle.GetListStyleName();
        
        bool startingList = false;
        wxString tag;
        wxString listStyle;
        int listType = TypeOfList(containerData, thisStyle, tag, listStyle);

        bool hasValidListLevels = (originalListLevel != -1 && ((containerData.m_outlines.GetCount() == 0) || containerData.m_outlines.Last() != -1));
        
        if (containerData.m_indents.GetCount() > 0 &&
             ((hasValidListLevels && originalListLevel == containerData.m_outlines.Last()) ||
              (!hasValidListLevels && indent == containerData.m_indents.Last())))
        {
            // Same level, no need to start a new list
#ifdef __WXDEBUG__
            int j = 0;
            j ++;
#endif
        }
        else if (containerData.m_indents.GetCount() == 0 ||
             (hasValidListLevels && originalListLevel > containerData.m_outlines.Last()) ||
             (!hasValidListLevels && indent > containerData.m_indents.Last()))
        {
            startingList = true;

            containerData.m_indents.Add(indent);
            containerData.m_outlines.Add(originalListLevel);
            containerData.m_listFontScaleFactors.Add(0);
            containerData.m_numbering.Add(0);
            containerData.m_listTypes.Add(listType);
            
            // SSML: todo: speak tag equivalent
#if 0
            str << wxString().Pad((containerData.m_indents.GetCount()-1)*2) << wxT("<") << tag;
            wxString extraStyle(wxT("margin-top:0;margin-bottom:0;"));
            if (!listStyle.IsEmpty() && wxRICHTEXT_HANDLER_USE_CSS)
                str << wxT(" style=\"") << listStyle << extraStyle << wxT("\"");
            
            str << wxT(">");
            str << wxT("\n");
#endif
        }

        if (startingList)
            isContinuationItem = false;

        if (!isContinuationItem && tag == wxT("ol"))
        {
            if (containerData.m_numbering.GetCount() > 0)
                containerData.m_numbering[containerData.m_numbering.GetCount()-1] ++;
        }
        
        if (!isContinuationItem)
        {
#if 0
            str << wxString().Pad((containerData.m_indents.GetCount()-1)*2) << wxT("<li");

#ifdef wxHAVE_RICHTEXT2
            // Allow the paragraph to signal an Epub type to the list item
            if (GetEpubVersion() >= 300)
            {
                wxString epubType = obj->GetProperties().GetPropertyString(wxT("ListItemEpubType"));
                if (!epubType.IsEmpty())
                    str << wxT(" epub:type=\"") << epubType << wxT("\"");
            }
#endif
#endif
        }

        bool useClassInParagraph = true;

        // The overall combined list/paragraph style
        wxRichTextAttr newAttr = thisStyle;

        if (useClassInParagraph)
        {
            // We must make an automatic style with these attributes, since
            // we are combining list and paragraph attributes.
            
            // Problem: we need to create the style with indents that are relative to the original
            // indent. We also need to set the padding-right for the space between bullet start and item left margin.
            // (- left-subindent). So when the style is being written, it must know to write it as
            // a list-item style. Presumably the presence of the list style name is the giveaway.
            // use style definitions, not current attributes, or we get lots of unwanted attributes
            
            if (paraDef)
                newAttr = paraDef->GetStyleMergedWithBase(m_buffer->GetStyleSheet());

            if (haveListItem && listDef)
            {
                // Apply overall list definition attributes, if any
                wxRichTextApplyStyle(newAttr, listDef->GetStyleMergedWithBase(m_buffer->GetStyleSheet()));
                
                // Apply level attributes
                wxRichTextApplyStyle(newAttr, listDef->GetCombinedStyleForLevel(originalListLevel, m_buffer->GetStyleSheet()));
            }
            
            if (listDef)
                newAttr.SetListStyleName(listDef->GetName());
            newAttr.SetOutlineLevel(originalListLevel);
            
            newAttr.SetLeftIndent(0, 0);
            newAttr.SetFlags(newAttr.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME/*|wxTEXT_ATTR_LEFT_INDENT*/));
        }

        int currentFontScaleFactor = 1000;

        // What is the current scale factor due to the higher level?
        if (isContinuationItem)
        {
            // Use the last scale factor from the previous same-level item
            // Check all this works with old-style Mobi.
            if (containerData.m_listFontScaleFactors.GetCount() > 0)
                currentFontScaleFactor = containerData.m_listFontScaleFactors[containerData.m_listFontScaleFactors.GetCount()-1];
        }
        else
        {
            if (containerData.m_listFontScaleFactors.GetCount() > 1)
                currentFontScaleFactor = containerData.m_listFontScaleFactors[containerData.m_listFontScaleFactors.GetCount()-2];
        }
        double fontScale = 0.0;
        if (GetFontUnits() == DIMENSION_UNITS_EM)
        {
            int fontSize = m_emPointScaleFactor;
            if (newAttr.HasFontSize())
                fontSize = newAttr.GetFontSize();

            if (fontSize > 0)
            {
                // We want to effectively get back to 1 again before applying this scale.
                // So first unscale
                float newLocalScaleFactor = float(fontSize) / float(m_emPointScaleFactor);
                float currentGlobalScaleFactor = (currentFontScaleFactor/1000.0);

                // This is what deeper levels must use. Since we effectively unscale at this level,
                // then the next level only has to compensate for the previous level's scale factor - not all levels.
                if (!isContinuationItem)
                    containerData.m_listFontScaleFactors[containerData.m_listFontScaleFactors.GetCount()-1] = (int) (newLocalScaleFactor*1000.0);

                fontScale = 1.0/currentGlobalScaleFactor;
            }
        }            

#if 0
        // Add the container id to the list item
        if (!isContinuationItem && !useClassInParagraph && !containerIdFragment.IsEmpty())
        {
            str << containerIdFragment;
            containerIdFragment = wxEmptyString;
        }

        if (!isContinuationItem)
        {
            //bool oldMobi = HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && HasFlags(wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS);

            // VALUE ATTRIBUTE DOES NOW WORK IN ADE.
            // However, EpubCheck doesn't like it.
            if (/* startingList && */ tag == wxT("ol"))
            {
                if (thisStyle.HasBulletNumber())
                {
                    // Only output the attribute if the item is non-contiguous,
                    // to cut down on EpubCheck errors.
                    int calculatedNum = 0;
                    if (containerData.m_numbering.GetCount() > 0)
                        calculatedNum = containerData.m_numbering[containerData.m_numbering.GetCount()-1];

                    int num = thisStyle.GetBulletNumber();
                    if (num != 0 && calculatedNum != num)
                    {
                        if (m_allowListItemValueAttribute)
                        {
                            str << wxString::Format(wxT(" value=\"%d\""), num);
                            if (containerData.m_numbering.GetCount() > 0)
                                containerData.m_numbering[containerData.m_numbering.GetCount()-1] = num;
                        }
                        else
                        {
                            // TODO: Warn
                        }
                    }
                }
            }

            // Doesn't actually make any difference to KF7 according to Kindle Previewer,
            // and causes EpubCheck errors, so don't use.
            // TODO: SSML
            if (oldMobi)
            {
                wxString typeAttr;
                if (tag == wxT("ol"))
                {
                    if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC)
                        typeAttr = wxT("1");
                    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
                        typeAttr = wxT("A");
                    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
                        typeAttr = wxT("a");
                    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
                        typeAttr = wxT("I");
                    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
                        typeAttr = wxT("i");
                }
                else
                {
                    if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_STANDARD)
                    {
                        if (thisStyle.GetBulletName() == wxT("standard/circle-outline"))
                            typeAttr = wxT("circle");
                        else if (thisStyle.GetBulletName() == wxT("standard/circle"))
                            typeAttr = wxT("disc");
                        else if (thisStyle.GetBulletName() == wxT("standard/square"))
                            typeAttr = wxT("square");
                    }
                    if (typeAttr.IsEmpty())
                    {
                        // Normally, if we don't specify a style, then we let HTML choose it.
                        // But if the previous level was an ordered list, we need to
                        // override this. We're assuming that we haven't added to m_listTypes
                        // at this point.
                        if (m_listTypes.GetCount() > 0 && m_listTypes[m_listTypes.GetCount()-1] == 0 /* ol */)
                        {
                            typeAttr = wxT("disc");
                        }
                    }
                }
                if (!typeAttr.IsEmpty())
                    str << wxT(" type=\"") << typeAttr << wxT("\"");
            }

            str << wxT(">");
        }
#endif

        // Don't emit heading or paragraph tag for Mobipocket, it doesn't work on Kindle
        if (useClassInParagraph)
        {
            wxTextAttrEx paraAttr = newAttr;

            // TODO: if we're a continuation item, we know that we need to take into account the overall item scale.
            // So for this kind of item, we need to use the current level's scale factor and not
            // the upper level's.

            // Indicate to WriteCSSParagraphAttributes that we're not writing a list item (li) paragraph style.
            paraAttr.SetListStyleName(wxEmptyString);
            paraAttr.SetFlags(paraAttr.GetFlags() & ~(wxTEXT_ATTR_LIST_STYLE_NAME));

            // We need to set the left indent of the paragraph style, between the bullet and the content.
            // CHECK WORKS WITH MOBIPOCKET
#if 1
            // 2013-11-26: try setting this to zero.
            paraAttr.SetLeftIndent(0);
#else
            if (listDef && originalListLevel > -1)
                paraAttr.SetLeftIndent(listDef->GetCombinedStyleForLevel(originalListLevel, m_buffer->GetStyleSheet()).GetLeftSubIndent() - m_estimatedBulletWidth, 0);
#endif

            // Don't want the base style since we've already applied it, and we don't want to repeat the font again
            wxString baseStyle ; // = para->GetAttributes().GetParagraphStyleName();
            bool createdNewStyle = false;
            wxRichTextParagraphStyleDefinition* newDef =
                helper.FindOrCreateAutoParagraphStyle(paraAttr, baseStyle, createdNewStyle, wxT("ListParagraph"), true /* short name */,
                fontScale);
            wxString name = RichTextStyleToHTMLStyleName(newDef->GetName(), wxT("P_"));

#if 1
            // SSML
            if (GetSpeechFormat() == Format_SSML && level < 2)
            {
                str << wxT("<p");
                if (speechProperties.Has(wxRichTextSpeechProperties::Language))
                    str << wxT(" xml:lang=\"") << speechProperties.m_language << wxT("\"");
                str << wxT(">");
            }

            // SSML: speak bullet
            if (!isContinuationItem)
            {
                // TODO: allow the behaviour to be adjustable, e.g. speak non-numeric bullets as list numbers,
                // remove parentheses, say "Item 1" etc. Could delegate to the speech engine handler, perhaps,
                // or have another kind of handler.
                // TODO: Pronouncing letters e.g. a, b needs to be properly done, which we can't
                // do with just plain text. Will be format-specific.
                wxString orderedItemPrefix, unorderedItemPrefix;
                if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_ORDERED_LIST_ITEM_PREFIX))
                    orderedItemPrefix = m_textEnhancementProperties.GetPropertyString(wxSSML_ENH_ORDERED_LIST_ITEM_PREFIX);
                if (m_textEnhancementProperties.HasProperty(wxSSML_ENH_UNORDERED_LIST_ITEM_PREFIX))
                    unorderedItemPrefix = m_textEnhancementProperties.GetPropertyString(wxSSML_ENH_UNORDERED_LIST_ITEM_PREFIX);

                wxString text = RichTextUtilities::GetTTSListBulletText(thisStyle, orderedItemPrefix, unorderedItemPrefix);
                str << text;
            }
#else
            int headingLevel = 0;
            if (IsHeadingStyle(thisStyle.GetParagraphStyleName(), headingLevel))
                str << wxString::Format(wxT("<h%d%s class=\"%s\"%s>"), headingLevel, containerIdFragment.c_str(), name.c_str(), extraParagraphStyle.c_str());
            else
                str << startTag << containerIdFragment << wxString::Format(wxT(" class=\"%s\"%s>"), name.c_str(), extraParagraphStyle.c_str());
#endif
        }
        else if (HasFlags(wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS) && isContinuationItem)
        {
#if 0
            if (!startingList)
            {
                // Use a line break to simulate a continuation paragraph in KF7
                // unless it's the first item
                str << wxT("<br/>\n");
                if (!containerIdFragment.IsEmpty())
                    str << wxT("<a") << containerIdFragment << wxT("></a>");
            }
            else
            {
                // We missed out the code to start the list item, so
                // add it. The document is at fault if this is the case,
                // but even so, avoid syntax errors.
                str << wxT("<li") << containerIdFragment << wxT(">");
            }
#endif
        }
    }
    else
    {
        containerData.CloseLists(this, -1000, str, false, false /* don't output text */);
        
        if (para->GetAttributes().HasParagraphStyleName())
        {
            wxString name = RichTextStyleToHTMLStyleName(para->GetAttributes().GetParagraphStyleName(), wxT("P_"));

#ifdef wxHAVE_RICHTEXT2
            if (!para->GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
                name = para->GetProperties().GetPropertyString(wxT("Class"));
#endif

            // SSML
#if 1
            if (GetSpeechFormat() == Format_SSML && level < 2)
            {
                str << wxT("<p");
                if (speechProperties.Has(wxRichTextSpeechProperties::Language))
                    str << wxT(" xml:lang=\"") << speechProperties.m_language << wxT("\"");
                str << wxT(">");
            }
#else
            int headingLevel = 0;
            if (IsHeadingStyle(para->GetAttributes().GetParagraphStyleName(), headingLevel) && !ContainsContainers(para))
                str << wxString::Format(wxT("<h%d%s class=\"%s\"%s>"), headingLevel, containerIdFragment.c_str(), name.c_str(), extraParagraphStyle.c_str());
            else
            {
                str << startTag << containerIdFragment << wxString::Format(wxT(" class=\"%s\"%s>"), name.c_str(), extraParagraphStyle.c_str());
            }
#endif
        }
        else
        {
            if (GetSpeechFormat() == Format_SSML && level < 2)
            {
                str << wxT("<p");
                if (speechProperties.Has(wxRichTextSpeechProperties::Language))
                    str << wxT(" xml:lang=\"") << speechProperties.m_language << wxT("\"");
                str << wxT(">");
            }
        }
    }

    wxString s;
    EmitSpeechProperties(speechProperties, true, s, para);
    str << s;
}

/// End paragraph formatting
void wxRichTextSSMLHandler::EndParagraphFormatting(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData,
    wxRichTextSpeechProperties& speechProperties, int level)
{
    wxString s;
    EmitSpeechProperties(speechProperties, false, s, obj);
    stream << s;

    wxString endTag = wxString(wxT("</")) + divOrP + wxT(">");
    wxRichTextParagraph* para = wxDynamicCast(obj, wxRichTextParagraph);

    if (paraData.m_inTable)
    {
        // SSML
        paraData.m_inTable = false;
        if (GetSpeechFormat() == Format_SSML && level < 2)
            stream << wxT("</p>\n");
    }
    else
    {
        // SSML
        if (GetSpeechFormat() == Format_SSML && level < 2)
            stream << wxT("</p>\n");
        else if (GetSpeechFormat() == Format_SAPI)
        {
            wxString text = para->GetTextForRange(para->GetRange());
            text.Trim(true); text.Trim(false);
            if (!text.IsEmpty())
                stream << wxT("<silence msec=\"") << GetPauseAfterParagraph() << wxT("\"/>\n");
        }
    }
}

// Retrieve relevant speech properties for this object
bool wxRichTextSSMLHandler::GetSpeechProperties(wxRichTextObject* obj, wxRichTextSpeechProperties& properties, bool includingObjectProperties)
{
    wxRichTextProperties props;
    if (includingObjectProperties)
        props = obj->GetProperties();

    if (m_buffer && m_buffer->GetStyleSheet())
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
bool wxRichTextSSMLHandler::EmitSpeechProperties(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (!speechProperties.IsEmpty())
    {
        if (start)
            m_speechPropertiesStack.Add(speechProperties);

        if (GetSpeechFormat() == Format_SSML)
        {
            EmitSpeechPropertiesSSML(speechProperties, start, str, obj);
        }
        else if (GetSpeechFormat() == Format_SAPI)
        {
            EmitSpeechPropertiesSAPI(speechProperties, start, str, obj);
        }
        else if (GetSpeechFormat() == Format_Text)
        {
            EmitSpeechPropertiesText(speechProperties, start, str, obj);
        }
        else if (GetSpeechFormat() == Format_AppleSpeech)
        {
            EmitSpeechPropertiesAppleSpeech(speechProperties, start, str, obj);
        }

        if (!start && m_speechPropertiesStack.GetCount() > 0)
            m_speechPropertiesStack.RemoveAt(m_speechPropertiesStack.GetCount()-1);
    }

    return true;
}

// Generate code for the given speech properties, for start and end parts.
// Note: xml:lang permitted on speak, lang, desc, p, s, token, and w elements only.
bool wxRichTextSSMLHandler::EmitSpeechPropertiesSSML(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (!speechProperties.IsEmpty())
    {
        bool isPara = obj && obj->IsKindOf(CLASSINFO(wxRichTextParagraph));
        wxString lang;
        bool emitLangInOtherElement = false;
        if (speechProperties.Has(wxRichTextSpeechProperties::Language))
        {
            lang = speechProperties.m_language;

            // NOTE: also in w, token, desc when we implement these.
            emitLangInOtherElement = speechProperties.Has(wxRichTextSpeechProperties::Sentence) && !isPara;
        }

        wxArrayString prosodyAttributes;
        if (speechProperties.Has(wxRichTextSpeechProperties::Pitch))
        {
            // Allow all SSML values.
            // x-low,low,medium,high,x-high
            // 100Hz
            // +50%, -2Hz, +3st (semitones)
            wxString prosody;
            prosody << wxT("pitch=\"") << speechProperties.m_pitch << wxT("\"");
            prosodyAttributes.Add(prosody);
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Volume))
        {
            wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,default,silent,x-soft,soft,medium,loud,x-loud"), wxT(",")));
            if (validValues.Index(speechProperties.m_volume) != wxNOT_FOUND)
            {
                wxString volume(speechProperties.m_volume);
                if (volume == wxT("normal"))
                    volume = wxT("default");
                wxString prosody;
                prosody << wxT("volume=\"") << volume << wxT("\"");
                prosodyAttributes.Add(prosody);
            }
            else if (speechProperties.m_volume.Find(wxT("dB")) != wxNOT_FOUND)
            {
                wxString prosody;
                prosody << wxT("volume=\"") << speechProperties.m_volume << wxT("\"");
                prosodyAttributes.Add(prosody);
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Speed))
        {
            wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,default,x-slow,slow,medium,fast,x-fast"), wxT(",")));
            if (validValues.Index(speechProperties.m_speed) != wxNOT_FOUND)
            {
                wxString speed(speechProperties.m_speed);
                if (speed == wxT("normal"))
                    speed = wxT("default");
                wxString prosody;
                prosody << wxT("rate=\"") << speed << wxT("\"");
                prosodyAttributes.Add(prosody);
            }
            else if (speechProperties.m_speed.Find(wxT("%")) != wxNOT_FOUND)
            {
                // Use percentage
                wxString prosody;
                prosody << wxT("rate=\"") << speechProperties.m_speed << wxT("\"");
                prosodyAttributes.Add(prosody);
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::PitchContour))
        {
            wxString prosody;
            prosody << wxT("contour=\"") << speechProperties.m_pitchContour << wxT("\"");
            prosodyAttributes.Add(prosody);
        }

        wxArrayString voiceAttributeNames, voiceAttributeValues;

        // Need to compute this for both start and end tags because we may not find
        // valid properties even if wxRichTextSpeechProperties::Voice is found.

        if (speechProperties.Has(wxRichTextSpeechProperties::Voice))
        {
            GetSSMLVoiceAttributes(speechProperties, voiceAttributeNames, voiceAttributeValues);
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Emotion))
        {
            if (!GetTextToSpeech() || (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_EMOTION_TAG)))
            {
                voiceAttributeValues.Add(speechProperties.m_emotion);
                voiceAttributeNames.Add(wxT("emotion"));

                // If there is no Voice specified, we need to specify it if possible because
                // otherwise CereVoice reverts to an arbitrary voice.
                if (!speechProperties.Has(wxRichTextSpeechProperties::Voice))
                {
                    bool foundVoice = false;
                    int i;
                    // Start from the top-but-one item in the stack.
                    for (i = GetSpeechPropertiesStack().GetCount()-2; i >= 0; i--)
                    {
                        const wxRichTextSpeechProperties& props = GetSpeechPropertiesStack()[i];
                        if (props.Has(wxRichTextSpeechProperties::Voice))
                        {
                            GetSSMLVoiceAttributes(props, voiceAttributeNames, voiceAttributeValues);
                            break;
                        }
                    }
                    // If we didn't find a voice on the stack, use the global one.
                    if (!foundVoice)
                    {
                        if (GetTextToSpeech())
                        {
                            wxString voice = GetTextToSpeech()->GetVoice();
                            wxRichTextSpeechProperties props;
                            props.m_voice = voice;
                            props.m_flags = wxRichTextSpeechProperties::Voice;
                            GetSSMLVoiceAttributes(props, voiceAttributeNames, voiceAttributeValues);
                        }
                    }
                }
            }
        }

        // Massage voice attributes in case we need to hard-wire voice names instead of assuming
        // SSML will suffice
        if (voiceAttributeNames.GetCount() > 0)
        {
            if (GetTextToSpeech() && !GetTextToSpeech()->HasCapability(wxTTS_CAP_VOICE_GENDER))
            {
                wxString gender, age;
                int genderIdx = voiceAttributeNames.Index(wxT("gender"));
                if (genderIdx != wxNOT_FOUND)
                    gender = voiceAttributeValues[genderIdx];
                int ageIdx = voiceAttributeNames.Index(wxT("age"));
                if (ageIdx != wxNOT_FOUND)
                    age = voiceAttributeValues[ageIdx];
                // Language?? Not able to specify this yet.
                if (!(gender.IsEmpty() && age.IsEmpty()))
                {
                    wxString voice = GetTextToSpeech()->FindVoice(gender, age);
                    if (!voice.IsEmpty())
                    {
                        if (genderIdx != wxNOT_FOUND)
                        {
                            voiceAttributeNames.RemoveAt(genderIdx);
                            voiceAttributeValues.RemoveAt(genderIdx);
                        }
                        if (ageIdx != wxNOT_FOUND)
                        {
                            voiceAttributeNames.RemoveAt(ageIdx);
                            voiceAttributeValues.RemoveAt(ageIdx);
                        }

                        voiceAttributeNames.Add(wxT("name"));
                        voiceAttributeValues.Add(voice);
                    }
                }
            }
        }

        if (start)
        {
            if (speechProperties.Has(wxRichTextSpeechProperties::Language) && !emitLangInOtherElement && !isPara)
            {
                str << wxT(" <lang xml:lang=\"") << lang << wxT("\"");
                str << wxT(">");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Sentence) && speechProperties.m_sentence)
            {
                str << wxT("<s");
                if (!lang.IsEmpty() && emitLangInOtherElement)
                    str << wxT(" xml:lang=\"") << lang << wxT("\"");
                str << wxT(">");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Alias) && !speechProperties.m_alias.IsEmpty())
            {
                wxString alias = speechProperties.m_alias;
                DataUtilities::ConvertTextToHTML(alias);
                str << wxT("<sub alias=\"") << alias << wxT("\">");
            }

            // audio cue - this has two space-separated components, for before-element and after-element.
            // In Epub 3, if only one is supplied, the element is repeated. Implement it this way
            // in SSML also.
            if (speechProperties.Has(wxRichTextSpeechProperties::Cue))
            {
                wxCSSPropertyParser parser(speechProperties.m_cue);
                if (parser.GetAlternatives().GetCount() > 0)
                {
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    const wxCSSProperty& prop(parser.GetAlternatives()[0]);

                    // Each property may have multiple values, e.g. a sound before and after the element.
                    if (prop.GetCount() > 0 && prop.GetValue(0) != wxT("null"))
                    {
                        wxString url = parser.GetURL(prop.GetValue(0));
                        // On CereVoice, a relative path doesn't work.
                        // A full file path (with / separators) works on Windows.
                        if (!url.IsEmpty())
                        {
                            if (!GetDestinationFolder().IsEmpty())
                            {
                                url = GetDestinationFolder() + wxFILE_SEP_PATH + url;
#ifdef __WXMSW__
                                url.Replace(wxT("\\"), wxT("/"));
#endif
                            }
#if 0
                            if (!GetDestinationFolder().IsEmpty())
                            {
                                url = GetDestinationFolder() + wxT("/") + url;
                                url = wxFileSystem::FileNameToURL(url);
                                //url.Replace(wxT("file:/"), wxT("file:///"));
                            }
#endif

                            str << wxT("<audio src=\"") << url << wxT("\">");
                        }
                    }
                }
            }

            // CereVoice specific tag 'spurt' for vocal gestures
            if (speechProperties.Has(wxRichTextSpeechProperties::Gesture))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_GESTURE_TAG)
                    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    wxString gesture = speechProperties.m_gesture;
                    if (gesture.Find(wxT('(')) != wxNOT_FOUND)
                        gesture = gesture.BeforeFirst(wxT('('));
                    gesture.Trim(true); gesture.Trim(false);

                    str << wxT("<spurt audio=\"") << gesture << wxT("\">");
                }
            }

            // CereVoice specific tag 'usel'
            if (speechProperties.Has(wxRichTextSpeechProperties::Variant))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_VARIANT_TAG)
                    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    str << wxT("<usel variant=\"") << speechProperties.m_variant << wxT("\">");
                }
            }

            if (prosodyAttributes.GetCount() > 0)
                str << wxT("<prosody ") << DataUtilities::ArrayToString(prosodyAttributes, wxT(" ")) << wxT(">");

            if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("none,reduced,moderate,strong"), wxT(",")));
                if (validValues.Index(speechProperties.m_emphasis) != wxNOT_FOUND)
                {
                    str << wxT("<emphasis level=\"") << speechProperties.m_emphasis << wxT("\">");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                // http://www.w3.org/TR/ssml-sayas/
                // Not implemented: date, time, telephone, characters, ordinal.
                // However, could use date field, and introduce telephone number field.

                // Note that CereVoice implements VXML builtins:
                // http://www.w3.org/TR/voicexml20/#dmlABuiltins
                // interpret-as="vxml:booean"
                // boolean, date, digits, currency, number, phone, time.
                // Check whether we need vxml: prefix.
                // We will need to extend the values from Epub 3 to the full SSML range,
                // and convert to Epub 3 as necessary.
                if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                    )
                {
                    BeginIgnoreText();
                }
                else if (speechProperties.m_speakAs == wxT("normal"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("spell-out"))
                {
#if 0
                    if (GetTextToSpeech() && GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND)
                    {
                        // A workaround in CereVoice before say-as is implemented in a future release.
                        str << wxT("<lex lts=\"spell\">");
                    }
                    else
#endif
                    str << wxT("<say-as interpret-as=\"characters\">");
                    // format could be glyphs, characters
                }
                else if (speechProperties.m_speakAs == wxT("digits"))
                {
                    // No direct equivalent - cardinal or ordinal
                    // Doesn't work with e.g. "twelve". So, need to be able to
                    // look ahead to content and figure out what to do.
                    str << wxT("<say-as interpret-as=\"characters\">");
                }
                else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("no-punctuation"))
                {
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out"))
                        && ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                    (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                    )
                {
                    BeginIgnoreText();
                }
#if 0
                else if (GetTextToSpeech() && GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND &&
                    speechProperties.m_sayAs == wxT("characters"))
                {
                    // A workaround in CereVoice before say-as is implemented in a future release.
                    str << wxT("<lex lts=\"spell\">");
                }
#endif
                else
                {
                    str << wxT("<say-as interpret-as=\"") << speechProperties.m_sayAs << wxT("\"");
                    if (speechProperties.Has(wxRichTextSpeechProperties::SayAsFormat))
                        str << wxT(" format=\"") << speechProperties.m_sayAsFormat << wxT("\"");
                    if (speechProperties.Has(wxRichTextSpeechProperties::SayAsDetail))
                        str << wxT(" detail=\"") << speechProperties.m_sayAsDetail << wxT("\"");
                    str << wxT(">");
                }
            }

            if (voiceAttributeNames.GetCount() > 0)
            {
                // TODO: languages
                str << wxT("<voice");
                size_t v;
                for (v = 0; v < voiceAttributeNames.GetCount(); v++)
                {
                    str << wxT(" ");
                    str << voiceAttributeNames[v] << wxT("=\"") << voiceAttributeValues[v] << wxT("\"");
                }
                str << wxT(">");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes) || speechProperties.Has(wxRichTextSpeechProperties::Alphabet))
            {
                // If we only have one attribute, then fall back to assuming there's only one alternative and just emitting this
                // value.
                if (!(speechProperties.Has(wxRichTextSpeechProperties::Phonemes) && speechProperties.Has(wxRichTextSpeechProperties::Alphabet)))
                {
                    str << wxT("<phoneme");
                    if (speechProperties.Has(wxRichTextSpeechProperties::Alphabet))
                        str << wxT(" alphabet=\"") << speechProperties.m_alphabet << wxT("\"");
                    if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes))
                        str << wxT(" ph=\"") << speechProperties.m_phonemes << wxT("\"");
                    str << wxT(">");
                }
                else
                {
                    // Otherwise, try to find a matching alphabet.
                    wxArrayString phonemes, alphabets;
                    if (GetValidPhonemes(speechProperties.m_phonemes, speechProperties.m_alphabet, phonemes, alphabets) && phonemes.GetCount() > 0)
                    {
                        wxString phoneme(phonemes[0]);
                        wxString alphabet(alphabets[0]);

                        str << wxT("<phoneme");
                        str << wxT(" alphabet=\"") << alphabet << wxT("\"");
                        str << wxT(" ph=\"") << phoneme << wxT("\"");
                        str << wxT(">");
                    }                    
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
            {
                long totalMs = 0;
                wxArrayString values;

                // Let's process both values in the same code, since we implement them the same way.
                if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                    values.Add(speechProperties.m_pause);
                if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                    values.Add(speechProperties.m_rest);
                size_t i;
                for (i = 0; i < values.GetCount(); i++)
                {
                    wxString value = values[i];
                    wxCSSPropertyParser parser(value);
                    wxArrayString propValues;
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                    {
                        // Each property may have multiple values, e.g. a sound before and after the element.
                        if (propValues[0] != wxT("null"))
                        {
                            wxString val = propValues[0]; // Get the first value of a possible pair
                            if (val.Find(wxT("ms")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val);
                            else if (val.Find(wxT("s")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val) * 1000;
                        }
                    }
                }

                if (totalMs > 0)
                    str << wxT("<break time=\"") << totalMs << wxT("ms\"/>"); 
            }
        }
        else // end - tags in reverse order
        {
            if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
            {
                long totalMs = 0;
                wxArrayString values;

                // Let's process both values in the same code, since we implement them the same way.
                if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                    values.Add(speechProperties.m_pause);
                if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                    values.Add(speechProperties.m_rest);
                size_t i;
                for (i = 0; i < values.GetCount(); i++)
                {
                    wxString value = values[i];
                    wxCSSPropertyParser parser(value);
                    wxArrayString propValues;
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                    {
                        // Each property may have multiple values, e.g. a sound before and after the element.
                        if ((propValues.GetCount() == 0) || (propValues.GetCount() > 1 && propValues[1] != wxT("null")))
                        {
                            // Get the second value of a possible pair, or the first if only
                            // one was specified.
                            wxString val = propValues[propValues.GetCount() == 0 ? 0 : 1];
                            if (val.Find(wxT("ms")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val);
                            else if (val.Find(wxT("s")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val) * 1000;
                        }
                    }
                }

                if (totalMs > 0)
                    str << wxT("<break time=\"") << totalMs << wxT("ms\"/>"); 
            }
            
            if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes) || speechProperties.Has(wxRichTextSpeechProperties::Alphabet))
            {
                if (!(speechProperties.Has(wxRichTextSpeechProperties::Phonemes) && speechProperties.Has(wxRichTextSpeechProperties::Alphabet)))
                {
                    str << wxT("</phoneme>");
                }
                else
                {
                    wxArrayString phonemes, alphabets;
                    if (GetValidPhonemes(speechProperties.m_phonemes, speechProperties.m_alphabet, phonemes, alphabets) && phonemes.GetCount() > 0)
                        str << wxT("</phoneme>");
                }
            }

            if (voiceAttributeNames.GetCount() > 0)
            {
                str << wxT("</voice>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out")) &&
                                     ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                    (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                    )
                {
                    EndIgnoreText();

                    str << TransformSayAs(m_savedText, speechProperties.m_sayAs);
                }
                else
#if 0
                if (GetTextToSpeech() && GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND &&
                    speechProperties.m_sayAs == wxT("characters"))
                {
                    // A workaround in CereVoice before say-as is implemented in a future release.
                    str << wxT("</lex>");
                }
                else
#endif
                    str << wxT("</say-as>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                // http://www.w3.org/TR/ssml-sayas/
                // Not implemented: date, time, telephone, characters, ordinal.
                // However, could use date field, and introduce telephone number field.

                if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                    )
                {
                    EndIgnoreText();

                    str << TransformSayAs(m_savedText, speechProperties.m_speakAs);
                }
                if (speechProperties.m_speakAs == wxT("normal"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("spell-out"))
                {
#if 0
                    if (GetTextToSpeech() && GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND)
                    {
                        // A workaround in CereVoice before say-as is implemented in a future release.
                        str << wxT("</lex>");
                    }
                    else
#endif
                        str << wxT("</say-as>");
                }
                else if (speechProperties.m_speakAs == wxT("digits"))
                {
                    str << wxT("</say-as>");
                }
                else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("no-punctuation"))
                {
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("none,reduced,moderate,strong"), wxT(",")));
                if (validValues.Index(speechProperties.m_emphasis) != wxNOT_FOUND)
                {
                    str << wxT("</emphasis>");
                }
            }

            if (prosodyAttributes.GetCount() > 0)
                str << wxT("</prosody>");

            // CereVoice specific tag 'usel'
            if (speechProperties.Has(wxRichTextSpeechProperties::Variant))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_VARIANT_TAG)
                    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    str << wxT("</usel>");
                }
            }

            // CereVoice specific tag 'spurt' for vocal gestures
            if (speechProperties.Has(wxRichTextSpeechProperties::Gesture))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_GESTURE_TAG)
                    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    str << wxT("</spurt>");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Cue))
            {
                wxCSSPropertyParser parser(speechProperties.m_cue);
                if (parser.GetAlternatives().GetCount() > 0)
                {
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    const wxCSSProperty& prop(parser.GetAlternatives()[0]);

                    // Each property may have multiple values, e.g. a sound before and after the element.
                    if (prop.GetCount() > 0 && prop.GetValue(0) != wxT("null"))
                    {
                        wxString url = parser.GetURL(prop.GetValue(0));
                        if (!url.IsEmpty())
                        {
                            str << wxT("</audio>");
                        }
                    }

                    if ((prop.GetCount() == 1 && prop.GetValue(0) != wxT("null")) || (prop.GetCount() > 1 && prop.GetValue(1) != wxT("null")))
                    {
                        wxString url;
                        if (prop.GetCount() == 1)
                            url = parser.GetURL(prop.GetValue(0));
                        else
                            url = parser.GetURL(prop.GetValue(1));
                        if (!url.IsEmpty())
                        {
                            if (!GetDestinationFolder().IsEmpty())
                            {
                                url = GetDestinationFolder() + wxT("/") + url;
                                url = wxFileSystem::FileNameToURL(url);
                            }

                            str << wxT("<audio src=\"") << url << wxT("\"/>");
                        }
                    }
                }
            }
            
            if (speechProperties.Has(wxRichTextSpeechProperties::Alias) && !speechProperties.m_alias.IsEmpty())
            {
                str << wxT("</sub>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Sentence) && speechProperties.m_sentence)
            {
                str << wxT("</s>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Language) && !emitLangInOtherElement && !isPara)
            {
                str << wxT("</lang>");
            }
        }
    }

    return true;
}

// A helper function to get the SSML attributes for the Voice property.
bool wxRichTextSSMLHandler::GetSSMLVoiceAttributes(const wxRichTextSpeechProperties& speechProperties, wxArrayString& voiceAttributeNames, wxArrayString& voiceAttributeValues)
{
    wxString voiceValue = speechProperties.m_voice;

    // In Epub CSS, we denote a voice name by a quoted string,
    // and family attributes by components of the CSS value
    wxCSSPropertyParser parser(voiceValue);
    wxArrayString possibleAges = DataUtilities::StringToArray(wxT("child,young,old"),wxT(","));
    wxArrayString possibleGenders = DataUtilities::StringToArray(wxT("male,female,neutral"),wxT(","));

    // Process all alternative (comma-separated) properties
    size_t a;
    for (a = 0; a < parser.GetCount(); a++)
    {
        const wxCSSProperty& prop = parser.GetProperty(a);
        if (prop.GetCount() == 1 &&
            possibleAges.Index(prop.GetValue(0)) == wxNOT_FOUND &&
            possibleGenders.Index(prop.GetValue(0)) == wxNOT_FOUND)
        {
            if (voiceAttributeNames.Index(wxT("name")) == wxNOT_FOUND)
            {
                // Find a matching name since we may not have exactly the available voice.
                wxString actualVoiceName = wxRichTextSSMLHandler::FindMatchingVoice(prop.GetValue(0), GetTextToSpeech());
                voiceAttributeValues.Add(actualVoiceName);
                voiceAttributeNames.Add(wxT("name"));

                if (m_requiredVoices.Index(prop.GetValue(0)) == wxNOT_FOUND)
                    m_requiredVoices.Add(prop.GetValue(0));
            }
        }
        else
        {
            size_t i;
            for (i = 0; i < prop.GetCount(); i++)
            {
                const wxString& value = prop.GetValue(i);
                if (possibleAges.Index(value) != wxNOT_FOUND)
                {
                    if (voiceAttributeNames.Index(wxT("age")) == wxNOT_FOUND)
                    {
                        // http://www.w3.org/TR/css3-speech/
                        wxString ageAttr;
                        if (value == wxT("child"))
                            ageAttr << 6;
                        else if (value == wxT("young"))
                            ageAttr << 24;
                        else if (value == wxT("old"))
                            ageAttr << 75;

                        voiceAttributeValues.Add(ageAttr);
                        voiceAttributeNames.Add(wxT("age"));
                    }
                }
                else if (possibleGenders.Index(value) != wxNOT_FOUND)
                {
                    if (voiceAttributeNames.Index(wxT("gender")) == wxNOT_FOUND)
                    {
                        voiceAttributeValues.Add(value);
                        voiceAttributeNames.Add(wxT("gender"));
                    }
                }
            }
        }
    }

    if (speechProperties.Has(wxRichTextSpeechProperties::Variant))
    {
        voiceAttributeValues.Add(speechProperties.m_variant);
        voiceAttributeNames.Add(wxT("variant"));
    }

    return true;
}

// Generate code for the given speech properties, for start and end parts.
bool wxRichTextSSMLHandler::EmitSpeechPropertiesSAPI(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (!speechProperties.IsEmpty())
    {
        wxArrayString voiceAttributes;
        wxArrayString usedVoiceAttributes;
        wxString contextId;
        // Need to compute this for both start and end tags because we may not find an id.
        if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
        {
            // context ids. Can use these in date and other fields.
            // https://msdn.microsoft.com/en-us/library/ms723629(v=vs.85).aspx
            // date_mdy, date_dmy, date_ymd, date_ym, date_my, date_dm, date_md, date_year
            // time
            // number_cardinal, number_ordinal, number_digit, number_fraction, number_decimal
            // Phone_Number
            // currency
            // web_url
            // E-Mail_address
            // address
            // Not handled yet: web_url, e-mail_address, number_decimal

            if (speechProperties.m_sayAs == wxT("date") && speechProperties.Has(wxRichTextSpeechProperties::SayAsFormat))
            {
                if (speechProperties.m_sayAsFormat == wxT("mdy"))
                    contextId = wxT("date_mdy");
                else if (speechProperties.m_sayAsFormat == wxT("dmy"))
                    contextId = wxT("date_dmy");
                else if (speechProperties.m_sayAsFormat == wxT("ymd"))
                    contextId = wxT("date_ymd");
                else if (speechProperties.m_sayAsFormat == wxT("md"))
                    contextId = wxT("date_md");
                else if (speechProperties.m_sayAsFormat == wxT("dm"))
                    contextId = wxT("date_dm");
                else if (speechProperties.m_sayAsFormat == wxT("ym"))
                    contextId = wxT("date_ym");
                else if (speechProperties.m_sayAsFormat == wxT("d"))
                    contextId = wxEmptyString;
                else if (speechProperties.m_sayAsFormat == wxT("m"))
                    contextId = wxEmptyString;
                else if (speechProperties.m_sayAsFormat == wxT("y"))
                    contextId = wxT("year");
            }
            else if (speechProperties.m_sayAs == wxT("time"))
                contextId = wxT("time");
            else if ((speechProperties.m_sayAs == wxT("cardinal")) || ((speechProperties.m_sayAs == wxT("number") && speechProperties.m_sayAsFormat == wxT("cardinal"))))
                contextId = wxT("number_cardinal");
            else if (speechProperties.m_sayAs == wxT("digits"))
                contextId = wxT("number_digits");
            else if (speechProperties.m_sayAs == wxT("fraction"))
                contextId = wxT("number_fraction");
            else if ((speechProperties.m_sayAs == wxT("vxml:phone")) || ((speechProperties.m_sayAs == wxT("number") && speechProperties.m_sayAsFormat == wxT("telephone"))))
                contextId = wxT("phone_number");
            else if (speechProperties.m_sayAs == wxT("vxml:currency"))
                contextId = wxT("currency");
            else if (speechProperties.m_sayAs == wxT("address"))
                contextId = wxT("address");
        }

        // Need to compute this for both start and end tags because we may not find
        // valid properties even if wxRichTextSpeechProperties::Voice is found.

        if (speechProperties.Has(wxRichTextSpeechProperties::Voice))
        {
            // In Epub CSS, we denote a voice name by a quoted string,
            // and family attributes by components of the CSS value
            wxCSSPropertyParser parser(speechProperties.m_voice);
            wxArrayString possibleAges = DataUtilities::StringToArray(wxT("child,young,old"),wxT(","));
            wxArrayString possibleGenders = DataUtilities::StringToArray(wxT("male,female,neutral"),wxT(","));

            // Process all alternative (comma-separated) properties
            size_t a;
            for (a = 0; a < parser.GetCount(); a++)
            {
                const wxCSSProperty& prop = parser.GetProperty(a);
                if (prop.GetCount() == 1 &&
                    possibleAges.Index(prop.GetValue(0)) == wxNOT_FOUND &&
                    possibleGenders.Index(prop.GetValue(0)) == wxNOT_FOUND)
                {
                    if (usedVoiceAttributes.Index(wxT("Name")) == wxNOT_FOUND)
                    {
                        // Find a matching name since we may not have exactly the available voice.
                        wxString actualVoiceName = wxRichTextSSMLHandler::FindMatchingVoice(prop.GetValue(0), GetTextToSpeech());
                        
                        wxString voiceNameAttr = wxT("Name=");
                        voiceNameAttr << actualVoiceName;
                        voiceAttributes.Add(voiceNameAttr);
                        usedVoiceAttributes.Add(wxT("Name"));

                        if (m_requiredVoices.Index(prop.GetValue(0)) == wxNOT_FOUND)
                            m_requiredVoices.Add(prop.GetValue(0));
                    }
                }
                else
                {
                    size_t i;
                    for (i = 0; i < prop.GetCount(); i++)
                    {
                        const wxString& value = prop.GetValue(i);
                        if (possibleAges.Index(value) != wxNOT_FOUND)
                        {
                            // http://www.w3.org/TR/css3-speech/
                            wxString ageAttr(wxT("Age="));
                            if (value == wxT("child"))
                                ageAttr << wxT("Child");
                            else if (value == wxT("young"))
                                ageAttr << wxT("Young");
                            else if (value == wxT("old"))
                                ageAttr << wxT("Old");

                            voiceAttributes.Add(ageAttr);
                            usedVoiceAttributes.Add(wxT("Age"));
                        }
                        else if (possibleGenders.Index(value) != wxNOT_FOUND)
                        {
                            if (usedVoiceAttributes.Index(wxT("Gender")) == wxNOT_FOUND)
                            {
                                wxString genderAttr(wxT("Gender="));
                                genderAttr << DataUtilities::MakeTitleCase(value);

                                voiceAttributes.Add(genderAttr);
                                usedVoiceAttributes.Add(wxT("Gender"));
                            }
                        }
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Language))
            {
                wxEncodingEnumerator enc;
                int langCode = enc.FindWindowsLanguageCodeForName(speechProperties.m_language);
                if (langCode != -1)
                {
                    wxString langAttr(wxT("Language="));
                    langAttr << wxString::Format(wxT("%x"), langCode);

                    voiceAttributes.Add(langAttr);
                    usedVoiceAttributes.Add(wxT("Language"));
                }
            }
        }

        if (start)
        {
            // CereVoice specific tag 'spurt' for vocal gestures
            if (speechProperties.Has(wxRichTextSpeechProperties::Gesture))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_GESTURE_TAG))
                {
                    wxString gesture = speechProperties.m_gesture;
                    if (gesture.Find(wxT('(')) != wxNOT_FOUND)
                        gesture = gesture.BeforeFirst(wxT('('));
                    gesture.Trim(true); gesture.Trim(false);

                    str << wxT("<spurt audio=\"") << gesture << wxT("\">");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Emotion))
            {
                // This actually works in SAPI for a CereVoice voice.
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_EMOTION_TAG))
                    str << wxT("<speechstyle emotion=\"") << speechProperties.m_emotion << wxT("\">");
            }
#if 0
            // usel variant doesn't work in SAPI
            if (speechProperties.Has(wxRichTextSpeechProperties::Variant))
            {
                //if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_VARIANT_TAG)
                //    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    str << wxT("<usel variant=\"") << speechProperties.m_variant << wxT("\">");
                }
            }
#endif

            if (speechProperties.Has(wxRichTextSpeechProperties::Pitch))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("x-low,low,medium,high,x-high"), wxT(",")));
                if (validValues.Index(speechProperties.m_pitch) != wxNOT_FOUND)
                {
                    int iPitch = 0;
                    //if (pitch == wxT("normal"))
                    //    pitch == wxT("default");
                    if (speechProperties.m_pitch == wxT("x-low"))
                        iPitch = -8;
                    else if (speechProperties.m_pitch == wxT("low"))
                        iPitch = -4;
                    else if (speechProperties.m_pitch == wxT("medium"))
                        iPitch = 0;
                    else if (speechProperties.m_pitch == wxT("high"))
                        iPitch = 4;
                    else if (speechProperties.m_pitch == wxT("x-high"))
                        iPitch = 8;
                    str << wxT("<pitch absmiddle=\"") << iPitch << wxT("\">");
                }
                else
                {
                    wxString number, units;
                    bool isRelative, isPositive;
                    if (ParseAbsoluteOrRelativeValue(speechProperties.m_pitch, isRelative, isPositive, number, units))
                    {
                        if (units == wxT("%"))
                        {
                            // Range in SAPI is -10 to 10, so dividing a percentage by 5 gives the range 0 - 20
                            int pitch = (int)((wxAtoi(number) / 5.0) + 0.5); // TODO: round negative numbers correctly
                            if (!isRelative)
                            {
                                pitch -= 10;
                                str << wxT("<pitch absmiddle=\"") << pitch << wxT("\">");
                            }
                            else
                            {
                                str << wxT("<pitch middle=\"") << pitch << wxT("\">");
                            }
                        }
                        // Don't deal with Hz or semitones
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Volume))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,silent,x-soft,soft,medium,loud,x-loud"), wxT(",")));
                if (validValues.Index(speechProperties.m_volume) != wxNOT_FOUND)
                {
                    int iVolume = 0;

                    if (speechProperties.m_volume == wxT("normal") || speechProperties.m_volume == wxT("medium"))
                        iVolume = 0;
                    else if (speechProperties.m_volume == wxT("x-soft"))
                        iVolume = -80;
                    else if (speechProperties.m_volume == wxT("soft"))
                        iVolume = -40;
                    else if (speechProperties.m_volume == wxT("loud"))
                        iVolume = 40;
                    else if (speechProperties.m_volume == wxT("x-loud"))
                        iVolume = 80;
                    str << wxT("<volume level=\"") << iVolume << wxT("\">");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Speed))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,default,x-slow,slow,medium,fast,x-fast"), wxT(",")));
                if (validValues.Index(speechProperties.m_speed) != wxNOT_FOUND)
                {
                    // We won't use the limits of 10 and 10 since they are probably not useful.
                    int absSpeed = 0;
                    if (speechProperties.m_speed == wxT("default") || speechProperties.m_speed == wxT("normal") ||
                        speechProperties.m_speed == wxT("medium"))
                        absSpeed = 0;
                    else if (speechProperties.m_speed == wxT("x-slow"))
                        absSpeed = -8;
                    else if (speechProperties.m_speed == wxT("slow"))
                        absSpeed = -4;
                    else if (speechProperties.m_speed == wxT("fast"))
                        absSpeed = 4;
                    else if (speechProperties.m_speed == wxT("x-fast"))
                        absSpeed = 8;
                    str << wxT("<rate absspeed=\"") << absSpeed << wxT("\">");
                }
                else if (speechProperties.m_speed.Find(wxT("%")) != wxNOT_FOUND)
                {
                    // Use percentage, where 100% is the default speed.
                    wxString number, units;
                    bool isRelative, isPositive;
                    if (ParseAbsoluteOrRelativeValue(speechProperties.m_pitch, isRelative, isPositive, number, units))
                    {
                        // Assume is positive value. Relative values are not allowed in SSML.
                        // Let's say the maximum is 200%, and the minimum is 0%. This is a bit arbitrary
                        // but it makes the maths easier.
                        // So scale to -10, 10.
                        int speed = (int)((wxAtoi(number) / 10.0) + 0.5) - 10;
                        str << wxT("<rate absspeed=\"") << speed << wxT("\">");
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("moderate,strong"), wxT(",")));
                if (validValues.Index(speechProperties.m_emphasis) != wxNOT_FOUND)
                {
                    str << wxT("<emph>");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
            {
                long totalMs = 0;
                wxArrayString values;

                // Let's process both values in the same code, since we implement them the same way.
                if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                    values.Add(speechProperties.m_pause);
                if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                    values.Add(speechProperties.m_rest);
                size_t i;
                for (i = 0; i < values.GetCount(); i++)
                {
                    wxString value = values[i];
                    wxCSSPropertyParser parser(value);
                    wxArrayString propValues;
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                    {
                        // Each property may have multiple values, e.g. a sound before and after the element.
                        if (propValues[0] != wxT("null"))
                        {
                            wxString val = propValues[0]; // Get the first value of a possible pair
                            if (val.Find(wxT("ms")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val);
                            else if (val.Find(wxT("s")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val) * 1000;
                        }
                    }
                }

                if (totalMs > 0)
                    str << wxT("<silence msec=\"") << totalMs << wxT("\"/>"); 
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Voice) && voiceAttributes.GetCount() > 0)
            {
                // TODO: voice variant, lang
                str << wxT("<voice optional=\"");
                str << DataUtilities::ArrayToString(voiceAttributes, wxT(";"));
                str << wxT("\">");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Language) && usedVoiceAttributes.Index(wxT("Language")) == wxNOT_FOUND)
            {
                wxEncodingEnumerator enc;
                int langCode = enc.FindWindowsLanguageCodeForName(speechProperties.m_language);
                if (langCode != -1)
                {
                    str << wxString::Format(wxT("<lang langid=\"%x\">"), langCode);
                }
            }

            // TODO: convert, if not SAPI
            if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes) && speechProperties.Has(wxRichTextSpeechProperties::Alphabet))
            {
                wxArrayString phonemes, alphabets;
                if (GetValidPhonemes(speechProperties.m_phonemes, speechProperties.m_alphabet, phonemes, alphabets) && phonemes.GetCount() > 0)
                {
                    if (alphabets[0] == wxT("x-microsoft-sapi"))
                        str << wxT("<pron sym=\"") << phonemes[0] << wxT("\">");
                    else if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_LEX_TAG))
                    {
                        // CereVoice-specific
                        str << wxT("<lex phonemes=\"") << phonemes[0] << wxT("\">");
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                    )
                {
                    BeginIgnoreText();
                }
                else if (speechProperties.m_speakAs == wxT("normal"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("spell-out"))
                {
                    str << wxT("<spell>");
                }
                else if (speechProperties.m_speakAs == wxT("digits"))
                {
                    str << wxT("<spell>");
                }
                else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("no-punctuation"))
                {
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out")) &&
                                     ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                    (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                    )
                {
                    BeginIgnoreText();
                }
                else if (!contextId.IsEmpty())
                    str << wxT("<context id=\"") << contextId << wxT("\">");
                else if (speechProperties.m_sayAs == wxT("characters"))
                    str << wxT("<spell>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
            {
                wxString alias = speechProperties.m_alias;
                DataUtilities::ConvertTextToHTML(alias);
                str << alias;

                BeginIgnoreText();
            }
        }
        else // end - tags in reverse order
        {
            if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
            {
                EndIgnoreText();
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out")) &&
                                                                            ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                    (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                    )
                {
                    EndIgnoreText();

                    str << TransformSayAs(m_savedText, speechProperties.m_sayAs);
                }
                else if (!contextId.IsEmpty())
                    str << wxT("</context>");
                else if (speechProperties.m_sayAs == wxT("characters"))
                    str << wxT("</spell>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
            {
                if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                    (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                    )
                {
                    EndIgnoreText();

                    str << TransformSayAs(m_savedText, speechProperties.m_speakAs);
                }
                else if (speechProperties.m_speakAs == wxT("normal"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("spell-out"))
                {
                    str << wxT("</spell>");
                }
                else if (speechProperties.m_speakAs == wxT("digits"))
                {
                    str << wxT("</spell>");
                }
                else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
                {
                }
                else if (speechProperties.m_speakAs == wxT("no-punctuation"))
                {
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes) && speechProperties.Has(wxRichTextSpeechProperties::Alphabet))
            {
                wxArrayString phonemes, alphabets;
                if (GetValidPhonemes(speechProperties.m_phonemes, speechProperties.m_alphabet, phonemes, alphabets) && phonemes.GetCount() > 0)
                {
                    if (alphabets[0] == wxT("x-microsoft-sapi"))
                        str << wxT("</pron>");
                    else if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_LEX_TAG))
                    {
                        // CereVoice-specific
                        str << wxT("</lex>");
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Language) && usedVoiceAttributes.Index(wxT("Language")) == wxNOT_FOUND)
            {
                wxEncodingEnumerator enc;
                if (enc.FindWindowsLanguageCodeForName(speechProperties.m_language) != -1)
                {
                    str << wxT("</lang>");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Voice) && voiceAttributes.GetCount() > 0)
            {
                str << wxT("</voice>");
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
            {
                // Follow Epub 3 conventions and emit another bout of silence if we either only specified
                // one value or the second value was non-NULL.
                long totalMs = 0;
                wxArrayString values;

                // Let's process both values in the same code, since we implement them the same way.
                if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                    values.Add(speechProperties.m_pause);
                if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                    values.Add(speechProperties.m_rest);
                size_t i;
                for (i = 0; i < values.GetCount(); i++)
                {
                    wxString value = values[i];
                    wxCSSPropertyParser parser(value);
                    wxArrayString propValues;
                    // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                    if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                    {
                        // Each property may have multiple values, e.g. a sound before and after the element.
                        if ((propValues.GetCount() == 0) || (propValues.GetCount() > 1 && propValues[1] != wxT("null")))
                        {
                            // Get the second value of a possible pair, or the first if only
                            // one was specified.
                            wxString val = propValues[propValues.GetCount() == 0 ? 0 : 1];
                            if (val.Find(wxT("ms")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val);
                            else if (val.Find(wxT("s")) != wxNOT_FOUND)
                                totalMs += wxAtoi(val) * 1000;
                        }
                    }
                }

                if (totalMs > 0)
                    str << wxT("<silence msec=\"") << totalMs << wxT("\"/>"); 
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("moderate,strong"), wxT(",")));
                if (validValues.Index(speechProperties.m_emphasis) != wxNOT_FOUND)
                {
                    str << wxT("</emph>");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Speed))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,default,x-slow,slow,medium,fast,x-fast"), wxT(",")));
                if (validValues.Index(speechProperties.m_speed) != wxNOT_FOUND)
                {
                    str << wxT("</rate>");
                }
                else if (speechProperties.m_speed.Find(wxT("%")) != wxNOT_FOUND)
                {
                    // Use percentage, where 100% is the default speed.
                    wxString number, units;
                    bool isRelative, isPositive;
                    if (ParseAbsoluteOrRelativeValue(speechProperties.m_pitch, isRelative, isPositive, number, units))
                    {
                        str << wxT("</rate>");
                    }
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Volume))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("normal,silent,x-soft,soft,medium,loud,x-loud"), wxT(",")));
                if (validValues.Index(speechProperties.m_volume) != wxNOT_FOUND)
                {
                    str << wxT("</volume>");
                }
            }

            if (speechProperties.Has(wxRichTextSpeechProperties::Pitch))
            {
                wxArrayString validValues(DataUtilities::StringToArray(wxT("x-low,low,medium,high,x-high"), wxT(",")));
                if (validValues.Index(speechProperties.m_pitch) != wxNOT_FOUND)
                {
                    str << wxT("</pitch>");
                }
                else
                {
                    wxString number, units;
                    bool isRelative, isPositive;
                    if (ParseAbsoluteOrRelativeValue(speechProperties.m_pitch, isRelative, isPositive, number, units) &&
                        units == wxT("%"))
                    {
                        str << wxT("</pitch>");
                    }
                }
            }

#if 0
            // usel variant doesn't work in SAPI
            if (speechProperties.Has(wxRichTextSpeechProperties::Variant))
            {
                //if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_VARIANT_TAG)
                //    && (GetTextToSpeech()->GetEngine().Lower().Find(wxT("cerevoice")) != wxNOT_FOUND))
                {
                    str << wxT("</usel>");
                }
            }
#endif

            if (speechProperties.Has(wxRichTextSpeechProperties::Emotion))
            {
                // This actually works in SAPI for a CereVoice voice.
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_EMOTION_TAG))
                    str << wxT("</speechstyle>");
            }

            // CereVoice specific tag 'spurt' for vocal gestures. Works in SAPI for CereVoice voices.
            if (speechProperties.Has(wxRichTextSpeechProperties::Gesture))
            {
                if (GetTextToSpeech() && GetTextToSpeech()->HasCapability(wxTTS_CAP_GESTURE_TAG))
                {
                    str << wxT("</spurt>");
                }
            }
        }
    }

    return true;
}

bool wxRichTextSSMLHandler::EmitSpeechPropertiesText(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (start)
    {
        if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
        {
            str << speechProperties.m_alias;
            BeginIgnoreText();
        }
    }
    else
    {
        if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
        {
            EndIgnoreText();
        }
    }

    return true;
}

bool wxRichTextSSMLHandler::EmitSpeechPropertiesAppleSpeech(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj)
{
    if (start)
    {
        // TODO: I don't know how to reset the pitch to normal values, so don't emit for now.
        // Same for Speed, Volume.
#if 0
        if (speechProperties.Has(wxRichTextSpeechProperties::Pitch))
        {
            // Pitch is between 1.0 and 127.0 for Apple Speech. No idea what the default is.
            wxArrayString validValues(DataUtilities::StringToArray(wxT("x-low,low,medium,high,x-high"), wxT(",")));
            if (validValues.Index(speechProperties.m_pitch) != wxNOT_FOUND)
            {
                double pitch = 1.0;
                //if (pitch == wxT("normal"))
                //    pitch == wxT("default");
                if (speechProperties.m_pitch == wxT("x-low"))
                    pitch = 1.0;
                else if (speechProperties.m_pitch == wxT("low"))
                    pitch = 25.0;
                else if (speechProperties.m_pitch == wxT("medium"))
                    pitch = 50.0;
                else if (speechProperties.m_pitch == wxT("high"))
                    pitch = 75.0;
                else if (speechProperties.m_pitch == wxT("x-high"))
                    pitch = 100.0;
                str << wxT("[[pbas ") << DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.2f"), pitch)) << wxT("]] ");
            }
            else
            {
                wxString number, units;
                bool isRelative, isPositive;
                if (ParseAbsoluteOrRelativeValue(speechProperties.m_pitch, isRelative, isPositive, number, units))
                {
                    if (units == wxT("%"))
                    {
                        // Range in Apple is 1.0 to 127.0, so multiply by about 1.2.
                        double pitch = wxAtoi(number) * 1.2);
                        wxString sign;
                        if (isRelative && isPositive)
                            sign << wxT("+");

                        str << wxT("[[pbas ") << sign << DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.2f"), pitch)) << wxT("]] ");
                    }
                    // Don't deal with Hz or semitones
                }
            }
        }
#endif

        if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
        {
            if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                )
            {
                BeginIgnoreText();
            }
            else if (speechProperties.m_speakAs == wxT("normal"))
            {
            }
            else if (speechProperties.m_speakAs == wxT("spell-out"))
            {
                str << wxT("[[char LTRL]] ");
            }
            else if (speechProperties.m_speakAs == wxT("digits"))
            {
                str << wxT("[[nmbr LTRL]] ");
            }
            else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
            {
            }
            else if (speechProperties.m_speakAs == wxT("no-punctuation"))
            {
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
        {
            if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out")) && ShouldEmulate(wxT("say-as.characters"))) ||
                (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                )
            {
                BeginIgnoreText();
            }
            else if (speechProperties.m_sayAs == wxT("digits"))
            {
                str << wxT("[[nmbr LTRL]] ");
            }
            else if (speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out"))
            {
                str << wxT("[[char LTRL]] ");
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
        {
            if (speechProperties.m_emphasis == wxT("moderate") || speechProperties.m_emphasis == wxT("strong"))
            {
                str << wxT("[[emph +]] ");
            }
            else if (speechProperties.m_emphasis == wxT("reduced"))
            {
                str << wxT("[[emph -]] ");
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
        {
            int totalMs = 0;

            wxArrayString values;

            // Let's process both values in the same code, since we implement them the same way.
            if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                values.Add(speechProperties.m_pause);
            if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                values.Add(speechProperties.m_rest);
            size_t i;
            for (i = 0; i < values.GetCount(); i++)
            {
                wxString value = values[i];
                wxCSSPropertyParser parser(value);
                wxArrayString propValues;
                // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                {
                    // Each property may have multiple values, e.g. a sound before and after the element.
                    if (propValues[0] != wxT("null"))
                    {
                        wxString val = propValues[0]; // Get the first value of a possible pair
                        if (val.Find(wxT("ms")) != wxNOT_FOUND)
                            totalMs += wxAtoi(val);
                        else if (val.Find(wxT("s")) != wxNOT_FOUND)
                            totalMs += wxAtoi(val) * 1000;
                    }
                }
            }

            if (totalMs > 0)
            {
                str << wxT(" [[slnc ") << totalMs << wxT("]] ");
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
        {
            str << speechProperties.m_alias;
            BeginIgnoreText();
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes))
        {
            wxString phonemesProp = speechProperties.m_phonemes;
            wxString alphabetsProp = speechProperties.m_alphabet;
            if (alphabetsProp.IsEmpty())
                alphabetsProp = wxT("apple");

            wxArrayString phonemes, alphabets;
            if (GetValidPhonemes(phonemesProp, alphabetsProp, phonemes, alphabets) && phonemes.GetCount() > 0)
            {
                wxString phoneme(phonemes[0]);
                wxString alphabet(alphabets[0]);
                
                str << wxT("[[inpt PHON]] ") << phoneme << wxT(" [[inpt TEXT]]");

                BeginIgnoreText();
            }
        }
    }
    else
    {
        if (speechProperties.Has(wxRichTextSpeechProperties::Phonemes))
        {
            wxString phonemesProp = speechProperties.m_phonemes;
            wxString alphabetsProp = speechProperties.m_alphabet;
            if (alphabetsProp.IsEmpty())
                alphabetsProp = wxT("apple");

            wxArrayString phonemes, alphabets;
            if (GetValidPhonemes(phonemesProp, alphabetsProp, phonemes, alphabets) && phonemes.GetCount() > 0)
            {
                EndIgnoreText();
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Alias))
        {
            EndIgnoreText();
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Pause) || speechProperties.Has(wxRichTextSpeechProperties::Rest))
        {
            // Follow Epub 3 conventions and emit another bout of silence if we either only specified
            // one value or the second value was non-NULL.
            long totalMs = 0;
            wxArrayString values;

            // Let's process both values in the same code, since we implement them the same way.
            if (speechProperties.Has(wxRichTextSpeechProperties::Pause))
                values.Add(speechProperties.m_pause);
            if (speechProperties.Has(wxRichTextSpeechProperties::Rest))
                values.Add(speechProperties.m_rest);
            size_t i;
            for (i = 0; i < values.GetCount(); i++)
            {
                wxString value = values[i];
                wxCSSPropertyParser parser(value);
                wxArrayString propValues;
                // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
                if (parser.GetFirstAlternativePropertyValues(value, propValues) > 0)
                {
                    // Each property may have multiple values, e.g. a sound before and after the element.
                    if ((propValues.GetCount() == 0) || (propValues.GetCount() > 1 && propValues[1] != wxT("null")))
                    {
                        // Get the second value of a possible pair, or the first if only
                        // one was specified.
                        wxString val = propValues[propValues.GetCount() == 0 ? 0 : 1];
                        if (val.Find(wxT("ms")) != wxNOT_FOUND)
                            totalMs += wxAtoi(val);
                        else if (val.Find(wxT("s")) != wxNOT_FOUND)
                            totalMs += wxAtoi(val) * 1000;
                    }
                }
            }

            if (totalMs > 0)
                str << wxT(" [[slnc ") << totalMs << wxT("]] ");
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::Emphasis))
        {
            if (speechProperties.m_emphasis == wxT("moderate") || speechProperties.m_emphasis == wxT("strong"))
            {
                str << wxT(" [[emph -]]");
            }
            else if (speechProperties.m_emphasis == wxT("reduced"))
            {
                str << wxT(" [[emph +]]");
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::SayAs))
        {
            if (((speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out")) && ShouldEmulate(wxT("say-as.characters"))) ||
                (speechProperties.m_sayAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits"))) ||
                (speechProperties.m_sayAs == wxT("telephone") && ShouldEmulate(wxT("say-as.telephone")))
                )
            {
                EndIgnoreText();
                str << TransformSayAs(m_savedText, speechProperties.m_sayAs, false /* no XML */);
            }
            if (speechProperties.m_sayAs == wxT("digits"))
            {
                str << wxT(" [[nmbr NORM]]");
            }
            else if (speechProperties.m_sayAs == wxT("characters") || speechProperties.m_sayAs == wxT("spell-out"))
            {
                str << wxT(" [[char NORM]]");
            }
        }

        if (speechProperties.Has(wxRichTextSpeechProperties::SpeakAs) && !speechProperties.Has(wxRichTextSpeechProperties::SayAs))
        {
            if ((speechProperties.m_speakAs == wxT("spell-out") && ShouldEmulate(wxT("say-as.characters"))) ||
                (speechProperties.m_speakAs == wxT("digits") && ShouldEmulate(wxT("say-as.digits")))
                )
            {
                EndIgnoreText();
                str << TransformSayAs(m_savedText, speechProperties.m_speakAs, false /* no XML */);
            }
            else if (speechProperties.m_speakAs == wxT("normal"))
            {
            }
            else if (speechProperties.m_speakAs == wxT("spell-out"))
            {
                str << wxT(" [[char NORM]]");
            }
            else if (speechProperties.m_speakAs == wxT("digits"))
            {
                str << wxT(" [[nmbr NORM]]");
            }
            else if (speechProperties.m_speakAs == wxT("literal-punctuation"))
            {
            }
            else if (speechProperties.m_speakAs == wxT("no-punctuation"))
            {
            }
        }
    }

    return true;
}

// Emit bookmark
bool wxRichTextSSMLHandler::EmitBookmark(const wxString& id1, wxString& str, bool start)
{
    wxString id(id1);
    MakeBookmarkValid(id);

    if (GetSpeechFormat() == Format_SSML)
    {
        if (start)
            str << wxT("<mark name=\"") << id << wxT("\">");
        else
            str << wxT("</mark>");
    }
    else if (GetSpeechFormat() == Format_SAPI)
    {
        if (start)
            str << wxT("<bookmark mark=\"") << id << wxT("\"/>");
    }
    return true;
}

// A handler called by richtexthtml_properties.cpp when processing tag such as span, div, etc.
wxString wxRichTextSSMLHandler::GenerateSSMLTagStart(const wxRichTextHTMLElementTemplate* templ, wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, bool emitId)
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
    if (emitId && !RichTextUtilities::GetId(richObj).IsEmpty())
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

// This overrides the HTML handler implementation, and adds a layer of processing
// that takes into account the selected speech engine.
bool wxRichTextSSMLHandler::GetValidPhonemes(const wxString& phonemeValue, const wxString& alphabetValue,
        wxArrayString& phonemes, wxArrayString& alphabets)
{
    wxRichTextHTMLAdvHandler::GetValidPhonemes(phonemeValue, alphabetValue, phonemes, alphabets);

    if (phonemes.GetCount() > 0 && GetTextToSpeech() && (phonemes.GetCount() == alphabets.GetCount()))
    {
        wxArrayString newPhonemes, newAlphabets;

        size_t i;
        for (i = 0; i < phonemes.GetCount(); i++)
        {
            if (MatchesSpeechEngineAlphabets(alphabets[i], GetTextToSpeech()))
            {
                wxString strPhonemes = phonemes[i];
                wxString strAlphabet = alphabets[i];
                // Hack to get CereVoice phonemes into correct form. Check if it works for SAPI.
                if (strAlphabet.Lower().Matches(wxT("*cerevoice*")))
                    strPhonemes.Replace(wxT("_"), wxT(" "));
                newPhonemes.Add(strPhonemes);
                newAlphabets.Add(strAlphabet);
            }
        }

        phonemes = newPhonemes;
        alphabets = newAlphabets;
    }

    return phonemes.GetCount() > 0;
}

// Returns true if this alphabet matches one in the current speech engine.
bool wxRichTextSSMLHandler::MatchesSpeechEngineAlphabets(const wxString& alphabet, wxTextToSpeech* tts)
{
    if (!tts)
        return true;

    wxArrayString ttsSupportedAlphabets = DataUtilities::StringToArray(tts->GetSupportedAlphabets(), wxT(","));
    size_t j;
    for (j = 0; j < ttsSupportedAlphabets.GetCount(); j++)
    {
        wxString ttsAlphabet(ttsSupportedAlphabets[j]);
        if ((alphabet == ttsAlphabet) || alphabet.Matches(ttsAlphabet))
        {
            return true;
        }
    }

    return false;
}

// Find matching actual voice, given specified voice.
wxString wxRichTextSSMLHandler::FindMatchingVoice(const wxString& voice, wxTextToSpeech* tts)
{
    wxArrayString voices = tts->GetAvailableVoices();
    if (voices.Index(voice) != wxNOT_FOUND)
        return voice;

    wxString lowerCaseVoice(voice.Lower());
    if (lowerCaseVoice.Find(wxT("*")) == wxNOT_FOUND && lowerCaseVoice.Find(wxT("?")) == wxNOT_FOUND)
        lowerCaseVoice = wxString(wxT("*")) + lowerCaseVoice + wxT("*");

    // We have specified an abbreviated form of the name.
    size_t i;
    for (i = 0; i < voices.GetCount(); i++)
    {
        wxString v(voices[i].Lower());
        if (v.Matches(lowerCaseVoice))
            return voices[i];
    }

    // Say our available voices are Heather, Jack but we have specified a longer, SAPI name
    // such as CereVoice Jack - English (England). We want to find a substring within our
    // specified name.
    for (i = 0; i < voices.GetCount(); i++)
    {
        if (voice.Find(voices[i]) != wxNOT_FOUND)
            return voices[i];
    }

    // If all else fails, hope that the system sorts it out.
    return voice;
}

// Parse absolute  or relative value
bool wxRichTextSSMLHandler::ParseAbsoluteOrRelativeValue(const wxString& value, bool& isRelative, bool& isPositive, wxString& number, wxString& units)
{
    isRelative = false;
    isPositive = true;
    number = wxEmptyString;
    units = wxEmptyString;

    wxString value1(value);
    value1.Trim(true); value1.Trim(false);
    if (value1.IsEmpty())
        return false;
    if (value1[0] == wxT('-'))
    {
        isRelative = true;
        isPositive = false;
        value1 = value1.Mid(1);
    }
    else if (value1[0] == wxT('+'))
    {
        isRelative = true;
        isPositive = true;
        value1 = value1.Mid(1);
    }

    size_t i;
    for (i = 0; i < value1.Length(); i++)
    {
        if (value1[i] == wxT('.') || wxIsdigit(value1[i]))
        {
            number << value1[i];
        }
        else
        {
            units = value1.Mid(i);
        }
    }

    if (!number.IsEmpty() && isRelative && !isPositive)
        number = wxString(wxT("-")) + number;

    units.Trim(true);
    units.Trim(false);

    return !number.IsEmpty();
}

// Split into separate characters
wxString wxRichTextSSMLHandler::SeparateCharacters(const wxString& str)
{
    wxString s;
    int len = str.Length();
    int i;
    for (i = 0; i < len; i++)
    {
        wxChar ch = str[i];
        s << ch;
        if (i < (len-1))
            s << wxT(" ");
    }
    // Make upper case: more likely to spell out?
    return s.Upper();
}

// Convert text as per appropriate say-as mode, and also convert to XML.
wxString wxRichTextSSMLHandler::TransformSayAs(const wxString& text1, const wxString& mode, bool xml)
{
    wxString text(text1);
    if (mode == wxT("telephone"))
    {
        size_t i;
        for (i = 0; i < text.Length(); i++)
        {
            if (!wxIsdigit(text[i]))
                text[i] = wxT(' ');
        }
#if 0
        text.Replace(wxT("("), wxEmptyString);
        text.Replace(wxT(")"), wxT(" "));
        text.Replace(wxT("-"), wxT(" "));
        // More?
#endif
    }
    if (mode == wxT("digits") || mode == wxT("characters") || mode == wxT("spell-out") || mode == wxT("telephone"))
    {
        text = SeparateCharacters(text);
    }
    if (mode == wxT("telephone"))
    {
        text.Trim(true); text.Trim(false);
        // Insert pauses
        text.Replace(wxT("  "), wxT(", "));
        text.Replace(wxT(", ,"), wxT(", "));
        text.Replace(wxT("  "), wxT(" "));
        text.Replace(wxT("  "), wxT(" "));
        text.Trim(true); text.Trim(false);
    }

    if (xml)
        DataUtilities::ConvertTextToHTML(text);
    return text;
}

// Is this emulation supported? Pass e.g. say-as, say-as.characters.
// If we pass say-as.characters, and we have specified say-as in the emulation
// options, then it should match.
bool wxRichTextSSMLHandler::ShouldEmulate(const wxString& keyword) const
{
    wxString emulation;
    if (GetTextEnhancementProperties().HasProperty(wxSSML_EMULATION_OPTIONS))
        emulation = GetTextEnhancementProperties().GetPropertyString(wxSSML_EMULATION_OPTIONS);
    if (emulation.IsEmpty() || emulation == wxT("(none)") || emulation == wxGetTranslation(wxT("none")))
        return false;
    if (emulation == wxT("(all)") || emulation == wxGetTranslation(wxT("all")))
        return true;

    wxArrayString allowedKeywords(DataUtilities::StringToArray(emulation, wxT(",")));
    wxArrayString targetKeywordArr(DataUtilities::StringToArray(keyword, wxT(".")));
    size_t i;
    for (i = 0; i < allowedKeywords.GetCount(); i++)
    {
        wxString allowedKeyword(allowedKeywords[i]);
        wxArrayString allowedKeywordArr(DataUtilities::StringToArray(allowedKeyword, wxT(".")));
        if (allowedKeywordArr.GetCount() <= targetKeywordArr.GetCount())
        {
            int matchCount = 0;
            size_t j;
            for (j = 0; j < allowedKeywordArr.GetCount(); j++)
            {
                if (allowedKeywordArr[j] == targetKeywordArr[j])
                    matchCount ++;
            }
            if ((matchCount > 0) && (matchCount == (int)allowedKeywordArr.GetCount()))
                return true;
        }
    }
    return false;
}

// wxRichTextSpeechProperties

void wxRichTextSpeechProperties::Copy(const wxRichTextSpeechProperties& props)
{
    m_voice = props.m_voice;
    m_rest = props.m_rest;
    m_cue = props.m_cue;
    m_pause = props.m_pause;
    m_speed = props.m_speed;
    m_volume = props.m_volume;
    m_pitch = props.m_pitch;
    m_pitchContour = props.m_pitchContour;
    m_language = props.m_language;
    m_emphasis = props.m_emphasis;
    m_emotion = props.m_emotion;
    m_gesture = props.m_gesture;
    m_phonemes = props.m_phonemes;
    m_flags = props.m_flags;
    m_alphabet = props.m_alphabet;
    m_speakAs = props.m_speakAs;
    m_sayAs = props.m_sayAs;
    m_sayAsFormat = props.m_sayAsFormat;
    m_sayAsDetail = props.m_sayAsDetail;
    m_variant = props.m_variant;
    m_alias = props.m_alias;
    m_sentence = props.m_sentence;
}

bool wxRichTextSpeechProperties::operator==(const wxRichTextSpeechProperties& props) const
{
    if (m_flags != props.m_flags)
        return false;

    return (
        m_voice == props.m_voice &&
        m_rest == props.m_rest &&
        m_cue == props.m_cue &&
        m_pause == props.m_pause &&
        m_speed == props.m_speed &&
        m_volume == props.m_volume &&
        m_pitch == props.m_pitch &&
        m_pitchContour == props.m_pitchContour &&
        m_language == props.m_language &&
        m_emphasis == props.m_emphasis &&
        m_emotion == props.m_emotion &&
        m_gesture == props.m_gesture &&
        m_phonemes == props.m_phonemes &&
        m_alphabet == props.m_alphabet &&
        m_speakAs == props.m_speakAs &&
        m_sayAs == props.m_sayAs &&
        m_sayAsFormat == props.m_sayAsFormat &&
        m_sayAsDetail == props.m_sayAsDetail &&
        m_alias == props.m_alias &&
        m_sentence == props.m_sentence &&
        m_variant == props.m_variant
    );
}

void wxRichTextSpeechProperties::Merge(const wxRichTextSpeechProperties& props)
{
    if (props.Has(Voice))
    {
        m_voice = props.m_voice;
        SetFlag(Voice);
    }

    if (props.Has(Rest))
    {
        m_rest = props.m_rest;
        SetFlag(Rest);
    }

    if (props.Has(Cue))
    {
        m_cue = props.m_cue;
        SetFlag(Cue);
    }

    if (props.Has(Pause))
    {
        m_pause = props.m_pause;
        SetFlag(Pause);
    }

    if (props.Has(Speed))
    {
        m_speed = props.m_speed;
        SetFlag(Speed);
    }

    if (props.Has(Volume))
    {
        m_volume = props.m_volume;
        SetFlag(Volume);
    }

    if (props.Has(Pitch))
    {
        m_pitch = props.m_pitch;
        SetFlag(Pitch);
    }

    if (props.Has(PitchContour))
    {
        m_pitchContour = props.m_pitchContour;
        SetFlag(Pitch);
    }

    if (props.Has(Language))
    {
        m_language = props.m_language;
        SetFlag(Language);
    }

    if (props.Has(Emphasis))
    {
        m_emphasis = props.m_emphasis;
        SetFlag(Emphasis);
    }

    if (props.Has(Emotion))
    {
        m_emotion = props.m_emotion;
        SetFlag(Emotion);
    }

    if (props.Has(Gesture))
    {
        m_gesture = props.m_gesture;
        SetFlag(Gesture);
    }

    if (props.Has(Phonemes))
    {
        m_phonemes = props.m_phonemes;
        SetFlag(Phonemes);
    }

    if (props.Has(Alphabet))
    {
        m_alphabet = props.m_alphabet;
        SetFlag(Alphabet);
    }

    if (props.Has(SpeakAs))
    {
        m_speakAs = props.m_speakAs;
        SetFlag(SpeakAs);
    }

    if (props.Has(SayAs))
    {
        m_sayAs = props.m_sayAs;
        SetFlag(SayAs);
    }

    if (props.Has(SayAsFormat))
    {
        m_sayAsFormat = props.m_sayAsFormat;
        SetFlag(SayAsFormat);
    }

    if (props.Has(SayAsDetail))
    {
        m_sayAsDetail = props.m_sayAsDetail;
        SetFlag(SayAsDetail);
    }

    if (props.Has(Variant))
    {
        m_variant = props.m_variant;
        SetFlag(Variant);
    }

    if (props.Has(Alias))
    {
        m_alias = props.m_alias;
        SetFlag(Alias);
    }

    if (props.Has(Sentence))
    {
        m_sentence = props.m_sentence;
        SetFlag(Alias);
    }
}

bool wxRichTextSpeechProperties::IsEmpty() const
{
    return m_flags == 0;
}

#endif
    // wxHAVE_RICHTEXT2
