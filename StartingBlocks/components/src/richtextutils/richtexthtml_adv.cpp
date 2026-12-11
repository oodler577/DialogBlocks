/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthtml_adv.cpp
// Purpose:     Advanced HTML I/O for wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2005-09-30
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

#if wxUSE_RICHTEXT

#include "richtextutils/richtexthtml_adv.h"
#include "fileutils/fileutils.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/sstream.h"
#include "imageutils/imageblock.h"
#include "imageutils/imageutils.h"
#include "datautils/datautils.h"
#include "uiutils/progressnotifier.h"
#include "epubutils/epub_utils.h"
#include "wx/fontenum.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

WX_DEFINE_OBJARRAY(wxHtmlRichTextAttrArray)

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtexthtmlobject.h"
#endif

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtexthtml_properties.h"
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawinginfo.h"
#include "richtextutils/richtextssml.h"
#endif

// If this is 1, add an id to the container instead of using a separate a tag, where
// possible.
#define wxUSE_IDS_FOR_BOOKMARKS_WHERE_POSSIBLE 1

static wxString wxToCLocale(const wxString& str)
{
    wxString str2(str);
    str2.Replace(wxT(","), wxT("."));
    return str2;
}

// wxHTML entities conversion doesn't do correct conversion to Unicode
// for numerical entities, so do it here.
int wxConvertNumericEntityToUnicode(const wxString& entity);
int wxConvertNumericEntityToUnicode(int entity);

IMPLEMENT_DYNAMIC_CLASS(wxRichTextHTMLAdvHandler, wxRichTextFileHandler)

int wxRichTextHTMLAdvHandler::sm_fileCounter = 1;
int wxRichTextHTMLAdvHandler::sm_paragraphStyleCounter = 1;
int wxRichTextHTMLAdvHandler::sm_characterStyleCounter = 1;
wxRichTextStringHashMap wxRichTextHTMLAdvHandler::sm_usedFonts;

wxRichTextStringHashMap* wxRichTextHTMLAdvHandler::sm_abbreviatedStyleHashMap;
int wxRichTextHTMLAdvHandler::sm_styleSheetOptimizationOptions = 0;

wxRichTextHTMLAdvHandler::wxRichTextHTMLAdvHandler(const wxString& name, const wxString& ext, int type)
    : wxRichTextFileHandler(name, ext, type), m_buffer(NULL), m_font(false)
{
    Init();
}

wxRichTextHTMLAdvHandler::~wxRichTextHTMLAdvHandler()
{
#if wxRICHTEXT_HANDLER_PARSE_CSS
    delete m_cssStyleSheet;
#endif
}

void wxRichTextHTMLAdvHandler::Init()
{
#if 0
    // From winpars.cpp
    int size = 10;
    m_fontSizeMapping.Add(int(size * 0.75));
    m_fontSizeMapping.Add(int(size * 0.83));
    m_fontSizeMapping.Add(size);
    m_fontSizeMapping.Add(int(size * 1.2));
    m_fontSizeMapping.Add(int(size * 1.44));
    m_fontSizeMapping.Add(int(size * 1.73));
    m_fontSizeMapping.Add(int(size * 2));
#else
    // From http://www.freewebmasterhelp.com/tutorials/html-basics/2
    m_fontSizeMapping.Add(8);
    m_fontSizeMapping.Add(10);
    m_fontSizeMapping.Add(12);
    m_fontSizeMapping.Add(14);
    m_fontSizeMapping.Add(18);
    m_fontSizeMapping.Add(24);
    m_fontSizeMapping.Add(36);
#if 0
    m_fontSizeMapping.Add(6);
    m_fontSizeMapping.Add(9);
    m_fontSizeMapping.Add(12);
    m_fontSizeMapping.Add(16);
    m_fontSizeMapping.Add(22);
    m_fontSizeMapping.Add(30);
    m_fontSizeMapping.Add(96);
#endif
#endif

    m_addHardSpaceToBlankParagraphs = true;
    m_usePercentageDimensionForImages = true;
    m_eolMode = wxEOL_NATIVE;
    m_rtlMode = false;
    m_flattenImages = false;
    //m_useRelativeDimensions = false;
    m_useDivForParagraphs = false;
    m_writeSelectors = false;
    m_fontUnits = DIMENSION_UNITS_EM;
    m_dimensionUnits = DIMENSION_UNITS_DEFAULT;
    m_paragraphDimensionUnits = DIMENSION_UNITS_DEFAULT;
    m_emMMScaleFactor = 0.2;
    m_emPointScaleFactor = 12.0;
    m_customPPI = -1;
    m_ppi = 0;
    m_fontPixelScale = 1.0;
    m_textSizeAdjustment = 0;
    m_jpegImageQuality = 80;
    m_internalReferenceCount = 0;
    //m_suppressBookmarkOutput = false;
    m_preserveGIFImages = false;
    m_convertGIFImagesToPNG = false;
    m_recompressJPEGImages = false;
    m_useSpecifiedImageFilenames = false;
    m_keepLocalImageFilenames = false;
    m_convertBarToEmDash = false;
    m_convertNonBreakingHyphenToHyphen = false;
    m_insertThinSpacesAroundPunctuation = false;
    m_thinSpaceEntity = wxT("&thinsp;");
    m_vetoEntities = false;
    m_emulateSmallCaps = false;
    m_overrideHeadingStyles = true;
    m_widowControl = -1;
    m_orphanControl = -1;
    m_parseTables = false;
    m_emulateBoxesWithTables = false;
    m_useMinSizeForCells = true;
    m_useDefaultListIndentation = false;

    m_emitTableHeadersAndFooters = false;

    m_epubVersion = 200;
    m_htmlVersion = 4;
    m_dtbVersion = -1;
    m_relaxedHTMLVersion = -1;
    m_generateObsoleteCSSProperties = false;
    m_useXHTML = true;
    m_injectSSML = false;
    m_pageBreakSpacingFix = 0;
    // Is probably more reliable to use page-break-after
    m_pageBreakProperty = wxT("page-break-after");

    m_importImages = true;
    m_maxImageWidth = 800;
    m_maxImageHeight = -1;
    m_maxImageWidthForOptimization = 800;
    m_maxImageWidthPercentage = false;
    //m_limitImagesToViewerSize = false;
    m_estimatedBulletWidth = 50;

    m_allowedParagraphAttributes = wxTEXT_ATTR_ALL;
    m_allowedCharacterAttributes = wxTEXT_ATTR_ALL;

    m_allowListItemValueAttribute = true;
    m_allowRelativePositions = true;

    m_allowGenericFontNames = true;

    m_preformattedStyle = wxT("*Preformatted*");
    m_blockquoteStyle = wxEmptyString;
    m_codeStyle = wxT("Code*");

#if wxRICHTEXT_HANDLER_PARSE_CSS
    m_cssStyleSheet = NULL;
#endif
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
    m_specialObjectTemplates = NULL;
#endif

    //m_convertToFirstIndentLineStyle = wxT("TOC*");
    m_convertToFirstIndentLineStyle = wxEmptyString;
    m_headingStylePrefix = wxT("Heading");
    m_progressNotifier = NULL;
    m_preformatted = 0;
    m_imageFileTable = NULL;
    m_useSVGAlternatives = false;
    m_softHyphenationTable = NULL;
    m_abbreviationTable = NULL;
    m_guillemetMode = GuillemetMode_None;
    m_tableRowBlockThreshold = 10;
    m_boxWordBlockThreshold = 200;
    m_avoidBreaksInTables = false;
    m_tableCounter = 0;
    m_fontSubstitutionTable = NULL;
    m_fontSubstitutionMethod = FontSubstitution_IfFontNotFound;

    m_externalLinkTarget = wxEmptyString;
}

void wxRichTextHTMLAdvHandler::Reset()
{
    //// *** For loading ***

    m_internalReferenceCount = 0;

#if wxRICHTEXT_HANDLER_PARSE_CSS
    if (m_cssStyleSheet)
        delete m_cssStyleSheet;
    m_cssStyleSheet = NULL;;
#endif

    ClearLog();

    // To speed up searching for classes already found
    m_paraClassesEncountered.Clear();
    m_charClassesEncountered.Clear();
    m_paraStylesEncountered.Clear();
    m_charStylesEncountered.Clear();

    //// *** For saving ***

    m_font = false;
    
    m_pageBreaks.Clear();

    // Let's eliminate duplicate bookmarks for the whole file, not just within each paragraph.
    m_paragraphBookmarks.Clear();

    m_objectTagStack.Clear();
    m_objectTagIdStack.Clear();
    
    ClearTemporaryImageLocations();

    //// *** For loading and saving ***

    m_preformatted = 0;
    m_tableCounter = 0;

    m_usedIds.Clear();

    ClearEpubProperties();
}

/// Can we handle this filename (if using files)? By default, checks the extension.
bool wxRichTextHTMLAdvHandler::CanHandle(const wxString& filename) const
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    return (ext.Lower() == wxT("html") || ext.Lower() == wxT("htm"));
}

bool wxRichTextHTMLAdvHandler::ApplyURLToParagraph(wxRichTextParagraph* para, const wxString& url)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = wxDynamicCast(node->GetData(), wxRichTextObject);
        obj->GetAttributes().SetURL(url);
        node = node->GetNext();
    }

    return true;
}

bool wxRichTextHTMLAdvHandler::MakeBookmarkValid(wxString& bookmark)
{
    return wxMakeBookmarkValid(bookmark);
}

// Determines which max dimension should get priority, and returns new width and height
bool wxRichTextHTMLAdvHandler::ScaleImageSize(int maxImageWidth, int maxImageHeight, int& imageWidth, int& imageHeight)
{
    if (maxImageWidth <= 0 && maxImageHeight <= 0)
        return false;

    // Don't scale if we have a very small width or height - could be a rule.
    if (imageWidth <= 5 || imageHeight <= 5)
        return false;

    if (maxImageWidth > 0 && maxImageHeight <= 0 && imageWidth > maxImageWidth)
    {
        int newWidth = maxImageWidth;
        int newHeight = int(0.5 + (double(imageHeight) * double(newWidth) / double(imageWidth)));

        imageWidth = newWidth;
        imageHeight = newHeight;

        return true;
    }
    else if (maxImageHeight > 0 && maxImageWidth <= 0 && imageHeight > maxImageHeight)
    {
        int newHeight = maxImageHeight;
        int newWidth = int(0.5 + (double(imageWidth) * double(newHeight) / double(imageHeight)));

        imageWidth = newWidth;
        imageHeight = newHeight;

        return true;
    }
    else if (maxImageHeight > 0 && maxImageWidth > 0)
    {
        // Both specified

        int newWidth = imageWidth;
        int newHeight = imageHeight;

        if (imageWidth > maxImageWidth)
        {
            newWidth = maxImageWidth;
            newHeight = int(0.5 + (double(imageHeight) * double(newWidth) / double(imageWidth)));
        }

        if (newHeight > maxImageHeight)
        {
            newHeight = maxImageHeight;
            newWidth = int(0.5 + (double(imageWidth) * double(newHeight) / double(imageHeight)));
        }

        // Don't scale if we reduced the image to nothing
        if (newWidth <= 0 || newHeight <= 0)
            return false;

        if (imageWidth != newWidth || imageHeight != newHeight)
        {
            imageWidth = newWidth;
            imageHeight = newHeight;
            return true;
        }
        else
            return false; // no scaling necessary
    }
    else
        return false;
}

#if wxUSE_STREAMS
bool wxRichTextHTMLAdvHandler::DoLoadFile(wxRichTextBuffer *buffer, wxInputStream& stream)
{
    buffer->ResetAndClearCommands();
    buffer->Clear();

    Reset();

    m_buffer = buffer;

    wxString encoding(wxT("UTF-8"));

#if !wxUSE_UNICODE && wxUSE_INTL
    encoding = wxLocale::GetSystemEncodingName();
#endif

    if (!GetEncoding().IsEmpty())
        encoding = GetEncoding();

    wxRichTextHTMLParseData parseData;
    wxRichTextHTMLGlobalParseData globalParseData;

    InitGlobalParseData(globalParseData);

    wxRichTextStyleSheet originalStyleSheet;

    wxASSERT(buffer->GetStyleSheet() != NULL);

    // Make a copy of the default styles and add them later if they're not
    // already in the style sheet.
    //wxRichTextStyleSheet originalStyleSheet;
    if (buffer->GetStyleSheet())
    {
        originalStyleSheet = *(buffer->GetStyleSheet());
        buffer->GetStyleSheet()->DeleteStyles();

        // Add back list styles since we'll need them when creating list styles
        // modified by CSS.
        size_t i;
        for (i = 0; i < originalStyleSheet.GetListStyleCount(); i++)
            buffer->GetStyleSheet()->AddListStyle(new wxRichTextListStyleDefinition(* (originalStyleSheet.GetListStyle(i))));
    }

    if (!Notify(_("Parsing file")))
        return false;

    if (globalParseData.parser.ParseStream(stream, encoding))
    {
#if wxRICHTEXT_HANDLER_PARSE_CSS
        if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
            ProcessCSS(globalParseData.parser, buffer->GetStyleSheet());
        else
        {
            // Need this to stop crashes
            if (!m_cssStyleSheet)
                m_cssStyleSheet = wxSimpleHtmlStyleSheet::CreateStandardSheet();
        }
#endif

#ifdef wxHAVE_RICHTEXT2
        // Assign levels to the open and close tags so we can
        // handle nested objects.
        wxSimpleHtmlRecursionHelper recursionHelper;
        recursionHelper.AssignLevels(& globalParseData.parser);
#endif

        wxSimpleHtmlTag* tag = globalParseData.parser.GetTopLevelTag()->GetChildren();

        ParseMain(& tag, wxEmptyString, 0, parseData, globalParseData, originalStyleSheet, buffer, buffer);
    }
    else
        return false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextDrawingContext context(buffer);
    context.EnableVirtualAttributes(false);
    buffer->Defragment(context);
#else
    buffer->Defragment();
#endif

#ifdef wxHAVE_RICHTEXT2
    // Check if we need to remove the outer box since InDesign can leave the whole thing in a frame.
    if (buffer->GetChildCount() == 1)
    {
        wxRichTextParagraph* para = RichTextUtilities::GetFirstParagraph(*buffer);
        if (para)
        {
            wxRichTextBox* box = RichTextUtilities::FindSingleBox(para);
            if (box)
            {
                RichTextUtilities::RemoveBox(box);
            }
        }
    }
#endif

    // Process the buffer to set appropriate styles

    Notify(_("Cleaning up buffer and styles"));

#ifdef wxHAVE_RICHTEXT2
    // Remove any margins, padding and borders from paragraph styles, since we can't edit them
    // currently, so it would be inappropriate to leave them in.
    size_t i;
    for (i = 0; i < buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = buffer->GetStyleSheet()->GetParagraphStyle(i);
        def->GetStyle().GetTextBoxAttr().Reset();
    }
#endif

    if (buffer->GetStyleSheet())
    {
        RichTextUtilities::EnsureEssentialAttributesSet(buffer->GetStyleSheet());

        // Add in default styles we had originally
        RichTextUtilities::MergeStyleSheets(& originalStyleSheet, buffer->GetStyleSheet(), false /* don't override existing */,
            false, false);
    }

    int paraNumberAfterHeading = 0;
    {
        wxRichTextIterator it(buffer);
        
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            wxASSERT (para != NULL);

            wxRichTextCompositeObject* container = wxDynamicCast(para->GetParent(), wxRichTextCompositeObject);

            if (!globalParseData.firstParaStyle.IsEmpty() && !globalParseData.otherParaStyle.IsEmpty())
            {
                if (para)
                {
                    if (!para->GetAttributes().HasParagraphStyleName())
                        para->GetAttributes().SetParagraphStyleName(globalParseData.otherParaStyle);
                    
                    wxString styleName = para->GetAttributes().GetParagraphStyleName();
                    
                    if (styleName.Find(wxT("Heading")) == 0)
                    {
                        paraNumberAfterHeading = 0;
                    }
                    else
                    {
                        //if (!para->GetAttributes().HasParagraphStyleName())
                        {
                            if (paraNumberAfterHeading == 0)
                                para->GetAttributes().SetParagraphStyleName(globalParseData.firstParaStyle);
                            else
                                para->GetAttributes().SetParagraphStyleName(globalParseData.otherParaStyle);
                        }
                        
                        paraNumberAfterHeading ++;
                    }
                }
            }

            // Clean up spaces and empty paragraphs
            if (para)
            {
                wxRichTextObjectList::compatibility_iterator firstChildNode = para->GetChildren().GetFirst();
                wxRichTextObjectList::compatibility_iterator lastChildNode = para->GetChildren().GetLast();
                wxRichTextPlainText* firstObj = firstChildNode ? wxDynamicCast(firstChildNode->GetData(), wxRichTextPlainText) : NULL;
                wxRichTextPlainText* lastObj = lastChildNode ? wxDynamicCast(lastChildNode->GetData(), wxRichTextPlainText) : NULL;
                if (firstObj)
                {
                    wxString text = firstObj->GetText();
                    text.Trim(false);
                    if (text.Length() != firstObj->GetText().Length())
                        firstObj->SetText(text);
                }
                if (lastObj)
                {
                    wxString text = lastObj->GetText();
                    text.Trim(true);
                    if (text.Length() != lastObj->GetText().Length())
                        lastObj->SetText(text);
                }

                bool dontDeleteThis = false;

                // Delete break in otherwise empty paragraph, since it may be an artefact of importing/pasting.
                // Evernote inserts a break in an empty paragraph.
                if (firstObj && firstObj == lastObj && firstObj->GetText().Length() == 1 && firstObj->GetText()[0] == wxRichTextLineBreakChar)
                {
                    firstObj->SetText(wxString());
                    dontDeleteThis = true;
                }

                // If empty paragraph, and there are other paragraphs in the container, delete it
                if (container && firstObj && lastObj && (firstObj == lastObj) && (firstObj->GetText().Length() == 0) && (container->GetChildren().GetCount() > 1) &&
                    !firstObj->GetAttributes().HasURL() /* don't delete zero-length bookmarks, we may need them */ &&
                    !dontDeleteThis)
                {
                    if (!m_pageBreaks.Find(para))
                    {
                        it.DeleteCurrentParagraph();
                    }
                }
            }

            it.NextParagraph();
        }
    }

    m_buffer = NULL;

    return true;
}

bool wxRichTextHTMLAdvHandler::ParseMain(wxSimpleHtmlTag** currentTag, const wxString& terminatingTag, int tagLevel,
    wxRichTextHTMLParseData& parseData, wxRichTextHTMLGlobalParseData& globalParseData, wxRichTextStyleSheet& originalStyleSheet, wxRichTextParagraphLayoutBox* container, wxRichTextBuffer* buffer)
{
    wxSimpleHtmlTag* tag = (*currentTag);

    while (tag)
    {
        if (!terminatingTag.IsEmpty() && !tag->IsOpen() && tag->NameIs(terminatingTag) && tag->GetLevel() == tagLevel)
        {
            CloseParagraph(& parseData.currentParagraph, container, true /* delete empty para */);

            (*currentTag) = tag;
            return true;
        }

        // Might have seen whitespace before a p and assumed there was content with no p, i.e. partial paragraph
        else if (tag->NameIs(wxT("body")))
        {
            if (m_buffer && tag->IsOpen())
                m_buffer->SetPartialParagraph(false);
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
        }

        else if (tag->NameIs(wxT("head")))
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
        }

        else if (tag->NameIs(wxT("html")))
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
        } else

#ifdef wxHAVE_RICHTEXT2
        if (tag->NameIs(wxT("meta")))
        {
            if (tag->IsOpen())
            {
                wxRichTextProperties properties;
                wxSimpleHtmlAttribute* attr = tag->GetFirstAttribute();
                while (attr)
                {
                    properties.GetProperties().Add(wxVariant(attr->GetValue(), attr->GetName()));
                    attr = attr->GetNextAttribute();
                }
                if (properties.GetCount() > 0)
                    GetMetadata().GetMetadata().Add(properties);
            }
        } else
#endif

        if (tag->NameIs(wxT("pre")))
        {
            // Lines in preformatted text are separated by line breaks and must be marked with the Preformatted style.
            if (tag->IsOpen())
            {
                wxSimpleHtmlParser::EatNewLineAfter(tag);
                NewParagraph(& parseData.currentParagraph, container, wxT("Preformatted"));
                AddOrDeferBookmark(tag, parseData);

                m_preformatted ++;
            }
            else
            {
                wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
                m_preformatted --;
                CloseParagraph(& parseData.currentParagraph, container, false);
            }
        }
        else if (tag->NameIs(wxT("dl")))
        {
            if (tag->IsOpen())
            {
                wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
                AddOrDeferBookmark(tag, parseData);
            }
            else if (tag->IsClose())
            {
                wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            }
        }
        else if ((tag->NameIs(wxT("ol")) || tag->NameIs(wxT("ul"))) && tag->IsOpen())
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            AddOrDeferBookmark(tag, parseData);

            wxString listStyleName;
#if wxRICHTEXT_HANDLER_PARSE_CSS && defined(wxHAVE_RICHTEXT2)
            if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
            {
                wxRichTextProperties properties;
                if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_ATTR_LIST_STYLE_NAME,
                    wxT("Normal"), wxEmptyString, /* override name */
                    listStyleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
                {
                }
            }
#endif

            parseData.currentListLevel ++;
            if ((int) parseData.listLevels.GetCount() <= parseData.currentListLevel)
            {
                parseData.listLevels.Add(0);
                parseData.listItemParaCount.Add(0);
                parseData.listTypes.Add(tag->GetName().Lower());
                parseData.listStyles.Add(listStyleName);
            }
            else
            {
                parseData.listLevels[parseData.currentListLevel] = 0;
                parseData.listItemParaCount[parseData.currentListLevel] = 0;
                parseData.listTypes[parseData.currentListLevel] = tag->GetName().Lower();
                parseData.listStyles[parseData.currentListLevel] = listStyleName;
            }
        }
        else if ((tag->NameIs(wxT("ol")) || tag->NameIs(wxT("ul"))) && tag->IsClose())
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            parseData.currentListLevel --;
            if (parseData.currentListLevel < -1)
                parseData.currentListLevel = -1;
        }
        else if (tag->NameIs(wxT("li")))
        {
            if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
            {
                // Remember that we should replace newlines with spaces if valid text.
                if (tag->IsOpen())
                    parseData.inParagraph ++;
                else
                    parseData.inParagraph --;
            }
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            if (parseData.currentListLevel >= 0 && tag->IsOpen())
            {
#if 0
                // TODO: how to process a class name in a li tag?
                wxString className;
                tag->GetAttributeValue(className, wxT("class"));
                ProcessMultipleClasses(className);
                if (!className.IsEmpty())
                {
                    // TODO: what?
                    int dummy = 0;
                    dummy ++;
                    wxString styleName;

                    if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_ATTR_PARAGRAPH_STYLE_NAME,
                        wxT("Normal"), wxEmptyString, /* override name */
                        styleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
                    {
                        paraStyleName = styleName;
                    }
                }
#endif

                wxString bookmark = ExtractBookmark(tag);
                if (!bookmark.IsEmpty())
                {
                    // Add as a bookmark lower down.
                    parseData.deferredBookmarks.Add(bookmark);
                }

                parseData.listLevels[parseData.currentListLevel] ++;
                parseData.listItemParaCount[parseData.currentListLevel] = 0;

                wxRichTextAttr paraAttr = GetListItemAttributes(parseData, buffer->GetStyleSheet(), globalParseData.defaultParaStyle);
                NewParagraph(& parseData.currentParagraph, container, paraAttr);

                ProcessDeferredBookmarks(parseData);

                // TODO We need to start creating a paragraph. How do we handle
                // the case when we will then get a <p>? Could have an array
                // recording whether we started a paragraph at this point.
            }
            else if (tag->IsClose())
            {
                NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
            }
        }
        else if (tag->NameIs(wxT("dd")) || tag->NameIs(wxT("dt")))
        {
            if (tag->IsOpen())
            {
                parseData.inParagraph ++;
                AddOrDeferBookmark(tag, parseData);

                wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
                NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
                ProcessDeferredBookmarks(parseData);
            }
            else
            {
                parseData.inParagraph --;
                NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
            }
        }
        else if (tag->NameIs(wxT("figure")))
        {
            if (tag->IsOpen())
            {
                parseData.inParagraph ++;
                AddOrDeferBookmark(tag, parseData);

                wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
                NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
                ProcessDeferredBookmarks(parseData);
            }
            else
            {
                parseData.inParagraph --;
                NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
            }
        }

#if 0
        else if (tag->NameIs(wxT("div")))
        {
            if (tag->IsOpen())
            {
                wxString bookmark = ExtractBookmark(tag);
                if (!bookmark.IsEmpty())
                {
                    // We have a lone bookmark that's not in a paragraph. Defer to the beginning of the next
                    // actual paragraph.
                    parseData.deferredBookmarks.Add(bookmark);
                }
                    
                wxString className;
                tag->GetAttributeValue(className, wxT("class"));
                    
                // Add class whether or not it's empty since we can't know that in the end tag
                parseData.divClassStack.Add(className);
            }
            else
            {
                if (parseData.divClassStack.GetCount() > 0)
                    parseData.divClassStack.RemoveAt(parseData.divClassStack.GetCount()-1);
            }
        }
#endif
        else if (tag->NameIs(wxT("center")))
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            if (tag->IsOpen())
            {
                parseData.divClassStack.Add(wxT("center"));
                NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
            }
            else
            {
                if (parseData.divClassStack.GetCount() > 0)
                    parseData.divClassStack.RemoveAt(parseData.divClassStack.GetCount()-1);
            }
        }
        else if ((tag->NameIs(wxT("p")) || tag->NameIs(wxT("div")) || tag->NameIs(wxT("blockquote"))) && tag->IsOpen())
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);

            wxString bookmark = ExtractBookmark(tag);
            wxString epubType, role;
            tag->GetAttributeValue(epubType, wxT("epub:type"));
            tag->GetAttributeValue(role, wxT("role"));

#ifdef wxHAVE_RICHTEXT2
            WXRICHTEXTPROPERTIES properties;
#endif

            wxString className;
            tag->GetAttributeValue(className, wxT("class"));

            // Used below to see whether need to create a new paragraph
            bool reusePara = false;
            if (tag->NameIs(wxT("p")))
            {
                // Check if we are following a <li> tag in which case, don't make a new paragraph
                wxSimpleHtmlTag* t = tag->GetPrevious(tag->GetParent());
                while (t)
                {
                    if (t->GetType() == wxSimpleHtmlTag_Text && t->GetText().IsEmpty())
                    {
                    }
                    else if (t->GetType() == wxSimpleHtmlTag_Open && t->GetName().Lower() == wxT("li"))
                    {
                        reusePara = true;

                        // Use the "li" class name if we don't have one for this paragraph
                        // BUG: will only work for the first paragraph after the <li>
                        wxString liClassName;
                        t->GetAttributeValue(liClassName, wxT("class"));
                        if (className.IsEmpty() && !liClassName.IsEmpty())
                            className = liClassName;

                        break;
                    }
                    else
                        break;

                    t = t->GetPrevious(tag->GetParent());
                }
            }

            ProcessMultipleClasses(className);

            if (tag->NameIs(wxT("div")) || tag->NameIs(wxT("blockquote")))
            {
                if (className.IsEmpty() && tag->NameIs(wxT("blockquote")))
                    className = wxT("blockquote");

                // Add class whether or not it's empty since we can't know that in the end tag
                parseData.divClassStack.Add(className);
            }

            wxString paraStyleName = globalParseData.defaultParaStyle;
            //Notify(wxString::Format(_("Processing paragraph %d"), parseData.paragraphCount));
            globalParseData.paragraphCount ++;
            parseData.inParagraph ++;

            wxString boxStyleName;

#if wxRICHTEXT_HANDLER_PARSE_CSS && defined(wxHAVE_RICHTEXT2)
            if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
            {
                wxString styleName;
                if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_ATTR_PARAGRAPH_STYLE_NAME,
                    wxT("Normal"), wxEmptyString, /* override name */
                    styleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
                {
                    paraStyleName = styleName;
                }

                if (tag->NameIs(wxT("div")))
                {
                    wxString tmpStyleName;
                    if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_BOX_ATTR_BOX_STYLE_NAME,
                        wxEmptyString, wxEmptyString, /* override name */
                        tmpStyleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
                    {
                        boxStyleName = tmpStyleName;
                    }
                }
            }
#endif

            if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && !HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
            {
                wxString className;
                tag->GetAttributeValue(className, wxT("class"));
                if (!className.IsEmpty())
                {
                    if (m_paraClassesEncountered.Index(className) == wxNOT_FOUND && !buffer->GetStyleSheet()->FindParagraphStyle(className))
                    {
                        if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && buffer->GetStyleSheet())
                        {
                            wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(className);
                            def->SetBaseStyle(wxT("Normal"));
                            buffer->GetStyleSheet()->AddParagraphStyle(def);
                        }
                            
                        m_paraClassesEncountered.Add(className);
                    }
                        
                    if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES))
                        paraStyleName = className;
                }
            }

            wxRichTextParagraphLayoutBox* actualContainer = container;
            bool processed = false;

#ifdef wxHAVE_RICHTEXT2
            // Try to detect a text box
            if (!boxStyleName.IsEmpty() && !paraStyleName.IsEmpty())
            {
                wxRichTextParagraphStyleDefinition* def = buffer->GetStyleSheet()->FindParagraphStyle(paraStyleName);
                wxRichTextBoxStyleDefinition* boxDef = buffer->GetStyleSheet()->FindBoxStyle(boxStyleName);
                if (def && boxDef)
                {
                    wxRichTextAttr defAttr = def->GetStyleMergedWithBase(buffer->GetStyleSheet());
                    wxRichTextAttr boxDefAttr = boxDef->GetStyleMergedWithBase(buffer->GetStyleSheet());
                    defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
                    if (!boxDefAttr.GetTextBoxAttr().GetBorder().IsDefault() ||
                        (boxDefAttr.GetTextBoxAttr().GetLeft().IsValid() && boxDefAttr.GetTextBoxAttr().GetTop().IsValid()) ||
                        (boxDefAttr.GetTextBoxAttr().GetWidth().IsValid() || boxDefAttr.GetTextBoxAttr().GetHeight().IsValid())
                        || (boxDefAttr.GetTextBoxAttr().HasFloatMode() && (boxDefAttr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT || boxDefAttr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT))
                        )
                    {
                        wxRichTextBox* box = new wxRichTextBox;
                        box->GetAttributes() = buffer->GetBasicStyle();
                        box->GetAttributes().GetTextBoxAttr() = boxDefAttr.GetTextBoxAttr();
                        if (boxDefAttr.HasBackgroundColour())
                            box->GetAttributes().SetBackgroundColour(boxDefAttr.GetBackgroundColour());

                        if (!epubType.IsEmpty())
                            box->GetProperties().SetProperty(wxT("Epub type"), epubType);
                        if (!role.IsEmpty())
                            box->GetProperties().SetProperty(wxT("Role"), role);

                        // ProcessElementStyle may communicate information that we can't represent in
                        // an attribute, such as centring implemented with auto margins.
                        if (properties.HasProperty(wxT("CentreElement")) && properties.GetPropertyBool(wxT("CentreElement")))
                            box->GetAttributes().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);

                        ApplyDefaultPaddingIfNecessary(box->GetAttributes());

                        if (!bookmark.IsEmpty())
                        {
                            // Add as a bookmark lower down.
                            parseData.deferredBookmarks.Add(bookmark);
                            bookmark = wxEmptyString;
                        }

                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                        {
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                            //NewParagraph(& parseData.currentParagraph, container, box->GetAttributes());
                            ProcessDeferredBookmarks(parseData);
                        }

                        // Just give the outer paragraph a simple style since all the found attributes
                        // should be applied to the box (unless we apply alignment).
                        parseData.currentParagraph->GetAttributes().SetParagraphStyleName(wxT("p"));

                        // At this point we know whether the table had a centre alignment. Convert to parent paragraph alignment
                        // since that's how it works in the Jutoh editor.
                        ApplyAlignmentToParentParagraph(box->GetAttributes(), parseData.currentParagraph, globalParseData);

                        wxASSERT(!box->GetAttributes().HasAlignment());

                        parseData.currentParagraph->AppendChild(box);

                        CloseParagraph(& parseData.currentParagraph, container, true /* delete para */);

                        // Create inner paragraph style

                        wxRichTextHTMLParseData newParseData;
                        newParseData.deferredBookmarks = parseData.deferredBookmarks;
                        parseData.deferredBookmarks.Clear();

                        actualContainer = box;

                        wxRichTextAttr innerAttr = defAttr;
                        innerAttr.GetTextBoxAttr().Reset();

                        wxAutomaticStylesHelperHTML helper(this);

                        bool createdNewStyle = false;
                        wxRichTextParagraphStyleDefinition* innerDef = helper.FindOrCreateAutoParagraphStyle(buffer->GetStyleSheet(), innerAttr, wxEmptyString, createdNewStyle);
                        innerAttr.SetParagraphStyleName(innerDef->GetName());
                        paraStyleName = innerDef->GetName();

                        // Let's assume lists start again within a box
#if 0
                        if (parseData.currentListLevel >= 0)
                        {
                            wxRichTextAttr paraAttr = GetListItemAttributes(parseData, buffer->GetStyleSheet(), paraStyleName);
                            NewParagraph(& newParseData.currentParagraph, actualContainer, paraAttr);
                        }
                        else
#endif
                        {
                            NewParagraph(& newParseData.currentParagraph, actualContainer, paraStyleName);
                        }
                        
                        ProcessDeferredBookmarks(newParseData);

                        wxString tagName = tag->GetName();
                        int tagLevel = tag->GetLevel();

                        // Go past the p/div
                        tag = tag->GetNext();

                        ParseMain(& tag, tagName, tagLevel, newParseData, globalParseData, originalStyleSheet, box, buffer);

                        // Go back so we can re-parse the </p> or </div>
                        if (tag)
                            tag = tag->GetPrevious(tag->GetParent());
                        CloseParagraph(& newParseData.currentParagraph, box, true /* delete para */);

                        wxASSERT(!box->GetAttributes().HasAlignment());
                    }
                }
            }
#endif
            if (!processed)
            {
                if (parseData.currentListLevel >= 0)
                {
                    parseData.listItemParaCount[parseData.currentListLevel] ++;

                    wxRichTextAttr paraAttr = GetListItemAttributes(parseData, buffer->GetStyleSheet(), paraStyleName);

                    if (parseData.listItemParaCount[parseData.currentListLevel] > 1 && paraAttr.HasBulletStyle())
                        paraAttr.SetBulletStyle(paraAttr.GetBulletStyle() | wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);

                    if (reusePara && parseData.currentParagraph)
                        parseData.currentParagraph->SetAttributes(wxMakeTextAttrEx(paraAttr, m_fontTable));
                    else
                        NewParagraph(& parseData.currentParagraph, actualContainer, paraAttr);
                }
                else
                {
                    NewParagraph(& parseData.currentParagraph, actualContainer, paraStyleName);
                }

#ifdef wxHAVE_RICHTEXT2
                if (!bookmark.IsEmpty())
                    parseData.currentParagraph->GetProperties().SetProperty(wxT("Id"), bookmark);
                if (!epubType.IsEmpty())
                    parseData.currentParagraph->GetProperties().SetProperty(wxT("Epub type"), epubType);
#else
                if (!bookmark.IsEmpty())
                {
                    // Add as a bookmark lower down.
                    parseData.deferredBookmarks.Add(bookmark);
                }
#endif

                ProcessDeferredBookmarks(parseData);
            }
        }
        else if ((tag->NameIs(wxT("p")) || tag->NameIs(wxT("div")) || tag->NameIs(wxT("blockquote"))) && tag->IsClose())
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);

            if (tag->NameIs(wxT("div")) || tag->NameIs(wxT("blockquote")))
            {
                if (parseData.divClassStack.GetCount() > 0)
                {
                    parseData.divClassStack.RemoveAt(parseData.divClassStack.GetCount()-1);

                    // We only do this if we know we had a matching open div;
                    // so we can ignore rogue close divs. However, we can't do this for
                    // real paragraphs because we don't currently track them as we do for divs.
                    if (parseData.inParagraph > 0)
                        parseData.inParagraph --;
                }
            }
            else
            {
                if (parseData.inParagraph > 0)
                    parseData.inParagraph --;
            }

            if (!parseData.applyBookmarkToNextParagraph.IsEmpty())
            {
                if (parseData.currentParagraph)
                    ApplyURLToParagraph(parseData.currentParagraph, parseData.applyBookmarkToNextParagraph);
                parseData.applyBookmarkToNextParagraph = wxEmptyString;
            }

            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
        }
        else if (tag->NameIs(wxT("br")))
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);

            if (tag->IsOpen())
            {
                bool isPageBreak = false;
#if wxRICHTEXT_HANDLER_PARSE_CSS
                if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
                {
                    wxString inlineStyleStr;
                    if (tag->GetAttributeValue(inlineStyleStr, wxT("style")))
                    {
                        wxRichTextAttr attr;
                        wxSimpleHtmlExtraCSSInfo extraInfo;
                        wxSimpleHtmlStyleSheet styleParser;
                        wxSimpleHtmlStyle style(wxT("anonymous"));
                        WXRICHTEXTPROPERTIES properties;
                        if (styleParser.ParseInlineStyle(& style, inlineStyleStr))
                        {
                            ConvertCSSToRichTextAttr(style, attr, extraInfo, properties);
                            if (attr.HasPageBreak())
                            {
                                // Would need to redo the paragraph style, so for now,
                                // don't store the page break; just make a note of where the
                                // break is.
                                //parseData.currentParagraph->GetAttributes().SetPageBreak(true);

                                isPageBreak = true;
                            }
                        }
                    }
                }
#endif
                CheckForPartialFragment(parseData);

                if (isPageBreak)
                {
                    wxString text;

                    if (!parseData.currentParagraph)
                    {
                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        ProcessDeferredBookmarks(parseData);
                        wxRichTextPlainText* textObj = NewText(parseData.currentParagraph, text);
                        wxUnusedVar(textObj);
                    }
                    m_pageBreaks.Append(parseData.currentParagraph);
                }
                else
                {
                    wxString text;
                    text += (wxChar) 29;

                    if (!parseData.currentParagraph)
                    {
                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        ProcessDeferredBookmarks(parseData);
                    }

                    wxRichTextPlainText* textObj = NewText(parseData.currentParagraph, text);
                    wxUnusedVar(textObj);
                }
            }
        }
        else if (tag->NameIs(wxT("title")))
        {
            if (tag->IsOpen())
                parseData.suppressText = true;
            else
                parseData.suppressText = false;
        }
        else if (tag->NameIs(wxT("script")))
        {
            if (tag->IsOpen())
                parseData.suppressText = true;
            else
                parseData.suppressText = false;
        }
        else if (tag->NameIs(wxT("h1")) || tag->NameIs(wxT("h2")) || tag->NameIs(wxT("h3")) || tag->NameIs(wxT("h4")) || tag->NameIs(wxT("h5")))
        {
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            wxString styleName = wxT("Heading ") + tag->GetName().Mid(1);
            if (tag->IsOpen())
            {
                parseData.inParagraph ++;
                    
                wxString bookmark = ExtractBookmark(tag);
                wxString epubType, role;
                tag->GetAttributeValue(epubType, wxT("epub:type"));
                tag->GetAttributeValue(role, wxT("role"));

#if wxRICHTEXT_HANDLER_PARSE_CSS
                if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
                {
                    WXRICHTEXTPROPERTIES properties;
                    wxString newStyleName;
                    // Use Heading N as base style so any new style has this
                    // at the beginning, indicating a heading to subsequent HTML
                    // generation. However, if a class attribute is present,
                    // we'll lose this base class name.
                    // What can we do?
                    // Either we try to rename the heading class to "Heading N ..."
                    // (which we can't because one class may be giving attributes
                    // to many heading levels) or we pass an override name to
                    // the auto-style name creator.
                    if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_ATTR_PARAGRAPH_STYLE_NAME,
                                styleName, styleName, /* override name */
                                newStyleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
                    {
                        styleName = newStyleName;
                    }
                }
#endif
                // Create style e.g. "Heading 2 <stylename>" so we can readily see these
                // are headings and match against them
                if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && !HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
                {
                    wxString className;
                    tag->GetAttributeValue(className, wxT("class"));
                    if (!className.IsEmpty())
                    {
                        styleName = styleName + wxT(" ") + className;

                        if (m_paraClassesEncountered.Index(styleName) == wxNOT_FOUND && !buffer->GetStyleSheet()->FindParagraphStyle(styleName))
                        {
                            wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(styleName);
                            def->SetBaseStyle(wxT("Normal"));
                            buffer->GetStyleSheet()->AddParagraphStyle(def);
                                
                            m_paraClassesEncountered.Add(styleName);
                        }
                    }
                }

                NewParagraph(& parseData.currentParagraph, container, styleName);

#ifdef wxHAVE_RICHTEXT2
                if (!bookmark.IsEmpty())
                    parseData.currentParagraph->GetProperties().SetProperty(wxT("Id"), bookmark);
                if (!epubType.IsEmpty())
                    parseData.currentParagraph->GetProperties().SetProperty(wxT("Epub type"), epubType);
                if (!role.IsEmpty())
                    parseData.currentParagraph->GetProperties().SetProperty(wxT("Role"), role);
#else
                if (!bookmark.IsEmpty())
                {
                    // Add as a bookmark lower down.
                    parseData.deferredBookmarks.Add(bookmark);
                }
#endif
                ProcessDeferredBookmarks(parseData);
            }
            else
            {
                parseData.inParagraph --;

                if (!parseData.applyBookmarkToNextParagraph.IsEmpty())
                {
                    if (parseData.currentParagraph)
                        ApplyURLToParagraph(parseData.currentParagraph, parseData.applyBookmarkToNextParagraph);
                    parseData.applyBookmarkToNextParagraph = wxEmptyString;
                }

                NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
            }
        }
        else if (tag->NameIs(wxT("em")) || tag->NameIs(wxT("i")))
        {
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                attr.SetFontStyle(wxFONTSTYLE_ITALIC);

                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("b")) || tag->NameIs(wxT("strong")))
        {
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                attr.SetFontWeight(wxFONTWEIGHT_BOLD);

                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("u")))
        {
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                attr.SetFontUnderlined(true);

                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("q")))
        {
            if (tag->IsOpen() || tag->IsClose())
            {
                CheckForPartialFragment(parseData);

                if (!parseData.currentParagraph)
                    NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                if (parseData.currentParagraph)
                    parseData.currentParagraph->AppendChild(new wxRichTextPlainText(wxT("\"")));
            }
        }
        else if (tag->NameIs(wxT("tt")) || tag->NameIs(wxT("code")))
        {
            // Assume tt and code are essentially the same; can't distinguish between inline text and block
            // since we don't do sufficient CSS parsing to tell the author's intentions.
            wxString tagName(tag->GetName().Lower());
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                wxRichTextCharacterStyleDefinition* charStyle = buffer->GetStyleSheet()->FindCharacterStyle(tagName);
                if (!charStyle && tagName == wxT("code"))
                {
                    // Prefer a capitalised version
                    tagName = wxT("Code");
                    charStyle = buffer->GetStyleSheet()->FindCharacterStyle(tagName);
                }

                if (!charStyle)
                {
                    charStyle = new wxRichTextCharacterStyleDefinition(tagName);
#ifdef wxHAVE_RICHTEXT2
                    attr.SetFontFamily(wxFONTFAMILY_TELETYPE);
#endif
                    attr.SetFontFaceName(wxT("Courier New"));
                    attr.SetFontSize(10);
                    attr.SetCharacterStyleName(tagName);
                    charStyle->SetStyle(attr);
                    buffer->GetStyleSheet()->AddCharacterStyle(charStyle);
                }
                else
                    attr = charStyle->GetStyle();

                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("sup")))
        {
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);

                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
#ifdef wxHAVE_RICHTEXT2
        else if (tag->NameIs(wxT("section")) || tag->NameIs(wxT("nav")) || tag->NameIs(wxT("aside")))
        {
#if 0
            // Actually let's include in case there are links to it
            if (tag->NameIs(wxT("nav")) && (tag->HasAttribute(wxT("hidden")) &&
                                            (hidden.IsEmpty() || hidden == wxT("hidden") || hidden == wxT("true"))))
            {
                // Eat hidden nav - generally no use to us, since we tend to generate these elements from other information
                tag = tag->GetNext();
                while (!(tag->NameIs(wxT("nav")) && tag->IsClose()))
                    tag = tag->GetNext();
            }
            else
#endif

            if (GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("element")))
            {
                CheckForPartialFragment(parseData);

                if (!parseData.currentParagraph)
                    NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                wxRichTextField* field = new wxRichTextField;

                field->GetProperties().SetProperty(wxT("object-name"), wxT("element"));
                field->GetProperties().SetProperty(wxT("FieldType"), wxT("element"));
                field->GetProperties().SetProperty(wxT("Tag"), tag->GetName().Lower());
                field->GetProperties().SetProperty(wxT("ActualTag"), tag->GetName().Lower());

                if (tag->IsOpen())
                {
                    wxString tagId = GenerateTagId();
                    PushObjectTag(tag->GetName(), tagId);

                    field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));

                    wxString idName, epubType, role, hidden, title;
                    idName = ExtractBookmark(tag);
                    if (tag->HasAttribute(wxT("epub:type")))
                        tag->GetAttributeValue(epubType, wxT("epub:type"));
                    if (tag->HasAttribute(wxT("role")))
                        tag->GetAttributeValue(role, wxT("role"));
                    if (tag->HasAttribute(wxT("title")))
                        tag->GetAttributeValue(title, wxT("title"));

                    if (tag->HasAttribute(wxT("hidden")))
                        tag->GetAttributeValue(hidden, wxT("hidden"));
                    // Ensure the attribute is set, if present
                    if (hidden.IsEmpty() && tag->HasAttribute(wxT("hidden")))
                        hidden = wxT("hidden");

                    if (!idName.IsEmpty())
                        field->GetProperties().SetProperty(wxT("Id"), idName);
                    if (!epubType.IsEmpty())
                        field->GetProperties().SetProperty(wxT("Epub type"), epubType);
                    if (!role.IsEmpty())
                        field->GetProperties().SetProperty(wxT("Role"), role);
                    if (!title.IsEmpty())
                        field->GetProperties().SetProperty(wxT("Title"), title);
                    if (!hidden.IsEmpty())
                        field->GetProperties().SetProperty(wxT("Hidden"), hidden);
                    field->GetProperties().SetProperty(wxT("TagId"), tagId);
                }
                else
                {
                    wxString tagId;
                    if (GetObjectTagIdStack().GetCount() > 0)
                    {
                        tagId = GetObjectTagIdStack()[GetObjectTagIdStack().GetCount()-1];
                        field->GetProperties().SetProperty(wxT("TagId"), tagId);
                        PopObjectTag();
                    }

                    field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
                }

                parseData.currentParagraph->AppendChild(field);
            }
        }
        else if (tag->NameIs(wxT("wbr")))
        {
            if (tag->IsOpen())
            {
                if (GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("element")))
                {
                    CheckForPartialFragment(parseData);

                    if (!parseData.currentParagraph)
                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                    wxRichTextField* field = new wxRichTextField;

                    field->GetProperties().SetProperty(wxT("object-name"), wxT("element"));
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("element"));
                    field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));
                    field->GetProperties().SetProperty(wxT("Tag"), wxT("wbr"));
                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("wbr"));

                    parseData.currentParagraph->AppendChild(field);
                }
            }
        }
#endif
        else if (tag->NameIs(wxT("font")))
        {
            if (tag->IsOpen())
            {
                AddOrDeferBookmark(tag, parseData);

                wxRichTextAttr attr;
                ProcessFontTag(tag, attr, buffer->GetStyleSheet(), globalParseData.helper);
                    
                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("a")))
        {
            // TODO: also other forms of link
            // TODO: when implementing CSS parsing, remember this can have a 'class' attribute.
            //       Presumably this can be used to define a character style, similar to a span.
            if (tag->IsOpen())
            {
                wxRichTextAttr attr;
                bool hasHref = false;

                if (tag->HasAttribute(wxT("href")))
                {
                    hasHref = true;
                    wxString url;
                    wxString epubType, role;
                    tag->GetAttributeValue(epubType, wxT("epub:type"));
                    tag->GetAttributeValue(role, wxT("role"));

                    if (tag->GetAttributeValue(url, wxT("href")))
                    {
                        if (buffer->GetStyleSheet())
                        {
                            wxRichTextCharacterStyleDefinition* def = buffer->GetStyleSheet()->FindCharacterStyle(wxT("URL"));
                            if (!def)
                                def = buffer->GetStyleSheet()->FindCharacterStyle(wxT("Internet link"));
                            if (def)
                            {
                                wxRichTextAttr urlAttr = def->GetStyleMergedWithBase(buffer->GetStyleSheet());
                                attr.Apply(urlAttr);
                            }
                            else
                            {
                                // Try original style sheet
                                def = originalStyleSheet.FindCharacterStyle(wxT("URL"));
                                if (!def)
                                    def = originalStyleSheet.FindCharacterStyle(wxT("Internet link"));
                                if (def)
                                {
                                    wxRichTextAttr urlAttr = def->GetStyleMergedWithBase(& originalStyleSheet);
                                    attr.Apply(urlAttr);
                                }
                            }
                        }

                        bool isLocal = (url.Find(wxT("http://")) == wxNOT_FOUND && url.Find(wxT("https://")) == wxNOT_FOUND && url.Find(wxT("ftp://")) == wxNOT_FOUND && url.Find(wxT("mailto:")) == wxNOT_FOUND);

                        // May represent %20 as %2520
                        // url.Replace(wxT("%25"), wxT("%"));

                        wxString before, after;
                        if (FileUtilities::SplitURLAnchor(url, before, after))
                        {
                            if (isLocal)
                                before = FileUtilities::URLToNativePath(before);

                            MakeBookmarkValid(after);
                            url = before + wxT("#") + after;
                        }
                        else if (isLocal)
                            url = FileUtilities::URLToNativePath(url);

                        if (!epubType.IsEmpty())
                            url << wxT(";epubtype:") << epubType;
                        if (!role.IsEmpty())
                            url << wxT(";role:") << role;

                        attr.SetURL(url);

                        if (isLocal)
                            m_internalReferenceCount ++;
                    }
                }

                // Just use previous attributes if not an href

                // This isn't an 'else' because the link could be both a bookmark
                // and a link.
                    
                if ((tag->HasAttribute(wxT("name")) || tag->HasAttribute(wxT("id"))) && HasFlags(wxRICHTEXT_HANDLER_STORE_BOOKMARKS))
                {
                    // No longer necessary
                    //wxASSERT_MSG(!m_htmlFilename.IsEmpty(), wxT("We need to know our own filename to store bookmarks"));
                        
                    wxString aName;
                    if (tag->HasAttribute(wxT("name")))
                        tag->GetAttributeValue(aName, wxT("name"));
                    else
                        tag->GetAttributeValue(aName, wxT("id"));
                        
                    MakeBookmarkValid(aName);
                        
                    // TODO: make unique by appending integer representing unique page
                    wxString bookmark = aName;
                    aName = wxString(wxT("bookmark:")) + aName;

                    bool tagEnclosesNothing = (tag->GetNext() && tag->GetNext()->NameIs(wxT("a")) && tag->GetNext()->GetType() == wxSimpleHtmlTag_Close);

                    if (parseData.inParagraph == 0 && !hasHref && tagEnclosesNothing)
                    {
                        // We have a lone bookmark that's not in a paragraph. Defer to the beginning of the next
                        // actual paragraph.
                        //parseData.deferredBookmarks.Add(aName);
                        parseData.deferredBookmarks.Add(bookmark);
                    }
                    // If we're also a reference, or the tag has no intervening content, insert a bookmark object.
                    else if (hasHref || tagEnclosesNothing)
                    {
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                        if (GetSpecialObjectTemplates() && parseData.currentParagraph)
                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parseData.currentParagraph, bookmark);
#else
                        // Do nothing if we don't have special objects.
                        // We can't have a URL that's also a bookmark.
                        // Hm, maybe we should have a special object for it.
                        // TODO: log the problem.
#endif
                    }
                    else
                    {
                        attr.SetURL(aName);
                            
                        if (tag->GetNext() && tag->GetNext()->NameIs(wxT("a")) && tag->GetNext()->GetType() == wxSimpleHtmlTag_Close)
                        {
                            // This is empty, so try to associate it with the next paragraph
                            parseData.applyBookmarkToNextParagraph = aName;
                        }
                        else
                            parseData.applyBookmarkToNextParagraph = wxEmptyString;
                    }
                }

                if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && buffer->GetStyleSheet() && !HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
                {
                    wxString className;
                    tag->GetAttributeValue(className, wxT("class"));

                    if (!className.IsEmpty())
                    {
                        if (m_charClassesEncountered.Index(className) == wxNOT_FOUND)
                        {
                            m_charClassesEncountered.Add(className);
                            {
                                if (!buffer->GetStyleSheet()->FindCharacterStyle(className))
                                {
                                    wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(className);
                                    buffer->GetStyleSheet()->AddCharacterStyle(def);
                                }
                            }
                        }
                        attr.SetCharacterStyleName(className);
                    }
                }
                    
                StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);
            }
        }
        else if (tag->NameIs(wxT("span")) || tag->NameIs(wxT("sub")) || tag->NameIs(wxT("sup")))
        {
            wxString startTag(tag->GetName());

            if (tag->IsOpen())
            {
                wxRichTextAttr attr;

                if (tag->NameIs(wxT("sub")))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                }
                else if (tag->NameIs(wxT("sup")))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                }

                WXRICHTEXTPROPERTIES properties;

                wxString className, idName, epubType, title, phoneme, alphabet, role;
                tag->GetAttributeValue(className, wxT("class"));
                tag->GetAttributeValue(epubType, wxT("epub:type"));
                tag->GetAttributeValue(role, wxT("role"));
                tag->GetAttributeValue(title, wxT("title"));
                tag->GetAttributeValue(idName, wxT("id"));
                tag->GetAttributeValue(phoneme, wxT("ssml:ph"));
                tag->GetAttributeValue(alphabet, wxT("ssml:alphabet"));

                // If multiple classes have been specified, create a new class so that subsequent processing
                // finds the correct attributes.
                ProcessMultipleClasses(className);

                bool retainSpan = false;

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS && defined(wxHAVE_RICHTEXT2)
                // Detect and insert a page number
                if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && epubType == wxT("pagebreak") &&
                    GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("page")))
                {
                    wxString text;
                    tag = tag->GetNext();
                    while (tag && !(tag->NameIs(startTag) && tag->IsClose()))
                    {
                        if (tag->GetType() == wxSimpleHtmlTag_Text)
                            text += tag->GetText();
                        tag = tag->GetNext();
                    }
                    text.Trim(true); text.Trim(false);

                    CheckForPartialFragment(parseData);

                    if (!parseData.currentParagraph)
                    {
                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        ProcessDeferredBookmarks(parseData);
                    }
                    
                    wxRichTextField* field = new wxRichTextField;

                    if (title.IsEmpty())
                        title = text;

                    field->GetProperties().SetProperty(wxT("object-name"), wxT("page"));
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("page"));
                    field->GetProperties().SetProperty(wxT("Field-Name"), idName);
                    field->GetProperties().SetProperty(wxT("Field-Page number"), title);
                    field->GetProperties().SetProperty(wxT("Field-Section start"), false);
                    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxString(wxT("page ")) + title);

                    parseData.currentParagraph->AppendChild(field);
                }
                else
#endif
                {

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
                    wxString tagId;

                    // If epub:type exists, emit start tag. If the tagId isn't empty, it means we know to
                    // generate an end tag for this span.
                    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
                    {
                        if (!idName.IsEmpty() && epubType.IsEmpty() && phoneme.IsEmpty() && alphabet.IsEmpty() &&
                            idName.Matches(wxT("footnote-*-backlink*")))
                        {
                            // Hack to stop id-only footnote spans from being interpreted as spans since it makes it
                            // harder to re-interpret them as footnotes.
                            retainSpan = false;
                        }
                        else if (!role.IsEmpty() || !epubType.IsEmpty() || !idName.IsEmpty() || !phoneme.IsEmpty() || !alphabet.IsEmpty())
                        {
                            retainSpan = true;
                            tagId = GenerateTagId();
                        }
                    }

                    PushObjectTag(tag->GetName(), tagId);

                    if (!retainSpan && !idName.IsEmpty())
                    {
                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                        {
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                            ProcessDeferredBookmarks(parseData);
                        }

                        if (GetSpecialObjectTemplates() && parseData.currentParagraph)
                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parseData.currentParagraph, idName);
                    }
#endif

                    wxString newStyleName;
                    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
                    {
                        if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_ATTR_CHARACTER_STYLE_NAME,
                            wxEmptyString, wxEmptyString, /* override name */
                            newStyleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack,
                            properties))
                        {
                            attr.SetCharacterStyleName(newStyleName);
                        }
                    }
                    else if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && !HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
                    {
                        // Handle some common style names.
                        if (className == wxT("italic"))
                            attr.SetFontStyle(wxFONTSTYLE_ITALIC);
                        else if (className == wxT("bold"))
                            attr.SetFontWeight(wxFONTWEIGHT_BOLD);

                        {
                            if (!className.IsEmpty())
                            {
                                if (m_charClassesEncountered.Index(className) == wxNOT_FOUND)
                                {
                                    m_charClassesEncountered.Add(className);
                                    if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES) && buffer->GetStyleSheet())
                                    {
                                        if (!buffer->GetStyleSheet()->FindCharacterStyle(className))
                                        {
                                            wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(className);
                                            buffer->GetStyleSheet()->AddCharacterStyle(def);
                                        }
                                    }
                                }
                                if (HasFlags(wxRICHTEXT_HANDLER_CREATE_STYLES_FOR_CLASSES))
                                    attr.SetCharacterStyleName(className);
                            }
                        }
                    }

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS && defined(wxHAVE_RICHTEXT2)
                    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && retainSpan && GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("element")))
                    {
                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                        wxRichTextField* field = new wxRichTextField;

                        field->GetProperties().SetProperty(wxT("object-name"), wxT("element"));
                        field->GetProperties().SetProperty(wxT("FieldType"), wxT("element"));
                        field->GetProperties().SetProperty(wxT("Tag"), tag->GetName().Lower());
                        field->GetProperties().SetProperty(wxT("ActualTag"), tag->GetName().Lower());
                        field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));

                        if (!idName.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Id"), idName);
                        if (!newStyleName.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Style"), newStyleName);
                        if (!epubType.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Epub type"), epubType);
                        if (!role.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Role"), role);
                        if (!title.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Title"), title);
                        if (!phoneme.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Phoneme"), phoneme);
                        if (!alphabet.IsEmpty())
                            field->GetProperties().SetProperty(wxT("Alphabet"), alphabet);
                        //if (!hidden.IsEmpty())
                        //    field->GetProperties().SetProperty(wxT("Hidden"), hidden);
                        field->GetProperties().SetProperty(wxT("TagId"), tagId);

                        parseData.currentParagraph->AppendChild(field);
                    }
#endif

                    StartCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, attr, buffer->GetStyleSheet(), globalParseData.helper);
                }
            }
            else
            {
                EndCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames);

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS && defined(wxHAVE_RICHTEXT2)
                // Add the span tag if we have deemed it necessary (there was an epub:type)
                if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("element")))
                {
                    wxString tagId;
                    if (GetObjectTagIdStack().GetCount() > 0)
                    {
                        tagId = GetObjectTagIdStack()[GetObjectTagIdStack().GetCount()-1];
                    }

                    if (!tagId.IsEmpty())
                    {
                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                        wxRichTextField* field = new wxRichTextField;

                        field->GetProperties().SetProperty(wxT("object-name"), wxT("element"));
                        field->GetProperties().SetProperty(wxT("FieldType"), wxT("element"));
                        field->GetProperties().SetProperty(wxT("Tag"), tag->GetName().Lower());
                        field->GetProperties().SetProperty(wxT("ActualTag"), tag->GetName().Lower());
                        field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
                        field->GetProperties().SetProperty(wxT("TagId"), tagId);

                        parseData.currentParagraph->AppendChild(field);
                    }
                }

                PopObjectTag();
#endif
            }
        }
        else if (tag->NameIs(wxT("style")) && (tag->IsOpen()))
        {
            // Eliminate everything in between open and close tags.
            // If processing CSS, we will have done it at the top so
            // no need to do it in-situ.
            // wxString text;
            tag = tag->GetNext();
            wxSimpleHtmlTag* previousTag = tag;
            while (tag && !tag->NameIs(wxT("style")))
            {
                previousTag = tag;
#if 0
                if (tag->GetType() == wxSimpleHtmlTag_Text)
                {
                    text += tag->GetText();
                }
#endif
                tag = tag->GetNext();
            }
            tag = previousTag;
        }
        else if (tag->NameIs(wxT("img")) || tag->NameIs(wxT("image")) || (tag->NameIs(wxT("object")) && wxImageBlock::DetermineImageType(tag->GetAttributeValue(wxT("data"))) != -1) || tag->NameIs(wxT("v:shape")))
        {
            if (tag->IsOpen())
            {
                if (GetImportImages())
                {
                    CheckForPartialFragment(parseData);

                    wxRichTextAttr attr;
                    WXRICHTEXTPROPERTIES properties;
                    wxUnusedVar(properties);

                    wxString imageFilename;
                    wxString altText;
                    wxString className;
                    wxString objectId;
                    if (tag->NameIs(wxT("v:shape")))
                    {
                        wxSimpleHtmlTag* imageDataTag = tag->FindTag(wxT("v:imagedata"));
                        if (imageDataTag)
                        {
                            imageDataTag->GetAttributeValue(imageFilename, wxT("src"));
                        }
                    }
                    if (tag->NameIs(wxT("object")))
                    {
                        tag->GetAttributeValue(imageFilename, wxT("data"));
                    }
                    else if (tag->NameIs(wxT("image")))
                    {
                        tag->GetAttributeValue(imageFilename, wxT("xlink:href"));
                    }
                    else
                    {
                        tag->GetAttributeValue(imageFilename, wxT("src"));
                        tag->GetAttributeValue(altText, wxT("alt"));
                    }
                    tag->GetAttributeValue(className, wxT("class"));
                    tag->GetAttributeValue(objectId, wxT("id"));

                    ProcessMultipleClasses(className);

                    MakeBookmarkValid(objectId);

                    wxRichTextAttr imageAttr;

                    // Don't inherit from divs etc.
                    wxRichTextHTMLParseData imageParseData;

#if wxRICHTEXT_HANDLER_PARSE_CSS && defined(wxHAVE_RICHTEXT2)
                    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && buffer->GetStyleSheet())
                    {
                        wxString styleName;
                        if (ProcessElementStyle(tag->GetName().Lower(), tag, wxTEXT_BOX_ATTR_BOX_STYLE_NAME /* wxTEXT_ATTR_PARAGRAPH_STYLE_NAME */,
                            wxEmptyString /* no base */, wxEmptyString, /* override name */
                            styleName, buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, imageParseData.divClassStack,
                            properties))
                        {
                            wxRichTextBoxStyleDefinition* def = buffer->GetStyleSheet()->FindBoxStyle(styleName);
                            if (def)
                            {
                                imageAttr.GetTextBoxAttr() = def->GetStyle().GetTextBoxAttr();
                                //if (def->GetStyle().HasBackgroundColour())
                                //    imageAttr.SetBackgroundColour(def->GetStyle().GetBackgroundColour());
                            }
#if 0
                            wxRichTextParagraphStyleDefinition* def = buffer->GetStyleSheet()->FindParagraphStyle(styleName);
                            if (def)
                            {
                                imageAttr.GetTextBoxAttr() = def->GetStyle().GetTextBoxAttr();
                                if (def->GetStyle().HasBackgroundColour())
                                    imageAttr.SetBackgroundColour(def->GetStyle().GetBackgroundColour());
                            }
#endif
                        }
                    }
#endif

                    // Escaped backslash will confuse filename processing
                    imageFilename.Replace(wxT("\\\\"), wxT("\\"));

                    imageFilename = FileUtilities::URLToNativePath(imageFilename);

                    if (imageFilename.Length() >= 7 && imageFilename.Left(7) == wxT("http://"))
                    {
                        // Can't read this one
                    }
                    else
                    {
                        Notify(wxString::Format(_("Processing image %s"), imageFilename.c_str()));

                        if (imageFilename.Length() >= 7 && imageFilename.Left(7) == wxT("file://"))
                        {
                            imageFilename.Replace(wxT("file://"), wxEmptyString);
                        }

                        // Search the path
                        bool foundIt = false;
                        wxString fullPath;
                        if (FileUtilities::IsAbsolutePath(imageFilename))
                        {
#ifdef __WXMSW__
                            wxFileName name(imageFilename);
                            name.Normalize(wxPATH_NORM_LONG);
                            imageFilename = name.GetFullPath();
#endif
                            if (wxFileExists(imageFilename))
                            {
                                foundIt = true;
                                fullPath = imageFilename;
                            }
                        }

                        if (!foundIt)
                        {
                            size_t i;
                            for (i = 0; i < m_searchPaths.GetCount(); i++)
                            {
                                fullPath = FileUtilities::AppendPaths(m_searchPaths[i], imageFilename);
#if 0
                                // May represent %20 as %2520
                                fullPath.Replace(wxT("%20"), wxT(" "));
                                fullPath.Replace(wxT("%2D"), wxT("-"));
                                fullPath.Replace(wxT("%2E"), wxT("."));
                                fullPath.Replace(wxT("%5F"), wxT("_"));
                                fullPath.Replace(wxT("%25"), wxT("%"));
#endif
                                if (wxFileExists(fullPath))
                                {
                                    foundIt = true;
                                }
                            }
                        }

                        if (foundIt)
                        {

#ifdef wxHAVE_RICHTEXT2
                            wxString ext = FileUtilities::GetExtension(fullPath).Lower();

                            if (ext == wxT("svg"))
                            {
                                if (GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
                                {
                                    if (!parseData.currentParagraph)
                                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                                    imageAttr.Apply(ApplyCurrentCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, buffer->GetStyleSheet()));
                                    if (parseData.textAttributes.GetCount() > 0 && parseData.textAttributes[0].HasURL())
                                        imageAttr.SetURL(parseData.textAttributes[0].GetURL());

                                    wxRichTextImageField* field = new wxRichTextImageField;

                                    wxRichTextDrawingInfo imageInfo;
                                    imageInfo.m_attr = imageAttr;
                                    imageInfo.m_svgContent = LoadTextFile(fullPath);
                                    imageInfo.m_showImage = false;
                                    imageInfo.m_altText = altText;
                                    imageInfo.m_name = wxFileNameFromPath(fullPath);
                                    //imageInfo.m_id = objectId;
                                    //imageInfo.m_class = className;
                                    imageInfo.GetProperties().SetProperty(wxT("Id"), objectId);
                                    imageInfo.GetProperties().SetProperty(wxT("Class"), className);
                                    imageInfo.m_tag = wxT("drawing");

                                    field->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));

                                    imageInfo.CopyTo(field);

                                    parseData.currentParagraph->AppendChild(field);
                                }
                            }
                            else
#endif
                            {
                                wxRichTextImageBlock block;
                                wxBitmapType bitmapType = wxImageBlock::CheckTypeIsCorrect(fullPath);
                                wxImage image; // not used if we don't convert to JPEG
                                if ((bitmapType != wxBITMAP_TYPE_INVALID) && block.MakeImageBlock(fullPath, bitmapType, image, false))
                                {
                                    if ((GetMaxImageWidth() > 0 || GetMaxImageHeight() > 0) && bitmapType != wxBITMAP_TYPE_GIF)
                                    {
                                        block.Load(image);
                                        if (image.IsOk())
                                        {
                                            int w = image.GetWidth();
                                            int h = image.GetHeight();

                                            int newWidth = w, newHeight = h;
                                            if (bitmapType != wxBITMAP_TYPE_GIF && ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), newWidth, newHeight))
                                            {
                                                // It helps to first enlarge the image before scaling
                                                if (GetMaxImageWidthForOptimization() > 0 && image.GetWidth() <= GetMaxImageWidthForOptimization())
                                                    image.Rescale(image.GetWidth()*2, image.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);

                                                image.Rescale(newWidth, newHeight, wxIMAGE_QUALITY_HIGH);

                                                if (image.IsOk())
                                                {
                                                    // Convert to PNG due to saving problem with TIFFs
                                                    if (bitmapType == wxBITMAP_TYPE_TIF)
                                                        bitmapType = wxBITMAP_TYPE_PNG;

                                                    block.MakeImageBlock(image, (wxBitmapType) bitmapType, 80);
                                                }
                                            }
                                        }
                                    }

                                    if (block.Ok())
                                    {
#if 0
                                        // Convert to PNG from TIFF, to ensure we will later write a widely-recognised image type.
                                        // Actually, don't do now, since we force-save as PNG if TIFF.
                                        if (block.GetImageType() == wxBITMAP_TYPE_TIF)
                                        {
                                            if (!image.IsOk())
                                                block.Load(image);
                                            if (image.IsOk())
                                            {
                                                block.MakeImageBlock(image, wxBITMAP_TYPE_PNG, 80);
                                                FileUtilities::StripExtension(imageFilename);
                                                imageFilename += wxT(".png");
                                            }
                                        }
#endif

                                        if (!parseData.currentParagraph)
                                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

                                        wxRichTextImage* imageObj = NewImage(parseData.currentParagraph, block);
                                        if (imageObj)
                                        {
                                            imageAttr.Apply(ApplyCurrentCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, buffer->GetStyleSheet()));
                                            imageObj->GetAttributes() = imageAttr;
#ifdef wxHAVE_RICHTEXT2
                                            if (parseData.textAttributes.GetCount() > 0 && parseData.textAttributes[0].HasURL())
                                                imageObj->GetAttributes().SetURL(parseData.textAttributes[0].GetURL());

                                            imageObj->GetProperties().SetProperty(wxT("Name"), wxFileNameFromPath(imageFilename));
                                            imageObj->GetProperties().SetProperty(wxT("Alt"), altText);
                                            imageObj->GetProperties().SetProperty(wxT("Id"), objectId);
                                            imageObj->GetProperties().SetProperty(wxT("Class"), className);
#else
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
                                            wxRichTextImageInfo imageInfo;
                                            imageInfo.SetName(wxFileNameFromPath(imageFilename));
                                            imageInfo.SetAltText(altText);
                                            imageInfo.SetId(objectId);
                                            if (!className.IsEmpty())
                                                imageInfo.SetClass(className);

                                            wxRichTextSpecialObject obj(wxT("image-properties"), GetSpecialObjectTemplates());
                                            imageInfo.CopyTo(obj);

                                            wxString actualUrl;
                                            if (parseData.textAttributes.GetCount() > 0 && parseData.textAttributes[0].HasURL())
                                                actualUrl = parseData.textAttributes[0].GetURL();

                                            // This is RTC-version-independent
                                            obj.Apply(imageObj, actualUrl);
#endif
#endif
                                        }
                                    }
                                }
                            }
                        }
                        else
                            Log(wxString::Format(_("Sorry, could not find image file %s."), imageFilename.c_str()));
                    }
                }
            }
        }
        else if (tag->NameIs(wxT("hr")))
        {
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            if (tag->IsOpen())
            {
                if (GetSpecialObjectTemplates())
                {
                    NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        
                    wxRichTextHRuleInfo info;
                    wxRichTextHRuleObjectTemplate::AppendHRule(GetSpecialObjectTemplates(), parseData.currentParagraph, info);

                    NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                }
            }
#endif
        }
        else if (tag->NameIs(wxT("table")) || tag->NameIs(wxT("tr")) || tag->NameIs(wxT("td")) ||
                tag->NameIs(wxT("th")) || tag->NameIs(wxT("caption")) || tag->NameIs(wxT("colgroup")) ||
                tag->NameIs(wxT("thead")) || tag->NameIs(wxT("tfoot")) || tag->NameIs(wxT("tbody")))
        {
#ifdef wxHAVE_RICHTEXT2
            wxSimpleHtmlParser::EatWhitespaceTagsAfter(tag);
            if (GetParseTables())
            {
                if (tag->NameIs(wxT("table")))
                {
                    if (tag->IsOpen())
                    {
                        if (!parseData.currentParagraph)
                            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        
                        ParseTable(& tag, parseData, globalParseData, originalStyleSheet, container, buffer);
                    }
                    else
                    {
                        // May not get here due to the way table parsing works
                    }
                }
            }
            else
#endif
            {
            // Output table tags as raw HTML
                wxString str;
                NewParagraph(& parseData.currentParagraph, container, wxT("HTML"));
                if (tag->IsOpen())
                {
                    str << wxT("<");
                    str << tag->GetName();

                    int i;
                    for (i = 0; i < tag->GetAttributeCount(); i++)
                    {
                        str << wxT(" ");
                        wxSimpleHtmlAttribute* attr = tag->GetAttribute(i);
                        str << attr->GetName();
                        str << wxT("=\"") << attr->GetValue() << wxT("\"");
                    }
                    str << wxT(">");
                }
                else
                {
                    str << wxT("</");
                    str << tag->GetName();
                    str << wxT(">");
                }
                parseData.currentParagraph->AppendChild(new wxRichTextPlainText(str));
                CloseParagraph(& parseData.currentParagraph, container);
            }
        }
        else if (tag->GetType() == wxSimpleHtmlTag_Text)
        {
            if (!parseData.suppressText)
            {
                wxString paraStyle = globalParseData.defaultParaStyle;
                if (IsPreformatted())
                    paraStyle = wxT("Preformatted");

                parseData.lastText = tag->GetText();
                if (IsPreformatted())
                {
                    //wxString replacement = wxRichTextLineBreakChar;
                    //parseData.lastText.Replace(wxT("\n"), replacement);
                    // Replace spaces with non-breaking spaces so we don't
                    // clean up important spaces
                    wxString replacement = (wxChar) 160;
                    parseData.lastText.Replace(wxT(" "), replacement);
                }
                else
                {
                    // Try to minimize amount of redundant whitespace we include; but
                    // paragraphs may have content broken by newlines which should be
                    // treated as spaces.
                    if (parseData.inParagraph == 0)
                    {
                        parseData.lastText.Replace(wxT("\n"), wxT(""));
                    }
                    else
                        parseData.lastText.Replace(wxT("\n"), wxT(" "));
                    do
                    {
                    }
                    while (parseData.lastText.Replace(wxT("  "), wxT(" ")) > 0);
                }

                if (!parseData.lastText.IsEmpty())
                {
                    // If we're processing preprocessed text, make sure we divide it into separate
                    // paragraphs.
                    do
                    {
                        wxString text;
                        bool newPara = false;
                        if (parseData.lastText.Find(wxT('\n')) != wxNOT_FOUND)
                        {
                            text = parseData.lastText.BeforeFirst(wxT('\n'));
                            parseData.lastText = parseData.lastText.AfterFirst(wxT('\n'));
                            newPara = true;
                        }
                        else
                        {
                            text = parseData.lastText;
                            parseData.lastText = wxEmptyString;
                        }

                        CheckForPartialFragment(parseData);

                        if (!parseData.currentParagraph)
                        {
                            NewParagraphForContext(& parseData.currentParagraph, container, paraStyle, parseData, globalParseData);
                            ProcessDeferredBookmarks(parseData);
                        }

                        wxRichTextPlainText* textObj = NewText(parseData.currentParagraph, text);

                        if (textObj && parseData.textAttributes.GetCount() > 0)
                        {
                            textObj->GetAttributes() = ApplyCurrentCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, buffer->GetStyleSheet());
                        }

                        if (newPara)
                        {
                            CloseParagraph(& parseData.currentParagraph, container);
                            NewParagraph(& parseData.currentParagraph, container, paraStyle);
                        }
                    }
                    while (!parseData.lastText.IsEmpty());

#if 0
                    if (!parseData.currentParagraph)
                    {
                        NewParagraphForContext(& parseData.currentParagraph, container, paraStyle, parseData, globalParseData);
                        ProcessDeferredBookmarks(parseData);
                    }
                        
                    wxRichTextPlainText* textObj = NewText(parseData.currentParagraph, parseData.lastText);
                        
                    if (textObj && parseData.textAttributes.GetCount() > 0)
                    {
                        textObj->GetAttributes() = ApplyCurrentCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, buffer->GetStyleSheet());
                    }
#endif
                }
            }
        }
        else if (tag->GetType() == wxSimpleHtmlTag_Entity)
        {
            if (!parseData.suppressText)
            {
                wxString strEntity = tag->GetName();
                wxChar ch = 0;
                if (!strEntity.IsEmpty() && strEntity[0] == wxT('#'))
                {
                    ch = wxConvertNumericEntityToUnicode(strEntity);
                }

                if (ch == 0)
                    ch = globalParseData.entitiesParser.GetEntityChar(strEntity);
                    
                // Deal with omissions in wxHtmlEntitiesParser
                if (ch == 0)
                {
                    if (tag->GetName() == wxT("apos"))
                        ch = wxT('\'');
                }

                if (ch != 0)
                {
                    // JACS: 2012-04-30 Assuming OK to keep 160 (non-breaking space) now
#if 0
                    // Still needed if we got a nbsp
                    if (ch == 160) // nbsp
                        ch = wxT(' ');
#endif
                        
                    parseData.lastText = wxEmptyString;
                    parseData.lastText += ch;

                    // If we find an equivalent for the entity, use that
                    // instead, in either XML or text mode.

                    int pos = globalParseData.entities.Index(tag->GetName());
                    if (pos != wxNOT_FOUND)
                        parseData.lastText = globalParseData.equivalents[pos];
                        
                    CheckForPartialFragment(parseData);

                    if (!parseData.currentParagraph)
                    {
                        NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);
                        ProcessDeferredBookmarks(parseData);
                    }

                    wxRichTextPlainText* textObj = NewText(parseData.currentParagraph, parseData.lastText);

                    if (textObj && parseData.textAttributes.GetCount() > 0)
                    {
                        textObj->GetAttributes() = ApplyCurrentCharacterFormatting(parseData.textAttributes, parseData.characterStyleNames, buffer->GetStyleSheet());
                    }
                }
            }
        }

        if (tag)
            tag = tag->GetNext();
    }

    CloseParagraph(& parseData.currentParagraph, container, true /* delete empty para */);

    (*currentTag) = tag;

    return true;
}

/// Output any deferred bookmarks
bool wxRichTextHTMLAdvHandler::ProcessDeferredBookmarks(wxRichTextHTMLParseData& parseData)
{
    if (parseData.deferredBookmarks.GetCount() > 0)
    {
        // Insert the bookmark at the start of the paragraph
        size_t b;
        for (b = 0; b < parseData.deferredBookmarks.GetCount(); b++)
        {
            wxString deferredBookmark(parseData.deferredBookmarks[b]);
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (GetSpecialObjectTemplates() && parseData.currentParagraph)
                wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parseData.currentParagraph, deferredBookmark);
#endif
        }
        parseData.deferredBookmarks.Clear();
    }
    return true;
}

/// If this tag has a bookmark (id), add it now or defer until we have a paragraph
bool wxRichTextHTMLAdvHandler::AddOrDeferBookmark(wxSimpleHtmlTag* tag, wxRichTextHTMLParseData& parseData)
{
    wxString bookmark = ExtractBookmark(tag);
    if (!bookmark.IsEmpty())
    {
        if (parseData.currentParagraph)
        {
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (GetSpecialObjectTemplates())
                wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parseData.currentParagraph, bookmark);
#endif
        }
        else
            parseData.deferredBookmarks.Add(bookmark);
    }
    return true;
}

// Load a text file into a string
wxString wxRichTextHTMLAdvHandler::LoadTextFile(const wxString& filename)
{
    wxString text;
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
            text << textFile.GetLine(i) << wxT("\n");
    }
    return text;
}


#ifdef wxHAVE_RICHTEXT2

class wxRichTextHTMLAdvHandlerColumnData
{
public:
    wxRichTextHTMLAdvHandlerColumnData() { m_colSpan = 0; }
    wxRichTextHTMLAdvHandlerColumnData(const wxRichTextHTMLAdvHandlerColumnData& data) { Copy(data); }
    void operator=(const wxRichTextHTMLAdvHandlerColumnData& data) { Copy(data); }
    void Copy(const wxRichTextHTMLAdvHandlerColumnData& data)
    {
        m_cellAttributes = data.m_cellAttributes;
        //m_paragraphAttributes = data.m_paragraphAttributes;
        m_colSpan = data.m_colSpan;
    }

    wxRichTextAttr  m_cellAttributes;
    //wxRichTextAttr  m_paragraphAttributes;
    int             m_colSpan;
};

WX_DECLARE_OBJARRAY(wxRichTextHTMLAdvHandlerColumnData, wxRichTextHTMLAdvHandlerColumnDataArray);
WX_DEFINE_OBJARRAY(wxRichTextHTMLAdvHandlerColumnDataArray);

class wxRichTextHTMLAdvHandlerColumnGroupData
{
public:
    wxRichTextHTMLAdvHandlerColumnGroupData() { m_colSpan = 0; }
    wxRichTextHTMLAdvHandlerColumnGroupData(const wxRichTextHTMLAdvHandlerColumnGroupData& data) { Copy(data); }
    void operator=(const wxRichTextHTMLAdvHandlerColumnGroupData& data) { Copy(data); }
    void Copy(const wxRichTextHTMLAdvHandlerColumnGroupData& data)
    {
        m_cellAttributes = data.m_cellAttributes;
        //m_paragraphAttributes = data.m_paragraphAttributes;
        m_colSpan = data.m_colSpan;
        m_columns = data.m_columns;
    }

    wxRichTextAttr                          m_cellAttributes;
    //wxRichTextAttr                          m_paragraphAttributes;
    int                                     m_colSpan;
    wxRichTextHTMLAdvHandlerColumnDataArray m_columns;
};

WX_DECLARE_OBJARRAY(wxRichTextHTMLAdvHandlerColumnGroupData, wxRichTextHTMLAdvHandlerColumnGroupDataArray);
WX_DEFINE_OBJARRAY(wxRichTextHTMLAdvHandlerColumnGroupDataArray);

bool wxRichTextHTMLAdvHandler::ParseTable(wxSimpleHtmlTag** tableTag, wxRichTextHTMLParseData& parseData, wxRichTextHTMLGlobalParseData& globalParseData, wxRichTextStyleSheet& originalStyleSheet, wxRichTextParagraphLayoutBox* container, wxRichTextBuffer* buffer)
{
    // For the purpose of searching classes without including e.g. alignment from a higher class
    wxRichTextHTMLParseData tableParseData;

    wxRichTextParagraph* savedPara = parseData.currentParagraph;
    parseData.currentParagraph = NULL;

    // We should only recurse into a cell when we're finally parsing the contents
    // after finding out column and row information. When we call ParseMain
    // at this point, we need it to exit when it gets a *balanced* td.
    // When we're finding row and column information, we need to ignore any
    // inner tables and count the number of table tags.

    wxRichTextHTMLAdvHandlerColumnGroupDataArray colGroups;
    wxRichTextTable table;

    // Caption information that we parse
    wxRichTextBuffer captionBuffer;
    wxSimpleHtmlExtraCSSInfo captionExtraInfo;
    wxRichTextAttr captionAttributes;

    // This may be specified in the table element, but we have to store it
    // separately from the table's attributes, since it's needed for
    // specifying padding within cells.
    wxTextAttrDimension cellPadding(2, wxTEXT_ATTR_UNITS_PIXELS);
    wxRichTextAttr cellDefaults;

    wxRichTextAttr tableDefaults;
    // Modern browsers don't give borders by default
#if 0
    tableDefaults.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
    tableDefaults.GetTextBoxAttr().GetBorder().SetWidth(1, wxTEXT_ATTR_UNITS_PIXELS);
    tableDefaults.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
#endif

    tableDefaults.GetTextBoxAttr().GetPadding().GetLeft().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    tableDefaults.GetTextBoxAttr().GetPadding().GetTop().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    tableDefaults.GetTextBoxAttr().GetPadding().GetRight().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    tableDefaults.GetTextBoxAttr().GetPadding().GetBottom().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);

    //tableDefaults.GetTextBoxAttr().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);

    table.GetAttributes() = tableDefaults;

    // Use 'tag' as it's easier than always indirecting; we just need to make
    // sure we set (*tableTag) to the current tag value before exiting.
    wxSimpleHtmlTag* tag = (*tableTag);
    int tableLevel = tag->GetLevel();

    // Let's assume that we collapse cells by default, even though strictly not the
    // default for HTML. Usually looks better.
    // Or maybe that's not right.
    // table.GetAttributes().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

    if (tag->NameIs(wxT("table")))
    {
        wxString title, description;
        tag->GetAttributeValue(title, wxT("title"));
        tag->GetAttributeValue(description, wxT("description"));
        table.GetProperties().SetProperty(wxT("TableTitle"), title);
        table.GetProperties().SetProperty(wxT("Description"), description);

        {
            wxString cellPaddingStr;
            tag->GetAttributeValue(cellPaddingStr, wxT("cellpadding"));
            if (!cellPaddingStr.IsEmpty())
            {
                cellPadding = ParseRichTextDimension(cellPaddingStr);
            }
        }

        cellDefaults.GetTextBoxAttr().GetPadding().GetLeft() = cellPadding;
        cellDefaults.GetTextBoxAttr().GetPadding().GetRight() = cellPadding;
        cellDefaults.GetTextBoxAttr().GetPadding().GetTop() = cellPadding;
        cellDefaults.GetTextBoxAttr().GetPadding().GetBottom() = cellPadding;

    // Modern browsers don't give borders by default
#if 0
        cellDefaults.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
        cellDefaults.GetTextBoxAttr().GetBorder().SetWidth(1, wxTEXT_ATTR_UNITS_PIXELS);
        cellDefaults.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
#endif

        cellDefaults.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);

        int tableColSpan = 0, tableRowSpan = 0; // not used
        wxSimpleHtmlExtraCSSInfo extraInfo;
        wxRichTextProperties properties;
        ParseTableElementAttributes(tag, tableParseData, globalParseData, table.GetAttributes(), extraInfo, tableColSpan, tableRowSpan, properties);

        // Since we can't represent auto values in wxRTC, communicate centering where we
        // parse the CSS.
        if (properties.HasProperty(wxT("CentreElement")) && properties.GetPropertyBool(wxT("CentreElement")))
            table.GetAttributes().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);

        tag = tag->GetNext();
    }

    if (table.GetAttributes().GetTextBoxAttr().HasCollapseBorders())
    {
        table.GetAttributes().GetTextBoxAttr().GetPadding().Reset();
    }
    else if (table.GetAttributes().GetTextBoxAttr().GetPadding().GetLeft().IsValid() &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetTop().IsValid() &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetRight().IsValid() &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetBottom().IsValid() &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetLeft().GetValue() == 0 &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetTop().GetValue() == 0 &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetRight().GetValue() == 0 &&
             table.GetAttributes().GetTextBoxAttr().GetPadding().GetBottom().GetValue() == 0
             )

    {
        // TODO: consider whether it's possible to have zero padding, but still have non-collapsed borders.
        table.GetAttributes().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);
    }

    // At this point we know whether the table had a centre alignment. Convert to parent paragraph alignment
    // since that's how it works in the Jutoh editor.
    ApplyAlignmentToParentParagraph(table.GetAttributes(), savedPara, globalParseData);

    wxSimpleHtmlTag* tableStartTag = tag;

    // First, find colgroup information, if any.

    while (tag && !(tag->NameIs(wxT("table")) && tag->IsClose()))
    {
        // Don't process any deeper tables
        if (wxSimpleHtmlRecursionHelper::SkipDeeperElement(& tag, wxT("table"), tableLevel) || !tag)
            continue;

        if (tag->NameIs(wxT("colgroup")))
        {
            wxRichTextHTMLAdvHandlerColumnGroupData colGroup;
            wxRichTextAttr colGroupAttr;
            
            // Extract attributes from colgroup
            int rowSpan = 0;
            wxSimpleHtmlExtraCSSInfo extraInfo;
            wxRichTextProperties properties;
            ParseTableElementAttributes(tag, tableParseData, globalParseData, colGroup.m_cellAttributes, extraInfo, colGroup.m_colSpan, rowSpan, properties);

            tag = tag->GetNext();
            while (tag && !(tag->NameIs(wxT("colgroup")) && tag->IsClose()))
            {
                if (tag->NameIs(wxT("col")) && tag->IsOpen())
                {
                    wxRichTextHTMLAdvHandlerColumnData col;

                    int rowSpan = 0;
                    wxSimpleHtmlExtraCSSInfo extraInfo;
                    wxRichTextProperties properties2;
                    ParseTableElementAttributes(tag, tableParseData, globalParseData, col.m_cellAttributes, extraInfo, col.m_colSpan, rowSpan, properties2);

                    colGroup.m_columns.Add(col);
                }
                
                // Handles end of the col without further processing
                tag = tag->GetNext();
            }

            colGroups.Add(colGroup);

            if (tag->NameIs(wxT("colgroup")))
                tag = tag->GetNext();
        }

        tag = tag->GetNext();
    }

    // Count the columns based on colgroup information, if there is any.

    // This will record each column separately, one object per actual column
    // in the table, so spans are converted into multiple columns.
    // We will use this to make it easier to apply attributes.
    wxRichTextHTMLAdvHandlerColumnDataArray columnDataExpanded;

    int colGroupsMaxColCount = 0;
    size_t i;
    for (i = 0; i < colGroups.GetCount(); i++)
    {
        wxRichTextHTMLAdvHandlerColumnGroupData& colGroup = colGroups[i];
        int groupColCount = 0;

        if (colGroup.m_columns.GetCount() == 0)
        {
            if (colGroup.m_colSpan == 0)
                colGroup.m_colSpan = 1;
            groupColCount = colGroup.m_colSpan;

            int c;
            for (c = 0; c < colGroup.m_colSpan; c++)
            {
                wxRichTextHTMLAdvHandlerColumnData data;
                data.m_colSpan = 1;
                data.m_cellAttributes = colGroup.m_cellAttributes;
                columnDataExpanded.Add(data);
            }
        }
        else
        {
            // It's an error to have a colspan in a colgroup if we also specify columns.
            if (colGroup.m_colSpan > 0)
                colGroup.m_colSpan = 0;

            size_t j;
            for (j = 0; j < colGroup.m_columns.GetCount(); j++)
            {
                wxRichTextHTMLAdvHandlerColumnData& col = colGroup.m_columns[j];

                if (col.m_colSpan == 0)
                    col.m_colSpan = 1;

                groupColCount += col.m_colSpan;

                int c;
                for (c = 0; c < col.m_colSpan; c++)
                {
                    wxRichTextHTMLAdvHandlerColumnData data;
                    data.m_colSpan = 1;
                    data.m_cellAttributes = col.m_cellAttributes;
                    columnDataExpanded.Add(data);
                }
            }
        }

        colGroupsMaxColCount += groupColCount;
    }

    int maxColsFromCells = 0; // The count based on looking at actual td/th elements

    int rowCount = 0, colCount = 0;
    bool inHeader = false;
    bool inFooter = false;
    bool inBody = false;
    wxUnusedVar(inHeader);
    wxUnusedVar(inFooter);
    wxUnusedVar(inBody);
    int thisRowColCount = 0; // The column count for the current row
    int headerStartRow = -1;
    int headerEndRow = -1;
    int footerStartRow = -1;
    int footerEndRow = -1;

    // Now find the number of columns and rows from looking at cells and row divisions
    tag = tableStartTag;

    while (tag && !(tag->NameIs(wxT("table")) && tag->IsClose()))
    {
        // Don't process any deeper tables
        if (wxSimpleHtmlRecursionHelper::SkipDeeperElement(& tag, wxT("table"), tableLevel) || !tag)
            continue;

        if ((tag->NameIs(wxT("td")) || tag->NameIs(wxT("th"))))
        {
            if (tag->IsOpen())
            {
                int colSpan = 1;
                wxString colSpanStr;
                tag->GetAttributeValue(colSpanStr, wxT("colspan"));
                if (!colSpanStr.IsEmpty())
                    colSpan = wxAtoi(colSpanStr);
                thisRowColCount += colSpan;
            }
            else
            {
            }
        }
        else if (tag->NameIs(wxT("tr")))
        {
            if (tag->IsOpen())
            {
                rowCount ++;
                thisRowColCount = 0;
            }
            else
            {
                maxColsFromCells = wxMax(maxColsFromCells, thisRowColCount);
            }
        }
        else if (tag->NameIs(wxT("thead")))
        {
            if (tag->IsOpen())
            {
                inHeader = true;
                headerStartRow = rowCount;
            }
            else
            {
                inHeader = false;
                headerEndRow = rowCount-1; // because rowCount has been incremented at the start of tr
            }
        }
        else if (tag->NameIs(wxT("tfoot")))
        {
            if (tag->IsOpen())
            {
                inFooter = true;
                footerStartRow = rowCount;
            }
            else
            {
                inFooter = false;
                footerEndRow = rowCount-1; // because rowCount has been incremented at the start of tr
            }
        }
        else if (tag->NameIs(wxT("tbody")))
        {
            if (tag->IsOpen())
            {
                inBody = true;
            }
            else
            {
                inBody = false;
            }
        }

        tag = tag->GetNext();
    }

    colCount = wxMax(maxColsFromCells, colGroupsMaxColCount);

    // Now we should know the number of columns and rows. Create the table,
    // and look through the rows and cells applying attributes.

    if (colCount > 0 && rowCount > 0)
    {
        // We also have to take account of row spans which can mean cells being missed out
        // of subequent rows. So keep running totals of these spans, for each column.
        wxArrayInt rowSpans;
        int i;
        for (i = 0; i < colCount; i++)
            rowSpans.Add(0); // If the current value for a column is zero, we don't need to insert 'missing' cells.

        table.CreateTable(rowCount, colCount);

        // At this point we are ready to start populating the table.
        tag = tableStartTag;

        int currentRow = 0;
        int currentCol = 0;
        int currentSpan = 0;

        wxRichTextAttr rowAttributes;

        while (tag && !(tag->NameIs(wxT("table")) && tag->IsClose()))
        {
            // Don't process any deeper tables
            if (wxSimpleHtmlRecursionHelper::SkipDeeperElement(& tag, wxT("table"), tableLevel) || !tag)
                continue;

            if ((tag->NameIs(wxT("td")) || tag->NameIs(wxT("th"))))
            {
                if (tag->IsOpen())
                {
                    // If we have rowspans impingeing on our current row, then
                    // we won't see cells at this point, so skip to the first
                    // position where we aren't affected by a rowspan.
                    wxASSERT(currentCol < (int) rowSpans.GetCount());
                    while (currentCol < (int) rowSpans.GetCount() && rowSpans[currentCol] > 0)
                        currentCol ++;

                    wxRichTextAttr cellAttr;
                    int colSpan = 1, rowSpan = 1; // How does rowspan affect specification of that cell in the next row??
                    wxSimpleHtmlExtraCSSInfo extraInfo;
                    wxRichTextProperties properties;
                    ParseTableElementAttributes(tag, tableParseData, globalParseData, cellAttr, extraInfo, colSpan, rowSpan, properties);
                    currentSpan = colSpan - 1;

                    // Make a note that subsequent rows will be affected by the rowspan
                    if (rowSpan > 1)
                        rowSpans[currentCol] = rowSpan;

                    if (currentCol < table.GetColumnCount() && currentRow < table.GetRowCount())
                    {
                        wxRichTextCell* cell = table.GetCell(currentRow, currentCol);
                        if (colSpan > 1)
                            cell->SetColSpan(colSpan);
                        if (rowSpan > 1)
                            cell->SetRowSpan(rowSpan);

                        wxRichTextAttr overallAttr = cellDefaults;
                        if (tag->NameIs(wxT("th")))
                        {
                            // Defaults for th
                            overallAttr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                            overallAttr.SetFontWeight(wxFONTWEIGHT_BOLD);
                        }

                        // Apply any colgroup attributes
                        if (currentCol < (int)columnDataExpanded.GetCount())
                            overallAttr.Apply(columnDataExpanded[currentCol].m_cellAttributes);

                        overallAttr.Apply(rowAttributes);
                        overallAttr.Apply(cellAttr);

                        int c;
                        for (c = 0; c < colSpan; c++)
                        {
                            wxRichTextCell* thisCell = table.GetCell(currentRow, currentCol + c);
                            thisCell->GetAttributes() = overallAttr;
                        }

                        cell->Clear();

                        wxString tagName = tag->GetName();
                        int tagLevel = tag->GetLevel();

                        // Go past the td/th
                        tag = tag->GetNext();

                        // Now parse the actual data in the cell, up until the close of the td or th tag
                        CloseParagraph(& parseData.currentParagraph, cell, true /* delete para */);

                        wxRichTextHTMLParseData newParseData;

                        ParseMain(& tag, tagName, tagLevel, newParseData, globalParseData, originalStyleSheet, cell, buffer);

                        // Go back so we can re-parse the </td> or </th>
                        if (tag)
                            tag = tag->GetPrevious(tag->GetParent());
                        CloseParagraph(& newParseData.currentParagraph, cell, true /* delete para */);
                    }
                }
                else
                {
                    // We need to advance the current column more if we have a span.
                    currentCol += (currentSpan+1);
                    currentSpan = 0;
                }
            }
            else if (tag->NameIs(wxT("tr")))
            {
                if (tag->IsOpen())
                {
                    currentCol = 0;

                    rowAttributes = wxRichTextAttr();
                    int dummyC, dummyR;
                    wxSimpleHtmlExtraCSSInfo extraInfo;
                    wxRichTextProperties properties;
                    ParseTableElementAttributes(tag, tableParseData, globalParseData, rowAttributes, extraInfo, dummyC, dummyR, properties);
                }
                else
                {
                    // Adjust the row spans now we've consumed a row
                    int i;
                    for (i = 0; i < colCount; i++)
                        if (rowSpans[i] > 0)
                            rowSpans[i] --;

                    currentRow ++;
                }
            }
            else if (tag->NameIs(wxT("caption")))
            {
                if (tag->IsOpen())
                {
                    int dummyC, dummyR;
                    wxRichTextProperties properties;
                    ParseTableElementAttributes(tag, tableParseData, globalParseData, captionAttributes, captionExtraInfo, dummyC, dummyR, properties);

                    wxString tagName = tag->GetName();
                    int tagLevel = tag->GetLevel();

                    // Go past the caption
                    tag = tag->GetNext();
                    ParseMain(& tag, tagName, tagLevel, parseData, globalParseData, originalStyleSheet, & captionBuffer, buffer);

                    // Go back so we can re-parse the </caption>
                    if (tag)
                        tag = tag->GetPrevious(tag->GetParent());
                    CloseParagraph(& parseData.currentParagraph, & captionBuffer, true /* delete para */);
                }
            }
            
            if (tag)
                tag = tag->GetNext();
        }

        // Now check that all cells have at least one paragraph, and finish
        // off style processing
        int r, c;
        for (r = 0; r < table.GetRowCount(); r++)
        {
            for (c = 0; c < table.GetColumnCount(); c++)
            {
                wxRichTextCell* cell = table.GetCell(r, c);

                ApplyStylesToContainerParagraphs(cell, cell->GetAttributes(),
                        tableParseData, globalParseData, originalStyleSheet, buffer, true /* apply the container part of the style to the cell */);
            }
        }

        // Similarly, process the caption buffer and ensure everything is correct
        if (captionBuffer.GetChildren().GetCount() > 0)
        {
            ApplyStylesToContainerParagraphs(& captionBuffer, captionAttributes,
                    parseData, globalParseData, originalStyleSheet, buffer, false /* don't apply the container part of the style */);
        }

        // Swap head/foot rows to be at start and end
        if (headerStartRow == 0 && headerEndRow != -1)
        {
            // Assume for now that the header is always at the start. If not,
            // ignore.
            table.GetProperties().SetProperty(wxT("HeaderRows"), long(headerEndRow - headerStartRow + 1));
        }

        if (footerStartRow != -1 && footerEndRow != -1)
        {
            // Check if the footer is already at the end
            if (footerEndRow == (table.GetRowCount()-1))
            {
                // Do nothing
            }
            else
            {
                // We will have to move the footer to the end.
                int i;
                for (i = 0; i < (footerEndRow - footerStartRow + 1); i++)
                {
                    wxRichTextObjectPtrArray row = table.GetCells()[footerStartRow];
                    table.GetCells().RemoveAt(footerStartRow);
                    table.GetCells().Add(row);
                }
            }
            table.GetProperties().SetProperty(wxT("FooterRows"), long(footerEndRow - footerStartRow + 1));
        }

        if (savedPara)
            parseData.currentParagraph = savedPara;
        else
            NewParagraphForContext(& parseData.currentParagraph, container, globalParseData.defaultParaStyle, parseData, globalParseData);

        if (captionBuffer.GetChildren().GetCount() > 0 && captionExtraInfo.m_captionSide != wxSimpleHtmlExtraCSSInfo::CaptionSide_Bottom)
        {
            CloseParagraph(& parseData.currentParagraph, container, true);

            // Append caption
            RichTextUtilities::AppendBuffer(captionBuffer, * container);

            NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
        }

        // Sort the table cells in the children list in case they got out of order
        RichTextUtilities::SortTableChildren(& table);

        // Append the table
        parseData.currentParagraph->AppendChild(table.Clone());

        CloseParagraph(& parseData.currentParagraph, container, true);

        if (captionBuffer.GetChildren().GetCount() > 0 && captionExtraInfo.m_captionSide == wxSimpleHtmlExtraCSSInfo::CaptionSide_Bottom)
        {
            // Append caption
            RichTextUtilities::AppendBuffer(captionBuffer, * container);

            NewParagraph(& parseData.currentParagraph, container, globalParseData.defaultParaStyle);
        }
    }
    else
    {
        // Failure
        if (savedPara)
            delete savedPara;
    }

    // Don't advance the tag here because after parsing the table from ParseMain, we'll
    // advance the tag at the end of the loop.
#if 0
    if (tag && tag->NameIs(wxT("table")) && tag->IsClose())
        tag = tag->GetNext();
#endif

    (*tableTag) = tag;

    return true;
}

// Apply alignment to the parent paragraph if the element wanted to be aligned.
bool wxRichTextHTMLAdvHandler::ApplyAlignmentToParentParagraph(wxRichTextAttr& elementAttr, wxRichTextParagraph* para, wxRichTextHTMLGlobalParseData& globalParseData)
{
    if (elementAttr.HasAlignment() && elementAttr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
    {
        if (para && (!para->GetAttributes().HasAlignment() || (para->GetAttributes().GetAlignment() != wxTEXT_ALIGNMENT_CENTRE)))
        {
            wxString paraStyleName = para->GetAttributes().GetParagraphStyleName();
            wxRichTextParagraphStyleDefinition* d = m_buffer->GetStyleSheet()->FindParagraphStyle(paraStyleName);
            if (d)
            {
                wxString baseStyleName;
                wxRichTextAttr a;
                if (wxAutomaticStylesHelper::IsAutomaticStyle(paraStyleName))
                {
                    a = d->GetStyleMergedWithBase(m_buffer->GetStyleSheet());
                    a.SetParagraphStyleName(wxEmptyString);
                    a.SetFlags(a.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
                    baseStyleName = wxT("p");
                }
                else
                {
                    baseStyleName = paraStyleName;
                }

                a.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                wxString overrideName = wxEmptyString;
                bool createdNewStyle = false;
                wxRichTextParagraphStyleDefinition* d2 = globalParseData.helper.FindOrCreateAutoParagraphStyle(m_buffer->GetStyleSheet(), a, baseStyleName, createdNewStyle, overrideName);
                if (d2)
                {
                    para->GetAttributes() = d2->GetStyle();
                    para->GetAttributes().SetParagraphStyleName(d2->GetName());
                }
            }
        }
        
        // If a box gets an alignment, it causes layout problems (text floating to right of box)
        // because alignment gets applied by the paragraph and the box.
        elementAttr.SetAlignment(wxTEXT_ALIGNMENT_DEFAULT);
        elementAttr.SetFlags(elementAttr.GetFlags() & ~wxTEXT_ATTR_ALIGNMENT);
    }
    return true;
}

/*

<colgroup align=" { center | char | justify | left | right } "span="number" valign=" { baseline | bottom | middle | top } "
   width=" { number | percentage } ">
</colgroup>


*/

bool wxRichTextHTMLAdvHandler::ParseTableElementAttributes(wxSimpleHtmlTag* tag, wxRichTextHTMLParseData& parseData,
    wxRichTextHTMLGlobalParseData& globalParseData, wxRichTextAttr& attr, wxSimpleHtmlExtraCSSInfo& extraInfo, int& colSpan, int& rowSpan,
    wxRichTextProperties& properties)
{
    wxString suggestedStyleName;

    SearchClassesForElement(tag->GetName(), tag, globalParseData.parser, parseData.divClassStack,
        wxTEXT_ATTR_PARAGRAPH_STYLE_NAME, suggestedStyleName, attr, extraInfo, properties);

    // Eliminate indentation that may have erroneously been interpreted from margin
    attr.SetLeftIndent(0, 0);
    attr.SetRightIndent(0);
    attr.SetFlags(attr.GetFlags() & ~(wxTEXT_ATTR_LEFT_INDENT|wxTEXT_ATTR_RIGHT_INDENT));

    wxString colSpanStr;
    tag->GetAttributeValue(colSpanStr, wxT("colspan"));
    if (!colSpanStr.IsEmpty())
        colSpan = wxAtoi(colSpanStr);
    else
    {
        // For col elements within colgroup
        tag->GetAttributeValue(colSpanStr, wxT("span"));
        if (!colSpanStr.IsEmpty())
            colSpan = wxAtoi(colSpanStr);
        else
            colSpan = 1;
    }

    wxString rowSpanStr;
    tag->GetAttributeValue(rowSpanStr, wxT("rowspan"));
    if (!rowSpanStr.IsEmpty())
        rowSpan = wxAtoi(rowSpanStr);
    else
        rowSpan = 1;

    wxString widthStr;
    tag->GetAttributeValue(widthStr, wxT("width"));
    if (!widthStr.IsEmpty())
    {
        if (widthStr == wxT("0*"))
        {
            // Do nothing - no width
        }
        else
        {
            attr.GetTextBoxAttr().GetSize().GetWidth() = ParseRichTextDimension(widthStr);
        }
    }

    wxString heightStr;
    tag->GetAttributeValue(heightStr, wxT("height"));
    if (!heightStr.IsEmpty())
    {
        if (heightStr == wxT("0*"))
        {
            // Do nothing - no width
        }
        else
        {
            attr.GetTextBoxAttr().GetSize().GetHeight() = ParseRichTextDimension(heightStr);
        }
    }

    wxString align;
    tag->GetAttributeValue(align, wxT("align"));
    if (!align.IsEmpty())
    {
        if (align == wxT("left"))
            attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
        else if (align == wxT("center"))
            attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
        else if (align == wxT("right"))
            attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
        else if (align == wxT("justify"))
            attr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);
    }
    
    wxString vAlign;
    tag->GetAttributeValue(vAlign, wxT("valign"));
    if (!vAlign.IsEmpty())
    {
        if (vAlign== wxT("top"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);
        else if (vAlign == wxT("center"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);
        else if (vAlign == wxT("bottom"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM);
        else if (vAlign == wxT("none"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_NONE);
        else if (vAlign == wxT("baseline"))
        {
            // Unimplemented
        }
    }
    
    wxString borderStr;
    tag->GetAttributeValue(borderStr, wxT("border"));
    if (!borderStr.IsEmpty())
    {
        if (borderStr != wxT("0"))
        {
            wxTextAttrDimension dim(ParseRichTextDimension(borderStr));
            if (dim.IsValid())
            {
                attr.GetTextBoxAttr().GetBorder().GetLeft().SetWidth(dim);
                attr.GetTextBoxAttr().GetBorder().GetRight().SetWidth(dim);
                attr.GetTextBoxAttr().GetBorder().GetTop().SetWidth(dim);
                attr.GetTextBoxAttr().GetBorder().GetBottom().SetWidth(dim);
            }
        }
        else
        {
            attr.GetTextBoxAttr().GetBorder().GetLeft().Reset();
            attr.GetTextBoxAttr().GetBorder().GetRight().Reset();
            attr.GetTextBoxAttr().GetBorder().GetTop().Reset();
            attr.GetTextBoxAttr().GetBorder().GetBottom().Reset();
        }
    }

    // For table, interpret as padding around cells and between border and cells.
    // cellpadding is dealt with at a higher level because it refers to
    // a value that's not in this attribute object, i.e. the padding within cells.

    // TODO: check that we can't put cellspacing in cells since that would
    // change the wrong values

    wxString cellSpacingStr;
    tag->GetAttributeValue(cellSpacingStr, wxT("cellspacing"));
    if (!cellSpacingStr.IsEmpty())
    {
        wxTextAttrDimension dim(ParseRichTextDimension(cellSpacingStr));
        if (dim.IsValid())
        {
            attr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(dim);
            attr.GetTextBoxAttr().GetPadding().GetRight().SetValue(dim);
            attr.GetTextBoxAttr().GetPadding().GetTop().SetValue(dim);
            attr.GetTextBoxAttr().GetPadding().GetBottom().SetValue(dim);
        }
    }

    wxString bgcolorStr;
    tag->GetAttributeValue(bgcolorStr, wxT("bgcolor"));
    if (!bgcolorStr.IsEmpty())
    {
        wxColour colour(ParseColour(bgcolorStr));
        if (colour.IsOk())
            attr.SetBackgroundColour(colour);
    }

    // TODO: what other table/cell/row attributes should we parse?

    return true;
}

/// Splits a single container/paragraph style and ensures the container paragraphs have correct styles.
bool wxRichTextHTMLAdvHandler::ApplyStylesToContainerParagraphs(wxRichTextParagraphLayoutBox* container, const wxRichTextAttr& allAttr,
        wxRichTextHTMLParseData& parseData, wxRichTextHTMLGlobalParseData& globalParseData, wxRichTextStyleSheet& originalStyleSheet, wxRichTextBuffer* buffer, bool applyToContainer)
{
    if (container->GetChildren().GetCount() == 0)
    {
        wxRichTextAttr attr;
        attr.SetParagraphStyleName(wxT("Normal"));
        container->AddParagraph(wxEmptyString);
        RichTextUtilities::GetFirstParagraph(*container)->SetAttributes(attr);
    }

    // Split into box and paragraph styles
    wxRichTextAttr cellAttr, paraAttr;
    wxRichTextAttr allAttr1 = allAttr;
    allAttr1.SetFlags(allAttr1.GetFlags() & wxTEXT_ATTR_BACKGROUND_COLOUR);
    cellAttr.Apply(allAttr1);

    wxRichTextAttr allAttr2 = allAttr;
    allAttr2.SetFlags(allAttr2.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
    allAttr2.GetTextBoxAttr().Reset();
    paraAttr.Apply(allAttr2);

    if (applyToContainer)
        container->GetAttributes() = cellAttr;

    ApplyDefaultPaddingIfNecessary(container->GetAttributes());

    // EXPERIMENTAL: turn any outlines to borders since some Epubs may (strangely)
    // be formatted using outline attributes. Actually no, this was a misunderstanding.
    // It's unlikely this would happen.
#if 0
    if (cellAttr.GetTextBoxAttr().GetOutline().GetLeft().IsValid())
    {
         if (!cellAttr.GetTextBoxAttr().GetBorder().GetLeft().IsValid())
             cellAttr.GetTextBoxAttr().GetBorder().GetLeft() = cellAttr.GetTextBoxAttr().GetOutline().GetLeft();
         cellAttr.GetTextBoxAttr().GetOutline().GetLeft().Reset();
    }
    if (cellAttr.GetTextBoxAttr().GetOutline().GetTop().IsValid())
    {
         if (!cellAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid())
             cellAttr.GetTextBoxAttr().GetBorder().GetTop() = cellAttr.GetTextBoxAttr().GetOutline().GetTop();
         cellAttr.GetTextBoxAttr().GetOutline().GetTop().Reset();
    }
    if (cellAttr.GetTextBoxAttr().GetOutline().GetRight().IsValid())
    {
         if (!cellAttr.GetTextBoxAttr().GetBorder().GetRight().IsValid())
             cellAttr.GetTextBoxAttr().GetBorder().GetRight() = cellAttr.GetTextBoxAttr().GetOutline().GetRight();
         cellAttr.GetTextBoxAttr().GetOutline().GetRight().Reset();
    }
    if (cellAttr.GetTextBoxAttr().GetOutline().GetBottom().IsValid())
    {
         if (!cellAttr.GetTextBoxAttr().GetBorder().GetBottom().IsValid())
             cellAttr.GetTextBoxAttr().GetBorder().GetBottom() = cellAttr.GetTextBoxAttr().GetOutline().GetBottom();
         cellAttr.GetTextBoxAttr().GetOutline().GetBottom().Reset();
    }
#endif

    // Apply the remaining paragraph attributes and check for no paragraph style name
    wxRichTextIterator it(container);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        if (!paraAttr.IsDefault())
        {
            wxString baseStyleName = para->GetAttributes().GetParagraphStyleName();

            // If possible, reduce the number of attributes by comparing with the existing definition
            if (!baseStyleName.IsEmpty())
            {
                wxRichTextParagraphStyleDefinition* existingDef = buffer->GetStyleSheet()->FindParagraphStyle(baseStyleName);

                // Also we need to check the original style sheet, which we cleared out of the way
                // in order to do a clean parse of styles.
                if (!existingDef)
                    existingDef = originalStyleSheet.FindParagraphStyle(baseStyleName);
                if (existingDef)
                {
                    wxRichTextAttr existingAttr = existingDef->GetStyle();
                    existingAttr.SetFlags(existingAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                    wxRichTextAttr remainingAttr;
                    remainingAttr.Apply(paraAttr, & existingAttr);

                    if (remainingAttr.GetFlags() == 0)
                        paraAttr = wxRichTextAttr();
                    else
                        paraAttr = remainingAttr;
                }
            }

            if (paraAttr.IsDefault() && !baseStyleName.IsEmpty())
            {
                para->GetAttributes().SetParagraphStyleName(baseStyleName);
            }
            else
            {
                bool createdNewStyle = false;            
                wxRichTextParagraphStyleDefinition* def =
                    globalParseData.helper.FindOrCreateAutoParagraphStyle(buffer->GetStyleSheet(), paraAttr, baseStyleName, createdNewStyle, wxEmptyString);
                if (def)
                {
                    para->GetAttributes() = def->GetStyleMergedWithBase(buffer->GetStyleSheet());
                    para->GetAttributes().SetParagraphStyleName(def->GetName());
                }
            }
        }
        else if (para->GetAttributes().GetParagraphStyleName().IsEmpty())
        {
            para->GetAttributes().SetParagraphStyleName(globalParseData.defaultParaStyle);
        }

        it.NextParagraph();
    }
    return true;
}

#endif

wxString wxRichTextHTMLAdvHandler::ExtractBookmark(wxSimpleHtmlTag* tag)
{
    if ((tag->HasAttribute(wxT("name")) || tag->HasAttribute(wxT("id"))) && HasFlags(wxRICHTEXT_HANDLER_STORE_BOOKMARKS))
    {
        // I don't think this is necessary
        //wxASSERT_MSG(!m_htmlFilename.IsEmpty(), wxT("We need to know our own filename to store bookmarks"));
        
        wxString aName;
        if (tag->HasAttribute(wxT("name")))
            tag->GetAttributeValue(aName, wxT("name"));
        else
            tag->GetAttributeValue(aName, wxT("id"));
        MakeBookmarkValid(aName);
        return aName;
        //wxString bookmark = m_htmlFilename + wxT("#") + aName;
        //return bookmark;
    }
    else
        return wxEmptyString;
}

// Get the attributes for this item
wxRichTextAttr wxRichTextHTMLAdvHandler::GetListItemAttributes(wxRichTextHTMLParseData& parseData, wxRichTextStyleSheet* styleSheet,
    const wxString paraStyleName1)
{
    wxString paraStyleName(paraStyleName1);
    wxRichTextParagraphStyleDefinition* paraStyle = NULL;
    wxRichTextListStyleDefinition* listStyle = NULL;
    wxString listTagName = parseData.listTypes[parseData.currentListLevel];

    wxString actualListStyleName(parseData.listStyles[parseData.currentListLevel]);
    if (actualListStyleName.IsEmpty())
    {
        // Determine the style
        if (listTagName == wxT("ul"))
            actualListStyleName = wxT("Bullet List 1");
        else if (listTagName == wxT("ol"))
            actualListStyleName = wxT("Numbered List 1");
        else
            actualListStyleName = wxT("Bullet List 1");
    }

    if (styleSheet)
    {
        if (!paraStyleName.IsEmpty())
            paraStyle = styleSheet->FindParagraphStyle(paraStyleName);
        if (!actualListStyleName.IsEmpty())
            listStyle = styleSheet->FindListStyle(actualListStyleName);
    }

#if 0
    if (m_cssStyleSheet)
    {
        wxSimpleHtmlStyle* s = m_cssStyleSheet->FindClass(listTagName);
        if (s)
        {
        }
    }
#endif

    wxRichTextAttr attr;

    if (paraStyle && styleSheet)
    {
        attr = paraStyle->GetStyleMergedWithBase(styleSheet);

        if (attr.HasLeftIndent())
        {
            attr.SetLeftIndent(0, 0);
            attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT);

            wxRichTextParagraphStyleDefinition* def2 = FindOrCreateParagraphStyle(styleSheet, attr, paraStyleName);
            if (def2)
            {
                paraStyleName = def2->GetName();
            }
        }
    }

    attr.SetParagraphStyleName(paraStyleName);
    attr.SetListStyleName(actualListStyleName);

    if (listStyle && styleSheet)
    {
        wxRichTextAttr listAttr = listStyle->GetCombinedStyle(parseData.currentListLevel, styleSheet);
        attr.Apply(listAttr);

    }
    attr.SetBulletNumber(parseData.listLevels[parseData.currentListLevel]);
    attr.SetOutlineLevel(parseData.currentListLevel);

    return attr;
}

/// Start character formatting - add attributes to a stack, the top of which will be used to format text objects

/*

Problem: Don't want to create a new auto style for each URL.

  */


bool wxRichTextHTMLAdvHandler::StartCharacterFormatting(wxHtmlRichTextAttrArray& stack, wxArrayString& nameStack, const wxRichTextAttr& attr, wxRichTextStyleSheet* sheet, wxAutomaticStylesHelper& helper)
{
    wxRichTextAttr attr2(attr);

    if (attr2.HasCharacterStyleName())
        nameStack.Insert(attr2.GetCharacterStyleName(), 0);
    else
        nameStack.Insert(wxEmptyString, 0);

    // If just a style name, apply the actual attributes
    if (attr2.GetFlags() == wxTEXT_ATTR_CHARACTER_STYLE_NAME)
    {
        wxRichTextCharacterStyleDefinition* charDef = sheet->FindCharacterStyle(attr.GetCharacterStyleName());
        if (charDef)
            attr2 = charDef->GetStyleMergedWithBase(sheet);
    }

    // Combine with the current text style
    if (stack.GetCount() > 0)
        attr2.Apply(stack[0]);

    bool hasURL = attr2.HasURL();
    wxString url = attr2.GetURL();

    // Eliminate URL since it shouldn't be part of an automatic style
    if (hasURL)
    {
        attr2.SetURL(wxEmptyString);
        attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_URL);
    }

    // We'll make another character style if we need to
    attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

    // Name the style
    if (sheet && (attr2.GetFlags() != 0) /* && ((attr2.GetFlags() & wxTEXT_ATTR_CHARACTER_STYLE_NAME) == 0) */)
    {
        bool createdNewStyle = false;
        
        wxRichTextCharacterStyleDefinition* charDef =
            helper.FindOrCreateAutoCharacterStyle(sheet, attr2, wxEmptyString, createdNewStyle);
        if (charDef)
            attr2.SetCharacterStyleName(charDef->GetName());
    }

    if (hasURL)
        attr2.SetURL(url);

    stack.Insert(attr2, 0);
    
    return true;
}

/// End character formatting
bool wxRichTextHTMLAdvHandler::EndCharacterFormatting(wxHtmlRichTextAttrArray& stack, wxArrayString& nameStack)
{
    if (stack.GetCount() > 0)
        stack.RemoveAt(0);

    if (nameStack.GetCount() > 0)
        nameStack.RemoveAt(0);

    return true;
}

/// Apply character formatting
wxTextAttrEx wxRichTextHTMLAdvHandler::ApplyCurrentCharacterFormatting(wxHtmlRichTextAttrArray& stack, wxArrayString& nameStack, wxRichTextStyleSheet* sheet)
{
    if (stack.GetCount() == 0)
        return wxTextAttrEx();

    // If we have just one, named syle, use that.
    if (nameStack.GetCount() == 1 && !nameStack[0].IsEmpty())
    {
        wxRichTextCharacterStyleDefinition* charDef = sheet->FindCharacterStyle(nameStack[0]);
        if (charDef)
        {
            wxTextAttrEx attr(charDef->GetStyle());
            attr.SetCharacterStyleName(charDef->GetName());
            if (stack.GetCount() > 0 && stack[0].HasURL())
                attr.SetURL(stack[0].GetURL());
            return attr;
        }
    }
    return wxMakeTextAttrEx(stack[0], m_fontTable);
}

// Sets variables in the global parse data.
void wxRichTextHTMLAdvHandler::InitGlobalParseData(wxRichTextHTMLGlobalParseData& parseData)
{
    // TODO: expand this
    parseData.entities.Add(wxT("copy"));
    parseData.equivalents.Add(wxT("copyright"));

    parseData.entities.Add(wxT("nbsp"));
    parseData.equivalents.Add(wxT(" "));

    parseData.firstParaStyle = m_firstParagraphStyle;
    parseData.otherParaStyle = m_subsequentParagraphStyle;
    parseData.defaultParaStyle = parseData.otherParaStyle;
    if (parseData.defaultParaStyle.IsEmpty())
        parseData.defaultParaStyle = wxT("Normal");
    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS))
        parseData.defaultParaStyle = wxT("p");
}

// Create a paragraph if necessary (at the start or end of paragraph),
// adding the old one to the buffer.
bool wxRichTextHTMLAdvHandler::NewParagraph(wxRichTextParagraph** para, wxRichTextParagraphLayoutBox* container, const wxString& paraStyle)
{
    if ((*para) && (*para)->GetChildren().GetCount() > 0)
    {
        container->AppendChild((*para));
        (*para) = NULL;
    }
    
    if (!(*para))
        (*para) = new wxRichTextParagraph(container);

    (*para)->GetAttributes().SetParagraphStyleName(paraStyle);
    
    return true;
}

// Create a paragraph if necessary (at the start or end of paragraph),
// adding the old one to the buffer.
bool wxRichTextHTMLAdvHandler::NewParagraph(wxRichTextParagraph** para, wxRichTextParagraphLayoutBox* container, const wxRichTextAttr& attr)
{
    if ((*para) && (*para)->GetChildren().GetCount() > 0)
    {
        container->AppendChild((*para));
        (*para) = NULL;
    }
    
    if (!(*para))
        (*para) = new wxRichTextParagraph(container);

    (*para)->GetAttributes() = wxMakeTextAttrEx(attr, m_fontTable);
    
    return true;
}

// Closes the paragraph and ensures that following text starts in its own paragraph
bool wxRichTextHTMLAdvHandler::CloseParagraph(wxRichTextParagraph** para, wxRichTextParagraphLayoutBox* container, bool deletePara)
{
    if ((*para) && (*para)->GetChildren().GetCount() > 0)
    {
        container->AppendChild((*para));
        (*para) = NULL;
    }
    else if (deletePara)
    {
        if (*para)
        {
            delete (*para);
            (*para) = NULL;
        }
    }

    return true;
}

// Create a paragraph if necessary (at the start or end of paragraph),
// taking into account the context of divs etc. that might be active.
bool wxRichTextHTMLAdvHandler::NewParagraphForContext(wxRichTextParagraph** para, wxRichTextParagraphLayoutBox* container, const wxString& paraStyle, wxRichTextHTMLParseData& parseData, wxRichTextHTMLGlobalParseData& globalParseData)
{
    if ((*para) && (*para)->GetChildren().GetCount() > 0)
    {
        container->AppendChild((*para));
        (*para) = NULL;
    }
    
    if (!(*para))
        (*para) = new wxRichTextParagraph(container);

    wxString paraStyleName = paraStyle;
    if (HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && m_buffer->GetStyleSheet())
    {
        wxString styleName;
        WXRICHTEXTPROPERTIES properties;

        if (ProcessElementStyle(wxT("p"), NULL, wxTEXT_ATTR_PARAGRAPH_STYLE_NAME,
            wxT("Normal"), wxEmptyString, /* override name */
            styleName, m_buffer->GetStyleSheet(), globalParseData.helper, globalParseData.parser, parseData.divClassStack, properties))
        {
            paraStyleName = styleName;
        }
    }

    (*para)->GetAttributes().SetParagraphStyleName(paraStyleName);
    
    return true;
}

// Called before an element is appended to the current paragraph, this checks whether
// a paragraph tag has been seen. If not, the buffer is marked as a partial fragment,
// because it doesn't have paragraph tags in the (usually) final chunk of text, indicating
// that it's just a span of text. This is the case for content pasted from Word, at least,
// and allows us to paste without changing the current paragaph style or including a paragraph return.
void wxRichTextHTMLAdvHandler::CheckForPartialFragment(wxRichTextHTMLParseData& parseData)
{
    if (m_buffer && HasFlags(wxRICHTEXT_HANDLER_XHTML))
    {
        m_buffer->SetPartialParagraph((parseData.inParagraph <= 0) && (parseData.currentListLevel <= 0));
    }
}

// Add text to the current paragraph
wxRichTextPlainText* wxRichTextHTMLAdvHandler::NewText(wxRichTextParagraph* para, const wxString& text)
{
    if (para)
    {
        wxRichTextPlainText* plainText = new wxRichTextPlainText(text, para);
        para->AppendChild(plainText);

        return plainText;
    }
    else
        return NULL;
}

// Add image to the current paragraph, returning a pointer to the image object.
wxRichTextImage* wxRichTextHTMLAdvHandler::NewImage(wxRichTextParagraph* para, const wxRichTextImageBlock& block)
{
    if (para)
    {
        wxRichTextImage* imageObj = new wxRichTextImage(block, para);
        para->AppendChild(imageObj);

        return imageObj;
    }
    else
        return NULL;
}

/*
 * We need to output only _changes_ in character formatting.
 */

bool wxRichTextHTMLAdvHandler::DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream)
{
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
bool wxRichTextHTMLAdvHandler::SaveTextStream(wxRichTextBuffer *buffer, wxTextOutputStream& str)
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

    {
        // Also check for paragraph ids so we don't generate duplicate image ids
        wxRichTextIterator it2(buffer);
        it2.FirstParagraph();
        while (it2.HasParagraph())
        {
            wxRichTextParagraph* p = it2.GetCurrentParagraph();
            if (p->GetProperties().HasProperty(wxT("Id")))
            {
                wxString id = p->GetProperties().GetPropertyString(wxT("Id"));
                if (!id.IsEmpty())
                {
                    MakeBookmarkValid(id);
                    m_usedIds.Add(id);
                }
            }

            it2.NextParagraph();
        }
    }

    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
    {
        str << wxT("<html>\n");
        str << wxT("<head>\n");
        if (!GetEncoding().IsEmpty())
            str << wxT("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=") << GetEncoding() << wxT("\" />\n");
        
        if (buffer->GetStyleSheet() && HasFlags(wxRICHTEXT_HANDLER_PREPEND_CSS_DEFINITIONS))
        {
            Notify(_("Writing CSS"));
            
            str << wxT("<style type=\"text/css\">\n");
            
            WriteCSS(str, buffer->GetStyleSheet());
            
            str << wxT("</style>\n");
        }
        
        str << wxT("</head>\n");
        str << wxT("<body>\n");
    }
    
    if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        OutputFont(buffer->GetAttributes(), str);
    
    OutputBuffer(buffer, /* stream, */ str);
    
    if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        str << wxT("</font>");
    
    if (!HasFlags(wxRICHTEXT_HANDLER_NO_HEADER_FOOTER))
        str << wxT("</body></html>");
    
    //str << wxT("\n");

    m_buffer = NULL;

    return true;
}

// Output the buffer
bool wxRichTextHTMLAdvHandler::OutputBuffer(wxRichTextBuffer* buffer, /* wxOutputStream& stream, */ wxTextOutputStream& str)
{
    int paragraphCount = 1;

    return OutputContainer(buffer, * buffer, /* stream, */ str, paragraphCount);
}
    
bool wxRichTextHTMLAdvHandler::OutputContainer(wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                                               /* wxOutputStream& stream, */ wxTextOutputStream& str,
                                               int& paragraphCount)
{
    wxRichTextHTMLContainerData containerData;

    wxTextAttrEx currentParaStyle = buffer->GetAttributes();
    wxTextAttrEx currentCharStyle = buffer->GetAttributes();

    wxAutomaticStylesHelperHTML helper(this, buffer);

    containerData.m_blockQuoteNeedsTermination = false;
    containerData.m_inBlockQuote = 0;
    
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
#ifdef wxHAVE_RICHTEXT2
            if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && !HasFlags(wxRICHTEXT_HANDLER_XHTML))
            {
                // For simple HTML: don't add a P at the end of a container, or it will
                // add a spurious vertical space.
                wxRichTextParagraphLayoutBox* container = wxDynamicCast(para->GetParent(), wxRichTextParagraphLayoutBox);
                if (container && (para == RichTextUtilities::GetLastParagraph(* container)))
                    paraData.m_noParagraphElement = true;
            }
#endif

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

            wxString containerBookmark;

#ifdef wxHAVE_RICHTEXT2
            if (!RichTextUtilities::GetId(para).IsEmpty())
            {
                containerBookmark = RichTextUtilities::GetId(para);
                MakeBookmarkValid(containerBookmark);
            }
#endif
            bool suppressParaTags = ShouldOmitParagraphTags(para);

            // Check if there are HTML objects that force p tag omission
            if (!suppressParaTags && wxRichTextHTMLObjectTemplate::GetHTMLObjectsEnabled() && ContainsHTMLObjectsWithNoParagraphWrapper(para))
                suppressParaTags = true;
            
            // Find the first bookmark and insert it before a paragraph, or we can end up with
            // non-working styles in Mobipocket when navigating from a link.
            // Also, if the bookmark is the first object in the paragraph, use it for the container id
            // even in non-Mobi mode.
            // This isn't going to work for index bookmarks since they're implicit in the generated HTML.
            // 2013-11-26: also, check for boxes and tables and note that we can't add a span
            // to the whole paragraph.
            wxArrayString bookmarks;
            wxArrayInt bookmarksFirstObj; // whether each bookmark is the first object

            wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
            while (node2)
            {
                wxRichTextObject* obj = node2->GetData();

#ifdef wxHAVE_RICHTEXT2
                // Check whether we can have an overall span when doing iBooks optimization
                if (obj && ((obj->GetClassInfo() == CLASSINFO(wxRichTextBox)) || (obj->GetClassInfo() == CLASSINFO(wxRichTextTable))))
                    paraData.m_noSpans = true;
                else
                {
                    wxRichTextField* field = wxDynamicCast(obj, wxRichTextField);
                    if (field && field->GetProperties().HasProperty(wxT("ActualTag")) && wxRichTextHTMLTagDescriptionRegistry::Get())
                    {
                        wxRichTextHTMLTagDescription* tagDescr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(field->GetProperties().GetPropertyString(wxT("ActualTag")));
                        if (tagDescr && !tagDescr->IsAllowedInSpan())
                            paraData.m_noSpans = true;
                    }
                }
#endif
                if (obj && (wxRichTextSpecialObject::IsSpecialObject(obj) || obj->GetAttributes().HasURL()) && obj->GetRange().GetLength() > 0)
                {
                    wxString url;
                    // This is only a URL/bookmark if it's not an old-style special object
                    if (!wxRichTextSpecialObject::IsSpecialObject(obj->GetAttributes().GetURL()))
                        url = obj->GetAttributes().GetURL();

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
                    if (wxRichTextSpecialObject::IsSpecialObject(obj))
                    {
                        wxRichTextSpecialObject specialObject(obj);
                        if (specialObject.IsValid())
                        {
                            if (!specialObject.GetProperty(wxT("URL")).IsEmpty())
                                url = specialObject.GetProperty(wxT("URL"));

                            if (GetSpecialObjectTemplates())
                            {
                                wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(specialObject.GetName());
                                if (templ)
                                {
                                    wxArrayString bookmarks2;
                                    if (templ->GetBookmarks(specialObject, bookmarks2))
                                    {
#ifdef wxHAVE_RICHTEXT2
                                        if (!(obj->GetProperties().HasProperty(wxT("LockBookmark")) && obj->GetProperties().GetPropertyBool(wxT("LockBookmark"))))
#endif
                                        {
                                            size_t j;
                                            for (j = 0; j < bookmarks2.GetCount(); j++)
                                            {
                                                if (bookmarks.Index(bookmarks2[j]) == wxNOT_FOUND)
                                                    bookmarks.Add(bookmarks2[j]);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
#endif
                    if (!url.IsEmpty())
                    {
                        wxRichTextURLParser urlParser(url);
                        if (urlParser.HasBookmark())
                        {
#ifdef wxHAVE_RICHTEXT2
                            // Don't move the bookmark if we have marked it as 'locked'
                            bool isBookmarkLocked = obj && (urlParser.HasURL() || (obj->GetProperties().HasProperty(wxT("LockBookmark")) && obj->GetProperties().GetPropertyBool(wxT("LockBookmark"))));
#else
                            bool isBookmarkLocked = false;
#endif
                            if (!isBookmarkLocked)
                            {
                                bookmarks.Add(urlParser.GetBookmark());
                                bookmarksFirstObj.Add((obj == para->GetChildren().GetFirst()->GetData()) ? 1 : 0);
                            }
                        }
                    }
                }

                node2 = node2->GetNext();
            }

            if (HasFlags(wxRICHTEXT_HANDLER_ANCHOR_BEFORE_PARAGRAPH))
            {
                size_t j;
                for (j = 0; j < bookmarks.GetCount(); j++)
                {
                    wxString bookmark(bookmarks[j]);
                    MakeBookmarkValid(bookmark);
                    
                    // Make sure we don't duplicate the same bookmark in one paragraph
                    // (which might happen if we marked up several child fragments with
                    // the bookmark)
                    if (m_paragraphBookmarks.Index(bookmark) == wxNOT_FOUND)
                    {
#if wxUSE_IDS_FOR_BOOKMARKS_WHERE_POSSIBLE
                        if (containerBookmark.IsEmpty() && !suppressParaTags)
                        {
                            containerBookmark = bookmark;
                        }
                        else
#endif
                        {
                            if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
                                str << wxT("<a id=\"") << bookmark << wxT("\"></a>");
                            else
                                str << wxT("<a name=\"") << bookmark << wxT("\"></a>");
                        }
                        m_paragraphBookmarks.Add(bookmark);
                    }
                }
            }
#if wxUSE_IDS_FOR_BOOKMARKS_WHERE_POSSIBLE
            else if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
            {
                // Let's use the 'id' method for e.g. headings and paragraphs where the first
                // bookmark object is actually the first object in the paragraph.
                // This is neater than having a separate bookmark.
                if (bookmarksFirstObj.GetCount() > 0 && bookmarksFirstObj[0] == 1)
                {
                    if (containerBookmark.IsEmpty() && !suppressParaTags)
                    {
                        wxString bookmark(bookmarks[0]);
                        MakeBookmarkValid(bookmark);

                        containerBookmark = bookmark;
                        m_paragraphBookmarks.Add(bookmark);
                    }
                }
            }
#endif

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
                // Keep a list of processed objects. Don't process twice.
                wxList processedObjects;
                
                wxTextAttrEx paraStyle(para->GetCombinedAttributes());

                if (suppressParaTags)
                {
                    // Assume that if it's not a list paragraph, we should close all
                    // lists now rather than after the object. This should be the case
                    // for hrule (usually) but it's just possible that this will break
                    // HTML placed within a list - but in that case use a special HTML object instead.
                    if (!para->GetAttributes().HasListStyleName())
                    {
                        containerData.CloseLists(this, -1000, str);
                    }
                }

                BeforeParagraph(para, suppressParaTags ? wxString() : divOrP, currentParaStyle, paraStyle, str, paraData, containerData);

                // PHASE 1: before outputting the paragraph tags
                wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 1: during overall paragraph output
                    OutputObject(1, obj, buffer, container, str, paragraphCount, processedObjects, containerData);
                    
                    node2 = node2->GetNext();
                }                

                if (para->GetAttributes().HasParagraphStyleName() && IsPreformatted(para->GetAttributes().GetParagraphStyleName()))
                {
                    m_preformatted = 1;

                    if (!IsPreformatted(containerData.m_previousParagraphStyle))
                    {
                        wxString name = RichTextStyleToHTMLStyleName(para->GetAttributes().GetParagraphStyleName(), wxT("P_"));
                        str << wxT("<pre");
                        if (para->GetProperties().HasProperty(wxT("Id")))
                        {
                            wxString id = para->GetProperties().GetPropertyString(wxT("Id"));
                            MakeBookmarkValid(id);
                            if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
                                str << wxT(" id=\"") << id << wxT("\"");
                            else
                                str << wxT(" name=\"") << id << wxT("\"");
                        }
                        else
                        {
                            if (!containerBookmark.IsEmpty())
                            {
                                if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
                                    str << wxT(" id=\"") << containerBookmark << wxT("\"");
                                else
                                    str << wxT(" name=\"") << containerBookmark << wxT("\"");
                            }
                        }

                        if (!IsDTB())
                            str << wxT(" class=\"") << name.c_str() << wxT("\"");
                        str << wxT(">\n");
                    }
                }
                else
                {
                    if (!suppressParaTags)
                    {
                        BeginParagraphFormatting(para, divOrP, containerBookmark, para, currentParaStyle, paraStyle, str, helper, hasExtraDiv, paraData, containerData);
                    }
                }
                
                paragraphCount ++;

                // PHASE 2: between paragraph tags
                node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 2: during overall paragraph output
                    OutputObject(2, obj, buffer, container, str, paragraphCount, processedObjects, containerData);
                    
                    node2 = node2->GetNext();
                }

#if 0
                // Optimizing removed for now
                // Ensure we don't accidentally forget a closing URL tag
                if (!containerData.m_currentURL.IsEmpty())
                {
                    EndURL(NULL, containerData.m_currentURL, str);
                    containerData.m_currentURL = wxEmptyString;
                }
#endif
                
                if (IsPreformatted())
                {
                    str << wxT("\n");
                    if (!IsPreformatted(containerData.m_nextParagraphStyle) || !node->GetNext())
                    {
                        m_preformatted = 0;
                        
                        str << wxT("</pre>\n");
                    }
                }
                else
                {
                    if (!suppressParaTags)
                    {
                        // If there's an empty paragraph, we need a non-breaking space to have the break show in the HTML.
                        if (para->GetRange().GetLength() == 1 && !HasFlags(wxRICHTEXT_HANDLER_MP3))
                        {
                            // Avoid padding out an empty table cell since it might have a specific size for a reason
#ifdef wxHAVE_RICHTEXT2
                            if (!(para->GetParent()->IsKindOf(CLASSINFO(wxRichTextCell)) &&
                                 para->GetChildCount() == 1))
#endif
                            {
                                if (GetAddHardSpaceToBlankParagraphs())
                                {
                                    // Preferred by XHTML
                                    str << wxT("&#160;");
                                    //str << wxT("&nbsp;");
                                }
                            }
                        }
                        EndParagraphFormatting(para, divOrP, currentParaStyle, paraStyle, str, paraData, containerData);

                        if (hasExtraDiv)
                            str << wxT("\n</div>");

                        str << wxT("\n");
                    }
                }

                // PHASE 3: after outputting the paragraph tags
                node2 = para->GetChildren().GetFirst();
                while (node2)
                {
                    wxRichTextObject* obj = node2->GetData();

                    // Phase 3: after overall paragraph output
                    OutputObject(3, obj, buffer, container, str, paragraphCount, processedObjects, containerData);
                    
                    node2 = node2->GetNext();
                }
                        
                AfterParagraph(para, suppressParaTags ? wxString() : divOrP, currentParaStyle, paraStyle, str, paraData, containerData);
            }
        }
            
        if (para && para->GetAttributes().HasParagraphStyleName())
            containerData.m_previousParagraphStyle = para->GetAttributes().GetParagraphStyleName();
        else
            containerData.m_previousParagraphStyle = wxEmptyString;
        
        node = node->GetNext();
    }

    containerData.CloseLists(this, -1000, str);

#if 0
    if (containerData.m_blockQuoteNeedsTermination)
    {
        str << wxT("</blockquote>\n");
        containerData.m_blockQuoteNeedsTermination = false;
        containerData.m_inBlockQuote --;
    }
#endif

    containerData.m_previousParagraphStyle = wxEmptyString;

    return true;
}

/// Write an object
bool wxRichTextHTMLAdvHandler::OutputObject(int phaseNo, wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                   wxTextOutputStream& str, int& paragraphCount, wxList& processedObjects, wxRichTextHTMLContainerData& containerData)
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
                        int format = wxRichTextSpecialObjectTemplate::Format_HTML;
                        if (IsDTB())
                            format |= wxRichTextSpecialObjectTemplate::Format_DTB;

                        int parseBehaviour = specialObject.GetTemplate()->GetParseBehaviour(specialObject, obj, format);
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

                            BeginCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);
                        }

                        if (ok && specialObject.GetTemplate()->CanGenerateHTML(specialObject, obj) && !IsEmptySpan(obj))
                        {
                            // Parse_ProvideBuffer not currently used in HTML, but is for ODT generation.
                            // You can use it if the special object creates a sub-container of content
                            // to be output at this point.
                            if (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_ProvideBuffer)
                            {
                                wxRichTextBuffer localBuffer;
                                str << specialObject.GetTemplate()->GenerateHTMLStart(specialObject, obj, codeFlags, & localBuffer, this);

                                if (localBuffer.GetChildCount() > 0)
                                {
                                    if (!localBuffer.GetStyleSheet())
                                        localBuffer.SetStyleSheet(m_buffer->GetStyleSheet());

                                    OutputContainer(buffer, localBuffer, /* stream, */ str, paragraphCount);

                                    localBuffer.SetStyleSheet(NULL);
                                }
                            }
                            else
                            {
#ifdef wxHAVE_RICHTEXT2
                                // Make sure we don't generate e.g. a section tag within a list.
                                if (wxRichTextHTMLTagDescriptionRegistry::Get())
                                {
                                    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
                                    if (!tag.IsEmpty())
                                    {
                                        wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
                                        if (!descr->IsAllowedInSpan())
                                        {
                                            containerData.CloseLists(this, -1000, str);
                                        }
                                    }
                                }
#endif

                                str << specialObject.GetTemplate()->GenerateHTMLStart(specialObject, obj, codeFlags, buffer, this);
                            }

                            // Now generate the closing code
                            str << specialObject.GetTemplate()->GenerateHTMLEnd(specialObject, obj, codeFlags);

                            processedObject = true;
                        }

#ifdef wxHAVE_RICHTEXT2
                        if (GetInjectSSML() && (phaseNo == 2))
                        {
                            const wxRichTextHTMLElementTemplate* elemTempl = wxDynamicCast(specialObject.GetTemplate(), wxRichTextHTMLElementTemplate);
                            if (elemTempl)
                            {
                                wxRichTextSSMLHandler ssmlHandler;
                                ssmlHandler.SetSpeechFormat(wxRichTextSSMLHandler::Format_SSML);

                                wxString ssmlStr = ssmlHandler.GenerateSSMLTagStart(elemTempl, specialObject, obj, 0, buffer, false);
                                str << ssmlStr;
                            }
                        }
#endif

                        if (ok && (phaseNo == 2) && !obj->GetAttributes().IsDefault() && para && specialObject.GetTemplate()->CanApplyOwnAttributes(obj))
                        {
                            wxTextAttrEx currentCharStyle = buffer->GetAttributes();
                            wxTextAttrEx paraStyle(para->GetCombinedAttributes());
                            // Note that this is the combined style
                            wxTextAttrEx charStyle(para->GetCombinedAttributes(obj->GetAttributes()));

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
                    ProcessText(containerData, text, obj, charStyle, currentCharStyle, paraStyle, str);
                }
                processedObject = true;
            }
            else if (image && (!image->IsEmpty() || image->GetImageBlock().GetData()))
            {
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

                processedObject = true;
                //EndCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str);

                if (!imageSuccess)
                    return false;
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

#ifdef wxHAVE_RICHTEXT2
/// Is this an empty span, all things considered?
bool wxRichTextHTMLAdvHandler::IsEmptySpan(wxRichTextObject* obj)
{
    wxRichTextField* field = wxDynamicCast(obj, wxRichTextField);
    if (field && field->GetProperties().GetPropertyString(wxT("object-name")) == wxT("element"))
    {
        wxString tag = field->GetProperties().GetPropertyString(wxT("ActualTag"));
        if (tag == wxT("span") || tag == wxT("pause") || tag == wxT("speech"))
        {
            bool isStartTag = field->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes");
            if (!isStartTag)
            {
                field = wxRichTextHTMLElementTemplate::FindStartTag(field);
                if (!field)
                    return false;
            }

            if (!field->GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
                return false;

            if (!field->GetProperties().GetPropertyString(wxT("Id")).IsEmpty())
                return false;

            wxString attr = WriteAdditionalAttributes(field->GetProperties());
            if (!attr.IsEmpty())
                return false;

            wxString str;

            {
                wxStringOutputStream strStream(& str);
                wxTextOutputStream stream(strStream);
                WriteCSSExtraProperties(field->GetProperties(), stream);
            }

            if (!str.IsEmpty())
                return false;

            // Should now have figured out that we don't have any attributes or styles for the span.
            return true;
        }
    }

    return false;
}
#endif

#ifdef wxHAVE_RICHTEXT2
// Outputs a table
bool wxRichTextHTMLAdvHandler::OutputTable(wxRichTextBuffer* buffer, wxRichTextTable& table1,
                                               wxTextOutputStream& str, int& paragraphCount)
{
    // Simple, non-CSS HTML must use old-fashioned syntax.
    // bool useSimpleHTML = (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS)) || HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) || (GetHTMLVersion() == 0);
    bool mustUseSimpleHTML = (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS)) || (GetHTMLVersion() == 0);

    bool useSimpleBorderHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("tableborder")));
    bool useSimpleSpacingHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("tablespacing")));
    bool useSimpleSizeHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("tablesize")));
    bool useSimpleAlignmentHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("tablealignment")));
    bool useSimpleColourHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("tablecolour")));
    bool useSimpleNoWrapHTML = (mustUseSimpleHTML || HasKF7Compatibility(wxT("table")));

    // Similar to above but omits Mobipocket test so we don't add border=1 to Mobi always
    //bool useSimpleBorder = (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS)) || (GetHTMLVersion() == 0);
    bool useHTML5 = (GetHTMLVersion() >= 5);
    bool useHeadersFooters = HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && m_emitTableHeadersAndFooters;
    bool willOmitSurroundingParagraph = false;
    wxRichTextParagraph* p = wxDynamicCast(table1.GetParent(), wxRichTextParagraph);
    if (p && ShouldOmitParagraphTags(p))
        willOmitSurroundingParagraph = true;

    if (willOmitSurroundingParagraph && p && p->GetAttributes().HasPageBreak() && !IsDTB())
    {
        // Must close any lists before we insert a page break
        //containerData.CloseLists(this, -1000, str);

        if (GetPageBreakSpacingFix() == 1)
        {
            str << wxT("<!-- Invisible separator to preserve spacing -->\n");
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always; visibility: hidden; font-size: 0.1em;\">&#8291;</div>\n");
        }
        else
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always;\"></div>\n");
    }

    wxString simpleHTMLTableAttributes;
    m_tableCounter ++;

    // Take a copy of the table so we can manipulate it
    wxRichTextTable table(table1);
    table.SetParent(table1.GetParent()); // Necessary for GetBuffer() to function

    // Move the id from the paragraph to the table if we can, so we don't lose it.
    if (willOmitSurroundingParagraph && p && !p->GetProperties().GetPropertyString(wxT("Id")).IsEmpty() &&
        table.GetProperties().GetPropertyString(wxT("Id")).IsEmpty())
    {
        table.GetProperties().SetProperty(wxT("Id"), p->GetProperties().GetPropertyString(wxT("Id")));
    }

    RichTextUtilities::ComputeTableSpanning(& table);

    // 2019-01-06
    // Avoid rows without cells, which is syntactically correct.
    // In fact, this code is almost redundant in the sense that rows are checked for
    // cell visibility before writing row tags. However, if headers and footers are
    // specified, we need to know the actual number of rows in advance, so for those
    // cases, we'll leave this code enabled.
    {
        int redundantRowCount = 0, redundantColumnCount = 0;
        if (RichTextUtilities::HasRedundantCells(& table, redundantRowCount, redundantColumnCount))
        {
            wxRichTextTable* newTable = new wxRichTextTable;
            newTable->wxRichTextBox::Copy(table);

            if (RichTextUtilities::RemoveRedundantCells(& table, newTable))
            {
                table.Copy(* newTable);
                table.SetParent(table1.GetParent());

                newTable->SetParent(NULL);
                delete newTable;
            }
        }
    }

    // EXPERIMENTAL: stop tables from going off screen
    // Now done in application
#if 0
    if (HasFlags(wxRICHTEXT_HANDLER_XHTML) && GetLimitImagesToViewerSize() && !HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET)
        && !RichTextUtilities::IsContainedInTableOrBox(& table1))
    {
        // Tables don't work the same as images so ADE bug maximizing objects with no
        // defined size doesn't seem to affect them.
        if (!table.GetAttributes().GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
            table.GetAttributes().GetTextBoxAttr().GetMaxSize().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
        if (!table.GetAttributes().GetTextBoxAttr().GetMaxSize().GetHeight().IsValid())
            table.GetAttributes().GetTextBoxAttr().GetMaxSize().GetHeight().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
    }
#endif

    // If necessary, add indentation to margins
    if (willOmitSurroundingParagraph && p && (p->GetAttributes().HasLeftIndent() || p->GetAttributes().HasRightIndent()))
    {
        if (p->GetAttributes().HasLeftIndent())
            AddDimensions(table.GetAttributes().GetTextBoxAttr().GetLeftMargin(), wxTextAttrDimension(p->GetAttributes().GetLeftIndent(), wxTEXT_ATTR_UNITS_TENTHS_MM));
        if (p->GetAttributes().HasRightIndent())
            AddDimensions(table.GetAttributes().GetTextBoxAttr().GetRightMargin(), wxTextAttrDimension(p->GetAttributes().GetRightIndent(), wxTEXT_ATTR_UNITS_TENTHS_MM));
    }

    // This fixes table size on Kindle for iOS, that doesn't respond to width, only min-width
    // NB: can't use KF7 option "tables" to control this, because KP3 (and therefore probably all viewers) also require it.
    if (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) /* && HasKF7Compatibility(wxT("table")) */)
    {
        if (table.GetAttributes().GetTextBoxAttr().GetSize().GetWidth().IsValid() && !table.GetAttributes().GetTextBoxAttr().GetMinSize().GetWidth().IsValid())
        {
            table.GetAttributes().GetTextBoxAttr().GetMinSize().GetWidth() = table.GetAttributes().GetTextBoxAttr().GetSize().GetWidth();
        }
        if (table.GetAttributes().GetTextBoxAttr().GetSize().GetHeight().IsValid() && !table.GetAttributes().GetTextBoxAttr().GetMinSize().GetHeight().IsValid())
        {
            table.GetAttributes().GetTextBoxAttr().GetMinSize().GetHeight() = table.GetAttributes().GetTextBoxAttr().GetSize().GetHeight();
        }
    }

    wxAutomaticStylesHelperHTML helper(this, buffer);

    // Create a new table so we can calculate spanning differently from normal.

    int headerRows = 0, footerRows = 0;
    int headerStart = -1, headerEnd = -1, footerStart = -1, footerEnd = -1, bodyStart = -1, bodyEnd = -1;
    int row, col;
    // For use with Epub 3 accessibility optimization: we get all the ids of the header cells
    // and use them for data cells.
    wxArrayString headerCellIdentifiers;
    headerCellIdentifiers.Add(wxEmptyString, table.GetColumnCount());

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

        // Choice:
        // (1) Don't use headers and footers.
        // (2) Use headers and footers in the correct order.
        // (3) Use headers and footers in thead/tbody/tfoot order.

        // HOWEVER. If ADE can't implement row footers and headers, there is no point
        // in implementing it incorrectly. Just switch them off.

    #if 0
        if (0)
        {
            // Don't move the footer. Some systems can't cope, such as ADE.
            // However, this will cause an EpubCheck warning. So don't implement
            if (footerRows > 0)
            {
                footerStart = table.GetRowCount() - footerRows;
                footerEnd = table.GetRowCount() - 1;
            }

            // Run a simplified spanning computation because the wxRichTextTable::Layout version takes into
            // account dimensions and that doesn't match the way cells are specified or omitted in HTML.
            RichTextUtilities::ComputeTableSpanning(& table);

            if (headerStart != -1 || footerStart != -1)
            {
                if (headerStart != -1 && footerStart != -1)
                {
                    if (footerStart > headerStart)
                    {
                        bodyStart = headerEnd + 1;
                        bodyEnd = footerStart - 1;
                        if (bodyEnd < bodyStart)
                        {
                            bodyStart = -1;
                            bodyEnd = -1;
                        }
                    }
                }
                else if (headerStart != -1)
                {
                    if (headerEnd < table.GetRowCount()-1)
                    {
                        bodyStart = headerEnd + 1;
                        bodyEnd = table.GetRowCount()-1;
                    }
                }
                else if (footerStart != -1)
                {
                    if (footerStart > 0)
                    {
                        bodyStart = 0;
                        bodyEnd = footerStart-1;
                    }
                }
            }
        }
    #endif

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

            if (bodyStart > bodyEnd)
            {
                bodyStart = -1;
                bodyEnd = -1;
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

                                // Don't use if empty: it's no longer a valid header cell
                                if (!RichTextUtilities::GetTextForObject(cell).IsEmpty())
                                {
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
    }

    // Output text box attributes.
    wxString tableClassName;
    wxRichTextAttr tableAttr = table.GetAttributes();
    wxString extraTableHTMLAttributes;
    wxRichTextHTMLOptimizations optimizations;
    wxTextAttrDimensionConverter converter(GetPPI());

    // If no padding between cells, it means we want to merge the cell borders.
    if ((!tableAttr.GetTextBoxAttr().GetPadding().GetLeft().IsValid() || tableAttr.GetTextBoxAttr().GetPadding().GetLeft().GetValue() == 0) &&
        (!tableAttr.GetTextBoxAttr().GetPadding().GetTop().IsValid() || tableAttr.GetTextBoxAttr().GetPadding().GetTop().GetValue() == 0) &&
        (!tableAttr.GetTextBoxAttr().GetPadding().GetRight().IsValid() || tableAttr.GetTextBoxAttr().GetPadding().GetRight().GetValue() == 0) &&
        (!tableAttr.GetTextBoxAttr().GetPadding().GetBottom().IsValid() || tableAttr.GetTextBoxAttr().GetPadding().GetBottom().GetValue() == 0))
    {
        tableAttr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        // Necessary for ADE to display no gaps between cells. However, not permitted in Epub 3/HTML5.
        if (GetHTMLVersion() < 5 && !(HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && !HasKF7Compatibility(wxT("tablespacing"))))
            extraTableHTMLAttributes << wxT(" cellspacing=\"0\"");
    }
    else
    {
        optimizations.m_interpretPaddingAsBorderSpacing = true;
        if (useSimpleSpacingHTML && tableAttr.GetTextBoxAttr().GetPadding().GetTop().IsValid())
        {
            int cellSpacing = converter.GetPixels(tableAttr.GetTextBoxAttr().GetPadding().GetTop());
            extraTableHTMLAttributes << wxT(" cellspacing=\"") << cellSpacing << wxT("\"");
        }
    }

    // if (useSimpleHTML)
    {
        wxRichTextCell* cell = table.GetCell(0, 0);
        if (useSimpleBorderHTML && RichTextUtilities::GetBordersAllSet(table))
        {
            wxTextAttrBorder border;
            if (tableAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid())
                border = tableAttr.GetTextBoxAttr().GetBorder().GetTop();
            else
                border = cell->GetAttributes().GetTextBoxAttr().GetBorder().GetTop();

            int borderWidth = converter.GetPixels(border.GetWidth());
            simpleHTMLTableAttributes << wxT(" border=\"") << borderWidth << wxT("\"");
            
            // HTB doesn't interpret bordercolor, but just in case
            if (useSimpleColourHTML && border.GetColour().IsOk())
            {
                wxString borderColour(border.GetColour().GetAsString(wxC2S_HTML_SYNTAX));
                simpleHTMLTableAttributes << wxT(" bordercolor=\"") << borderColour << wxT("\"");
            }
        }

        if (useSimpleColourHTML && tableAttr.HasBackgroundColour() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
        {
            wxString bgColour(tableAttr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX));
            simpleHTMLTableAttributes << wxT(" bgcolor=\"") << bgColour << wxT("\"");
        }

        // How to get cell padding? Sample a random cell.
        if (useSimpleSpacingHTML && cell->GetAttributes().GetTextBoxAttr().GetPadding().GetTop().IsValid())
        {
            int cellPadding = converter.GetPixels(cell->GetAttributes().GetTextBoxAttr().GetPadding().GetTop());
            simpleHTMLTableAttributes << wxT(" cellpadding=\"") << cellPadding << wxT("\"");
        }

        if (useSimpleSizeHTML && tableAttr.GetTextBoxAttr().GetWidth().IsValid())
        {
            if (tableAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                simpleHTMLTableAttributes << wxT(" width=\"") << tableAttr.GetTextBoxAttr().GetWidth().GetValue() << wxT("%\"");
            else
            {
                int w = converter.GetPixels(tableAttr.GetTextBoxAttr().GetWidth());
                simpleHTMLTableAttributes << wxT(" width=\"") << w << wxT("\"");
            }
        }
    }

    wxString id = RichTextUtilities::GetId(& table);
    if (!id.IsEmpty())
    {
        MakeBookmarkValid(id);
        extraTableHTMLAttributes << wxT(" id=\"") << id << wxT("\"");
    }

    wxString title(table.GetProperties().GetPropertyString(wxT("TableTitle")));
    if (title.IsEmpty())
        title = table.GetProperties().GetPropertyString(wxT("Title"));
    wxString description(table.GetProperties().GetPropertyString(wxT("Description")));
    if (!title.IsEmpty())
    {
        ProcessText(NULL, title);
        extraTableHTMLAttributes << wxT(" title=\"") << title << wxT("\"");
    }
    // 2018-03-17: keep summary attribute in as doesn't trigger EpubCheck warning
    // may be useful.
    if (!description.IsEmpty() /* && GetHTMLVersion() < 5 */)
    {
        ProcessText(NULL, description);
        extraTableHTMLAttributes << wxT(" summary=\"") << description << wxT("\"");
    }

    // Allows the table to be centred, etc.
    bool isCentred = false;
    bool resetMargins = false;
    wxString extraStyle; // = wxT("page-break-inside:avoid;"); // No, we can add it manually now.
    if (!table1.IsFloating() && table1.GetParent()->GetAttributes().HasAlignment() && table1.GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
    {
        isCentred = true;
        if (tableAttr.GetTextBoxAttr().GetWidth().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE || tableAttr.GetTextBoxAttr().GetWidth().GetValue() != 100)
        {
            extraStyle << wxT("margin-left:auto;margin-right:auto;");
            resetMargins = true;

            // If rows > certain number, omit this, and use auto margin intead.
            // Won't centre on ADE, but might on some other systems.
            // Most systems can probably use the margin:auto trick, but not ADE,
            // so we need to use inline-block whenever we can.
            if (table1.GetRowCount() <= m_tableRowBlockThreshold)
            {
                // Don't emit if we will remove paragraph tags from around the table
                if (!willOmitSurroundingParagraph)
                    extraStyle << wxT("display:inline-block;");
            }
        }
    }

    extraStyle << GetCSSExtraPropertiesInline(& table1);

    if (!extraStyle.IsEmpty())
    {
        extraTableHTMLAttributes << wxT(" style=\"") << extraStyle << wxT("\"");
    }

    // Write epub:type and more
    extraTableHTMLAttributes << WriteAdditionalAttributes(& table1);

    str << wxT("\n<table") << extraTableHTMLAttributes << simpleHTMLTableAttributes;

    if (willOmitSurroundingParagraph && p)
    {
        wxRichTextParagraphStyleDefinition* paraStyle = m_buffer->GetStyleSheet()->FindParagraphStyle(p->GetAttributes().GetParagraphStyleName());
        if (paraStyle)
        {
            wxRichTextAttr paraAttr = paraStyle->GetStyleMergedWithBase(m_buffer->GetStyleSheet());
            if (paraAttr.HasParagraphSpacingBefore())
            {
                wxTextAttrDimension dim(paraAttr.GetParagraphSpacingBefore(), wxTEXT_ATTR_UNITS_TENTHS_MM);
                AddDimensions(tableAttr.GetTextBoxAttr().GetMargins().GetTop(), dim);
            }
            if (paraAttr.HasParagraphSpacingAfter())
            {
                wxTextAttrDimension dim(paraAttr.GetParagraphSpacingAfter(), wxTEXT_ATTR_UNITS_TENTHS_MM);
                AddDimensions(tableAttr.GetTextBoxAttr().GetMargins().GetBottom(), dim);
            }
        }
    }

#if 1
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
        if (isCentred)
        {
            // Want to override with auto values, above
            // Actually, doesn't work in ADE.
            if (tableAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                if (tableAttr.GetTextBoxAttr().GetWidth().GetValue() == 100)
                {
                    // Already catered for
                    // Do nothing, it will be the full width anyway.
                    // But lets get rid of any margins as they can cause problems on e.g.
                    // iBooks with the right-hand side of the table disappearing, if the units
                    // are different so don't get subtracted.
                    tableAttr.GetTextBoxAttr().GetMargins().GetLeft().Reset();
                    tableAttr.GetTextBoxAttr().GetMargins().GetRight().Reset();
                }
#if 0
                else
                {
                    // Divide the remaining percentage amongst left and right
                    // Unfortunately, although this works in most browsers, it doesn't work in ADE
                    // or Nook, and maybe other readers. The combination of both margins and width
                    // makes the table shrink far too small.
                    int remaining = 100 - tableAttr.GetTextBoxAttr().GetWidth().GetValue();
                    tableAttr.GetTextBoxAttr().GetMargins().GetLeft().SetValue(remaining/2, wxTEXT_ATTR_UNITS_PERCENTAGE);
                    tableAttr.GetTextBoxAttr().GetMargins().GetRight().SetValue(remaining/2, wxTEXT_ATTR_UNITS_PERCENTAGE);

                    // Must set the width to width + borders because borders will be subtracted
                    // (because wxRTC2 width includes margins, but CSS width doesn't).
                    tableAttr.GetTextBoxAttr().GetWidth().SetValue(tableAttr.GetTextBoxAttr().GetWidth().GetValue() + remaining, wxTEXT_ATTR_UNITS_PERCENTAGE);
                }
#endif
            }
            
            // May use this + margin = auto IF can't use inline-block on lots of systems
            if (resetMargins)
            {
                tableAttr.GetTextBoxAttr().GetMargins().GetLeft().Reset();
                tableAttr.GetTextBoxAttr().GetMargins().GetRight().Reset();
            }
        }

        bool createdNewStyle = false;
        int tableCounter = 1;
        wxRichTextBoxStyleDefinition* def = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), tableAttr, wxT("Table"), createdNewStyle, tableCounter);
        if (def)
        {
            if (optimizations.m_interpretPaddingAsBorderSpacing)
                def->GetProperties().SetProperty(wxT("InterpretPaddingAsBorderSpacing"), true);

            tableClassName = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));

            if (GetAvoidBreaksInTables())
                def->GetProperties().SetProperty(wxT("Page break inside"), wxT("avoid"));
        }
    }

    if (!tableClassName.IsEmpty() && HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && !IsDTB())
        str << wxT(" class=\"") << tableClassName << wxT("\"");
#else
    // Use inline attributes
    wxString tableStyle;
    if (!table.GetAttributes().IsDefault())
    {
        wxStringOutputStream strStream(& tableStyle);
        wxTextOutputStream stream(strStream);        
        WriteCSSBoxAttributes(optimizations, buffer->GetStyleSheet(), stream, tableAttr, wxEmptyString, wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS, wxEmptyString, true);
    }
    if (!tableStyle.IsEmpty())
        str << wxT(" style=\"") << tableStyle << wxT("\"");
#endif

    str << wxT(">");

    for (row = 0; row < table.GetRowCount(); row ++)
    {
        // Check at least one cell is visible, or we'll get a syntax error for an empty row.
        int cellCount = 0;
        for (col = 0; col < table.GetColumnCount(); col ++)
        {
            if (table.GetCell(row, col)->IsShown())
                cellCount ++;
        }

        if (cellCount > 0)
        {
            bool inHeader = false;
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

            for (col = 0; col < table.GetColumnCount(); col ++)
            {
                wxRichTextCell* cell = table.GetCell(row, col);
                if (cell->IsShown())
                {
                    bool isHeaderCell = false;
                    // From HTML5, only th can be used within a header, so enforce it.
                    if (((GetHTMLVersion() > 4) && inHeader) || (cell->GetProperties().HasProperty(wxT("CellHeader")) && cell->GetProperties().GetPropertyBool(wxT("CellHeader"))))
                        isHeaderCell = true;

                    wxString simpleHTMLCellAttributes;

                    wxString cellClassName;
                    wxRichTextAttr cellAttr = cell->GetAttributes();
                    wxString extraCellHTMLAttributes;
                    wxString cellId = RichTextUtilities::GetId(cell);
                    if (!cellId.IsEmpty())
                    {
                        MakeBookmarkValid(cellId);
                        extraCellHTMLAttributes << wxT(" id=\"") << cellId << wxT("\"");
                    }
                    if (cell->GetRowSpan() > 1)
                        extraCellHTMLAttributes << wxString::Format(wxT(" rowspan=\"%d\""), cell->GetRowSpan());
                    if (cell->GetColSpan() > 1)
                        extraCellHTMLAttributes << wxString::Format(wxT(" colspan=\"%d\""), cell->GetColSpan());

                    // Convert the size into min size so that the size can expand if necessary.
                    // Otherwise, ADE won't expand cells to fit text and it overlaps horribly.
                    if ((!mustUseSimpleHTML || HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET)) && GetUseMinSizeForCells())
                        SetSizeToMinSize(cellAttr);

                    // Epub 3 accessibility optimization, to tell the cell what header cells are relevant.
                    if (useHeadersFooters && !inHeader && !isHeaderCell && useHTML5 && headerCellIdentifiers.GetCount() > 0)
                    {
                        wxString headerIds = headerCellIdentifiers[col];
                        if (!headerIds.IsEmpty())
                            extraCellHTMLAttributes << wxT(" headers=\"") << headerIds << wxT("\"");
                    }

                    if (!cell->GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
                    {
                        cellClassName = cell->GetProperties().GetPropertyString(wxT("Class"));
                    }
                    // Use CSS classes
                    else if (cellAttr.GetTextBoxAttr().IsDefault() && !cell->GetAttributes().HasBackgroundColour())
                    {
                        // Nothing to do
                    }
                    else if (cellAttr.GetTextBoxAttr().HasBoxStyleName())
                        cellClassName = RichTextStyleToHTMLStyleName(cellAttr.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));
                    else
                    {
                        bool createdNewStyle = false;
                        int cellCounter = 1;
                        wxRichTextBoxStyleDefinition* def = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), cellAttr, wxT("Cell"), createdNewStyle, cellCounter);
                        if (def)
                            cellClassName = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));
                    }

                    //if (useSimpleHTML)
                    {
                        if (useSimpleSizeHTML && cellAttr.GetTextBoxAttr().GetWidth().IsValid())
                        {
                            if (cellAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                                simpleHTMLCellAttributes << wxT(" width=\"") << cellAttr.GetTextBoxAttr().GetWidth().GetValue() << wxT("%\"");
                            else
                            {
                                int w = converter.GetPixels(cellAttr.GetTextBoxAttr().GetWidth());
                                simpleHTMLCellAttributes << wxT(" width=\"") << w << wxT("\"");
                            }
                        }
                        if (useSimpleSizeHTML && cellAttr.GetTextBoxAttr().GetHeight().IsValid())
                        {
                            if (cellAttr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                                simpleHTMLCellAttributes << wxT(" height=\"") << cellAttr.GetTextBoxAttr().GetHeight().GetValue() << wxT("%\"");
                            else
                            {
                                int h = converter.GetPixels(cellAttr.GetTextBoxAttr().GetHeight());
                                simpleHTMLCellAttributes << wxT(" height=\"") << h << wxT("\"");
                            }
                        }
                        if (useSimpleColourHTML && cellAttr.HasBackgroundColour())
                        {
                            wxString bgColour(cellAttr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX));
                            simpleHTMLCellAttributes << wxT(" bgcolor=\"") << bgColour << wxT("\"");
                        }
                        if (useSimpleAlignmentHTML && cellAttr.GetTextBoxAttr().HasVerticalAlignment() && cellAttr.GetTextBoxAttr().GetVerticalAlignment() != wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_NONE)
                        {
                            simpleHTMLCellAttributes << wxT(" valign=\"");
                            if (cellAttr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP)
                                simpleHTMLCellAttributes << wxT("top");
                            else if (cellAttr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
                                simpleHTMLCellAttributes << wxT("middle");
                            else if (cellAttr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
                                simpleHTMLCellAttributes << wxT("bottom");
                            simpleHTMLCellAttributes << wxT("\"");
                        }
                        if (useSimpleNoWrapHTML && cellAttr.GetTextBoxAttr().HasWhitespaceMode() && (cellAttr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_NO_WRAP))
                        {
                            simpleHTMLCellAttributes << wxT(" nowrap");
                        }
                    }

                    bool isEmpty = RichTextUtilities::GetTextForObject(cell).IsEmpty();

                    // For accessibility, a table header cell should not be empty.
                    if (isHeaderCell && !isEmpty)
                        str << wxT("\n<th");
                    else
                        str << wxT("\n<td");

                    if (!cellClassName.IsEmpty() && HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && !IsDTB())
                        str << wxT(" class=\"") << cellClassName << wxT("\"");
                    str << extraCellHTMLAttributes << simpleHTMLCellAttributes;

                    str << wxT(">");

                    OutputContainer(buffer, * cell, str, paragraphCount);

                    if (isHeaderCell && !isEmpty)
                        str << wxT("</th>");
                    else
                        str << wxT("</td>");
                }
            }

            str << wxT("\n</tr>");

            if (useHeadersFooters)
            {
                if (headerEnd != -1 && headerEnd == row)
                    str << wxT("\n</thead>");
                if (footerEnd != -1 && footerEnd == row)
                    str << wxT("\n</tfoot>");
                if (bodyEnd != -1 && bodyEnd == row)
                    str << wxT("\n</tbody>");
            }
        }
    }
    // Why was this here??
    //OutputContainer(buffer, table, str, paragraphCount);
    str << wxT("\n</table>\n");
    table.SetParent(NULL);
    return true;
}

// Outputs a box
bool wxRichTextHTMLAdvHandler::OutputBox(wxRichTextBuffer* buffer, wxRichTextBox& box,
                                               wxTextOutputStream& str, int& paragraphCount)
{
    bool useSimpleHTML = !HasFlags(wxRICHTEXT_HANDLER_USE_CSS);
    if (useSimpleHTML || GetEmulateBoxesWithTables())
    {
        wxRichTextTable table;
        table.CreateTable(1, 1);
        wxRichTextCell* cell = table.GetCell(0, 0);
        cell->Clear();
        RichTextUtilities::AppendBuffer(box, *cell);
        cell->GetAttributes() = box.GetAttributes();
        table.SetParent(box.GetParent());
        // Unfortunately there is no way to set the height in wxHTML.
        // Also, setting an absolute width only works for the cell, not the table.
        bool success = OutputTable(buffer, table, str, paragraphCount);
        table.SetParent(NULL);
        return success;
    }

    wxAutomaticStylesHelperHTML helper(this, buffer);

    wxRichTextAttr boxAttr = box.GetAttributes();
    //SetSizeToMinSize(boxAttr);

    // EXPERIMENTAL: stop boxes from going off screen
    // Now done in application
#if 0
    if (HasFlags(wxRICHTEXT_HANDLER_XHTML) && GetLimitImagesToViewerSize() && !HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET)
        && !RichTextUtilities::IsContainedInTableOrBox(& box))
    {
        // Boxes don't work the same as images so ADE bug maximizing objects with no
        // defined size doesn't seem to affect them.
        if (!boxAttr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
            boxAttr.GetTextBoxAttr().GetMaxSize().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
        if (!boxAttr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid())
            boxAttr.GetTextBoxAttr().GetMaxSize().GetHeight().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
    }
#endif

    wxString extraDivHTMLAttributes;
    wxString id = RichTextUtilities::GetId(& box);
    if (!id.IsEmpty())
    {
        MakeBookmarkValid(id);
        extraDivHTMLAttributes << wxT(" id=\"") << id << wxT("\"");
    }

    // Workaround shrink-to-fit. Actually, we need it to make it work
    // with centring etc. on ADE, iPad
    // if (!box.GetAttributes().GetTextBoxAttr().GetWidth().IsValid())
    {
        // See http://stackoverflow.com/questions/450903/make-div-width-equal-to-child-contents
        // -moz-inline-stack; suppresses margins for Mozilla

        //str << wxT(" style=\"display:inline-block;display:-moz-inline-stack;zoom:1;*display:inline;\"");
        // Works in Chrome, but unfortunately in ADE, removes box attributes.
        //str << wxT(" style=\"display:inline-block;display:-moz-inline-stack;zoom:1;\"");
        // This works in ADE.
        //str << wxT(" style=\"display:inline-block;\"");
    }

    // TEST THIS CODE: will this break text boxes on iBooks??? We may no longer shrink to
    // fit if we don't use display:inline-block.

    // Allows the table to be centred, etc.
    bool isCentred = false;
    bool resetMargins = false;
    int charCount;
    box.UpdateRanges();
    int wordCount = RichTextUtilities::CountWords(box, wxEmptyString, charCount);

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

    if (willOmitSurroundingParagraph && p && p->GetAttributes().HasPageBreak() && !IsDTB())
    {
        // Must close any lists before we insert a page break
        //containerData.CloseLists(this, -1000, str);

        if (GetPageBreakSpacingFix() == 1)
        {
            str << wxT("<!-- Invisible separator to preserve spacing -->\n");
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always; visibility: hidden; font-size: 0.1em;\">&#8291;</div>\n");
        }
        else
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always;\"></div>\n");
    }

    wxString extraStyle;
    if ((wordCount <= m_boxWordBlockThreshold) &&
        // Don't add display:inline-block for a box containing a table, or it will disable Kindle enhanced typesetting.
        (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) || !RichTextUtilities::ContainsTable(& box)))
    {
        // Unfortunately the Nook screws up and repeats the first page of a large box (without background colour)
        // if you specify page-break-inside:avoid. So don't use it for large boxes.
        // Anyway, don't use it aways because we can specify it manually and we don't want a clash.
        // extraStyle << wxT("page-break-inside:avoid;");

        // If word count is more than a certain number, omit this, and use auto margin intead.
        // Won't centre on ADE, but might on some other systems.
        // Most systems can probably use the margin:auto trick, but not ADE,
        // so we need to use inline-block whenever we can.
        // Note that without display:inline-block, shrink-to-fit doesn't happen.
        // So we use inline-block when we can, even if not centring.

        // Don't emit if we will remove paragraph tags from around the box
        wxRichTextParagraph* p = wxDynamicCast(box.GetParent(), wxRichTextParagraph);
        if (p && ShouldOmitParagraphTags(p))
        {
            // Do nothing
        }
        else
            extraStyle << wxT("display:inline-block;");
    }

    if (!box.IsFloating() && box.GetParent() && box.GetParent()->GetAttributes().HasAlignment() && box.GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
    {
        isCentred = true;
        if (boxAttr.GetTextBoxAttr().GetWidth().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE || boxAttr.GetTextBoxAttr().GetWidth().GetValue() != 100)
        {
            extraStyle << wxT("margin-left:auto;margin-right:auto;");
            resetMargins = true;
        }
    }

    // Output text box attributes.
    wxString divClassName;

    wxRichTextBoxStyleDefinition* def = NULL;

    if (!box.GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
    {
        divClassName = box.GetProperties().GetPropertyString(wxT("Class"));
    }
    else if (boxAttr.GetTextBoxAttr().IsDefault() && !boxAttr.HasBackgroundColour())
    {
        // nothing
    }
    else if (boxAttr.GetTextBoxAttr().HasBoxStyleName())
    {
        divClassName = RichTextStyleToHTMLStyleName(boxAttr.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));
#if 0
        if (m_buffer)
            def = m_buffer->GetStyleSheet()->FindBoxStyle(boxAttr.GetTextBoxAttr().GetBoxStyleName());
#endif
    }
    else
    {
        if (isCentred)
        {
            // Want to override with auto values, above
            if (boxAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                if (boxAttr.GetTextBoxAttr().GetWidth().GetValue() == 100)
                {
                    // Do nothing, it will be the full width anyway.
                    // But lets get rid of any margins as they can cause problems on e.g.
                    // iBooks with the right-hand side of the table disappearing, if the units
                    // are different so don't get subtracted.
                    boxAttr.GetTextBoxAttr().GetMargins().GetLeft().Reset();
                    boxAttr.GetTextBoxAttr().GetMargins().GetRight().Reset();
                }
            }
            
            // May use this + margin = auto IF can't use inline-block on lots of systems
            if (resetMargins)
            {
                boxAttr.GetTextBoxAttr().GetMargins().GetLeft().Reset();
                boxAttr.GetTextBoxAttr().GetMargins().GetRight().Reset();
            }
        }

        bool createdNewStyle = false;
        int boxCounter = 1;
        def = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), boxAttr, wxT("Box"), createdNewStyle, boxCounter);
        if (def)
            divClassName = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));
    }
    
    wxString tag = wxT("div");
    wxArrayString epubTypes;
    wxArrayString roles;
    if (box.GetProperties().HasProperty(wxT("Epub type")))
        epubTypes = DataUtilities::StringToArray(box.GetProperties().GetPropertyString(wxT("Epub type")));
    if (box.GetProperties().HasProperty(wxT("Role")))
        roles = DataUtilities::StringToArray(box.GetProperties().GetPropertyString(wxT("Role")));

    if ((GetHTMLVersion() > 4) && box.GetProperties().HasProperty(wxT("Aside")) && box.GetProperties().GetPropertyBool(wxT("Aside")))
        tag = wxT("aside");
    else if ((GetHTMLVersion() > 4) && (epubTypes.Index(wxT("figure")) != wxNOT_FOUND))
        tag = wxT("figure");

    str << wxT("\n<") << tag << extraDivHTMLAttributes;
    if (!divClassName.IsEmpty() && !IsDTB())
        str << wxT(" class=\"") << divClassName << wxT("\"");

    // Write epub:type and more
    str << WriteAdditionalAttributes(& box);
    
    wxString title = box.GetProperties().GetPropertyString(wxT("Title"));
    if (!title.IsEmpty())
    {
        ProcessText(NULL, title);
        str << wxT(" title=\"") << title << wxT("\"");
    }

    extraStyle << GetCSSExtraPropertiesInline(& box);

    if (!extraStyle.IsEmpty())
    {
        str << wxT(" style=\"") << extraStyle << wxT("\"");
    }

#if 0
    if (def)
    {
        def->GetProperties().SetProperty(wxT("UseDivSelector"), true);
    }
#endif

    str << wxT(">");
    OutputContainer(buffer, box, str, paragraphCount);
    str << wxT("</") << tag << wxT(">");
    return true;
}
#endif

#ifdef wxHAVE_RICHTEXT2
// Convert the size into min size so that the size can expand if necessary.
// Otherwise, ADE won't expand cells to fit text and it overlaps horribly.
// Maybe have a setting for this.
void wxRichTextHTMLAdvHandler::SetSizeToMinSize(wxRichTextAttr& attr)
{
    if (attr.GetTextBoxAttr().GetWidth().IsValid())
    {
        if (!attr.GetTextBoxAttr().GetMinSize().GetWidth().IsValid())
            attr.GetTextBoxAttr().GetMinSize().GetWidth() = attr.GetTextBoxAttr().GetWidth();
        attr.GetTextBoxAttr().GetWidth().Reset();
    }
    if (attr.GetTextBoxAttr().GetHeight().IsValid())
    {
        if (!attr.GetTextBoxAttr().GetMinSize().GetHeight().IsValid())
            attr.GetTextBoxAttr().GetMinSize().GetHeight() = attr.GetTextBoxAttr().GetHeight();
        attr.GetTextBoxAttr().GetHeight().Reset();
    }
}

// Give the object default padding if there is currently no padding.
void wxRichTextHTMLAdvHandler::ApplyDefaultPaddingIfNecessary(wxRichTextAttr& attr)
{
    if (attr.GetTextBoxAttr().GetPadding().GetLeft().IsValid() ||
        attr.GetTextBoxAttr().GetPadding().GetTop().IsValid() ||
        attr.GetTextBoxAttr().GetPadding().GetRight().IsValid() ||
        attr.GetTextBoxAttr().GetPadding().GetBottom().IsValid())
        return;

    wxTextAttrDimension dim(10, wxTEXT_ATTR_UNITS_TENTHS_MM);
    attr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
    attr.GetTextBoxAttr().GetPadding().GetTop() = dim;
    attr.GetTextBoxAttr().GetPadding().GetRight() = dim;
    attr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
}

#endif

// See if we should omit paragraph beginning and end
// because a special object wants to be on its own.
bool wxRichTextHTMLAdvHandler::ShouldOmitParagraphTags(wxRichTextCompositeObject* para)
{
#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS

    // Do any objects absolutely forbid paragraph (p) tags on the same wxRTC paragraph?
    int forbidParasCount = 0;

    //if (para->GetChildren().GetCount() > 1)
    //    return false;

    bool shouldOmit = false;
    int nonEmptyObjectCount = 0;

    wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
    while (node2)
    {
        wxRichTextObject* obj = node2->GetData();
        // TODO: make image object always return false from IsEmpty().
        wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);
#ifdef wxHAVE_RICHTEXT2
        wxRichTextBox* box = NULL;
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
        if (obj && obj->GetClassInfo() == CLASSINFO(wxRichTextBox))
            box = wxDynamicCast(obj, wxRichTextBox);

        if (box)
        {
            shouldOmit = true;
            if (m_boxWordBlockThreshold > 0)
            {
                box->UpdateRanges();
                int charCount;
                int wordCount = RichTextUtilities::CountWords(* box, wxEmptyString, charCount);
                if (wordCount <= m_boxWordBlockThreshold)
                    shouldOmit = false;
            }
        }
        if (table)
        {
            shouldOmit = true;

            // Only omit if we're not using inline-block for centering purposes
            if (m_tableRowBlockThreshold > 0 && !table->IsFloating() && table->GetParent()->GetAttributes().HasAlignment() && table->GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            {
                if (table->GetAttributes().GetTextBoxAttr().GetWidth().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE || table->GetAttributes().GetTextBoxAttr().GetWidth().GetValue() != 100)
                {
                    if (table->GetRowCount() <= m_tableRowBlockThreshold)
                        shouldOmit = false;
                }
            }
        }
#endif
        if (obj && obj->GetRange().GetLength() > 0 && (!obj->IsEmpty() ||
            imageObj
#ifdef wxHAVE_RICHTEXT2
            || box || table
#endif
            ))
            nonEmptyObjectCount ++;

        if (obj && obj->GetRange().GetLength() > 0 && wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.IsValid())
            {
                if (GetSpecialObjectTemplates())
                {
                    wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(specialObject.GetName());
                    if (templ)
                    {
                        int format = wxRichTextSpecialObjectTemplate::Format_HTML;
                        if (IsDTB())
                            format |= wxRichTextSpecialObjectTemplate::Format_DTB;

                        int parseBehaviour = templ->GetParseBehaviour(specialObject, obj, format);
                        // Parse_NoParagraph means: don't output a p tag if there are no other things in this paragraph.
                        // Parse_ForbidParagraph means: don't output a p tag in any circumstances for this paragraph.
                        if (wxRichTextSpecialObjectTemplate::Parse_NoParagraph & parseBehaviour)
                            shouldOmit = true;
                        if (wxRichTextSpecialObjectTemplate::Parse_ForbidParagraph & parseBehaviour)
                            forbidParasCount ++;
                    }
                }
            }
        }
        
        node2 = node2->GetNext();
    }

    return ((forbidParasCount > 0) || (shouldOmit && (nonEmptyObjectCount == 1)));
#endif
    return false;
}

// See if there are containers in the paragraph, in which case we can't use <p> but must use <div>
bool wxRichTextHTMLAdvHandler::ContainsContainers(wxRichTextCompositeObject* para)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
    while (node2)
    {
        wxRichTextObject* obj = node2->GetData();
        if (obj->IsTopLevel() || obj->IsKindOf(CLASSINFO(wxRichTextBox)))
            return true;
        
        node2 = node2->GetNext();
    }
#endif
    return false;
}

// See if the paragraph contains a single image, in which case we can
// do iBooks optimization which involves using a div with a width,
// and sizing the image to 100%. If it contains a single image object,
// this object is returned.
wxRichTextObject* wxRichTextHTMLAdvHandler::ContainsSingleImage(wxRichTextParagraph* para, wxRichTextImageInfo* info)
{
    int imageCount = 0;
    int otherObjectCount = 0;
    wxRichTextObject* imageObj = NULL;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
        {
            bool isBonaFideImage = true;
            
            if (wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObject(obj);
                if (specialObject.GetName() != wxT("image-properties"))
                    isBonaFideImage = false; // must be some other special object
            }

            if (isBonaFideImage)
            {
                imageCount ++;
                imageObj = obj;

                if (info)
                {
                    wxRichTextSpecialObject specialObj(wxDynamicCast(obj, wxRichTextImage));
                    info->CopyFrom(specialObj);
                }
            }
        }
#ifdef wxHAVE_RICHTEXT2
        else if (obj->IsKindOf(CLASSINFO(wxRichTextImageField)))
        {
            if (wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObject(obj);
                if (specialObject.GetName() == wxT("drawing-object"))
                {
                    wxRichTextDrawingInfo drawingInfo(specialObject, (wxRichTextImageField*) obj);
                    drawingInfo.CopyTo(*info);

                    imageCount ++;
                    imageObj = obj;
                }
            }
        }
#endif
        else
        {
            if (!obj->IsEmpty())
                otherObjectCount ++;
        }
        
        node = node->GetNext();
    }

    if (imageCount == 1 && otherObjectCount == 0)
        return imageObj;
    else
        return NULL;
}

/// Returns true if the paragraph is nested within a box or table (at any depth)
bool wxRichTextHTMLAdvHandler::ChildOfBoxOrTable(wxRichTextParagraph* para) const
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObject* obj = para->GetParent();
    while (obj)
    {
        if (obj->GetClassInfo() == CLASSINFO(wxRichTextBox) || obj->GetClassInfo() == CLASSINFO(wxRichTextTable))
            return true;

        obj = obj->GetParent();
    }
    return false;
#else
    return false;
#endif
}

// See if the paragraph contains HTML objects that should not
// have a paragraph wrapper. A wrapper is still emitted if there are
// non-HTML objects or if an object overrides the default policy.
bool wxRichTextHTMLAdvHandler::ContainsHTMLObjectsWithNoParagraphWrapper(wxRichTextParagraph* para)
{
    int htmlObjectCountWithWrapper = 0;
    int htmlObjectCountWithoutWrapper = 0;
    int otherObjectCount = 0;
    bool alwaysNoWrapper = false;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.GetName() == wxT("html-object"))
            {
                wxRichTextHTMLInfo htmlInfo(specialObject);
                if (htmlInfo.AppliesToCurrentConfiguration())
                {
                    if (htmlInfo.GetForceParagraphTag())
                        htmlObjectCountWithWrapper ++;
                    else
                        htmlObjectCountWithoutWrapper ++;
                }
            }
#ifdef wxHAVE_RICHTEXT2
            // Try tag object
            else if (!specialObject.GetProperty(wxT("ActualTag")).IsEmpty())
            {
                //wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(specialObject.GetName());
                //if (templ)
                {
                    wxString tag = specialObject.GetProperty(wxT("ActualTag"));
                    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
                    if (descr && GetHTMLVersion() >= descr->GetMinHTMLVersion() && (descr->GetParseProperties() & wxRichTextHTMLTagDescription::TagParse_OutsidePara))
                    {
                        // We want to dispense with the outer p
                        alwaysNoWrapper = true;
                    }
                }
            }
#endif
        }
        else if (obj->IsKindOf(CLASSINFO(wxRichTextImage)) || !obj->IsEmpty())
        {
            otherObjectCount ++;
        }
        
        node = node->GetNext();
    }

    return alwaysNoWrapper || (otherObjectCount == 0 && htmlObjectCountWithoutWrapper > 0 && htmlObjectCountWithWrapper == 0);
}

// Get code flags for special object code generation
long wxRichTextHTMLAdvHandler::GetCodeGenerationFlags()
{
    long codeFlags = 0;
    if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
        codeFlags |= wxRichTextSpecialObjectTemplate::Code_XHTML;
    else
        codeFlags |= wxRichTextSpecialObjectTemplate::Code_BasicHTML;

    if (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        codeFlags |= wxRichTextSpecialObjectTemplate::Code_Mobipocket;

    // Code_MobipocketOptimizations only used in richtextindex.cpp for testing bookmark position currently.
    if (HasFlags(wxRICHTEXT_HANDLER_ANCHOR_BEFORE_PARAGRAPH))
        codeFlags |= wxRichTextSpecialObjectTemplate::Code_MobipocketOptimizations;

    if (HasFlags(wxRICHTEXT_HANDLER_IBOOKS))
        codeFlags |= wxRichTextSpecialObjectTemplate::Code_iBooks;

    return codeFlags;
}

void wxRichTextHTMLAdvHandler::ProcessText(wxRichTextHTMLContainerData& containerData, wxString& text, wxRichTextObject* obj, 
                                          wxTextAttrEx& charStyle, wxTextAttrEx& currentCharStyle, wxTextAttrEx& paraStyle, wxTextOutputStream& str)
{
    if (charStyle.HasCharacterStyleName() && DataUtilities::MatchesWild(m_verbatimHTMLCharacterStyle, charStyle.GetCharacterStyleName()))
    {
        str << text;

        // Optimizing removed for now
#if 0
        if (!containerData.m_currentURL.IsEmpty())
        {
            EndURL(obj, containerData.m_currentURL, str);
            containerData.m_currentURL = wxEmptyString;
        }
#endif
    }
    else
    {
        wxString url = wxRichTextSpecialObject::GetActualURL(obj);
#if 0
        // Optimization removed: superscript underlined in wrong place if link wrapped around span
        if (!url.IsEmpty() && url != containerData.m_currentURL)
            BeginURL(obj, url, str);
#endif
        
        bool inSpan = false;
        BeginCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);

        if (!url.IsEmpty() && url != containerData.m_currentURL)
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

        EndCharacterFormatting(obj, currentCharStyle, charStyle, obj->GetAttributes(), paraStyle, str, inSpan);

#if 0
        // Optimization removed because of side-effects
        if (!url.IsEmpty())
        {
            // See whether we can continue the URL
            bool continueURL = false;

            wxRichTextPlainText* nextObj = wxDynamicCast(RichTextUtilities::GetNextSibling(obj), wxRichTextPlainText);
            if (nextObj && !nextObj->IsEmpty())
            {
                wxString nextURL = wxRichTextSpecialObject::GetActualURL(nextObj);
                if (nextURL == url)
                {
                    containerData.m_currentURL = nextURL;
                    continueURL = true;
                }
            }

            if (!continueURL)
            {
                EndURL(obj, url, str);
                containerData.m_currentURL = wxEmptyString;
            }
        }
#endif
    }
}

static bool wxIswhitespace(wxChar ch)
{
    return (ch == wxT('\n') || ch == wxT(' ') || ch == wxT('\t') || ch == (wxChar) 160 ||
        ch == (wxChar) 8201 || ch == (wxChar) 8198 || ch == (wxChar) 8239);
}

#define wxRichTextAddReplacement(a, b) { targets.Add((int) a); replacements.Add(b); }

// Convert to HTML-friendly format
void wxRichTextHTMLAdvHandler::ProcessText(wxRichTextObject* obj, wxString& text)
{
    // If we need to make some of these conditional, make these variables members
    // and clear them before each SaveFile.

    if (GetSoftHyphenationTable())
        wxRichTextBufferManipulation::DoSoftHyphenation(text, GetSoftHyphenationTable());

    if (GetAbbreviationTable())
        wxRichTextBufferManipulation::DoAbbreviations(text, GetAbbreviationTable());

    if (GetGuillemetMode() != GuillemetMode_None)
        wxRichTextBufferManipulation::ProcessGuillemets(GetGuillemetMode(), text);

    // This was done before a separate guillemet mode so is a more unwieldy thing: should really break it into
    // different modes.
    if (m_insertThinSpacesAroundPunctuation && obj && obj->GetParent() &&
        obj->GetRange().GetStart() == obj->GetParent()->GetRange().GetStart() && text.Length() > 1)
    {
        // Check if we have a hyphen followed by space
        if ((text[0] == 8211 || text[0] == 8212) && wxIswhitespace(text[1]))
        {
            // Thin, non-stretching space. This is for e.g. Hungarian dialog where
            // there is a hyphen at the start of the paragraph followed by a non-stretching
            // thin space, allowing consecutive lines to align properly compared with
            // other kinds of spaces (KF8 lets non-breaking space stretch during jutification, which looks bad,
            // whereas a thin space doesn't.)
            // Hm, what about 8239, which is a thin non-breaking space?
            text[1] = 8201;
        }
    }
 
    static wxArrayInt targets;
    static wxArrayString replacements;
    static bool s_useNamedEntities = false;
    bool canUseNamedEntities = CanUseNamedEntities();

    static wxString noWrapStart = wxT("<span style=\"white-space:nowrap;\">");
    static wxString noWrapEnd = wxT("</span>");

    int i = 0;
    int len = 0;

    if (targets.GetCount() == 0 || canUseNamedEntities != s_useNamedEntities)
    {
        s_useNamedEntities = canUseNamedEntities;
        targets.Clear();
        replacements.Clear();

        wxRichTextAddReplacement('&', wxT("&amp__SEMICOLON__"));
        wxRichTextAddReplacement('<', wxT("&lt__SEMICOLON__"));
        wxRichTextAddReplacement('>', wxT("&gt__SEMICOLON__"));
        wxRichTextAddReplacement(8211, wxT("&#8211__SEMICOLON__"));
        wxRichTextAddReplacement(8212, wxT("&#8212__SEMICOLON__"));
        // Not necessary
        //wxRichTextAddReplacement(160, wxT("&#160__SEMICOLON__"));
        //thin space

        wxString thinSpace = m_thinSpaceEntity;
        if (!CanUseNamedEntities())
            m_thinSpaceEntity = wxT("&#8201;");
        else
            m_thinSpaceEntity = wxT("&thinsp;");

        m_thinSpaceEntity.Replace(wxT(";"), wxT("__SEMICOLON__"));
        wxRichTextAddReplacement(8201, m_thinSpaceEntity);

        // Soft hyphen
        if (canUseNamedEntities)
        {
            wxRichTextAddReplacement(173, wxT("&shy__SEMICOLON__"));
        }
        else
        {
            wxRichTextAddReplacement(173, wxT("&#173__SEMICOLON__"));
        }
    }

    bool addedSemicolons = false;
    len = text.Length();
    while (i < len)
    {
        int idx = targets.Index(text[i]);
        if (idx != -1)
        {
            addedSemicolons = true;
            const wxString& r = replacements[idx];
            int rLen = r.Length();
            if (i == (len - 1))
            {
                text = text.Left(i) + r;
            }
            else
            {
                text = text.Left(i) + r + text.Mid(i+1);
            }
            len += (rLen - 1);
            i += rLen;
        }
        else
             i++;
    }

    // Must do this first, or we can insert spaces in front of entity semicolons
    if (m_insertThinSpacesAroundPunctuation)
    {
        static wxString punctuationForThinSpaceLeft;
        static wxString punctuationForThinSpaceRight;
        if (punctuationForThinSpaceLeft.IsEmpty() && punctuationForThinSpaceRight.IsEmpty())
        {
            punctuationForThinSpaceRight << wxT('!');
            punctuationForThinSpaceRight << wxT('?');
            punctuationForThinSpaceRight << wxT(':');
            punctuationForThinSpaceRight << wxT(';');

            punctuationForThinSpaceLeft << wxT('/');
            punctuationForThinSpaceRight << wxT('/');

            // Left guillemet (<<): Decimal 171
            // Right guillemet (>>): Decimal 187
            punctuationForThinSpaceLeft << (wxChar) 171;
            punctuationForThinSpaceRight << (wxChar) 187;
        }

        wxString t;
        len = text.Length();
        bool changed = false;
        for (i = 0; i < len; i++)
        {
            wxChar ch = text[i];
            bool processedChar = false;

            if (punctuationForThinSpaceRight.Find(ch) != wxNOT_FOUND)
            {
                // If it's a colon and there's no space on either side,
                // could be a URL so don't add space
                if (ch == wxT(':') && i > 0 && i < (int) (text.Length()-1) &&
                    !wxIswhitespace(text[i-1]) && !wxIswhitespace(text[i+1]))
                {
                    // Do nothing
                }
                else
                {
                    if (t.Length() > 0)
                    {
                        if (wxIswhitespace(t[t.Length()-1]))
                        {
                            // Skip actual space before this punctuation, to replace with thin space
                            t = t.Mid(0, t.Length()-1);
                        }
                    }
                    
                    t << noWrapStart << m_thinSpaceEntity << noWrapEnd;
                    t << ch;
                    changed = true;
                    processedChar = true;
                    addedSemicolons = true;
                }
            }
            
            if (punctuationForThinSpaceLeft.Find(ch) != wxNOT_FOUND)
            {
                if (i < (len-1))
                {
                    if (wxIswhitespace(text[i+1]))
                    {
                        // Skip actual space after this punctuation, to replace with thin space
                        i ++;
                    }
                }

                if (!processedChar)
                    t << ch;

                t << noWrapStart << m_thinSpaceEntity << noWrapEnd;
                changed = true;
                processedChar = true;
                addedSemicolons = true;
            }

            if (!processedChar)
                t << ch;
        }

        if (changed)
        {
            text = t;
            len = text.Length();
        }
    }

    if (m_characterSubstitutionsFrom.GetCount() > 0)
    {
        for (i = 0; i < (int) m_characterSubstitutionsFrom.GetCount(); i++)
        {
            text.Replace(m_characterSubstitutionsFrom[i], m_characterSubstitutionsTo[i]);
        }
    }
    
    if (addedSemicolons)
        text.Replace(wxT("__SEMICOLON__"), wxT(";"));

    len = text.Length();
    if (m_convertBarToEmDash || m_convertNonBreakingHyphenToHyphen)
    {
        wxString t;
        for (i = 0; i < len; i++)
        {
            wxChar ch = text[i];
            bool addSpan = false;

            if (ch == 8213 && m_convertBarToEmDash)
            {
                addSpan = true;
                ch = 8212;
            }
            else if (ch == 8209 && m_convertNonBreakingHyphenToHyphen)
            {
                addSpan = true;
                ch = wxT('-');
            }

            if (addSpan)
            {
                bool addedSpan = false;
                int tLen = t.Length();
                if (tLen > 0)
                {
                    wxChar lastCh = t[tLen-1];
                    // Add a span to force no-break, but don't split up HTML elements or entities.
                    if (i > 0 && !wxIswhitespace(lastCh) && lastCh != 8212 &&
                        lastCh != wxT('>') && lastCh != wxT('<') && lastCh != wxT(';'))
                    {
                        t = t.Mid(0, tLen-1);
                        t += noWrapStart;
                        t += lastCh;
                        t += ch;
                        t += noWrapEnd;
                        addedSpan = true;
                    }
                }
                if (!addedSpan && i < (len-1) && !wxIswhitespace(text[i+1]) &&
                    text[i+1] != wxT('>') && text[i+1] != wxT('<') && text[i+1] != wxT('&'))
                {
                    t += noWrapStart;
                    t += ch;
                    t += text[i+1];
                    t += noWrapEnd;

                    addedSpan = true;

                    i ++;
                }
                else if (!addedSpan)
                    t += ch;
            }
            else
                t += ch;
        }
        text = t;
    }

    wxString toReplace = wxRichTextLineBreakChar;

    if (IsPreformatted())
    {
        text.Replace(toReplace, wxT("\n"));
    }
    else
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
            text.Replace(toReplace, wxT("<br/>"));
        else
            text.Replace(toReplace, wxT("<br>"));
    }

    // If encoding is not UTF-8, might not be able to write the text if not ASCII.
    // So use symbolic entities for commonly-used characters
    if (GetEncoding().Lower().Find(wxT("utf")) == wxNOT_FOUND)
    {
        ReplaceWithSymbolicEntities(text);
    }
}

// Can we use named entities? Not in HTML5/XML... HTML5 does not include a DTD reference in the doctype statement.
bool wxRichTextHTMLAdvHandler::CanUseNamedEntities() const
{
    if (GetVetoEntities() || (GetUseXHTML() && (GetEpubVersion() > 200 || GetHTMLVersion() > 4)))
        return false;
    else
        return true;
}
    
// Get text.
wxString wxRichTextHTMLAdvHandler::GetTextForParagraph(wxRichTextParagraph* para)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* child = node->GetData();
        wxRichTextRange childRange = child->GetRange();

        wxString childText = child->GetTextForRange(childRange);

        text += childText;
        node = node->GetNext();
    }

    return text;
}

void wxRichTextHTMLAdvHandler::BeginCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& str, bool& inSpan)
{
    wxString style;

    // When using CSS, the paragraphs should already have any character formatting specified
    // in the style, so don't repeat that formatting.
    wxTextAttrEx compareWith;
    compareWith = paraStyle;

    if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
    {
        // Make sure that if we are specifying a text size, and the paragraph specified a text size,
        // we use an inline style to work around multiplying em values.
        {
            bool useClass = true;
            bool hasCustomCSS = false;

            bool useSuperscript = (charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT) &&
                (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS));

            bool useSubscript = (charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) &&
                (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS));

            bool useSuperscriptTag = useSuperscript && (GetCustomSuperscriptCSS() == wxT("(tags)"));
            bool useSubscriptTag = useSubscript && (GetCustomSubscriptCSS() == wxT("(tags)"));

            bool subOrSuper = useSuperscript || useSubscript;

            // bool subOrSuper = (0 != (charStyle.GetTextEffects() & (wxTEXT_ATTR_EFFECT_SUPERSCRIPT|wxTEXT_ATTR_EFFECT_SUBSCRIPT)));

            // Two fonts combined will spell trouble if we use classes, which each define an em size.
            if ((paraStyle.HasFontSize() && charStyle.HasFontSize())
                || !charStyle.HasCharacterStyleName() || subOrSuper)
            {
                useClass = false;
            }
            
            // Don't use an inline style if we actually have custom CSS
            if (!charStyle.GetCharacterStyleName().IsEmpty())
            {
                wxRichTextCharacterStyleDefinition* def = m_buffer->GetStyleSheet()->FindCharacterStyle(charStyle.GetCharacterStyleName());
                if (def && !RichTextUtilities::GetCustomCSS(def).IsEmpty())
                {
                    useClass = true;
                    hasCustomCSS = true;
                }
            }

            // TODO: add to flags and remove with each usage, so if we've accounted for all flags,
            // no need for a span.

            if (useSuperscriptTag)
            {
                str << wxT("<sup>");
            }

            if (useSubscriptTag)
            {
                str << wxT("<sub>");
            }

            // Try optimization for italics and bold
            long flags = 0;
            bool hasBold = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_WEIGHT) && (charStyle.GetFont().GetWeight() == wxFONTWEIGHT_BOLD);
            if (hasBold)
                flags |= wxTEXT_ATTR_FONT_WEIGHT;
            bool hasItalic = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_ITALIC) && (charStyle.GetFont().GetStyle() == wxFONTSTYLE_ITALIC);
            if (hasItalic)
                flags |= wxTEXT_ATTR_FONT_ITALIC;

            // No, <u> is deprecated in HTML5
#if 0
            bool hasUnderline = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_UNDERLINE) && (charStyle.GetFont().GetUnderlined());
            if (hasUnderline)
                flags |= wxTEXT_ATTR_FONT_UNDERLINE;
#endif

            wxString extraAttributes;
            wxString customClass;
            bool canUseBoldAndItalic = !hasCustomCSS;

#ifdef wxHAVE_RICHTEXT2
            // Add optional id and text direction
            if (!RichTextUtilities::GetId(obj).IsEmpty())
            {
                wxString id(RichTextUtilities::GetId(obj));
                MakeBookmarkValid(id);
                extraAttributes << wxT(" id=\"") << id << wxT("\"");
            }

            // Write epub:type and more
            extraAttributes << WriteAdditionalAttributes(obj);

            if ((GetEpubVersion() < 2) && (GetHTMLVersion() < 5) && (obj->GetAttributes().GetTextEffectFlags() & wxTEXT_ATTR_EFFECT_RTL))
            {
                if (obj->GetAttributes().GetTextEffects() & wxTEXT_ATTR_EFFECT_RTL)
                {
                    extraAttributes << wxT(" dir=\"rtl\"");
                }
                else
                {
                    extraAttributes << wxT(" dir=\"ltr\"");
                }
            }
            customClass = obj->GetProperties().GetPropertyString(wxT("Class"));
            if (!customClass.IsEmpty())
                canUseBoldAndItalic = false;
#endif

            // If we can account for all the attributes at this point, then we can optimize.
            if (canUseBoldAndItalic && (flags != 0) && (flags == (charStyle.GetFlags() & ~(wxTEXT_ATTR_URL|wxTEXT_ATTR_CHARACTER_STYLE_NAME))))
            {
#ifdef wxHAVE_RICHTEXT2
                wxString extraStyles = GetCSSExtraPropertiesInline(obj);
                if (!extraStyles.IsEmpty() && !IsDTB())
                    extraAttributes << wxT(" style=\"") << extraStyles << wxT("\"");
#endif
                if (hasBold)
                {
                    // TODO if we have extra attributes, must emit a span instead
                    if (!IsTagInStack(wxT("strong")))
                    {
                        if (IsDTB())
                            str << wxT("<strong") << extraAttributes << wxT(">");
                        else
                            str << wxT("<b") << extraAttributes << wxT(">");
                    }
                    else
                    {
                        if (!extraAttributes.IsEmpty())
                        {
                            obj->GetProperties().SetProperty(wxT("HasSpan"), true);
                            str << wxT("<span") << extraAttributes << wxT(">");
                        }
                    }
                }
                if (hasItalic)
                {
                    // TODO if we have extra attributes, must emit a span instead
                    if (!IsTagInStack(wxT("em")) && !IsTagInStack(wxT("dfn")) && !IsTagInStack(wxT("var")))
                    {
                        if (IsDTB())
                            str << wxT("<em") << extraAttributes << wxT(">");
                        else
                            str << wxT("<i") << extraAttributes << wxT(">");
                    }
                    else
                    {
                        if (!extraAttributes.IsEmpty())
                        {
                            obj->GetProperties().SetProperty(wxT("HasSpan"), true);
                            str << wxT("<span") << extraAttributes << wxT(">");
                        }
                    }
                }
            }
            else
            {
                if (!useClass && customClass.IsEmpty() && charStyle.HasCharacterStyleName())
                {
                    // Override the class and use an inline style, so we can calculate the font
                    // size correctly in em.
                    wxString spanTag(wxT("span"));
                    if (IsCode(charStyle.GetCharacterStyleName()))
                        spanTag = wxT("code");

                    wxString styleStr;

                    {
                        wxStringOutputStream strStream(& styleStr);
                        wxTextOutputStream textStream2(strStream);
                        textStream2.SetMode(wxEOL_UNIX);
                        WriteCSSCharacterAttributes(m_buffer->GetStyleSheet(), textStream2, charStyle, charStyle.GetCharacterStyleName(), false, wxT(" "), paraStyle.GetFont().GetPointSize(), true /* is inline, so use single quotes */);
                    }
#ifdef wxHAVE_RICHTEXT2
                    styleStr << GetCSSExtraPropertiesInline(obj);
#endif

                    if (spanTag == wxT("span") && styleStr.IsEmpty() && extraAttributes.IsEmpty())
                    {
                        // No span necessary
                    }
                    else
                    {
                        str << wxT("<") << spanTag << extraAttributes;
                        if (!styleStr.IsEmpty())
                        {
                            str << wxT(" style=\"") << styleStr << wxT("\"");
                        }
                        str << wxT(">");
                    
                        inSpan = true;
                    }
                }
                else
                {
#ifdef wxHAVE_RICHTEXT2
                    wxString extraInlineProperties = GetCSSExtraPropertiesInline(obj);
#else
                    wxString extraInlineProperties;
#endif
                    if (!charStyle.HasCharacterStyleName() && (0 != (thisStyle.GetFlags() & ~(wxTEXT_ATTR_URL))))
                    {
                        // There was no character style, but still some attributes, so write those
                        // even though the document was a bit broken. Some attributes may not work
                        // when passing an empty character style name.
                        wxString c;
                        {
                            wxStringOutputStream propStrStream(& c);
                            wxTextOutputStream propStream(propStrStream);
                            int pointSize = 12;
#ifdef wxHAVE_RICHTEXT2
                            if (paraStyle.HasFontPointSize())
#else
                            if (paraStyle.HasFontSize())
#endif
                                pointSize = paraStyle.GetFont().GetPointSize();
                            WriteCSSCharacterAttributes(m_buffer->GetStyleSheet(), propStream, charStyle, wxEmptyString, false, wxT(" "), pointSize, true /* is inline, so use single quotes */);
                        }
                        extraInlineProperties << c;
                    }

                    wxString thisClass;
                    if (thisStyle.HasCharacterStyleName())
                        thisClass = RichTextStyleToHTMLStyleName(thisStyle.GetCharacterStyleName(), wxT("C_"));
                    if (!customClass.IsEmpty())
                        thisClass = customClass;

                    if (!extraAttributes.IsEmpty() ||
                        !extraInlineProperties.IsEmpty() ||
                        !thisClass.IsEmpty())
                    {
                        wxString spanTag(wxT("span"));
                        if (IsCode(charStyle.GetCharacterStyleName()))
                            spanTag = wxT("code");

                        str << wxT("<") << spanTag << extraAttributes;
                        if (!thisClass.IsEmpty() && !IsDTB())
                            str << wxT(" class=\"") << thisClass << wxT("\"");
                        if (!extraInlineProperties.IsEmpty())
                        {
                            str << wxT(" style=\"");
                            str << extraInlineProperties;
                            str << wxT("\"");
                        }

                        str << wxT(">");

                        inSpan = true;
                    }
                }
            }
        }
    }
    else if (thisStyle.HasFont())
    {
        // int thisStylePointSize = thisStyle.GetFont().GetPointSize();
        // int currentStylePointSize = compareWith.GetFont().GetPointSize();
        
        // Is there any change in the font properties of the item?
        if (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_FACE)
        {
            if (thisStyle.GetFont().GetFaceName() != compareWith.GetFont().GetFaceName())
            {
                wxString faceName(thisStyle.GetFont().GetFaceName());
                style += wxString::Format(wxT(" face=\"%s\""), faceName.c_str());
            }
        }

        if (thisStyle.GetFont().GetPointSize() != compareWith.GetFont().GetPointSize())
            // NOTE: em doesn't work here.
            style += wxString::Format(wxT(" size=\"%d\""), PtToSize(thisStyle.GetFont().GetPointSize()));
            // style += wxString::Format(wxT(" size=\"%.2fem\""), (float) PtToEm(thisStyle.GetFont().GetPointSize()));
        
        if (thisStyle.GetTextColour() != compareWith.GetTextColour())
        {
            if (GetAllowedCharacterAttributes() & wxTEXT_ATTR_TEXT_COLOUR)
            {
                wxString color(thisStyle.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX));
                style += wxString::Format(wxT(" color=\"%s\""), color.c_str());
            }
        }
        
        if (style.size())
        {
            str << wxString::Format(wxT("<font%s>"), style.c_str());
            m_font = true;
        }
        
        if (/* thisStyle.GetFont().GetWeight() != compareWith.GetFont().GetWeight() && */ thisStyle.GetFont().GetWeight() == wxFONTWEIGHT_BOLD)
            str << wxT("<b>");
        if (/* thisStyle.GetFont().GetStyle() != compareWith.GetFont().GetStyle() && */ thisStyle.GetFont().GetStyle() == wxFONTSTYLE_ITALIC)
            str << wxT("<i>");
        if (/* thisStyle.GetFont().GetUnderlined() != compareWith.GetFont().GetUnderlined() && */ thisStyle.GetFont().GetUnderlined())
            str << wxT("<u>");
    }

    EmitStyleSSMLSpeechProperties(str, obj, true);
}

void wxRichTextHTMLAdvHandler::EndCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream, bool inSpan)
{
    EmitStyleSSMLSpeechProperties(stream, obj, false);

    // m_suppressBookmarkOutput = false;

    // When using CSS, the paragraphs should already have any character formatting specified
    // in the style, so don't repeat that formatting.
    wxTextAttrEx compareWith;
    compareWith = paraStyle;
#if 0
    if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        compareWith = paraStyle;
    else
        compareWith = currentStyle;
#endif

    if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
    {
        {
            bool useSuperscript = (charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT) &&
                (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS));

            bool useSubscript = (charStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) &&
                (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS));

            bool useSuperscriptTag = useSuperscript && (GetCustomSuperscriptCSS() == wxT("(tags)"));
            bool useSubscriptTag = useSubscript && (GetCustomSubscriptCSS() == wxT("(tags)"));

            // Try optimization for italics and bold
            long flags = 0;
            bool hasBold = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_WEIGHT) && (charStyle.GetFont().GetWeight() == wxFONTWEIGHT_BOLD);
            if (hasBold)
                flags |= wxTEXT_ATTR_FONT_WEIGHT;
            bool hasItalic = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_ITALIC) && (charStyle.GetFont().GetStyle() == wxFONTSTYLE_ITALIC);
            if (hasItalic)
                flags |= wxTEXT_ATTR_FONT_ITALIC;

            // <u> deprecated by HTML 5, so don't emit it.
#if 0
            bool hasUnderline = (charStyle.GetFlags() & wxTEXT_ATTR_FONT_UNDERLINE) && (charStyle.GetFont().GetUnderlined());
            if (hasUnderline)
                flags |= wxTEXT_ATTR_FONT_UNDERLINE;
#endif

            bool canUseBoldAndItalic = true;

            // Don't use an inline style if we actually have custom CSS
            if (!charStyle.GetCharacterStyleName().IsEmpty())
            {
                wxRichTextCharacterStyleDefinition* def = m_buffer->GetStyleSheet()->FindCharacterStyle(charStyle.GetCharacterStyleName());
                if (def && !RichTextUtilities::GetCustomCSS(def).IsEmpty())
                {
                    canUseBoldAndItalic = false;
                }
            }

#ifdef wxHAVE_RICHTEXT2
            // Don't use b and i tags if we have a custom class.
            wxString customClass = obj->GetProperties().GetPropertyString(wxT("Class"));
            if (!customClass.IsEmpty())
                canUseBoldAndItalic = false;
#endif

            // If we can account for all the attributes at this point, then we can optimize.
            if (canUseBoldAndItalic && (flags != 0) && (flags == (charStyle.GetFlags() & ~(wxTEXT_ATTR_URL|wxTEXT_ATTR_CHARACTER_STYLE_NAME))))
            {
                if (hasItalic)
                {
                    if (!IsTagInStack(wxT("em")) && !IsTagInStack(wxT("dfn")) && !IsTagInStack(wxT("var")))
                    {
                        if (IsDTB())
                            stream << wxT("</em>");
                        else
                            stream << wxT("</i>");
                    }
                    else if (obj->GetProperties().HasProperty(wxT("HasSpan")))
                    {
                        stream << wxT("</span>");
                    }
                }
                if (hasBold)
                {
                    if (!IsTagInStack(wxT("strong")))
                    {
                        if (IsDTB())
                            stream << wxT("</strong>");
                        else
                            stream << wxT("</b>");
                    }
                    else if (obj->GetProperties().HasProperty(wxT("HasSpan")))
                    {
                        stream << wxT("</span>");
                    }
                }
            }
            else if (inSpan)
            {
                wxString spanTag(wxT("span"));
                if (IsCode(charStyle.GetCharacterStyleName()))
                    spanTag = wxT("code");
                stream << wxT("</") << spanTag << wxT(">");
            }

            if (useSubscriptTag)
                stream << wxT("</sub>");

            if (useSuperscriptTag)
                stream << wxT("</sup>");
        }
    }
    else if (thisStyle.HasFont())
    {
        if (/* thisStyle.GetFont().GetWeight() != compareWith.GetFont().GetWeight() && */ thisStyle.GetFont().GetWeight() == wxFONTWEIGHT_BOLD)
            stream << wxT("</b>");
        if (/* thisStyle.GetFont().GetStyle() != compareWith.GetFont().GetStyle() && */ thisStyle.GetFont().GetStyle() == wxFONTSTYLE_ITALIC)
            stream << wxT("</i>");
        if (/* thisStyle.GetFont().GetUnderlined() != compareWith.GetFont().GetUnderlined() && */ thisStyle.GetFont().GetUnderlined())
            stream << wxT("</u>");

        if (m_font)
        {
            m_font = false;
            stream << wxT("</font>");
        }
    }
}

void wxRichTextHTMLAdvHandler::BeginURL(wxRichTextObject* obj, const wxString& url1, wxTextOutputStream& str, bool removeTextDecoration)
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
            MakeBookmarkValid(bookmark);

#ifdef wxHAVE_RICHTEXT2
            // We didn't move the bookmark if we have marked it as 'locked', in which case we should still output it here.
            // Also don't move it if identified with a URL.
            bool isBookmarkLocked = obj && (urlParser.HasURL() || (obj->GetProperties().HasProperty(wxT("LockBookmark")) && obj->GetProperties().GetPropertyBool(wxT("LockBookmark"))));
#else
            bool isBookmarkLocked = false;
#endif

            if (HasFlags(wxRICHTEXT_HANDLER_ANCHOR_BEFORE_PARAGRAPH) && !isBookmarkLocked)
            {
                // Do nothing, we have already output it (possibly before the paragraph)
            }
            else
            {
                // Make sure we don't duplicate the same bookmark in one paragraph
                // (which might happen if we marked up several child fragments with
                // the bookmark)
                if (m_paragraphBookmarks.Index(bookmark) == wxNOT_FOUND)
                {
                    if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
                        bookmarkCode << wxT(" id=\"") << bookmark << wxT("\"");
                    else
                        bookmarkCode << wxT(" name=\"") << bookmark << wxT("\"");
                    m_paragraphBookmarks.Add(bookmark);
                }
            }

            if (!bookmarkCode.IsEmpty() && (!urlParser.HasURL() || GetHTMLVersion() == 0))
            {
                // If we don't have a URL, emit the anchor now.
                str << wxT("<a") << bookmarkCode << wxT("></a>");
                bookmarkCode = wxEmptyString;
            }

            // We do this so we don't close the bookmark after the text.
            // Otherwise, we would end up with unwanted link styling for bookmarks.
            // Actually, we know not to close bookmarks later so this is redundant.
            //m_suppressBookmarkOutput = true;
        }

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
            bool emittedRole = false;
            if (urlParser.HasRole() && (GetEpubVersion() > 200))
            {
                epubType << wxT(" role=\"") << urlParser.GetRole() << wxT("\"");
                emittedRole = true;
            }

             // iBooks/Epub 2 allows this. Actually it will fail Epubcheck, so don't do for Epub 2 (2024-12-30)
            if (obj->GetProperties().HasProperty(wxT("noteref")) && GetEpubVersion() > 200)
            {
                epubType = wxT(" epub:type=\"noteref\"");
                // Could cause errors
                // TODO: uncommenting; check why this causes errors
                if (!emittedRole)
                    epubType << ebEpubGenerator::ARIARoleAttributeForEpubType(wxT("noteref"));
            }
            else if (urlParser.HasEpubType() && (GetEpubVersion() > 200))
            {
                epubType << wxT(" epub:type=\"") << urlParser.GetEpubType() << wxT("\"");
                // Could cause errors
                // TODO: not seeing any at present. And there's this:
                // Epub:type must be accompanied by ARIA role:
                // http://kb.daisy.org/publishing/docs/html/roles.html
                // See https://www.w3.org/TR/epub-aria-authoring/#sec-mappings for mapping epub type to ARIA role.

                if (!emittedRole)
                    epubType << ebEpubGenerator::ARIARoleAttributeForEpubType(urlParser.GetEpubType());
            }
            
#endif

            // Abuse epubType variable to include an optional label
            if (urlParser.HasLabel() && (GetEpubVersion() > 200))
            {
                wxString label(urlParser.GetLabel());
                label = ConvertTextToHTML(label);
                epubType << wxT(" aria-label=\"") << label << wxT("\"");
            }

            wxString targetStr;
            if (!m_externalLinkTarget.IsEmpty() && url.Find(wxT("://")) != wxNOT_FOUND)
            {
                targetStr = wxString(wxT(" target=\"")) + m_externalLinkTarget + wxT("\"");
            }
            
            if (url.Find(wxT("href=\"")) != wxNOT_FOUND)
            {
                // Advanced: include all parts of the link
                str << wxT("<a") << bookmarkCode << epubType << wxT(" ") << url;
                
                if (url.Find(wxT("target=")) == wxNOT_FOUND)
                    str << targetStr;

                str << wxT(">");
            }
            else
            {
                wxString classNameCode;
#ifdef wxHAVE_RICHTEXT2
                if (!IsDTB())
                {
                    // An application can signal that it wants a class output to the link.
                    if (obj->GetProperties().HasProperty(wxT("LinkCharacterStyleName")))
                        classNameCode << wxT(" class=\"") << wxRichTextHTMLAdvHandler::RichTextStyleToHTMLStyleName(obj->GetProperties().GetPropertyString(wxT("LinkCharacterStyleName")), wxT("C_")) << wxT("\"");
                    else if (obj->GetProperties().HasProperty(wxT("LinkClass")))
                        classNameCode << wxT(" class=\"") << obj->GetProperties().GetPropertyString(wxT("LinkClass")) << wxT("\"");
                }
#endif

                str << wxT("<a") << bookmarkCode << classNameCode << epubType << wxT(" href=\"") << url << wxT("\"");
                str << targetStr;
#if 1
                if (removeTextDecoration)
                    str << wxT(" style=\"text-decoration: none !important;\"");
#endif
                str << wxT(">");
            }
        }
        // Don't know why this is here
        //else
        //    m_suppressBookmarkOutput = true;
    }
}

void wxRichTextHTMLAdvHandler::EndURL(wxRichTextObject* obj, const wxString& url, wxTextOutputStream& str)
{
    if (!url.IsEmpty())
    {
        wxRichTextURLParser urlParser(url);
        if (urlParser.HasURL())
        {
            str << wxT("</a>");
        }
    }

#if 0
    if (!url.IsEmpty() && !m_suppressBookmarkOutput && obj)
    {
        // Special syntax for bookmarks
        wxString url;

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
        url = wxRichTextSpecialObject::GetActualURL(obj);
#endif
        if (!url.IsEmpty())
        {
            stream << wxT("</a>");
        }
    }
#endif
}

#define USE_CLASS_IN_LIST_ITEM_ALWAYS 1

// http://www.pigsgourdsandwikis.com/2012/03/centering-in-ebooks-across-ereaders.html
#define USE_OUTER_DIV_ALIGNMENT_SOLUTION 1

/// Begin paragraph formatting
void wxRichTextHTMLAdvHandler::BeginParagraphFormatting(wxRichTextObject* obj, wxString& divOrP, const wxString& containerId, wxRichTextParagraph* para, const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& str,
    wxAutomaticStylesHelper& helper, bool& endExtraDiv, wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    wxString extraParagraphStyle; // Further styles for iBooks optimizations (etc), if any
    wxString extraParagraphStyleContent; // the content of the style attribute

    // Still need to specify wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS for non-Kindle, simple HTML

    bool useKF7CompatibilityLists = HasFlags(wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS) ||
                                    HasKF7Compatibility(wxT("list"));
    bool useKF7CompatibilityParagraphs = HasFlags(wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS) ||
                                    HasKF7Compatibility(wxT("paragraph"));


    bool previousBlockQuoteNeedsTermination = containerData.m_blockQuoteNeedsTermination;

    if (IsBlockquote(para->GetAttributes().GetParagraphStyleName()) && (!IsBlockquote(containerData.m_nextParagraphStyle) || !RichTextUtilities::GetNextSibling(para)))
    {
        containerData.m_blockQuoteNeedsTermination = true;
    }

#ifdef wxHAVE_RICHTEXT2
    // Used e.g. by footnotes
    if (obj->GetProperties().HasProperty(wxT("div-start")))
    {
        wxString divAttributes = obj->GetProperties().GetPropertyString(wxT("div-attributes"));
        str << wxT("<div");
        if (!divAttributes.IsEmpty())
            str << wxT(" ") << divAttributes;
        str << wxT(">\n");
    }
    else if (obj->GetProperties().HasProperty(wxT("aside-start")))
    {
        wxString divAttributes = obj->GetProperties().GetPropertyString(wxT("aside-attributes"));
        str << wxT("<aside");
        if (!divAttributes.IsEmpty())
            str << wxT(" ") << divAttributes;
        str << wxT(">");
    }
#endif

    wxString containerIdFragment;
    if (!containerId.IsEmpty())
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
            containerIdFragment << wxT(" id=\"") << containerId << wxT("\"");
        else
            containerIdFragment << wxT(" name=\"") << containerId << wxT("\"");
    }

#ifdef wxHAVE_RICHTEXT2
    // Write epub:type and more
    containerIdFragment << WriteAdditionalAttributes(obj);

    wxString extraStyles = GetCSSExtraPropertiesInline(obj);
    if (!extraStyles.IsEmpty())
        containerIdFragment << wxT(" style=\"") << extraStyles << wxT("\"");
#endif

#if USE_OUTER_DIV_ALIGNMENT_SOLUTION
    bool useOuterDiv = false;
    wxString outerDivStyle;
#endif

    if (HasFlags(wxRICHTEXT_HANDLER_IBOOKS) && (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) || HasFlags(wxRICHTEXT_HANDLER_XHTML)))
    {
        // Check whether we need to transfer the box attributes from the image to the div,
        // because for some reason iBooks likes it that way for single images in a paragraph.
        // Otherwise, iBooks will ignore the image dimensions and size the image to fit the window,
        // even if it's intended to be sized small (e.g. supplying a high-res image, but limiting
        // it to 100px x 100px so that quality doesn't suffer on hi-res machines.)
        // Don't do iBooks optimization if only a height is present.
        wxRichTextImageInfo imageInfo;
        wxRichTextObject* singleImageObj = ContainsSingleImage(para, & imageInfo);
        if (singleImageObj && !ChildOfBoxOrTable(para) && containerData.m_listTypes.GetCount() == 0 && /* avoid mismatched tags bug */
#ifdef wxHAVE_RICHTEXT2
            (
             (RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetWidth().IsValid()
             // New 2017-10-28 DOESN'T WORK: applying this fix for a height causes images to be totally
             // wrong in ADE, Bluefire. However, may be fine if non-percentage. No, can't get this to work
             // on ADE, whatever values of div and image height we use.
#if 0
              || (RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetHeight().IsValid() &&
                  RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)

#endif
              // For cm and percentage max width values, works better on iBooks using a div than
              // without div (ignored otherwise, even in recent iBooks).
              // Unfortunately no, can't do this, since then ADE no longer respects max width.
#if 0
              || RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetMaxSize().GetWidth().IsValid()
#endif
#if 0
              // No point in optimizing for percentage height because it doesn't work.
              || (RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() &&
                  RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().GetMaxSize().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
#endif
              ) &&
            !RichTextUtilities::GetImageAttributes(singleImageObj).GetTextBoxAttr().IsFloating())
#else
            (!imageInfo.m_width.IsEmpty() || !imageInfo.m_height.IsEmpty())
#endif
            )
        {
            containerData.m_optimizedImage = singleImageObj;

            // Signal to EndParagraphFormatting that we want a div here
            divOrP = wxT("div");

#ifdef wxHAVE_RICHTEXT2
            // With wxRTC, we can simply output all the box attributes from the image
            // in the div instead.
            wxString imageAttrStr;
            {
                wxRichTextAttr imageAttr = RichTextUtilities::GetImageAttributes(containerData.m_optimizedImage);
                if (thisStyle.HasAlignment() &&
                    (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE ||
                     thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT))
                {
#if USE_OUTER_DIV_ALIGNMENT_SOLUTION
                    useOuterDiv = true;
                    if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
                        outerDivStyle << wxT("text-align:center; width:100%;");
                    else if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
                        outerDivStyle << wxT("text-align:right; width:100%;");
#else
                    // We will be using these for alignment
                    imageAttr.GetTextBoxAttr().GetLeftMargin().Reset();
                    imageAttr.GetTextBoxAttr().GetRightMargin().Reset();
#endif
                }
                
                // Only emit the size, because if we associate a border
                // with the div, there can be a gap between the div and the box.
                wxRichTextAttr divAttr;
                divAttr.GetTextBoxAttr().GetSize() = imageAttr.GetTextBoxAttr().GetSize();
                divAttr.GetTextBoxAttr().GetMinSize() = imageAttr.GetTextBoxAttr().GetMinSize();

                if (imageAttr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
                    divAttr.GetTextBoxAttr().GetMaxSize().GetWidth() = imageAttr.GetTextBoxAttr().GetMaxSize().GetWidth();
                else
                    divAttr.GetTextBoxAttr().GetMaxSize().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
                
                if (imageAttr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid())
                    divAttr.GetTextBoxAttr().GetMaxSize().GetHeight() = imageAttr.GetTextBoxAttr().GetMaxSize().GetHeight();
#if 0
                // Why should we set this?? Runs the risk of being interpreted as the actual height
                // for e.g. ADE
                else
                    divAttr.GetTextBoxAttr().GetMaxSize().GetHeight().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
#endif

                wxStringOutputStream cssStream(& imageAttrStr);
                wxTextOutputStream cssTextStream(cssStream);

                wxRichTextHTMLOptimizations optimizations;
                // Images do NOT include padding in the size so size should be untouched.
                optimizations.m_widthIncludesPadding = false;

                WriteCSSBoxAttributes(optimizations, m_buffer->GetStyleSheet(), cssTextStream, divAttr, wxEmptyString, 0, wxT(" "), true);
            }
#if USE_OUTER_DIV_ALIGNMENT_SOLUTION
            if (useOuterDiv)
                imageAttrStr << wxT(" display:inline-block;");
#else
            if (thisStyle.HasAlignment())
            {
                if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
                    imageAttrStr << wxT(" margin-left:auto; margin-right:auto;");
                else if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
                    imageAttrStr << wxT(" margin-left:auto;");

            }
#endif
            extraParagraphStyleContent << imageAttrStr;
#else
            if (!imageInfo.m_width.IsEmpty())
                extraParagraphStyleContent << wxT("width:") << imageInfo.m_width << wxT("; ");

            if (!imageInfo.m_height.IsEmpty())
                extraParagraphStyleContent << wxT("height:") << imageInfo.m_height << wxT("; ");

            if (!imageInfo.m_alignment.IsEmpty() && imageInfo.m_alignment != wxT("none"))
                extraParagraphStyleContent << wxT("float:") << imageInfo.m_alignment << wxT("; ");

            if (!imageInfo.m_leftPadding.IsEmpty())
                extraParagraphStyleContent << wxT("padding-left:") << imageInfo.m_leftPadding << wxT("; ");
            if (!imageInfo.m_rightPadding.IsEmpty())
                extraParagraphStyleContent << wxT("padding-right:") << imageInfo.m_rightPadding << wxT("; ");
            if (!imageInfo.m_topPadding.IsEmpty())
                extraParagraphStyleContent << wxT("padding-top:") << imageInfo.m_topPadding << wxT("; ");
            if (!imageInfo.m_bottomPadding.IsEmpty())
                extraParagraphStyleContent << wxT("padding-bottom:") << imageInfo.m_bottomPadding << wxT("; ");

#if USE_OUTER_DIV_ALIGNMENT_SOLUTION
            if (thisStyle.HasAlignment() &&
                thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE ||
                thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            {
                useOuterDiv = true;
                if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
                    outerDivStyle << wxT("text-align:center; width:100%;");
                else if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
                    outerDivStyle << wxT("text-align:right; width:100%;");
                extraParagraphStyleContent << wxT(" display:inline-block;");
            }
#else
            if (thisStyle.HasAlignment())
            {
                if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
                    extraParagraphStyleContent << wxT(" margin-left:auto; margin-right:auto;");
                else if (thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
                    extraParagraphStyleContent << wxT(" margin-left:auto;");
            }
#endif

            extraParagraphStyleContent << wxT("max-width:100%; max-height:100%;");
#endif
        }
    }

    // Not sure about this. Surely we're already inserting figcaption?
#if 0
    if (para->GetAttributes().HasParagraphStyleName() &&
        IsCaptionParagraph(para->GetAttributes().GetParagraphStyleName()) &&
        IsTagInStack(wxT("figure")))
    {
        divOrP = wxT("figcaption");
    }
#endif

    wxString startTag = wxString(wxT("<")) + divOrP;
    
    // Doesn't do anything for ADE, at least not for regular English text.
#ifdef wxHAVE_RICHTEXT2
    if ((GetHTMLVersion() < 5) && (GetEpubVersion() < 2))
    {
        if (thisStyle.GetTextEffectFlags() & wxTEXT_ATTR_EFFECT_RTL)
        {
            if (thisStyle.GetTextEffects() & wxTEXT_ATTR_EFFECT_RTL)
            {
                startTag << wxT(" dir=\"rtl\"");
            }
            else
            {
                startTag << wxT(" dir=\"ltr\"");
            }
        }
        // Shouldn't need this
#if 0
        else if (GetRTLMode())
        {
            startTag << wxT(" dir=\"rtl\"");
        }
#endif
    }
#endif

    if (/* GetHTMLVersion() == 0 && */ thisStyle.HasPageBreak() && !IsDTB())
    {
        // Must close any lists before we insert a page break
        containerData.CloseLists(this, -1000, str);
#if 0
        if (previousBlockQuoteNeedsTermination)
        {
            str << wxT("</blockquote>\n");
            containerData.m_blockQuoteNeedsTermination = false;
            containerData.m_inBlockQuote --;
        }
#endif
        // TODO: don't write blockquote before we've closed lists

        if (GetPageBreakSpacingFix() == 1)
        {
            str << wxT("<!-- Invisible separator to preserve spacing -->\n");
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always; visibility: hidden; font-size: 0.1em;\">&#8291;</div>\n");
        }
        else
            str << wxT("<div style=\"") << GetPageBreakProperty() << wxT(": always;\"></div>\n");
    }

    if (!HasFlags(wxRICHTEXT_HANDLER_XHTML) && thisStyle.HasAlignment() && thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTER)
        str << wxT("<center>\n");

    // If the parent box has an alignment, but this paragraph doesn't, set this paragraph's
    // alignment in the "style" attribute (can't do it in the named style). This will
    // allow the appearance to be as per in the editor, rather than paragraphs inheriting
    // the box's alignment in generated code.
    if (!thisStyle.HasAlignment() && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_ALIGNMENT) &&
        ((obj->GetParent() && obj->GetParent()->GetAttributes().HasAlignment() && obj->GetParent()->GetAttributes().GetAlignment() != wxTEXT_ALIGNMENT_LEFT) ||
         (obj->GetParent()->GetParent() && obj->GetParent()->GetParent()->GetAttributes().HasAlignment() && obj->GetParent()->GetParent()->GetAttributes().GetAlignment() != wxTEXT_ALIGNMENT_LEFT)))
    {
        // The default for Kindle is to justify, which we can't get from 'initial'.
        if (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
            extraParagraphStyleContent << wxT("text-align:justify;");
        else
            extraParagraphStyleContent << wxT("text-align:left;");
    }

    if (!extraParagraphStyleContent.IsEmpty())
    {
        extraParagraphStyle = wxT(" style=\"");
        extraParagraphStyle << extraParagraphStyleContent;
        extraParagraphStyle << wxT("\"");
    }

    if (thisStyle.HasLeftIndent() && thisStyle.HasBulletStyle())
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

        // 2013-05-08: only close all lists if we're encountering a different list style on the same level.
        // Otherwise, allow nested lists of different types.
        if ((originalListLevel == (int) (containerData.m_indents.GetCount()-1)) &&
            containerData.m_currentListStyle != thisStyle.GetListStyleName())
        {
            containerData.CloseLists(this, -1000, str);
        }
        else
        {
            // Close levels deeper than this
            containerData.CloseLists(this, originalListLevel, str, isContinuationItem);
        }
#if 0
        if (previousBlockQuoteNeedsTermination)
        {
            str << wxT("</blockquote>\n");
            containerData.m_blockQuoteNeedsTermination = false;
            containerData.m_inBlockQuote --;
        }
#endif
        containerData.m_currentListStyle = thisStyle.GetListStyleName();
        
    #if USE_OUTER_DIV_ALIGNMENT_SOLUTION
        if (useOuterDiv)
        {
            endExtraDiv = true;
            str << wxT("<div style=\"") << outerDivStyle << wxT("\">\n");
        }
    #endif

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
            
            // wxHTML needs an extra <p> before a list when using <p> ... </p> in previous paragraphs.
            // TODO: pass a flag that indicates we're using wxHTML.
            // JACS: for now, if using XHTML, we're not using wxHTML
 
            //if (!HasFlags(wxRICHTEXT_HANDLER_XHTML))
            //    str << startTag << extraParagraphStyle << wxT(">\n");
            
            str << wxString().Pad((containerData.m_indents.GetCount()-1)*2);
            if (IsDTB())
            {
                str << wxT("<list type=\"") << tag << wxT("\"");
            }
            else
            {
                str << wxT("<") << tag;
            }

            // TODO: figure out why we needed this extra margin code
#if 0 // def __WXDEBUG__
            wxString extraStyle(wxT("margin-top:0;margin-bottom:0;margin-left:0;"));
#else
            wxString extraStyle(wxT("margin-top:0;margin-bottom:0;"));
#endif       
            if (/* !listStyle.IsEmpty() && */ !extraStyle.IsEmpty() && wxRICHTEXT_HANDLER_USE_CSS && !IsDTB())
                str << wxT(" style=\"") << listStyle << extraStyle << wxT("\"");
            
            str << wxT(">");
            str << wxT("\n");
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
            str << wxString().Pad((containerData.m_indents.GetCount()-1)*2) << wxT("<li");

#ifdef wxHAVE_RICHTEXT2
            // Allow the paragraph to signal an Epub type or role to the list item
            if (GetEpubVersion() >= 300)
            {
                wxString epubType = obj->GetProperties().GetPropertyString(wxT("ListItemEpubType"));
                // Not yet implemented in calling code, but see mapping: should be where we can add it
                wxString role = obj->GetProperties().GetPropertyString(wxT("ListItemRole"));
                if (!epubType.IsEmpty())
                {
                    str << wxT(" epub:type=\"") << epubType << wxT("\"");
                    // Could cause errors
                    //str << ebEpubGenerator::ARIARoleAttributeForEpubType(epubType);
                }

                if (!role.IsEmpty())
                {
                    str << wxT(" role=\"") << role << wxT("\"");
                }
            }
#endif
        }

        // TODO: first initialize booleans for whether to have a li class,
        // whether to have a p class, and whether to do Mobi optimization.

        // Lists are not handled well by Mobipocket so we need two different
        // strategies. With Epub/XHTML, we can use vertical spacing in the individual
        // paragraphs, but NOT in the <li> class because this will cause accumulation
        // of vertical spacing for nested lists, so you'll get large spacing where you don't
        // want it, and none where you do.
        //
        // With Mobipocket, that simply doesn't work - specifying a paragraph causes bizarre spacing -
        // so the fallback is to specify vertical spacing in the <li> but for the top-level
        // list ONLY. Nested items will just have to be spaced tightly. We will assume that the paragraph
        // spacing for the first item in the list will be the same as for the last in the list,
        // which is probably true most of the time. (We could look ahead to the last list item, but it would
        // complicate the code further.)
        //
        // So in summary:
        // 
        //
        // 1) Epub/XHTML:
        //    a) Create an automatic style for the <li> that has:
        //      - font attributes
        //      - left margin attributes
        //      - NO vertical margin or padding attributes
        //    b) Create an automatic style for the <p> inside the <li> that has:
        //      - margin-top, margin-bottom (before and after para spacing)
        //      - NO left margin attributes - WRONG, needs this for space after bullet
        //      - NO font attributes (catered for by the above)
        // 2) Mobipocket:
        //      - Create an automatic style for the <li>, and have no <p>.
        //        For top-level items, this style has top and bottom margins.
        //        For nested items, this style has no margin or padding attributes at all (or set to zero).

        // For wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS, put the class or style in the "li" tag instead of paragraph.

        // TODO: not using wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS !!! Should do.
        // Or rather, introduce wxRICHTEXT_HANDLER_KF7 flag.
        // For now, we're using wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS for this.

        bool useClassInListItem = HasFlags(wxRICHTEXT_HANDLER_USE_CSS) &&
                                  para->GetAttributes().HasListStyleName() &&
                                  para->GetAttributes().HasParagraphStyleName()
                                  && !isContinuationItem

                                  ;
        bool useClassInParagraph = HasFlags(wxRICHTEXT_HANDLER_USE_CSS) &&
                                  para->GetAttributes().HasListStyleName() &&
                                  para->GetAttributes().HasParagraphStyleName() &&
                                  !useKF7CompatibilityLists;

        // The overall combined list/paragraph style
#if 1 // defined(wxHAVE_RICHTEXT2)
        wxRichTextAttr newAttr = thisStyle;
#else
        wxTextAttrEx newAttr = thisStyle;
#endif

        if (useClassInListItem||useClassInParagraph)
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

        // Add the container id to the list item
        if (!isContinuationItem && !useClassInParagraph && !containerIdFragment.IsEmpty())
        {
            str << containerIdFragment;
            containerIdFragment = wxEmptyString;
        }

        if (useClassInListItem)
        {
            wxRichTextAttr listItemAttr = newAttr;
            bool omitVerticalSpacing = true;
            
            if (useKF7CompatibilityLists)
            {
                // Only honour the spacing of the first level of a list, or it ends up accumulated in the wrong place.
                omitVerticalSpacing = (listItemAttr.GetOutlineLevel() > 0);
            }

            if (omitVerticalSpacing)
            {
                listItemAttr.SetParagraphSpacingBefore(0);
                listItemAttr.SetParagraphSpacingAfter(0);
            }

            // We've already incorporated this using GetStyleMergedWithBase above so no need
            // to use a base style.
            wxString baseStyle ; // = para->GetAttributes().GetParagraphStyleName();
            bool createdNewStyle = false;
            wxRichTextParagraphStyleDefinition* newDef =
                helper.FindOrCreateAutoParagraphStyle(listItemAttr, baseStyle, createdNewStyle,
                    wxT("ListItem"), true /* shortName */, fontScale);
            if (!IsDTB())
            {
                wxString name = RichTextStyleToHTMLStyleName(newDef->GetName(), wxT("P_"));
                str << wxT(" class=\"") << name.c_str() << wxT("\"");
            }

#ifdef wxHAVE_RICHTEXT2
            if (GetWriteSelectors())
                newDef->GetProperties().SetProperty(wxT("UseListSelector"), true);
#endif
        }

        if (!isContinuationItem)
        {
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

#if 0
            // Doesn't actually make any difference to KF7 according to Kindle Previewer,
            // and causes EpubCheck errors, so don't use.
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
#endif

            str << wxT(">");
        }

        // Don't emit heading or paragraph tag for Mobipocket, it doesn't work on Kindle
        if (useClassInParagraph)
        {
            wxTextAttrEx paraAttr = newAttr;

            // TODO: if we're a continuation item, we know that we need to take into account the overall item scale.
            // So for this kind of item, we need to use the current level's scale factor and not
            // the upper level's.

            // Don't repeat the font attributes if we've specified them in the list item class already
            // Don't pass a base class since the font will still be used
            if (useClassInListItem)
                paraAttr.SetFlags(paraAttr.GetFlags() & ~(wxTEXT_ATTR_FONT));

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

            // INSERT BLOCKQUOTE
            if (IsBlockquote(para->GetAttributes().GetParagraphStyleName()) && !IsBlockquote(containerData.m_previousParagraphStyle))
            {
                containerData.m_inBlockQuote ++;
            }

            if (containerData.m_inBlockQuote > 0)
            {
                // TODO: why do I set the margin? Maybe because paragraph styles set it.
                str << wxT("<blockquote style=\"margin: 0;\">\n");
            }

            int headingLevel = 0;
            if (IsHeadingStyle(thisStyle, thisStyle.GetParagraphStyleName(), headingLevel))
            {
                str << wxString::Format(wxT("<h%d"), headingLevel) << containerIdFragment;
                if (!IsDTB())
                    str << wxT(" class=\"") << name << wxT("\"");
                str << extraParagraphStyle << wxT(">");
#ifdef wxHAVE_RICHTEXT2
                if (GetWriteSelectors())
                    newDef->GetProperties().SetProperty(wxT("UseHeadingSelector"), true);
#endif
            }
            else
            {
                //str << wxString::Format(wxT(" class=\"%s\"%s>"), name.c_str(), extraParagraphStyle.c_str());
                str << startTag << containerIdFragment;
                if (!IsDTB())
                    str << wxT(" class=\"") << name << wxT("\"");
                str << extraParagraphStyle << wxT(">");
#ifdef wxHAVE_RICHTEXT2
                if (GetWriteSelectors())
                {
                    if (divOrP == wxT("p"))
                        newDef->GetProperties().SetProperty(wxT("UseParagraphSelector"), true);
                    else
                        newDef->GetProperties().SetProperty(wxT("UseDivSelector"), true);
                }
#endif
            }
        }
        else if (useKF7CompatibilityLists && isContinuationItem)
        {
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
        }
    }
    else
    {
        // Not a list item
        bool previousParagraphWasList = (containerData.m_listTypes.GetCount() > 0);

        containerData.CloseLists(this, -1000, str);
        
        if (IsBlockquote(para->GetAttributes().GetParagraphStyleName()) && !IsBlockquote(containerData.m_previousParagraphStyle))
        {
            containerData.m_inBlockQuote ++;
        }

        if (containerData.m_inBlockQuote > 0)
        {
            // TODO: why do I set the margin? Maybe because paragraph styles set it.
            str << wxT("<blockquote style=\"margin: 0;\">\n");
        }

#if USE_OUTER_DIV_ALIGNMENT_SOLUTION
        if (useOuterDiv)
        {
            endExtraDiv = true;
            str << wxT("<div style=\"") << outerDivStyle << wxT("\">\n");
        }
#endif

        if (para->GetAttributes().HasParagraphStyleName() && HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            wxString name = RichTextStyleToHTMLStyleName(para->GetAttributes().GetParagraphStyleName(), wxT("P_"));

#ifdef wxHAVE_RICHTEXT2
            if (!para->GetProperties().GetPropertyString(wxT("Class")).IsEmpty())
                name = para->GetProperties().GetPropertyString(wxT("Class"));
#endif

            int headingLevel = 0;
            if (IsHeadingStyle(para->GetAttributes(), para->GetAttributes().GetParagraphStyleName(), headingLevel) && !ContainsContainers(para))
            {
                str << wxString::Format(wxT("<h%d"), headingLevel) << containerIdFragment;
                if (!IsDTB())
                    str << wxT(" class=\"") << name << wxT("\"");
                str << extraParagraphStyle << wxT(">");
#ifdef wxHAVE_RICHTEXT2
                if (GetWriteSelectors() && m_buffer && m_buffer->GetStyleSheet())
                {
                    wxRichTextParagraphStyleDefinition* def = m_buffer->GetStyleSheet()->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
                    if (def)
                        def->GetProperties().SetProperty(wxT("UseHeadingSelector"), true);
                }
#endif
            }
            else
            {
                str << startTag << containerIdFragment;
                if (!IsDTB())
                    str << wxT(" class=\"") << name << wxT("\"");
                str << extraParagraphStyle << wxT(">");
#ifdef wxHAVE_RICHTEXT2
                if (GetWriteSelectors() && m_buffer && m_buffer->GetStyleSheet())
                {
                    wxRichTextParagraphStyleDefinition* def = m_buffer->GetStyleSheet()->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
                    if (def)
                    {
                        if (divOrP == wxT("p"))
                            def->GetProperties().SetProperty(wxT("UseParagraphSelector"), true);
                        else
                            def->GetProperties().SetProperty(wxT("UseDivSelector"), true);
                    }
                }
#endif
            }
        }
        else // No paragraph name or no CSS
        {
            // In simple HTML/HTB, if we just ended a list, we need to emit a paragraph tag for reasonable spacing.
            if (previousParagraphWasList && !HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
                str << wxT("<p>");

            int headingLevel = 0;
            if (IsHeadingStyle(para->GetAttributes(), para->GetAttributes().GetParagraphStyleName(), headingLevel))
                startTag = wxString::Format(wxT("<h%d"), headingLevel);

            wxString align = GetAlignment(thisStyle);

            // Shouldn't use align; deprecated. Unless we're writing Mobipocket.
            if (useKF7CompatibilityParagraphs) //  && (HasFlags(wxRICHTEXT_HANDLER_USE_CSS)||HasFlags(wxRICHTEXT_HANDLER_XHTML)))
            {
                if (align==wxT("left"))
                    str << startTag << containerIdFragment << wxString::Format(wxT(" align=\"%s\""), align.c_str());
                else
                    str << startTag << containerIdFragment;
            }
            else if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS)||HasFlags(wxRICHTEXT_HANDLER_XHTML))
                str << startTag << containerIdFragment;
            else
            {
                // Simple HTML

                if (!containerIdFragment.IsEmpty())
                    str << wxT("<a") << containerIdFragment << wxT("></a>");
                if (startTag.Find(wxT("<p")) != 0)
                    // only write <p> on closing, for simple HTML
                    str << startTag << wxString::Format(wxT(" align=\"%s\""), align.c_str());
            }
            
            wxString styleStr;
            
            if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && thisStyle.HasParagraphSpacingBefore())
            {
                float spacingBeforeMM = thisStyle.GetParagraphSpacingBefore() / 10.0;
                
                styleStr += wxToCLocale(wxString::Format(wxT("margin-top: %.2fmm; "), spacingBeforeMM));
            }
            if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && thisStyle.HasParagraphSpacingAfter())
            {
                float spacingAfterMM = thisStyle.GetParagraphSpacingAfter() / 10.0;
                
                styleStr += wxToCLocale(wxString::Format(wxT("margin-bottom: %.2fmm; "), spacingAfterMM));
            }

            float indentLeftMM = (thisStyle.GetLeftIndent() + thisStyle.GetLeftSubIndent())/10.0;
            if (thisStyle.HasLeftIndent())
            {
                if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && (indentLeftMM > 0.0))
                {
                    styleStr += wxToCLocale(wxString::Format(wxT("margin-left: %.2fmm; "), indentLeftMM));
                }
                // First line indentation
                float firstLineIndentMM = - thisStyle.GetLeftSubIndent() / 10.0;
                if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && (firstLineIndentMM > 0.0))
                {
                    styleStr += wxToCLocale(wxString::Format(wxT("text-indent: %.2fmm; "), firstLineIndentMM));
                }
            }

            float indentRightMM = thisStyle.GetRightIndent()/10.0;
            if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && thisStyle.HasRightIndent() && (indentRightMM > 0.0))
            {
                styleStr += wxToCLocale(wxString::Format(wxT("margin-right: %.2fmm; "), indentRightMM));
            }

            if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS)||HasFlags(wxRICHTEXT_HANDLER_XHTML))
            {
                if (!styleStr.IsEmpty())
                    str << wxT(" style=\"") << styleStr << wxT("\"");
            
                str << wxT(">");
            }
            else
            {
                // Simple HTML
                if (startTag.Find(wxT("<p")) != 0)
                    str << wxT(">");
            }
            
            // TODO: a better way convert to pixels
            int indentPixels = (int) (indentLeftMM*10/4);
            
            if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && indentPixels > 0)
            {
                // Use a table to do indenting if we don't have CSS
                str << wxString::Format(wxT("<table border=0 cellpadding=0 cellspacing=0><tr><td width=\"%d\"></td><td>"), indentPixels);
                paraData.m_inTable = true;
            }
            
            if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && (thisStyle.GetLeftSubIndent() < 0))
            {
                str << SymbolicIndent( - thisStyle.GetLeftSubIndent());
            }
        }
    }
    if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        OutputFont(thisStyle, str); // TODO: optimize!
    
    if (HasFlags(wxRICHTEXT_HANDLER_IBOOKS) && thisStyle.HasAlignment() && thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTER)
    {
        // Forces iBooks to respect centering
        if (!paraData.m_noSpans)
            str << wxT("<span>");
    }

    EmitStyleSSMLSpeechProperties(str, obj, true);
}

/// End paragraph formatting
void wxRichTextHTMLAdvHandler::EndParagraphFormatting(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    EmitStyleSSMLSpeechProperties(stream, obj, false);

    bool useKF7CompatibilityLists = HasFlags(wxRICHTEXT_HANDLER_NO_LIST_ITEM_PARAGRAPHS) ||
                                    HasKF7Compatibility(wxT("list"));

    wxString endTag = wxString(wxT("</")) + divOrP + wxT(">");
    wxRichTextParagraph* para = wxDynamicCast(obj, wxRichTextParagraph);

    if (HasFlags(wxRICHTEXT_HANDLER_IBOOKS) && thisStyle.HasAlignment() && thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTER)
    {
        // Forces iBooks to respect centering
        if (!paraData.m_noSpans)
            stream << wxT("</span>");
    }

    if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
    {
        if (thisStyle.HasFont())
            stream << wxT("</font>");
    }

    if (paraData.m_inTable)
    {
        wxString thisEndTag(endTag);
        if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            // Simple HTML
            if (thisEndTag != wxT("</div"))
                thisEndTag = wxT("<p>");
        }

        stream << wxT("</td></tr></table>") << thisEndTag << wxT("\n");

        if (containerData.m_inBlockQuote > 0)
            stream << wxT("</blockquote>\n");

        if (containerData.m_blockQuoteNeedsTermination)
        {
            containerData.m_blockQuoteNeedsTermination = false;
            containerData.m_inBlockQuote --;
        }

        paraData.m_inTable = false;

    }
    else
    {
        bool endParagraph = false;

        if (thisStyle.HasLeftIndent() && thisStyle.HasBulletStyle())
        {
            bool useClassInParagraph = HasFlags(wxRICHTEXT_HANDLER_USE_CSS) &&
                                       thisStyle.HasListStyleName() &&
                                       thisStyle.HasParagraphStyleName() &&
                                       !useKF7CompatibilityLists;

            endParagraph = useClassInParagraph;
        }
        else
            endParagraph = true;

        if (endParagraph)
        {
            wxString name = thisStyle.GetParagraphStyleName();
            int headingLevel = 0;
            if (IsHeadingStyle(thisStyle, thisStyle.GetParagraphStyleName(), headingLevel) && para && !ContainsContainers(para))
                stream << wxString::Format(wxT("</h%d>"), headingLevel);
            else if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS) && !HasFlags(wxRICHTEXT_HANDLER_XHTML))
            {
                if (!paraData.m_noParagraphElement)
                    stream << wxT("<p>"); // For simple HTML, has to be at the end or we get spurious leading space
            }
            else
                stream << endTag;
        }

        if (containerData.m_inBlockQuote > 0)
            stream << wxT("</blockquote>\n");

        if (containerData.m_blockQuoteNeedsTermination)
        {
            containerData.m_blockQuoteNeedsTermination = false;
            containerData.m_inBlockQuote --;
        }
    }
    if (!HasFlags(wxRICHTEXT_HANDLER_XHTML) && thisStyle.HasAlignment() && thisStyle.GetAlignment() == wxTEXT_ALIGNMENT_CENTER)
        stream << wxT("</center>\n");

#ifdef wxHAVE_RICHTEXT2
    // Used e.g. by footnotes
    if (obj->GetProperties().HasProperty(wxT("div-end")))
    {
        stream << wxT("</div>\n");
    }
    else if (obj->GetProperties().HasProperty(wxT("aside-end")))
    {
        stream << wxT("</aside>\n");
    }
#endif
}

// If we're injecting SSML, and we have styles that include speech properties,
// emit them as SSML.
void wxRichTextHTMLAdvHandler::EmitStyleSSMLSpeechProperties(wxTextOutputStream& stream, wxRichTextObject* obj, bool start)
{
#ifdef wxHAVE_RICHTEXT2
    if (GetInjectSSML())
    {
        wxRichTextSSMLHandler ssmlHandler;
        wxRichTextSpeechProperties properties;
        ssmlHandler.SetBuffer(GetBuffer());
        ssmlHandler.GetSpeechProperties(obj, properties);

        if (!properties.IsEmpty())
        {
            wxString ssmlStr;
            ssmlHandler.EmitSpeechProperties(properties, start, ssmlStr, obj);
            stream << ssmlStr;
        }
    }
#endif
}

/// Called before paragraph is emitted
void wxRichTextHTMLAdvHandler::BeforeParagraph(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    // Nothing
}


/// Called after paragraph is emitted
void wxRichTextHTMLAdvHandler::AfterParagraph(wxRichTextObject* obj, const wxString& divOrP,
    const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
    wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData)
{
    // Nothing
}

/// Output font tag
void wxRichTextHTMLAdvHandler::OutputFont(const wxTextAttrEx& style, wxTextOutputStream& stream)
{
    if (style.HasFont())
    {
        stream << wxString::Format(wxT("<font"));
        if (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_FACE)
            stream << wxString::Format(wxT(" face=\"%s\""), style.GetFont().GetFaceName().c_str());

        stream << wxString::Format(wxT(" size=\"%d\""), PtToSize(style.GetFont().GetPointSize()));
        
        if (style.HasTextColour() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_TEXT_COLOUR))
            stream << wxString::Format(wxT(" color=\"%s\""), style.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX).c_str());
        stream << wxT(">");
    }
}

int wxRichTextHTMLAdvHandler::TypeOfList(wxRichTextHTMLContainerData& containerData, const wxTextAttrEx& thisStyle, wxString& tag, wxString& style)
{
    // We can use number attribute of li tag but not all the browsers support it.
    // also wxHtmlWindow doesn't support type attribute.

    bool m_is_ul = false;
    if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC) // |wxTEXT_ATTR_BULLET_STYLE_PERIOD))
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ol");
            //if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PERIOD)
                style = wxT("list-style-type: decimal;");
            // No, can't do this to remove period.
            //else
            //    style = wxT("list-style-type: none;");
        }
        else
            tag = wxT("ol type=\"1\"");
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ol");
            style = wxT("list-style-type: upper-alpha;");
        }
        else
            tag = wxT("ol type=\"A\"");
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ol");
            style = wxT("list-style-type: lower-alpha;");
        }
        else
            tag = wxT("ol type=\"a\"");
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ol");
            style = wxT("list-style-type: upper-roman;");
        }
        else
            tag = wxT("ol type=\"I\"");
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ol");
            style = wxT("list-style-type: lower-roman;");
        }
        else
            tag = wxT("ol type=\"i\"");
    }
    else
    {
        if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
        {
            tag = wxT("ul");
            if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_STANDARD)
            {
                if (thisStyle.GetBulletName() == wxT("standard/circle-outline"))
                    style = wxT("list-style-type: circle;");
                else if (thisStyle.GetBulletName() == wxT("standard/circle"))
                    style = wxT("list-style-type: disc;");
                else if (thisStyle.GetBulletName() == wxT("standard/square"))
                    style = wxT("list-style-type: square;");
            }
            // We use this convention to denote no bullet
            else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_SYMBOL)
            {
                // Arguably the list style type should be none IF
                // we're also implementing the bullet CSS properly, otherwise
                // it should still fall back to a bullet of some kind for
                // compatibility.
                if (thisStyle.GetBulletText().IsEmpty())
                {
                    if (HasFlags(wxRICHTEXT_HANDLER_XHTML)||HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
                    {
                        style = wxT("list-style-type: none;");
                    }
                }
            }
            if (style.IsEmpty())
            {
                // Normally, if we don't specify a style, then we let HTML choose it.
                // But if the previous level was an ordered list, we need to
                // override this. We're assuming that we haven't added to m_listTypes
                // at this point.
                if (containerData.m_listTypes.GetCount() > 0 && containerData.m_listTypes[containerData.m_listTypes.GetCount()-1] == 0 /* ol */)
                {
                    style = wxT("list-style-type: disc;");
                }
            }
        }
        else
            tag = wxT("ul");
        m_is_ul = true;
    }

    if (m_is_ul)
        return 1;
    else
        return 0;
}

/// Closes lists to given indent (-1000 means close all)
void wxRichTextHTMLContainerData::CloseLists(wxRichTextHTMLAdvHandler* handler, int level, wxTextOutputStream& str, bool isContinuationParagraph, bool emitText)
{
    // Close levels higher than this
    int i = m_outlines.GetCount()-1;
    while (i >= 0)
    {
        int l = m_outlines[i];
        if (l > level)
        {
            if (emitText)
            {
                if (handler->HasFlags(wxRICHTEXT_HANDLER_XHTML))
                    str << wxString().Pad(i*2) << wxT("</li>\n");

                if (handler->IsDTB())
                {
                    str << wxT("</list>\n");
                }
                else
                {
                    if (m_listTypes[i] == 0)
                        str << wxString().Pad(i*2) << wxT("</ol>\n");
                    else
                        str << wxString().Pad(i*2) << wxT("</ul>\n");
                }
            }
            m_indents.RemoveAt(i);
            m_outlines.RemoveAt(i);
            m_listTypes.RemoveAt(i);
            m_listFontScaleFactors.RemoveAt(i);
            m_numbering.RemoveAt(i);
        }
        else if (l == level)
        {
            if (emitText)
            {
                if (!isContinuationParagraph && handler->HasFlags(wxRICHTEXT_HANDLER_XHTML))
                    str << wxString().Pad(i*2) << wxT("</li>\n");
            }
            break;
        }
        else
            break;

        i --;
    }

    if (m_indents.GetCount() == 0)
        m_currentListStyle = wxEmptyString;
}

wxString wxRichTextHTMLAdvHandler::GetAlignment( const wxTextAttrEx& thisStyle )
{
    switch( thisStyle.GetAlignment() )
    {
    case wxTEXT_ALIGNMENT_LEFT:
        return  wxT("left");
    case wxTEXT_ALIGNMENT_RIGHT:
        return wxT("right");
    case wxTEXT_ALIGNMENT_CENTER:
        return wxT("center");
    case wxTEXT_ALIGNMENT_JUSTIFIED:
        return wxT("justify");
    default:
        return wxT("left");
    }
}

#ifdef wxHAVE_RICHTEXT2

// Get image attributes; the properties have been extracted to 'info'
wxString wxRichTextHTMLAdvHandler::GetImageAttributes(const wxRichTextAttr& attr1, wxString& imageName, wxRichTextImageInfo& info, wxRichTextHTMLContainerData& containerData)
{
    wxString str;
    wxRichTextAttr attr(attr1);

    wxString className = info.m_class;
    if (attr1.GetTextBoxAttr().HasBoxStyleName())
        className = RichTextStyleToHTMLStyleName(attr1.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));

    // Now done in application
#if 0
    if (HasFlags(wxRICHTEXT_HANDLER_XHTML) && GetLimitImagesToViewerSize() && !HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
    {
        // Due to a bug/quirk in ADE and related viewers, max size is used as actual size
        // if no actual size is specified. So set pixel sizes if no size specified, to try
        // to defeat automatic sizing to 100%.
        // Can't set both max width and max height if we have specified width and height or we
        // get distortion, but setting max width is better than nothing.
        bool onlySetWidthMax = false;
        if (!attr.GetTextBoxAttr().GetSize().GetWidth().IsValid() &&
            !attr.GetTextBoxAttr().GetSize().GetHeight().IsValid())
        {
            if (info.GetOriginalPixelSize().x >= 0 && info.GetOriginalPixelSize().y > 0)
            {
                attr.GetTextBoxAttr().GetSize().GetWidth().SetValue(info.GetOriginalPixelSize().x, wxTEXT_ATTR_UNITS_PIXELS);
                onlySetWidthMax = true;
            }
        }

        if (attr.GetTextBoxAttr().GetSize().GetWidth().IsValid() ||
            attr.GetTextBoxAttr().GetSize().GetHeight().IsValid())
        {
            if (!attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
                attr.GetTextBoxAttr().GetMaxSize().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
            if (!attr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() && !onlySetWidthMax)
                attr.GetTextBoxAttr().GetMaxSize().GetHeight().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
        }
    }
#endif

    // At this point, attr has the appropriate dimensions, and
    // info has the remaining properties, whether or not the
    // old-style properties had been converted previously.

    wxString cssStyle;

    if (GetImageFileTable())
    {
        // Select a new name if we already auto-generated this name
        GetImageFileTable()->ResolveClash(info.m_name, imageName);
    }
    
    if (HasFlags(wxRICHTEXT_HANDLER_XHTML) && HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
    {        
        if (containerData.m_optimizedImage != NULL) // assuming this is the only one in the paragraph
        {
            // iBooks optimization - size is 100%, parent div has the image size

            if (attr.GetTextBoxAttr().GetSize().GetWidth().IsValid())
                attr.GetTextBoxAttr().GetSize().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
            if (attr.GetTextBoxAttr().GetSize().GetHeight().IsValid())
                  attr.GetTextBoxAttr().GetSize().GetHeight().Reset();

            // These will be output at the div level
            attr.GetTextBoxAttr().GetMaxSize().Reset();
            attr.GetTextBoxAttr().GetMinSize().Reset();
            attr.GetTextBoxAttr().GetPosition().Reset();

            // Output these for the image, not the div
#if 0
            attr.GetTextBoxAttr().GetBorder().Reset();
            attr.GetTextBoxAttr().GetOutline().Reset();
            attr.GetTextBoxAttr().GetMargins().Reset();
            attr.GetTextBoxAttr().GetPadding().Reset();
            attr.GetTextBoxAttr().SetFlags(0);
#endif
        }

        // If we have a style, we shouldn't emit inline attributes, since we can
        // guarantee that the box style contains the properties.
        if (!className.IsEmpty())
        {
            // These will be output at the div level
            attr.GetTextBoxAttr().GetMaxSize().Reset();
            attr.GetTextBoxAttr().GetMinSize().Reset();
            attr.GetTextBoxAttr().GetPosition().Reset();
            attr.GetTextBoxAttr().GetBorder().Reset();
            attr.GetTextBoxAttr().GetOutline().Reset();
            attr.GetTextBoxAttr().GetMargins().Reset();
            attr.GetTextBoxAttr().GetPadding().Reset();
            attr.GetTextBoxAttr().SetFlags(0);
        }

        {
            wxStringOutputStream cssStream(& cssStyle);
            wxTextOutputStream cssTextStream(cssStream);
            wxRichTextHTMLOptimizations optimizations;

            // Images do NOT include padding in the size so size should be untouched.
            optimizations.m_widthIncludesPadding = false;

            WriteCSSBoxAttributes(optimizations, m_buffer ? m_buffer->GetStyleSheet() : NULL, cssTextStream, attr, wxEmptyString, 0, wxT(" "), true);
        }

        // Change as of 2012-03-16: no longer omit the style for Mobipocket.
        // Kindle Fire can handle the size as attributes and also as styles,
        // so may as well use styles to avoid EpubCheck errors when percentage
        // is used on width/height attributes.
        // Also, it means other useful attributes such as max width will be taken into
        // account on Fire.

        if (info.GetProperties().GetCount() > 0)
        {
            cssStyle << GetCSSExtraPropertiesInline(info.GetProperties());

            wxString additionalAttributes = WriteAdditionalAttributes(info.GetProperties());
            if (!additionalAttributes.IsEmpty())
                str << additionalAttributes << wxT(" ");
        }

        if (!cssStyle.IsEmpty())
            str << wxT("style=\"") << cssStyle << wxT("\" ");

        // 2013-11-05: The code below is stupid. We should not make up ids that could clash, and there's no mention of it
        // in config options. Don't make up ids; rely on them being specified in "id".
        // No, STET, but document better.
        if (!info.m_id.IsEmpty())
        {
            wxString imageId = info.m_id;
            MakeBookmarkValid(imageId);
            m_usedIds.Add(imageId);

            str << wxT("id=\"") << imageId << wxT("\" ");
        }
        else if (GetUseSpecifiedImageFilenames() && !imageName.IsEmpty())
        {
            wxString imageId = imageName;
            FileUtilities::StripExtension(imageId);
            wxString rootImageId = imageId;

            MakeBookmarkValid(imageId);
            MakeBookmarkValid(rootImageId);

            int c = 1;
            while (m_usedIds.Index(imageId) != wxNOT_FOUND)
            {
                imageId = rootImageId + wxString::Format(wxT("%d"), c);
                c ++;
            }

            m_usedIds.Add(imageId);

            str << wxT("id=\"") << imageId << wxT("\" ");
        }
    }

    if ((GetHTMLVersion() == 0) || (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && HasKF7Compatibility(wxT("image"))))
    {
        // Convert if not pixels
        int widthPixels = 0;
        bool widthDone = false;
        bool widthPercent = false;

        int heightPixels = 0;
        bool heightDone = false;
        bool heightPercent = false;

        if (attr.GetTextBoxAttr().GetWidth().IsValid())
        {
            if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                widthPixels = attr.GetTextBoxAttr().GetWidth().GetValue();
            else if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                if (GetUsePercentageDimensionForImages())
                {
                    str << wxString::Format(wxT("width=\"%d%%\" "), attr.GetTextBoxAttr().GetWidth().GetValue());
                    widthDone = true;
                    widthPercent = true;
                }
            }
            else
            {
                wxTextAttrDimensionConverter converter(GetPPI());
                widthPixels = converter.GetPixels(attr.GetTextBoxAttr().GetWidth().GetValue());
            }
        }

        if (attr.GetTextBoxAttr().GetHeight().IsValid())
        {
            if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                heightPixels = attr.GetTextBoxAttr().GetHeight().GetValue();
            else if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                if (GetUsePercentageDimensionForImages())
                {
                    str << wxString::Format(wxT("height=\"%d%%\" "), attr.GetTextBoxAttr().GetHeight().GetValue());
                    heightDone = true;
                    heightPercent = true;
                }
            }
            else
            {
                wxTextAttrDimensionConverter converter(GetPPI());
                heightPixels = converter.GetPixels(attr.GetTextBoxAttr().GetHeight().GetValue());
            }
        }

        if (GetHTMLVersion() == 0 && widthPixels == 0 && info.GetOriginalPixelSize().x > 0)
            widthPixels = info.GetOriginalPixelSize().x;
        
        if (GetHTMLVersion() == 0 && heightPixels == 0 && info.GetOriginalPixelSize().y > 0)
            heightPixels = info.GetOriginalPixelSize().y;

        if (widthPixels > 0 && !widthDone && !heightPercent)
            str << wxString::Format(wxT("width=\"%d\" "), widthPixels);

        if (heightPixels > 0 && !heightDone && !widthPercent)
            str << wxString::Format(wxT("height=\"%d\" "), heightPixels);
    }

    str << wxT("alt=\"") << info.m_altText << wxT("\" ");

    if (!info.m_title.IsEmpty())
        str << wxT("title=\"") << info.m_title << wxT("\" ");

    if (!className.IsEmpty() && !IsDTB())
        str << wxT("class=\"") << className << wxT("\" ");

    if (containerData.m_objectHasLink && GetHTMLVersion() <= 4 && !GetUseXHTML() && !(HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && !HasKF7Compatibility(wxT("image"))))
    {
        // Prevent e.g. IE from adding a border around an image
        str << wxT("border=\"0\" ");
    }

    return str;
}

bool wxRichTextHTMLAdvHandler::WriteImageAttributes(wxRichTextImage* image, wxTextOutputStream& str, wxString& imageName, wxRichTextImageInfo& info, wxRichTextHTMLContainerData& containerData)
{
    // Extract the properties
    wxRichTextImageInfo::PropertiesToInfo(image->GetProperties(), info, image);
    wxRichTextAttr attr = image->GetAttributes();

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
    if (wxRichTextSpecialObject::IsSpecialObject(attr.GetURL()))
    {
        wxRichTextSpecialObject obj(image);
        info.CopyFrom(obj);
        wxRichTextImageInfo::ConvertToStandardAttributes(info, attr);
    }
#endif
    
    wxString s;
    WriteImageAttributes(s, imageName, info, attr, containerData);
    str << s;
    return true;
}

bool wxRichTextHTMLAdvHandler::WriteImageAttributes(wxString& str, wxString& imageName, wxRichTextImageInfo& info, const wxRichTextAttr& attr, wxRichTextHTMLContainerData& containerData, const wxString& tag)
{
    info.m_name = MakeImageNameSafe(info.m_name);
    // There shouldn't be any HTML in the alt text, so make sure there are no breaks.
    wxString toReplace = wxRichTextLineBreakChar;
    info.m_altText.Replace(toReplace, wxT(" "));
    info.m_altText = ConvertTextToHTML(info.m_altText); // deals with quotation marks

    info.m_title.Replace(toReplace, wxT(" "));
    info.m_title = ConvertTextToHTML(info.m_title); // deals with quotation marks

    wxString s = GetImageAttributes(attr, imageName, info, containerData);

    str << wxT("<") << tag << wxT(" ") << s;

    return true;
}

#else

// Original code, where info is an output variable unlike the wxRTC2 version.

bool wxRichTextHTMLAdvHandler::WriteImageAttributes(wxRichTextImage* image, wxString& str, wxString& imageName, wxRichTextImageInfo& info, wxRichTextHTMLContainerData& containerData)
{
    wxString cssStyle, altText, className;
    int imageWidth = -1, imageHeight = -1;
    wxString imageAlignment;

    bool preserveOriginalFormat = false;
    wxString maxWidth, maxHeight;
    wxString widthStr;
    wxString heightStr;

#if wxRICHTEXT_HTML_HANDLER_HANDLE_SPECIAL_OBJECTS
    if (wxRichTextSpecialObject::IsSpecialObject(image))
    {
        wxRichTextSpecialObject obj(image);

        wxString alignment = obj.GetProperty(wxT("Alignment"));
        imageAlignment = alignment;
        altText = obj.GetProperty(wxT("Alt"));
        {
            wxString toReplace = wxRichTextLineBreakChar;
            altText.Replace(toReplace, wxT(" "));
        }
        ProcessText(NULL, altText);

        wxString leftPadding = obj.GetProperty(wxT("LeftPadding"));
        wxString rightPadding = obj.GetProperty(wxT("RightPadding"));
        wxString topPadding = obj.GetProperty(wxT("TopPadding"));
        wxString bottomPadding = obj.GetProperty(wxT("BottomPadding"));
        widthStr = obj.GetProperty(wxT("Width"));
        heightStr = obj.GetProperty(wxT("Height"));
        maxWidth = obj.GetProperty(wxT("MaxWidth"));
        maxHeight = obj.GetProperty(wxT("MaxHeight"));
        wxString imName = MakeImageNameSafe(obj.GetProperty(wxT("Name")));
        preserveOriginalFormat = (obj.GetProperty(wxT("PreserveOriginalFormat")) == wxT("true"));
        info.m_svg = obj.GetProperty(wxT("SVG"));
        info.m_id = obj.GetProperty(wxT("Id"));
        info.m_class = obj.GetProperty(wxT("Class"));
        className = info.m_class;

        if (GetImageFileTable())
        {
            // Select a new name if we already auto-generated this name
            GetImageFileTable()->ResolveClash(imName, imageName);
        }
        
        if (containerData.m_optimizedImage == image)
        {
            // iBooks optimization - size is 100%, parent div has the image size

            if (!widthStr.IsEmpty())
            {
                cssStyle << wxT("width:100%;");
            }
            // TODO: put 'else' here to only have one dimension or the other?
            if (!heightStr.IsEmpty())
            {
                cssStyle << wxT("height:100%;");
            }
        }
        else
        {
            if (!widthStr.IsEmpty())
            {
                cssStyle << wxT("width:") << widthStr << wxT("; ");
                imageWidth = ConvertToPixels(widthStr);
            }
            if (!heightStr.IsEmpty())
            {
                cssStyle << wxT("height:") << heightStr << wxT("; ");
                imageHeight = ConvertToPixels(heightStr);
            }
            
            if (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
            {
                if (!maxWidth.IsEmpty())
                    cssStyle << wxT("max-width:") << maxWidth << wxT("; ");
                if (!maxHeight.IsEmpty())
                    cssStyle << wxT("max-height:") << maxHeight << wxT("; ");
            }

            if (!alignment.IsEmpty() && alignment != wxT("none"))
                cssStyle << wxT("float:") << alignment << wxT("; ");
            if (!leftPadding.IsEmpty())
                cssStyle << wxT("padding-left:") << leftPadding << wxT("; ");
            if (!rightPadding.IsEmpty())
                cssStyle << wxT("padding-right:") << rightPadding << wxT("; ");
            if (!topPadding.IsEmpty())
                cssStyle << wxT("padding-top:") << topPadding << wxT("; ");
            if (!bottomPadding.IsEmpty())
                cssStyle << wxT("padding-bottom:") << bottomPadding << wxT("; ");
        }
    }
#endif

    if (HasFlags(wxRICHTEXT_HANDLER_XHTML))
    {
    // Now done in application
#if 0
        if (GetLimitImagesToViewerSize() && containerData.m_optimizedImage != image && !HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        {
            // Mobi doesn't like max-width, max-height
            if (maxWidth.IsEmpty())
                cssStyle << wxT("max-width:100%; ");
            if (maxHeight.IsEmpty())
                cssStyle << wxT("max-height:100%; ");
        }
#endif

        str << wxT("<img ");

        if (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && containerData.m_optimizedImage != image)
        {
            // Actually % doesn't seem to have any affect on Kindle KF7/iOS Kindle,
            // but no harm in it.
            if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
                str << wxString::Format(wxT("width=\"%s\" "), widthStr.c_str());
            else if (imageWidth > 0)
                str << wxString::Format(wxT("width=\"%d\" "), imageWidth);

            if (heightStr.Find(wxT("%")) != wxNOT_FOUND)
                str << wxString::Format(wxT("height=\"%s\" "), heightStr.c_str());
            else if (imageHeight > 0)
                str << wxString::Format(wxT("height=\"%d\" "), imageHeight);

            if (!imageAlignment.IsEmpty() && imageAlignment != wxT("none"))
                str << wxT("align=\"") << imageAlignment << wxT("\" ");
        }
        // Change as of 2012-03-16: no longer omit the style for Mobipocket.
        // Kindle Fire can handle the size as attributes and also as styles,
        // so may as well use styles to avoid EpubCheck errors when percentage
        // is used on width/height attributes.
        // Also, it means other useful attributes such as max width will be taken into
        // account on Fire.
#if 0 // def __WXDEBUG__
        // TESTING: see if width/height work without style on KF7
        // No, it still doesn't work on Kindle Previewer in eInk/Kindle mode.
#else
        if (!cssStyle.IsEmpty())
            str << wxT("style=\"") << cssStyle << wxT("\" ");
#endif
        str << wxT("alt=\"") << altText << wxT("\" ");

        // 2013-11-05: The code below is stupid. We should not make up ids that could clash, and there's no mention of it
        // in config options. Don't make up ids; rely on them being specified in "id".
        // No, STET, but document better.
#if 0
        if (!info.m_id.IsEmpty())
        {
            wxString imageId = info.m_id;
            MakeBookmarkValid(imageId);
            m_usedIds.Add(imageId);

            str << wxT("id=\"") << imageId << wxT("\" ");
        }
#else
        if (GetUseSpecifiedImageFilenames() && !imageName.IsEmpty())
        {
            wxString imageId = imageName;
            FileUtilities::StripExtension(imageId);
            wxString rootImageId = imageId;

            if (!info.m_id.IsEmpty())
                imageId = info.m_id;

            MakeBookmarkValid(imageId);
            MakeBookmarkValid(rootImageId);

            int c = 1;
            while (m_usedIds.Index(imageId) != wxNOT_FOUND)
            {
                imageId = rootImageId + wxString::Format(wxT("%d"), c);
                c ++;
            }

            m_usedIds.Add(imageId);

            str << wxT("id=\"") << imageId << wxT("\" ");
        }
#endif
    }
    else
    {
        str << wxT("<img ");
        str << wxT("alt=\"") << altText << wxT("\" ");
    }

    if (!className.IsEmpty() && !IsDTB())
        str << wxT("class=\"") << className << wxT("\" ");

    // Needed after attributes have been written
    info.m_preserveOriginalFormat = preserveOriginalFormat;
    
    return true;
}

bool wxRichTextHTMLAdvHandler::WriteImageAttributes(wxRichTextImage* image, wxTextOutputStream& str, wxString& imageName, wxRichTextImageInfo& info, wxRichTextHTMLContainerData& containerData)
{
    wxString s;
    if (WriteImageAttributes(image, s, imageName, info, containerData))
    {
        str << s;
        return true;
    }
    else
        return false;
}

#endif

int wxRichTextHTMLAdvHandler::ConvertToPixels(const wxString& valueStr)
{
    int value = 0;
    wxRichTextImageInfo::DimensionType dimType = wxRichTextImageInfo::ConvertStringToDimension(valueStr, value);
    if (dimType == wxRichTextImageInfo::Dimension_Percentage)
        return 0;
    else if (dimType == wxRichTextImageInfo::Dimension_TenthsMM)
        return CmToPx(double(value) / 100.0);
    else if (dimType == wxRichTextImageInfo::Dimension_Pixels)
        return value;
    else
        return 0;
}

// In this version, we'll try to keep compatibility with old-style properties,
// but we'll keep it separate for now so we don't break the old code.

// Refactored code
bool wxRichTextHTMLAdvHandler::WriteImage(wxRichTextImage* imageObj, wxTextOutputStream& str, wxRichTextHTMLContainerData& containerData)
{
    if (!Notify(wxString::Format(_("Processing image image%d"), sm_fileCounter)))
        return false;

    wxRichTextImageInfo info;
    wxImage image;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageInfo::PropertiesToInfo(imageObj->GetProperties(), info, imageObj);
#else
    // The info will be read during WriteImageAttributes
    image = imageObj->GetImage();
#endif
    wxRichTextAttr attr = imageObj->GetAttributes();
    wxString s;
    if (WriteImage(info, attr, imageObj->GetImageBlock(), image, s, imageObj /* not used in wxRTC2 */, containerData))
    {
        str << s;
        return true;
    }
    else
        return false;
}

// In wxRTC2, we assume we already have filled in the info/attr.
// In wxRTC1, we continue to make use of the image pointer, so it's not generic. This is
// because wxRTC1 is more dependent on the image object when loading info.
bool wxRichTextHTMLAdvHandler::WriteImage(wxRichTextImageInfo& info, wxRichTextAttr& attr, wxRichTextImageBlock& imageBlock, wxImage& image, wxString& str, wxRichTextImage* imageObj, wxRichTextHTMLContainerData& containerData)
{
    wxString imageName;

#ifdef wxHAVE_RICHTEXT2
    wxString s;
    WriteImageAttributes(s, imageName, info, attr, containerData);
    str << s;
#else
    WriteImageAttributes(imageObj, str, imageName, info, containerData);
#endif

    str << wxT("src=\"");

    if (m_useSVGAlternatives && !info.m_svg.IsEmpty())
    {
        str << info.m_svg;
        str << wxT("\"/>");

        return true;
    }

#if !defined(wxHAVE_RICHTEXT2)
    if (image.IsOk() && !imageBlock.GetData())
    {
        if (imageBlock.GetImageType() == wxBITMAP_TYPE_ANY || imageBlock.GetImageType() == -1)
            imageBlock.SetImageType(wxBITMAP_TYPE_PNG);

        imageBlock.MakeImageBlock(image, imageBlock.GetImageType());
    }
#endif

    wxString ext(imageBlock.GetExtension());
    int bitmapType = imageBlock.GetImageType();

    bool convertToJPEG = (!info.m_preserveOriginalFormat && HasFlags(wxRICHTEXT_HANDLER_CONVERT_IMAGES_TO_JPEG) &&
        (m_recompressJPEGImages || (bitmapType != wxBITMAP_TYPE_JPEG)));
    if (convertToJPEG && m_preserveGIFImages && (bitmapType == wxBITMAP_TYPE_GIF))
        convertToJPEG = false;

    bool convertToPNG = false;
    if (bitmapType == wxBITMAP_TYPE_GIF && GetConvertGIFImagesToPNG() && !info.m_preserveOriginalFormat)
    {
        convertToJPEG = false;
        convertToPNG = true;
    }

    // Need to convert TIFFs since they are not web/ebook-compatible
    if (bitmapType == wxBITMAP_TYPE_TIF && !convertToJPEG && !convertToPNG && !info.m_preserveOriginalFormat)
        convertToPNG = true;

    bool resizeImage = false;
    wxImage imageToUse;

    if (((GetMaxImageWidth() > 0) || (GetMaxImageHeight() > 0)) && (convertToJPEG || convertToPNG || bitmapType != wxBITMAP_TYPE_GIF))
    {
#if defined(wxHAVE_RICHTEXT2)
        wxImage im;
        imageBlock.Load(im);
#else
        if (!image.IsOk())
            imageBlock.Load(image);
        const wxImage& im = image;
#endif

        if (im.IsOk())
        {
            int newWidth = im.GetWidth();
            int newHeight = im.GetHeight();

            if (GetMaxImageWidthPercentage() && GetMaxImageWidth() > 0)
            {
                double scale = double(GetMaxImageWidth()) / 100.0;
                int width = int((scale * im.GetWidth()));
                int height = int((scale * im.GetHeight()));

                // Actually I have a slight preference for the original scaling.
                // wxImageScaler produces slightly less readable scaled text.
#if 0
                wxImageScaler scaler(& im);
                imageToUse = scaler.ResampleBilinear(width, height);
#else
                // It helps to first enlarge the image before scaling
                if ((width < im.GetWidth()) &&
                    (GetMaxImageWidthForOptimization() > 0 && im.GetWidth() <= GetMaxImageWidthForOptimization()))
                {
                    imageToUse = im.Scale(im.GetWidth()*2, im.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                    imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                }
                else
                    imageToUse = im.Scale(width, height, wxIMAGE_QUALITY_HIGH);
#endif

                resizeImage = true;
            }
            else if (!GetMaxImageWidthPercentage() && ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), newWidth, newHeight))
            {
                int width = newWidth;
                int height = newHeight;

#if 0
                wxImageScaler scaler(& im);
                imageToUse = scaler.ResampleBilinear(width, height);
#else
                
                // Bizarrely, we get a much better result if we first double the image size.
                // Check wxWidgets 2.9.2+ for possible improvements to image scaling.
                
                // It helps to first enlarge the image before scaling
                if ((width < im.GetWidth()) &&
                    (GetMaxImageWidthForOptimization() > 0 && im.GetWidth() <= GetMaxImageWidthForOptimization()))
                {
                    imageToUse = im.Scale(im.GetWidth()*2, im.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                    imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                }
                else
                    imageToUse = im.Scale(width, height, wxIMAGE_QUALITY_HIGH);
#endif

                resizeImage = true;
            }
        }
    }

#if wxUSE_FILESYSTEM
    if (HasFlags(wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_MEMORY))
    {
#if defined(wxHAVE_RICHTEXT2)
        wxImage actualImage;
#else
        if (!image.IsOk() && imageBlock.GetData())
            imageBlock.Load(image);
        if (image.IsOk() && !imageBlock.GetData())
        {
            if (imageBlock.GetImageType() == wxBITMAP_TYPE_ANY || imageBlock.GetImageType() == -1)
                imageBlock.SetImageType(wxBITMAP_TYPE_PNG);

            imageBlock.MakeImageBlock(image, imageBlock.GetImageType());
        }
        const wxImage& actualImage = image;
#endif
        const wxImage *im = NULL;
        if (imageToUse.IsOk())
            im = & imageToUse;
        else
        {
            if (!actualImage.IsOk())
                imageBlock.Load(actualImage);
            im = & actualImage;
        }

        if (im->IsOk())
        {
            wxString tempFilename(wxString::Format(wxT("image%d.%s"), sm_fileCounter, (const wxChar*) ext));
            wxMemoryFSHandler::AddFile(tempFilename, * im, imageBlock.GetImageType());

            m_imageLocations.Add(tempFilename);

            str << wxT("memory:") << tempFilename;
        }
        else
            str << wxT("memory:?");

        sm_fileCounter ++;
    }
    else if (HasFlags(wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_FILES))
    {
        bool usePreviousImageFile = (!imageName.IsEmpty() && GetImageFileTable() != NULL && GetImageFileTable()->Index(GetRootImageName(imageName)) != -1);

#if defined(wxHAVE_RICHTEXT2)
        wxImage actualImage;
#else
        if (image.IsOk() && !imageBlock.GetData())
        {
            if (imageBlock.GetImageType() == wxBITMAP_TYPE_ANY || imageBlock.GetImageType() == -1)
                imageBlock.SetImageType(wxBITMAP_TYPE_PNG);

            imageBlock.MakeImageBlock(image, imageBlock.GetImageType());
        }
        wxImage& actualImage = image;
#endif

        wxImage *im = NULL;
        if (imageToUse.IsOk())
            im = & imageToUse;
        else
        {
            im = & actualImage;
        }

        if (im && convertToJPEG && HasFlags(wxRICHTEXT_HANDLER_SUPPRESS_TRANSPARENT_IMAGE_CONVERSION))
        {
            if (!im->IsOk() && imageBlock.GetData())
                imageBlock.Load(*im);

            if (im->IsOk() && (im->HasMask() || im->HasAlpha()))
                convertToJPEG = false;
        }

        if (imageBlock.GetData())
        {
            wxString tempDir(GetTempDir());
            if (tempDir.IsEmpty())
                tempDir = wxFileName::GetTempDir();

            wxString tempFilename;
            wxString ext(imageBlock.GetExtension().Lower());
            int imageFormat = imageBlock.GetImageType();

            if ((convertToJPEG || convertToPNG || resizeImage || (GetFlattenImages() && (imageFormat == wxBITMAP_TYPE_PNG || imageFormat == wxBITMAP_TYPE_TIF))) &&
                !(imageFormat == wxBITMAP_TYPE_GIF && !convertToJPEG && !convertToPNG)) // Can't save in GIF format
            {
                if (convertToJPEG)
                {
                    ext = wxT("jpg");
                    imageFormat = wxBITMAP_TYPE_JPEG;
                }
                else if (convertToPNG)
                {
                    ext = wxT("png");
                    imageFormat = wxBITMAP_TYPE_PNG;
                }

                if (usePreviousImageFile)
                    tempFilename = GetImageFileTable()->GetImageFilename(GetImageFileTable()->Index(GetRootImageName(imageName)));

                // If it was a different extension, can't reuse the name.
                if (FileUtilities::GetExtension(tempFilename).Lower() != ext)
                {
                    usePreviousImageFile = false;
                    tempFilename = wxEmptyString;
                }

                if (!usePreviousImageFile)
                {
                    if (!imageName.IsEmpty() && GetUseSpecifiedImageFilenames())
                    {
                        wxString f(GetRootImageName(imageName));
                        FileUtilities::StripExtension(f);
                        tempFilename = wxString::Format(wxT("%s/%s.%s"), tempDir.c_str(), f.c_str(), ext.c_str());
                        
                        if (GetImageFileTable())
                            GetImageFileTable()->AddImage(GetRootImageName(imageName), tempFilename, false);
                    }
                    else
                    {
                        // Make sure we don't clash with explicit names
                        wxString f;
                        while (true)
                        {
                            f = wxString::Format(wxT("image%d.%s"), sm_fileCounter, ext.c_str());
                            if (GetImageFileTable() && GetImageFileTable()->Index(f) != -1)
                            {
                                sm_fileCounter ++;
                            }
                            else
                                break;
                        }
                        tempFilename = wxString::Format(wxT("%s/%s"), tempDir.c_str(), f.c_str());
                        if (GetImageFileTable())
                            GetImageFileTable()->AddImage(f, tempFilename, true /* auto-generated */);
                    }

                    // If we re-enable this, don't forget to do normalization when comparing filenames
                    // (since normalization may change the file).
#if 0
                    wxFileName fname(tempFilename);
                    fname.Normalize(wxPATH_NORM_ALL);
                    tempFilename = fname.GetFullPath();
#endif
                    wxString f = wxFileNameFromPath(tempFilename);
                    info.m_name = f;
                    if (!Notify(wxString::Format(_("Converting image %s"), f.c_str())))
                        return false;

                    if (!im->IsOk() && imageBlock.GetData())
                        imageBlock.Load(* im);
                    
                    if (im->IsOk())
                    {
#if 0
                        if (!Notify(_("Writing ") + f))
                            return false;
#endif
                        
                        // Need a new image to set an option (may be const)
                        wxImage newImage = (*im);
                        if (newImage.IsOk())
                        {
                            newImage.SetOption(wxT("quality"), GetImageQuality());

                            if (convertToPNG)
                                // We'll be converting from an 8-bit GIF
                                newImage.SetOption(wxIMAGE_OPTION_PNG_BITDEPTH, 8);
                            else
                                newImage.SetOption(wxIMAGE_OPTION_PNG_BITDEPTH, 16);
                            
                            if ((newImage.HasAlpha() || newImage.HasMask()) && GetFlattenImages())
                            {
                                wxBitmap bitmap(newImage);
                                wxBitmap destBitmap(newImage.GetWidth(), newImage.GetHeight());
                                if (destBitmap.IsOk())
                                {
                                    wxColour backgroundColour(*wxWHITE);

                                    if (GetFlattenImagesMode().Lower() == wxT("white"))
                                        backgroundColour = *wxWHITE;
                                    else if (GetFlattenImagesMode().Lower() == wxT("black"))
                                        backgroundColour = *wxBLACK;
                                    else if (GetFlattenImagesMode().Lower() == wxT("parent") && imageObj)
                                        backgroundColour = RichTextUtilities::GetEffectiveBackgroundColour(imageObj);
                                    else if (!GetFlattenImagesMode().IsEmpty() && GetFlattenImagesMode()[0] == wxT('#'))
                                        backgroundColour.Set(GetFlattenImagesMode());

                                    {
                                        wxMemoryDC dc;
                                        dc.SelectObject(destBitmap);
                                        dc.SetBackground(wxBrush(backgroundColour));
                                        dc.SetTextBackground(backgroundColour);
                                        dc.Clear();
                                        dc.DrawBitmap(bitmap, 0, 0, true);
                                        dc.SelectObject(wxNullBitmap);
                                    }
                                    
                                    newImage = destBitmap.ConvertToImage();
                                }
                                newImage.SaveFile(tempFilename, (wxBitmapType) imageFormat);
                            }
                            else if (!convertToJPEG && !convertToPNG && !resizeImage)
                            {
                                imageBlock.Write(tempFilename);
                            }
                            else
                            {
                                newImage.SaveFile(tempFilename, (wxBitmapType) imageFormat);
                            }
                        }
                    }
                }
            }
            else
            {
                if (usePreviousImageFile)
                    tempFilename = GetImageFileTable()->GetImageFilename(GetImageFileTable()->Index(GetRootImageName(imageName)));
                else
                {
                    if (!imageName.IsEmpty() && GetUseSpecifiedImageFilenames())
                    {
                        wxString f(GetRootImageName(imageName));
                        FileUtilities::StripExtension(f);
                        f = FileUtilities::MakeValidFilename(f);
                        tempFilename = wxString::Format(wxT("%s/%s.%s"), tempDir.c_str(), f.c_str(), ext.c_str());

                        if (GetImageFileTable())
                            GetImageFileTable()->AddImage(GetRootImageName(imageName), tempFilename, false);
                    }
                    else
                    {
                        // Make sure we don't clash with explicit names
                        wxString f;
                        while (true)
                        {
                            f = wxString::Format(wxT("image%d.%s"), sm_fileCounter, ext.c_str());
                            if (GetImageFileTable() && GetImageFileTable()->Index(f) != -1)
                            {
                                sm_fileCounter ++;
                            }
                            else
                                break;
                        }
                        tempFilename = wxString::Format(wxT("%s/%s"), tempDir.c_str(), f.c_str());
                        if (GetImageFileTable())
                            GetImageFileTable()->AddImage(f, tempFilename, true /* auto-generated */);
                    }
#if 0                    
                    wxString f = wxFileNameFromPath(tempFilename);
                    if (!Notify(_("Writing ") + f))
                        return false;
#endif
                    
                    imageBlock.Write(tempFilename);
                }
            }

            if (!tempFilename.IsEmpty() && !usePreviousImageFile)
                m_imageLocations.Add(tempFilename);

            // Hack - if no temp dir specified, must use full path since we don't know where the temp
            // dir is. Otherwise, assume is local to HTML file.

            // TODO: must have a flag specifying USE FULL LOCAL PATH
            if (GetTempDir().IsEmpty() || GetKeepLocalImageFilenames())
            {
                wxString p;
                // Clipboard copying seems to need original filename, not with converted characters
                if (GetKeepLocalImageFilenames())
                {
                    p = wxString(wxT("file:///")) + tempFilename;
                    p.Replace(wxT("\\"), wxT("/"));
                }
                else
                    p = wxFileSystem::FileNameToURL(tempFilename);

                // Needed for correct URLs in browsers
                if (p.Find(wxT("file:///")) == wxNOT_FOUND)
                    p.Replace(wxT("file:/"), wxT("file:///"));

#if 0
                // Plain old wxHTML - convert back to file name it understands
                if (!HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
                {
                    p.Replace(wxT("%25"), wxT("%"));
                    p.Replace(wxT("%23"), wxT("#"));
                    p.Replace(wxT("%3A"), wxT(":"));
                }
#endif

                str << p;
            }
            else
                str << wxFileNameFromPath(tempFilename);
        }
        else
            str << wxT("file:?");

        if (!usePreviousImageFile)
            sm_fileCounter ++;
    }
    else // if (HasFlags(wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_BASE64)) // this is implied
#endif
    {
        wxRichTextImageBlock* imageBlock2 = & imageBlock;
        wxRichTextImageBlock tempImageBlock;
        int imageFormat = imageBlock.GetImageType();

        if (convertToJPEG || convertToPNG || resizeImage)
        {
            const wxImage *im = NULL;
#if defined(wxHAVE_RICHTEXT2)
            wxImage actualImage;
#else
            const wxImage& actualImage = image;
#endif
            if (imageToUse.IsOk())
                im = & imageToUse;
            else
            {
                if (!actualImage.IsOk())
                    imageBlock.Load(actualImage);
                im = & actualImage;
            }

            if (convertToJPEG)
            {
                ext = wxT("jpg");
                imageFormat = wxBITMAP_TYPE_JPEG;
            }
            else if (convertToPNG)
            {
                ext = wxT("png");
                imageFormat = wxBITMAP_TYPE_PNG;
            }

            if (im->IsOk())
            {
                wxImage tempImage = (*im);

                // Convert to PNG due to saving problem with TIFFs
                if (imageFormat == wxBITMAP_TYPE_TIF)
                {
                    imageFormat = wxBITMAP_TYPE_PNG;
                    ext = wxT("png");
                }

                if (convertToPNG)
                    // We'll be converting from an 8-bit GIF
                    tempImage.SetOption(wxIMAGE_OPTION_PNG_BITDEPTH, 8);

                if (tempImageBlock.MakeImageBlock(tempImage, (wxBitmapType) imageFormat, GetImageQuality()))
                    imageBlock2 = & tempImageBlock;
            }
        }

        str << wxT("data:");
        str << GetMimeType(imageFormat);
        str << wxT(";base64,");

        wxChar* data = b64enc( imageBlock2->GetData(), imageBlock2->GetDataSize() );
        str << data;

        delete[] data;
    }

    str << wxT("\"/>");

    return true;
}

// Make a name we can use for comparison or making a filename
// that strips out text after a # (hash) character used for allow
// image names to be sort-off the same.
wxString wxRichTextHTMLAdvHandler::GetRootImageName(const wxString& imageName)
{
    // Actually, we're now stripping off the suffix on ODT import.
#if 0
    if (imageName.Find(wxT("#")) != wxNOT_FOUND)
        return imageName.BeforeFirst(wxT('#'));
    else
#endif
        return imageName;
}

#ifdef wxHAVE_RICHTEXT2
// Write an SVG image or MathML file from its source
bool wxRichTextHTMLAdvHandler::WriteVectorImage(wxRichTextImageInfo& info, const wxRichTextAttr& attr, const wxString& imageSource,
            const wxString& ext, wxString& str, wxRichTextHTMLContainerData& containerData, const wxString& tag, bool provideURL)
{
    wxString imageName;

    wxString s;
    WriteImageAttributes(s, imageName, info, attr, containerData, tag);
    str << s;

    if (tag == wxT("object"))
        str << wxT("data=\"");
    else
        str << wxT("src=\"");

    if (provideURL)
        str << imageSource;
    else
    {
        if (HasFlags(wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_FILES))
        {
            bool usePreviousImageFile = (!imageName.IsEmpty() && GetImageFileTable() != NULL && GetImageFileTable()->Index(GetRootImageName(imageName)) != -1);

            wxString tempDir(GetTempDir());
            if (tempDir.IsEmpty())
                tempDir = wxFileName::GetTempDir();

            wxString tempFilename;

            if (usePreviousImageFile)
                tempFilename = GetImageFileTable()->GetImageFilename(GetImageFileTable()->Index(GetRootImageName(imageName)));
            else
            {
                if (!imageName.IsEmpty() && GetUseSpecifiedImageFilenames())
                {
                    wxString f(imageName);
                    FileUtilities::StripExtension(f);
                    f = FileUtilities::MakeValidFilename(GetRootImageName(f));
                    tempFilename = wxString::Format(wxT("%s/%s.%s"), tempDir.c_str(), f.c_str(), ext.c_str());

                    if (GetImageFileTable())
                        GetImageFileTable()->AddImage(GetRootImageName(imageName), tempFilename, false);
                }
                else
                {
                    // Make sure we don't clash with explicit names
                    wxString f;
                    while (true)
                    {
                        f = wxString::Format(wxT("image%d.%s"), sm_fileCounter, ext.c_str());
                        if (GetImageFileTable() && GetImageFileTable()->Index(f) != -1)
                        {
                            sm_fileCounter ++;
                        }
                        else
                            break;
                    }
                    tempFilename = wxString::Format(wxT("%s/%s"), tempDir.c_str(), f.c_str());
                    if (GetImageFileTable())
                        GetImageFileTable()->AddImage(f, tempFilename, true /* auto-generated */);
                }
                FileUtilities::WriteText(tempFilename, imageSource);
            }

            if (!tempFilename.IsEmpty() && !usePreviousImageFile)
                m_imageLocations.Add(tempFilename);

            // Hack - if no temp dir specified, must use full path since we don't know where the temp
            // dir is. Otherwise, assume is local to HTML file.

            // TODO: must have a flag specifying USE FULL LOCAL PATH
            if (GetTempDir().IsEmpty())
            {
                wxString p = wxFileSystem::FileNameToURL(tempFilename);

                //if (HasFlags(wxRICHTEXT_HANDLER_USE_CSS))
                {
                    // Needed for correct URLs in browsers
                    if (p.Find(wxT("file:///")) == wxNOT_FOUND)
                        p.Replace(wxT("file:/"), wxT("file:///"));
                }

                str << p;
            }
            else
                str << wxFileNameFromPath(tempFilename);

            if (!usePreviousImageFile)
                sm_fileCounter ++;
        }
        else // if (HasFlags(wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_BASE64)) // this is implied
        {
            str << wxT("data:");
            str << GetMimeType(ext);
            str << wxT(";base64,");

            const wxCharBuffer& buffer = imageSource.mb_str(wxConvUTF8);
            int len = strlen(buffer.data());

            wxChar* data = b64enc( (unsigned char*) buffer.data(), len );
            str << data;

            delete[] data;
        }
    }

    str << wxT("\"");
    if (tag == wxT("img"))
        str << wxT("/");
    str << wxT(">");

    return true;
}
#endif

int wxRichTextHTMLAdvHandler::PtToSize(int size)
{
    int i;
    int len = m_fontSizeMapping.GetCount();
    for (i = 0; i < len; i++)
        if (size <= m_fontSizeMapping[i])
            return i+1;
    return 7;
}

int wxRichTextHTMLAdvHandler::SizeToPt(int sz)
{
    if (sz >= 0 && sz < 7)
        return m_fontSizeMapping[sz];
    else
        return 12;
}

// Converts from pt to em (relative to default size, lets say 12pt)
double wxRichTextHTMLAdvHandler::PtToEm(double size)
{
    double em = size / GetEmPointScaleFactor();
    return em;
}

// Converts from em to pt
long wxRichTextHTMLAdvHandler::EmToPt(double em)
{
    long pt = long(em * GetEmPointScaleFactor() + 0.5) ;
    return pt;
}

// Converts from em to mm
double wxRichTextHTMLAdvHandler::EmToMM(double em)
{
    // Roughly 5 mm to an em
    double mm = em / GetEmMMScaleFactor();
    return mm;
}

// Converts from cm to em (relative to default size, lets say 12pt)
double wxRichTextHTMLAdvHandler::MmToEm(double valueMM)
{
    return valueMM*GetEmMMScaleFactor();
}

// Converts from px to em (relative to default size, lets say 12pt)
double wxRichTextHTMLAdvHandler::PxToEm(int value)
{
    double mm = PxToCm(value) * 10.0;
    return MmToEm(mm);
}

// Converts from px to pt
long wxRichTextHTMLAdvHandler::PtToPx(double size)
{
    int ppi = GetPPI();

    // ppi pixels in 1 inch
    // pt is 1/72 inch
    // ppi pixels in 72 pts
    // 1 pixel = 72pt / ppi

    // Say PPI is 100
    // then 100 pixels = 72 pt
    // 100/72 = 1 pt
    // => pixels = pts*(100/72)
    // PX = PTS*(PPI/72);
    // PTS = PX * (72/PPI)

    return (int)((size * (double(ppi)/72.0)) + 0.5);
}

// Converts from pt to px
long wxRichTextHTMLAdvHandler::PxToPt(long size)
{
    int ppi = GetPPI();
    return (int)((double(size) * (72.0/double(ppi))) + 0.5);
}

// Converts from pt to cm
double wxRichTextHTMLAdvHandler::PtToCm(double size)
{
    // 1 pt = 1/72 of an inch
    return size * 2.54 / 72.0;
}

// Converts from px to cm
double wxRichTextHTMLAdvHandler::PxToCm(long size)
{
    int ppi = GetPPI();
    // First, calculate PxToInch; then convert to cm.
    return (double(size) / double(ppi)) * 2.54;
}

// Converts from cm to px
long wxRichTextHTMLAdvHandler::CmToPx(double size)
{
    int ppi = GetPPI();
    return (long) (((size * double(ppi)) / 2.54) + 0.5);
}

// Converts from cm to pt
long wxRichTextHTMLAdvHandler::CmToPt(double size)
{
    return (int) (((size * 72.0) / 2.54) + 0.5);
}

// Gets the PPI
int wxRichTextHTMLAdvHandler::GetPPI()
{
    if (m_customPPI != -1)
        return m_customPPI;

    if (m_ppi == 0)
    {
        wxScreenDC dc;
        m_ppi = dc.GetPPI().y;
    }
    return m_ppi;
}

// Splits number from units and returns a dimension in mm
double wxRichTextHTMLAdvHandler::ParseDimension(const wxString& dim)
{
    wxString number;

    // Not sure what this should be
    double pixelsToMM = 0.1;
    //double ptToMM = 0.2;
    double ptToMM = 0.352783462;
    double mm = 0.0;
    int pos;
    if ((pos = dim.Find(wxT("mm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = DataUtilities::LocaleIndependentStringToDouble(number);
    }
    else if ((pos = dim.Find(wxT("cm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 10.0 * DataUtilities::LocaleIndependentStringToDouble(number);
    }
    else if ((pos = dim.Find(wxT("in"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 25.4 * DataUtilities::LocaleIndependentStringToDouble(number);
    }
    else if ((pos = dim.Find(wxT("em"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = EmToMM(DataUtilities::LocaleIndependentStringToDouble(number));
    }
    else if ((pos = dim.Find(wxT("%"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = EmToMM(DataUtilities::LocaleIndependentStringToDouble(number)) / 100.0;
    }
    else if ((pos = dim.Find(wxT("pt"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = ptToMM * DataUtilities::LocaleIndependentStringToDouble(number);
    }
    else if ((pos = dim.Find(wxT("px"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = pixelsToMM * DataUtilities::LocaleIndependentStringToDouble(number);
    }
    else
    {
        // Assume pixels
        number = dim.Left(pos);
        mm = pixelsToMM * DataUtilities::LocaleIndependentStringToDouble(number);
    }

    return mm;
}

#ifdef wxHAVE_RICHTEXT2
// Splits number from units and returns a dimension in suitable units
wxTextAttrDimension wxRichTextHTMLAdvHandler::ParseRichTextDimension(const wxString& dim, bool allowPoints)
{
    wxTextAttrDimension textDim;
    wxString number;

    if (dim == wxT("initial") || dim == wxT("auto") || dim == wxT("inherit"))
        return textDim;

    // Not sure what this should be
    //double pixelsToMM = 0.1;
    //double ptToMM = 0.2;
    //double ptToMM = 0.352783462;
    double mm = 0.0;
    int pos;
    if ((pos = dim.Find(wxT("mm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("cm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 10.0 * DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("in"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 25.4 * DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("em"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = EmToMM(DataUtilities::LocaleIndependentStringToDouble(number));
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("%"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PERCENTAGE);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("pt"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        double num = DataUtilities::LocaleIndependentStringToDouble(number);
        if (allowPoints)
        {
            int numInt = (int) ((num*100.0) + 0.5);
            textDim.SetValue(numInt, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            return textDim;
        }
        else
        {
            // 1 pt = 1/72 of an inch
            double tenthsMM = (int) (num * 254.0 / 72.0);
            textDim.SetValue(tenthsMM, wxTEXT_ATTR_UNITS_TENTHS_MM);
            return textDim;
        }
    }
    else if ((pos = dim.Find(wxT("px"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PIXELS);
        return textDim;
    }
    else
    {
        // Assume pixels
        number = dim;

        wxString units;
        size_t i;
        for (i = 0; i < number.Length(); i++)
        {
            if (wxIsalpha(number[i]))
            {
                units = number.Mid(i);
                units.Trim(true); units.Trim(false);
                break;
            }
        }

        if (!units.IsEmpty())
        {
            Log(wxString::Format(_("Sorry, did not recognize units %s. Assuming pixels."), units.c_str()));
        }

        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PIXELS);
        return textDim;
    }

    return textDim;
}
#endif

// Splits value from units without trying to recognise the units
bool wxRichTextHTMLAdvHandler::SplitValueUnits(const wxString& dim1, wxString& value, wxString& units)
{
    wxString dim(dim1);
    if (dim.IsEmpty() || dim == wxT("auto") || dim == wxT("inherit"))
    {
        value = dim;
        units = wxEmptyString;
        return false;
    }

    dim.Trim(true); dim.Trim(false);

    int i = 0;
    while (i < (int) dim.Length())
    {
        wxChar ch = dim[i];
        if (wxIsdigit(ch) || ch == wxT('.'))
        {
            value += ch;
            i ++;
        }
        else
            break;
    }
    if (i < (int) dim.Length())
        units = dim.Mid(i);
    value.Trim(true);
    value.Trim(false);
    units.Trim(true);
    units.Trim(false);

    return true;
}

wxString wxRichTextHTMLAdvHandler::SymbolicIndent(long indent)
{
    wxString in;
    for(;indent > 0; indent -= 20)
        in.Append( wxT("&nbsp;") );
    return in;
}

const wxChar* wxRichTextHTMLAdvHandler::GetMimeType(int imageType)
{
    switch(imageType)
    {
    case wxBITMAP_TYPE_BMP:
        return wxT("image/bmp");
    case wxBITMAP_TYPE_TIF:
        return wxT("image/tiff");
    case wxBITMAP_TYPE_GIF:
        return wxT("image/gif");
    case wxBITMAP_TYPE_PNG:
        return wxT("image/png");
    case wxBITMAP_TYPE_JPEG:
        return wxT("image/jpeg");
    default:
        return wxT("image/unknown");
    }
}

const wxChar* wxRichTextHTMLAdvHandler::GetMimeType(const wxString& ext)
{
    if (ext == wxT("svg"))
        return wxT("image/svg+xml");
    else if (ext == wxT("mathml"))
        return wxT("application/mathml+xml"); // TODO: this is a guess, what is it?? Also add to epub_utils.cpp and mimetypedb.cpp
    else
        return GetMimeType(wxImageBlock::DetermineImageType(wxString(wxT("dummy.")) + ext));
}

// exim-style base64 encoder
wxChar* wxRichTextHTMLAdvHandler::b64enc( unsigned char* input, size_t in_len )
{
    // elements of enc64 array must be 8 bit values
    // otherwise encoder will fail
    // hmmm.. Does wxT macro define a char as 16 bit value
    // when compiling with UNICODE option?
    static const wxChar enc64[] = wxT("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/");
    wxChar* output = new wxChar[4*((in_len+2)/3)+1];
    wxChar* p = output;

    while( in_len-- > 0 )
    {
        wxChar a, b;

        a = *input++;

        *p++ = enc64[ (a >> 2) & 0x3f ];

        if( in_len-- == 0 )
        {
            *p++ = enc64[ (a << 4 ) & 0x30 ];
            *p++ = '=';
            *p++ = '=';
            break;
        }

        b = *input++;

        *p++ = enc64[(( a << 4 ) | ((b >> 4) &0xf )) & 0x3f];

        if( in_len-- == 0 )
        {
            *p++ = enc64[ (b << 2) & 0x3f ];
            *p++ = '=';
            break;
        }

        a = *input++;

        *p++ = enc64[ ((( b << 2 ) & 0x3f ) | ((a >> 6)& 0x3)) & 0x3f ];

        *p++ = enc64[ a & 0x3f ];
    }
    *p = 0;

    return output;
}
#endif
// wxUSE_STREAMS

/// Delete the in-memory or temporary files generated by the last operation
bool wxRichTextHTMLAdvHandler::DeleteTemporaryImages()
{
    return DeleteTemporaryImages(GetFlags(), m_imageLocations);
}

/// Delete the in-memory or temporary files generated by the last operation
bool wxRichTextHTMLAdvHandler::DeleteTemporaryImages(int flags, const wxArrayString& imageLocations)
{
    size_t i;
    for (i = 0; i < imageLocations.GetCount(); i++)
    {
        wxString location = imageLocations[i];

        if (flags & wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_MEMORY)
        {
#if wxUSE_FILESYSTEM
            wxMemoryFSHandler::RemoveFile(location);
#endif
        }
        else if (flags & wxRICHTEXT_HANDLER_SAVE_IMAGES_TO_FILES)
        {
            if (wxFileExists(location))
                wxRemoveFile(location);
        }
    }

    return true;
}

// Match actual font name against array of font names with wildcards
bool wxRichTextHTMLAdvHandler::MatchesFont(const wxString& fontName, const wxArrayString& fonts)
{
    size_t i;
    for (i = 0; i < fonts.GetCount(); i++)
    {
        if (fontName.Matches(fonts[i]))
            return true;
    }
    return false;
}

/// Attempt to find the CSS generic name for the face name
wxString wxRichTextHTMLAdvHandler::GetGenericFont(const wxString& name)
{
    wxString genericFamily;
    int genericFontFamily = wxFONTFAMILY_DEFAULT;
    wxFont font;
#if 0
    font = wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, name);
#else
    if (font.SetFaceName(name))
#endif
        genericFontFamily = font.GetFamily();

    if (genericFontFamily == wxFONTFAMILY_DEFAULT)
    {
        // Try to guess a generic font family
        if (MatchesFont(name, m_serifFonts))
            genericFontFamily = wxFONTFAMILY_ROMAN;
        else if (MatchesFont(name, m_sansSerifFonts))
            genericFontFamily = wxFONTFAMILY_SWISS;
        else if (MatchesFont(name, m_decorativeFonts))
            genericFontFamily = wxFONTFAMILY_DECORATIVE;
        else if (MatchesFont(name, m_monospaceFonts))
            genericFontFamily = wxFONTFAMILY_TELETYPE;
        else if (MatchesFont(name, m_cursiveFonts))
            genericFontFamily = wxFONTFAMILY_SCRIPT;

        // Fallbacks
        if (genericFontFamily == wxFONTFAMILY_DEFAULT)
        {
            if (name.Find(wxT("Roman")) != wxNOT_FOUND
                || name.Find(wxT("Times")) != wxNOT_FOUND
                || name.Find(wxT("Caecilia")) != wxNOT_FOUND // Kindle
                || name.Find(wxT("Baskerville")) != wxNOT_FOUND // Kindle
                || name.Find(wxT("Palatino")) != wxNOT_FOUND // Kindle
                || name.Find(wxT("Georgia")) != wxNOT_FOUND // Kindle
                || name.Find(wxT("Lucida")) != wxNOT_FOUND // Kindle
                )
            {
                genericFontFamily = wxFONTFAMILY_ROMAN;
            }
            else if (name.Find(wxT("Arial")) != wxNOT_FOUND
                || name.Find(wxT("Swiss")) != wxNOT_FOUND
                || name.Find(wxT("Helvetica")) != wxNOT_FOUND
                || name.Find(wxT("Trebuchet")) != wxNOT_FOUND // Kindle
                || name.Find(wxT("Verdana")) != wxNOT_FOUND // Kindle
                )
            {
                genericFontFamily = wxFONTFAMILY_SWISS;
            }
            else if (name.Find(wxT("Courier")) != wxNOT_FOUND
                || name.Find(wxT("Teletype")) != wxNOT_FOUND
                || name.Find(wxT("Typewriter")) != wxNOT_FOUND)
            {
                genericFontFamily = wxFONTFAMILY_TELETYPE;
            }
            else if (name.Find(wxT("Script")) != wxNOT_FOUND)
            {
                genericFontFamily = wxFONTFAMILY_DECORATIVE;
            }
        }
    }

    if (genericFontFamily == wxFONTFAMILY_SWISS)
        genericFamily << wxT("sans-serif");
    else if (genericFontFamily == wxFONTFAMILY_ROMAN)
        genericFamily << wxT("serif");
    else if (genericFontFamily == wxFONTFAMILY_SCRIPT)
        genericFamily << wxT("cursive");
    else if (genericFontFamily == wxFONTFAMILY_DECORATIVE)
        genericFamily << wxT("fantasy");
    else if (genericFontFamily == wxFONTFAMILY_MODERN || genericFontFamily == wxFONTFAMILY_TELETYPE)
        genericFamily << wxT("monospace");

    return genericFamily;
}

/// Given the current settings, find the overall font family, and possibly the generic family name,
/// for this style.
bool wxRichTextHTMLAdvHandler::GetFontFamily(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr, const wxString& styleName,
    bool isInlineStyle, wxString& fontFamily, wxString& genericFamily)
{
    bool allowFontName = false;
    bool allowGenericFontName = false;

    if (attr.HasFontFaceName())
        allowFontName = IsStyleWithFontName(styleName);
    if (attr.HasFontFaceName())
        allowGenericFontName = IsStyleWithGenericFontName(styleName);
    
    // Unfortunately font family is missing in 2.8, so instantiate font and then get the family
    // if (attr.HasFontFamily())
    if (attr.HasFontFaceName() && (((GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_FACE) != 0)
                                  || GetAllowGenericFontNames()
                                  || allowFontName
                                  || allowGenericFontName
                                  || (GetEmbeddedFonts().GetCount() > 0)
                                  ))
    {
        wxFontFamily tmp;
        wxString subst = GetFontSubstitutor().Substitute(attr.GetFontFaceName(), & tmp);

        // Parse possible comma-limited spec and add quotation marks
        wxStringTokenizer tokenizer(subst, wxT(","));

        wxArrayString fontFamilies;

        wxString fam;
        wxString quotableCharacters(wxT(" ,.;:@()!$%^&+=[]~#<>?"));
        while (tokenizer.HasMoreTokens())
        {
            wxString token = tokenizer.GetNextToken();
            token.Trim(true);token.Trim(false);

            bool shouldQuote = false;
            if (token[0] == wxT('\"') && token[token.Length()-1] == wxT('\"'))
            {
                token = token.Mid(1, token.Length()-2);
                shouldQuote = true;
            }

            {
                wxString thisFamily = token;
                if (!thisFamily.IsEmpty() && thisFamily[0] == wxT('\'') && thisFamily[thisFamily.Length()-1] == wxT('\''))
                    thisFamily = thisFamily.Mid(1, thisFamily.Length()-2);
                fontFamilies.Add(thisFamily);
            }

            if (!shouldQuote)
            {
                size_t i;
                for (i = 0; i < token.Length(); i++)
                {
                    if (quotableCharacters.Find(token[i]) != wxNOT_FOUND)
                    {
                        shouldQuote = true;
                        break;
                    }
                }
            }

            if (!token.IsEmpty())
            {
                if (shouldQuote)
                {
                    if (isInlineStyle)
                    {
                        // Don't cause a syntax error, at least, even if we break this family.
                        token.Replace(wxT("'"), wxEmptyString);
                        token = wxT("\'") + token + wxT("\'");
                    }
                    else
                    {
                        token = wxT("\"") + token + wxT("\"");
                    }
                }

                if (tokenizer.HasMoreTokens())
                    token += wxT(",");

                fam += token;
            }
        }

        // If we're not generally allowing fonts, but have embedded fonts that might be allowable,
        // check at this point now we have font substitutions in place
        if (!((GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_FACE) || allowFontName) &&
            (GetEmbeddedFonts().GetCount() > 0))
        {
            size_t i;
            for (i = 0; i < fontFamilies.GetCount(); i++)
            {
                if (GetEmbeddedFonts().Index(fontFamilies[i]) != wxNOT_FOUND)
                {
                    allowFontName = true;
                    break;
                }
            }
        }

        if ((GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_FACE) || allowFontName)
            fontFamily << fam;

        wxTextAttrEx textAttr = attr;
        wxFont font = textAttr.GetFont();
        
        int genericFontFamily = wxFONTFAMILY_DEFAULT;
        // Only use the font family if there was no substitution, i.e. we're using
        // a system font
        if (attr.GetFontFaceName() == subst)
            genericFontFamily = font.GetFamily();
        
        // First see whether we specify the generic family
        if (genericFontFamily == wxFONTFAMILY_DEFAULT && fontFamilies.GetCount() > 0)
        {
            if (fontFamilies.Index(wxT("sans-serif")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_SWISS;
            else if (fontFamilies.Index(wxT("serif")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_ROMAN;
            else if (fontFamilies.Index(wxT("cursive")) != wxNOT_FOUND || fontFamilies.Index(wxT("script")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_SCRIPT;
            else if (fontFamilies.Index(wxT("fantasy")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_DECORATIVE;
            else if (fontFamilies.Index(wxT("monospace")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_TELETYPE;
        }

        if (genericFontFamily == wxFONTFAMILY_DEFAULT)
        {
            wxString f = subst;

            // Try to guess a generic font family
            if (MatchesFont(f, m_serifFonts))
                genericFontFamily = wxFONTFAMILY_ROMAN;
            else if (MatchesFont(f, m_sansSerifFonts))
                genericFontFamily = wxFONTFAMILY_SWISS;
            else if (MatchesFont(f, m_decorativeFonts))
                genericFontFamily = wxFONTFAMILY_DECORATIVE;
            else if (MatchesFont(f, m_monospaceFonts))
                genericFontFamily = wxFONTFAMILY_TELETYPE;
            else if (MatchesFont(f, m_cursiveFonts))
                genericFontFamily = wxFONTFAMILY_SCRIPT;

            // Fallbacks
            if (genericFontFamily == wxFONTFAMILY_DEFAULT)
            {
                if (f.Find(wxT("Roman")) != wxNOT_FOUND
                    || f.Find(wxT("Times")) != wxNOT_FOUND
                    || f.Find(wxT("Caecilia")) != wxNOT_FOUND // Kindle
                    || f.Find(wxT("Baskerville")) != wxNOT_FOUND // Kindle
                    || f.Find(wxT("Palatino")) != wxNOT_FOUND // Kindle
                    || f.Find(wxT("Georgia")) != wxNOT_FOUND // Kindle
                    || f.Find(wxT("Lucida")) != wxNOT_FOUND // Kindle
                    )
                {
                    genericFontFamily = wxFONTFAMILY_ROMAN;
                }
                else if (f.Find(wxT("Arial")) != wxNOT_FOUND
                    || f.Find(wxT("Swiss")) != wxNOT_FOUND
                    || f.Find(wxT("Helvetica")) != wxNOT_FOUND
                    || f.Find(wxT("Trebuchet")) != wxNOT_FOUND // Kindle
                    || f.Find(wxT("Verdana")) != wxNOT_FOUND // Kindle
                    )
                {
                    genericFontFamily = wxFONTFAMILY_SWISS;
                }
                else if (f.Find(wxT("Courier")) != wxNOT_FOUND
                    || f.Find(wxT("Teletype")) != wxNOT_FOUND
                    || f.Find(wxT("Typewriter")) != wxNOT_FOUND)
                {
                    genericFontFamily = wxFONTFAMILY_TELETYPE;
                }
                else if (f.Find(wxT("Script")) != wxNOT_FOUND)
                {
                    genericFontFamily = wxFONTFAMILY_DECORATIVE;
                }
            }
        }

        // Further guesses
        if (genericFontFamily == wxFONTFAMILY_DEFAULT && fontFamilies.GetCount() > 0)
        {
            wxString f = fontFamilies[0].Lower();
            if (f.Find(wxT("sans")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_SWISS;
            else if (f.Find(wxT("serif")) != wxNOT_FOUND)
                genericFontFamily = wxFONTFAMILY_ROMAN;
            else if ((f == wxT("cursive")) || (f.Find(wxT("script")) != wxNOT_FOUND))
                genericFontFamily = wxFONTFAMILY_SCRIPT;
            else if (f == wxT("fantasy"))
                genericFontFamily = wxFONTFAMILY_DECORATIVE;
            else if (f == wxT("monospace"))
                genericFontFamily = wxFONTFAMILY_TELETYPE;
        }

        if (genericFontFamily == wxFONTFAMILY_SWISS)
            genericFamily << wxT("sans-serif");
        else if (genericFontFamily == wxFONTFAMILY_ROMAN)
            genericFamily << wxT("serif");
        else if (genericFontFamily == wxFONTFAMILY_SCRIPT)
            genericFamily << wxT("cursive");
        else if (genericFontFamily == wxFONTFAMILY_DECORATIVE)
            genericFamily << wxT("fantasy");
        else if (genericFontFamily == wxFONTFAMILY_MODERN || genericFontFamily == wxFONTFAMILY_TELETYPE)
            genericFamily << wxT("monospace");

        // Don't repeat our guessed/substituted font family if we've already output it.
        if (!genericFamily.IsEmpty() && (fontFamily.IsEmpty() ||
            ((fontFamilies.Index(wxT("serif")) == wxNOT_FOUND) &&
             (fontFamilies.Index(wxT("sans-serif")) == wxNOT_FOUND) &&
             (fontFamilies.Index(wxT("cursive")) == wxNOT_FOUND) &&
             (fontFamilies.Index(wxT("fantasy")) == wxNOT_FOUND) &&
             (fontFamilies.Index(wxT("monospace")) == wxNOT_FOUND))))
        {
            if (GetAllowGenericFontNames() || allowFontName || allowGenericFontName)
            {
                if (!fontFamily.IsEmpty())
                    fontFamily << wxT(",");
                fontFamily << genericFamily;
            }
        }

        // Now record the font family and name

        // If we didn't have a specific font name, still record that we used a generic name.
        if (fontFamilies.GetCount() == 0 && !genericFamily.IsEmpty())
        {
            if (sm_usedFonts.find(genericFamily) == sm_usedFonts.end())
                sm_usedFonts[genericFamily] = genericFamily;
        }

        size_t i;
        for (i = 0; i < fontFamilies.GetCount(); i++)
        {
            const wxString& name(fontFamilies[i]);
            if (sm_usedFonts.find(name) == sm_usedFonts.end()
                &&
                name != wxT("serif") &&
                name != wxT("sans-serif") &&
                name != wxT("cursive") &&
                name != wxT("fantasy") &&
                name != wxT("monospace"))
            {
                sm_usedFonts[name] = genericFamily;
            }
        }
    }
    return true;
}

// Write character attributes, if any
bool wxRichTextHTMLAdvHandler::WriteCSSCharacterAttributes(wxRichTextStyleSheet* sheet, wxTextOutputStream& textStream, const wxRichTextAttr& attr, const wxString& styleName, bool isParaStyle, const wxString& sep, int outerTextSize, bool isInlineStyle, double fontScale)
{
    wxRichTextVariantArray arr;
    WriteCSSCharacterAttributes(sheet, arr, attr, styleName, isParaStyle, sep, outerTextSize, isInlineStyle, fontScale);
    EmitCSS(arr, textStream, sep);

#ifdef wxHAVE_RICHTEXT2
    if (!styleName.IsEmpty() && !isParaStyle)
        WriteCSSExtraPropertiesWithMerging(CLASSINFO(wxRichTextCharacterStyleDefinition), sheet, styleName, textStream, 0, sep);
#endif

    return true;
}

bool wxRichTextHTMLAdvHandler::WriteCSSCharacterAttributes(wxRichTextStyleSheet* sheet, wxRichTextVariantArray& css, const wxRichTextAttr& attr, const wxString& styleName, bool isParaStyle, const wxString& sep, int outerTextSize, bool isInlineStyle, double fontScale)
{
    if (attr.HasFontWeight() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_WEIGHT))
    {
        wxString weight;
        if (attr.GetFontWeight() == wxFONTWEIGHT_BOLD)
            weight = wxT("bold");
        else if (attr.GetFontWeight() == wxFONTWEIGHT_LIGHT)
            weight = wxT("light");
        else
            weight = wxT("normal");
        css.Add(wxVariant(weight, wxT("font-weight")));
    }
    
    wxString fontFamily, genericFamily;
    GetFontFamily(sheet, attr, styleName, isInlineStyle, fontFamily, genericFamily);

    if (!fontFamily.IsEmpty())
    {
#if 0
        bool useImportant = false;
        if (useImportant && fontFamily.Find(wxT("!important")) == wxNOT_FOND)
            css.Add(wxVariant(fontFamily + wxT(" !important"), wxT("font-family")));
        else
#endif
            css.Add(wxVariant(fontFamily, wxT("font-family")));
    }
    
    if (attr.HasFontItalic() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_ITALIC))
    {
        wxString fontStyle;
        if (attr.GetFontStyle() == wxFONTSTYLE_ITALIC)
            fontStyle = wxT("italic");
        else
            fontStyle = wxT("normal");
     
        if (!fontStyle.IsEmpty())
            css.Add(wxVariant(fontStyle, wxT("font-style")));
    }

    bool useSuperscript = (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT) &&
        (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)) && (GetCustomSuperscriptCSS() != wxT("(tags)"));
    
    bool useSubscript = (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) &&
        (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)) && (GetCustomSubscriptCSS() != wxT("(tags)"));
    
    bool subOrSuper = useSuperscript || useSubscript;

    bool superUseCustomCSS = (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_SUPERSCRIPT)) &&
                                !GetCustomSuperscriptCSS().IsEmpty() && GetCustomSuperscriptCSS() != wxT("(tags)");
    bool subUseCustomCSS = (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_SUBSCRIPT)) &&
                                !GetCustomSubscriptCSS().IsEmpty() && GetCustomSubscriptCSS() != wxT("(tags)");

    bool emittedFontSize = false;
    
    if (((subOrSuper || attr.HasFontSize()) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_SIZE)) &&
        !(superUseCustomCSS||subUseCustomCSS)) // Don't set the size, since we'll do it in the custom CSS
    {
        float smallCapsScale = 1.0;
        bool hasSmallCapsScale = false;
        if (attr.HasTextEffects())
        {
            if ((attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)) && (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)))
            {
                if (GetEmulateSmallCaps())
                {
                    smallCapsScale = (float) 0.8;
                    hasSmallCapsScale = true;
                }
            }
        }

        int thisPointSize = 12 + m_textSizeAdjustment/10;
        if (GetFontUnits() == DIMENSION_UNITS_PT)
        {
            if (attr.HasFontSize())
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.HasFontPixelSize())
                    thisPointSize = PxToPt(attr.GetFontSize());
                else
#endif
                    thisPointSize = attr.GetFontSize();
            }
            
            thisPointSize += m_textSizeAdjustment/10;
            
            if (subOrSuper)
                thisPointSize = (int) (double(thisPointSize) * 0.75);
            else if (hasSmallCapsScale)
                thisPointSize = (int) (double(thisPointSize) * smallCapsScale);

            css.Add(wxVariant(wxString::Format(wxT("%dpt"), thisPointSize), wxT("font-size")));
            
            emittedFontSize = true;
        }
        else if (GetFontUnits() == DIMENSION_UNITS_PX)
        {
            int thisPixelSize = PtToPx(12+m_textSizeAdjustment/10);
            if (attr.HasFontSize())
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.HasFontPixelSize())
                    thisPixelSize = attr.GetFontSize();
                else
#endif
                    thisPixelSize = PtToPx(attr.GetFontSize()+m_textSizeAdjustment/10);
            }
            
            if (subOrSuper)
                thisPixelSize = (int) (double(thisPixelSize) * 0.75);
            else if (hasSmallCapsScale)
                thisPixelSize = (int) (double(thisPixelSize) * smallCapsScale);

            if (m_fontPixelScale != 1.0)
                thisPixelSize = (int) ((m_fontPixelScale * double(thisPixelSize)) + 0.5);

            css.Add(wxVariant(wxString::Format(wxT("%dpx"), thisPixelSize), wxT("font-size")));

            emittedFontSize = true;
        }
        else if (GetFontUnits() == DIMENSION_UNITS_CM)
        {
            double thisCmSize = PtToCm(12+m_textSizeAdjustment/10);
            if (attr.HasFontSize())
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.HasFontPixelSize())
                    thisCmSize = PxToCm(attr.GetFontSize());
                else
#endif
                    thisCmSize = PtToCm(attr.GetFontSize()+m_textSizeAdjustment/10);
            }
            
            if (subOrSuper)
                thisCmSize = (int) (double(thisCmSize) * 0.75);
            else if (hasSmallCapsScale)
                thisCmSize = (int) (double(thisCmSize) * smallCapsScale);

            css.Add(wxVariant(wxString::Format(wxT("%lfcm"), thisCmSize), wxT("font-size")));

            emittedFontSize = true;
        }
        else
        {
            // DIMENSION_UNITS_EM

            float thisEm = 1.0 + (m_textSizeAdjustment/10)/12;
            if (attr.HasFontSize())
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.HasFontPixelSize())
                {
                    thisEm = (float) PtToEm(PxToPt(attr.GetFontSize()) + (m_textSizeAdjustment/10));
                    thisPointSize = PxToPt(attr.GetFontSize());
                }
                else
#endif
                {
                    thisEm = (float) PtToEm(attr.GetFontSize() + (m_textSizeAdjustment/10));
                    thisPointSize = attr.GetFontSize() + (m_textSizeAdjustment/10);
                }
            }

            // Adjust for being nested inside a list item
            if (fontScale > 0.0)
                thisEm = thisEm * fontScale;

            double subSuperScale = 1.0;
            if (subOrSuper)
            {
                // Scaling due to super/subscript must be delayed
                // so we can compensate for the pararaph font size first.
                subSuperScale = 0.75;
                // thisEm = thisEm * 0.75;
                // thisPointSize = (int) (double(thisPointSize) * 0.75);
            }
            else if (hasSmallCapsScale)
                subSuperScale = smallCapsScale;
            
            if (isParaStyle)
            {
                // Also write 1.0em now since it makes a different (apparently default font size
                // isn't the same as 1.0em)
                //if (thisEm != 1.0)
                
                // Mobipocket/Kindle seems to have a bug whereby some em values cause big jumps in
                // heading style (smaller em leading to bigger size). So use point size.
                // 2017-10-29: try revert to em now since using pt causes problems on iOS (small headings).
                int headingLevel;
                bool isHeading = IsHeadingStyle(attr, attr.GetParagraphStyleName(), headingLevel);
                if (HasFlags(wxRICHTEXT_HANDLER_SUPPRESS_HEADING_TEXT_SIZE) && isHeading)
                {
                    // Do nothing
                }
                else
                {
                    // See above
#if 0
                    if (hasOldMobi && isHeading)
                        css.Add(wxVariant(wxString::Format(wxT("%dpt"), (int) (thisPointSize*subSuperScale)), wxT("font-size")));
                    else
#endif
                        css.Add(wxVariant(wxToCLocale(wxString::Format(wxT("%.2fem"), thisEm*subSuperScale)), wxT("font-size")));

                    emittedFontSize = true;
                }
            }
            else
            {
                // This test (whether we know the outer, paragraph font size)
                // means that when writing a CSS character style, any font
                // size definition in it will be expressed in points, which is bad.
                // However, when writing out actual text, we override the character class and
                // use the 'style' parameter since at this point we know the outer text size,
                // in the paragraph enclosing the span.
                if (outerTextSize == -1)
                {
                    // See comment above
                    //if (thisEm != 1.0)
                    {
                        // If text span, can't use relative size again since it would multiply with the paragraph em size.
                        css.Add(wxVariant(wxString::Format(wxT("%dpt"), int(thisPointSize*subSuperScale)), wxT("font-size")));

                        emittedFontSize = true;
                    }
                }
                else
                {
                    // We can calculate the required text size
                    double outerEm = PtToEm(outerTextSize + (m_textSizeAdjustment/10));
                    // See comment above
                    //if (outerEm != 0.0)
                    {
                        double relativeEm = 1.0;

                        // If we just applied thisEm/outerEm without this test, it would
                        // imply that we specified 12pt if thisEm is 1.0. But thisEm=1.0 might
                        // happen if we simply didn't specify the font at all.
                        if (!attr.HasFontSize()) // no specific font size change
                            relativeEm = subSuperScale;
                        else
                            relativeEm = subSuperScale * (thisEm/outerEm);

                        css.Add(wxVariant(wxToCLocale(wxString::Format(wxT("%.2fem"), (float) relativeEm)), wxT("font-size")));

                        emittedFontSize = true;
                    }
                }
            }
        }
    }
    
    if (attr.HasFontUnderlined() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_UNDERLINE))
    {
        if (attr.GetFontUnderlined())
            css.Add(wxVariant(wxT("underline !important"), wxT("text-decoration")));
        else
            css.Add(wxVariant(wxT("none !important"), wxT("text-decoration")));
    }

    if (attr.HasTextEffects())
    {
        if ((attr.GetTextEffectFlags() & (wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)) && (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)))
        {
            if (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
            {
                if (GetEmulateSmallCaps())
                {
                    // text-transform doesn't work on all systems (notably ADE)
                    // so achieve capitalisation by emitting upper-cased letters.
                    //textStream << sep << wxT("text-transform: uppercase;");
                    // 80% is very similar to actual font-variant: small-caps in e.g. Azardi

                    if (!emittedFontSize)
                        css.Add(wxVariant(wxT("80%"), wxT("font-size")));
                }
                else
                    css.Add(wxVariant(wxT("small-caps"), wxT("font-variant")));
            }
            else
            {
                // Explicitly disabled
                if (!GetEmulateSmallCaps())
                {
                    css.Add(wxVariant(wxT("none"), wxT("font-variant")));
                }
            }
        }

        if ((attr.GetTextEffectFlags() & (wxTEXT_ATTR_EFFECT_CAPITALS)) && (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)))
        {
            if (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS))
                css.Add(wxVariant(wxT("uppercase"), wxT("text-transform")));
            else
                css.Add(wxVariant(wxT("none"), wxT("text-transform")));
        }

        if ((attr.GetTextEffectFlags() & (wxTEXT_ATTR_EFFECT_STRIKETHROUGH|wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH)) && (GetAllowedCharacterAttributes() & (wxTEXT_ATTR_EFFECTS)))
        {
            if ((attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_STRIKETHROUGH|wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH)))
                css.Add(wxVariant(wxT("line-through"), wxT("text-decoration")));
            else
            {
                // Explicitly disable. but only if we haven't already emitted text-decoration above
                if (!(attr.HasFontUnderlined() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_FONT_UNDERLINE)))
                {
                    css.Add(wxVariant(wxT("none"), wxT("text-decoration")));
                }
            }
        }

        if ((attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_EFFECTS))
        {
            if (!GetCustomSuperscriptCSS().IsEmpty())
            {
                ParseCSS(GetCustomSuperscriptCSS(), css);
            }
            else
            {
                /* TODO: could use 
                position: relative;
                bottom: 0.5em;
                */
#if 0
                // Stops messy line height alteration, but line height needs to be
                // suitable. Unfortunately doesn't work in Adobe Digital Editions.
                css.Add(wxVariant(wxT("relative"), wxT("position")));
                css.Add(wxVariant(wxT("0.5em"), wxT("bottom")));
#else
                css.Add(wxVariant(wxT("super"), wxT("vertical-align")));
#endif
            }
        }
        if ((attr.GetTextEffectFlags() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_EFFECTS))
        {
            if (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT)
            {
                if (!GetCustomSubscriptCSS().IsEmpty())
                {
                    ParseCSS(GetCustomSubscriptCSS(), css);
                }
                else
                {
                    /* TODO: could use 
                    position: relative;
                    top: 0.3em;
                    */
#if 0
                    // Stops messy line height alteration, but line height needs to be
                    // suitable. Unfortunately doesn't work in Adobe Digital Editions.
                    css.Add(wxVariant(wxT("relative"), wxT("position")));
                    css.Add(wxVariant(wxT("0.3em"), wxT("top")));
#else
                    css.Add(wxVariant(wxT("sub"), wxT("vertical-align")));
#endif
                }
            }
            else
            {
                // Explicitly disable sub
                if (GetCustomSubscriptCSS().IsEmpty())
                {
                    css.Add(wxVariant(wxT("baseline"), wxT("vertical-align")));
                }
            }
        }

#if 0
        // font-affect doesn't seem to exist as a CSS property, and isn't supported via wxRTC anyway, so disable.
        if ((attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_EMBOSS) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_EFFECTS))
            css.Add(wxVariant(wxT("emboss"), wxT("font-effect")));
        if ((attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_ENGRAVE) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_EFFECTS))
            css.Add(wxVariant(wxT("engrave"), wxT("font-effect")));
        if ((attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_OUTLINE) && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_EFFECTS))
            css.Add(wxVariant(wxT("outline"), wxT("font-effect")));
#endif
    }

    if (attr.HasTextColour() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_TEXT_COLOUR))
    {
        wxString colour(attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX));
        css.Add(wxVariant(colour, wxT("color")));
    }

    if (attr.HasBackgroundColour() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        wxString colour(attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX));
        css.Add(wxVariant(colour, wxT("background-color")));
    }

    bool hyphenationSuppressing = false;
    if (isParaStyle)
        hyphenationSuppressing = IsHyphenationSuppressing(attr.GetParagraphStyleName());
    else
        hyphenationSuppressing = IsHyphenationSuppressing(attr.GetCharacterStyleName());
    if (hyphenationSuppressing
#ifdef wxHAVE_RICHTEXT2
        || (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION)
#endif
        )
    {
        css.Add(wxVariant(wxT("none"), wxT("hyphens")));

        if (GetGenerateObsoleteCSSProperties())
        {
            css.Add(wxVariant(wxT("none"), wxT("adobe-hyphenate")));
            css.Add(wxVariant(wxT("none"), wxT("-moz-hyphens")));
            if (HasFlags(wxRICHTEXT_HANDLER_IBOOKS))
                css.Add(wxVariant(wxT("none"), wxT("-webkit-hyphens")));
        }
    }

    bool pageBreakAfterSuppressing = false;
    if (isParaStyle)
        pageBreakAfterSuppressing = IsPageBreakAfterSuppressing(attr.GetParagraphStyleName());
    else
        pageBreakAfterSuppressing = IsPageBreakAfterSuppressing(attr.GetCharacterStyleName());
    if (pageBreakAfterSuppressing
#ifdef wxHAVE_RICHTEXT2
        || attr.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER)
#endif
        )
        css.Add(wxVariant(wxT("avoid"), wxT("page-break-after")));

    bool pageBreakBeforeSuppressing = false;
    if (isParaStyle)
        pageBreakBeforeSuppressing = IsPageBreakBeforeSuppressing(attr.GetParagraphStyleName());
    else
        pageBreakBeforeSuppressing = IsPageBreakBeforeSuppressing(attr.GetCharacterStyleName());
    if (pageBreakBeforeSuppressing
#ifdef wxHAVE_RICHTEXT2
        || attr.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE)
#endif
        )
        css.Add(wxVariant(wxT("avoid"), wxT("page-break-before")));

#ifdef wxHAVE_RICHTEXT2
    if ((GetHTMLVersion() < 5) && (GetEpubVersion() < 2)) // not allowed in Epub
    {
        if (attr.GetTextEffectFlags() & wxTEXT_ATTR_EFFECT_RTL)
        {
            if (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_RTL)
            {
                css.Add(wxVariant(wxT("rtl"), wxT("direction")));
            }
            else
            {
                css.Add(wxVariant(wxT("ltr"), wxT("direction")));
            }
        }
    }
#endif

    return true;
}

// Write paragraph attributes, if any
bool wxRichTextHTMLAdvHandler::WriteCSSParagraphAttributes(wxRichTextStyleSheet* sheet, wxTextOutputStream& textStream, const wxRichTextAttr& attr, const wxString& styleName, int flags, const wxString& sep, bool WXUNUSED(isInlineStyle))
{
    bool isListItemParagraph = attr.HasListStyleName();
    //bool hasMobi = (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET));
    bool hasOldMobi = (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && !HasFlags(wxRICHTEXT_HANDLER_KF8));
    bool isListItemOnly = attr.HasListStyleName() && attr.HasParagraphStyleName() && attr.GetParagraphStyleName().Matches(wxT("ListItem*"));

    // If this is being used to implement a list item style, we need to:
    // (a) make indentation relative to the previous level
    // (b) set the left padding to set the space between bullet and item.
    wxRichTextListStyleDefinition* listDef = NULL;
    if (isListItemParagraph)
    {
        listDef = sheet->FindListStyle(attr.GetListStyleName());
    }

    if (attr.HasAlignment() && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_ALIGNMENT))
    {
        wxString alignment;
        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            alignment = wxT("center");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            alignment = wxT("right");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
            alignment = wxT("justify");
        else
            alignment = wxT("left");
        
        textStream << sep << wxT("text-align: ") << alignment << wxT(";");
    }
#if 0
    // Actually NO, unfortunately ereaders need the alignment to either be actually absent (Bluefire)
    // or 'default' (Kindle) to be the equivalent of no alignment specified, so we will need
    // to override the alignment in the style attribute instead.
    else if (!attr.HasAlignment() && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_ALIGNMENT))
        textStream << sep << wxT("text-align: initial;"); // Avoid inheritance from outer boxes but allow ereader defaults
#endif
    
    float spacingBeforeMM = attr.GetParagraphSpacingBefore() / 10.0;

    if (!attr.HasParagraphSpacingBefore())
        spacingBeforeMM = 0.0;
        
    if ((attr.HasParagraphSpacingBefore() || (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS)) && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_PARA_SPACING_BEFORE))
    {
#if 0
        // Work around renderers that ignore margin-top after page break
        if (attr.HasPageBreak())
            textStream << sep << GetParagraphDimension(spacingBeforeMM, wxT("padding-top"));
        else
#endif
            textStream << sep << GetParagraphDimension(spacingBeforeMM, wxT("margin-top"));
    }
    
    float spacingAfterMM = attr.GetParagraphSpacingAfter() / 10.0;
    if (!attr.HasParagraphSpacingAfter())
        spacingAfterMM = 0.0;
        
    if ((attr.HasParagraphSpacingAfter() || (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS)) && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_PARA_SPACING_AFTER))
    {
        textStream << sep << GetParagraphDimension(spacingAfterMM, wxT("margin-bottom"));
    }

    float indentLeftMM = (attr.GetLeftIndent() + attr.GetLeftSubIndent())/10.0;
    if (!attr.HasLeftIndent())
        indentLeftMM = 0.0;

    // First line indentation
    float firstLineIndentMM = - attr.GetLeftSubIndent() / 10.0;
    if (!attr.HasLeftIndent())
        firstLineIndentMM = 0.0;

    if (!m_convertToFirstIndentLineStyle.IsEmpty() && attr.GetParagraphStyleName().Matches(m_convertToFirstIndentLineStyle)
        && hasOldMobi)
    {
        // Work around a Mobipocket bug whereby left indent is not respected,
        // by using a first indent instead - so that will work for most TOC items, for example
        if (firstLineIndentMM == 0.0)
        {
            firstLineIndentMM = indentLeftMM;
            indentLeftMM = 0.0;
        }
    }

    //if (listDef && attr.HasOutlineLevel() && !hasMobi) // KF8 doesn't like paragraph style to have indent - get massive indents.
    // Experimentally only set the indent for the list item, not paragraph in a list, and not for KF7
    if (isListItemOnly && listDef && attr.HasOutlineLevel() && attr.GetOutlineLevel() > -1 &&
        !hasOldMobi && !GetUseDefaultListIndentation())
    {
        // Trying again, taking into account estimated bullet spacing.

/*
        The bullet is a certain amount (determined by what?) to the left of the left margin position.

              |   *  |    text

                     <   > padding-left
              <      > margin-left
                  <  > distance from bullet to left edge - can't easily be changed. Call it B.

              <  >     Left indent in Jutoh terms (Jleft)
                  <       > Subindent in Jutoh terms (Jsub)


        So:

        margin-left = Jleft + B
        padding-left = Jsub - B

        margin-left + padding-left = Jleft + jSub (cancelling out the B)
*/
        int bulletWidth = m_estimatedBulletWidth;
#if 0 // def __WXDEBUG__
        // TESTING
        if (HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
            bulletWidth = 0;
#endif
        wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(attr.GetOutlineLevel());
        if (levelAttr)
        {
            int indent = levelAttr->GetLeftIndent() + bulletWidth;
            int paddingIndent = levelAttr->GetLeftSubIndent() - bulletWidth;
        
            if (attr.GetOutlineLevel() > 0)
            {
                wxRichTextAttr* previousLevelAttr = listDef->GetLevelAttributes(attr.GetOutlineLevel()-1);
                if (previousLevelAttr)
                {
                    // The indent is relative to the previous level.
                    int previousTotalIndent = previousLevelAttr->GetLeftIndent() + previousLevelAttr->GetLeftSubIndent();
                    indent -= previousTotalIndent;
                }
            }

            indentLeftMM = float(indent)/10.0;

            float firstLineIndentMM = (paddingIndent)/10.0;
            textStream << sep << GetParagraphDimension(firstLineIndentMM, wxT("padding-left"));
        }
    }
    
    if (listDef && attr.HasOutlineLevel() && attr.GetOutlineLevel() > -1)
    {
        wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(attr.GetOutlineLevel());
        if (levelAttr && levelAttr->HasBulletStyle() && (levelAttr->GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_BITMAP))
        {
            if (levelAttr->HasBulletName() && !levelAttr->GetBulletName().IsEmpty())
            {
                textStream << sep << wxT("list-style-image: url(") << levelAttr->GetBulletName() << wxT(");");
            }
            else
            {
                textStream << sep << wxT("list-style-image: none;");
            }
        }
    }

    if ((attr.HasLeftIndent() || isListItemParagraph || (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS)) && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_LEFT_INDENT))
    {
        // On Kindle hardware, when writing list paragraph, margin-left causes vertical space to be added, bizarrely,
        // so don't write this attribute for a list paragraph.
        // Also, if we have a negative first-line indent on Kindle, don't write margin-left since it then
        // ignores the first-line indent.

        if (
            // 2013-05-07 don't suppress left indent; KF7 and KF8 now seem OK with left indent.
#if 0
            (!isListItemParagraph
            || !hasOldMobi
            )
            &&
#endif
            !(hasOldMobi && (firstLineIndentMM < 0))
            && !(isListItemOnly && GetUseDefaultListIndentation())
            )
        {
            textStream << sep << GetParagraphDimension(indentLeftMM, wxT("margin-left"));
        }
    }

    float indentRightMM = attr.GetRightIndent()/10.0;
    if (!attr.HasRightIndent())
        indentRightMM = 0.0;

    if (((attr.HasRightIndent() && (indentRightMM > 0.0)) || (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS)) && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_RIGHT_INDENT))
    {
        textStream << sep << GetParagraphDimension(indentRightMM, wxT("margin-right"));
    }
    
    if ((attr.HasLeftIndent() || (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS)) && (GetAllowedParagraphAttributes() & wxTEXT_ATTR_LEFT_INDENT))
    {
        textStream << sep << GetParagraphDimension(firstLineIndentMM, wxT("text-indent"));
    }
    
    if (GetAllowedParagraphAttributes() & wxTEXT_ATTR_LINE_SPACING)
    {
        // Note that 100% line spacing doesn't look good on iBooks.
#if 0
        if (!attr.HasLineSpacing() && (flags & wxRICHTEXT_HANDLER_SPECIFY_DEFAULTS))
        {
            textStream << sep << wxString::Format(wxT("line-height: 100%%;"));
        }
        else
#endif
        if (attr.HasLineSpacing())
        {
            if (attr.GetLineSpacing() == wxTEXT_ATTR_LINE_SPACING_NORMAL)
                textStream << sep << wxT("line-height: normal;");
            else
#if 0
                textStream << sep << wxToCLocale(wxString::Format(wxT("line-height: %.2f;"), float(attr.GetLineSpacing())*0.12));
#else
                textStream << sep << wxToCLocale(wxString::Format(wxT("line-height: %.2f%%;"), float(attr.GetLineSpacing())*12.0));
#endif
        }
    }

    if (GetRTLMode())
        textStream << sep << wxT("direction: rtl;");

#if 0
    if (attr.HasPageBreak())
        textStream << sep << GetPageBreakProperty() << wxT(": always;");
#endif

#ifdef wxHAVE_RICHTEXT2
    if (!styleName.IsEmpty())
        WriteCSSExtraPropertiesWithMerging(CLASSINFO(wxRichTextParagraphStyleDefinition), sheet, styleName, textStream, flags, sep);
#endif

    return true;
}

/// Allow some flexibility with paragraph dimension units which are always expressed in 10ths of a mm.
/// Convert to a string containing the appropriate value + dimension for the current
/// HTML handler options.
wxString wxRichTextHTMLAdvHandler::GetParagraphDimension(float valueMM, const wxString& attrName)
{
    wxString value;
    if (GetParagraphDimensionUnits() == DIMENSION_UNITS_CM)
        value = wxToCLocale(wxString::Format(wxT("%.2fmm"), valueMM));
    else if (GetParagraphDimensionUnits() == DIMENSION_UNITS_PX)
        value = wxString::Format(wxT("%dpx"), (int) CmToPx(valueMM / 10.0));
    else if (GetParagraphDimensionUnits() == DIMENSION_UNITS_PT)
        value = wxString::Format(wxT("%dpt"), (int) CmToPt(valueMM / 10.0));
    else if ((GetParagraphDimensionUnits() == DIMENSION_UNITS_EM) /* || GetUseRelativeDimensions() */)
        value = wxToCLocale(wxString::Format(wxT("%.2fem"), float(valueMM*GetEmMMScaleFactor())));
    else
        value = wxToCLocale(wxString::Format(wxT("%.2fmm"), valueMM));
    if (!attrName.IsEmpty())
        value = attrName + wxT(": ") + value + wxT(";");
    return value;
}

#ifdef wxHAVE_RICHTEXT2
// Gets the value + dimension
wxString wxRichTextHTMLAdvHandler::GetDimension(const wxTextAttrDimension& dim)
{
    wxString s;
    if (dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
    {
        if (GetDimensionUnits() == DIMENSION_UNITS_DEFAULT || GetDimensionUnits() == DIMENSION_UNITS_CM)
            s << wxToCLocale(wxString::Format(wxT("%.2fmm"), dim.GetValueMM()));
        else if (GetDimensionUnits() == DIMENSION_UNITS_PT)
            s << CmToPt(dim.GetValueMM() / 10.0) << wxT("pt");
        else if (GetDimensionUnits() == DIMENSION_UNITS_PX)
            s << CmToPx(dim.GetValueMM() / 10.0) << wxT("px");
        else if (GetDimensionUnits() == DIMENSION_UNITS_EM)
            s << wxToCLocale(wxString::Format(wxT("%.2fem"), (float) MmToEm(dim.GetValueMM())));
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
    {
        if (GetDimensionUnits() == DIMENSION_UNITS_DEFAULT || GetDimensionUnits() == DIMENSION_UNITS_PX)
            s << dim.GetValue() << wxT("px");
        else if (GetDimensionUnits() == DIMENSION_UNITS_PT)
            s << PxToPt(dim.GetValue()) << wxT("pt");
        else if (GetDimensionUnits() == DIMENSION_UNITS_CM)
            s << wxToCLocale(wxString::Format(wxT("%.2fmm"), float(10.0 * PxToCm(dim.GetValue()))));
        else if (GetDimensionUnits() == DIMENSION_UNITS_EM)
            s << wxToCLocale(wxString::Format(wxT("%.2fem"), (float) PxToEm(dim.GetValue())));
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        s << dim.GetValue() << wxT("%");
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_POINTS)
    {
        if (GetDimensionUnits() == DIMENSION_UNITS_DEFAULT || GetDimensionUnits() == DIMENSION_UNITS_PT)
            s << dim.GetValue() << wxT("pt");
        else if (GetDimensionUnits() == DIMENSION_UNITS_PX)
            s << PtToPx(dim.GetValue()) << wxT("px");
        else if (GetDimensionUnits() == DIMENSION_UNITS_CM)
            s << wxToCLocale(wxString::Format(wxT("%.2fmm"), float(10.0 * PtToCm(dim.GetValue()))));
        else if (GetDimensionUnits() == DIMENSION_UNITS_EM)
            s << wxToCLocale(wxString::Format(wxT("%.2fem"), (float) PtToEm(dim.GetValue())));
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
    {
        if (GetDimensionUnits() == DIMENSION_UNITS_DEFAULT || GetDimensionUnits() == DIMENSION_UNITS_PT)
            s << wxToCLocale(wxString::Format(wxT("%.2fpt"), float(dim.GetValue())/100.0));
        else if (GetDimensionUnits() == DIMENSION_UNITS_PX)
            s << PtToPx(dim.GetValue() / 100.0) << wxT("px");
        else if (GetDimensionUnits() == DIMENSION_UNITS_CM)
            s << wxToCLocale(wxString::Format(wxT("%.2fmm"), float(10.0 * PtToCm(dim.GetValue() / 100.0))));
        else if (GetDimensionUnits() == DIMENSION_UNITS_EM)
            s << wxToCLocale(wxString::Format(wxT("%.2fem"), (float) PtToEm(dim.GetValue() / 100.0)));
    }
    return s;
}

static wxString GetColour(const wxTextAttrBorder& border)
{
    wxColour col = border.GetColour();
    wxString s = col.GetAsString(wxC2S_HTML_SYNTAX);
    return s;
}

static wxString GetStyle(const wxTextAttrBorder& border)
{
    wxString s;
    if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_SOLID)
        s = wxT("solid");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOTTED)
        s = wxT("dotted");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DASHED)
        s = wxT("dashed");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOUBLE)
        s = wxT("double");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_GROOVE)
        s = wxT("groove");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_RIDGE)
        s = wxT("ridge");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_INSET)
        s = wxT("inset");
    else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_OUTSET)
        s = wxT("outset");
    else // if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
        s = wxT("none");
    return s;
}

// Subtract dim2 from dim1 if we can convert the unit. Use this to reduce width/height
// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
bool wxRichTextHTMLAdvHandler::SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2)
{
    if (dim1.IsValid() && dim2.IsValid())
    {
        if (dim1.GetUnits() == dim2.GetUnits())
            dim1.SetValue(dim1.GetValue() - dim2.GetValue(), dim1.GetUnits());
        else if (dim1.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && dim2.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            wxTextAttrDimensionConverter converter(GetPPI());
            if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                dim1.SetValue(dim1.GetValue() - converter.GetPixels(dim2), wxTEXT_ATTR_UNITS_PIXELS);
            else if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                dim1.SetValue(dim1.GetValue() - converter.GetTenthsMM(dim2), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
    }

    return true;
}


#endif

// Convert dimension units (Px, Cm, Em, Pt) to integer type
int wxRichTextHTMLAdvHandler::DimensionUnitsFromString(const wxString& str)
{
    wxString s = str.Lower();
    if (s == wxT("em"))
        return DIMENSION_UNITS_EM;
    else if (s == wxT("px"))
        return DIMENSION_UNITS_PX;
    else if (s == wxT("pt"))
        return DIMENSION_UNITS_PT;
    else if (s == wxT("cm"))
        return DIMENSION_UNITS_CM;
    else
        return DIMENSION_UNITS_DEFAULT;
}

#ifdef wxHAVE_RICHTEXT2

// Add two dimensions with potentially different units
bool wxRichTextHTMLAdvHandler::AddDimensions(wxTextAttrDimension& target, const wxTextAttrDimension& toAdd)
{
    if (!target.IsValid())
        target = toAdd;
    else if (!toAdd.IsValid())
        return false;
    else
    {
        if (target.GetUnits() == toAdd.GetUnits())
        {
            target.SetValue(target.GetValue() + toAdd.GetValue(), target.GetUnits());
            return true;
        }

        // Can't easily convert percentages
        if (toAdd.GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            return false;

        wxTextAttrDimensionConverter converter(GetPPI());
        // At this point we know we need to convert the units.
        if (target.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
        {
            target.SetValue(target.GetValue() + converter.GetPixels(toAdd), wxTEXT_ATTR_UNITS_PIXELS);
        }
        else if (target.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        {
            target.SetValue(target.GetValue() + converter.GetTenthsMM(toAdd), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
        else
        {
            // For the others units, just use tenths mm
            target.SetValue(converter.GetTenthsMM(target) + converter.GetTenthsMM(toAdd), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
    }
    return true;
}

// A function that takes a style name and sheet and merges properties before
// writing them. TODO: add as option to other WriteCSS functions.
bool wxRichTextHTMLAdvHandler::WriteCSSExtraPropertiesWithMerging(wxClassInfo* styleType, wxRichTextStyleSheet* sheet, const wxString& styleName, wxTextOutputStream& textStream, int flags, const wxString& sep)
{
    wxRichTextProperties properties;
#if 1
    RichTextUtilities::MergeStyleProperties(styleName, styleType, sheet, properties);
#else
    wxList styleDefinitions;

    // First build up a list of base styles
    wxString name = styleName;
    while (!name.IsEmpty())
    {
        wxRichTextStyleDefinition* def = NULL;
        if (styleType == CLASSINFO(wxRichTextParagraphStyleDefinition))
            def = sheet->FindParagraphStyle(name);
        else if (styleType == CLASSINFO(wxRichTextCharacterStyleDefinition))
            def = sheet->FindCharacterStyle(name);
        else if (styleType == CLASSINFO(wxRichTextListStyleDefinition))
            def = sheet->FindListStyle(name);
        else if (styleType == CLASSINFO(wxRichTextBoxStyleDefinition))
            def = sheet->FindBoxStyle(name);
        if (def && !styleDefinitions.Find(def))
        {
            styleDefinitions.Insert((size_t) 0, def);
            name = def->GetBaseStyle();
        }
        else
            break;
    }

    // Now merge
    size_t i;
    for (i = 0; i < styleDefinitions.GetCount(); i++)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) styleDefinitions.Item(i)->GetData();

#if 1
        // Currently, this won't override a non-empty property value with an empty property value.
        RichTextUtilities::MergeNonEmptyProperties(properties, def->GetProperties());
#else
        // TODO: I don't think this overrides properties properly. We should check if the property
        // is empty, and only override if non-empty. Although, we should probably allow 'none' and 'default'
        // in CSS property values.
        size_t j;
        for (j = 0; j < def->GetProperties().GetCount(); j++)
        {
            int idx = properties.Find(def->GetProperties()[j].GetName());
            if (idx == wxNOT_FOUND)
                properties.SetProperty(def->GetProperties()[j]);
            else
                properties[idx] = def->GetProperties()[j];
        }
#endif
    }
#endif

    WriteCSSExtraProperties(properties, textStream, flags, sep);

    return true;
}

// Write extra CSS properties, if any
bool wxRichTextHTMLAdvHandler::WriteCSSExtraProperties(const wxRichTextProperties& properties, wxTextOutputStream& textStream, int flags, const wxString& sep)
{
    if (!wxRichTextHTMLPropertyDescriptionRegistry::Get())
        return false;

    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wxVariant prop(properties[i]);
#if 0
        if (prop.GetName() == wxT("Pause") && !prop.GetString().IsEmpty())
        {
            int j = 0;
            j ++;
        }
#endif
        wxRichTextHTMLPropertyDescription* descr = wxRichTextHTMLPropertyDescriptionRegistry::Get()->FindDescriptionByName(prop.GetName());
        if (descr && descr->GetKind() == wxRichTextHTMLPropertyDescription::Kind_CSSProperty && GetHTMLVersion() >= descr->GetMinHTMLVersion()
            && !(GetInjectSSML() && descr->GetGroupName() == wxT("speech"))) // Don't output speech properties if we're injecting SSML
        {
            wxString name;
            wxString value;
            if (descr->Generate(this, properties, prop, name, value) && !value.IsEmpty())
            {
                textStream << sep << name << wxT(": ") << value << wxT(";");
            }
        }
        else if (descr && descr->GetKind() == wxRichTextHTMLPropertyDescription::Kind_CSSCustomProperties)
        {
            if (!prop.GetString().IsEmpty())
                textStream << prop.GetString();
        }
    }

    return true;
}

// Get a string containing any extra CSS properties specified in the object.
wxString wxRichTextHTMLAdvHandler::GetCSSExtraPropertiesInline(wxRichTextObject* obj)
{
    return GetCSSExtraPropertiesInline(obj->GetProperties());
}

// Get a string containing any extra CSS properties specified in the properties.
wxString wxRichTextHTMLAdvHandler::GetCSSExtraPropertiesInline(const wxRichTextProperties& properties)
{
    wxString str;

    if (properties.GetCount() > 0)
    {
        wxStringOutputStream cssStream(& str);
        wxTextOutputStream cssTextStream(cssStream);

        WriteCSSExtraProperties(properties, cssTextStream, 0, wxT(" "));
    }

    str.Trim(true);
    str.Trim(false);

    return str;
}

// Write additional attributes: not id or class since they tend to be dependent
// on extra processing.
wxString wxRichTextHTMLAdvHandler::WriteAdditionalAttributes(wxRichTextObject* obj) const
{
    return WriteAdditionalAttributes(obj->GetProperties());
}

// Write additional attributes: not id or class since they tend to be dependent
// on extra processing.
wxString wxRichTextHTMLAdvHandler::WriteAdditionalAttributes(const wxRichTextProperties& properties1) const
{
    wxRichTextProperties properties(properties1);
    wxString str;
    if ((GetHTMLVersion() >= 4) && !properties.GetPropertyString(wxT("Language")).IsEmpty())
    {
        str << wxT(" xml:lang=\"") << properties.GetPropertyString(wxT("Language")) << wxT("\"");
        str << wxT(" lang=\"") << properties.GetPropertyString(wxT("Language")) << wxT("\"");
    }

    if (wxRichTextHTMLPropertyDescriptionRegistry::Get())
    {
        wxArrayString required = wxRichTextHTMLPropertyDescriptionRegistry::Get()->GetRequiredAttributes(properties);
        size_t i;
        for (i = 0; i < required.GetCount(); i++)
        {
            wxString req = required[i];
            if (!properties.HasProperty(req))
            {
                wxRichTextHTMLPropertyDescription* descr = wxRichTextHTMLPropertyDescriptionRegistry::Get()->FindDescriptionByName(req);
                if (descr)
                    properties.GetProperties().Add(descr->GetPropertyDetails().GetVariant());
            }
        }

        for (i = 0; i < properties.GetCount(); i++)
        {
            wxVariant prop(properties[i]);
            wxRichTextHTMLPropertyDescription* descr = wxRichTextHTMLPropertyDescriptionRegistry::Get()->FindDescriptionByName(prop.GetName());
            if (descr && !descr->m_htmlName.IsEmpty() && descr->GetKind() == wxRichTextHTMLPropertyDescription::Kind_XMLAttribute &&
                ((GetHTMLVersion() >= descr->GetMinHTMLVersion()) || IsDTB()))
            {
                wxString name;
                wxString value;
                if (descr->Generate((wxRichTextHTMLAdvHandler*) this, properties, prop, name, value) && ((required.Index(descr->GetDisplayName()) != wxNOT_FOUND) || !value.IsEmpty()))
                {
                    if (descr->GetName() != wxT("Language") && value != wxT("(none)"))
                    {
                        if (IsDTB())
                        {
                            // Convert epub type to class for e.g. <level1 class="chapter">
                            if (descr->GetHTMLName() == wxT("epub:type"))
                            {
                                str << wxT(" ") << wxT("class") << wxT("=\"") << value << wxT("\"");
                            }
                        }
                        else
                        {
                            str << wxT(" ") << name << wxT("=\"") << value << wxT("\"");
#if 0
                            // Doesn't work everywhere, so don't do it arbitrarily
                            if (descr->GetHTMLName() == wxT("epub:type"))
                                str << ebEpubGenerator::ARIARoleAttributeForEpubType(value);
#endif
                        }
                    }
                }
            }
        }
    }

    if (!properties.GetPropertyString(wxT("Custom attributes")).IsEmpty())
    {
        str << wxT(" ") << properties.GetPropertyString(wxT("Custom attributes"));
    }

    return str;
}

#endif

// Write box attributes, if any
bool wxRichTextHTMLAdvHandler::WriteCSSBoxAttributes(const wxRichTextHTMLOptimizations& optimizations, wxRichTextStyleSheet* sheet, wxTextOutputStream& textStream, const wxRichTextAttr& attr, const wxString& styleName, int flags, const wxString& sep, bool WXUNUSED(isInlineStyle))
{
#ifdef wxHAVE_RICHTEXT2
    if (attr.HasBackgroundColour() && (GetAllowedCharacterAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        wxString colour(attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX));
        textStream << sep << wxT("background-color: ") << colour << wxT(";");
    }

    wxTextAttrDimension width(attr.GetTextBoxAttr().GetWidth());
    wxTextAttrDimension height(attr.GetTextBoxAttr().GetHeight());

    wxTextAttrDimension minWidth(attr.GetTextBoxAttr().GetMinSize().GetWidth());
    wxTextAttrDimension minHeight(attr.GetTextBoxAttr().GetMinSize().GetHeight());

    wxTextAttrDimension maxWidth(attr.GetTextBoxAttr().GetMaxSize().GetWidth());
    wxTextAttrDimension maxHeight(attr.GetTextBoxAttr().GetMaxSize().GetHeight());

    if (attr.GetTextBoxAttr().GetLeftMargin().IsValid())
    {
        textStream << sep << wxT("margin-left: ") << GetDimension(attr.GetTextBoxAttr().GetLeftMargin()) << wxT(";");

        if (optimizations.m_widthIncludesPadding)
        {
            SubtractDimension(width, attr.GetTextBoxAttr().GetLeftMargin());
            SubtractDimension(minWidth, attr.GetTextBoxAttr().GetLeftMargin());
            SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetLeftMargin());
        }
    }

    if (attr.GetTextBoxAttr().GetTopMargin().IsValid())
    {
        textStream << sep << wxT("margin-top: ") << GetDimension(attr.GetTextBoxAttr().GetTopMargin()) << wxT(";");

        if (optimizations.m_widthIncludesPadding)
        {
            SubtractDimension(height, attr.GetTextBoxAttr().GetTopMargin());
            SubtractDimension(minHeight, attr.GetTextBoxAttr().GetTopMargin());
            SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetTopMargin());
        }
    }

    if (attr.GetTextBoxAttr().GetRightMargin().IsValid())
    {
        textStream << sep << wxT("margin-right: ") << GetDimension(attr.GetTextBoxAttr().GetRightMargin()) << wxT(";");

        if (optimizations.m_widthIncludesPadding)
        {
            SubtractDimension(width, attr.GetTextBoxAttr().GetRightMargin());
            SubtractDimension(minWidth, attr.GetTextBoxAttr().GetRightMargin());
            SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetRightMargin());
        }
    }

    if (attr.GetTextBoxAttr().GetBottomMargin().IsValid())
    {
        textStream << sep << wxT("margin-bottom: ") << GetDimension(attr.GetTextBoxAttr().GetBottomMargin()) << wxT(";");

        if (optimizations.m_widthIncludesPadding)
        {
            SubtractDimension(height, attr.GetTextBoxAttr().GetBottomMargin());
            SubtractDimension(minHeight, attr.GetTextBoxAttr().GetBottomMargin());
            SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetBottomMargin());
        }
    }

    if (optimizations.m_interpretPaddingAsBorderSpacing)
    {
        if (attr.GetTextBoxAttr().GetLeftPadding().IsValid() && attr.GetTextBoxAttr().GetTopPadding().IsValid())
        {
            textStream << sep << wxT("border-spacing: ") <<
                GetDimension(attr.GetTextBoxAttr().GetLeftPadding()) << wxT(" ") << GetDimension(attr.GetTextBoxAttr().GetTopPadding()) << wxT(";");
        }
        else if (attr.GetTextBoxAttr().GetLeftPadding().IsValid())
        {
            textStream << sep << wxT("border-spacing: ") <<
                GetDimension(attr.GetTextBoxAttr().GetLeftPadding()) << wxT(";");
        }
        else if (attr.GetTextBoxAttr().GetTopPadding().IsValid())
        {
            textStream << sep << wxT("border-spacing: ") <<
                GetDimension(attr.GetTextBoxAttr().GetTopPadding()) << wxT(";");
        }
    }
    else
    {
        if (attr.GetTextBoxAttr().GetLeftPadding().IsValid())
        {
            textStream << sep << wxT("padding-left: ") << GetDimension(attr.GetTextBoxAttr().GetLeftPadding()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(width, attr.GetTextBoxAttr().GetLeftPadding());
                SubtractDimension(minWidth, attr.GetTextBoxAttr().GetLeftPadding());
                SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetLeftPadding());
            }
        }

        if (attr.GetTextBoxAttr().GetTopPadding().IsValid())
        {
            textStream << sep << wxT("padding-top: ") << GetDimension(attr.GetTextBoxAttr().GetTopPadding()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(height, attr.GetTextBoxAttr().GetTopPadding());
                SubtractDimension(minHeight, attr.GetTextBoxAttr().GetTopPadding());
                SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetTopPadding());
            }
        }

        if (attr.GetTextBoxAttr().GetRightPadding().IsValid())
        {
            textStream << sep << wxT("padding-right: ") << GetDimension(attr.GetTextBoxAttr().GetRightPadding()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(width, attr.GetTextBoxAttr().GetRightPadding());
                SubtractDimension(minWidth, attr.GetTextBoxAttr().GetRightPadding());
                SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetRightPadding());
            }
        }

        if (attr.GetTextBoxAttr().GetBottomPadding().IsValid())
        {
            textStream << sep << wxT("padding-bottom: ") << GetDimension(attr.GetTextBoxAttr().GetBottomPadding()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(height, attr.GetTextBoxAttr().GetBottomPadding());
                SubtractDimension(minHeight, attr.GetTextBoxAttr().GetBottomPadding());
                SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetBottomPadding());
            }
        }
    }

    bool posIsRelative = false;
    if (attr.GetTextBoxAttr().GetLeft().GetPosition() != 0 || attr.GetTextBoxAttr().GetTop().GetPosition() != 0)
    {
        // Either left or top position specification will do
        wxTextBoxAttrPosition pos;
        if (attr.GetTextBoxAttr().GetLeft().GetPosition() != 0)
            pos = attr.GetTextBoxAttr().GetLeft().GetPosition();
        else
            pos = attr.GetTextBoxAttr().GetTop().GetPosition();
        if (pos == wxTEXT_BOX_ATTR_POSITION_ABSOLUTE)
            textStream << sep << wxT("position: absolute;"); // Relative to the relevant edge
        else if (pos == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
        {
            posIsRelative = true;
            if (GetAllowRelativePositions())
                textStream << sep << wxT("position: relative;"); // Relative to the parent
        }
        else if (pos == wxTEXT_BOX_ATTR_POSITION_FIXED)
            textStream << sep << wxT("position: fixed;"); // Relative to the top-level window
    }

    if (!posIsRelative || GetAllowRelativePositions())
    {
        if (attr.GetTextBoxAttr().GetLeft().IsValid())
            textStream << sep << wxT("left: ") << GetDimension(attr.GetTextBoxAttr().GetLeft()) << wxT(";");
        if (attr.GetTextBoxAttr().GetTop().IsValid())
            textStream << sep << wxT("top: ") << GetDimension(attr.GetTextBoxAttr().GetTop()) << wxT(";");
        if (attr.GetTextBoxAttr().GetRight().IsValid())
            textStream << sep << wxT("right: ") << GetDimension(attr.GetTextBoxAttr().GetRight()) << wxT(";");
        if (attr.GetTextBoxAttr().GetBottom().IsValid())
            textStream << sep << wxT("bottom: ") << GetDimension(attr.GetTextBoxAttr().GetBottom()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetLeftBorder().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("border-left-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetLeftBorder().HasWidth())
        {
            textStream << sep << wxT("border-left-width: ") << GetDimension(attr.GetTextBoxAttr().GetLeftBorder().GetWidth()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(width, attr.GetTextBoxAttr().GetLeftBorder().GetWidth());
                SubtractDimension(minWidth, attr.GetTextBoxAttr().GetLeftBorder().GetWidth());
                SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetLeftBorder().GetWidth());
            }
        }
        if (attr.GetTextBoxAttr().GetLeftBorder().HasColour())
            textStream << sep << wxT("border-left-color: ") << GetColour(attr.GetTextBoxAttr().GetLeftBorder()) << wxT(";");
        if (attr.GetTextBoxAttr().GetLeftBorder().HasStyle())
            textStream << sep << wxT("border-left-style: ") << GetStyle(attr.GetTextBoxAttr().GetLeftBorder()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetTopBorder().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("border-top-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetTopBorder().HasWidth())
        {
            textStream << sep << wxT("border-top-width: ") << GetDimension(attr.GetTextBoxAttr().GetTopBorder().GetWidth()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(height, attr.GetTextBoxAttr().GetTopBorder().GetWidth());
                SubtractDimension(minHeight, attr.GetTextBoxAttr().GetTopBorder().GetWidth());
                SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetTopBorder().GetWidth());
            }
        }
        if (attr.GetTextBoxAttr().GetTopBorder().HasColour())
            textStream << sep << wxT("border-top-color: ") << GetColour(attr.GetTextBoxAttr().GetTopBorder()) << wxT(";");
        if (attr.GetTextBoxAttr().GetTopBorder().HasStyle())
            textStream << sep << wxT("border-top-style: ") << GetStyle(attr.GetTextBoxAttr().GetTopBorder()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetRightBorder().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("border-right-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetRightBorder().HasWidth())
        {
            textStream << sep << wxT("border-right-width: ") << GetDimension(attr.GetTextBoxAttr().GetRightBorder().GetWidth()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(width, attr.GetTextBoxAttr().GetRightBorder().GetWidth());
                SubtractDimension(minWidth, attr.GetTextBoxAttr().GetRightBorder().GetWidth());
                SubtractDimension(maxWidth, attr.GetTextBoxAttr().GetRightBorder().GetWidth());
            }
        }
        if (attr.GetTextBoxAttr().GetRightBorder().HasColour())
            textStream << sep << wxT("border-right-color: ") << GetColour(attr.GetTextBoxAttr().GetRightBorder()) << wxT(";");
        if (attr.GetTextBoxAttr().GetRightBorder().HasStyle())
            textStream << sep << wxT("border-right-style: ") << GetStyle(attr.GetTextBoxAttr().GetRightBorder()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetBottomBorder().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("border-bottom-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetBottomBorder().HasWidth())
        {
            textStream << sep << wxT("border-bottom-width: ") << GetDimension(attr.GetTextBoxAttr().GetBottomBorder().GetWidth()) << wxT(";");

            if (optimizations.m_widthIncludesPadding)
            {
                SubtractDimension(height, attr.GetTextBoxAttr().GetBottomBorder().GetWidth());
                SubtractDimension(minHeight, attr.GetTextBoxAttr().GetBottomBorder().GetWidth());
                SubtractDimension(maxHeight, attr.GetTextBoxAttr().GetBottomBorder().GetWidth());
            }
        }
        if (attr.GetTextBoxAttr().GetBottomBorder().HasColour())
            textStream << sep << wxT("border-bottom-color: ") << GetColour(attr.GetTextBoxAttr().GetBottomBorder()) << wxT(";");
        if (attr.GetTextBoxAttr().GetBottomBorder().HasStyle())
            textStream << sep << wxT("border-bottom-style: ") << GetStyle(attr.GetTextBoxAttr().GetBottomBorder()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetLeftOutline().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("outline-left-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetLeftOutline().HasWidth())
            textStream << sep << wxT("outline-left-width: ") << GetDimension(attr.GetTextBoxAttr().GetLeftOutline().GetWidth()) << wxT(";");
        if (attr.GetTextBoxAttr().GetLeftOutline().HasColour())
            textStream << sep << wxT("outline-left-color: ") << GetColour(attr.GetTextBoxAttr().GetLeftOutline()) << wxT(";");
        if (attr.GetTextBoxAttr().GetLeftOutline().HasStyle())
            textStream << sep << wxT("outline-left-style: ") << GetStyle(attr.GetTextBoxAttr().GetLeftOutline()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetTopOutline().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("outline-top-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetTopOutline().HasWidth())
            textStream << sep << wxT("outline-top-width: ") << GetDimension(attr.GetTextBoxAttr().GetTopOutline().GetWidth()) << wxT(";");
        if (attr.GetTextBoxAttr().GetTopOutline().HasColour())
            textStream << sep << wxT("outline-top-color: ") << GetColour(attr.GetTextBoxAttr().GetTopOutline()) << wxT(";");
        if (attr.GetTextBoxAttr().GetTopOutline().HasStyle())
            textStream << sep << wxT("outline-top-style: ") << GetStyle(attr.GetTextBoxAttr().GetTopOutline()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetRightOutline().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("outline-right-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetRightOutline().HasWidth())
            textStream << sep << wxT("outline-right-width: ") << GetDimension(attr.GetTextBoxAttr().GetRightOutline().GetWidth()) << wxT(";");
        if (attr.GetTextBoxAttr().GetRightOutline().HasColour())
            textStream << sep << wxT("outline-right-color: ") << GetColour(attr.GetTextBoxAttr().GetRightOutline()) << wxT(";");
        if (attr.GetTextBoxAttr().GetRightOutline().HasStyle())
            textStream << sep << wxT("outline-right-style: ") << GetStyle(attr.GetTextBoxAttr().GetRightOutline()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().GetBottomOutline().GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
    {
        // Assume none
        //textStream << sep << wxT("outline-bottom-style: none;");
    }
    else
    {
        if (attr.GetTextBoxAttr().GetBottomOutline().HasWidth())
            textStream << sep << wxT("outline-bottom-width: ") << GetDimension(attr.GetTextBoxAttr().GetBottomOutline().GetWidth()) << wxT(";");
        if (attr.GetTextBoxAttr().GetBottomOutline().HasColour())
            textStream << sep << wxT("outline-bottom-color: ") << GetColour(attr.GetTextBoxAttr().GetBottomOutline()) << wxT(";");
        if (attr.GetTextBoxAttr().GetBottomOutline().HasStyle())
            textStream << sep << wxT("outline-bottom-style: ") << GetStyle(attr.GetTextBoxAttr().GetBottomOutline()) << wxT(";");
    }

    if (attr.GetTextBoxAttr().HasFloatMode())
    {
        if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
            textStream << sep << wxT("float: left;");
        else if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            textStream << sep << wxT("float: right;");
#if 0
        // I don't think we need to do this, do we? It should be assumed.
        else if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_NONE)
            textStream << sep << wxT("float: none;");
#endif
    }

    // This usually refers to the child element relative to the parent, whereas in wxRTC, it refers to the content.
    // Not sure how to fix that for text boxes, except to generate an extra div that's vertically aligned.
    // Need it for table cells... since there it works as expected.
#if 1
    if (attr.GetTextBoxAttr().HasVerticalAlignment())
    {
        if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
            textStream << sep << wxT("vertical-align: middle;");
        else if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
            textStream << sep << wxT("vertical-align: bottom;");
        else if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP)
            textStream << sep << wxT("vertical-align: top;");
    }
#endif

    if (width.IsValid())
        textStream << sep << wxT("width: ") << GetDimension(width) << wxT(";");
    if (height.IsValid())
        textStream << sep << wxT("height: ") << GetDimension(height) << wxT(";");

    if (minWidth.IsValid())
        textStream << sep << wxT("min-width: ") << GetDimension(minWidth) << wxT(";");
    if (minHeight.IsValid())
        textStream << sep << wxT("min-height: ") << GetDimension(minHeight) << wxT(";");

    // Maximum size is not supported by Amazon Kindle
    if (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
    {
        if (maxWidth.IsValid())
            textStream << sep << wxT("max-width: ") << GetDimension(maxWidth) << wxT(";");
        if (maxHeight.IsValid())
            textStream << sep << wxT("max-height: ") << GetDimension(maxHeight) << wxT(";");
    }

    if (attr.GetTextBoxAttr().HasClearMode())
    {
        if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_LEFT)
            textStream << sep << wxT("clear: left;");
        else if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_RIGHT)
            textStream << sep << wxT("clear: right;");
        else if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_BOTH)
            textStream << sep << wxT("clear: both;");
        else if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_NONE)
            textStream << sep << wxT("clear: none;");
    }

    if (attr.GetTextBoxAttr().HasCollapseBorders())
    {
        if (attr.GetTextBoxAttr().GetCollapseBorders() == wxTEXT_BOX_ATTR_COLLAPSE_FULL)
            textStream << sep << wxT("border-collapse: collapse; border-spacing: 0;");
    }

    if (attr.GetTextBoxAttr().HasWhitespaceMode())
    {
        if (attr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_NORMAL)
            textStream << sep << wxT("white-space: normal;");
        else if (attr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_NO_WRAP)
            textStream << sep << wxT("white-space: nowrap;");
        else if (attr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED)
            textStream << sep << wxT("white-space: pre;");
        else if (attr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED_LINE)
            textStream << sep << wxT("white-space: pre-line;");
        else if (attr.GetTextBoxAttr().GetWhitespaceMode() == wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED_WRAP)
            textStream << sep << wxT("white-space: pre-wrap;");
    }

    if (attr.GetTextBoxAttr().HasCornerRadius())
    {
        textStream << sep << wxT("border-radius: ") << GetDimension(attr.GetTextBoxAttr().GetCornerRadius()) << wxT(";");
    }

#if wxRICHTEXT_USE_SHADOW
    if (attr.GetTextBoxAttr().GetShadow().IsValid())
    {
        wxString shadow(wxT("box-shadow: "));
        if (attr.GetTextBoxAttr().GetShadow().GetOffsetX().IsValid())
            shadow << GetDimension(attr.GetTextBoxAttr().GetShadow().GetOffsetX());
        else
            shadow << wxT("0px");
        shadow << wxT(" ");

        if (attr.GetTextBoxAttr().GetShadow().GetOffsetY().IsValid())
            shadow << GetDimension(attr.GetTextBoxAttr().GetShadow().GetOffsetY());
        else
            shadow << wxT("0px");

        if (attr.GetTextBoxAttr().GetShadow().GetBlurDistance().IsValid())
            shadow << wxT(" ") << GetDimension(attr.GetTextBoxAttr().GetShadow().GetBlurDistance());
        else if (attr.GetTextBoxAttr().GetShadow().GetSpread().IsValid() || attr.GetTextBoxAttr().GetShadow().HasColour())
        {
            shadow << wxT(" ") << wxT("0px");
        }

        if (attr.GetTextBoxAttr().GetShadow().GetSpread().IsValid())
            shadow << wxT(" ") << GetDimension(attr.GetTextBoxAttr().GetShadow().GetSpread());
        else if (attr.GetTextBoxAttr().GetShadow().HasColour())
        {
            shadow << wxT(" 0px");
        }

        if (attr.GetTextBoxAttr().GetShadow().HasColour())
        {
            wxColour shadowColour = attr.GetTextBoxAttr().GetShadow().GetColour();
            if (attr.GetTextBoxAttr().GetShadow().GetOpacity().IsValid())
            {
                // Let's pretend our background is always white. Calculate a colour value
                // from this and the opacity.
                double p = attr.GetTextBoxAttr().GetShadow().GetOpacity().GetValue() / 100.0;
                shadowColour.Set((1.0 - p)*255 + p*shadowColour.Red(), (1.0 - p)*255 + p*shadowColour.Green(), (1.0 - p)*255 + p*shadowColour.Blue());
            }
            shadow << wxT(" ") << shadowColour.GetAsString(wxC2S_HTML_SYNTAX);
        }

        textStream << sep << shadow << wxT(";");
    }
#endif

#endif

#ifdef wxHAVE_RICHTEXT2
    if (!styleName.IsEmpty() && sheet)
        WriteCSSExtraPropertiesWithMerging(CLASSINFO(wxRichTextBoxStyleDefinition), sheet, styleName, textStream, flags, sep);
#endif

    return true;
}

// Write a CSS file with the given styles
bool wxRichTextHTMLAdvHandler::WriteCSS(wxTextOutputStream& textStream, wxRichTextStyleSheet* sheet)
{
    wxRichTextAttr defaultStyle;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextStyleSheetDefaults sheetDefaults(sheet);
    sheetDefaults.ApplyDefaults(defaultStyle);
#endif

    bool kf7Compat = HasAnyKF7Compatibility();

    // Zeroing the margins causes interparagraph spacing problems for iPhone, iPad Kindle versions
    // 2013-12-25: Try with the reset now as customer reports too much margin without the reset.
    // Now we don't need the separate KF8 margin calculation in WriteCSSParagraphAttributes.
    //if (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
    //textStream << wxT("@charset \"UTF-8\";\n\n");
    if (!IsDTB())
    {
        if (!GetUseDefaultListIndentation())
            textStream << wxT("ul, ol { margin:0em; padding:0em; }\n");

        // Reset cell defaults to match Jutoh defaults
        textStream << wxT("th, td { vertical-align:top; text-align:left; }\n\n");
    }

    // Experimental
    // Turned back on 2018-03-16 since used if outputting SVGs
#if 1 // def __WXDEBUG__
    if (kf7Compat && HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
    {
        textStream << wxT("@media amzn-mobi {\n\
.kf8only { display: none; }\n\
.kf7only { display: inline; }\n\
}\n\
\n\
@media not amzn-mobi {\n\
.kf8only { display: inline; }\n\
.kf7only { display: none; }\n\
}\n\n");
    }
#endif

    // Write custom CSS. Apparently it's important that this comes after the above CSS.
    if (sheet->GetDescription().Find(wxT("|")) != wxNOT_FOUND)
        textStream << sheet->GetDescription().AfterLast(wxT('|')) << wxT("\n\n");

#ifdef wxHAVE_RICHTEXT2
    // Extra global CSS generated by the application
    wxString extraCSS = sheet->GetProperties().GetPropertyString(wxT("ExtraCSS"));
    if (!extraCSS.IsEmpty())
        textStream << extraCSS;
#endif

    if (m_overrideHeadingStyles && !m_headingStylePrefix.IsEmpty())
    {
        int i;
        for (i = 1; i <= 6; i++)
        {
            wxString headingHTML = wxString::Format(wxT("h%d"), i);
            wxString headingStyle = wxString::Format(wxT("%s %d"), m_headingStylePrefix.c_str(), i);

            wxRichTextParagraphStyleDefinition* def = sheet->FindParagraphStyle(headingStyle);
            if (def)
            {
                wxString descr = def->GetDescription();
                wxString customCSS;
                if (descr.Find(wxT("|")) != wxNOT_FOUND)
                    customCSS = descr.AfterLast(wxT('|'));

                if (!customCSS.IsEmpty())
                {
                    // Remove the usual name
                    int idx = customCSS.Find(wxT("{"));
                    if (idx > 0)
                        customCSS = customCSS.Mid(idx-1);
                    textStream << headingHTML << customCSS << wxT("\n");
                }
                else
                {
                    wxRichTextAttr a = def->GetStyleMergedWithBase(sheet);

                    // 2016-06-25: override any possible heading defaults if we don't
                    // define them in the attributes
                    wxRichTextAttr attr;
                    attr.SetFontStyle(wxFONTSTYLE_NORMAL);
                    attr.SetFontWeight(wxFONTWEIGHT_NORMAL);
                    attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
                    attr.SetParagraphSpacingAfter(0);
                    attr.SetParagraphSpacingBefore(0);

                    // Apply a default style defined in the style sheet, if any.
					// But only if it wasn't a list paragraph that we constructed
					// since we don't want to override the ListItem attributes,
					// e.g. with a font name from the defaults.
					if (def->GetName().Find(wxT("ListParagraph")) == wxNOT_FOUND)
						attr.Apply(defaultStyle);

                    attr.Apply(a);

                    // If we have MOBI and KF8, first do the old-fashioned MOBI.
                    // Then, if necessary, create a KF8 version.
                    long oldFlags = GetFlags();

                    if (kf7Compat)
                        SetFlags(oldFlags & ~wxRICHTEXT_HANDLER_KF8);

                    wxString str;
                    {
                        wxStringOutputStream strStream(& str);
                        wxTextOutputStream textStream2(strStream);
                        textStream2.SetMode(wxEOL_UNIX);

                        textStream2 << headingHTML << wxT(" {");

                        WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true);
                        WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                        textStream2 << wxT("\n}\n\n");
                    }

                    textStream << str;

                    if (kf7Compat && oldFlags & wxRICHTEXT_HANDLER_KF8)
                    {
                        SetFlags(oldFlags);
                        wxString str2;
                        {
                            wxStringOutputStream strStream(& str2);
                            wxTextOutputStream textStream2(strStream);
                            textStream2.SetMode(wxEOL_UNIX);

                            textStream2 << headingHTML << wxT(" {");

                            WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true);
                            WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                            textStream2 << wxT("\n}\n\n");
                        }

                        if (str2 != str)
                        {
                            textStream << wxT("@media amzn-kf8\n{\n");
                            textStream << str2;
                            textStream << wxT("}\n\n");
                        }

                        SetFlags(oldFlags);
                    }
                }
            }
        }
    }

    if (IsDTB())
    {
        // TODO: maybe some standard CSS for book, front matter and so on.
    }
    else
    {
        if (m_widowControl != -1 || m_orphanControl != -1)
        {
            textStream << wxT("body { ");
            if (m_widowControl != -1)
                textStream << wxT("widows: ") << m_widowControl << wxT("; ");
            if (m_orphanControl != -1)
                textStream << wxT("orphans: ") << m_orphanControl << wxT("; ");
            textStream << wxT("}\n\n");
        }

        // Write page with styles if necessary
        if (!m_leftMargin.IsEmpty() || !m_rightMargin.IsEmpty() || !m_topMargin.IsEmpty() || !m_bottomMargin.IsEmpty())
        {
#if 0
            textStream << wxT("body { ");
#else
            textStream << wxT("@page { ");
#endif
            if (!m_leftMargin.IsEmpty())
                textStream << wxT("margin-left: ") << m_leftMargin << wxT("; ");
            if (!m_rightMargin.IsEmpty())
                textStream << wxT("margin-right: ") << m_rightMargin << wxT("; ");
            if (!m_topMargin.IsEmpty())
                textStream << wxT("margin-top: ") << m_topMargin << wxT("; ");
            if (!m_bottomMargin.IsEmpty())
                textStream << wxT("margin-bottom: ") << m_bottomMargin << wxT("; ");
            textStream << wxT(" }\n\n");
        }
    }

    if (!GetBodyCSS().IsEmpty())
    {
        textStream << GetBodyCSS() << wxT("\n\n");
    }

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);

        wxString descr = def->GetDescription();
        wxString customCSS;
        if (descr.Find(wxT("|")) != wxNOT_FOUND)
            customCSS = descr.AfterLast(wxT('|'));

        if (!customCSS.IsEmpty())
        {
            if ((descr.Find(wxT("{")) == wxNOT_FOUND) || (descr.Find(wxT(".")) == wxNOT_FOUND))
                textStream << wxT("/* ERROR: style ") << def->GetName() << wxT(" has no dot or curly bracket, so not emitting. */\n\n");
            else
                textStream << customCSS << wxT("\n");
        }
        else
        {
            bool notSeenBefore = false;
            wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("P_"), & notSeenBefore);
            if (PruningUnusedStyles() && notSeenBefore)
            {
                // Skip
            }
            else
            {
                wxRichTextAttr attr;

				// Apply a default style defined in the style sheet, if any.
				// But only if it wasn't a list paragraph that we constructed
				// since we don't want to override the ListItem attributes,
				// e.g. with a font name from the defaults.
				if (def->GetName().Find(wxT("ListParagraph")) == wxNOT_FOUND)
					attr = defaultStyle;
                attr.Apply(def->GetStyleMergedWithBase(sheet));

                // If we have MOBI and KF8, first do the old-fashioned MOBI.
                // Then, if necessary, create a KF8 version.
                long oldFlags = GetFlags();

                if (kf7Compat)
                    SetFlags(oldFlags & ~wxRICHTEXT_HANDLER_KF8);
                    
                double fontScale = 0.0;
                if (RichTextUtilities::HasDefinitionProperty(def, wxT("font-scale")))
                    fontScale = RichTextUtilities::GetDefinitionPropertyDouble(def, wxT("font-scale"));

                wxArrayString selectors; // selectors to actually write

#ifdef wxHAVE_RICHTEXT2
                if (GetWriteSelectors())
                {
                    int level;
                    if (def->GetProperties().HasProperty(wxT("UseListSelector")))
                        selectors.Add(wxT("li"));
                    if (def->GetProperties().HasProperty(wxT("UseHeadingSelector")) || (IsHeadingStyle(def->GetName(), level)))
                        //selectors.Add(wxT("h"));
                    {
                        int s;
                        for (s = 1; s <= 6; s++)
                        {
                            selectors.Add(wxString::Format(wxT("h%d"), s));
                        }
                        //selectors.Add(wxT("h1,h2,h3,h4,h5,h6"));
                    }
                    if (GetUseDivForParagraphs() || def->GetProperties().HasProperty(wxT("UseDivSelector")))
                        selectors.Add(wxT("div"));
                    if (def->GetProperties().HasProperty(wxT("UseParagraphSelector")) || (selectors.GetCount() == 0))
                        selectors.Add(wxT("p"));
                }
#endif
                if (selectors.GetCount() == 0)
                    selectors.Add(wxEmptyString);
                    
                wxString str;
                {
                    wxStringOutputStream strStream(& str);
                    wxTextOutputStream textStream2(strStream);
                    textStream2.SetMode(wxEOL_UNIX);
#if 1
                    size_t i;
                    for (i = 0; i < selectors.GetCount(); i++)
                    {
                        wxString selector(selectors[i]);
                        textStream2 << selector << wxT(".") << name;
                        if (i < (selectors.GetCount()-1))
                            textStream2 << wxT(", ");
                    }
                            
                    textStream2 << wxT(" {");

                    WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true, wxT("\n"), -1, false, fontScale);
                    WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                    textStream2 << wxT("\n}\n\n");

                    // Extra CSS generated by the application
                    wxString extraCSS = def->GetProperties().GetPropertyString(wxT("ExtraCSS"));
                    if (!extraCSS.IsEmpty())
                    {
                        for (i = 0; i < selectors.GetCount(); i++)
                        {
                            wxString selector(selectors[i]);
                            selector << wxT(".") << name;

                            wxString extraCSS2(extraCSS);
                            extraCSS2.Replace(wxT("$CLASSNAME$"), selector);
                            textStream2 << extraCSS2;
                        }
                    }
#else
                    size_t i;
                    for (i = 0; i < selectors.GetCount(); i++)
                    {
                        wxString selector(selectors[i]);
                        textStream2 << selector << wxT(".") << name << wxT(" {");

                        WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true, wxT("\n"), -1, false, fontScale);
                        WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                        textStream2 << wxT("\n}\n\n");
                    }
#endif
                }

                textStream << str;

                if (kf7Compat && oldFlags & wxRICHTEXT_HANDLER_KF8)
                {
                    SetFlags(oldFlags);
                    wxString str2;
                    {
                        wxStringOutputStream strStream(& str2);
                        wxTextOutputStream textStream2(strStream);
                        textStream2.SetMode(wxEOL_UNIX);

#if 1
                        size_t i;
                        for (i = 0; i < selectors.GetCount(); i++)
                        {
                            wxString selector(selectors[i]);
                            textStream2 << selector << wxT(".") << name;
                            if (i < (selectors.GetCount()-1))
                                textStream2 << wxT(", ");
                        }

                        textStream2 << wxT(" {");

                        WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true, wxT("\n"), -1, false, fontScale);
                        WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                        textStream2 << wxT("\n}\n\n");

#ifdef wxHAVE_RICHTEXT2
                        // Extra CSS generated by the application
                        wxString extraCSS = def->GetProperties().GetPropertyString(wxT("ExtraCSS"));
                        if (!extraCSS.IsEmpty())
                        {
                            for (i = 0; i < selectors.GetCount(); i++)
                            {
                                wxString selector(selectors[i]);
                                selector << wxT(".") << name;

                                wxString extraCSS2(extraCSS);
                                extraCSS2.Replace(wxT("$CLASSNAME$"), selector);
                                textStream2 << extraCSS2;
                            }
                        }
#endif


#else
                        size_t i;
                        for (i = 0; i < selectors.GetCount(); i++)
                        {
                            wxString selector(selectors[i]);
                            textStream2 << selector << wxT(".") << name << wxT(" {");

                            WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), true, wxT("\n"), -1, false, fontScale);
                            WriteCSSParagraphAttributes(sheet, textStream2, attr, def->GetName(), GetFlags());

                            textStream2 << wxT("\n}\n\n");
                        }
#endif
                    }

                    if (str2 != str)
                    {
                        textStream << wxT("@media amzn-kf8\n{\n");
                        textStream << str2;
                        textStream << wxT("}\n\n");
                    }

                    SetFlags(oldFlags);
                }
            }
        }
    }

    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);

        bool notSeenBefore = false;
        wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("C_"), & notSeenBefore);
        wxString descr = def->GetDescription();
        wxString customCSS;
        if (descr.Find(wxT("|")) != wxNOT_FOUND)
            customCSS = descr.AfterLast(wxT('|'));

        if (!customCSS.IsEmpty())
            textStream << customCSS << wxT("\n");
        else
        {
            if (PruningUnusedStyles() && notSeenBefore)
            {
                // Skip
            }
            else
            {
                wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);
                
                // If we have MOBI and KF8, first do the old-fashioned MOBI.
                // Then, if necessary, create a KF8 version.
                long oldFlags = GetFlags();
                if (kf7Compat)
                    SetFlags(oldFlags & ~wxRICHTEXT_HANDLER_KF8);

                wxString str;
                {
                    wxStringOutputStream strStream(& str);
                    wxTextOutputStream textStream2(strStream);
                    textStream2.SetMode(wxEOL_UNIX);
                
                    textStream2 << wxT(".") << name << wxT(" {");
                    WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), false);
                    textStream2 << wxT("\n}\n\n");
                }
                textStream << str;
                
                if (kf7Compat && oldFlags & wxRICHTEXT_HANDLER_KF8)
                {
                    SetFlags(oldFlags);

                    wxString str2;
                    {
                        wxStringOutputStream strStream(& str2);
                        wxTextOutputStream textStream2(strStream);
                        textStream2.SetMode(wxEOL_UNIX);
                        
                        textStream2 << wxT(".") << name << wxT(" {");
                        WriteCSSCharacterAttributes(sheet, textStream2, attr, def->GetName(), false);
                        textStream2 << wxT("\n}\n\n");
                    }

                    if (str2 != str)
                    {
                        textStream << wxT("@media amzn-kf8\n{\n");
                        textStream << str2;
                        textStream << wxT("}\n\n");
                    }

                    SetFlags(oldFlags);
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Extra CSS generated by the application
        wxString extraCSS = def->GetProperties().GetPropertyString(wxT("ExtraCSS"));
        if (!extraCSS.IsEmpty())
        {
            extraCSS.Replace(wxT("$CLASSNAME$"), name);
            textStream << extraCSS;
        }
#endif
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);

        wxString descr = def->GetDescription();
        wxString customCSS;
        if (descr.Find(wxT("|")) != wxNOT_FOUND)
            customCSS = descr.AfterLast(wxT('|'));

        if (!customCSS.IsEmpty())
            textStream << customCSS << wxT("\n");
        else
        {
            bool notSeenBefore = false;
            wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"), & notSeenBefore);
            if (PruningUnusedStyles() && notSeenBefore)
            {
                // Skip
            }
            else
            {            
                wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);

                textStream << wxT(".") << name << wxT(" {");
            
                wxRichTextHTMLOptimizations optimizations;
                if (def->GetProperties().HasProperty(wxT("InterpretPaddingAsBorderSpacing")) && def->GetProperties().GetPropertyBool(wxT("InterpretPaddingAsBorderSpacing")))
                    optimizations.m_interpretPaddingAsBorderSpacing = true;

                // Don't subtract padding from width and height if the box style will be used for images.
                // Images do NOT include padding in the size so size should be untouched.
                optimizations.m_widthIncludesPadding = (!def->GetProperties().HasProperty(wxT("ImageUseCount")) || (def->GetProperties().GetPropertyLong(wxT("ImageUseCount")) == 0));

                WriteCSSBoxAttributes(optimizations, sheet, textStream, attr, def->GetName());
            
                textStream << wxT("\n}\n\n");
            }
        }
    }
#endif

#ifdef wxHAVE_RICHTEXT2
    if (GetWriteSelectors())
        RemoveSelectorIndications(sheet);
#endif

    return true;
}

// Get the CSS for a paragraph definition (paragraph and character attributes)
wxString wxRichTextHTMLAdvHandler::GetCSSForParagraphStyle(wxRichTextParagraphStyleDefinition* def, wxRichTextStyleSheet* sheet)
{
    wxString str;

    {
        wxStringOutputStream strStream(& str);
        wxTextOutputStream stream(strStream);
        
        wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);

        wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("P_"));
        
        stream << wxT(".") << name << wxT(" {");
        
        WriteCSSCharacterAttributes(sheet, stream, attr, def->GetName(), true);
        WriteCSSParagraphAttributes(sheet, stream, attr, def->GetName());
        
        stream << wxT("\n}\n");
    }

    return str;
}

// Get the CSS for a character definition (character attributes)
wxString wxRichTextHTMLAdvHandler::GetCSSForCharacterStyle(wxRichTextCharacterStyleDefinition* def, wxRichTextStyleSheet* sheet)
{
    wxString str;

    {
        wxStringOutputStream strStream(& str);
        wxTextOutputStream stream(strStream);
        
        wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);
        
        wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("C_"));
        
        stream << wxT(".") << name << wxT(" {");
        
        WriteCSSCharacterAttributes(sheet, stream, attr, def->GetName(), false);
        
        stream << wxT("\n}\n");
    }

    return str;
}

#ifdef wxHAVE_RICHTEXT2
// Get the CSS for a box style definition (box attributes)
wxString wxRichTextHTMLAdvHandler::GetCSSForBoxStyle(wxRichTextBoxStyleDefinition* def, wxRichTextStyleSheet* sheet)
{
    wxString str;

    {
        wxStringOutputStream strStream(& str);
        wxTextOutputStream stream(strStream);
        
        wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);
        
        wxString name = RichTextStyleToHTMLStyleName(def->GetName(), wxT("B_"));
        
        stream << wxT(".") << name << wxT(" {");
        
        wxRichTextHTMLOptimizations optimizations;
        if (def->GetProperties().HasProperty(wxT("InterpretPaddingAsBorderSpacing")) && def->GetProperties().GetPropertyBool(wxT("InterpretPaddingAsBorderSpacing")))
            optimizations.m_interpretPaddingAsBorderSpacing = true;
        WriteCSSBoxAttributes(optimizations, sheet, stream, attr, def->GetName(), 0, wxT("\n"), false);
        
        stream << wxT("\n}\n");
    }

    return str;
}

// Get the string for the attribute(s)
wxString wxRichTextHTMLAdvHandler::GetBoxCSS(const wxRichTextAttr& attr, bool isImage)
{
    wxString str;
    {
        wxStringOutputStream cssStream(& str);
        wxTextOutputStream cssTextStream(cssStream);
        wxRichTextHTMLOptimizations optimizations;
        optimizations.m_widthIncludesPadding = !isImage;

        WriteCSSBoxAttributes(optimizations, NULL, cssTextStream, attr, attr.GetTextBoxAttr().GetBoxStyleName(), 0, wxT(" "), true);
    }

    return str;
}

// Get the string for the attribute(s)
wxString wxRichTextHTMLAdvHandler::GetCharacterCSS(const wxRichTextAttr& attr)
{
    wxString str;
    {
        wxStringOutputStream cssStream(& str);
        wxTextOutputStream cssTextStream(cssStream);
        wxRichTextHTMLOptimizations optimizations;

        WriteCSSCharacterAttributes(m_buffer->GetStyleSheet(), cssTextStream, attr, wxEmptyString, false, wxT(" "), -1, true);
    }

    return str;
}

// Get the string for the attribute(s)
wxString wxRichTextHTMLAdvHandler::GetParagraphCSS(const wxRichTextAttr& attr)
{
    wxString str;
    {
        wxStringOutputStream cssStream(& str);
        wxTextOutputStream cssTextStream(cssStream);
        wxRichTextHTMLOptimizations optimizations;

        WriteCSSParagraphAttributes(m_buffer->GetStyleSheet(), cssTextStream, attr, wxEmptyString, 0 /* don't specify defaults */, wxT(" "), true);
    }

    return str;
}

// Remove any indications to write selector
void wxRichTextHTMLAdvHandler::RemoveSelectorIndications(wxRichTextStyleSheet* sheet)
{
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        def->GetProperties().Remove(wxT("UseHeadingSelector"));
        def->GetProperties().Remove(wxT("UseParagraphSelector"));
        def->GetProperties().Remove(wxT("UseListSelector"));
        def->GetProperties().Remove(wxT("UseDivSelector"));
    }
}

#endif

// Find special prefix, if any
wxString wxRichTextHTMLAdvHandler::GetHTMLStyleNamePrefix(const wxString& htmlStyle)
{
    wxString htmlStyle1(htmlStyle);
    if (htmlStyle1.Length() > 1 && htmlStyle1[0] == wxT('.'))
        htmlStyle1 = htmlStyle1.Mid(1);
    wxString prefix;
    if (htmlStyle1.Find(wxT("P_")) == 0)
        prefix = wxT("P_");
    else if (htmlStyle1.Find(wxT("C_")) == 0)
        prefix = wxT("C_");
#ifdef wxHAVE_RICHTEXT2
    else if (htmlStyle1.Find(wxT("B_")) == 0)
        prefix = wxT("B_");
#endif
    return prefix;
}

// Deduce prefix
wxString wxRichTextHTMLAdvHandler::HTMLStyleToRichTextStyleName(const wxString& htmlStyle)
{
    wxString prefix = GetHTMLStyleNamePrefix(htmlStyle);
    return HTMLStyleToRichTextStyleName(htmlStyle, prefix);
}

// HTML style to rich text style
wxString wxRichTextHTMLAdvHandler::HTMLStyleToRichTextStyleName(const wxString& htmlStyle, const wxString& prefix)
{
    wxString richTextStyle = htmlStyle;
    if (richTextStyle.Length() > 1 && richTextStyle[0] == wxT('.'))
        richTextStyle = richTextStyle.Mid(1);

    if (richTextStyle.Find(prefix) == 0)
        richTextStyle = richTextStyle.Mid(prefix.Length());

    richTextStyle.Replace(wxT("_And_"), wxT("+"));

    richTextStyle.Replace(wxT("_COMMA_"),       wxT(","));
    richTextStyle.Replace(wxT("_STOP_"),        wxT("."));
    richTextStyle.Replace(wxT("_SEMICOLON_"),   wxT(";"));
    richTextStyle.Replace(wxT("_COLON_"),       wxT(":"));
    richTextStyle.Replace(wxT("_HASH_"),        wxT("#"));
    richTextStyle.Replace(wxT("_OPENPAR_"),    wxT("("));
    richTextStyle.Replace(wxT("_CLOSEPAR_"),   wxT(")"));
    richTextStyle.Replace(wxT("_OPENSQ_"),      wxT("["));
    richTextStyle.Replace(wxT("_CLOSESQ_"),     wxT("]"));
    richTextStyle.Replace(wxT("_OPENCURLY_"),   wxT("{"));
    richTextStyle.Replace(wxT("_OPENCURLY_"),   wxT("}"));
    richTextStyle.Replace(wxT("_PIPE_"),        wxT("|"));
    richTextStyle.Replace(wxT("_PERCENT_"),     wxT("%"));
    richTextStyle.Replace(wxT("_STAR_"),        wxT("*"));
    richTextStyle.Replace(wxT("_DOLLAR_"),      wxT("$"));
    richTextStyle.Replace(wxT("_AMPERSAND_"),   wxT("&"));
    richTextStyle.Replace(wxT("_DOUBLEQUOTE_"), wxT("\""));
    richTextStyle.Replace(wxT("_SINGLEQUOTE_"), wxT("'"));
    richTextStyle.Replace(wxT("_SLASH_"),       wxT("/"));
    richTextStyle.Replace(wxT("_BACKSLASH_"),   wxT("\\"));
    richTextStyle.Replace(wxT("_AT_"),          wxT("@"));
    richTextStyle.Replace(wxT("_TILDE_"),       wxT("~"));
    richTextStyle.Replace(wxT("_LT_"),          wxT("<"));
    richTextStyle.Replace(wxT("_GT_"),          wxT(">"));
    richTextStyle.Replace(wxT("_QUERY_"),       wxT("?"));
    richTextStyle.Replace(wxT("_EXCLAMATION_"), wxT("!"));

    richTextStyle.Replace(wxT("_"),             wxT(" "));
    return richTextStyle;
}

// Rich text style to HTML style name
wxString wxRichTextHTMLAdvHandler::RichTextStyleToHTMLStyleName(const wxString& richTextStyle, const wxString& prefix, bool* notSeenBefore)
{
    if (notSeenBefore)
        (*notSeenBefore) = false;
    
    wxString htmlStyle = richTextStyle;
    htmlStyle.Replace(wxT(" "), wxT("_"));

    // Try not to keep adding P_... etc.
    // Actually, this is a bad idea since we could get clashing names.
    // So don't.
#if 0
    if ((htmlStyle.Lower().Find(prefix.Lower()) == 0) && (htmlStyle.Length() > prefix.Length()) && !AbbreviatingStyleNames())
        htmlStyle = prefix + htmlStyle.Mid(prefix.Length());
    else
#endif
        htmlStyle = prefix + htmlStyle;

    if (AbbreviatingStyleNames())
    {
        wxString prefix2(prefix);
        prefix2.Replace(wxT("_"), wxEmptyString);

        // Yes, the original prefix + richTextStyle, and not prefix2 + richTextStyle.
        wxString key = htmlStyle;
        wxString shortName;
        wxRichTextStringHashMap::iterator entry = sm_abbreviatedStyleHashMap->find(key);
        if (entry == sm_abbreviatedStyleHashMap->end())
        {
            if (prefix2 == wxT("C"))
            {
                shortName = wxString::Format(wxT("%s%d"), prefix2.c_str(), sm_characterStyleCounter);
                sm_characterStyleCounter ++;
            }
            else
            {
                shortName = wxString::Format(wxT("%s%d"), prefix2.c_str(), sm_paragraphStyleCounter);
                sm_paragraphStyleCounter ++;
            }

            (*sm_abbreviatedStyleHashMap)[key] = shortName;
            if (notSeenBefore)
                (*notSeenBefore) = true;
        }
        else
        {
            shortName = entry->second;
        }

        return shortName;
    }
    else if (PruningUnusedStyles())
    {
        wxString key = htmlStyle;
        wxRichTextStringHashMap::iterator entry = sm_abbreviatedStyleHashMap->find(key);
        if (entry == sm_abbreviatedStyleHashMap->end())
        {
            (*sm_abbreviatedStyleHashMap)[key] = key;
            if (notSeenBefore)
                (*notSeenBefore) = true;
        }
    }

    htmlStyle = RichTextUtilities::EnsureValidCSSName(htmlStyle);

    return htmlStyle;
}

// Rich text style to HTML style name - no other processing
wxString wxRichTextHTMLAdvHandler::DoRichTextStyleToHTMLStyleName(const wxString& richTextStyle, const wxString& prefix)
{
    wxString htmlStyle = richTextStyle;
    htmlStyle.Replace(wxT(" "), wxT("_"));
    htmlStyle = RichTextUtilities::EnsureValidCSSName(prefix + htmlStyle);

    return htmlStyle;
}

// Use level info if possible
bool wxRichTextHTMLAdvHandler::IsHeadingStyle(const wxString& styleName, int& headingLevel)
{
    wxRichTextAttr attr;
    return IsHeadingStyle(attr, styleName, headingLevel);
}

// Parse Heading 1 -> h1 etc
bool wxRichTextHTMLAdvHandler::IsHeadingStyle(const wxRichTextAttr& attr, const wxString& styleName, int& headingLevel)
{
    if (GetStyleMapping().GetCount() > 0)
    {
        size_t i;
        for (i = 0; i < GetStyleMapping().GetCount(); i++)
        {
            wxRichTextHTMLStyleMappingItem& item = GetStyleMapping()[i];
            if (!item.m_match)
                item.m_match = new wxStringMatch(item.m_styleName);
            if (item.m_match->Matches(styleName) && item.m_level > 0)
            {
                headingLevel = item.m_level;
                return true;
            }
        }
    }

    if (m_headingStylePrefix.IsEmpty())
        return false;

    wxArrayString styleMatches(DataUtilities::StringToArray(m_headingStylePrefix, wxT("|")));
    size_t i;
    for (i = 0; i < styleMatches.GetCount(); i++)
    {
        //wxString headingStr(wxT("Heading "));
        wxString headingStr(styleMatches[i]);
        headingStr.Trim(true); headingStr.Trim(false);

        if (headingStr != wxT("h"))
            headingStr += wxT(" ");

        wxString styleName2(styleName);
        if (styleName2.Find(wxT("+")) != wxNOT_FOUND)
        {
            styleName2 = styleName2.BeforeFirst(wxT('+'));
            styleName2.Trim(true);
            styleName2.Trim(false);
        }
        int pos = styleName2.Find(headingStr);
        if (pos == 0)
        {
            wxString levelStr = styleName2.Mid(pos + headingStr.Length());
            levelStr.Replace(wxT("_"), wxT(" "));
            int p2 = levelStr.Find(wxT(" "));
            if (p2 != wxNOT_FOUND)
                levelStr = levelStr.Mid(0, p2);
            long levelLong = 0;
            if (levelStr.ToLong(& levelLong) && levelLong > 0)
            {
                if (levelLong > 6)
                    levelLong = 6;
                headingLevel = (int) levelLong;
                return true;
            }
        }
    }

    wxStringMatch match(m_headingStylePrefix);
    if (match.Matches(attr.GetParagraphStyleName()) && attr.HasOutlineLevel() && attr.GetOutlineLevel() > -1)
    {
        headingLevel = attr.GetOutlineLevel() + 1;
        return true;
    }

    return false;
}

bool wxRichTextHTMLAdvHandler::IsHyphenationSuppressing(const wxString& style) const
{
    if (m_hyphenationSuppressingStyles.IsEmpty())
        return false;
    if (m_hyphenationSuppressingStyles == style)
        return true;

    // Allows multiple, pipe-separated patterns
    wxStringMatch match(m_hyphenationSuppressingStyles, wxT("|"), true /* ignore spaces*/);
    if (match.Matches(style))
        return true;
    return false;
}

bool wxRichTextHTMLAdvHandler::IsPageBreakAfterSuppressing(const wxString& style) const
{
    if (m_pageBreakAfterSuppressingStyles.IsEmpty())
        return false;
    if (m_pageBreakAfterSuppressingStyles == style)
        return true;

    // Allows multiple, pipe-separated patterns
    wxStringMatch match(m_pageBreakAfterSuppressingStyles, wxT("|"), true /* ignore spaces*/);
    if (match.Matches(style))
        return true;
    return false;
}

bool wxRichTextHTMLAdvHandler::IsPageBreakBeforeSuppressing(const wxString& style) const
{
    if (m_pageBreakBeforeSuppressingStyles.IsEmpty())
        return false;
    if (m_pageBreakBeforeSuppressingStyles == style)
        return true;

    // Allows multiple, pipe-separated patterns
    wxStringMatch match(m_pageBreakBeforeSuppressingStyles, wxT("|"), true /* ignore spaces*/);
    if (match.Matches(style))
        return true;
    return false;
}

bool wxRichTextHTMLAdvHandler::IsStyleWithFontName(const wxString& style) const
{
    if (style.IsEmpty())
        return false;

    if (m_stylesWithFontNames.IsEmpty())
        return false;
    if (m_stylesWithFontNames == style)
        return true;

    // Allows multiple, pipe-separated patterns
    wxStringMatch match(m_stylesWithFontNames, wxT("|"), true /* ignore spaces*/);
    if (match.Matches(style))
        return true;

    return false;
}

bool wxRichTextHTMLAdvHandler::IsStyleWithGenericFontName(const wxString& style) const
{
    if (style.IsEmpty())
        return false;

    if (m_stylesWithGenericFontNames.IsEmpty())
        return false;
    if (m_stylesWithGenericFontNames == style)
        return true;

    // Allows multiple, pipe-separated patterns
    wxStringMatch match(m_stylesWithGenericFontNames, wxT("|"), true /* ignore spaces*/);
    if (match.Matches(style))
        return true;

    return false;
}

#if wxRICHTEXT_HANDLER_PARSE_CSS
// Process any style tags or CSS links in the document
bool wxRichTextHTMLAdvHandler::ProcessCSS(wxSimpleHtmlParser& parser, wxRichTextStyleSheet* sheet)
{
    ProcessCSSParseStyles(parser);
    AddStandardClassesToSheet(sheet);

    // Add face declarations
    wxSimpleHtmlStyle* s = (wxSimpleHtmlStyle*) m_cssStyleSheet->GetChildren();
    while (s)
    {
#ifdef wxHAVE_RICHTEXT2
        if (s->GetName() == wxT("@font-face"))
        {
            wxRichTextProperties properties;
            properties.SetProperty(wxT("Name"), s->GetName());
            wxSimpleHtmlAttribute* attr = s->GetFirstAttribute();
            while (attr)
            {
                properties.SetProperty(attr->GetName(), attr->GetValue());

                wxString value(attr->GetValue());

                if (attr->GetName() == wxT("font-family"))
                {
                    // Remove quotes, if necessary
                    if (!value.IsEmpty() && (value[0] == wxT('\'') || value[0] == wxT('"')))
                        value = value.Mid(1);
                    if (!value.IsEmpty() && (value[value.Length()-1] == wxT('\'') || value[value.Length()-1] == wxT('"')))
                        value = value.Mid(0, value.Length()-1);

                    if (m_embeddedFonts.Index(value) == wxNOT_FOUND)
                        m_embeddedFonts.Add(value);
                }

                attr = attr->GetNextAttribute();
            }

            m_declarations.GetMetadata().Add(properties);
        }
#endif

        s = (wxSimpleHtmlStyle*) s->GetNext();
    }

    // Needs to be after collection of embedded font names above, so we can
    // guess the correct face name to be set in our wxRichTextAttr.
    ConvertClassesToAttr(sheet);

    return true;
}

bool wxRichTextHTMLAdvHandler::ConvertClassesToAttr(wxRichTextStyleSheet* sheet)
{
    if (m_cssStyleSheet)
    {
        wxSimpleHtmlStyle* s = (wxSimpleHtmlStyle*) m_cssStyleSheet->GetChildren();
        while (s)
        {
            wxRichTextAttr attr;
            wxSimpleHtmlExtraCSSInfo extraInfo;
            WXRICHTEXTPROPERTIES properties;
            if (ConvertCSSToRichTextAttr(*s, attr, extraInfo, properties))
            {
                s->SetRichTextAttr(attr);
                s->GetExtraInfo() = extraInfo;

                if (sheet)
                {
                    wxString styleName = HTMLStyleToRichTextStyleName(s->GetName());
                    wxString prefix = GetHTMLStyleNamePrefix(s->GetName());
                    wxRichTextStyleDefinition* defBase = NULL;

                    if (!prefix.IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(styleName))
                    {
                        // We know these are paragraph or character styles since they come from
                        // Jutoh-generated styles
                        if (prefix == wxT("P_"))
                        {
                            if (!sheet->FindParagraphStyle(styleName))
                            {
                                wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition;
                                def->SetName(styleName);
                                def->SetStyle(attr);
                                sheet->AddParagraphStyle(def);
                                defBase = def;
                            }
                        }
                        else if (prefix == wxT("C_"))
                        {
                            if (!sheet->FindCharacterStyle(styleName))
                            {
                                wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition;
                                def->SetName(styleName);
                                def->SetStyle(attr);
                                sheet->AddCharacterStyle(def);
                                defBase = def;
                            }
                        }
#ifdef wxHAVE_RICHTEXT2
                        else if (prefix == wxT("B_"))
                        {
                            if (!sheet->FindBoxStyle(styleName))
                            {
                                wxRichTextBoxStyleDefinition* def = new wxRichTextBoxStyleDefinition;
                                def->SetName(styleName);
                                def->SetStyle(attr);
                                sheet->AddBoxStyle(def);
                                defBase = def;
                            }
                        }
#endif
#ifdef wxHAVE_RICHTEXT2
                        if (defBase && properties.GetCount())
                            defBase->GetProperties().MergeProperties(properties);
#endif
                    }
                }
            }
            
            s = (wxSimpleHtmlStyle*) s->GetNext();
        }
    }
    
    return true;
}

bool wxRichTextHTMLAdvHandler::AddStandardClassesToSheet(wxRichTextStyleSheet* sheet)
{
    if (m_cssStyleSheet)
    {
        wxRichTextAttr baseAttr;
        wxSimpleHtmlStyle* bodyStyle = m_cssStyleSheet->FindClass(wxT("body"));
        if (bodyStyle && bodyStyle->HasRichTextAttr())
        {
            baseAttr = bodyStyle->GetRichTextAttr();

            // Optimise away standard colours
            if (baseAttr.HasTextColour() && baseAttr.GetTextColour() == *wxBLACK)
            {
                baseAttr.SetTextColour(wxColour());
                baseAttr.SetFlags(baseAttr.GetFlags() & ~wxTEXT_ATTR_TEXT_COLOUR);
            }
            if (baseAttr.HasBackgroundColour() && baseAttr.GetBackgroundColour() == *wxWHITE)
            {
                baseAttr.SetBackgroundColour(wxColour());
                baseAttr.SetFlags(baseAttr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
            }
        }

        wxArrayString todo;
        todo.Add(wxT("p"));
        todo.Add(wxT("h1"));
        todo.Add(wxT("h2"));
        todo.Add(wxT("h3"));
        todo.Add(wxT("h4"));
        todo.Add(wxT("h5"));
        todo.Add(wxT("h6"));
        todo.Add(wxT("td"));
        todo.Add(wxT("th"));
        todo.Add(wxT("caption"));
        todo.Add(wxT("center"));
        todo.Add(wxT("blockquote"));

        wxSimpleHtmlStyle* s = (wxSimpleHtmlStyle*) m_cssStyleSheet->GetChildren();
        while (s)
        {
            if (todo.Index(s->GetName()) != wxNOT_FOUND)
            {
                wxString rootName = s->GetName();

                // Add the basic styles to the style sheet so that if add derived styles, they don't
                // take over the main style name
                // if (s->GetName() != wxT("body"))
                {
                    if (s->IsParagraphStyle())
                    {
                        wxRichTextAttr attr = baseAttr;
                        if (s->HasRichTextAttr())
                            attr.Apply(s->GetRichTextAttr());

#if wxHAVE_RICHTEXT2
                        // Make sure we don't have any box attributes, only paragraph attributes
                        attr.GetTextBoxAttr().Reset();
#endif

                        /* wxRichTextParagraphStyleDefinition* def = */ FindOrCreateParagraphStyle(sheet, attr, rootName);
                    }
                    else
                    {
                        wxRichTextAttr attr;
                        if (s->HasRichTextAttr())
                            attr = s->GetRichTextAttr();

#if wxHAVE_RICHTEXT2
                        // Make sure we don't have any box attributes
                        attr.GetTextBoxAttr().Reset();
#endif
                        WXRICHTEXTPROPERTIES properties;

                        /* wxRichTextCharacterStyleDefinition* def = */ FindOrCreateCharacterStyle(sheet, attr, rootName, properties);
                    }
                }
            }
            
            s = (wxSimpleHtmlStyle*) s->GetNext();
        }
    }
    
    return true;
}

// Returns a wxColour for a given string colour
wxColour wxRichTextHTMLAdvHandler::ParseColour(const wxString& colourStr)
{
    wxColour colour;

    if (colourStr.IsEmpty() || colourStr == wxT("inherit"))
    {
        // Do nothing
    }
    else if (colourStr[0] == wxT('#'))
    {
        colour.Set(colourStr);
    }
    else if (colourStr.Lower().Find(wxT("rgb(")) == 0)
    {
        wxString rgb = colourStr.AfterFirst(wxT('(')).BeforeLast(wxT(')'));
        wxArrayString rgbArr = DataUtilities::StringToArray(rgb, wxT(","));
        if (rgbArr.GetCount() == 3)
        {
            int red = wxAtoi(rgbArr[0]);
            if (rgbArr[0].Find(wxT('%')) != wxNOT_FOUND)
                red = (int) (red * 255 / 100);

            int green = wxAtoi(rgbArr[1]);
            if (rgbArr[1].Find(wxT('%')) != wxNOT_FOUND)
                green = (int) (green * 255 / 100);

            int blue = wxAtoi(rgbArr[2]);
            if (rgbArr[2].Find(wxT('%')) != wxNOT_FOUND)
                blue = (int) (blue* 255 / 100);

            colour.Set(red, green, blue);
        }
    }
    else
    {
        colour.Set(colourStr);
    }

    return colour;
}

// Create a non-automatic style if an identical definition is not found
wxRichTextParagraphStyleDefinition* wxRichTextHTMLAdvHandler::FindOrCreateParagraphStyle(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr1, const wxString& name)
{
    wxRichTextAttr attr(attr1);
    attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

#if 1
    wxString rootName = name;
    wxString styleName = name;
    wxRichTextParagraphStyleDefinition* def = sheet->FindParagraphStyle(styleName);
    if (def)
    {
        wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
        defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
        if (defAttr == attr
#ifdef wxHAVE_RICHTEXT2
//            && (def->GetProperties() == properties)
#endif
            )
        {
            // Do nothing - we already have it
            return def;
        }
    }
    else
    {
        def = new wxRichTextParagraphStyleDefinition;
        def->SetStyle(attr);
        def->SetName(styleName);
        def->GetStyle().SetParagraphStyleName(def->GetName());
        sheet->AddParagraphStyle(def);
        return def;
    }

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        def = sheet->GetParagraphStyle(i);
        if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            if (defAttr == attr
#ifdef wxHAVE_RICHTEXT2
            //&& (def->GetProperties() == properties)
#endif
                )
            {
                return def;
            }
        }
    }

    def = new wxRichTextParagraphStyleDefinition;
#ifdef wxHAVE_RICHTEXT2
    //def->SetProperties(properties);
#endif
    def->SetStyle(attr);

    int id = 0;
    do
    {
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
        def->SetName(styleName);
    } while (sheet->FindParagraphStyle(styleName));

    sheet->AddParagraphStyle(def);
    def->GetStyle().SetParagraphStyleName(def->GetName());

    return def;

#else
    wxString rootName = name;
    wxString styleName = name;
    int id = 0;
    wxRichTextParagraphStyleDefinition* def = NULL;
    while (true)
    {
        def = sheet->FindParagraphStyle(styleName);
        if (def)
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            if (defAttr == attr)
            {
                // Do nothing - we already have it
                break;
            }
        }
        if (!def)
        {
            def = new wxRichTextParagraphStyleDefinition;
            def->SetName(styleName);
            def->SetStyle(attr);
            sheet->AddParagraphStyle(def);
            break;
        }
        
        id ++;
#ifdef __WXDEBUG__
        if (id > 50)
        {
            int k = 0;
            k ++;
        }
#endif
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
    }

    return def;
#endif
}

// Create a non-automatic style if an identical definition is not found
wxRichTextCharacterStyleDefinition* wxRichTextHTMLAdvHandler::FindOrCreateCharacterStyle(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr1, const wxString& name, WXRICHTEXTPROPERTIES& properties)
{
#if 1
    wxRichTextAttr attr(attr1);
    attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

    wxString rootName = name;
    wxString styleName = name;
    wxRichTextCharacterStyleDefinition* def = sheet->FindCharacterStyle(styleName);
    if (def)
    {
        wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
        defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
        if (defAttr == attr
#ifdef wxHAVE_RICHTEXT2
            && (def->GetProperties() == properties)
#endif
            )
        {
            // Do nothing - we already have it
            return def;
        }
    }
    else
    {
        def = new wxRichTextCharacterStyleDefinition;
        def->SetStyle(attr);
        def->SetName(styleName);
        def->GetStyle().SetCharacterStyleName(def->GetName());
        sheet->AddCharacterStyle(def);
        return def;
    }

    size_t i;
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        def = sheet->GetCharacterStyle(i);
        if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
            if (defAttr == attr
#ifdef wxHAVE_RICHTEXT2
                && (def->GetProperties() == properties)
#endif
                )
            {
                return def;
            }
        }
    }

    def = new wxRichTextCharacterStyleDefinition;
#ifdef wxHAVE_RICHTEXT2
    def->SetProperties(properties);
#endif
    def->SetStyle(attr);

    int id = 0;
    do
    {
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
        def->SetName(styleName);
    } while (sheet->FindCharacterStyle(styleName));

    sheet->AddCharacterStyle(def);

    return def;
#else
    wxString styleName = name;
    wxString rootName = name;
    int id = 0;
    wxRichTextCharacterStyleDefinition* def = NULL;
    while (true)
    {
        def = sheet->FindCharacterStyle(styleName);
        if (def)
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
            if ((defAttr == attr)
#ifdef wxHAVE_RICHTEXT2
                && (def->GetProperties() == properties)
#endif
                )
            {
                // Do nothing - we already have it
                break;
            }
        }
        if (!def)
        {
            def = new wxRichTextCharacterStyleDefinition;
            def->SetName(styleName);
            def->SetStyle(attr);
#ifdef wxHAVE_RICHTEXT2
            def->SetProperties(properties);
#endif
            sheet->AddCharacterStyle(def);
            break;
        }
        
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
    }

    return def;
#endif
}

// Create a non-automatic style if an identical definition is not found
wxRichTextListStyleDefinition* wxRichTextHTMLAdvHandler::FindOrCreateListStyle(wxRichTextStyleSheet* sheet, const wxRichTextListStyleDefinition& originalDef, const wxString& name)
{
    wxRichTextListStyleDefinition def2(originalDef);
    def2.GetStyle().SetListStyleName(wxEmptyString);
    def2.GetStyle().SetFlags(def2.GetStyle().GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);
    def2.SetName(wxEmptyString);

    wxString rootName = name;
    wxString styleName = name;
    wxRichTextListStyleDefinition* def = sheet->FindListStyle(styleName);
    if (def)
    {
        if ((*def) == originalDef)
        {
            // Do nothing - we already have it
            return def;
        }
    }
    else
    {
        def = new wxRichTextListStyleDefinition;
        def->SetName(styleName);
        def->GetStyle().SetListStyleName(def->GetName());
        sheet->AddListStyle(def);
        return def;
    }

    size_t i;
    for (i = 0; i < sheet->GetListStyleCount(); i++)
    {
        def = sheet->GetListStyle(i);
        if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextListStyleDefinition thisDef(*def);
            thisDef.SetName(wxEmptyString);
            thisDef.GetStyle().SetListStyleName(wxEmptyString);
            thisDef.GetStyle().SetFlags(thisDef.GetStyle().GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);

            if (thisDef == def2)
                return def;
        }
    }

    def = new wxRichTextListStyleDefinition;
    (*def) = originalDef;

    int id = 0;
    do
    {
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
        def->SetName(styleName);
    } while (sheet->FindListStyle(styleName));

    def->GetStyle().SetListStyleName(def->GetName());
    sheet->AddListStyle(def);

    return def;
}


#ifdef wxHAVE_RICHTEXT2
// Create a non-automatic style if an identical definition is not found
wxRichTextBoxStyleDefinition* wxRichTextHTMLAdvHandler::FindOrCreateBoxStyle(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr1, const wxString& name)
{
#if 1
    wxRichTextAttr attr(attr1);
    attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

    wxString rootName = name;
    wxString styleName = name;
    wxRichTextBoxStyleDefinition* def = sheet->FindBoxStyle(styleName);
    if (def)
    {
        wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
        defAttr.GetTextBoxAttr().SetFlags(defAttr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
        if (defAttr == attr
            )
        {
            // Do nothing - we already have it
            return def;
        }
    }
    else
    {
        def = new wxRichTextBoxStyleDefinition;
        def->SetStyle(attr);
        def->SetName(styleName);
        def->GetStyle().GetTextBoxAttr().SetBoxStyleName(def->GetName());
        sheet->AddBoxStyle(def);
        return def;
    }

    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        def = sheet->GetBoxStyle(i);
        if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.GetTextBoxAttr().SetFlags(defAttr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
            if (defAttr == attr
                )
            {
                return def;
            }
        }
    }

    def = new wxRichTextBoxStyleDefinition;
    def->SetStyle(attr);

    int id = 0;
    do
    {
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
        def->SetName(styleName);
    } while (sheet->FindBoxStyle(styleName));

    def->GetStyle().GetTextBoxAttr().SetBoxStyleName(def->GetName());
    sheet->AddBoxStyle(def);

    return def;
#else
    wxString styleName = name;
    wxString rootName = name;
    int id = 0;
    wxRichTextBoxStyleDefinition* def = NULL;
    while (true)
    {
        def = sheet->FindBoxStyle(styleName);
        if (def)
        {
            wxRichTextAttr defAttr = def->GetStyleMergedWithBase(sheet);
            defAttr.GetTextBoxAttr().SetFlags(defAttr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
            if ((defAttr == attr)
#ifdef wxHAVE_RICHTEXT2
//                && (def->GetProperties() == properties)
#endif
                )
            {
                // Do nothing - we already have it
                break;
            }
        }
        if (!def)
        {
            def = new wxRichTextBoxStyleDefinition;
            def->SetName(styleName);
            def->SetStyle(attr);
#ifdef wxHAVE_RICHTEXT2
            //def->SetProperties(properties);
#endif
            sheet->AddBoxStyle(def);
            break;
        }
        
        id ++;
        styleName = wxString::Format(wxT("%s_%d"), rootName.c_str(), id);
    }

    return def;
#endif
}
#endif

// Parse the styles
bool wxRichTextHTMLAdvHandler::ProcessCSSParseStyles(wxSimpleHtmlParser& parser)
{
    if (!m_cssStyleSheet)
        m_cssStyleSheet = wxSimpleHtmlStyleSheet::CreateStandardSheet();
    wxSimpleHtmlTag* tag = parser.GetTopLevelTag()->GetChildren();
    while (tag)
    {
        if (tag->NameIs(wxT("style")) && tag->IsOpen())
        {
            wxString style;
            wxSimpleHtmlTag* t = tag->GetNext();
            while (t && !(t->NameIs(wxT("style")) && t->IsClose()))
            {
                if (t->GetType() == wxSimpleHtmlTag_Text)
                {
                    style += t->GetText();
                }
                
                t = t->GetNext();
            }

            ParseStyleDefinitions(style);
        }
        else if (tag->NameIs(wxT("link")) && tag->IsOpen())
        {
            wxString rel, styleType, href;
            tag->GetAttributeValue(rel, wxT("rel"));
            tag->GetAttributeValue(styleType, wxT("type"));
            tag->GetAttributeValue(href, wxT("href"));

            if (rel == wxT("stylesheet") && styleType == wxT("text/css"))
            {
#if 1
                href = FileUtilities::URLToNativePath(href);
#else
                // May represent %20 as %2520
                href.Replace(wxT("%25"), wxT("%"));
                href.Replace(wxT("%20"), wxT(" "));
#endif
                bool foundIt = false;

                // load href and parse
                size_t i;
                for (i = 0; i < m_searchPaths.GetCount(); i++)
                {
                    wxString fullPath = FileUtilities::AppendPaths(m_searchPaths[i], href);
                    if (wxFileExists(fullPath))
                    {
                        foundIt = true;

                        wxString encoding = wxT("UTF-8");
                        
                        wxMBConv* conv = NULL;
                        if (encoding.IsEmpty())
                            conv = & wxConvUTF8;
                        else
                            conv = new wxCSConv(encoding);
                        
                        wxString text;
                        {
                            wxFFileInputStream stream(fullPath);
                            wxTextInputStream textStream(stream, wxT("\t"), * conv);
                            
                            wxString line;
                            
                            while (!stream.Eof())
                            {
                                line = textStream.ReadLine();
                                
                                text += line;
                                text += wxT("\n");
                            }
                        }
                        
                        if (!encoding.IsEmpty())
                            delete conv;

                        ParseStyleDefinitions(text);

                        break;
                    }
                }

                if (!foundIt)
                {
                    Log(wxString::Format(_("Sorry, could not find CSS file %s."), href.c_str()));
                }
            }
        }

        tag = tag->GetNext();
    }

    return true;
}


// Parse a string containing style definitions
bool wxRichTextHTMLAdvHandler::ParseStyleDefinitions(const wxString& styles)
{
    return m_cssStyleSheet->ParseStyleDefinitions(styles);
}

bool wxRichTextHTMLAdvHandler::ProcessFontTag(wxSimpleHtmlTag* tag, wxRichTextAttr& attr,
                                                   wxRichTextStyleSheet* sheet, wxAutomaticStylesHelper& helper)
{
    wxString fontLevelStr, colorStr, faceStr, inlineStyleStr;
    if (tag->GetAttributeValue(fontLevelStr, wxT("size")))
    {
        // Map size to some plausible size
        int fontLevel = wxAtoi(fontLevelStr);
        int ptSize = SizeToPt(fontLevel);
        attr.SetFontSize(ptSize);
    }
    if (tag->GetAttributeValue(colorStr, wxT("color")))
    {
        wxColour col(ParseColour(colorStr));
        if (col.IsOk())
            attr.SetTextColour(col);
    }
    if (tag->GetAttributeValue(faceStr, wxT("face")))
    {
        ParseFontFamily(faceStr, attr);
    }
    if (tag->GetAttributeValue(inlineStyleStr, wxT("style")))
    {
        wxSimpleHtmlStyleSheet styleParser;
        wxSimpleHtmlStyle style(wxT("anonymous"));
        if (styleParser.ParseInlineStyle(& style, inlineStyleStr))
        {
            wxSimpleHtmlExtraCSSInfo extraInfo;
            WXRICHTEXTPROPERTIES properties;
            ConvertCSSToRichTextAttr(style, attr, extraInfo, properties);
        }
    }

    return true;
}

// styleName will receive the style name of this paragraph, which
// may be the original class, or it may be an auto style.
// !!!TODO!!! If we have an ovveride name, it means we really want this style
// to have this name. So, make an automatic style anyway even if we don't
// have an ad-hoc style attribute.
// Or, we have some other convention for determining a heading.
// E.g. outline attribute. This can't be edited currently, unfortunately,
// if I remember right. Actually, yes, it can.
// So let's say, IF there's a Heading N, OR there's an outline level,
// we assume it's a heading.
bool wxRichTextHTMLAdvHandler::ProcessElementStyle(const wxString& tagName, wxSimpleHtmlTag* tag, int styleType,
                                                   const wxString& baseStyleName, const wxString& overrideStyleName, wxString& styleName,
                                                   wxRichTextStyleSheet* sheet, wxAutomaticStylesHelper& helper, wxSimpleHtmlParser& parser,
                                                   const wxArrayString& divClassStack, WXRICHTEXTPROPERTIES& properties)
{
    wxString suggestedStyleName;
    wxRichTextAttr attr;
    wxSimpleHtmlExtraCSSInfo extraInfo;
    SearchClassesForElement(tagName, tag, parser, divClassStack, styleType, suggestedStyleName, attr, extraInfo, properties);

    // Fix for sub or sup classes having font size defined, which doubles up the font size shrinking
    if (tag && (tag->NameIs(wxT("sup")) || tag->NameIs(wxT("sub"))))
    {
        if (attr.HasFontSize())
        {
            attr.RemoveFlag(wxTEXT_ATTR_FONT_SIZE);
        }
    }

    if (!overrideStyleName.IsEmpty())
    {
        if (suggestedStyleName != overrideStyleName && !suggestedStyleName.IsEmpty())
            suggestedStyleName = overrideStyleName + wxT(" ") + suggestedStyleName;
        else
            suggestedStyleName = overrideStyleName;
    }

#if wxHAVE_RICHTEXT2
    // Make sure we don't have any box attributes, only paragraph or character attributes
    // NO! Explicitly reset them if we find them later on, but we may well need them e.g.
    // to determine boxness.
    // attr.GetTextBoxAttr().Reset();
#endif

    if (styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME)
    {
#if wxHAVE_RICHTEXT2
        attr.GetTextBoxAttr().Reset();
#endif

        if (attr.IsDefault())
            styleName = tagName;
        else
        {
            if (suggestedStyleName.IsEmpty())
            {
                bool createdNewStyle = false;            
                wxRichTextParagraphStyleDefinition* def =
                    helper.FindOrCreateAutoParagraphStyle(sheet, attr, wxEmptyString, createdNewStyle, wxEmptyString);
                if (def)
                    styleName = def->GetName();
            }
            else
            {
                wxRichTextParagraphStyleDefinition* def = FindOrCreateParagraphStyle(sheet, attr, suggestedStyleName);
                styleName = def->GetName();
            }
        }
    }
#ifdef wxHAVE_RICHTEXT2
    else if (styleType == wxTEXT_BOX_ATTR_BOX_STYLE_NAME)
    {
#if wxHAVE_RICHTEXT2
        {
            // Limit to box attributes only
            wxRichTextAttr attr1;
            attr1.GetTextBoxAttr() = attr.GetTextBoxAttr();
            if (attr.HasBackgroundColour())
                attr1.SetBackgroundColour(attr.GetBackgroundColour());
            attr = attr1;
        }
#endif

        if (attr.IsDefault()
            //&& properties.GetCount() == 0
            )
            styleName = wxEmptyString;
        else
        {
            if (suggestedStyleName.IsEmpty())
            {
                wxString forceName;
                //if (properties.GetCount() > 0 && attr.IsDefault())
                //    forceName = wxT("Current + Properties");

                bool createdNewStyle = false;
                wxRichTextBoxStyleDefinition* def =
                    helper.FindOrCreateAutoBoxStyle(sheet, attr, wxEmptyString, createdNewStyle);
                if (def)
                    styleName = def->GetName();
            }
            else
            {
                wxRichTextBoxStyleDefinition* def = FindOrCreateBoxStyle(sheet, attr, suggestedStyleName);
                styleName = def->GetName();
            }
        }
    }
#endif
    else if (styleType == wxTEXT_ATTR_LIST_STYLE_NAME)
    {
        // TODO: find or create a more appropriate list style.
        wxString baseStyleName;
        if (tagName == wxT("ol"))
            baseStyleName = wxT("Numbered List 1");
        else
            baseStyleName = wxT("Bullet List 1");

        wxRichTextListStyleDefinition* listStyle = sheet->FindListStyle(baseStyleName);
        if (listStyle)
        {
            wxRichTextListStyleDefinition tmpStyle(*listStyle);
            int changeCount = 0;
            size_t i;
            for (i = 0; i < (size_t) tmpStyle.GetLevelCount(); i++)
            {
                wxRichTextAttr levelAttr;
                if (tmpStyle.GetLevelAttributes(i))
                {
                    levelAttr = * tmpStyle.GetLevelAttributes(i);

                    wxRichTextAttr applyThis(attr);
                    applyThis.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT);

                    // Apply the list attributes, but not left indent since it's too complex to
                    // import from HTML (for now).
                    wxRichTextAttr newAttr(levelAttr);
                    newAttr.Apply(applyThis);

                    // Apply all the original

                    if (!(newAttr == levelAttr))
                    {
                        (*(tmpStyle.GetLevelAttributes(i))) = newAttr;
                        changeCount ++;
                    }
                }
            }
            if (changeCount > 0)
            {
                wxRichTextListStyleDefinition* newDef = FindOrCreateListStyle(sheet, tmpStyle, tmpStyle.GetName());
                styleName = newDef->GetName();
            }
        }
    }
    else
    {
#if wxHAVE_RICHTEXT2
        attr.GetTextBoxAttr().Reset();
#endif

        if (attr.IsDefault()
#ifdef wxHAVE_RICHTEXT2
            && properties.GetCount() == 0
#endif
            )
            styleName = wxEmptyString;
        else
        {
            if (suggestedStyleName.IsEmpty())
            {
                wxString forceName;
#ifdef wxHAVE_RICHTEXT2
                if (properties.GetCount() > 0 && attr.IsDefault())
                    forceName = wxT("Current + Properties");
#endif

                bool createdNewStyle = false;
                wxRichTextCharacterStyleDefinition* def =
                    helper.FindOrCreateAutoCharacterStyle(sheet, attr, wxEmptyString, createdNewStyle, forceName, false
#ifdef wxHAVE_RICHTEXT2
                    , & properties
#endif
                    );
                if (def)
                    styleName = def->GetName();
            }
            else
            {
                wxRichTextCharacterStyleDefinition* def = FindOrCreateCharacterStyle(sheet, attr, suggestedStyleName, properties);
                styleName = def->GetName();
            }
        }
    }

    return !styleName.IsEmpty();
}

// Make a new class from multiple classes if necessary
bool wxRichTextHTMLAdvHandler::ProcessMultipleClasses(wxString& className)
{
    // If multiple classes have been specified, create a new class so that subsequent processing
    // finds the correct attributes.
    // TODO: also for div, p
    if (!className.IsEmpty() && className.Contains(wxT(" ")) && HasFlags(wxRICHTEXT_HANDLER_PROCESS_CSS) && m_cssStyleSheet)
    {
        wxString oldClassName = className;
        className.Replace(wxT(" "), wxT("_"));
        wxSimpleHtmlStyle* htmlStyle = m_cssStyleSheet->FindClass(className);
        if (!htmlStyle)
        {
            wxSimpleHtmlStyle* s = m_cssStyleSheet->CreateCombinedClass(oldClassName, className);
            wxRichTextAttr attr;
            wxSimpleHtmlExtraCSSInfo extraInfo;
            WXRICHTEXTPROPERTIES properties;
            if (s && ConvertCSSToRichTextAttr(*s, attr, extraInfo, properties))
            {
                s->SetRichTextAttr(attr);
                s->GetExtraInfo() = extraInfo;

                return true;
            }
        }
    }
    return false;
}

static bool IsHeading(const wxString& h)
{
    wxString h1(h.Lower());
    return h1 == wxT("h1") || h1 == wxT("h2") || h1 == wxT("h3") || h1 == wxT("h4") || h1 == wxT("h5") || h1 == wxT("h6");
}

// Search for a suitable class definition for this element, applying an inline style if necessary
bool wxRichTextHTMLAdvHandler::SearchClassesForElement(const wxString& tagName, wxSimpleHtmlTag* tag, wxSimpleHtmlParser& parser, const wxArrayString& divClassStack,
                                                       int styleType, wxString& suggestedStyleName,
                                                       wxRichTextAttr& styleAttr,
                                                       wxSimpleHtmlExtraCSSInfo& extraInfo,
                                                       WXRICHTEXTPROPERTIES& properties)
{
    wxString styleValue, className;
    if (tag)
    {
        tag->GetAttributeValue(className, wxT("class"));
        tag->GetAttributeValue(styleValue, wxT("style"));
    }

    // If multiple class names, replace with single class name that we created earlier
    if (!className.IsEmpty() && className.Contains(wxT(" ")))
    {
        className.Replace(wxT("  "), wxT(" "));
        className.Replace(wxT(" "), wxT("_"));
    }

    if (className.IsEmpty() && (styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME || styleType == wxTEXT_ATTR_LIST_STYLE_NAME))
        className = tagName;

    // TODO: let's add all the styles except perhaps body to the wxRTC style sheet
    // in advance, so that if we try to add another with the same name, we'll
    // add it with a different name.

    wxRichTextAttr attr;
    //int appliedDefinitionCount = 0; // as soon as we combine definitions, we can't use simple style names

    if (!className.IsEmpty())
    {
        // Find the equivalent wxRTC style for this class name
        if (styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME ||
            styleType == wxTEXT_ATTR_LIST_STYLE_NAME || 
            styleType == wxTEXT_BOX_ATTR_BOX_STYLE_NAME // new
            )
        {
            if (styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME || styleType == wxTEXT_BOX_ATTR_BOX_STYLE_NAME)
            {
                // First apply the body style
                wxSimpleHtmlStyle* bodyStyle = m_cssStyleSheet->FindClass(wxT("body"));
                if (bodyStyle && bodyStyle->HasRichTextAttr())
                {
                    attr.Apply(bodyStyle->GetRichTextAttr());

                    // Optimise away standard colours
                    if (attr.HasTextColour() && attr.GetTextColour() == *wxBLACK)
                    {
                        attr.SetTextColour(wxColour());
                        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_TEXT_COLOUR);
                    }
                    if (attr.HasBackgroundColour() && attr.GetBackgroundColour() == *wxWHITE)
                    {
                        attr.SetBackgroundColour(wxColour());
                        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
                    }

                    extraInfo.Apply(bodyStyle->GetExtraInfo());
                }

                // Now apply div styles, if any, before we get to our actual paragraph/heading
                size_t i;
                for (i = 0; i < divClassStack.GetCount(); i++)
                {
                    wxString divClass = divClassStack[i];
                    if (!divClass.IsEmpty())
                    {
                        wxSimpleHtmlStyle* s = m_cssStyleSheet->FindClass(wxString(wxT("div.")) + divClass);
                        if (s)
                        {
                            if (s->HasRichTextAttr() && !s->GetRichTextAttr().IsDefault())
                            {
                                attr.Apply(s->GetRichTextAttr());
                                extraInfo.Apply(s->GetExtraInfo());
                                suggestedStyleName = s->GetName();
                            }
                        }
                        // Now try a top-level class, if we haven't already done it e.g. p, h5
                        if (!s)
                        {
                            s = m_cssStyleSheet->FindClass(divClass);
                            if (s)
                            {
                                if (s->HasRichTextAttr())
                                {
                                    attr.Apply(s->GetRichTextAttr());
                                    extraInfo.Apply(s->GetExtraInfo());
                                    suggestedStyleName = s->GetName();
                                }
                            }
                        }
                    }
                }
            }

            // When we add the style to our wxRTC style sheet, we'll check for an existing style and make a new name if necessary.
            // So it doesn't matter if there are several p definitions.
            if (!tagName.IsEmpty()) // E.g. p, h5
            {
                wxSimpleHtmlStyle* elementStyle = m_cssStyleSheet->FindClass(tagName);
                if (elementStyle && elementStyle->HasRichTextAttr() && !elementStyle->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(elementStyle->GetRichTextAttr());
                    extraInfo.Apply(elementStyle->GetExtraInfo());
                    suggestedStyleName = elementStyle->GetName();
                }
            }

            wxSimpleHtmlStyle* s = m_cssStyleSheet->FindClass(wxString(wxT("div.")) + className);
            if (s)
            {
                if (s->HasRichTextAttr() && !s->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(s->GetRichTextAttr());
                    extraInfo.Apply(s->GetExtraInfo());
                    suggestedStyleName = s->GetName();
                }
            }

#ifdef wxHAVE_RICHTEXT2
            // TODO: probably pass argument to test whether we're looking in tables
            s = m_cssStyleSheet->FindClass(wxString(wxT("table.")) + className);
            if (s)
            {
                if (s->HasRichTextAttr() && !s->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(s->GetRichTextAttr());
                    extraInfo.Apply(s->GetExtraInfo());
                    suggestedStyleName = s->GetName();
                }
            }
#endif

            if (!s && (tagName != className))
            {
                // E.g. h5.thing
                s = m_cssStyleSheet->FindClass(tagName + wxT(".") + className);
                if (s && s->HasRichTextAttr() && !s->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(s->GetRichTextAttr());
                    extraInfo.Apply(s->GetExtraInfo());
                    suggestedStyleName = s->GetName();
                }
            }

            // Now try a top-level class, if we haven't already done it e.g. p, h5
            if (!s && (tagName != className))
            {
                s = m_cssStyleSheet->FindClass(className);
                if (!s)
                {
                    s = new wxSimpleHtmlStyle(className);
                    m_cssStyleSheet->AddStyle(s);
                }
                if (s)
                {
                    if (s->HasRichTextAttr())
                    {
                        attr.Apply(s->GetRichTextAttr());
                        extraInfo.Apply(s->GetExtraInfo());
                    }
                    suggestedStyleName = HTMLStyleToRichTextStyleName(s->GetName());
                }
            }

            if (styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME)
            {
                // Now try to find a definition for the first paragraph after a heading
                if (tag)
                {
                    wxSimpleHtmlTag* t = tag->GetPrevious(parser.GetTopLevelTag());
                    wxString heading;
                    while (t)
                    {
                        if (t->NameIs(wxT("p")) || t->NameIs(wxT("div")) || t->NameIs(wxT("table")) || t->NameIs(wxT("td")) || t->NameIs(wxT("th")))
                            break;
                        else if (IsHeading(t->GetName()))
                        {
                            heading = t->GetName().Lower();
                            break;
                        }
                        else
                            t = t->GetPrevious(parser.GetTopLevelTag());
                    }
                    if (!heading.IsEmpty())
                    {
                        // E.g. h5 + p
                        wxString c = heading + wxT(" + ") + tagName;
                        wxSimpleHtmlStyle* firstParaStyle = m_cssStyleSheet->FindClass(c);
                        if (firstParaStyle && firstParaStyle->HasRichTextAttr())
                        {
                            attr.Apply(firstParaStyle->GetRichTextAttr());
                            extraInfo.Apply(firstParaStyle->GetExtraInfo());
                        }
                    }
                }
            }
        }
        else if (styleType == wxTEXT_ATTR_CHARACTER_STYLE_NAME) // character style
        {
            // When we add the style to our wxRTC style sheet, we'll check for an existing style and make a new name if necessary.
            // So it doesn't matter if there are several definitions.
            if (!tagName.IsEmpty()) // E.g. span
            {
                wxSimpleHtmlStyle* elementStyle = m_cssStyleSheet->FindClass(tagName);
                if (elementStyle && elementStyle->HasRichTextAttr() && !elementStyle->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(elementStyle->GetRichTextAttr());
                    extraInfo.Apply(elementStyle->GetExtraInfo());
                    suggestedStyleName = elementStyle->GetName();
                }
            }
            wxSimpleHtmlStyle* s = NULL;
            if (tagName != className)
            {
                // E.g. span.thing
                s = m_cssStyleSheet->FindClass(tagName + wxT(".") + className);
                if (s && s->HasRichTextAttr() && !s->GetRichTextAttr().IsDefault())
                {
                    attr.Apply(s->GetRichTextAttr());
                    extraInfo.Apply(s->GetExtraInfo());
                    suggestedStyleName = s->GetName();
                }
            }

            // Now try a top-level class, if we haven't already done it e.g. p, h5
            if (!s && (tagName != className))
            {
                s = m_cssStyleSheet->FindClass(className);
                if (!s)
                {
                    s = new wxSimpleHtmlStyle(className);
                    m_cssStyleSheet->AddStyle(s);
                }
                if (s)
                {
                    if (s->HasRichTextAttr())
                    {
                        attr.Apply(s->GetRichTextAttr());
                        extraInfo.Apply(s->GetExtraInfo());
                    }
                    suggestedStyleName = HTMLStyleToRichTextStyleName(s->GetName());
                }
            }
        }
    }

    int styleCount = 0;

    if (!styleValue.IsEmpty())
    {
        wxSimpleHtmlStyleSheet styleParser;
        wxSimpleHtmlStyle style(wxT("anonymous"));
        if (styleParser.ParseInlineStyle(& style, styleValue))
        {
            // Make an automatic style out of this style,
            // and assign the style name to this paragraph.
            // If we already have a class name, it becomes the parent
            // of the auto style.

            wxSimpleHtmlExtraCSSInfo extraInfo2;
            if (ConvertCSSToRichTextAttr(style, attr, extraInfo2, properties))
                styleCount ++;

            extraInfo.Apply(extraInfo2);
        }
    }

    // Look for any ad-hoc styles
    if ((styleType == wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) && tag)
    {
        wxString align;
        if (tag->GetAttributeValue(align, wxT("align")))
        {
            align = align.Lower();
            if (align == wxT("center"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            else if (align == wxT("left"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
            else if (align == wxT("right"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
            else if (align == wxT("justify"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);
            styleCount ++;
        }
    }
    else
    {
        // Nothing yet.
    }

    // If we have an ad-hoc style, don't suggest a name - will create an automatic style
    if (styleCount > 0)
        suggestedStyleName = wxEmptyString;

    if (suggestedStyleName.Length() > 0 && suggestedStyleName[0] == wxT('.'))
        suggestedStyleName = suggestedStyleName.Mid(1);

    suggestedStyleName.Replace(wxT("."), wxT("_"));

    styleAttr.Apply(attr);

    return true;
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextHTMLAdvHandler::SetBorderStyleForHTMLStyle(wxTextAttrBorder& border, const wxString& style)
{
    if (style == wxT("solid"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
    else if (style == wxT("dotted"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DOTTED);
    else if (style == wxT("dashed"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DASHED);
    else if (style == wxT("double"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DOUBLE);
    else if (style == wxT("groove"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_GROOVE);
    else if (style == wxT("ridge"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_RIDGE);
    else if (style == wxT("inset"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_INSET);
    else if (style == wxT("outset"))
        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_OUTSET);
}

void wxRichTextHTMLAdvHandler::ParseHTMLBorderStyle(wxTextAttrBorder& border, const wxString& attributes1)
{
    // <width> <style> <colour>

    wxString attributes(attributes1);
    attributes.Trim(true); attributes.Trim(false);

    if (attributes == wxT("none"))
    {
        border.Reset();
        return;
    }

    wxStringTokenizer tokenizer(attributes, wxT(" "));
    if (tokenizer.HasMoreTokens())
    {
        wxString widthStr = tokenizer.GetNextToken();
        wxTextAttrDimension dim = ParseRichTextDimension(widthStr, true /* allow points */);
        if (dim.IsValid())
            border.GetWidth() = dim;

        if (tokenizer.HasMoreTokens())
        {
            wxString style = tokenizer.GetNextToken();
            SetBorderStyleForHTMLStyle(border, style);

            if (tokenizer.HasMoreTokens())
            {
                wxString col = tokenizer.GetNextToken();
                wxColour colour(col);
                if (colour.IsOk())
                {
                    border.SetColour(colour);
                }
            }
        }
    }
}

#endif

// Convert a CSS style definition to a wxRichTextAttr
bool wxRichTextHTMLAdvHandler::ConvertCSSToRichTextAttr(wxSimpleHtmlStyle& style, wxRichTextAttr& richAttr, wxSimpleHtmlExtraCSSInfo& extraInfo,
    WXRICHTEXTPROPERTIES& properties, bool useBoxModel)
{
    // Always do this, but eliminate indent later if only looking at box attributes.
    // if (!useBoxModel)
    {
        // First deal with values that need to be handled simultaneously
        wxSimpleHtmlAttribute* leftMarginAttr = style.FindAttribute(wxT("margin-left"));
        wxSimpleHtmlAttribute* indentAttr = style.FindAttribute(wxT("text-indent"));
        if ((leftMarginAttr && leftMarginAttr->GetValue() != wxT("auto")) || indentAttr)
        {
            long leftIndent = 0;
            long firstLineIndent = 0;
            if (leftMarginAttr)
                leftIndent = ParseDimension(leftMarginAttr->GetValue()) * 10.0;
            if (indentAttr)
                firstLineIndent = ParseDimension(indentAttr->GetValue()) * 10.0;
            richAttr.SetLeftIndent(leftIndent + firstLineIndent, - firstLineIndent);
        }
    }

    wxSimpleHtmlAttribute* attr = style.GetFirstAttribute();
    wxString name;
    wxString value;

    bool marginLeftAuto = false, marginRightAuto = false;

    while (attr)
    {
        name = attr->GetName();
        value = attr->GetValue();

        if (name == wxT("text-indent"))
        {
            // Dealt with before the loop
        }
        else if (name == wxT("margin-left"))
        {
            // Dealt with before the loop for non-box-model
#ifdef wxHAVE_RICHTEXT2
            //if (useBoxModel)
            // Test for pt because it's likely we'll only use this for paragraphs.
            if (value == wxT("auto"))
                marginLeftAuto = true;
            else if (value.Find(wxT("pt")) == wxNOT_FOUND)
            {
                richAttr.GetTextBoxAttr().GetMargins().GetLeft() = ParseRichTextDimension(value);
            }
#endif
        }
        else if (name == wxT("margin-right"))
        {
#ifdef wxHAVE_RICHTEXT2
            //if (useBoxModel)
            if (value == wxT("auto"))
                marginRightAuto = true;
            else if (value.Find(wxT("pt")) == wxNOT_FOUND)
            {
                richAttr.GetTextBoxAttr().GetMargins().GetRight() = ParseRichTextDimension(value);
            }
            //else
#endif
                richAttr.SetRightIndent(ParseDimension(value) * 10.0);
        }
        else if (name == wxT("margin-top"))
        {
#ifdef wxHAVE_RICHTEXT2
            //if (useBoxModel)
            if (value.Find(wxT("pt")) == wxNOT_FOUND)
            {
                richAttr.GetTextBoxAttr().GetMargins().GetTop() = ParseRichTextDimension(value);
            }
            //else
#endif
                richAttr.SetParagraphSpacingBefore(ParseDimension(value) * 10.0);
        }
        else if (name == wxT("margin-bottom"))
        {
#ifdef wxHAVE_RICHTEXT2
            //if (useBoxModel)
            if (value.Find(wxT("pt")) == wxNOT_FOUND)
            {
                richAttr.GetTextBoxAttr().GetMargins().GetBottom() = ParseRichTextDimension(value);
            }
            //else
#endif
                richAttr.SetParagraphSpacingAfter(ParseDimension(value) * 10.0);
        }
        else if (name == wxT("margin"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetMargins().GetTop() = dim;
            richAttr.GetTextBoxAttr().GetMargins().GetRight() = dim;
            richAttr.GetTextBoxAttr().GetMargins().GetLeft() = dim;
            richAttr.GetTextBoxAttr().GetMargins().GetBottom() = dim;
#endif
        }
        else if (name == wxT("text-align"))
        {
            if (value == wxT("center"))
                richAttr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            else if (value == wxT("left"))
                richAttr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
            else if (value == wxT("right"))
                richAttr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
            else if (value == wxT("justify"))
                richAttr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);
        }
        else if (name == wxT("line-height"))
        {
            // Jutoh uses line spacing, the normal value of which is 10 in Jutoh but 1.2/120%  in CSS.
            if (value == wxT("normal"))
            {
                richAttr.SetLineSpacing(10);
            }
            else if (value.Find(wxT("%")) != wxNOT_FOUND)
            {
                long v = long(0.5 + DataUtilities::LocaleIndependentStringToDouble(value.BeforeFirst(wxT('%'))) / 12.0);
                if (v != 0)
                {
                    // Don't set less than 100% line spacing
                    if (v < 10)
                        v = 10;
                    richAttr.SetLineSpacing(v);
                }
            }
            else if (DataUtilities::IsAllDigitsOrDecimalPoint(value))
            {
                long v = long(0.5 + DataUtilities::LocaleIndependentStringToDouble(value) / 0.12);
                {
                    // Don't set less than 100% line spacing
                    if (v < 10)
                        v = 10;
                    richAttr.SetLineSpacing(v);
                }
            }
        }
        else if (name == wxT("font-weight"))
        {
            if (value == wxT("bold"))
                richAttr.SetFontWeight(wxFONTWEIGHT_BOLD);
            else if (value == wxT("light"))
                richAttr.SetFontWeight(wxFONTWEIGHT_LIGHT);
            else if (value == wxT("normal"))
                richAttr.SetFontWeight(wxFONTWEIGHT_NORMAL);
            else if (value == wxT("bolder"))
                richAttr.SetFontWeight(wxFONTWEIGHT_BOLD);
            else if (value == wxT("lighter"))
                richAttr.SetFontWeight(wxFONTWEIGHT_LIGHT);
            else if (value == wxT("inherit"))
            {
            }
            else
            {
                // 100 - 900
            }
        }
        else if (name == wxT("font-style"))
        {
            if (value == wxT("italic"))
                richAttr.SetFontStyle(wxFONTSTYLE_ITALIC);
            else if (value == wxT("oblique"))
                richAttr.SetFontStyle(wxFONTSTYLE_SLANT);
            else if (value == wxT("normal"))
                richAttr.SetFontStyle(wxFONTSTYLE_NORMAL);
            else if (value == wxT("inherit"))
            {
            }
        }
        else if (name == wxT("font-family"))
        {
            ParseFontFamily(value, richAttr);
        }
        else if (name == wxT("font-size"))
        {
            int pos;
            // Very approximate mappings from names to actual sizes. Doesn't take into account
            // elements higher in the hierarchy.
            if (value == wxT("xx-small"))
            {
                richAttr.SetFontSize(5);
            }
            else if (value == wxT("x-small"))
            {
                richAttr.SetFontSize(8);
            }
            else if (value == wxT("small"))
            {
                richAttr.SetFontSize(10);
            }
            else if (value == wxT("medium"))
            {
                richAttr.SetFontSize(12);
            }
            else if (value == wxT("large"))
            {
                richAttr.SetFontSize(14);
            }
            else if (value == wxT("x-large"))
            {
                richAttr.SetFontSize(16);
            }
            else if (value == wxT("xx-large"))
            {
                richAttr.SetFontSize(18);
            }
            else if (value == wxT("smaller"))
            {
                richAttr.SetFontSize(10);
            }
            else if (value == wxT("larger"))
            {
                richAttr.SetFontSize(14);
            }
            else if (value == wxT("inherit"))
            {
            }
            else if ((pos = value.Find(wxT("em"))) != wxNOT_FOUND)
            {
                richAttr.SetFontSize(EmToPt(DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos))));
            }
            else if ((pos = value.Find(wxT("pt"))) != wxNOT_FOUND)
            {
                richAttr.SetFontSize((long) DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos)));
            }
            else if ((pos = value.Find(wxT("px"))) != wxNOT_FOUND)
            {
#ifdef wxHAVE_RICHTEXT2
                richAttr.SetFontPixelSize((long) DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos)));
#else
                //Log(wxString::Format(wxT("Ignoring font size in pixels: %s"), value.c_str()));
                richAttr.SetFontSize(PxToPt((long) DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos))));
#endif
            }
            else if ((pos = value.Find(wxT("mm"))) != wxNOT_FOUND)
            {
                double v = DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos)) / 10.0;
                richAttr.SetFontSize(CmToPt(v));
            }
            else if ((pos = value.Find(wxT("cm"))) != wxNOT_FOUND)
            {
                double v = DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos));
                richAttr.SetFontSize(CmToPt(v));
            }
            else if ((pos = value.Find(wxT("in"))) != wxNOT_FOUND)
            {
                double v = DataUtilities::LocaleIndependentStringToDouble(value.Mid(0, pos)) * 2.54;
                richAttr.SetFontSize(CmToPt(v));
            }
            else if ((pos = value.Find(wxT("%"))) != wxNOT_FOUND)
            {
                Log(wxString::Format(wxT("Ignoring font size in percent: %s"), value.c_str()));
            }
            else
            {
                Log(wxString::Format(wxT("Ignoring font size in unrecognised units: %s"), value.c_str()));
            }

            // Sanity check to avoid crash on Mac
            if (richAttr.HasFontSize() && richAttr.GetFontSize() < 2)
                richAttr.SetFontSize(2);
        }
        else if (name == wxT("text-decoration"))
        {
            wxArrayString decors = DataUtilities::StringToArray(value, wxT(","));
            int effects = 0;

            size_t i;
            for (i = 0; i < decors.GetCount(); i++)
            {
                wxString decor = decors[i];
                decor.Trim(true); decor.Trim(false);
            
                if (decor == wxT("underline"))
                    richAttr.SetFontUnderlined(true);
                else if (decor == wxT("line-through"))
                    effects |= wxTEXT_ATTR_EFFECT_STRIKETHROUGH;
                else if (decor == wxT("none"))
                {
                }
                else if (decor == wxT("blink"))
                {
                }
                else if (decor == wxT("overline"))
                {
                }
                else if (decor == wxT("normal"))
                {
                }
            }
            if (effects)
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|effects);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|effects);
            }
        }
        else if (name == wxT("text-transform"))
        {
            if (value == wxT("uppercase"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_CAPITALS);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_CAPITALS);
            }
            else if (value == wxT("capitalize"))
            {
            }
            else if (value == wxT("lowercase"))
            {
            }
            else if (value == wxT("none"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_CAPITALS);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_CAPITALS);
            }
        }
        else if (name == wxT("vertical-align"))
        {
            if (value == wxT("super"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
            }
            else if (value == wxT("sub"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
            }
            // Also: baseline, top, text-top, middle, bottom, text-bottom, <length>, <%>
#ifdef wxHAVE_RICHTEXT2
            // Can't do this as in wxRTC, refers to aligning the content, not this element.
            // 2014-03-09: try this anyway since otherwise we don't get cell alignment
#if 1
            else if (value == wxT("middle"))
            {
                richAttr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);
            }
            else if (value == wxT("bottom"))
            {
                richAttr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM);
            }
            else if (value == wxT("top"))
            {
                richAttr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);
            }
#endif
#endif
        }
        else if (name == wxT("font-effect"))
        {
            // I don't think this property actually exists! Maybe it was a non-standard one back in the mists of time.
            if (value == wxT("emboss"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_EMBOSS);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_EMBOSS);
            }
            else if (value == wxT("engrave"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_ENGRAVE);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_ENGRAVE);
            }
            else if (value == wxT("outline"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_OUTLINE);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_OUTLINE);
            }
        }
        else if (name == wxT("color") || name == wxT("background-color"))
        {
            if (!value.IsEmpty())
            {
                wxColour colour(ParseColour(value));
                if (colour.IsOk())
                {
                    if (name == wxT("color"))
                        richAttr.SetTextColour(colour);
                    else if (name == wxT("background-color"))
                        richAttr.SetBackgroundColour(colour);
                }
            }
        }
        else if (name == wxT("font-variant"))
        {
            // normal, small-caps, inherit
            if (value == wxT("small-caps"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            }
            else if (value == wxT("none"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            }
        }
        else if (name == wxT("font"))
        {
            // caption, icon, menu, message-box, small-caption, status-bar, inherit,
            // <font-style>, <font-variant>, <font-weight>, <font-size>/<line-height>, <font-family>
        }
        else if (name == wxT("list-style-type"))
        {
            if (value == wxT("none"))
            {
                richAttr.SetBulletName(wxEmptyString); // TODO: consider "unordered", "ordererd"
                richAttr.SetFlags(richAttr.GetFlags() & ~wxTEXT_ATTR_BULLET_NAME);
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_SYMBOL);
                richAttr.SetBulletText(wxEmptyString);
            }
            else if (value == wxT("disc") || value == wxT("circle"))
            {
                richAttr.SetBulletName(wxT("standard/circle"));
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_SYMBOL );
            }
            else if (value == wxT("square"))
            {
                richAttr.SetBulletName(wxT("standard/square"));
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_SYMBOL );
            }
            else if (value == wxT("decimal"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_ARABIC);
            }
            else if (value == wxT("decimal-leading-zero"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_ARABIC);
            }
            else if (value == wxT("armenian"))
            {
            }
            else if (value == wxT("georgian"))
            {
            }
            else if (value == wxT("lower-alpha"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER);
            }
            else if (value == wxT("upper-alpha"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER);
            }
            else if (value == wxT("lower-greek"))
            {
            }
            else if (value == wxT("lower-latin"))
            {
            }
            else if (value == wxT("upper-latin"))
            {
            }
            else if (value == wxT("lower-roman"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER);
            }
            else if (value == wxT("upper-roman"))
            {
                richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER);
            }
            else if (value == wxT("inherit"))
            {
            }
        }
        else if (name == wxT("list-style-position"))
        {
            // inside, outside, inherit
        }
        else if (name == wxT("list-style-image"))
        {
            // URL, inherit, none
            // Not currently implemented, so use standard name instead.
            // In wxRTC, need to use bullet name to retrieve a bitmap from e.g. memory, perhaps,
            // or have an image store associated with the buffer.
            richAttr.SetBulletName(wxT("standard/circle"));
            richAttr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_SYMBOL );
        }
        else if (name == wxT("list-style"))
        {
            // shorthand property for all list properties. Order is important but some values can be missing.
            // <list-style-type>, <list-style-position>, <list-style-image>, inherit
            // E.g. list-style: square url("sqpurple.gif");
        }
        else if (name == wxT("page-break-before"))
        {
            if (value == wxT("always"))
                richAttr.SetPageBreak();
#ifdef wxHAVE_RICHTEXT2
            else if (value == wxT("avoid"))
                richAttr.SetFlags(richAttr.GetFlags()|wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE);
#endif
        }
        else if (name == wxT("page-break-after"))
        {
            if (value == wxT("always"))
            {
                // Can't represent in wxRTC
            }
#ifdef wxHAVE_RICHTEXT2
            else if (value == wxT("avoid"))
                richAttr.SetFlags(richAttr.GetFlags()|wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER);
#endif
        }
        else if (name == wxT("direction"))
        {
#ifdef wxHAVE_RICHTEXT2
            // ltr, rtl
            if (value == wxT("rtl"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_RTL);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_RTL);
            }
            else if (value == wxT("ltr"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()&~wxTEXT_ATTR_EFFECT_RTL);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_RTL);
            }
#endif
        }
        else if (name == wxT("adobe-hyphenate") || name == wxT("hyphens") ||
                 name == wxT("-moz-hyphens") || name == wxT("-webkit-hyphens"))
        {
#ifdef wxHAVE_RICHTEXT2
            if (value == wxT("none"))
            {
                richAttr.SetTextEffects(richAttr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION);
                richAttr.SetTextEffectFlags(richAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION);
            }
#endif
        }
        else if (name == wxT("letter-spacing"))
        {
            // normal, <length>
#ifdef wxHAVE_RICHTEXT2
            properties.SetProperty(wxT("Letter spacing"), value);
#endif
        }
        else if (name == wxT("text-shadow"))
        {
            // none, <color>, <length>
        }
        else if (name == wxT("unicode-bidi"))
        {
            // normal, embed, bidi-override
        }
        else if (name == wxT("white-space"))
        {
#ifdef wxHAVE_RICHTEXT2
            // normal, pre, nowrap
            if (value == wxT("normal"))
                richAttr.GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_NORMAL);
            else if (value == wxT("nowrap"))
                richAttr.GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_NO_WRAP);
            else if (value == wxT("pre"))
                richAttr.GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED);
            else if (value == wxT("pre-line"))
                richAttr.GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED_LINE);
            else if (value == wxT("pre-wrap"))
                richAttr.GetTextBoxAttr().SetWhitespaceMode(wxTEXT_BOX_ATTR_WHITESPACE_PREFORMATTED_WRAP);
#endif
        }
        else if (name == wxT("word-spacing"))
        {
            // normal, <length>
        }
        else if (name == wxT("padding-left"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
#endif
        }
        else if (name == wxT("padding-right"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetRight() = dim;
#endif
        }
        else if (name == wxT("padding-top"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetTop() = dim;
#endif
        }
        else if (name == wxT("padding-bottom"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
#endif
        }
        else if (name == wxT("padding"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetTop() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetRight() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
#endif
        }
        else if (name == wxT("width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetSize().GetWidth() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("height"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetSize().GetHeight() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("max-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetMaxSize().GetWidth() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("max-height"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetMaxSize().GetHeight() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("min-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetMinSize().GetWidth() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("min-height"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetMinSize().GetWidth() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("border-collapse"))
        {
            // Specifies single border, not double
            // collapse
#ifdef wxHAVE_RICHTEXT2
            if (value == wxT("collapse"))
                richAttr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);
            else if (value == wxT("separate"))
                richAttr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_NONE);
#endif
        }
        else if (name == wxT("border-radius"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value, true);
            richAttr.GetTextBoxAttr().SetCornerRadius(dim);
#endif
        }
        else if (name == wxT("border-spacing"))
        {
#ifdef wxHAVE_RICHTEXT2
            // Applying to table only - interpret as table padding, which causes
            // inter-cell spacing.
            wxTextAttrDimension dim = ParseRichTextDimension(value);
            richAttr.GetTextBoxAttr().GetPadding().GetTop() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetRight() = dim;
            richAttr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
#endif
        }
        else if (name == wxT("border"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseHTMLBorderStyle(richAttr.GetTextBoxAttr().GetBorder().GetTop(), value);
            richAttr.GetTextBoxAttr().GetBorder().GetLeft() = richAttr.GetTextBoxAttr().GetBorder().GetTop();
            richAttr.GetTextBoxAttr().GetBorder().GetRight() = richAttr.GetTextBoxAttr().GetBorder().GetTop();
            richAttr.GetTextBoxAttr().GetBorder().GetBottom() = richAttr.GetTextBoxAttr().GetBorder().GetTop();
#endif
        }
        else if (name == wxT("border-bottom"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseHTMLBorderStyle(richAttr.GetTextBoxAttr().GetBorder().GetBottom(), value);
#endif
        }
        else if (name == wxT("border-left"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseHTMLBorderStyle(richAttr.GetTextBoxAttr().GetBorder().GetLeft(), value);
#endif
        }
        else if (name == wxT("border-right"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseHTMLBorderStyle(richAttr.GetTextBoxAttr().GetBorder().GetRight(), value);
#endif
        }
        else if (name == wxT("border-top"))
        {
            // Shorthand properties
            // <width> <style> <colour>
#ifdef wxHAVE_RICHTEXT2
            ParseHTMLBorderStyle(richAttr.GetTextBoxAttr().GetBorder().GetTop(), value);
#endif
        }
        else if (name == wxT("border-bottom-color"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxColour col(ParseColour(value));
            if (col.IsOk())
                richAttr.GetTextBoxAttr().GetBorder().GetBottom().SetColour(col);
#endif
        }
        else if (name == wxT("border-bottom-style"))
        {
#ifdef wxHAVE_RICHTEXT2
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetBottom(), value);
#endif
        }
        else if (name == wxT("border-bottom-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetBorder().GetBottom().SetWidth(ParseRichTextDimension(value, true));
#endif            
        }
        else if (name == wxT("border-top-color"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxColour col(ParseColour(value));
            if (col.IsOk())
                richAttr.GetTextBoxAttr().GetBorder().GetTop().SetColour(col);
#endif
        }
        else if (name == wxT("border-top-style"))
        {
#ifdef wxHAVE_RICHTEXT2
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetTop(), value);
#endif
        }
        else if (name == wxT("border-top-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetBorder().GetTop().SetWidth(ParseRichTextDimension(value, true));
#endif            
        }
        else if (name == wxT("border-left-color"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxColour col(ParseColour(value));
            if (col.IsOk())
                richAttr.GetTextBoxAttr().GetBorder().GetLeft().SetColour(col);
#endif
        }
        else if (name == wxT("border-left-style"))
        {
#ifdef wxHAVE_RICHTEXT2
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetLeft(), value);
#endif
        }
        else if (name == wxT("border-left-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetBorder().GetLeft().SetWidth(ParseRichTextDimension(value, true));
#endif            
        }
        else if (name == wxT("border-right-color"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxColour col(ParseColour(value));
            if (col.IsOk())
                richAttr.GetTextBoxAttr().GetBorder().GetRight().SetColour(col);
#endif
        }
        else if (name == wxT("border-right-style"))
        {
#ifdef wxHAVE_RICHTEXT2
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetRight(), value);
#endif
        }
        else if (name == wxT("border-right-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetBorder().GetRight().SetWidth(ParseRichTextDimension(value, true));
#endif            
        }
        else if (name == wxT("border-color"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxColour col(ParseColour(value));
            if (col.IsOk())
            {
                richAttr.GetTextBoxAttr().GetBorder().GetLeft().SetColour(col);
                richAttr.GetTextBoxAttr().GetBorder().GetTop().SetColour(col);
                richAttr.GetTextBoxAttr().GetBorder().GetRight().SetColour(col);
                richAttr.GetTextBoxAttr().GetBorder().GetBottom().SetColour(col);
            }
#endif
        }
        else if (name == wxT("border-style"))
        {
#ifdef wxHAVE_RICHTEXT2
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetTop(), value);
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetBottom(), value);
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetLeft(), value);
            SetBorderStyleForHTMLStyle(richAttr.GetTextBoxAttr().GetBorder().GetRight(), value);
#endif
        }
        else if (name == wxT("border-width"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxTextAttrDimension dim = ParseRichTextDimension(value, true);
            richAttr.GetTextBoxAttr().GetBorder().GetTop().SetWidth(dim);
            richAttr.GetTextBoxAttr().GetBorder().GetBottom().SetWidth(dim);
            richAttr.GetTextBoxAttr().GetBorder().GetLeft().SetWidth(dim);
            richAttr.GetTextBoxAttr().GetBorder().GetRight().SetWidth(dim);
#endif            
        }
        else if (name == wxT("background-image") || name == wxT("background-repeat") || name == wxT("background-attachment") || name == wxT("background-position"))
        {
        }
        else if (name == wxT("visibility"))
        {
            // hidden, normal
            // If hidden, takes up same space as before
        }
        else if (name == wxT("display"))
        {
            // none, inline (can make a list a horizontal series of items), block
            // If not displayed, takes no space
        }
        else if (name == wxT("position"))
        {
            // absolute, fixed, relative, static, inherit
        }
        else if (name == wxT("left"))
        {
            // auto, <length>, <%>, inherit
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetLeft() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("right"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetRight() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("top"))
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetTop() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("bottom") )
        {
#ifdef wxHAVE_RICHTEXT2
            richAttr.GetTextBoxAttr().GetBottom() = ParseRichTextDimension(value);
#endif
        }
        else if (name == wxT("z-index"))
        {
            // <number>, auto, inherit
        }
        else if (name == wxT("clip"))
        {
            // <shape>, auto, inherit
        }
        else if (name == wxT("cursor"))
        {
            // <url>, auto, crosshair, default, pointer, move, e-resize, ne-resize, nw-resize, n-resize, se-resize, sw-resize, s-resize, w-resize, text, wait, help
        }
        else if (name == wxT("overflow"))
        {
            // auto, hidden, scroll, visible, inherit
        }
        else if (name == wxT("clear"))
        {
            // left, right, both, none, inherit
#ifdef wxHAVE_RICHTEXT2
            if (value == wxT("left"))
                richAttr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_LEFT);
            else if (value == wxT("right"))
                richAttr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_RIGHT);
            else if (value == wxT("both"))
                richAttr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_BOTH);
            else if (value == wxT("none"))
                richAttr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_NONE);
#endif
        }
        else if (name == wxT("float"))
        {
            // left, right, none, inherit
#ifdef wxHAVE_RICHTEXT2
            if (value == wxT("left"))
                richAttr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
            else if (value == wxT("right"))
                richAttr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
            else if (value == wxT("none"))
                richAttr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_NONE);
#endif
        }
        else if (name == wxT("caption-side"))
        {
            if (value == wxT("top"))
                extraInfo.m_captionSide = wxSimpleHtmlExtraCSSInfo::CaptionSide_Top;
            else if (value == wxT("bottom"))
                extraInfo.m_captionSide = wxSimpleHtmlExtraCSSInfo::CaptionSide_Bottom;
        }
        else if (name == wxT("box-shadow"))
        {
#ifdef wxHAVE_RICHTEXT2
#if wxRICHTEXT_USE_SHADOW
            wxArrayString shadow = DataUtilities::StringToArray(value, wxT(" "));
            if (shadow.GetCount() > 1)
            {
                richAttr.GetTextBoxAttr().GetShadow().SetValid(true);
                richAttr.GetTextBoxAttr().GetShadow().SetOffsetX(ParseRichTextDimension(shadow[0], true));
                richAttr.GetTextBoxAttr().GetShadow().SetOffsetY(ParseRichTextDimension(shadow[1], true));

                wxColour colour;
                if (shadow.GetCount() > 2)
                {
                    if (shadow[2] == wxT("inset"))
                    {
                    }
                    else if (shadow[2].Find(wxT("cm")) == wxNOT_FOUND && shadow[2].Find(wxT("mm")) == wxNOT_FOUND &&
                        shadow[2].Find(wxT("in")) == wxNOT_FOUND && shadow[2].Find(wxT("pt")) == wxNOT_FOUND &&
                        shadow[2].Find(wxT("px")) == wxNOT_FOUND)
                    {
                        colour = ParseColour(shadow[2]);
                    }
                    else
                    {
                        richAttr.GetTextBoxAttr().GetShadow().SetBlurDistance(ParseRichTextDimension(shadow[2], true));

                        if (shadow.GetCount() > 3)
                        {
                            if (shadow[3] == wxT("inset"))
                            {
                            }
                            else if (shadow[3].Find(wxT("cm")) == wxNOT_FOUND && shadow[3].Find(wxT("mm")) == wxNOT_FOUND &&
                                shadow[3].Find(wxT("in")) == wxNOT_FOUND && shadow[3].Find(wxT("pt")) == wxNOT_FOUND &&
                                shadow[3].Find(wxT("px")) == wxNOT_FOUND)
                            {
                                colour = ParseColour(shadow[3]);
                            }
                            else
                            {
                                richAttr.GetTextBoxAttr().GetShadow().SetSpread(ParseRichTextDimension(shadow[3], true));

                                if (shadow.GetCount() > 4)
                                {
                                    if (shadow[4] == wxT("inset"))
                                    {
                                    }
                                    else
                                        colour = ParseColour(shadow[4]);
                                }
                            }
                        }
                    }
                }
                if (colour.IsOk())
                    richAttr.GetTextBoxAttr().GetShadow().SetColour(colour);
            }
#endif
#endif
        }
        else
        {
            wxString n(style.GetName());
#ifdef __WXDEBUG__
            Log(wxString::Format(wxT("Unrecognised CSS attribute %s in style %s."), name.c_str(), n.c_str()));
#else
            Log(wxString::Format(wxT("Unrecognised CSS attribute %s."), name.c_str()));
#endif
        }

        attr = attr->GetNextAttribute();
    }

#ifdef wxHAVE_RICHTEXT2
    // auto left and right auto indicate an attempt to centre an element such as a table
    if (marginLeftAuto && marginRightAuto)
        properties.SetProperty(wxT("CentreElement"), true);
#endif

    // JACS 2026-02-28
    // EXPERIMENTAL: if no weight or style, deduce from font name
#ifdef __WXDEBUG__
    if (richAttr.GetFontFaceName() == wxT("Georgia Italic"))
    {
        int i = 0;
        i ++;
    }
#endif

    if (richAttr.HasFontFaceName() && (!richAttr.HasFontItalic() || (richAttr.GetFontStyle() == wxFONTSTYLE_NORMAL)) && richAttr.GetFontFaceName().Lower().Find(wxT("italic")) != wxNOT_FOUND)
    {
        richAttr.SetFontStyle(wxFONTSTYLE_ITALIC);
    }
    if (richAttr.HasFontFaceName() && (!richAttr.HasFontWeight() || (richAttr.GetFontWeight() == wxFONTWEIGHT_NORMAL)) && richAttr.GetFontFaceName().Lower().Find(wxT("bold")) != wxNOT_FOUND)
    {
        richAttr.SetFontWeight(wxFONTWEIGHT_BOLD);
    }

    return true;
}

#endif

// Parse font family spec
bool wxRichTextHTMLAdvHandler::ParseFontFamily(const wxString& value, wxRichTextAttr& richAttr)
{
    static wxArrayString s_systemFonts;
    if (s_systemFonts.GetCount() == 0)
    {
        wxFontEnumerator fontEnum;
        fontEnum.EnumerateFacenames();
        s_systemFonts = fontEnum.GetFacenames();
    }

    wxArrayString allFaces;

    wxArrayString families = DataUtilities::StringToArray(value, wxT(","));
    size_t i;
    for (i = 0; i < families.GetCount(); i++)
    {
        wxString family = families[i];
        family.Trim(true); family.Trim(false);

        if (!family.IsEmpty() && (family[0] == wxT('\'') || family[0] == wxT('"')))
            family = family.Mid(1);
        if (!family.IsEmpty() && (family[family.Length()-1] == wxT('\'') || family[family.Length()-1] == wxT('"')))
            family = family.Mid(0, family.Length()-1);

        if (family == wxT("inherit"))
        {
        }
#if wxCHECK_VERSION(2,9,0)
        else if (family == wxT("sans-serif"))
            richAttr.SetFontFamily(wxFONTFAMILY_SWISS);
        else if (family == wxT("serif"))
            richAttr.SetFontFamily(wxFONTFAMILY_ROMAN);
        else if (family == wxT("cursive"))
            richAttr.SetFontFamily(wxFONTFAMILY_SCRIPT);
        else if (family == wxT("fantasy"))
            richAttr.SetFontFamily(wxFONTFAMILY_DECORATIVE);
        else if (family == wxT("monospace"))
            richAttr.SetFontFamily(wxFONTFAMILY_MODERN);
        else
#endif
            allFaces.Add(family);
    }

    if (allFaces.GetCount() == 0)
        return true;

    // First see if it's an embedded font that we already identified as being in our CSS
    for (i = 0; i < allFaces.GetCount(); i++)
    {
        wxString name(allFaces[i]);
        if (m_embeddedFonts.Index(name) != wxNOT_FOUND)
        {
            richAttr.SetFontFaceName(name);
            return true;
        }
    }
    
    if (GetFontSubstitutionMethod() != FontSubstitution_Compatibility && GetFontSubstitutionMethod() != FontSubstitution_Always)
    {
        for (i = 0; i < allFaces.GetCount(); i++)
        {
            if (s_systemFonts.Index(allFaces[i]) != wxNOT_FOUND)
            {
                richAttr.SetFontFaceName(allFaces[i]);
                return true;
            }
        }
    }

    if (GetFontSubstitutionMethod() == FontSubstitution_None)
    {
        richAttr.SetFontFaceName(allFaces[0]);
        return true;
    }

    for (i = 0; i < allFaces.GetCount(); i++)
    {
        wxString family(allFaces[i]);

        if (GetFontSubstitutionMethod() == FontSubstitution_Always || GetFontSubstitutionMethod() == FontSubstitution_IfFontNotFound)
        {
            if (GetFontSubstitutionTable())
                richAttr.SetFontFaceName(RichTextUtilities::SubstituteFont(family, s_systemFonts, GetFontSubstitutionMethod(), wxEmptyString, GetFontSubstitutionTable(), NULL));
            else
                richAttr.SetFontFaceName(family);

            // Favour a font that's actually found in this system
            if (s_systemFonts.Index(richAttr.GetFontFaceName()) != wxNOT_FOUND)
                return true;
        }
        else if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility || GetFontSubstitutionMethod() == FontSubstitution_Minimal)
        {
            wxFontFamily fontFamily = wxFONTFAMILY_DEFAULT;
            wxString facename = m_fontSubstitutor.Substitute(family, & fontFamily);

#if wxCHECK_VERSION(2,9,0)
            if (!richAttr.HasFontFamily() && fontFamily != wxFONTFAMILY_DEFAULT)
                richAttr.SetFontFamily(fontFamily);
#endif

            richAttr.SetFontFaceName(facename);

            // Favour a font that's actually found in this system
            if (s_systemFonts.Index(richAttr.GetFontFaceName()) != wxNOT_FOUND)
                return true;
        }
    }

    return true;
}

// Parse semicolon CSS attributes into a wxRichTextVariantArray
bool wxRichTextHTMLAdvHandler::ParseCSS(const wxString& css, wxRichTextVariantArray& arr)
{
    wxArrayString properties(DataUtilities::StringToArray(css, wxT(";")));
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wxString v(properties[i]);
        if (!v.IsEmpty() && v.Find(wxT(':')) != wxNOT_FOUND)
        {
            wxString name(v.BeforeFirst(wxT(':')));
            wxString value(v.AfterFirst(wxT(':')));
            name.Trim(true); name.Trim(false);
            value.Trim(true); value.Trim(false);
            arr.Add(wxVariant(value, name));
        }
    }
    return true;
}

// Emit semicolon CSS attributes from a wxRichTextVariantArray to a text stream
bool wxRichTextHTMLAdvHandler::EmitCSS(wxRichTextVariantArray& arr, wxTextOutputStream& textStream, const wxString& sep)
{
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        textStream << sep << arr[i].GetName() << wxT(": ") << arr[i].GetString() << wxT(";"); 
    }
    return true;
}

// Emit semicolon CSS attributes from a wxRichTextVariantArray to a string
bool wxRichTextHTMLAdvHandler::EmitCSS(wxRichTextVariantArray& arr, wxString& str, const wxString& sep)
{
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        str << sep << arr[i].GetName() << wxT(": ") << arr[i].GetString() << wxT(";"); 
    }
    return true;
}

// Merge one array with another. If doOverride is true, override arr1 values with clashing arr2 values.
bool wxRichTextHTMLAdvHandler::Merge(wxRichTextVariantArray& arr1, const wxRichTextVariantArray& arr2, bool doOverride)
{
    size_t i;
    for (i = 0; i < arr2.GetCount(); i++)
    {
        int found = -1;
        size_t j;
        for (j = 0; j < arr1.GetCount(); j++)
        {
            if (arr1[j].GetName() == arr2[i].GetName())
            {
                found = (int) j;
                break;
            }
        }
        if (found == -1)
            arr1.Add(arr2[i]);
        else
        {
            if (doOverride)
                arr1[found] = arr2[i];
        }
    }
    return true;
}

void wxRichTextHTMLAdvHandler::Log(const wxString& msg)
{
    if (!m_errorLog.IsEmpty() && msg != wxT("\n"))
        m_errorLog += wxT("\n");
    m_errorLog += msg;
}

// Use progress notifier to notify app about progress.
bool wxRichTextHTMLAdvHandler::Notify(const wxString& msg)
{
    if (GetProgress())
        return GetProgress()->UpdateDetail(msg);
    else
        return true;
}

// Start abbreviating style names
void wxRichTextHTMLAdvHandler::StartStylesheetOptimization(int options)
{
    sm_styleSheetOptimizationOptions = options;
    if (!sm_abbreviatedStyleHashMap && options)
    {
        sm_abbreviatedStyleHashMap = new wxRichTextStringHashMap;
        sm_paragraphStyleCounter = 1;
        sm_characterStyleCounter = 1;
    }
}

// End abbreviating style names
void wxRichTextHTMLAdvHandler::EndStylesheetOptimization()
{
    if (sm_abbreviatedStyleHashMap)
    {
        delete sm_abbreviatedStyleHashMap;
        sm_abbreviatedStyleHashMap = NULL;
    }
    sm_styleSheetOptimizationOptions = 0;
}

// Set character substitutions
void wxRichTextHTMLAdvHandler::SetCharacterSubstitions(const wxArrayString& from, const wxArrayString& to)
{
    m_characterSubstitutionsFrom = from;
    m_characterSubstitutionsTo = to;
    wxASSERT(from.GetCount() == to.GetCount());
}

// Make the image name safe for ereaders, mainly removing spaces
wxString wxRichTextHTMLAdvHandler::MakeImageNameSafe(const wxString& imageName)
{
    if (imageName.IsEmpty())
        return imageName;

    return FileUtilities::MakeValidFilename(GetRootImageName(imageName), false /* allow spaces */, true /* allow full stop */, true /* allow Unicode */);
}

// Is this paragraph preformatted?
bool wxRichTextHTMLAdvHandler::IsPreformatted(const wxString& style) const
{
    if (GetPreformattedStyle().IsEmpty())
        return false;

    wxStringMatch match(GetPreformattedStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Is this style code?
bool wxRichTextHTMLAdvHandler::IsCode(const wxString& style) const
{
    if (GetCodeStyle().IsEmpty())
        return false;

    wxStringMatch match(GetCodeStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Is this a blockquote style?
bool wxRichTextHTMLAdvHandler::IsBlockquote(const wxString& style) const
{
    if (GetBlockquoteStyle().IsEmpty())
        return false;

    wxStringMatch match(GetBlockquoteStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Is this a caption paragraph?
bool wxRichTextHTMLAdvHandler::IsCaptionParagraph(const wxString& paraStyle) const
{
    if (GetCaptionStyles().IsEmpty())
        return false;

    wxStringMatch match(GetCaptionStyles(), wxT("|"), true /* ignore spaces */);
    return match.Matches(paraStyle);
}

wxString wxRichTextHTMLAdvHandler::PopObjectTag()
{
    if (m_objectTagStack.GetCount() > 0)
    {
        wxString tag = m_objectTagStack[m_objectTagStack.GetCount()-1];
        int idx = m_objectTagStack.GetCount()-1;
        m_objectTagStack.RemoveAt(idx);
        m_objectTagIdStack.RemoveAt(idx);
        return tag;
    }
    else
        return wxEmptyString;
}

wxString wxRichTextHTMLAdvHandler::GenerateTagId()
{
    return DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535);
}

// Returns the valid phonemes and alphabets for the given attribute values and
// the currently valid alphabets set by the application.
// phonemeValue and alphabetValue may contain several comma-separated alternatives each.
bool wxRichTextHTMLAdvHandler::GetValidPhonemes(const wxString& phonemeValue, const wxString& alphabetValue,
        wxArrayString& phonemes, wxArrayString& alphabets)
{
    // First get the phonemes and alphabets specified in the given values.
    // Use SplitString and not StringToArray to avoid spaces in phonemes from being eaten.
    wxArrayString initialPhonemeValues = DataUtilities::SplitString(phonemeValue, wxT(","));
    wxArrayString initialAlphabetValues = DataUtilities::SplitString(alphabetValue, wxT(","));

    size_t i;
#if 0
    wxCSSPropertyParser phonemeParser(phonemeValue);
    for (i = 0; i < phonemeParser.GetAlternatives().GetCount(); i++)
    {
        // Assume one distinct identifer per comma-separated alternative
        initialPhonemeValues.Add(phonemeParser.GetAlternatives()[i].GetValue(0));
    }

    wxCSSPropertyParser alphabetParser(alphabetValue);
    for (i = 0; i < alphabetParser.GetAlternatives().GetCount(); i++)
    {
        // Assume one distinct identifer per comma-separated alternative
        initialAlphabetValues.Add(alphabetParser.GetAlternatives()[i].GetValue(0));
    }
#endif

    // Deal with the case where we only have one phoneme and we haven't specified an alphabet.
    // Since we don't know the alphabet, just let it through.
    if (initialPhonemeValues.GetCount() == 1 && initialAlphabetValues.GetCount() == 0)
    {
        phonemes.Add(initialPhonemeValues[0]);
        alphabets.Add(wxEmptyString);

        return true;
    }

    if (initialPhonemeValues.GetCount() == 0)
        return false;

    if (initialPhonemeValues.GetCount() > initialAlphabetValues.GetCount())
        return false;

    wxArrayString validAlphabets(DataUtilities::StringToArray(GetValidAlphabets(), wxT(",")));

    // If valid alphabets aren't specified, return all phonemes.
    if (validAlphabets.GetCount() == 0)
    {
        phonemes = initialPhonemeValues;
        alphabets = initialAlphabetValues;
        return phonemes.GetCount() > 0;
    }

    for (i = 0; i < initialPhonemeValues.GetCount(); i++)
    {
        wxString alphabet(initialAlphabetValues[i]);

        size_t j;
        for (j = 0; j < validAlphabets.GetCount(); j++)
        {
            wxString validAlphabet(validAlphabets[j]);
            if ((alphabet == validAlphabet) || alphabet.Matches(validAlphabet))
            {
                phonemes.Add(initialPhonemeValues[i]);
                alphabets.Add(initialAlphabetValues[i]);
                break;
            }
        }
    }

    return phonemes.GetCount() > 0;
}

// Are any KF7 compatibility options on?
bool wxRichTextHTMLAdvHandler::HasAnyKF7Compatibility() const
{
    if (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        return false;

    if (m_kf7Compatibility.GetCount() == 0 || m_kf7Compatibility.Index(wxT("all")) != wxNOT_FOUND)
        return true;

    if (m_kf7Compatibility.Index(wxT("none")) != wxNOT_FOUND)
        return false;

    return true;
}

// Is this KF7 compatibility feature enabled? Always returns true if m_kf7Compatibility contains
// all or is empty.
bool wxRichTextHTMLAdvHandler::HasKF7Compatibility(const wxString& keyword) const
{
    if (!HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        return false;

    if (m_kf7Compatibility.GetCount() == 0 || m_kf7Compatibility.Index(wxT("all")) != wxNOT_FOUND)
        return true;

    if (m_kf7Compatibility.Index(wxT("none")) != wxNOT_FOUND)
        return false;

    size_t i;
    for (i = 0; i < m_kf7Compatibility.GetCount(); i++)
    {
        const wxString& str(m_kf7Compatibility[i]);
        // Matches against table if keyword is tablespacing, i.e.
        // can specify that all table features should match.
        if ((str == keyword) || (keyword.Find(str) == 0))
            return true;
    }

    return false;
}

void wxFontSubstitutor::Init()
{
#if 0
    // Not used
    if (m_availableFacenames.GetCount() == 0)
    {
        wxFontEnumerator fontEnum;
        fontEnum.EnumerateFacenames();
        m_availableFacenames = fontEnum.GetFacenames();
    }
#endif

    // Disabling some of these to prevent frustrating font changes.
    // We need a better mechanism for controlling the substitutions
    // at the application level.
    
    AddReplacement(wxT("serif"), wxT("Times New Roman"), wxFONTFAMILY_ROMAN);
    // AddReplacement(wxT("Times"), wxT("Times New Roman"), wxFONTFAMILY_ROMAN);
    // AddReplacement(wxT("Roman"), wxT("Times New Roman"), wxFONTFAMILY_ROMAN);
    // AddReplacement(wxT("Courier"), wxT("Courier New"), wxFONTFAMILY_MODERN);
    AddReplacement(wxT("monospace"), wxT("Courier New"), wxFONTFAMILY_MODERN);
#ifdef __WXMSW__
    AddReplacement(wxT("sans-serif"), wxT("Arial"), wxFONTFAMILY_SWISS);
    AddReplacement(wxT("cursive"), wxT("Comic Sans MS"), wxFONTFAMILY_DECORATIVE);
    AddReplacement(wxT("Swiss"), wxT("Arial"), wxFONTFAMILY_SWISS);
    AddReplacement(wxT("Helvetica"), wxT("Arial"), wxFONTFAMILY_SWISS);
#else
    AddReplacement(wxT("sans-serif"), wxT("Helvetica"), wxFONTFAMILY_SWISS);
    AddReplacement(wxT("cursive"), wxT("Comic Sans"), wxFONTFAMILY_DECORATIVE);
    //AddReplacement(wxT("Swiss"), wxT("Helvetica"), wxFONTFAMILY_SWISS);
    //AddReplacement(wxT("Arial"), wxT("Helvetica"), wxFONTFAMILY_SWISS);
#endif
}

bool wxFontSubstitutor::ReadFromString(const wxString& text)
{
    Clear();

    wxStringTokenizer tokenizer(text, wxT(";|"));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();

        wxString match = token.BeforeFirst(wxT(':'));
        match.Trim(true); match.Trim(false);

        wxString value = token.AfterFirst(wxT(':'));
        value.Trim(true); value.Trim(false);

        if (!match.IsEmpty() && !value.IsEmpty())
            AddReplacement(match, value);
    }
    return true;
}

void wxFontSubstitutor::Clear()
{
    m_matches.Clear();
    m_replacements.Clear();
    m_families.Clear();
}

void wxFontSubstitutor::AddReplacement(const wxString& match, const wxString& replace, wxFontFamily fontFamily)
{
    m_matches.Add(match);
    m_replacements.Add(replace);
    m_families.Add(fontFamily);
}

wxString wxFontSubstitutor::Substitute(const wxString& original, wxFontFamily* fontFamily)
{
    if (!IsInitialized())
        Init();

    int idx = -1;
    size_t i;
    for (i = 0; i < m_matches.GetCount(); i++)
    {
        if (m_matches[i] == original)
        //if (original.Find(m_matches[i]) != wxNOT_FOUND)
        {
            idx = i;
            break;
        }
    }

    if (idx != -1 && fontFamily != NULL)
        (*fontFamily) = (wxFontFamily) m_families[idx];

    if (idx == -1) // || (m_availableFacenames.Index(original) != wxNOT_FOUND)
        return original;
    else
        return m_replacements[idx];
}

void wxImageFileTable::ResolveClash(const wxString& originalName, wxString& actualName)
{
    actualName = originalName;
    int idx = m_names.Index(originalName);
    if (idx != -1 && m_autoGenerated[idx] == 1)
    {
        int idx2 = m_renamedOriginalNames.Index(originalName);
        if (idx2 != -1)
        {
            actualName = m_renamedNewNames[idx2];
        }
        else if (idx2 == -1)
        {
            wxString rootName = originalName;
            FileUtilities::StripExtension(rootName);
            wxString ext = FileUtilities::GetExtension(originalName);

            wxString newName;
            int i = 1;
            while (true)
            {
                newName = wxString::Format(wxT("%s_%d"), rootName.c_str(), i);
                if (!ext.IsEmpty())
                {
                    newName += wxT(".");
                    newName += ext;
                }
                if (m_names.Index(newName) == -1)
                    break;
                else
                    i ++;
            }

            AddRename(originalName, newName);

            actualName = newName;
        }
    }
}

int wxImageFileTable::Index(const wxString& imageName) const
{
    return m_names.Index(imageName);
}

#define AddEntityMapping(a, b) { s_mapping[a-128] = (int) b; }

// wxHTML entities conversion doesn't do correct conversion to Unicode
// for numerical entities, so do it here.
int wxConvertNumericEntityToUnicode(int entity)
{
    static wxArrayInt s_mapping;
    static bool s_mappingInitialized = false;

    if (!s_mappingInitialized)
    {
        s_mappingInitialized = true;
        s_mapping.Alloc(128);
        s_mapping.SetCount(128);

        AddEntityMapping(128, 8364);    // Euro
        AddEntityMapping(129, 0);       // None
        AddEntityMapping(130, 8218);    // single low-9 quotation mark
        AddEntityMapping(131, 402);     // Latin small letter f with hook
        AddEntityMapping(132, 8222);    // double low-9 quotation mark
        AddEntityMapping(133, 8230);    // horizontal ellipsis
        AddEntityMapping(134, 8224);    // dagger
        AddEntityMapping(135, 8225);    // double dagger
        AddEntityMapping(136, 710);     // modifier letter circumflex accent
        AddEntityMapping(137, 8240);    // per mille sign
        AddEntityMapping(138, 352);     // Latin capital letter S with caron
        AddEntityMapping(139, 8249);    // single left-pointing angle quotation mark
        AddEntityMapping(140, 338);     // Latin capital ligature OE
        AddEntityMapping(141, 0);       // Not used
        AddEntityMapping(142, 381);     // Latin capital letter Z with caron
        AddEntityMapping(143, 0);
        AddEntityMapping(144, 0);
        AddEntityMapping(145, 8216);    // left single quotation mark
        AddEntityMapping(146, 8217);    // right single quotation mark
        AddEntityMapping(147, 8220);    // left double quotation mark
        AddEntityMapping(148, 8221);    // right double quotation mark
        AddEntityMapping(149, 8226);    // bullet
        AddEntityMapping(150, 8211);    // en dash
        AddEntityMapping(151, 8212);    // em dash - or 8213 (horizontal bar) !! iBooks respects non-page-breaking horizontal bar, but ADE only shows em dash correctly (8213 shows as '?').
        AddEntityMapping(152, 732);     // small tilde
        AddEntityMapping(153, 8482);    // trade mark sign
        AddEntityMapping(154, 353);     // Latin small letter s with caron
        AddEntityMapping(155, 8250);    // single right-pointing angle quotation mark
        AddEntityMapping(156, 339);     // Latin small ligature oe
        AddEntityMapping(157, 0);
        AddEntityMapping(158, 382);     // Latin small letter z with caron
        AddEntityMapping(159, 376);     // Latin capital letter Y with diaeresis
        //AddEntityMapping(160, 32);      // Non-breaking space. Should we leave this as 160, or convert to space?
        AddEntityMapping(160, 160);     // Non-breaking space. Should we leave this as 160, or convert to space?
                                        // JACS: 2012-04-30 leaving as 160; should be handled correctly by Jutoh

        // The rest map to themselves
        int i;
        for (i = 161; i < 256; i++)
            AddEntityMapping(i, i);
    }

    if (entity < 128 || entity > 255)
        return entity;

    return s_mapping[entity-128];
}

int wxConvertNumericEntityToUnicode(const wxString& entity)
{
    unsigned code = 0;
    if (entity[0] == wxT('#'))
    {
        const wxChar *ent_s = entity.c_str();
        const wxChar *format;

        if (ent_s[1] == wxT('x') || ent_s[1] == wxT('X'))
        {
            format = wxT("%x");
            ent_s++;
        }
        else
            format = wxT("%u");
        ent_s++;

        if (wxSscanf(ent_s, format, &code) != 1)
            code = 0;
    }
    if (code == 0)
        return 0;
    else
        return wxConvertNumericEntityToUnicode((int) code);
}

WX_DEFINE_OBJARRAY(wxRichTextHTMLStyleMappingItemArray)

wxRichTextHTMLStyleMappingItem::~wxRichTextHTMLStyleMappingItem()
{
    if (m_match)
        delete m_match;
}

void wxRichTextHTMLStyleMappingItem::Init()
{
    m_tag = wxT("section");
    m_level = 0;
    m_match = NULL;
    m_paragraph = NULL;
    m_insertSectionBehaviour = InsertBehaviour_BeforeHeading;
    m_mappingKind = MappingKind_Paragraph;
}

void wxRichTextHTMLStyleMappingItem::Copy(const wxRichTextHTMLStyleMappingItem& item)
{
    m_level = item.m_level;
    m_styleName = item.m_styleName;
    m_epubType = item.m_epubType;
    m_epubTypeHeading = item.m_epubTypeHeading;
    m_role = item.m_role;
    m_roleHeading = item.m_roleHeading;
    m_tag = item.m_tag;
    m_paragraph = item.m_paragraph;
    m_insertSectionBehaviour = item.m_insertSectionBehaviour;
    m_mappingKind = item.m_mappingKind;
}

bool wxRichTextHTMLStyleMappingItem::operator==(const wxRichTextHTMLStyleMappingItem& item) const
{
    return (m_level == item.m_level &&
            m_styleName == item.m_styleName &&
            m_epubType == item.m_epubType &&
            m_epubTypeHeading == item.m_epubTypeHeading &&
            m_role == item.m_role &&
            m_roleHeading == item.m_roleHeading &&
            m_tag == item.m_tag &&
            m_insertSectionBehaviour == item.m_insertSectionBehaviour &&
            m_mappingKind == item.m_mappingKind
            );
}

#endif
  // wxUSE_RICHTEXT

void wxRichTextHTMLOptimizations::Init()
{
    m_interpretPaddingAsBorderSpacing = false;
    m_widthIncludesPadding = true;
}

void wxRichTextHTMLOptimizations::Copy(const wxRichTextHTMLOptimizations& opt)
{
    m_interpretPaddingAsBorderSpacing = opt.m_interpretPaddingAsBorderSpacing;
    m_widthIncludesPadding = opt.m_widthIncludesPadding;
}

bool wxRichTextHTMLOptimizations::operator==(const wxRichTextHTMLOptimizations& opt) const
{
    return m_interpretPaddingAsBorderSpacing == opt.m_interpretPaddingAsBorderSpacing &&
           m_widthIncludesPadding == opt.m_widthIncludesPadding;
}

#ifdef wxHAVE_RICHTEXT2
WX_DEFINE_OBJARRAY(wxRichTextPropertiesArray)

void wxRichTextHTMLMetadata::operator +=(const wxRichTextHTMLMetadata& metadata)
{
    size_t i;
    for (i = 0; i < metadata.GetMetadata().GetCount(); i++)
    {
        const wxRichTextProperties& properties(metadata.GetMetadata()[i]);
        GetMetadata().Add(properties);
    }
}

wxRichTextProperties* wxRichTextHTMLMetadata::FindByProperty(const wxString& name, const wxString& value) const
{
    size_t i;
    for (i = 0; i < m_metadata.GetCount(); i++)
    {
        wxRichTextProperties* properties = & m_metadata[i];
        int idx = properties->Find(name);
        if (idx != wxNOT_FOUND)
        {
            if (properties->GetProperties()[idx].GetString() == value)
                return properties;
        }
    }
    return NULL;
}
#endif

// Override this to determine whether this style will clash with another in the style sheet.
// For example, an HTML writer may check whether the converted style name will clash.
bool wxAutomaticStylesHelperHTML::ParagraphStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
    if (sheet->FindParagraphStyle(name) != NULL)
        return true;

    if (!m_handler || m_handler->AbbreviatingStyleNames())
        return false;

    wxString name1(m_handler->DoRichTextStyleToHTMLStyleName(name, wxT("P_")));

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxString name2(m_handler->DoRichTextStyleToHTMLStyleName(sheet->GetParagraphStyle(i)->GetName(), wxT("P_")));
        if (name1 == name2)
            return true;
    }

    return false;
}

bool wxAutomaticStylesHelperHTML::CharacterStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
    if (sheet->FindCharacterStyle(name) != NULL)
        return true;

    if (!m_handler || m_handler->AbbreviatingStyleNames())
        return false;

    wxString name1(m_handler->DoRichTextStyleToHTMLStyleName(name, wxT("P_")));

    size_t i;
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxString name2(m_handler->DoRichTextStyleToHTMLStyleName(sheet->GetCharacterStyle(i)->GetName(), wxT("C_")));
        if (name1 == name2)
            return true;
    }

    return false;
}

bool wxAutomaticStylesHelperHTML::BoxStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    if (sheet->FindBoxStyle(name) != NULL)
        return true;

    if (!m_handler || m_handler->AbbreviatingStyleNames())
        return false;

    wxString name1(m_handler->DoRichTextStyleToHTMLStyleName(name, wxT("B_")));

    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        wxString name2(m_handler->DoRichTextStyleToHTMLStyleName(sheet->GetBoxStyle(i)->GetName(), wxT("B_")));
        if (name1 == name2)
            return true;
    }

    return false;
#else
    return false;
#endif
}

struct wxRichTextHtmlEntityInfo
{
    const wxChar *name;
    unsigned code;
};

static wxRichTextHtmlEntityInfo s_entitySubstitutions[] = {
            { wxT("&AElig;"),198 },
            { wxT("&Aacute;"),193 },
            { wxT("&Acirc;"),194 },
            { wxT("&Agrave;"),192 },
            { wxT("&Alpha;"),913 },
            { wxT("&Aring;"),197 },
            { wxT("&Atilde;"),195 },
            { wxT("&Auml;"),196 },
            { wxT("&Beta;"),914 },
            { wxT("&Ccedil;"),199 },
            { wxT("&Chi;"),935 },
            { wxT("&Dagger;"),8225 },
            { wxT("&Delta;"),916 },
            { wxT("&ETH;"),208 },
            { wxT("&Eacute;"),201 },
            { wxT("&Ecirc;"),202 },
            { wxT("&Egrave;"),200 },
            { wxT("&Epsilon;"),917 },
            { wxT("&Eta;"),919 },
            { wxT("&Euml;"),203 },
            { wxT("&Gamma;"),915 },
            { wxT("&Iacute;"),205 },
            { wxT("&Icirc;"),206 },
            { wxT("&Igrave;"),204 },
            { wxT("&Iota;"),921 },
            { wxT("&Iuml;"),207 },
            { wxT("&Kappa;"),922 },
            { wxT("&Lambda;"),923 },
            { wxT("&Mu;"),924 },
            { wxT("&Ntilde;"),209 },
            { wxT("&Nu;"),925 },
            { wxT("&OElig;"),338 },
            { wxT("&Oacute;"),211 },
            { wxT("&Ocirc;"),212 },
            { wxT("&Ograve;"),210 },
            { wxT("&Omega;"),937 },
            { wxT("&Omicron;"),927 },
            { wxT("&Oslash;"),216 },
            { wxT("&Otilde;"),213 },
            { wxT("&Ouml;"),214 },
            { wxT("&Phi;"),934 },
            { wxT("&Pi;"),928 },
            { wxT("&Prime;"),8243 },
            { wxT("&Psi;"),936 },
            { wxT("&Rho;"),929 },
            { wxT("&Scaron;"),352 },
            { wxT("&Sigma;"),931 },
            { wxT("&THORN;"),222 },
            { wxT("&Tau;"),932 },
            { wxT("&Theta;"),920 },
            { wxT("&Uacute;"),218 },
            { wxT("&Ucirc;"),219 },
            { wxT("&Ugrave;"),217 },
            { wxT("&Upsilon;"),933 },
            { wxT("&Uuml;"),220 },
            { wxT("&Xi;"),926 },
            { wxT("&Yacute;"),221 },
            { wxT("&Yuml;"),376 },
            { wxT("&Zeta;"),918 },
            { wxT("&aacute;"),225 },
            { wxT("&acirc;"),226 },
            { wxT("&acute;"),180 },
            { wxT("&aelig;"),230 },
            { wxT("&agrave;"),224 },
            { wxT("&alefsym;"),8501 },
            { wxT("&alpha;"),945 },
#if 0
            { wxT("&amp;"),38 },
#endif
            { wxT("&and;"),8743 },
            { wxT("&ang;"),8736 },
#if 0
            { wxT("&apos;"),39 },
#endif
            { wxT("&aring;"),229 },
            { wxT("&asymp;"),8776 },
            { wxT("&atilde;"),227 },
            { wxT("&auml;"),228 },
            { wxT("&bdquo;"),8222 },
            { wxT("&beta;"),946 },
            { wxT("&brvbar;"),166 },
            { wxT("&bull;"),8226 },
            { wxT("&cap;"),8745 },
            { wxT("&ccedil;"),231 },
            { wxT("&cedil;"),184 },
            { wxT("&cent;"),162 },
            { wxT("&chi;"),967 },
            { wxT("&circ;"),710 },
            { wxT("&clubs;"),9827 },
            { wxT("&cong;"),8773 },
            { wxT("&copy;"),169 },
            { wxT("&crarr;"),8629 },
            { wxT("&cup;"),8746 },
            { wxT("&curren;"),164 },
            { wxT("&dArr;"),8659 },
            { wxT("&dagger;"),8224 },
            { wxT("&darr;"),8595 },
            { wxT("&deg;"),176 },
            { wxT("&delta;"),948 },
            { wxT("&diams;"),9830 },
            { wxT("&divide;"),247 },
            { wxT("&eacute;"),233 },
            { wxT("&ecirc;"),234 },
            { wxT("&egrave;"),232 },
            { wxT("&empty;"),8709 },
            { wxT("&emsp;"),8195 },
            { wxT("&ensp;"),8194 },
            { wxT("&epsilon;"),949 },
            { wxT("&equiv;"),8801 },
            { wxT("&eta;"),951 },
            { wxT("&eth;"),240 },
            { wxT("&euml;"),235 },
            { wxT("&euro;"),8364 },
            { wxT("&exist;"),8707 },
            { wxT("&fnof;"),402 },
            { wxT("&forall;"),8704 },
            { wxT("&frac12;"),189 },
            { wxT("&frac14;"),188 },
            { wxT("&frac34;"),190 },
            { wxT("&frasl;"),8260 },
            { wxT("&gamma;"),947 },
            { wxT("&ge;"),8805 },
#if 0
            { wxT("&gt;"),62 },
#endif
            { wxT("&hArr;"),8660 },
            { wxT("&harr;"),8596 },
            { wxT("&hearts;"),9829 },
            { wxT("&hellip;"),8230 },
            { wxT("&iacute;"),237 },
            { wxT("&icirc;"),238 },
            { wxT("&iexcl;"),161 },
            { wxT("&igrave;"),236 },
            { wxT("&image;"),8465 },
            { wxT("&infin;"),8734 },
            { wxT("&int;"),8747 },
            { wxT("&iota;"),953 },
            { wxT("&iquest;"),191 },
            { wxT("&isin;"),8712 },
            { wxT("&iuml;"),239 },
            { wxT("&kappa;"),954 },
            { wxT("&lArr;"),8656 },
            { wxT("&lambda;"),955 },
            { wxT("&lang;"),9001 },
            { wxT("&laquo;"),171 },
            { wxT("&larr;"),8592 },
            { wxT("&lceil;"),8968 },
            { wxT("&ldquo;"),8220 },
            { wxT("&le;"),8804 },
            { wxT("&lfloor;"),8970 },
            { wxT("&lowast;"),8727 },
            { wxT("&loz;"),9674 },
            { wxT("&lrm;"),8206 },
            { wxT("&lsaquo;"),8249 },
            { wxT("&lsquo;"),8216 },
#if 0
            { wxT("&lt;"),60 },
#endif
            { wxT("&macr;"),175 },
            { wxT("&mdash;"),8212 },
            { wxT("&micro;"),181 },
            { wxT("&middot;"),183 },
            { wxT("&minus;"),8722 },
            { wxT("&mu;"),956 },
            { wxT("&nabla;"),8711 },
            { wxT("&nbsp;"),160 },
            { wxT("&ndash;"),8211 },
            { wxT("&ne;"),8800 },
            { wxT("&ni;"),8715 },
            { wxT("&not;"),172 },
            { wxT("&notin;"),8713 },
            { wxT("&nsub;"),8836 },
            { wxT("&ntilde;"),241 },
            { wxT("&nu;"),957 },
            { wxT("&oacute;"),243 },
            { wxT("&ocirc;"),244 },
            { wxT("&oelig;"),339 },
            { wxT("&ograve;"),242 },
            { wxT("&oline;"),8254 },
            { wxT("&omega;"),969 },
            { wxT("&omicron;"),959 },
            { wxT("&oplus;"),8853 },
            { wxT("&or;"),8744 },
            { wxT("&ordf;"),170 },
            { wxT("&ordm;"),186 },
            { wxT("&oslash;"),248 },
            { wxT("&otilde;"),245 },
            { wxT("&otimes;"),8855 },
            { wxT("&ouml;"),246 },
            { wxT("&para;"),182 },
            { wxT("&part;"),8706 },
            { wxT("&permil;"),8240 },
            { wxT("&perp;"),8869 },
            { wxT("&phi;"),966 },
            { wxT("&pi;"),960 },
            { wxT("&piv;"),982 },
            { wxT("&plusmn;"),177 },
            { wxT("&pound;"),163 },
            { wxT("&prime;"),8242 },
            { wxT("&prod;"),8719 },
            { wxT("&prop;"),8733 },
            { wxT("&psi;"),968 },
#if 0
            { wxT("&quot;"),34 },
#endif
            { wxT("&rArr;"),8658 },
            { wxT("&radic;"),8730 },
            { wxT("&rang;"),9002 },
            { wxT("&raquo;"),187 },
            { wxT("&rarr;"),8594 },
            { wxT("&rceil;"),8969 },
            { wxT("&rdquo;"),8221 },
            { wxT("&real;"),8476 },
            { wxT("&reg;"),174 },
            { wxT("&rfloor;"),8971 },
            { wxT("&rho;"),961 },
            { wxT("&rlm;"),8207 },
            { wxT("&rsaquo;"),8250 },
            { wxT("&rsquo;"),8217 },
            { wxT("&sbquo;"),8218 },
            { wxT("&scaron;"),353 },
            { wxT("&sdot;"),8901 },
            { wxT("&sect;"),167 },
            { wxT("&shy;"),173 },
            { wxT("&sigma;"),963 },
            { wxT("&sigmaf;"),962 },
            { wxT("&sim;"),8764 },
            { wxT("&spades;"),9824 },
            { wxT("&sub;"),8834 },
            { wxT("&sube;"),8838 },
            { wxT("&sum;"),8721 },
            { wxT("&sup;"),8835 },
            { wxT("&sup1;"),185 },
            { wxT("&sup2;"),178 },
            { wxT("&sup3;"),179 },
            { wxT("&supe;"),8839 },
            { wxT("&szlig;"),223 },
            { wxT("&tau;"),964 },
            { wxT("&there4;"),8756 },
            { wxT("&theta;"),952 },
            { wxT("&thetasym;"),977 },
            { wxT("&thinsp;"),8201 },
            { wxT("&thorn;"),254 },
            { wxT("&tilde;"),732 },
            { wxT("&times;"),215 },
            { wxT("&trade;"),8482 },
            { wxT("&uArr;"),8657 },
            { wxT("&uacute;"),250 },
            { wxT("&uarr;"),8593 },
            { wxT("&ucirc;"),251 },
            { wxT("&ugrave;"),249 },
            { wxT("&uml;"),168 },
            { wxT("&upsih;"),978 },
            { wxT("&upsilon;"),965 },
            { wxT("&uuml;"),252 },
            { wxT("&weierp;"),8472 },
            { wxT("&xi;"),958 },
            { wxT("&yacute;"),253 },
            { wxT("&yen;"),165 },
            { wxT("&yuml;"),255 },
            { wxT("&zeta;"),950 },
            { wxT("&zwj;"),8205 },
            { wxT("&zwnj;"),8204 },
            {NULL, 0}};

// Convert Unicode values in the string to symbol entities
void wxRichTextHTMLAdvHandler::ReplaceWithSymbolicEntities(wxString& text)
{
    wxString newText;
    int i = 0;
    int len = text.Length();
    for (i = 0; i < len; i++)
    {
        wxChar ch = text[i];
        int j = 0;
        bool madeSub = false;
        while (s_entitySubstitutions[j].code != 0)
        {
            if (ch == (wxChar) s_entitySubstitutions[j].code)
            {
                newText << s_entitySubstitutions[j].name;
                madeSub = true;
                break;
            }
            j ++;
        }

        if (!madeSub)
            newText << ch;
    }
    text = newText;

#if 0
    int i;
    wxString s(wxT(" "));
    while (s_entitySubstitutions[i].code != 0)
    {
        s[0] = (wxChar) s_entitySubstitutions[i].code;
        text.Replace(s, s_entitySubstitutions[i].name);
        i ++;
    }
#endif
}

// Simple conversion doing the essentials, with optional quotation mark conversion
wxString wxRichTextHTMLAdvHandler::ConvertTextToHTML(const wxString& s, bool convertQuotes)
{
    wxString str(s);
    str.Replace(wxT("&"), wxT("&amp;"));
    str.Replace(wxT("<"), wxT("&lt;"));
    str.Replace(wxT(">"), wxT("&gt;"));
    str.Replace(wxT("\""), wxT("&quot;"));
    return str;
}

