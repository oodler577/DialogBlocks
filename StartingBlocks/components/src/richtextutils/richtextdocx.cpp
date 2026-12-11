/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtextdocx.cpp
// Purpose:     DOCX format file handler  implementation
// Author:      Julian Smart
// Created:     2009-01-02
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __WXMSW__
#include "wx/msw/enhmeta.h"
#endif

#include "wx/wfstream.h"
#include "wx/paper.h"

#include "richtextutils/richtextodt.h"
#include "richtextutils/richtextdocx.h"
#include "richtextutils/richtextautostyles.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextnote.h"
#endif
#include "imageutils/imageblock.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "uiutils/progressnotifier.h"
#include "datautils/datautils.h"

#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtextfootnotes.h"
#include "richtextutils/richtextimageobject.h"
#endif

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextdrawinginfo.h"
#endif

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextbibref.h"
#endif

#include "wx/arrstr.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/zipstrm.h"
#include "wx/dcclient.h"
#include "wx/fontenum.h"
#include "xmlutils/htmlparser.h"

#include "wx/arrimpl.cpp"

#if !wxCHECK_VERSION(2,9,0)
#define HasAttribute HasProp
#endif

IMPLEMENT_DYNAMIC_CLASS(wxDOCXGraphicsStyle, wxObject)
IMPLEMENT_VARIANT_OBJECT(wxDOCXGraphicsStyle)

double GetDOCXDouble(const wxString &str)
{
    wxString decimal_point = wxString::Format(wxT("%f"), +1.0)[1];
    wxString param = str;
    param.Replace(wxT("."), decimal_point);
    double d;
    param.ToDouble(&d);
    return d;
}

// Convert if necessary
double GetDOCXCm(const wxString &str)
{
    // Assume default is cm.
    double v = GetDOCXDouble(str);
    if (str.Find(wxT("in")) != -1)
        v = v * 2.54;
    else if (str.Find(wxT("mm")) != -1)
        v = v / 10.0;
    else if (str.Find(wxT("pt")) != -1)
        v = v / 28.346456692913384;
    return v;
}

static wxString wxToCLocale(const wxString& str)
{
    wxString str2(str);
    str2.Replace(wxT(","), wxT("."));
    return str2;
}

// Not needed now (based on misunderstanding about strange characters, actually introduced when adding wxRTC line breaks)
static wxString RemoveUnwantedCharacters(const wxString& text)
{
    return text;
}

#ifdef __WXDEBUG__
wxList  wxRichTextDOCXHandler::sm_visitedNodes;
#endif

wxRichTextDOCXHandler::~wxRichTextDOCXHandler()
{
#ifdef wxHAVE_RICHTEXT2
    delete m_bibliographyDB;
#endif
}

void wxRichTextDOCXHandler::Init()
{
    m_fontSubstitutionTable = NULL;
    m_fontSubstitutionMethod = FontSubstitution_IfFontNotFound;
    m_maxImageWidth = 800;
    m_maxImageHeight = -1;
    m_maxImageWidthForOptimization = 800;
    m_vectorImageImportScale = 100;
    m_importImages = true;
    m_importRelativePositions = true;
    m_importAsianFonts = true;
    m_respectSpecifiedImageSize = true;
    m_defaultFaceName = wxT("Times New Roman");

#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
    m_specialObjectTemplates = NULL;
#endif
    m_progressNotifier = NULL;
    // m_currentListLevel = -1;
    m_currentHeadingListLevel = -1;
    m_inField = false;
    m_firstObjectAfterBreak = NULL;
    m_pendingParagraphBreak = false;
    m_captureText = false;
    m_importVectorImagesAsDrawings = false;
    m_importRelativePositions = true;
#ifdef wxHAVE_RICHTEXT2
    m_bibliographyDB = NULL;
#endif
    m_importCrossReferences = false;
    m_applyStyleSheetDefaults = false;
    m_ensureEssentialParagraphAttributesSet = true;
}

void wxRichTextDOCXHandler::Reset()
{
    m_bookmarkStackNames.Clear();
    m_bookmarkStackIds.Clear();
    m_bookmarkStackUsageCounts.Clear();
    m_fields.Clear();
    m_delayedBookmarks.Clear();

    m_currentHyperlinkNames.Clear();
    m_firstObjectAfterBreak = NULL;

    m_currentIndexEntry = wxEmptyString;
    m_inIndexEntry = false;

    m_imageFilenames.Clear();
    m_imageNames.Clear();
    m_pageBreaks.Clear();
    m_fastStyleSheet.Clear();
    m_styleIdToName.clear();
    m_styleNameToLinkedStyleId.clear();
    m_styleNameToListNumId.clear();
    m_relationIdToTarget.clear();
    m_numIndirection.clear();
    m_footnotes.clear();
    m_endnotes.clear();
    m_themeColours.clear();
    m_themeMajorFonts.clear();
    m_themeMinorFonts.clear();
    m_fontTheme = wxEmptyString;
    m_headingStyles.Clear();

    //m_currentListLevel = -1;
    //ResetListLevels();
    m_listStacks.Reset();

    m_currentHeadingListLevel = -1;
    ResetHeadingListLevels();

    m_inField = false;
    m_fieldText = wxEmptyString;

    m_currentXMLFilename = wxEmptyString;

    m_defaultStyle = wxRichTextAttr();
    m_pendingParagraphBreak = false;

    m_defaultCharacterStyle = wxEmptyString;
    m_defaultParagraphStyle = wxEmptyString;
    m_defaultTableStyle = wxEmptyString;
    m_defaultGraphicStyle = wxEmptyString;

#ifdef wxHAVE_RICHTEXT2
    m_tableTemplates.Clear();
#endif
    m_unrecognisedAttributes.Clear();
    m_numberingMap.clear();

    m_captureText = false;
    m_capturedText = wxEmptyString;
#ifdef wxHAVE_RICHTEXT2
    if (m_bibliographyDB)
    {
        m_bibliographyDB = NULL;
        delete m_bibliographyDB;
    }
    ClearReferenceRecords();
#endif

    m_fontLocalesToImport.Clear();
    m_fontLocalesToImport.Add(wxT("w:ascii"));
    m_fontLocalesToImport.Add(wxT("w:hAnsi"));
    if (m_importAsianFonts)
    {
        m_fontLocalesToImport.Add(wxT("w:eastAsia"));
        m_fontLocalesToImport.Add(wxT("w:cs"));
    }
#if 0
    // These aren't fonts
    m_fontLocalesToImport.Add(wxT("w:asciiTheme"));
    m_fontLocalesToImport.Add(wxT("w:hAnsiTheme"));
    m_fontLocalesToImport.Add(wxT("w:eastAsiaTheme"));
    m_fontLocalesToImport.Add(wxT("w:cstheme"));
#endif
    
    m_documentProperties.GetDetailedProperties().Clear();
}

#if 0
void wxRichTextDOCXHandler::ResetListLevels(int from)
{
    size_t i;
    for (i = from; i < 10; i++)
        m_listLevelCount[i] = 0;
}
#endif

void wxRichTextDOCXHandler::ResetHeadingListLevels(int from)
{
    size_t i;
    for (i = from; i < 10; i++)
        m_headingListLevelCount[i] = 0;
}

// Slightly better result than the usual GetSize
#ifdef __WXMSW__

static void wxHIMETRICToPixel(LONG *x, LONG *y)
{
    *x = (*x) * 96 / 2540;
    *y = (*y) * 96 / 2540;
}

// This function is more accurate and consistent than the wxWidgets one
static wxSize wxEnhMetaFileGetSize(wxEnhMetaFile& mf)
{
    wxSize size = wxDefaultSize;

    if ( mf.Ok() )
    {
        ENHMETAHEADER hdr;
        if ( !::GetEnhMetaFileHeader(((HENHMETAFILE)mf.GetHENHMETAFILE()), sizeof(hdr), &hdr) )
        {
            wxLogLastError(_T("GetEnhMetaFileHeader"));
        }
        else
        {
            // the width and height are in HIMETRIC (0.01mm) units, transform
            // them to pixels
            LONG w = hdr.rclFrame.right,
                 h = hdr.rclFrame.bottom;

            wxHIMETRICToPixel(&w, &h);

            size.x = w;
            size.y = h;
        }
    }
    return size;
}
#endif

/// Load an image that has previously been extracted to a file
bool wxRichTextDOCXHandler::LoadImageFromFile(const wxString& graphicName, const wxString& name1,
    wxRichTextImageBlock& imageBlock, wxString& svgFilename, int width, int height, bool loadDirectly)
{
    wxString filename;
    wxString name = name1;

    if (loadDirectly)
    {
        filename = name;
    }
    else
    {
        int idx = m_imageNames.Index(name);
        if (idx == -1)
            return false;
        filename = m_imageFilenames[idx];
    }

    Notify(wxString::Format(_("Loading image %s"), name.c_str()));

    int bitmapType = wxImageBlock::DetermineImageType(name);
    bool hasSVGFilename = false;
    wxUnusedVar(hasSVGFilename);
    
    // Image is simply read in into hash map keyed by its name
    if (FileUtilities::GetExtension(name).Lower() == wxT("wmf") || FileUtilities::GetExtension(name).Lower() == wxT("emf"))
    {
        // Only WMF files at present
        if (GetImportVectorImagesAsDrawings() && FileUtilities::GetExtension(name).Lower() == wxT("wmf"))
            hasSVGFilename = ConvertWMFToSVG(filename, svgFilename);

#ifdef __WXMSW__
        if (wxFileExists(filename))
        {
            wxBitmap bitmap;
            if (wxMetaFileUtils::CreateBitmapFromMetafile(filename, bitmap, m_vectorImageImportScale))
            {
                wxImage image = bitmap.ConvertToImage();

                // Now scale if required
                int desiredWidth = image.GetWidth();
                int desiredHeight = image.GetHeight();

                if (width > 0 && height > 0 && GetRespectSpecifiedImageSize())
                {
                    desiredWidth = width;
                    desiredHeight = height;
                }

                wxRichTextODTHandler::ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), desiredWidth, desiredHeight);

                if (desiredWidth != image.GetWidth())
                {
                    // It helps to first enlarge the image before scaling
                    if ((desiredWidth < image.GetWidth()) &&
                        (GetMaxImageWidthForOptimization() > 0 && image.GetWidth() <= GetMaxImageWidthForOptimization()))
                    {
                        image.Rescale(image.GetWidth()*2, image.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                    }
                    image.Rescale(desiredWidth, desiredHeight, wxIMAGE_QUALITY_HIGH);
                }

                imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG, 80);                            
                return true;
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // If we have an SVG file that we can make into a drawing object, return success
        if (hasSVGFilename && GetImportVectorImagesAsDrawings())
        {
            return true;
        }
        else
#endif
        {
            Log(wxString::Format(_("Sorry, could not convert metafile %s to a bitmap."), name.c_str()));
            return false;
        }
#else

        // Non-Windows platforms

        bool success = false;

#ifdef wxHAVE_RICHTEXT2
        if (GetImportVectorImagesAsDrawings() && FileUtilities::GetExtension(name).Lower() == wxT("wmf"))
        {
            wxString svgFilename;
            success = ConvertWMFToSVG(filename, svgFilename) && !svgFilename.IsEmpty() && wxFileExists(svgFilename);
        }
#endif

        if (!success)
        {
            wxString l = wxString::Format(_("Sorry, could not convert metafile %s to a bitmap."), name.c_str());
            l += wxT(" ");
            l += _("Please try importing the document under Microsoft Windows.");
            Log(l);
        }
        else
            return true;
#endif
    }
    else
    {
        // Didn't work, unfortunately
        if (FileUtilities::GetExtension(filename).Lower() == wxT("svm"))
        {
            // Try to find matching GIF
            // WRONG: need to parse HTML file to find matching names/filenames. Then find GIF file
            // for name.
            if (!m_sourceFilename.IsEmpty())
            {
                if (!HasHtmlImageMapping())
                    LoadHtmlImageMapping(m_sourceFilename);
                if (HasHtmlImageMapping())
                {
                    wxString f = GetHtmlImageForName(graphicName);
                    if (!f.IsEmpty())
                    {
                        filename = f;
                        bitmapType = wxImageBlock::DetermineImageType(filename);
                    }
                }
            }
            if (bitmapType == -1)
            {
                wxString shortName = wxFileNameFromPath(filename);
                Log(wxString::Format(_("Sorry, could not handle this type of image: %s"), shortName.c_str()));
            }
        }

        if (bitmapType != -1)
        {
            wxImage image;
            if (imageBlock.MakeImageBlock(filename, (wxBitmapType) bitmapType, image, false))
            {
                imageBlock.Load(image);
                if (image.IsOk())
                {
                    // Convert to PNG due to saving problem with TIFFs
                    if (bitmapType == wxBITMAP_TYPE_TIF)
                        bitmapType = wxBITMAP_TYPE_PNG;

                    int desiredWidth = image.GetWidth();
                    int desiredHeight = image.GetHeight();
                    
                    if (width > 0 && GetRespectSpecifiedImageSize())
                        desiredWidth = width;
                    if (height > 0 && GetRespectSpecifiedImageSize())
                        desiredHeight = height;
                    
                    if (GetMaxImageWidth() != -1 && GetMaxImageWidth() > 0)
                    {
                        if (desiredWidth > GetMaxImageWidth())
                        {
                            int newWidth = GetMaxImageWidth();
                            int newHeight = int(double(desiredHeight) * double(newWidth) / double(desiredWidth));
                            desiredWidth = newWidth;
                            desiredHeight = newHeight;
                        }
                    }
                    
                    if (desiredWidth != image.GetWidth())
                    {
                        // It helps to first enlarge the image before scaling
                        if ((desiredWidth < image.GetWidth()) &&
                            (GetMaxImageWidthForOptimization() > 0 && image.GetWidth() <= GetMaxImageWidthForOptimization()))
                        {
                            image.Rescale(image.GetWidth()*2, image.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                        }
                        image.Rescale(desiredWidth, desiredHeight, wxIMAGE_QUALITY_HIGH);
                        
                        if (image.Ok())
                        {
                            imageBlock.MakeImageBlock(image, (wxBitmapType) bitmapType, 80);
                        }
                    }

                    // Hi-res images are more common now.
#if 0
                    if (image.GetWidth() >= wxRICHTEXT_DOCX_LARGE_IMAGE_WIDTH || image.GetHeight() >= wxRICHTEXT_DOCX_LARGE_IMAGE_HEIGHT)
                    {
                        wxString fname = wxFileNameFromPath(filename);
                        Log(wxString::Format(_("%s is a large image which may cause application performance problems. Consider specifying image resizing."), fname.c_str()));
                    }
#endif
                    
                    return true;
                }
            }
            wxString name = wxFileNameFromPath(filename);
            wxLogError(_("There was a problem loading %s"), name.c_str());
            return false;
        }
        return false;
    }
    return false;
}

/// Convert a WMF to an SVG if possible.
bool wxRichTextDOCXHandler::ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename)
{
    if (!GetImportVectorImagesAsDrawings() || m_wmfToSVGConverter.IsEmpty())
        return false;

    wxString log;
    bool success = wxMetaFileUtils::ConvertWMFToSVG(wmfFilename, svgFilename, m_wmfToSVGConverter, log);
    if (!log.IsEmpty())
        Log(log);

    return success;
}

// Load a text file into a string
wxString wxRichTextDOCXHandler::LoadTextFile(const wxString& filename)
{
    wxString text = FileUtilities::LoadTextFileIntoString(filename);
    return text;
}

#if wxUSE_STREAMS
bool wxRichTextDOCXHandler::DoLoadFile(wxRichTextBuffer *buffer,
        wxInputStream& stream)
{
    Reset();

    // Get wxRichTextBuffer to be used during processing
    m_richTextBuffer = buffer;

    if (!m_richTextBuffer->GetStyleSheet())
        m_richTextBuffer->SetStyleSheet(new wxRichTextStyleSheet());

    m_fastStyleSheet.SetStyleSheet(buffer->GetStyleSheet());

    // Open stream as zip-stream
    wxZipInputStream* zip = new wxZipInputStream(stream, wxConvUTF8);
    if (!zip)
        return false;
    if (!zip->IsOk())
    {
        delete zip;
        return false;
    }

    // Clear the buffer
    buffer->Clear();
    // Construct scaler object for this buffer's control
    m_scaler = new wxDOCXScaler(buffer->GetRichTextCtrl());

    // Result identification
    enum result result = wxDOCXHANDLER_RESULT_FAILURE; // Result is failure if not stated otherwise

    // The content.xml internal file of DOCX is parsed into this,
    // and we need that its life extents over all the method body as we retry
    // eventual unsuccessful parsing after reading all the DOCX document
    wxXmlDocument content;
    wxXmlDocument footnotesDocument;
    wxXmlDocument endnotesDocument;
    wxXmlDocument stylesDocument;
    wxXmlDocument stylesWithEffectsDocument;

    wxZipEntry* entry = NULL; // NULLed to allow for harmless delete
    // Loop through all entries (internal files of DOCX format) and process styles.xml and content.xml
    while (delete entry, // Delete the old entry, as we received it with ownership
    entry = NULL, // and null to prevent double deletion (after the cycle end)
    entry = zip->GetNextEntry()) // Now loop while we have some new entry
    {
        const wxString internal_name(entry->GetInternalName());

        // Note that there can be nested sub-documents, e.g. in 'glossary'. For the moment
        // we explicitly ignore them by taking into account the full path.

        //-----------------------------------------
        if (internal_name == wxT("word/styles.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            stylesDocument.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
        } // if (internal_name == wxT("styles.xml"))
        else
        //-----------------------------------------
        if (internal_name == wxT("word/stylesWithEffects.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            stylesWithEffectsDocument.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
        } // if (internal_name == wxT("stylesWithEffects.xml"))
        else

        //-----------------------------------------
        if (internal_name == wxT("word/_rels/document.xml.rels") ||
            internal_name == wxT("word/_rels/footnotes.xml.rels") ||
            internal_name == wxT("word/_rels/endnotes.xml.rels") ||
            internal_name == wxT("word/_rels/styles.xml.rels")
            )
        {
            // Read XML document from current entry
            wxXmlDocument xml;
            xml.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (!xml.IsOk())
            {
                // Parsing to XML failed so not much to do
                continue; // so move to next entry
            }

            wxString baseFilename = wxFileNameFromPath(internal_name);
            FileUtilities::StripExtension(baseFilename);

            // Parse the XML just read
            Notify(_("Parsing relationships"));
            // wxXmlNode* relationships = FindChildNode(wxT("Relationships"), xml.GetRoot());
            wxXmlNode* relationships = xml.GetRoot();
            if (relationships)
            {
                wxXmlNode* node = relationships->GetChildren();
                while (node)
                {
                    if (node->GetName() == wxT("Relationship"))
                    {
                        wxString id = node->GetAttribute(wxT("Id"), wxEmptyString);
                        wxString target = node->GetAttribute(wxT("Target"), wxEmptyString);
                        // Don't need Type I don't think

                        if (!id.IsEmpty())
                        {
                            // Must give it the context of the current XML file, since the ids can repeat
                            m_relationIdToTarget[baseFilename + wxT(":") + id] = target;
                        }
                    }
                    node = node->GetNext();
                }
            }
        }
        else

        //-----------------------------------------
        if (internal_name == wxT("word/footnotes.xml"))
        {
            // Read XML document from current entry
            footnotesDocument.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
        }
        else

        //-----------------------------------------
        if (internal_name == wxT("word/endnotes.xml"))
        {
            // Read XML document from current entry
            endnotesDocument.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
        }
        else

        //-----------------------------------------
        if (internal_name == wxT("word/numbering.xml"))
        {
            // Read XML document from current entry
            wxXmlDocument xml;
            xml.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (!xml.IsOk())
            {
                // Parsing to XML failed so not much to do
                continue; // so move to next entry
            }

            // Parse the XML just read
            Notify(_("Parsing numbering"));

            wxArrayString usedListNames;
            wxArrayString usedOriginalListNames;

            // Mapping from id to numStyleLink style name
            wxArrayString numStyleIds, numStyleLinks;

            // See http://officeopenxml.com/WPnumberingAbstractNum.php

            wxXmlNode* numbering = xml.GetRoot();
            if (numbering)
            {
                wxXmlNode* node = numbering->GetChildren();
                while (node)
                {
                    if (node->GetName() == wxT("w:abstractNum"))
                    {
                        wxString id = node->GetAttribute(wxT("w:abstractNumId"), wxEmptyString);
                        wxString styleName = FindChildAttributeValue(wxT("w:styleLink"), wxT("w:val"), node);
                        wxString originalStyleName = styleName;
                        wxString numStyleLink = FindChildAttributeValue(wxT("w:numStyleLink"), wxT("w:val"), node);

                        //if (!styleName.IsEmpty())

                        // Only create the list if we didn't already do it
                        if ((styleName.IsEmpty() && numStyleLink.IsEmpty()) || (!styleName.IsEmpty() && (usedOriginalListNames.Index(styleName) == wxNOT_FOUND)))
                        {
                            if (!styleName.IsEmpty())
                                usedOriginalListNames.Add(styleName);

                            // To determine whether all levels have 'none' format count, in which case
                            // we should ignore this list as it can't be represented by Jutoh or
                            // exported to HTML etc.
                            int levelCount = 0;
                            int numFormatNoneCount = 0;

                            int i = 1;
                            while (styleName.IsEmpty() || m_fastStyleSheet.FindListStyle(styleName) || (usedListNames.Index(styleName) != wxNOT_FOUND))
                            {
                                styleName = wxString::Format(wxT("List%d"), i);
                                i ++;
                            }

                            usedListNames.Add(styleName);

                            m_styleIdToName[id + wxT(" _list")] = styleName;

                            // Also map the original style name to the new style name, in case
                            // we have linked abstract number items that refer to the original list style name
                            if (!originalStyleName.IsEmpty())
                                m_styleNameToLinkedStyleId[originalStyleName] = styleName;

                            wxRichTextListStyleDefinition* def = new wxRichTextListStyleDefinition;
                            def->SetName(id + wxT(" _list")); // will be changed to styleName later

                            // Parse the levels
                            wxXmlNode* childNode = node->GetChildren();
                            while (childNode)
                            {
                                if (childNode->GetName() == wxT("w:lvl"))
                                {
                                    // Zero-based
                                    int level = wxAtoi(childNode->GetAttribute(wxT("w:ilvl"), wxEmptyString));
                                    int startNumber = 1;
                                    wxString startStr = FindChildAttributeValue(wxT("w:start"), wxT("w:val"), childNode);
                                    if (!startStr.IsEmpty())
                                        startNumber = wxAtoi(startStr);

                                    // An optional paragraph style associated with this level, if
                                    // headings are being numbered automatically.
                                    wxString pStyleName = FindChildAttributeValue(wxT("w:pStyle"), wxT("w:val"), childNode);

                                    // decimal, bullet, lowerRoman, lowerLetter
                                    wxString numberFormat = FindChildAttributeValue(wxT("w:numFmt"), wxT("w:val"), childNode);
                                    wxString levelText = FindChildAttributeValue(wxT("w:lvlText"), wxT("w:val"), childNode); // can contain e.g. %1.%2

                                    // Check for invalid characters in bullet text that could cause XML load/save problems
                                    size_t c;
                                    for (c = 0; c < levelText.Length(); c++)
                                    {
                                        int ch = (int) levelText[c];
                                        if (ch < 32)
                                        {
                                            levelText = wxEmptyString;
                                            break;
                                        }
                                    }

                                    wxString levelJustification = FindChildAttributeValue(wxT("w:lvlJc"), wxT("w:val"), childNode); // not handled
                                    wxString suff = FindChildAttributeValue(wxT("w:suff"), wxT("w:val"), childNode); // values: nothing, ??

                                    wxXmlNode* paraProps = FindChildNode(wxT("w:pPr"), childNode);
                                    wxRichTextAttr paraAttr;
                                    if (paraProps)
                                        ParseParagraphAttributes(paraAttr, paraProps);

                                    // We will use this to determine whether we should
                                    // automatically number headings. If this is present, but
                                    // empty, then we know we shouldn't automatically number headings.
                                    paraAttr.SetParagraphStyleName(pStyleName);

                                    int bulletStyle = 0;

                                    if (numberFormat == wxT("none"))
                                    {
                                        // In this case, we should ignore bullet styling and just
                                        // use formatting attributes
                                        // If no bullet, don't subtract hanging indent (subindent) from
                                        // left indent.
                                        if (paraAttr.GetLeftSubIndent() > 0)
                                            paraAttr.SetLeftIndent(paraAttr.GetLeftIndent() + paraAttr.GetLeftSubIndent(), paraAttr.GetLeftSubIndent());
                                    }
                                    else
                                    {
                                        bulletStyle = ParseNumberFormat(numberFormat);

                                        if (levelJustification == wxT("left"))
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_ALIGN_LEFT;
                                        else if (levelJustification == wxT("right"))
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_ALIGN_RIGHT;
                                        else if (levelJustification == wxT("center"))
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_ALIGN_CENTRE;

                                        // Later, allow for complex specifications e.g. %1.%2.%3
                                        if (!levelText.IsEmpty() && numberFormat == wxT("bullet"))
                                            paraAttr.SetBulletText(levelText);

                                        if (levelText.Find(wxT('(')) != wxNOT_FOUND && levelText.Find(wxT(')')) != wxNOT_FOUND)
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_PARENTHESES;
                                        else if (levelText.Find(wxT(')')) != wxNOT_FOUND)
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS;

                                        // Test last character for period because it might be contained within
                                        // the outline bullet text when it's not a trailing period.
                                        wxString trimmed = levelText;
                                        trimmed.Trim(true); trimmed.Trim(false);
                                        if (!trimmed.IsEmpty() && trimmed[trimmed.Length()-1] == wxT('.'))
                                            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_PERIOD;

                                        paraAttr.SetBulletStyle(bulletStyle);
                                    }

                                    wxXmlNode* characterProperties = FindChildNode(wxT("w:rPr"), childNode); // run properties
                                    if (characterProperties)
                                    {
                                        wxRichTextAttr runAttr;
#ifdef wxHAVE_RICHTEXT2
                                        // Ignore advanced properties in this context, for now.
                                        wxRichTextProperties extraProperties;
                                        ParseCharacterAttributes(runAttr, characterProperties, extraProperties);
#else
                                        ParseCharacterAttributes(runAttr, characterProperties);
#endif
                                        paraAttr.Apply(runAttr); // Should be used for whole item
                                        if (runAttr.HasFontFaceName())
                                        {
                                            paraAttr.SetBulletFont(runAttr.GetFontFaceName());

                                            // Don't use the font for anything but the bullet.
                                            paraAttr.SetFontFaceName(wxEmptyString);
                                            paraAttr.SetFlags(paraAttr.GetFlags()&~wxTEXT_ATTR_FONT);
                                        }
                                    }

                                    if (level >= 0 && level < 10)
                                    {
                                        // Must have a left subindent, else we won't see the bullet.
                                        if (paraAttr.GetLeftSubIndent() <= 0)
                                        {
                                            // See if there are tabs we can use.
                                            if (paraAttr.HasTabs() && paraAttr.GetTabs()[0] > paraAttr.GetLeftIndent())
                                                paraAttr.SetLeftIndent(paraAttr.GetLeftIndent(), paraAttr.GetTabs()[0] - paraAttr.GetLeftIndent());
                                            else
                                                // Use a default
                                                paraAttr.SetLeftIndent(paraAttr.GetLeftIndent(), 40);
                                        }

                                        if (startNumber != 1)
                                            paraAttr.SetBulletNumber(startNumber);

                                        def->SetLevelAttributes(level, paraAttr);

                                        levelCount ++;
                                        if (numberFormat == wxT("none"))
                                            numFormatNoneCount ++;
                                    }
                                }

                                childNode = childNode->GetNext();
                            }
#if 0
                            if (numFormatNoneCount == levelCount)
                                delete def;
                            else
#endif
                                m_fastStyleSheet.AddListStyle(def);
                        }
                        
                        if (!numStyleLink.IsEmpty())
                        {
                            // numStyleLink is the name of another style whose numbering we should use.
                            // Resolve id to style links after we've parsed all the numbering.
                            numStyleIds.Add(id);
                            numStyleLinks.Add(numStyleLink);
                        }
                    }
                    else if (node->GetName() == wxT("w:num"))
                    {
                        wxString id = node->GetAttribute(wxT("w:numId"), wxEmptyString);
                        wxString abstractNumId = FindChildAttributeValue(wxT("w:abstractNumId"), wxT("w:val"), node);
                        m_numIndirection[id] = abstractNumId;

                        wxRichTextDOCXNumberingItem item;
                        item.m_numId = wxAtoi(id);
                        item.m_abstractNumId = wxAtoi(abstractNumId);

                        // Parse the overrides
                        wxXmlNode* childNode = node->GetChildren();
                        while (childNode)
                        {
                            if (childNode->GetName() == wxT("w:lvlOverride"))
                            {
                                wxString levelStr = childNode->GetAttribute(wxT("w:ilvl"), wxEmptyString);
                                if (!levelStr.IsEmpty())
                                {
                                    wxString startOverrideStr = FindChildAttributeValue(wxT("w:startOverride"), wxT("w:val"), childNode);
                                    if (!startOverrideStr.IsEmpty())
                                    {
                                        int level = wxAtoi(levelStr);
                                        int startOverride = wxAtoi(startOverrideStr);

                                        if (level >= 0 && level < 10)
                                            item.m_startOverrides[level] = startOverride;
                                    }
                                }
                            }
                            childNode = childNode->GetNext();
                        }

                        m_numberingMap[item.m_numId] = item;
                    }

                    node = node->GetNext();
                }
            }

            // Resolve ids to linked styles when we only specify numStyleLink in the abstract num.
            // Can only do at the end in case we haven't seen/created all the styles yet.
            size_t j;
            for (j = 0; j < numStyleIds.GetCount(); j++)
            {
                wxString id = numStyleIds[j];
                wxString numStyleLink = numStyleLinks[j];

                wxDOCXStringToStringHashMap::iterator existing = m_styleNameToLinkedStyleId.find(numStyleLink);
                if (existing != m_styleNameToLinkedStyleId.end())
                {
                    // Now we map from the abstract num id to the actual list style name, so it'll
                    // be as if a normal one where we created the list definition, only it's already been done.
                    m_styleIdToName[id + wxT(" _list")] = existing->second;
                }
            }
        }

        else

        //-----------------------------------------
        if (internal_name == wxT("word/core.xml") || internal_name == wxT("docProps/core.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            wxXmlDocument coreProperties;
            coreProperties.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (coreProperties.IsOk())
            {
                m_documentProperties.ParseDOCXDocumentProperties(coreProperties.GetRoot());
            }

        } // else if (internal_name == wxT("custom.xml"))
        else
        if (internal_name == wxT("word/custom.xml") || internal_name == wxT("docProps/custom.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            wxXmlDocument customProperties;
            customProperties.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (customProperties.IsOk())
            {
                m_documentProperties.ParseDOCXCustomDocumentProperties(customProperties.GetRoot());
            }

        } // else if (internal_name == wxT("custom.xml"))
        else
        //-----------------------------------------
        if (internal_name == wxT("word/settings.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            wxXmlDocument settingsProperties;
            settingsProperties.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (settingsProperties.IsOk())
            {
                ParseSettingsXML(settingsProperties.GetRoot());
            }

        } // else if (internal_name == wxT("core.xml"))
        else
        //-----------------------------------------
        if (internal_name == wxT("word/comments.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            m_commentsDocument.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
        } // else if (internal_name == wxT("comments.xml"))
        else
        //-----------------------------------------
        if (internal_name == wxT("word/document.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            content.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (content.IsOk())
                // We have populated content, so we have to process it at the end anyways
                result = wxDOCXHANDLER_RESULT_POSTPONED;
            else
                // Parsing to XML failed so not much to do:
                // as content is principal the method fails immediately
                break;

        } // else if (internal_name == wxT("document.xml"))
        else
        //-----------------------------------------
        if (internal_name.Lower().Matches(wxT("word/theme/*theme*.xml")))
        {
            // Don't bother notifying, it's just more to translate.
#if 0
            if (!Notify(wxString::Format(wxT("Reading theme file %s"), internal_name.c_str())))
                return false;
#endif

            // Read XML document from current entry
            wxXmlDocument themes;
            themes.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (themes.IsOk())
                ParseThemeFile(themes.GetRoot());
        }
#ifdef wxHAVE_RICHTEXT2
        else if (FileUtilities::GetExtension(internal_name).Lower() == wxT("xml") && wxPathOnly(internal_name) == wxT("word"))
        {
            // Extract headers, footers etc. to temporary folder
            wxString tempFilename = FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), wxFileNameFromPath(internal_name));

            {
                wxFileOutputStream fileStream(tempFilename);
                FileUtilities::BufferedCopy(*zip, fileStream);
            }

            m_imageNames.Add(wxFileNameFromPath(internal_name));
            m_imageFilenames.Add(tempFilename);
        }
        else if (FileUtilities::GetExtension(internal_name).Lower() == wxT("xml") && wxPathOnly(internal_name) == wxT("customXml"))
        {
            wxXmlDocument* doc = new wxXmlDocument;
            if (doc->Load(*zip))
            {
                if (doc->GetRoot()->GetName() == wxT("b:Sources"))
                {
                    // Parse bibliographical refs
                    if (!m_bibliographyDB)
                    {
                        m_bibliographyDB = new wxRichTextBibRefDB;
                        m_bibliographyDB->GetTemplate().InitStandardTemplate();
                    }
                    wxString log;
                    m_bibliographyDB->ParseDOCXBibliography(doc, log);

                    if (!log.IsEmpty())
                        Log(log);

                    if (m_bibliographyDB->GetBibRefs().GetCount() == 0)
                    {
                        delete m_bibliographyDB;
                        m_bibliographyDB = NULL;
                    }
                }
            }
            delete doc;
        }
#endif
        else
        //-----------------------------------------
        if (wxImageBlock::DetermineImageType(internal_name) != -1 ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("wmf") ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("emf") ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("svm"))
        // if (internal_name.BeforeFirst('/') == wxT("Pictures"))
        {
            if (GetImportImages())
            {
                int bitmapType = wxImageBlock::DetermineImageType(internal_name);

                if (bitmapType != -1
#ifdef __WXMSW__
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("wmf")
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("emf")
#endif
#if 1
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("svm")
#endif
                    )
                {
                    // Only find images under /word/media, not under /media
                    if (internal_name.Find(wxT("word")) == 0)
                    {
                        if (!Notify(wxString::Format(_("Extracting image %s"), internal_name.c_str())))
                            return false;

                        wxString tempFilename = FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), wxFileNameFromPath(internal_name));

                        {
                            wxFileOutputStream fileStream(tempFilename);
                            FileUtilities::BufferedCopy(*zip, fileStream);
                        }

                        m_imageNames.Add(wxFileNameFromPath(internal_name));
                        m_imageFilenames.Add(tempFilename);
                    }
                }
                else
                {
                    // thumbnail.wmf is a special file not used in the document, ignore it.
                    if (internal_name != wxT("thumbnail.wmf"))
                    {
                        wxString shortName = wxFileNameFromPath(internal_name);
                        Log(wxString::Format(_("Sorry, could not handle this type of image: %s"), shortName.c_str()));
                    }
                }
            }
        }

    }; //   while ((entry = zip->GetNextEntry()))

    delete entry; // Eventually delete the current entry, as we received it with ownership.
    delete zip; // Delete the zip stream created from input stream inside this method.

    {
        // Parse the styles just read
        Notify(_("Parsing styles"));

        m_currentXMLFilename = wxT("styles.xml");

        // Parse the document defaults first
        {
            wxArrayString request;
            request.Add(wxT("w:styles"));
            request.Add(wxT("w:docDefaults"));
            request.Add(wxT("w:rPrDefault"));
            request.Add(wxT("w:rPr"));

            const wxXmlNode* docDefaultsNode;
            if ((docDefaultsNode = FindXmlBranch(request, stylesDocument.GetRoot())))
            {
#ifdef wxHAVE_RICHTEXT2
                // Ignore advanced properties in this context, for now.
                wxRichTextProperties extraProperties;
                ParseCharacterAttributes(m_defaultStyle, docDefaultsNode, extraProperties);
#else
                ParseCharacterAttributes(m_defaultStyle, docDefaultsNode);
#endif
                // Override font size with our usual default
                m_defaultStyle.SetFontSize(12);

                // EXPERIMENTAL
#if 0
                if (!m_defaultStyle.HasFontFaceName())
                    m_defaultStyle.SetFontFaceName(wxT("Times New Roman"));
#endif
            }
        }

        {
            wxArrayString request;
            request.Add(wxT("w:styles"));
            request.Add(wxT("w:docDefaults"));
            request.Add(wxT("w:pPrDefault"));
            request.Add(wxT("w:pPr"));

            const wxXmlNode* docDefaultsNode;
            if ((docDefaultsNode = FindXmlBranch(request, stylesDocument.GetRoot())))
            {
                ParseParagraphAttributes(m_defaultStyle, docDefaultsNode);
            }

            // 2018-03-14. If there is no justification, it implies a default of left alignment.
            if (!m_defaultStyle.HasAlignment())
                m_defaultStyle.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
        }

        ParseStyles(stylesDocument.GetRoot());
        ParseStyles(stylesWithEffectsDocument.GetRoot());
    }

#ifdef __WXDEBUG__
    sm_visitedNodes.Clear();
#endif

    int i;
    wxList toDelete;
    // Rename all styles from id to proper name, and delete any old styles that had the same name
    for (i = 0; i < (int) buffer->GetStyleSheet()->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = m_fastStyleSheet.GetCharacterStyle(i);
        ReplaceIdWithName(def, m_fastStyleSheet, toDelete);
    }
    DeleteStyles(m_fastStyleSheet, toDelete);
    
    toDelete.Clear();
    for (i = 0; i < (int) buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        ReplaceIdWithName(def, m_fastStyleSheet, toDelete);
    }
    DeleteStyles(m_fastStyleSheet, toDelete);
    
    toDelete.Clear();
    for (i = 0; i < (int) buffer->GetStyleSheet()->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = m_fastStyleSheet.GetListStyle(i);
        ReplaceIdWithName(def, m_fastStyleSheet, toDelete);
    }
    DeleteStyles(m_fastStyleSheet, toDelete);
    
#ifdef wxHAVE_RICHTEXT2
    toDelete.Clear();
    for (i = 0; i < (int) buffer->GetStyleSheet()->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = buffer->GetStyleSheet()->GetBoxStyle(i);
        ReplaceIdWithName(def, m_fastStyleSheet, toDelete);
    }
    DeleteStyles(m_fastStyleSheet, toDelete);
#endif

    m_fastStyleSheet.SetStyleSheet(buffer->GetStyleSheet());

    if (result == wxDOCXHANDLER_RESULT_POSTPONED) // If we have still to parse content
    {
        // Parse footnotes
        Notify(_("Parsing footnotes"));
        
        wxXmlNode* footnotes = footnotesDocument.GetRoot();
        if (footnotes)
        {
            m_currentXMLFilename = wxT("footnotes.xml");

            wxXmlNode* node = footnotes->GetChildren();
            while (node)
            {
                if (node->GetName() == wxT("w:footnote"))
                {
                    wxString id = node->GetAttribute(wxT("w:id"), wxEmptyString);
                    wxString type = node->GetAttribute(wxT("w:type"), wxEmptyString);
                    if (type != wxT("continuationSeparator") && type != wxT("separator"))
                    {
                        wxRichTextBuffer *footnoteBuffer = new wxRichTextBuffer;
                        wxRichTextCompositeObject* p = footnoteBuffer;
                        WriteDOCXChildren(node, & p, 1);
                        
                        if (!id.IsEmpty())
                            m_footnotes[id] = footnoteBuffer;
                    }
                }
                node = node->GetNext();
            }
        }
        
        // Parse endnotes
        wxXmlNode* endnotes = endnotesDocument.GetRoot();
        if (endnotes)
        {
            m_currentXMLFilename = wxT("endnotes.xml");

            wxXmlNode* node = endnotes->GetChildren();
            while (node)
            {
                if (node->GetName() == wxT("w:endnote"))
                {
                    wxString id = node->GetAttribute(wxT("w:id"), wxEmptyString);
                    wxString type = node->GetAttribute(wxT("w:type"), wxEmptyString);
                    if (type != wxT("continuationSeparator") && type != wxT("separator"))
                    {
                        wxRichTextBuffer *endnoteBuffer = new wxRichTextBuffer;
                        wxRichTextCompositeObject* p = endnoteBuffer;
                        WriteDOCXChildren(node, & p, 1);
                        
                        if (!id.IsEmpty())
                            m_endnotes[id] = endnoteBuffer;
                    }
                }
                node = node->GetNext();
            }
        }

        // Check if we can successfuly parse content now
        m_currentXMLFilename = wxT("document.xml");

        if (ParseContent(content.GetRoot(), m_richTextBuffer))
            result = wxDOCXHANDLER_RESULT_DONE;
    }

#ifdef wxHAVE_RICHTEXT2
    if (GetImportCrossReferences())
    {
        ResolveBookmarksOrReferences(* m_richTextBuffer);
        FixCrossReferences(* m_richTextBuffer);
        ClearReferenceRecords();
    }
    
    if (ConvertHeadingsToOutline(m_richTextBuffer->GetStyleSheet(), * m_richTextBuffer))
    {
        // Renumber the headings now, to get bullet text into a Jutoh-friendly state
        wxArrayInt levels;
        wxRichTextOutlineStyle::InitLevels(levels);
        GetExtraStyles().GetOutlineStyles().AddDefaultOutlineStyleIfNecessary();
        wxRichTextOutlineStyle& outlineStyle = GetExtraStyles().GetOutlineStyles().GetStyles()[0];
        outlineStyle.RenumberHeadings(* m_richTextBuffer, levels, true /* renumber, not remove */);
    }

    // Now remove the temporary paragraph styles associated with list levels
    for (i = 0; i < (int) m_fastStyleSheet.GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* listDef = m_fastStyleSheet.GetListStyle(i);
        int j;
        for (j = 0; j < listDef->GetLevelCount(); j++)
        {
            if (listDef->GetLevelAttributes(j)->HasParagraphStyleName())
            {
                listDef->GetLevelAttributes(j)->SetParagraphStyleName(wxEmptyString);
                listDef->GetLevelAttributes(j)->SetFlags(listDef->GetLevelAttributes(j)->GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            }
        }
    }
#endif

    // Delete footnote buffers
    wxDOCXStringToBufferHashMap::iterator it = m_footnotes.begin();
    while (it != m_footnotes.end())
    {
        delete it->second;
        it ++;
    }
    m_footnotes.clear();

    it = m_endnotes.begin();
    while (it != m_endnotes.end())
    {
        delete it->second;
        it ++;
    }
    m_endnotes.clear();

    // Delete any images we don't use

    {
        size_t i;
        for (i = 0; i < m_imageFilenames.GetCount(); i++)
        {
            wxString filename = m_imageFilenames[i];
            if (wxFileExists(filename))
                wxRemoveFile(filename);
        }

        m_imageFilenames.Clear();
        m_imageNames.Clear();
    }

    // Process lists to cope with the fact that non-contiguous list items (except those using continuation paragraphs)
    // can't be supported in wxRTC and HTML generation (not all HTML/ebooks systems support setting the list item number
    // to an arbitrary value).

    {
        // First, find all lists that are associated with non-contiguous paragraphs.
        wxArrayString problemListNames;

        // TODO: footnotes/endnotes. Assume for now that they are simple and don't contain lists.
        {
            wxRichTextIterator it(buffer);
            it.FirstParagraph();
            while (it.HasParagraph())
            {
                wxRichTextParagraph* para = it.GetCurrentParagraph();

#ifdef __WXDEBUG__
                wxString paraText = RichTextUtilities::GetTextForParagraph(para);
#endif

                if (para->GetAttributes().HasListStyleName() &&
                    para->GetAttributes().HasBulletNumber() &&
                    para->GetAttributes().HasOutlineLevel() &&
                    (0 != (para->GetAttributes().GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER|wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER))) &&
                    (wxNOT_FOUND == problemListNames.Index(para->GetAttributes().GetListStyleName())))
                {
                    wxString listStyle = para->GetAttributes().GetListStyleName();
                    int level = para->GetAttributes().GetOutlineLevel();
                    int num = para->GetAttributes().GetBulletNumber();
                    bool isBad = false;
                    wxRichTextParagraph* sibling = wxDynamicCast(RichTextUtilities::GetPreviousSibling(para), wxRichTextParagraph);
                    while ((num > 1) && sibling && !isBad)
                    {
                        if (sibling->GetAttributes().HasListStyleName())
                        {
                            if (sibling->GetAttributes().GetListStyleName() == listStyle && sibling->GetAttributes().HasOutlineLevel())
                            {
                                if (sibling->GetAttributes().GetOutlineLevel() == level)
                                {
                                    if (num == 1)
                                    {
                                        // Implies 2 contiguous lists of the same kind, which we can't cope with I think
                                        isBad = true;
                                        break;
                                    }
                                    else
                                        num --;
                                }
                                // else continue because we have an item at a different level
                            }
                            else
                            {
                                if (num > 1)
                                {
                                    isBad = true;
                                    break;
                                }
                                else
                                    break;
                            }
                        }
                        else
                        {
                            if (num > 1)
                            {
                                // We didn't find the first item contiguously, so
                                // flag this as bad.
                                isBad = true;
                                break;
                            }
                            else
                                // OK
                                break;
                        }

                        sibling = wxDynamicCast(RichTextUtilities::GetPreviousSibling(sibling), wxRichTextParagraph);
                    }

                    // Might have been the first in the buffer
                    if (!isBad && num > 1)
                        isBad = true;

                    if (isBad)
                        problemListNames.Add(listStyle);
                }

                it.NextParagraph();
            }
        }

        // Now fix the buffer, by expanding the bullets and placing before 
        if (problemListNames.GetCount() > 0)
        {
            wxRichTextIterator it(buffer);
            it.FirstParagraph();
            while (it.HasParagraph())
            {
                wxRichTextParagraph* para = it.GetCurrentParagraph();
                if (para->GetAttributes().HasListStyleName() &&
                    para->GetAttributes().HasBulletNumber() &&
                    para->GetAttributes().HasOutlineLevel() &&
                    (wxNOT_FOUND != problemListNames.Index(para->GetAttributes().GetListStyleName())))
                {
                    wxString listStyle = para->GetAttributes().GetListStyleName();
                    wxRichTextListStyleDefinition* listDef = m_fastStyleSheet.FindListStyle(listStyle);
                    if (listDef)
                    {
                        wxRichTextAttr attr;
                        wxRichTextAttr bulletTextAttr;
                        wxRichTextAttr startOfParaAttr;

                        // In Word, the bullet takes on the attributes of the text at the start of the
                        // paragraph. Traverse para until we get past images and fields
                        wxRichTextPlainText* firstText = RichTextUtilities::GetFirstTextObject(para);
                        if (firstText)
                            startOfParaAttr = firstText->GetAttributes();

                        wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(para->GetAttributes().GetOutlineLevel());
                        if (levelAttr)
                        {
                            attr = * levelAttr;
                            attr.Apply(startOfParaAttr);

                            attr.SetBulletNumber(para->GetAttributes().GetBulletNumber());
                            attr.SetOutlineLevel(para->GetAttributes().GetOutlineLevel());
                            wxString bulletText = RichTextUtilities::GetListBulletText(attr);

                            attr.SetFlags(attr.GetFlags() & (wxTEXT_ATTR_CHARACTER & ~wxTEXT_ATTR_URL));
                            bulletTextAttr.Apply(attr);

                            if (!bulletText.IsEmpty())
                            {
                                bulletText += wxT(" ");
                            }

                            // If we have explicitly expanded a bullet, insert it.
                            if (!bulletText.IsEmpty())
                            {
                                wxRichTextPlainText* text = new wxRichTextPlainText;
                                text->SetText(bulletText);
                                text->SetAttributes(bulletTextAttr);
                                para->InsertChild(text, NULL);
                                para->GetAttributes().SetListStyleName(wxEmptyString);
                                para->GetAttributes().SetFlags(para->GetAttributes().GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);
                            }
                        }
                    }
                }

                it.NextParagraph();
            }
        }
    }

#ifdef wxHAVE_RICHTEXT2
    // Clean up temporary properties
    {
        wxRichTextIterator it(buffer);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            if (it.GetCurrentParagraph()->GetProperties().HasProperty(wxT("SectionProperties")))
                it.GetCurrentParagraph()->GetProperties().Remove(wxT("SectionProperties"));

            it.NextParagraph();
        }
    }
#endif

    if (!Notify(_("Cleaning up style sheet")))
        return false;

    // Rename styles

    // Check if face names are present on our system
    wxFontEnumerator fontEnum;
    fontEnum.EnumerateFacenames();
    wxArrayString systemFonts = fontEnum.GetFacenames();

    wxStringTable fallbackTable;
    fallbackTable.AddString(wxT("Times"), wxT("Times New Roman"));
    fallbackTable.AddString(wxT("Roman"), wxT("Times New Roman"));
#ifdef __WXMSW__
    fallbackTable.AddString(wxT("Swiss"), wxT("Arial"));
#else
    fallbackTable.AddString(wxT("Swiss"), wxT("Helvetica"));
#endif

    // Use the theme fonts if possible

    wxString majorFont, minorFont;

    if (!m_fontTheme.IsEmpty())
    {
        {
            const wxDOCXStringToStringHashMap::iterator& it = m_themeMajorFonts.find(m_fontTheme);
            if (it != m_themeMajorFonts.end())
                majorFont = it->second;
        }
        {
            const wxDOCXStringToStringHashMap::iterator& it = m_themeMinorFonts.find(m_fontTheme);
            if (it != m_themeMinorFonts.end())
                minorFont = it->second;
        }
    }

    if (!majorFont.IsEmpty())
    {
        if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility || GetFontSubstitutionMethod() == FontSubstitution_Minimal)
            majorFont = RichTextUtilities::SubstituteFont(majorFont, systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
        else
            majorFont = RichTextUtilities::SubstituteFont(majorFont, systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), & fallbackTable);
    }

    if (!minorFont.IsEmpty())
    {
        if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility || GetFontSubstitutionMethod() == FontSubstitution_Minimal)
            minorFont = RichTextUtilities::SubstituteFont(minorFont, systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
        else
            minorFont = RichTextUtilities::SubstituteFont(minorFont, systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), & fallbackTable);
    }

    if (!m_defaultStyle.HasFontFaceName() && !minorFont.IsEmpty())
        m_defaultStyle.SetFontFaceName(minorFont);
    else
    {
        if (!m_defaultStyle.HasFontFaceName())
            m_defaultStyle.SetFontFaceName(m_defaultFaceName);

        wxString oldFaceName(m_defaultStyle.GetFontFaceName());
        wxString faceName;
        
        if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility || GetFontSubstitutionMethod() == FontSubstitution_Minimal)
            faceName = RichTextUtilities::SubstituteFont(oldFaceName, systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
        else
            faceName = RichTextUtilities::SubstituteFont(oldFaceName, systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), & fallbackTable);
        m_defaultStyle.SetFontFaceName(faceName);
    }

    if (buffer->GetStyleSheet())
    {
        // Remove the association between paragraph style and list style, because it could
        // confuse style application code and cause outline levels to be reset to the wrong number.
        for (i = 0; i < (int) buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            if (def->GetStyle().HasListStyleName())
            {
                def->GetStyle().SetListStyleName(wxEmptyString);
                def->GetStyle().SetFlags(def->GetStyle().GetFlags() & ~(wxTEXT_ATTR_LIST_STYLE_NAME));

                // Very rough heuristic to prevent headings having their outline level
                // removed. Need to have a more reliable method of keeping outline levels
                // for headings, while removing them from styles used for list paragraphs.
                if (!def->GetName().Matches(wxT("Heading*")))
                {
                    def->GetStyle().SetOutlineLevel(0);
                    def->GetStyle().SetFlags(def->GetStyle().GetFlags() & ~(wxTEXT_ATTR_OUTLINE_LEVEL|wxTEXT_ATTR_LIST_STYLE_NAME));
                }
            }

            // Also remove page breaks from styles, if specified, but only after processing
            // content since it may have been needed
            if (GetFlags() & wxRICHTEXT_HANDLER_DOCX_REMOVE_PAGE_BREAKS)
                def->GetStyle().SetFlags(def->GetStyle().GetFlags() & ~wxTEXT_ATTR_PAGE_BREAK);

            // See if we can set the theme font for headings, if we haven't defined
            // a font in a base class. Note that while m_headingStyles may identify
            // paragraph styles with 'heading'-style fonts, it may not reliably distinguish
            // between headings and paragraphs to be used in the above code.
            if (!majorFont.IsEmpty() && m_headingStyles.Index(def->GetName()) != wxNOT_FOUND)
            {
                wxRichTextAttr attr(m_fastStyleSheet.GetStyleMergedWithBase(def));
                if (!attr.HasFontFaceName())
                {
                    attr.SetFontFaceName(majorFont);
                    def->SetStyle(attr);
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Delete all box styles since they are mostly automatic
        while (m_fastStyleSheet.GetBoxStyleCount() > 0)
        {
            wxRichTextBoxStyleDefinition* def = m_fastStyleSheet.GetBoxStyle(0);
            m_fastStyleSheet.RemoveBoxStyle(def, true);
        }
#endif

        // Compatibility with old behaviour: only process paragraph styles, and
        // only use our fallback table to use similar face names.
        if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility)
        {
            for (i = 0; i < (int) m_fastStyleSheet.GetParagraphStyleCount(); i++)
            {
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
                if (def->GetStyle().HasFontFaceName())
                {
                    wxString faceName = RichTextUtilities::SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
                    def->GetStyle().SetFontFaceName(faceName);
                }
            }
        }
        else
        {
            for (i = 0; i < (int) m_fastStyleSheet.GetStyleCount(); i++)
            {
                wxRichTextStyleDefinition* def = m_fastStyleSheet.GetStyle(i);
                if (def->GetStyle().HasFontFaceName())
                {
                    wxString faceName;
                    // If minimal, only use the basic fallback table
                    if (GetFontSubstitutionMethod() == FontSubstitution_Minimal)
                        faceName = RichTextUtilities::SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
                    else
                        faceName = RichTextUtilities::SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), & fallbackTable);
                    def->GetStyle().SetFontFaceName(faceName);
                }

                wxRichTextListStyleDefinition* listDef = wxDynamicCast(def, wxRichTextListStyleDefinition);
                if (listDef)
                {
                    size_t j;
                    for (j = 0; j < (size_t) listDef->GetLevelCount(); j++)
                    {
                        wxRichTextAttr* attr = listDef->GetLevelAttributes(j);
                        if (attr && attr->HasFontFaceName())
                        {
                            wxString faceName;
                            // If minimal, only use the basic fallback table
                            if (GetFontSubstitutionMethod() == FontSubstitution_Minimal)
                                faceName = RichTextUtilities::SubstituteFont(attr->GetFontFaceName(), systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
                            else
                                faceName = RichTextUtilities::SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), & fallbackTable);

                            attr->SetFontFaceName(faceName);
                        }
                    }
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Correct indentation inheritance where wxRTC can't separately represent
        // left indent and first line indent
        for (i = 0; i < (int) m_fastStyleSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            wxRichTextAttr attr(def->GetStyle());
            wxString baseName = def->GetBaseStyle();
            int leftIndent = 0, firstLineIndent = 0;
            bool haveLeftIndent = def->GetProperties().HasProperty(wxT("LeftIndent"));
            bool haveFirstLineIndent = def->GetProperties().HasProperty(wxT("FirstLineIndent"));
            bool haveHangingIndent = def->GetProperties().HasProperty(wxT("HangingIndent"));
            if ((haveLeftIndent && haveFirstLineIndent) || !attr.HasLeftIndent() || haveHangingIndent)
            {
                // No need to do anything, we have full indent information, or none at all.
                // Plus, we don't currently tackle hanging indent at all, just to simplify things.
            }
            else
            {
                if (haveLeftIndent)
                    leftIndent = def->GetProperties().GetPropertyLong(wxT("LeftIndent"));
                if (haveFirstLineIndent)
                    firstLineIndent = def->GetProperties().GetPropertyLong(wxT("FirstLineIndent"));
                wxArrayString visitedStyles; // loop detection
                while (!baseName.IsEmpty())
                {
                    wxRichTextParagraphStyleDefinition* baseDef = m_fastStyleSheet.FindParagraphStyle(baseName);
                    if (baseDef)
                    {
                        if (visitedStyles.Index(baseName) != wxNOT_FOUND)
                        {
                            baseName = wxEmptyString;
                            break;
                        }

                        visitedStyles.Add(baseName);

                        // We have both left indent and first line indent: don't go any further,
                        // since these can be inherited normally by wxRTC.
                        if (baseDef->GetProperties().HasProperty(wxT("LeftIndent")) && !haveLeftIndent)
                        {
                            leftIndent = baseDef->GetProperties().GetPropertyLong(wxT("LeftIndent"));
                            haveLeftIndent = true;
                        }
                            
                        if (baseDef->GetProperties().HasProperty(wxT("FirstLineIndent")) && !haveFirstLineIndent)
                        {
                            firstLineIndent = baseDef->GetProperties().GetPropertyLong(wxT("FirstLineIndent"));
                            haveFirstLineIndent = true;
                        }

                        if (baseDef->GetProperties().HasProperty(wxT("HangingIndent")))
                        {
                            // If we have a hanging indent, stop processing
                            baseName = wxEmptyString;
                            if (haveLeftIndent && !haveFirstLineIndent && !haveHangingIndent)
                            {
                                int hangingIndent = baseDef->GetProperties().GetPropertyLong(wxT("HangingIndent"));
                                attr.SetLeftIndent(leftIndent - hangingIndent, hangingIndent);
                                def->SetStyle(attr);
                            }
                            break;
                        }
                        else if (haveLeftIndent && haveFirstLineIndent)
                        {
                            baseName = wxEmptyString;
                            attr.SetLeftIndent(leftIndent + firstLineIndent, - firstLineIndent);
                            def->SetStyle(attr);
                            break;
                        }
                        else
                            baseName = baseDef->GetBaseStyle();
                    }
                    else
                        baseName = wxEmptyString;
                }
            }
        }
        for (i = 0; i < (int) m_fastStyleSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            def->GetProperties().Remove(wxT("LeftIndent"));
            def->GetProperties().Remove(wxT("FirstLineIndent"));
            def->GetProperties().Remove(wxT("HangingIndent"));
        }
#endif

    }

    for (i = 0; i < (int) buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        // Reset borders etc. in case were used for horizontal rule
        def->GetStyle().GetTextBoxAttr().Reset();
    }

#if 0
    wxLogDebug(wxT("Paragraph style names at end of import:"));
    for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        wxString name(def->GetName());
        wxLogDebug(name);
    }    
#endif
    
    if (buffer->GetStyleSheet() /* && (GetFlags() & wxRICHTEXT_HANDLER_APPLY_STYLE_SHEET) */)
    {
        if (!Notify(_("Applying style sheet")))
            return false;

        if (GetApplyStyleSheetDefaults())
        {
            // If we've set the mode to use document defaults dynamically,
            // don't set all the font names and sizes in styles: set in
            // the default attributes instead.
            if (!m_defaultStyle.HasFontFaceName())
                m_defaultStyle.SetFontFaceName(m_defaultFaceName);
            if (!m_defaultStyle.HasFontSize())
                m_defaultStyle.SetFontSize(12);
            
            wxRichTextStyleSheetDefaults styleSheetDefaults(buffer->GetStyleSheet());
            styleSheetDefaults.SetDefaultAttributes(m_defaultStyle);
        }
        else
        {
#if 0
            // Apply m_defaultStyle to Normal (or other name of default style)
            // Actually should be done in the loop below as Normal won't have a base style.
            wxRichTextParagraphStyleDefinition* def = buffer->GetStyleSheet()->FindParagraphStyle(m_defaultParagraphStyle);
            if (def && !m_defaultStyle.IsDefault())
            {
                wxRichTextAttr attr(m_defaultStyle);
                attr.Apply(def->GetStyle());
                def->SetStyle(attr);
            }
#endif

            if (!m_defaultStyle.IsDefault())
            {
                size_t i;
                for (i = 0; i < buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
                {
                    wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);

                    if (def->GetBaseStyle().IsEmpty())
                    {
                        wxRichTextAttr attr(m_defaultStyle);
                        attr.Apply(def->GetStyle());
                        def->SetStyle(attr);
                    }
                }
            }

            // We need to be able to specify:
            // * Compatibility with Jutoh 2: set missing style name and point size values. Could do that after loading.
            // Except that we know the default face name here.
            if (GetEnsureEssentialParagraphAttributesSet())
            {
                wxString defaultFaceName;
                if (m_defaultStyle.HasFontFaceName())
                    defaultFaceName = m_defaultStyle.GetFontFaceName();
                RichTextUtilities::EnsureEssentialAttributesSet(buffer->GetStyleSheet(), defaultFaceName);
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Add new styles if we have contextual spacing that's not supported by Jutoh styles.
        FixContextualSpacing(* buffer);
        ResetContextualSpacingFlags();
#endif

        // TODO: must use own version and make it efficient (don't recreate font
        // for each paragraph as we do now, because definition doesn't contain
        // font so when we convert, we recreate font).
        wxAutomaticStylesHelper helper(buffer);
        helper.ApplyStyleSheet(buffer->GetStyleSheet());
    }

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    // Clean up drop caps which is specified in a separate paragraph. Transfer
    // the text and the drop caps properties to the next paragraph and delete the redundant paragraph.
    {
        buffer->UpdateRanges();
        wxRichTextIterator it(buffer, wxRichTextIterator::RECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextAdvancedAttr advancedAttr;
            advancedAttr.CopyFrom(it.GetCurrentParagraph());
            if (advancedAttr.HasDropCaps())
            {
                wxString text = RichTextUtilities::GetTextForParagraph(it.GetCurrentParagraph());
                if (!text.IsEmpty())
                {
                    wxRichTextParagraph* nextPara = wxDynamicCast(RichTextUtilities::GetNextSibling(it.GetCurrentParagraph()), wxRichTextParagraph);
                    if (nextPara)
                    {
                        advancedAttr.m_dropCapsCharCount = text.Length();

                        wxRichTextPlainText* firstText = wxDynamicCast(nextPara->GetChildAtPosition(0), wxRichTextPlainText);
                        if (firstText)
                            firstText->SetText(text + firstText->GetText());
                        else
                            nextPara->InsertChild(new wxRichTextPlainText(text), nextPara->GetChildAtPosition(0));

                        it.DeleteCurrentParagraph();
                        buffer->UpdateRanges();

                        wxRichTextParagraphLayoutBox* parentContainer = nextPara->GetParentContainer();
                        if (parentContainer)
                        {
                            wxAutomaticStylesHelper helper(buffer);
                            helper.SetFocusObject(parentContainer);
                            helper.SetStyle(nextPara->GetRange().FromInternal(), wxRichTextAttr(), advancedAttr, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
                        }

                        it.NextParagraph();
                    }
                }
            }
            
            it.NextParagraph();
        }
    }
#endif
    
    // Ensure case-insensitive links are set to the actual bookmarks
    RichTextUtilities::FixCaseInsensitiveLinks(*buffer);

    // Scaler must be released before return
    delete m_scaler;
    m_scaler = NULL;
    // and result depends on whether all parsing was done properly
    return result == wxDOCXHANDLER_RESULT_DONE;
}
#endif

void wxRichTextDOCXHandler::ReplaceIdWithName(wxRichTextStyleDefinition* def, wxRichTextFastStyleSheet& sheet, wxList& toDelete)
{
    wxString originalName = def->GetName();
    wxString newName = FindStyleNameForStyleId(originalName);
    bool newNameWasCoincidentallyId = false;
    if (!newName.IsEmpty())
    {
        wxString name2 = FindStyleNameForStyleId(newName);
        if (!name2.IsEmpty())
        {
            // Don't remove style if the name was coincidentally also an id of a completely
            // different style.
            newNameWasCoincidentallyId = true;
        }
    }

    if (!newName.IsEmpty() && newName != originalName && !newNameWasCoincidentallyId)
    {
        // If there's already a definition of this name, remove it later

        if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
        {
            wxRichTextListStyleDefinition* listStyle = sheet.FindListStyle(newName);
            if (listStyle && !toDelete.Find(listStyle))
                toDelete.Append(listStyle);
        }
        else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
        {
            wxRichTextParagraphStyleDefinition* paraStyle = sheet.FindParagraphStyle(newName);
            if (paraStyle && !toDelete.Find(paraStyle))
                toDelete.Append(paraStyle);
        }
        else if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
        {
            wxRichTextCharacterStyleDefinition* charStyle = sheet.FindCharacterStyle(newName);
            if (charStyle && !toDelete.Find(charStyle))
                toDelete.Append(charStyle);
        }
#ifdef wxHAVE_RICHTEXT2
        else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
        {
            wxRichTextBoxStyleDefinition* boxStyle = sheet.FindBoxStyle(newName);
            if (boxStyle && !toDelete.Find(boxStyle))
                toDelete.Append(boxStyle);
        }
#endif

        def->SetName(newName);
    }

    if (!def->GetBaseStyle().IsEmpty())
    {
        wxString baseStyleName = FindStyleNameForStyleId(def->GetBaseStyle());
        if (!baseStyleName.IsEmpty())
            def->SetBaseStyle(baseStyleName);
    }

    if (def->GetStyle().GetParagraphStyleName() == originalName && !newName.IsEmpty())
        def->GetStyle().SetParagraphStyleName(newName);
    if (def->GetStyle().GetCharacterStyleName() == originalName && !newName.IsEmpty())
        def->GetStyle().SetCharacterStyleName(newName);
    if (def->GetStyle().GetListStyleName() == originalName && !newName.IsEmpty())
        def->GetStyle().SetListStyleName(newName);
#ifdef wxHAVE_RICHTEXT2
    if (def->GetStyle().GetTextBoxAttr().GetBoxStyleName() == originalName && !newName.IsEmpty())
        def->GetStyle().GetTextBoxAttr().SetBoxStyleName(newName);
#endif

    wxRichTextParagraphStyleDefinition* paraDef = wxDynamicCast(def, wxRichTextParagraphStyleDefinition);
    if (paraDef && !paraDef->GetNextStyle().IsEmpty())
    {
        wxString nextStyleName = FindStyleNameForStyleId(paraDef->GetNextStyle());
        if (!nextStyleName.IsEmpty())
            paraDef->SetNextStyle(nextStyleName);
    }

    wxRichTextListStyleDefinition* listDef = wxDynamicCast(def, wxRichTextListStyleDefinition);
    if (listDef)
    {
        // Nothing to do AFAIK
        // Actually, yes there is. We associate paragraph names with list styles in order
        // to figure out whether headings have auto-numbering. So convert the paragraph name if
        // it exists.
        int i;
        for (i = 0; i < listDef->GetLevelCount(); i++)
        {
            if (listDef->GetLevelAttributes(i)->HasParagraphStyleName() && !listDef->GetLevelAttributes(i)->GetParagraphStyleName().IsEmpty())
            {
                wxString pName = FindStyleNameForStyleId(listDef->GetLevelAttributes(i)->GetParagraphStyleName());
                listDef->GetLevelAttributes(i)->SetParagraphStyleName(pName);
            }
        }
    }

    if (paraDef && !listDef)
    {
        // See if we have a linked list style
        if (paraDef->GetStyle().HasListStyleName())
        {
            wxString listStyleName = FindStyleNameForStyleId(paraDef->GetStyle().GetListStyleName());
            if (!listStyleName.IsEmpty())
                paraDef->GetStyle().SetListStyleName(listStyleName);
        }
    }
}

void wxRichTextDOCXHandler::DeleteStyles(wxRichTextFastStyleSheet& sheet, wxList& toDelete)
{
    size_t i;
    for (i = 0; i < toDelete.GetCount(); i++)
    {
        wxRichTextStyleDefinition* def = wxDynamicCast(toDelete[i], wxRichTextStyleDefinition);
        sheet.RemoveStyle(def, true /* delete */);
    }
}

// Finds a default paragraph style name
wxString wxRichTextDOCXHandler::GetDefaultParagraphStyleName() const
{
    if (!m_defaultParagraphStyle.IsEmpty())
        return FindStyleNameForStyleId(m_defaultParagraphStyle);
    else if (m_fastStyleSheet.FindParagraphStyle(wxT("Normal")))
        return wxString(wxT("Normal"));
    else
        return wxString(wxT("Standard"));
}

// Gets the *actual* imported default paragraph style name, if any
wxString wxRichTextDOCXHandler::GetImportedDefaultParagraphStyleName() const
{
    if (!m_defaultParagraphStyle.IsEmpty())
        return FindStyleNameForStyleId(m_defaultParagraphStyle);
    else
        return wxEmptyString;
}

int wxRichTextDOCXHandler::CleanUpBuffer(wxRichTextParagraphLayoutBox* buffer,
        wxArrayString& paragraphMappingFrom,
        wxArrayString& paragraphMappingTo,
        wxArrayString& characterMappingFrom,
        wxArrayString& characterMappingTo)
{
    int changeCount = 0;
    wxString standardParagraphStyle = GetDefaultParagraphStyleName();

    wxRichTextObjectList::compatibility_iterator node = buffer->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (para)
        {
            if (para->GetAttributes().HasParagraphStyleName())
            {
                int idx = paragraphMappingFrom.Index(para->GetAttributes().GetParagraphStyleName());
                if (idx != -1)
                {
                    wxString name = paragraphMappingTo[idx];
                    para->GetAttributes().SetParagraphStyleName(name);
                    changeCount ++;
                }

                // Check that the style exists at all - a bug in Open/LibreOffice can mean the definition is not saved
                if (!m_fastStyleSheet.FindParagraphStyle(para->GetAttributes().GetParagraphStyleName()))
                    para->GetAttributes().SetParagraphStyleName(standardParagraphStyle);
            }
            
            wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();
            while (childNode)
            {
                wxRichTextObject* obj = childNode->GetData();
                if (obj->GetAttributes().HasCharacterStyleName())
                {
                    int idx = characterMappingFrom.Index(obj->GetAttributes().GetCharacterStyleName());
                    if (idx != -1)
                    {
                        obj->GetAttributes().SetCharacterStyleName(characterMappingTo[idx]);
                        changeCount ++;
                    }

                    // Check that the style exists at all - a bug in Open/LibreOffice can mean the definition is not saved
                    if (!m_fastStyleSheet.FindCharacterStyle(obj->GetAttributes().GetCharacterStyleName()))
                    {
                        obj->GetAttributes().SetCharacterStyleName(wxEmptyString);
                        obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
                    }
                }
                
                if (wxRichTextSpecialObject::IsSpecialObject(obj))
                {
                    // Recurse into footnotes
                    wxRichTextSpecialObject specialObject(obj);
                    if (specialObject.GetName() == wxT("footnote"))
                    {
                        wxRichTextFootnote footnote(true, specialObject);

                        if (footnote.GetParagraphs().GetChildCount() > 0)
                        {
                            int thisChangeCount = CleanUpBuffer(& footnote.GetParagraphs(),
                                        paragraphMappingFrom,
                                        paragraphMappingTo,
                                        characterMappingFrom,
                                        characterMappingTo);

                            if (thisChangeCount > 0)
                            {
                                footnote.CopyTo(specialObject);
                                specialObject.Apply(obj);

                                changeCount += thisChangeCount;
                            }
                        }
                    }
                }
                
                childNode = childNode->GetNext();
            }
        }
        
        node = node->GetNext();
    }

    return changeCount;
}

int wxRichTextDOCXHandler::ParseStyles(const wxXmlNode* const root)
{
    // Initialize count of already processed styles to zero
    int count = 0;

    // Traverse whole tree
    // -------------------
    // Main loop enumerates all siblings (if any) in a row
    for (const wxXmlNode* node = root; node; node = node->GetNext())
    {
        // If this style is supported, count it in
        if (ParseNodeForStyles(node))
        {
            ++count;
        }
        // then dive into its children
        count += ParseStyles(node->GetChildren());
    };

    return count;
}

bool wxRichTextDOCXHandler::ParseNodeForStyles(const wxXmlNode* const node)
{
    // Choose what (and if) information about some supported style this node carries:
    const wxString node_name(node->GetName());

    // Dealing with normal, named style:
    //----------------------------------
    if (node_name == wxT("w:style"))
    {
#ifdef wxHAVE_RICHTEXT2
        wxRichTextProperties properties;
        wxVariant result = ParseNodeStyle(node, properties);
#else
        wxVariant result = ParseNodeStyle(node);
#endif

        // If no style parsed, mark failure
        if (result.IsNull())
            return false;

        // Text (character or paragraph) style parsed
        if (result.IsValueKindOf(CLASSINFO(wxRichTextStyleDefinition)))
        {
            // style is added into m_styleSheet field
            wxRichTextStyleDefinition* style = wxGetVariantCast(result, wxRichTextStyleDefinition);
            if (style->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)) && m_richTextBuffer->GetStyleSheet())
            {
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(style->GetName());
                if (def)
                {
                    (* def) = *(wxRichTextParagraphStyleDefinition*) style;
                    delete style;
                    result.MakeNull();
                }
                else
                    m_fastStyleSheet.AddStyle(style);
            }
            else if (style->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)) && m_richTextBuffer->GetStyleSheet())
            {
                wxRichTextCharacterStyleDefinition* def = m_fastStyleSheet.FindCharacterStyle(style->GetName());
                if (def)
                {
                    (* def) = *(wxRichTextCharacterStyleDefinition*) style;
                    delete style;
                    result.MakeNull();
                }
                else
                    m_fastStyleSheet.AddStyle(style);
            }
            else if (style->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)) && m_richTextBuffer->GetStyleSheet())
            {
                wxRichTextListStyleDefinition* def = m_fastStyleSheet.FindListStyle(style->GetName());
                if (def)
                {
                    (* def) = *(wxRichTextListStyleDefinition*) style;
                    delete style;
                    result.MakeNull();
                }
                else
                    m_fastStyleSheet.AddStyle(style);
            }
#ifdef wxHAVE_RICHTEXT2
            else if (style->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)) && m_richTextBuffer->GetStyleSheet())
            {
                wxRichTextBoxStyleDefinition* def = m_fastStyleSheet.FindBoxStyle(style->GetName());
                if (def)
                    m_fastStyleSheet.RemoveBoxStyle(def, true);
                m_fastStyleSheet.AddStyle(style);
            }
#endif
            else
            {
                result.MakeNull();
                delete style;
            }

            return true;
        } else

        // Graphics (image related) style parsed
        if (result.IsValueKindOf(CLASSINFO(wxDOCXGraphicsStyle)))
        {

            // Insert attributes into map, hashed on style name
            wxDOCXGraphicsStyle* attr = wxGetVariantCast(result, wxDOCXGraphicsStyle);
            if (!attr->GetName().IsEmpty()) // we know the cast will succeed from the above test
            {
                t_wxDOCXGraphicsStyleHash::value_type value(attr->GetName(),
                        attr);
                m_graphicsStyleHash.insert(value);
                return true;
            }
        }
    }
    else
    {
        // Unprocessed
    }
    return false; // No other style oriented nodes supported so far
}

wxVariant wxRichTextDOCXHandler::ParseNodeStyle(
        const wxXmlNode* const node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        )
{
    // Get the style:family to filter supported ones and choose type of the style from it
#if wxCHECK_VERSION(2,9,0)
    const wxString family(node->GetAttribute(wxT("w:type"), wxEmptyString));
#else
    const wxString family(node->GetAttribute(wxT("w:type"), wxEmptyString));
#endif

    if ((family == wxT("character")) || (family == wxT("paragraph")))
    {
#ifdef wxHAVE_RICHTEXT2
        return ParseNodeTextStyle(node, properties);
#else
        return ParseNodeTextStyle(node);
#endif
    }
    else if (family == wxT("table"))
    {
#ifdef wxHAVE_RICHTEXT2
        return ParseNodeTextStyle(node, properties);
#endif
    }
    else if (family == wxT("numbering"))
    {
        // Do nothing because we actually create the number styles when we read the numbering XML.
    }
    else
    {
        Log(wxString::Format(_("Unknown style type %s"), family.c_str()));
    }
#if 0
    else if (family == wxT("graphic"))
    {
        return ParseNodeGraphicStyle(node);
    }
#endif

    return wxNullVariant;
}

wxVariant wxRichTextDOCXHandler::ParseNodeTextStyle(
        const wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        )
{
    // To build return value;
    wxVariant result;

    wxString family(node->GetAttribute(wxT("w:type"), wxEmptyString));
    wxString styleId(node->GetAttribute(wxT("w:styleId"), wxEmptyString));
    wxString name = FindChildAttributeValue(wxT("w:name"), wxT("w:val"), node);
    wxString baseId = FindChildAttributeValue(wxT("w:basedOn"), wxT("w:val"), node);
    wxString nextId = FindChildAttributeValue(wxT("w:next"), wxT("w:val"), node);
    wxString linkedStyleId = FindChildAttributeValue(wxT("w:link"), wxT("w:val"), node);

    bool isDefault = false;
    if (node->HasAttribute(wxT("w:default")) && node->GetAttribute(wxT("w:default"), wxEmptyString) == wxT("1"))
        isDefault = true;

    // The name has a lower-case letter for heading, toc, index, footer, header, caption,
    // so transform to upper case.
    if (!name.IsEmpty())
        name[0] = wxToupper(name[0]);

    // Make sure no style looks like a Jutoh automatic style
    name.Replace(wxT("+"), wxT("And"));

    wxDOCXStringToStringHashMap::iterator existing = m_styleIdToName.find(styleId);
    if (existing != m_styleIdToName.end())
        return result;

    m_styleIdToName[styleId] = name;

    // Store linked style (use name to index it, then id for other style since we don't know its name yet)
    if (!linkedStyleId.IsEmpty())
        m_styleNameToLinkedStyleId[name] = linkedStyleId;

    // We can construct proper kind of style object already,
    // as we know its kind from the style family
    wxRichTextStyleDefinition *style = NULL;
    wxRichTextParagraphStyleDefinition* paraStyle = NULL;

    if (family == wxT("character"))
    {
        style = new wxRichTextCharacterStyleDefinition;
        if (isDefault)
            m_defaultCharacterStyle = styleId;
    }
    else if (family == wxT("paragraph"))
    {
        paraStyle = new wxRichTextParagraphStyleDefinition;
        style = paraStyle;
        if (isDefault)
            m_defaultParagraphStyle = styleId;
    }
#ifdef wxHAVE_RICHTEXT2
    else if (family == wxT("table"))
    {
        style = new wxRichTextBoxStyleDefinition;
        if (isDefault)
            m_defaultTableStyle = styleId;
    }
#endif

    // For all but default styles we set the style name
    if (!name.IsEmpty())
        style->SetName(styleId);

    // We set base style name as well, if one defined
    if (!baseId.IsEmpty())
        style->SetBaseStyle(baseId);

    if (!nextId.IsEmpty() && paraStyle)
        paraStyle->SetNextStyle(nextId);

    wxXmlNode* paragraphProperties = FindChildNode(wxT("w:pPr"), node); // paragraph properties
    wxXmlNode* characterProperties = FindChildNode(wxT("w:rPr"), node); // run properties

    if (characterProperties && family == wxT("paragraph"))
    {
        // Check for whether this is a heading style
        wxXmlNode* fontsNode = FindChildNode(wxT("w:rFonts"), characterProperties);
        if (fontsNode && fontsNode->GetAttribute(wxT("w:asciiTheme"), wxEmptyString).Find(wxT("major")) != wxNOT_FOUND)
            m_headingStyles.Add(name);
    }

    // Now we are ready to scan children for attributes (node properties describing them)
    wxRichTextAttr attr;
    if (family == wxT("paragraph") && isDefault && !GetApplyStyleSheetDefaults())
    {
        // The default paragraph style should take the document defaults, unless we're
        // telling Jutoh to store the defaults separately in the style sheet, as in Jutoh 3.

        attr = m_defaultStyle;

        // Explicit left alignment is required or table cells will take on default centering in HTML.
        // Alternatively, reset CSS table defaults to top alignment, left alignment.
        // But at least doing it explicitly means we are interpreting the Word default NOW.
        // *But* the Word and Jutoh defaults match; it's the HTML ones that don't.
        // So try fixing that first.
        // attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
    }

    if (characterProperties)
    {
#ifdef wxHAVE_RICHTEXT2
        ParseCharacterAttributes(attr, characterProperties, properties);
#else
        ParseCharacterAttributes(attr, characterProperties);
#endif
    }
    
    // May also be included in a table style
    if (paragraphProperties)
    {
        ParseParagraphAttributes(attr, paragraphProperties, NULL, NULL
#ifdef wxHAVE_RICHTEXT2
        , & style->GetProperties() // for correcting indentation inheritance, etc.
#endif
        , name
        );

        if (family != wxT("table"))
        {
            wxXmlNode* borderProperties = FindChildNode(wxT("w:pBdr"), paragraphProperties);
            if (borderProperties)
            {
                ParseTableBorders(attr, borderProperties, true /* parse w:space as padding */);
            }
        }
    }

#ifdef wxHAVE_RICHTEXT2
    if (family == wxT("table"))
    {
        wxXmlNode* tableProperties = FindChildNode(wxT("w:tblPr"), node); // table properties
        wxXmlNode* tableConditionalFormatting = FindChildNode(wxT("w:tblStylePr"), node); // table conditional formatting
        wxXmlNode* rowFormatting = FindChildNode(wxT("w:trPr"), node); // table row formatting
        wxXmlNode* cellFormatting = FindChildNode(wxT("w:tcPr"), node); // table cell formatting

        // Tables have properties that can't fit in a wxRichTextAttr,
        // so use the style's properties to store them.
        if (tableProperties)
            ParseTableAttributes(attr, tableProperties, style->GetProperties());

        if (tableConditionalFormatting)
            // Pass top-level style node, because there may be several components
            ParseTableConditionalFormatting(node, styleId, style->GetProperties());

        if (rowFormatting)
        {
            wxString boxStyleName = style->GetName() + wxT("_RowFormatting");
            wxRichTextBoxStyleDefinition* boxStyle = new wxRichTextBoxStyleDefinition(boxStyleName);
            ParseTableRowFormatting(boxStyle->GetStyle(), rowFormatting, boxStyle->GetProperties());
            m_fastStyleSheet.AddBoxStyle(boxStyle);
        }

        if (cellFormatting)
        {
            wxString boxStyleName = style->GetName() + wxT("_CellFormatting");
            wxRichTextBoxStyleDefinition* boxStyle = new wxRichTextBoxStyleDefinition(boxStyleName);
            ParseTableCellFormatting(boxStyle->GetStyle(), cellFormatting, boxStyle->GetProperties());
            m_fastStyleSheet.AddBoxStyle(boxStyle);
        }
    }
#endif

    if (paragraphProperties && (family != wxT("table")))
    {
        // See if this paragraph style if linked to a list style
        wxString numId;
        wxXmlNode* numProperties = FindChildNode(wxT("w:numPr"), paragraphProperties);
        if (numProperties)
        {
            // Default to 0, in case it's missing
            int level = 0;
            // It's possible that there is a w:numPr element, but a missing numId,
            // so check and if missing, don't try to make it a list.
            wxString levelStr = FindChildAttributeValue(wxT("w:ilvl"), wxT("w:val"), numProperties);
            if (levelStr.IsEmpty())
                levelStr = FindChildAttributeValue(wxT("w:outlineLvl"), wxT("w:val"), paragraphProperties);
            if (!levelStr.IsEmpty())
                level = wxAtoi(levelStr);
            numId = FindChildAttributeValue(wxT("w:numId"), wxT("w:val"), numProperties);

            if (!numId.IsEmpty())
                m_styleNameToListNumId[name] = numId;

            wxRichTextListStyleDefinition* listDef = NULL;

            if (level >= 0 && level < 10)
            {
                if (!numId.IsEmpty())
                {
                    wxDOCXStringToStringHashMap::iterator it = m_numIndirection.find(numId);
                    if (it != m_numIndirection.end())
                    {
                        wxString listDefId = it->second;
                        listDef = m_fastStyleSheet.FindListStyle(listDefId + wxT(" _list"));
                    }
                }
                else
                {
                    // Traverse base styles until we find a list definition
                    wxString baseStyleName = baseId;
                    while (!baseStyleName.IsEmpty())
                    {
                        wxRichTextParagraphStyleDefinition* baseStyleDef = m_fastStyleSheet.FindParagraphStyle(baseStyleName);
                        if (baseStyleDef && baseStyleDef->GetStyle().HasListStyleName())
                        {
                            listDef = m_fastStyleSheet.FindListStyle(baseStyleDef->GetStyle().GetListStyleName());
                            if (listDef)
                                break;
                        }

                        if (baseStyleDef)
                            baseStyleName = baseStyleDef->GetBaseStyle();
                        else
                        {
                            baseStyleName = wxEmptyString;
                            break;
                        }
                    }
                }

                if (listDef)
                {
#if 0
                    int originalLeftIndent = 0;
                    int originalLeftSubIndent = 0;
                    wxUnusedVar(originalLeftSubIndent);

                    if (attr.HasLeftIndent())
                    {
                        originalLeftIndent = attr.GetLeftIndent();
                        originalLeftSubIndent = attr.GetLeftSubIndent();
                    }
#endif

                    wxRichTextAttr listAttr = * (listDef->GetLevelAttributes(level));
                    bool hasNoBulletStyle = !listAttr.HasBulletStyle() || (listAttr.GetBulletStyle() == wxTEXT_ATTR_BULLET_STYLE_NONE);
                    listAttr.SetFlags(listAttr.GetFlags() &
                        ~(wxTEXT_ATTR_BULLET_STYLE|wxTEXT_ATTR_BULLET_NUMBER|wxTEXT_ATTR_BULLET_NAME));
                    attr.Apply(listAttr);
                    attr.SetOutlineLevel(level);

                    if (!hasNoBulletStyle) // ignore lists that aren't proper lists and would cause problems
                    {
                        // This is the id, convert to list style name later.
                        attr.SetListStyleName(listDef->GetName());

                        // Set the left indent to zero because it will interfere with the list indent
                        if (listAttr.HasLeftIndent())
                        {
                            attr.SetLeftIndent(0, 0);
                        }

                        // 2015-11-07: Actually I think we should just override the paragraph style indent, otherwise
                        // we get too much indent.
#if 0
                        if (originalLeftIndent != 0)
                        {
                            int newLeftIndent = originalLeftIndent;
                            int newSubindent = originalLeftSubIndent;
                            if (listAttr.GetLeftSubIndent() != 0)
                                newSubindent = listAttr.GetLeftSubIndent();

                            // Let's make a new list style with the indent added.
                            wxString originalListStyleName = FindStyleNameForStyleId(listDef->GetName());
                            wxString newListStyleName = originalListStyleName + wxT("_") + name;
                            wxRichTextListStyleDefinition* newListDef = m_fastStyleSheet.FindListStyle(newListStyleName);
                            if (!newListDef)
                            {
                                newListDef = new wxRichTextListStyleDefinition(*listDef);
                                newListDef->SetName(newListStyleName);
                                m_fastStyleSheet.AddListStyle(newListDef);
                            }
                            wxRichTextAttr* levelAttr = newListDef->GetLevelAttributes(level);
                            if (levelAttr)
                                //levelAttr->SetLeftIndent(levelAttr->GetLeftIndent() + originalLeftIndent, levelAttr->GetLeftSubIndent());
                                levelAttr->SetLeftIndent(newLeftIndent, newSubindent);
                            attr.SetListStyleName(newListStyleName);
                        }
#endif
                    }
                }
            }
        }
    }

    style->SetStyle(attr);
#ifdef wxHAVE_RICHTEXT2
    if (properties.GetCount() > 0)
        style->GetProperties().MergeProperties(properties);
#endif

    result = style;
    return result;
}

bool wxRichTextDOCXHandler::ParseCharacterAttributes(wxRichTextAttr& attr, const wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
    )
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();

        if (name == wxT("w:bCs"))
        {
#if 0
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("0") || value == wxT("false"))
                attr.SetFontWeight(wxFONTWEIGHT_NORMAL);
            else
                attr.SetFontWeight(wxFONTWEIGHT_BOLD);
#endif
        }
        else if (name == wxT("w:b"))
        {
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("0") || value == wxT("false"))
                attr.SetFontWeight(wxFONTWEIGHT_NORMAL);
            else
                attr.SetFontWeight(wxFONTWEIGHT_BOLD);
        }
        else if (name == wxT("w:iCs"))
        {
#if 0
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("0") || value == wxT("false"))
                attr.SetFontStyle(wxFONTSTYLE_NORMAL);
            else
                attr.SetFontStyle(wxFONTSTYLE_ITALIC);
#endif
        }
        else if (name == wxT("w:i")) // TODO: what's 'not italic'?
        {
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("0") || value == wxT("false"))
                attr.SetFontStyle(wxFONTSTYLE_NORMAL);
            else
                attr.SetFontStyle(wxFONTSTYLE_ITALIC);
        }
        else if (name == wxT("w:u"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            bool hasColor = child->HasAttribute(wxT("w:color"));
            bool hasThemeColor = child->HasAttribute(wxT("w:themeColor"));
            bool hasThemeTint = child->HasAttribute(wxT("w:themeTint"));
            bool hasThemeShade = child->HasAttribute(wxT("w:themeShade"));

            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);

            if ((!hasValue || value == wxT("none")) && (hasColor || hasThemeColor || hasThemeTint || hasThemeShade))
            {
                // Do nothing if we're just setting the underline appearance
            }
            else if (value == wxT("single") || value.IsEmpty())
                attr.SetFontUnderlined(true);
            else
                attr.SetFontUnderlined(false);
        }
        else if (name == wxT("w:strike"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
            }
        }
        else if (name == wxT("w:dstrike"))
        {
            // Don't have two contradictory styles.
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                // Actually, we can't handle double strikethrough, so for now, make it strikethrough.
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
            }
#if 0
            if ((attr.GetTextEffects()&wxTEXT_ATTR_EFFECT_STRIKETHROUGH) == 0)
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH);
            }
#endif
        }
        else if (name == wxT("w:caps"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_CAPITALS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_CAPITALS);
            }
            else
            {
                // No Capitals
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_CAPITALS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_CAPITALS);
            }
        }
        else if (name == wxT("w:smallCaps"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            }
        }
        else if (name == wxT("w:emboss"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_EMBOSS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_EMBOSS);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_EMBOSS);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_EMBOSS);
            }
        }
        else if (name == wxT("w:imprint"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_ENGRAVE);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_ENGRAVE);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_ENGRAVE);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_ENGRAVE);
            }
        }
        else if (name == wxT("w:shadow"))
        {
            bool hasValue = child->HasAttribute(wxT("w:val"));
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!hasValue || (value != wxT("0") && value != wxT("none") && value != wxT("false")))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SHADOW);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SHADOW);
            }
            else
            {
                attr.SetTextEffects(attr.GetTextEffects() & ~wxTEXT_ATTR_EFFECT_SHADOW);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SHADOW);
            }
        }
        else if (name == wxT("w:vertAlign"))
        {
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("superscript"))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
            }
            else if (value == wxT("subscript"))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
            }
        }
        else if (name == wxT("w:sz"))
        {
            int value = wxAtoi(child->GetAttribute(wxT("w:val"), wxEmptyString));
            attr.SetFontSize(value/2);
        }
        else if (name == wxT("w:color"))
        {
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value != wxT("auto"))
            {
                wxColour colour(wxString(wxT("#")) + value);
                attr.SetTextColour(colour);
            }
            else
            {
                attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_TEXT_COLOUR);
            }
        }
        else if (name == wxT("w:shd"))
        {
            wxColour colour = GetShadeColour(child);
            if (colour.IsOk())
                attr.SetBackgroundColour(colour);
        }
        else if (name == wxT("w:rFonts"))
        {
            size_t i;
            for (i = 0; i < m_fontLocalesToImport.GetCount(); i++)
            {
                wxString value = child->GetAttribute(m_fontLocalesToImport[i], wxEmptyString);
                if (!value.IsEmpty())
                {
                    attr.SetFontFaceName(value);
                    break;
                }
            }
        }
        else if (name == wxT("w:effect"))
        {
            // E.g. <w:effect w:val="antsRed"/>
        }
        else if (name == wxT("w:webHidden"))
        {
        }
        else if (name == wxT("w:lang"))
        {
        }
        else if (name == wxT("w:noProof"))
        {
        }
        else if (name == wxT("w:szCs"))
        {
        }
        else if (name == wxT("w:kern"))
        {
        }
        else if (name == wxT("w:position"))
        {
        }
        else if (name == wxT("w:spacing"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            wxTextAttrDimension dim = GetDimension(value);
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM && dim.GetValue() != 0)
            {
                wxString cssValue = wxToCLocale(wxString::Format(wxT("%.2fmm"), float(dim.GetValue() / 10.0)));
                properties.SetProperty(wxT("Letter spacing"), cssValue);
            }
#endif
        }
        else if (name == wxT("w:highlight"))
        {
        }
        else if (name == wxT("w:w"))
        {
            // Expanded/compressed text
        }
        else if (name == wxT("w:em"))
        {
            // ???
        }
        else if (name == wxT("w:rStyle"))
        {
            // Dealt with elsewhere
        }
        else if (name == wxT("w:bdr"))
        {
        }
        else if (name == wxT("w:rtl"))
        {
            // Right-to-left
        }
        else if (name == wxT("w:vanish"))
        {
            // The current run of content should be hidden
        }
        else if (name == wxT("w:specVanish"))
        {
            // ???
        }
        else if (name == wxT("w14:textOutline"))
        {
            // w14 probably a specific Office version.
        }
        else if (name == wxT("w:outline"))
        {
        }
        else if (name == wxT("w:snapToGrid"))
        {
        }
        else if (name == wxT("w:rPrChange"))
        {
        }
        else if (name.Find(wxT("w14:")) == 0)
        {
            // E.g. w14:textOutline, w14:schemeClr, w14:solidFill, w14:shadow etc.
        }
        else
        {
            if (m_unrecognisedAttributes.Index(name) == wxNOT_FOUND)
            {
                m_unrecognisedAttributes.Add(name);
                Log(wxString::Format(wxT("Unrecognised character attribute %s."), name.c_str()));
            }
        }

        child = child->GetNext();
    }
    return true;
}

bool wxRichTextDOCXHandler::ParseParagraphAttributes(wxRichTextAttr& attr, const wxXmlNode* node,
        wxRichTextCompositeObject* parent, wxRichTextParagraph* paragraph
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties* properties
#endif
        , const wxString& styleName
        )
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();
        
        if (name == wxT("w:spacing"))
        {
            if (child->HasAttribute(wxT("w:beforeChars")))
            {
                int value = m_scaler->ConvertFromDOCX(child->GetAttribute(wxT("w:before"), wxEmptyString), wxT("ch"));
                attr.SetParagraphSpacingBefore(value);
            }
            else if (child->HasAttribute(wxT("w:before")))
            {
                int value = m_scaler->ConvertFromDOCX(child->GetAttribute(wxT("w:before"), wxEmptyString), wxT("dxa"));
                attr.SetParagraphSpacingBefore(value);
            }

            if (child->HasAttribute(wxT("w:afterChars")))
            {
                int value = m_scaler->ConvertFromDOCX(child->GetAttribute(wxT("w:after"), wxEmptyString), wxT("ch"));
                attr.SetParagraphSpacingAfter(value);
            }
            else if (child->HasAttribute(wxT("w:after")))
            {
                int value = m_scaler->ConvertFromDOCX(child->GetAttribute(wxT("w:after"), wxEmptyString), wxT("dxa"));
                attr.SetParagraphSpacingAfter(value);
            }
            
            if (child->HasAttribute(wxT("w:line")))
            {
                // value = auto, exact, atLeast. Not yet used.
                //wxString lineRule = wxT("auto");
                //if (child->HasAttribute(wxT("w:lineRule")))
                //    lineRule = child->GetAttribute(wxT("w:lineRule"), wxEmptyString);

                int lineSpacing = wxAtoi(child->GetAttribute(wxT("w:line"), wxEmptyString));
                // 480 is double spacing, 360 is half spacing. So single spacing must be 240.
                // Convert 240 -> 10, 360 -> 15, 480 -> 20
                int relativeSpacing = lineSpacing/24;
                if (relativeSpacing > 0)
                {
                    // Don't set less than 100% line spacing
                    if (relativeSpacing < 10)
                        relativeSpacing = 10;
                    attr.SetLineSpacing(relativeSpacing);
                }
            }
        }
        else if (name == wxT("w:ind"))
        {
            // Are start/left, end/right interchangeable? Need to be combined?
            // See: http://msdn.microsoft.com/en-gb/library/documentformat.openxml.wordprocessing.indentation.aspx
            // According to this page, they are synonymous:
            // http://officeopenxml.com/WPindentation.php
            // TODO: leftChars, rightChars etc.
            if (child->HasAttribute(wxT("w:end")) || child->HasAttribute(wxT("w:right"))
                || child->HasAttribute(wxT("w:endChars")) || child->HasAttribute(wxT("w:rightChars")))
            {
                int value = 0;
                if (child->HasAttribute(wxT("w:endChars")))
                {
                    value = wxAtoi(child->GetAttribute(wxT("w:endChars"), wxEmptyString));
                    value = m_scaler->ConvertFromDOCX(value, wxT("ch"));
                }
                else if (child->HasAttribute(wxT("w:rightChars")))
                {
                    value = wxAtoi(child->GetAttribute(wxT("w:rightChars"), wxEmptyString));
                    value = m_scaler->ConvertFromDOCX(value, wxT("ch"));
                }
                else if (child->HasAttribute(wxT("w:end")))
                {
                    value = wxAtoi(child->GetAttribute(wxT("w:end"), wxEmptyString));
                    value = m_scaler->ConvertFromDOCX(value, wxT("dxa"));
                }
                else
                {
                    value = wxAtoi(child->GetAttribute(wxT("w:right"), wxEmptyString));
                    value = m_scaler->ConvertFromDOCX(value, wxT("dxa"));
                }
                if (value < 0)
                    value = 0;

                attr.SetRightIndent(value);
            }
            if (child->HasAttribute(wxT("w:start")) || child->HasAttribute(wxT("w:left")) || child->HasAttribute(wxT("w:firstLine")) ||
                child->HasAttribute(wxT("w:startChars")) || child->HasAttribute(wxT("w:leftChars")) || child->HasAttribute(wxT("w:firstLineChars")))
            {
                int leftIndent = 0;
                if (child->HasAttribute(wxT("w:startChars")))
                {
                    leftIndent = wxAtoi(child->GetAttribute(wxT("w:startChars"), wxEmptyString));
                    leftIndent = m_scaler->ConvertFromDOCX(leftIndent, wxT("ch"));
                }
                else if (child->HasAttribute(wxT("w:leftChars")))
                {
                    leftIndent = wxAtoi(child->GetAttribute(wxT("w:leftChars"), wxEmptyString));
                    leftIndent = m_scaler->ConvertFromDOCX(leftIndent, wxT("ch"));
                }
                else if (child->HasAttribute(wxT("w:start")))
                {
                    leftIndent = wxAtoi(child->GetAttribute(wxT("w:start"), wxEmptyString));
                    leftIndent = m_scaler->ConvertFromDOCX(leftIndent, wxT("dxa"));
                }
                else if (child->HasAttribute(wxT("w:left")))
                {
                    leftIndent = wxAtoi(child->GetAttribute(wxT("w:left"), wxEmptyString));
                    leftIndent = m_scaler->ConvertFromDOCX(leftIndent, wxT("dxa"));
                }

                // Can't support negative indent in wxRTC; just makes the text disappear off the page.
                if (leftIndent < 0)
                    leftIndent = 0;

                int hangingIndent = 0;
                bool hasHangingIndent = false;
                if (child->HasAttribute(wxT("w:hangingChars")))
                {
                    hangingIndent = wxAtoi(child->GetAttribute(wxT("w:hangingChars"), wxEmptyString));
                    hangingIndent = m_scaler->ConvertFromDOCX(hangingIndent, wxT("ch"));
                    hasHangingIndent = true;
                }
                else if (child->HasAttribute(wxT("w:hanging")))
                {
                    hangingIndent = wxAtoi(child->GetAttribute(wxT("w:hanging"), wxEmptyString));
                    hangingIndent = m_scaler->ConvertFromDOCX(hangingIndent, wxT("dxa"));
                    hasHangingIndent = true;
                }

                int firstLineIndent = 0;
                bool hasFirstLineIndent = false;
                if (child->HasAttribute(wxT("w:firstLineChars")))
                {
                    firstLineIndent = wxAtoi(child->GetAttribute(wxT("w:firstLineChars"), wxEmptyString));
                    firstLineIndent = m_scaler->ConvertFromDOCX(firstLineIndent, wxT("ch"));
                    hasFirstLineIndent = true;
                }
                else if (child->HasAttribute(wxT("w:firstLine")))
                {
                    firstLineIndent = wxAtoi(child->GetAttribute(wxT("w:firstLine"), wxEmptyString));
                    firstLineIndent = m_scaler->ConvertFromDOCX(firstLineIndent, wxT("dxa"));
                    hasFirstLineIndent = true;
                }

#ifdef wxHAVE_RICHTEXT2
                if (properties)
                {
                    // May need to do the calculation again in post-processing if these are
                    // specified separately
                    if (child->HasAttribute(wxT("w:start")) || child->HasAttribute(wxT("w:left")) ||
                        child->HasAttribute(wxT("w:startChars")) || child->HasAttribute(wxT("w:leftChars")))
                    {
                        properties->SetProperty(wxT("LeftIndent"), (long) leftIndent);
                    }
                    if (hasFirstLineIndent)
                        properties->SetProperty(wxT("FirstLineIndent"), (long) firstLineIndent);
                    if (hangingIndent)
                        properties->SetProperty(wxT("HangingIndent"), (long) hangingIndent);
                }
#endif

                // In wxRTC, the subindent specifies an additional indent for subsequent lines
                // after the first line.
                // So:

                // |    abcdef
                // |ghijk
                // We have indent = 100, subindent = -100
                
                // |abcdef
                // |    ghijk
                // We have indent = 0, subindent = 100

                // For a list, the bullet starts at the left indent,
                // and the actual item content starts at the left + subindent.

                if (hasFirstLineIndent)
                {
                    attr.SetLeftIndent(leftIndent + firstLineIndent, - firstLineIndent);
                }
                else if (hasHangingIndent)
                {
                    // Hanging indent specifies the amount to remove from indent, for the first line.
                    // BUT, if we actually have no bullet, we should not remove the hanging indent from
                    // the first line. Fix when parsing numbering.
                    attr.SetLeftIndent(leftIndent - hangingIndent, hangingIndent);
                }
                else
                {
                    attr.SetLeftIndent(leftIndent, 0);
                }
            }
        }
        else if (name == wxT("w:tabs"))
        {
            wxArrayInt tabs;
            wxXmlNode* t = child->GetChildren();
            while (t)
            {
                if (t->GetName() == wxT("w:tab"))
                {
                    int pos = wxAtoi(t->GetAttribute(wxT("w:pos"), wxEmptyString));
                    pos = m_scaler->DXAToTenthsMM(pos);
                    tabs.Add(pos);
                }

                t = t->GetNext();
            }
            attr.SetTabs(tabs);
        }
        else if (name == wxT("w:jc")) // justification
        {
           wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
           if (value == wxT("both"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);
           else if (value == wxT("left"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
           else if (value == wxT("right"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
           else if (value == wxT("center"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_CENTER);
        }
        else if (name == wxT("w:numPr")) // list
        {
        }
        else if (name == wxT("w:pageBreakBefore"))
        {
            if (child->GetAttribute(wxT("w:val"), wxT("1")) == wxT("1"))
                attr.SetPageBreak(true);
        }
        else if (name == wxT("w:widowControl"))
        {
            if (child->GetAttribute(wxT("w:val"), wxT("1")) == wxT("1"))
            {
            }
        }
        else if (name == wxT("w:suppressAutoHyphens"))
        {
#ifdef wxHAVE_RICHTEXT2
            if (child->GetAttribute(wxT("w:val"), wxT("1")) == wxT("1"))
            {
                attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION);
                attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION);
            }
#endif
        }
        else if (name == wxT("w:keepNext"))
        {
#ifdef wxHAVE_RICHTEXT2
            if (child->GetAttribute(wxT("w:val"), wxT("1")) == wxT("1"))
                attr.SetFlags(attr.GetFlags()|wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER);
#endif
        }
        else if (name == wxT("w:outlineLvl"))
        {
            int level = wxAtoi(child->GetAttribute(wxT("w:val"), wxT("wxEmptyString")));
            // If level == 9, means 'no outline'.
            if (level < 9)
                attr.SetOutlineLevel(level);
        }
        else if (name == wxT("w:rPr"))
        {
            // Dealt with elsewhere
            // OR ARE THEY??
        }
        else if (name == wxT("w:pStyle"))
        {
            // Dealt with elsewhere
        }
        else if (name == wxT("w:sectPr"))
        {
            m_pendingParagraphBreak = true;

#ifdef wxHAVE_RICHTEXT2
            ProcessSectionProperties(child, parent, paragraph);
#endif
        }
        else if (name == wxT("w:suppressLineNumbers"))
        {
        }
        else if (name == wxT("w:keepLines"))
        {
        }
        else if (name == wxT("w:pBdr"))
        {
        }
        else if (name == wxT("w:contextualSpacing"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString val = child->GetAttribute(wxT("w:val"), wxEmptyString);
            bool contextualSpacing = true;
            if (val == wxT("0")) // cancelling from further up the hierarchy
                contextualSpacing = false;

            if (properties)
            {
                // Mark for later processing
                properties->SetProperty(wxT("ContextualSpacing"), false);
            }
#endif
#if 0
            // No longer need to warn, since we fix it on import.
            {
                wxString s;
                if (!styleName.IsEmpty())
                    s << wxT(" '") << styleName << wxT("'");
                Log(wxString::Format(wxT("Sorry, 'Do not add spacing to paragraphs of the same style' is not supported in style%s. If you notice extra spacing, please create additional styles without spacing in either Jutoh or Word and apply where necessary."), s.c_str()));
            }
#endif
        }
        else if (name == wxT("w:link"))
        {
            // TODO: use the specified character style (in w:val) and apply it
            // to this style. But character styles may not yet have been processed,
            // so could create a mapping of paragraphs and to-be-linked character styles.
        }
        else if (name == wxT("w:kinsoku"))
        {
        }
        else if (name == wxT("w:overflowPunct"))
        {
        }
        else if (name == wxT("w:textAlignment"))
        {
        }
        else if (name == wxT("w:autoSpaceDE") || name == wxT("w:autoSpaceDN"))
        {
        }
        else if (name == wxT("w:adjustRightInd"))
        {
        }
        else if (name == wxT("w:shd"))
        {
            wxColour colour = GetShadeColour(child);
            if (colour.IsOk())
                attr.SetBackgroundColour(colour);
        }
        else if (name == wxT("w:divId"))
        {
            // Look this one up
        }
        else if (name == wxT("w:bidi"))
        {
            // Bidirectional support
        }
        else if (name == wxT("w:cnfStyle"))
        {
            // Tells the consumer of a document which parts were formatted by direct formatting
            // on a cell, and which by conditional formatting from the style.
            // So we can ignore it.
        }
        else if (name == wxT("w:snapToGrid"))
        {
            // In a paragraph in a table cell. What does it do?
        }
        else if (name == wxT("w:framePr"))
        {
            // E.g. in an envelope style:
            // <w:pPr>
	        //   <w:framePr w:w="7920" w:h="1980" w:hRule="exact" w:hSpace="180" w:wrap="auto" w:hAnchor="page" w:xAlign="center" w:yAlign="bottom"/>
	        // </w:pPr>
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxString dropCap = child->GetAttribute(wxT("w:dropCap"), wxEmptyString);
            wxString dropCapLines = child->GetAttribute(wxT("w:lines"), wxEmptyString);
            if (dropCap == wxT("drop"))
            {
                wxRichTextAdvancedAttr advancedAttr;
                advancedAttr.SetDropCapsEnabled(true);
                advancedAttr.m_dropCapsCharCount = 1;
                advancedAttr.m_dropCapsWordCount = 0;
                if (dropCapLines.IsEmpty())
                    advancedAttr.m_dropCapsLineCount = 2;
                else
                    advancedAttr.m_dropCapsLineCount = wxAtoi(dropCapLines);

                if (child->HasAttribute(wxT("w:hSpace")))
                    advancedAttr.m_dropCapsSpaceToText = wxString::Format(wxT("%.2fcm"), m_scaler->ConvertFromDOCX(child->GetAttribute(wxT("w:hSpace"), wxEmptyString), wxT("dxa")) / 100.0);

                if (properties)
                    advancedAttr.CopyTo(* properties);
            }
#endif
        }
        else if (name == wxT("w:pPrChange"))
        {
            // Edits to e.g. paragraph properties.
            // <w:pPrChange w:id="70" w:author="Some Person" w:date="2014-01-01T15:41:00Z">
		    //   <w:pPr>
            wxXmlNode* node2 = FindChildNode(wxT("w:pPr"), child);
            if (node2)
                ParseParagraphAttributes(attr, node2);
        }
        else if (name == wxT("w:suppressOverlap"))
        {
        }
        else if (name == wxT("w:textboxTightWrap"))
        {
        }
        else if (name == wxT("w:mirrorIndents"))
        {
        }
        else if (name == wxT("w:specVanish"))
        {
            // Hide paragraph mark
        }
        else
        {
            if (m_unrecognisedAttributes.Index(name) == wxNOT_FOUND)
            {
                m_unrecognisedAttributes.Add(name);
                Log(wxString::Format(wxT("Unrecognised paragraph attribute %s."), name.c_str()));
            }
        }

        child = child->GetNext();
    }
    return true;
}

wxVariant wxRichTextDOCXHandler::ParseNodeGraphicStyle(
        const wxXmlNode* node)
{
    // Get eventual style name (empty for default styles)
    const wxString name(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:name"), wxEmptyString))));
    // Get eventual base style name (empty if this style has no base style)
    const wxString base_name(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:parent-style-name"), wxEmptyString))));

    // We are so far not interested in other style properties,
    // rather we are interested in children's ones, as they carry
    // the style attributes definitions. So we set new clean
    // attributes definition and collect all supported attributes from
    // properties of the children into it. However if style definition
    // does not have children, we are not interested in it.
    // JACS: NO, some styles are empty.
    node = node->GetChildren();
    
    // return wxNullVariant;

    // We can construct proper kind of style object already,
    // as we know its kind from the style family
    wxDOCXGraphicsStyle* style;
    style = new wxDOCXGraphicsStyle;

    // For all but default styles we set the style name
    if (!name.IsEmpty())
    {
        style->SetName(name);
    }
    // We set base style name as well, if one defined
    if (!base_name.IsEmpty())
    {
        style->SetBaseName(base_name);
    }

    // Scan through all the children for style:graphic-properties node
    while (node)
    {
        // If one found, parse all available attribute aspects from it's properties
        if (node->GetName() == wxT("style:graphic-properties"))
        {

            // -------------- HORIZONTAL POSITION (alignment) --------------
            wxString horizontal_pos = node->GetAttribute(wxT("style:horizontal-pos"), wxEmptyString);

            if (horizontal_pos == wxT("left"))
            {
                style->SetHorizontalPosition(
                        wxDOCXGraphicsStyle::wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_LEFT);
            } else if (horizontal_pos == wxT("center"))
            {
                style->SetHorizontalPosition(
                        wxDOCXGraphicsStyle::wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_CENTRE);
            } else if (horizontal_pos == wxT("right"))
            {
                style->SetHorizontalPosition(
                        wxDOCXGraphicsStyle::wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_RIGHT);
            } else if (horizontal_pos == wxT("from-left"))
            {
                style->SetHorizontalPosition(
                        wxDOCXGraphicsStyle::wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_FROM_LEFT);
            } else if (horizontal_pos == wxT("from-right"))
            {
                style->SetHorizontalPosition(
                        wxDOCXGraphicsStyle::wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_FROM_RIGHT);
            }

            // -------------- MARGINS --------------
            if (node->HasAttribute(wxT("fo:margin-bottom")))
            {
                style->SetBottomMargin((int) GetDOCXCm(node->GetAttribute(wxT("fo:margin-bottom"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-left")))
            {
                style->SetLeftMargin((int) GetDOCXCm(node->GetAttribute(wxT("fo:margin-left"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-right")))
            {
                style->SetRightMargin((int) GetDOCXCm(node->GetAttribute(wxT("fo:margin-right"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-top")))
            {
                style->SetTopMargin((int) GetDOCXCm(node->GetAttribute(wxT("fo:margin-top"), wxEmptyString)) * 100);
            }
        }
        node = node->GetNext();
    }

    // We have to build proper return value from the style
    wxVariant result = style;
    return result;
}

#ifdef wxHAVE_RICHTEXT2
// Parse section styles and assign a master page style to the appropriate paragraph.
// In DOCX, section styles are defined for previous sections, whereas in ODT/Jutoh, we
// associate a page style with the first paragraph of the section.
bool wxRichTextDOCXHandler::ProcessSectionProperties(wxXmlNode* node, wxRichTextCompositeObject* parent, wxRichTextParagraph* paragraph)
{
    wxString masterPageStyle;
    if (ParseSectionProperties(node, masterPageStyle))
    {
        wxRichTextParagraph* firstPara = NULL;

        // Need to mark the paragraph the section was found, and then choose the next break after that to put the next
        // master page style.
        if (parent && GetBuffer(parent))
        {
            wxRichTextObjectList::compatibility_iterator node = GetBuffer(parent)->GetChildren().GetLast();
            // Going backwards, find the first paragraph that had DOCX section properties. It means
            // that the next object should be the one we associate the master page style with.
            while (node)
            {
                wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
                if (para && para->GetProperties().HasProperty(wxT("SectionProperties")))
                {
                    if (node->GetNext())
                        firstPara = wxDynamicCast(node->GetNext()->GetData(), wxRichTextParagraph);
                    break;
                }
                node = node->GetPrevious();
            }
            // Check if necessary
#if 0
            if (firstPara && !m_pageBreaks.Find(firstPara))
                m_pageBreaks.Append(firstPara);
#endif

            if (!firstPara && GetBuffer(parent)->GetChildren().GetFirst())
                firstPara = wxDynamicCast(GetBuffer(parent)->GetChildren().GetFirst()->GetData(), wxRichTextParagraph);

            if (firstPara && !firstPara->GetProperties().HasProperty(wxT("MasterPageStyle")))
            {
                firstPara->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyle);
            }

            // Note that this paragraph contains the last-known section properties
            if (paragraph)
                paragraph->GetProperties().SetProperty(wxT("SectionProperties"), true);
        }
    }
    return true;
}

// Parse w:sectPr and add the master page and page layout styles
// See http://www.ecma-international.org/activities/Office%20Open%20XML%20Formats/Draft%20ECMA-376%203rd%20edition,%20March%202011/Office%20Open%20XML%20Part%201%20-%20Fundamentals%20And%20Markup%20Language%20Reference.pdf
// See http://rep.oio.dk/Microsoft.com/officeschemas/wordprocessingml_article.htm
bool wxRichTextDOCXHandler::ParseSectionProperties(wxXmlNode* node, wxString& masterPageStyle)
{
    wxRichTextMasterPageStyle masterStyle;
    wxRichTextPageLayoutStyle layoutStyle;

    wxXmlNode* sizeNode = FindChildNode(wxT("w:pgSz"), node);
    if (sizeNode)
    {
        layoutStyle.m_pageSize.GetTextBoxAttr().GetWidth() = GetDimension(sizeNode, wxT("w:w"));
        layoutStyle.m_pageSize.GetTextBoxAttr().GetHeight() = GetDimension(sizeNode, wxT("w:h"));
    }
    wxXmlNode* marginsNode = FindChildNode(wxT("w:pgMar"), node);
    if (marginsNode)
    {
        layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetTop() = GetDimension(marginsNode, wxT("w:top"));
        layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetBottom() = GetDimension(marginsNode, wxT("w:bottom"));
        layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetLeft() = GetDimension(marginsNode, wxT("w:left"));
        layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetRight() = GetDimension(marginsNode, wxT("w:right"));

        layoutStyle.m_headerStyle.m_attr.GetTextBoxAttr().GetHeight() = GetDimension(marginsNode, wxT("w:header"));
        layoutStyle.m_footerStyle.m_attr.GetTextBoxAttr().GetHeight() = GetDimension(marginsNode, wxT("w:footer"));

        // What to do with this? Add to layout class, or add to a margin? Add to left margin
        // (see Office Open XML Part I - Fundamentals and Markup Language Reference.pdf)
        wxTextAttrDimension gutterWidth = GetDimension(marginsNode, wxT("w:gutter"));
        if (gutterWidth.IsValid())
        {
            layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetLeft().SetValue(
                layoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetLeft().GetValue() + gutterWidth.GetValue(),
                wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
    }

    wxSize paperSize = wxSize(layoutStyle.m_pageSize.GetTextBoxAttr().GetWidth().GetValue(), layoutStyle.m_pageSize.GetTextBoxAttr().GetHeight().GetValue());
    wxPrintPaperType* paperType = wxThePrintPaperDatabase->FindPaperType(paperSize);
    if (paperType && paperType->GetId() != wxPAPER_NONE)
    {
        layoutStyle.m_paperSize = paperType->GetId();
        layoutStyle.m_pageSize.GetTextBoxAttr().GetWidth().Reset();
        layoutStyle.m_pageSize.GetTextBoxAttr().GetHeight().Reset();
    }

    wxXmlNode* pgNumNode = FindChildNode(wxT("w:pgNumType"), node);
    if (pgNumNode)
    {
        wxString numberFormat = pgNumNode->GetAttribute(wxT("w:fmt"), wxEmptyString);
        layoutStyle.m_numberingStyle = ParseNumberFormat(numberFormat);

        // Should we later transfer this to the page itself?
        if (pgNumNode->HasAttribute(wxT("w:start")))
        {
            layoutStyle.m_startNumber = wxAtoi(pgNumNode->GetAttribute(wxT("w:start"), wxEmptyString));
            layoutStyle.m_specifyStartNumber = true;
        }
    }

    wxXmlNode* footnotePropertiesNode = FindChildNode(wxT("w:footnotePr"), node);
    if (footnotePropertiesNode)
    {
        wxXmlNode* numFmtNode = FindChildNode(wxT("w:numFmt"), footnotePropertiesNode);
        if (numFmtNode)
        {
            wxString numberFormat = numFmtNode->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!numberFormat.IsEmpty())
            {
                layoutStyle.SetFootnoteNumberingStyle(ParseNumberFormat(numberFormat));

                // Also set global footnote style since Jutoh doesn't have a concept
                // of per-page-style footnote numbering styles.
                if (layoutStyle.GetFootnoteNumberingStyle() != 0)
                    GetExtraStyles().GetFootnotesInfo().SetFootnotesNumberingStyle(layoutStyle.GetFootnoteNumberingStyle());
            }
        }
    }

    wxXmlNode* endnotePropertiesNode = FindChildNode(wxT("w:endnotePr"), node);
    if (endnotePropertiesNode)
    {
        wxXmlNode* numFmtNode = FindChildNode(wxT("w:numFmt"), endnotePropertiesNode);
        if (numFmtNode)
        {
            wxString numberFormat = numFmtNode->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!numberFormat.IsEmpty())
            {
                layoutStyle.SetEndnoteNumberingStyle(ParseNumberFormat(numberFormat));

                // Also set global endnote style since Jutoh doesn't have a concept
                // of per-page-style endnote numbering styles.
                if (layoutStyle.GetEndnoteNumberingStyle() != 0)
                    GetExtraStyles().GetFootnotesInfo().SetEndnotesNumberingStyle(layoutStyle.GetEndnoteNumberingStyle());
            }
        }
    }

    wxXmlNode* titlePage = FindChildNode(wxT("w:titlePg"), node);
    if (titlePage)
    {
        layoutStyle.m_headerStyle.m_sameFirst = false;
        layoutStyle.m_footerStyle.m_sameFirst = false;
    }

    // Find all the headers and footers
    wxXmlNode* n = node->GetChildren();
    while (n)
    {
        if (n->GetName() == wxT("w:headerReference") || n->GetName() == wxT("w:footerReference"))
        {
            wxString id = n->GetAttribute(wxT("r:id"), wxEmptyString);
            wxString type = n->GetAttribute(wxT("w:type"), wxEmptyString);
            bool isHeader = n->GetName() == wxT("w:headerReference");
            wxString filename;
            if (!id.IsEmpty())
            {
                wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + id);
                if (it != m_relationIdToTarget.end())
                {
                    filename = it->second;
                }
            }
            if (!filename.IsEmpty())
            {
                int idx = m_imageNames.Index(filename);
                if (idx != wxNOT_FOUND)
                {
                    wxString tempFilename = m_imageFilenames[idx];
                    if (wxFileExists(tempFilename))
                    {
                        wxXmlDocument doc;
                        if (doc.Load(tempFilename))
                        {
                            wxXmlNode* headerNode = doc.GetRoot();
                            if (headerNode)
                            {
                                wxRichTextBuffer* buffer = NULL;
                                if (isHeader && type == wxT("default"))
                                    buffer = & masterStyle.m_header;
                                else if (isHeader && type == wxT("even"))
                                    buffer = & masterStyle.m_headerLeftPage;
                                else if (isHeader && type == wxT("first"))
                                    buffer = & masterStyle.m_headerFirstPage;
                                if (!isHeader && type == wxT("default"))
                                    buffer = & masterStyle.m_footer;
                                else if (!isHeader && type == wxT("even"))
                                    buffer = & masterStyle.m_footerLeftPage;
                                else if (!isHeader && type == wxT("first"))
                                    buffer = & masterStyle.m_footerFirstPage;

                                if (buffer)
                                {
                                    wxString oldXMLFilename = m_currentXMLFilename;
                                    m_currentXMLFilename = filename;

                                    buffer->SetStyleSheet(m_fastStyleSheet.GetStyleSheet());
                                    wxRichTextCompositeObject* p = buffer;
                                    WriteDOCXChildren(headerNode, & p, 2);
                                    buffer->SetStyleSheet(NULL);

                                    m_currentXMLFilename = oldXMLFilename;
                                }
                            }
                        }
                    }
                }
            }
        }

        n = n->GetNext();
    }

    if (masterStyle.m_header.GetChildCount() > 0 || masterStyle.m_headerLeftPage.GetChildCount() > 0 || masterStyle.m_headerFirstPage.GetChildCount() > 0)
        layoutStyle.m_headerStyle.m_enabled = true;

    if (masterStyle.m_footer.GetChildCount() > 0 || masterStyle.m_footerLeftPage.GetChildCount() > 0 || masterStyle.m_footerFirstPage.GetChildCount() > 0)
        layoutStyle.m_footerStyle.m_enabled = true;

    // Take this value from settings.xml
    if (GetDocumentProperties().m_mirrorMargins)
        layoutStyle.SetLayoutMode(wxRichTextPageLayoutStyle::LayoutMode_Mirrored);

    wxString layoutName = GetExtraStyles().AllocatePageLayoutStyleName();
    layoutStyle.m_name = layoutName;
    GetExtraStyles().AddPageLayoutStyle(layoutStyle);

    wxString masterStyleName = GetExtraStyles().AllocateMasterPageStyleName();
    masterStyle.m_name = masterStyleName;
    masterStyle.m_pageLayoutName = layoutName;
    GetExtraStyles().AddMasterPageStyle(masterStyle);

    // Return the master page style name
    masterPageStyle = masterStyleName;

    return true;
}

int wxRichTextDOCXHandler::ParseNumberFormat(const wxString numberFormat)
{
    int numStyle = 0;
    if (numberFormat == wxT("decimal"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
    else if (numberFormat == wxT("bullet"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_SYMBOL;
    else if (numberFormat == wxT("lowerRoman"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER;
    else if (numberFormat == wxT("upperRoman"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER;
    else if (numberFormat == wxT("lowerLetter"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER;
    else if (numberFormat == wxT("upperLetter"))
        numStyle = wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER;

    return numStyle;
}

// See http://officeopenxml.com/WPtableBorders.php
// We don't want to parse w:space for cells, since the padding is already taken care of via
// cell 'margins'. So specify parseBorderSpace only if required (i.e for paragraph padding).
bool wxRichTextDOCXHandler::ParseTableBorderAttributes(wxTextAttrBorder& border, wxTextAttrDimension& padding,
    const wxXmlNode* node, bool parseBorderSpace)
{
    // Width specified in eights of a point. The name '8pt' is our own convention.
    border.GetWidth() = GetDimension(node, wxT("w:sz"), wxT("8pt"));
    if (!border.IsValid())
        return false;

    if (parseBorderSpace && node->HasAttribute(wxT("w:space")))
        padding = GetDimension(node, wxT("w:space"), wxT("pt"));
    wxString styleStr = node->GetAttribute(wxT("w:val"), wxEmptyString);
    wxString colourStr = node->GetAttribute(wxT("w:color"), wxEmptyString);
    wxString themeColourStr = node->GetAttribute(wxT("w:themeColor"), wxEmptyString);
    wxString themeTintStr = node->GetAttribute(wxT("w:themeTint"), wxEmptyString);
    wxString themeShadeStr = node->GetAttribute(wxT("w:themeShade"), wxEmptyString);

    // true or false. Not yet used.
    //wxString shadowStr = node->GetAttributes(wxT("w:shadow"), wxEmptyString);
    // Spacing offset in points. Not yet used.
    //wxString spacingOffsetStr = node->GetAttributes(wxT("w:space"), wxEmptyString);

    if (colourStr == wxT("auto"))
        border.SetColour(*wxBLACK);
    else if (!colourStr.IsEmpty())
        border.SetColour(wxColour(wxString(wxT("#")) + colourStr));
    else if (!themeColourStr.IsEmpty())
    {
        wxColour colour = GetThemeAccentColour(wxT("Office"), themeColourStr);
        if (colour.IsOk())
        {
            if (!themeShadeStr.IsEmpty())
            {
                // Convert hex value to decimal and turn it into a percentage.
                int dec = wxHexToDec(themeShadeStr);
                int percent = 100 * dec / 255; // according to ECMA International
                
                wxRGBToHSL rgbToHSL(colour);
                rgbToHSL.DarkenPercentage(percent);
                colour = rgbToHSL.GetColour();
            }

            if (!themeTintStr.IsEmpty())
            {
                // Convert hex value to decimal and turn it into a percentage.
                int dec = wxHexToDec(themeTintStr);
                int percent = 100 * dec / 255; // according to ECMA International
                
                wxRGBToHSL rgbToHSL(colour);
                rgbToHSL.BrightenPercentage(percent);
                colour = rgbToHSL.GetColour();
            }

            border.SetColour(colour);
        }
    }

    int borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    if (styleStr == wxT("single"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("dashDotStroked"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DASHED;
    else if (styleStr == wxT("dashed"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DASHED;
    else if (styleStr == wxT("dotDash"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DASHED;
    else if (styleStr == wxT("dotDotDash"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DASHED;
    else if (styleStr == wxT("dotted"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DOTTED;
    else if (styleStr == wxT("double"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DOUBLE;
    else if (styleStr == wxT("doubleWave"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_DOUBLE;
    else if (styleStr == wxT("inset"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_INSET;
    else if (styleStr == wxT("nil"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_NONE;
    else if (styleStr == wxT("none"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_NONE;
    else if (styleStr == wxT("outset"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_OUTSET;
    else if (styleStr == wxT("thick"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thickThinLargeGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thickThinMediumGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thickThinSmallGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thinThickMediumGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thinThickLargeGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("thinThickSmallGap"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("threeDEmboss"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("threeDEngrave"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("triple"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    else if (styleStr == wxT("wave"))
        borderStyle = wxTEXT_BOX_ATTR_BORDER_SOLID;
    border.SetStyle(borderStyle);

    // We may wish to override a border with 'no border',
    // so make sure the value is valid, even if it's zero.
    if (borderStyle == wxTEXT_BOX_ATTR_BORDER_NONE)
        border.GetWidth().SetValue(0);

    return true;
}

// Parse borders
bool wxRichTextDOCXHandler::ParseTableBorders(wxRichTextAttr& attr, const wxXmlNode* node, bool parseBorderSpace)
{
    wxXmlNode* borderChild = node->GetChildren();
    while (borderChild)
    {
        if (borderChild->GetName() == wxT("w:start") || borderChild->GetName() == wxT("w:left"))
        {
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetBorder().GetLeft(), attr.GetTextBoxAttr().GetPadding().GetLeft(),
                borderChild, parseBorderSpace);
        }
        else if (borderChild->GetName() == wxT("w:end") || borderChild->GetName() == wxT("w:right"))
        {
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetBorder().GetRight(), attr.GetTextBoxAttr().GetPadding().GetRight(),
                borderChild, parseBorderSpace);
        }
        else if (borderChild->GetName() == wxT("w:top"))
        {
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetBorder().GetTop(), attr.GetTextBoxAttr().GetPadding().GetTop(),
                borderChild, parseBorderSpace);
        }
        else if (borderChild->GetName() == wxT("w:bottom"))
        {
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetBorder().GetBottom(), attr.GetTextBoxAttr().GetPadding().GetBottom(),
                borderChild, parseBorderSpace);
        }
        else if (borderChild->GetName() == wxT("w:insideH"))
        {
            // w:insideH only for tables, and padding not applicable.
            wxTextAttrDimension dim;
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetOutline().GetTop(), dim,
                borderChild, parseBorderSpace);
        }
        else if (borderChild->GetName() == wxT("w:insideV"))
        {
            // w:insideV only for tables, and padding not applicable.
            wxTextAttrDimension dim;
            ParseTableBorderAttributes(attr.GetTextBoxAttr().GetOutline().GetLeft(), dim,
                borderChild, parseBorderSpace);
        }

        borderChild = borderChild->GetNext();
    }
    return true;
}

// Optimize away zero-width borders
void wxRichTextDOCXHandler::OptimizeBorders(wxRichTextAttr& attr)
{
    if (attr.GetTextBoxAttr().GetBorder().GetLeft().IsValid() && attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth().GetValue() == 0)
        attr.GetTextBoxAttr().GetBorder().GetLeft().Reset();
    if (attr.GetTextBoxAttr().GetBorder().GetTop().IsValid() && attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth().GetValue() == 0)
        attr.GetTextBoxAttr().GetBorder().GetTop().Reset();
    if (attr.GetTextBoxAttr().GetBorder().GetRight().IsValid() && attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth().GetValue() == 0)
        attr.GetTextBoxAttr().GetBorder().GetRight().Reset();
    if (attr.GetTextBoxAttr().GetBorder().GetBottom().IsValid() && attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth().GetValue() == 0)
        attr.GetTextBoxAttr().GetBorder().GetBottom().Reset();
}

// Parse margins (actually, padding)
bool wxRichTextDOCXHandler::ParseMargins(wxRichTextAttr& attr, const wxXmlNode* node)
{
    wxXmlNode* marginChild = node->GetChildren();
    while (marginChild)
    {
        if (marginChild->GetName() == wxT("w:top"))
        {
            wxTextAttrDimension dim = GetDimension(marginChild, wxT("w:w"));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                attr.GetTextBoxAttr().GetPadding().GetTop() = dim;
        }
        else if (marginChild->GetName() == wxT("w:left"))
        {
            wxTextAttrDimension dim = GetDimension(marginChild, wxT("w:w"));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                attr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
        }
        else if (marginChild->GetName() == wxT("w:right"))
        {
            wxTextAttrDimension dim = GetDimension(marginChild, wxT("w:w"));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                attr.GetTextBoxAttr().GetPadding().GetRight() = dim;
        }
        else if (marginChild->GetName() == wxT("w:bottom"))
        {
            wxTextAttrDimension dim = GetDimension(marginChild, wxT("w:w"));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                attr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
        }

        marginChild = marginChild->GetNext();
    }

    return true;
}

// See http://officeopenxml.com/WPtableProperties.php
bool wxRichTextDOCXHandler::ParseTableAttributes(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties)
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();

        if (name == wxT("w:tblInd"))
        {
            // Table indent
            wxTextAttrDimension dim(GetDimension(child, wxT("w:w")));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                attr.SetLeftIndent(dim.GetValue());
        }
        else if (name == wxT("w:tblCellMar"))
        {
            // Default cell margins - distance between cell contents and cell borders,
            // i.e. padding.
            // Will need to use properties to store these.
            // TODO: how does this relate to w:space in a border definition? Does it
            // add to or replace this value?
            // When editing borders and shading for a cell in word, w:space is only
            // editable for a pargraph. So I think we can ignore it for table cells.
            wxRichTextAttr cellAttr;
            ParseMargins(cellAttr, child);

            if (cellAttr.GetTextBoxAttr().GetPadding().GetTop().IsValid())
                properties.SetProperty(wxT("CellMarginTop"), (long) cellAttr.GetTextBoxAttr().GetPadding().GetTop().GetValue());

            if (cellAttr.GetTextBoxAttr().GetPadding().GetLeft().IsValid())
                properties.SetProperty(wxT("CellMarginLeft"), (long) cellAttr.GetTextBoxAttr().GetPadding().GetLeft().GetValue());

            if (cellAttr.GetTextBoxAttr().GetPadding().GetRight().IsValid())
                properties.SetProperty(wxT("CellMarginRight"), (long) cellAttr.GetTextBoxAttr().GetPadding().GetRight().GetValue());

            if (cellAttr.GetTextBoxAttr().GetPadding().GetBottom().IsValid())
                properties.SetProperty(wxT("CellMarginBottom"), (long) cellAttr.GetTextBoxAttr().GetPadding().GetBottom().GetValue());
        }
        else if (name == wxT("w:tblCellSpacing"))
        {
            // Default cell spacing - distance between adjacent cells and the edges of the table.
            // Equivalent to table padding in wxRTC.
            wxTextAttrDimension dim = GetDimension(child, wxT("w:w"));
            if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
            {
                attr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
                attr.GetTextBoxAttr().GetPadding().GetTop() = dim;
                attr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
                attr.GetTextBoxAttr().GetPadding().GetRight() = dim;
            }
        }
        else if (name == wxT("w:tblBorders"))
        {
            // Table borders
            // Use outline borders, left and top, for vertical and horizontal.
            // Apply them to the cells as defaults.
            // Then make sure we reset these after we've created the table.

            ParseTableBorders(attr, child, false /* no w:space */);
        }
        else if (name == wxT("w:tblCaption"))
        {
            wxString caption = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!caption.IsEmpty())
                properties.SetProperty(wxT("TableTitle"), caption);
        }
        else if (name == wxT("w:tblDescription"))
        {
            wxString descr = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!descr.IsEmpty())
                properties.SetProperty(wxT("Description"), descr);
        }
        else if (name == wxT("w:tblLayout"))
        {
            wxString method = child->GetAttribute(wxT("w:type"), wxEmptyString);
            if (method == wxT("fixed"))
            {
            }
            else if (method == wxT("autofit"))
            {
                // The default
            }
            properties.SetProperty(wxT("Layout"), method);
        }
        else if (name == wxT("w:tblLook"))
        {
            // http://officeopenxml.com/WPtblLook.php

            // These values are 1 or 0

            // Specifies that the first row conditional formatting should be applied.
            wxString firstRowStr = child->GetAttribute(wxT("w:firstRow"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingFirstRow"), firstRowStr);

            // Specifies that the last row conditional formatting should be applied.
            wxString lastRowStr = child->GetAttribute(wxT("w:lastRow"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingLastRow"), lastRowStr);

            // Specifies that the first column conditional formatting should be applied.
            wxString firstColStr = child->GetAttribute(wxT("w:firstColumn"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingFirstColumn"), firstColStr);

            // Specifies that the last column conditional formatting should be applied.
            wxString lastColStr = child->GetAttribute(wxT("w:lastColumn"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingLastColumn"), lastColStr);

            // Specifies that the horizontal banding conditional formatting should not be applied.
            wxString noHBand = child->GetAttribute(wxT("w:noHBand"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingNoHBand"), noHBand);

            // Specifies that the vertical banding conditional formatting should not be applied.
            wxString noVBand = child->GetAttribute(wxT("w:noVBand"), wxEmptyString);
            properties.SetProperty(wxT("ConditionalFormattingNoVBand"), noVBand);

            // NB: perhaps parse conditional formatting into a table template,
            // and then apply the template.
            // See: http://officeopenxml.com/WPstyleTableStylesCond.php
        }
        else if (name == wxT("w:tblOverlap"))
        {
        }
        else if (name == wxT("w:tblpPr"))
        {
            // Floating tables: http://officeopenxml.com/WPfloatingTables.php
            // TODO
            /*
            <w:tblPr>
                <w:tblpPr w:leftFromText="144" w:rightFromText="144" w:topFromText="144" w:bottomFromText="144" w:vertAnchor="page" w:horzAnchor="page" w:tblpX="4320" w:tblpY="4320"/>
            </w:tblPr>
            */
        }
        else if (name == wxT("w:tblStyleColBandSize"))
        {
            // Group columns for banding instead of single columns
            long value = wxAtoi(child->GetAttribute(wxT("w:val"), wxEmptyString));
            properties.SetProperty(wxT("ColumnBandSize"), value);
        }
        else if (name == wxT("w:tblStyleRowBandSize"))
        {
            // Group rows for banding instead of single rows
            long value = wxAtoi(child->GetAttribute(wxT("w:val"), wxEmptyString));
            properties.SetProperty(wxT("RowBandSize"), value);
        }
        else if (name == wxT("w:tblpW"))
        {
            // http://officeopenxml.com/WPtableWidth.php
            wxString typeValue = child->GetAttribute(wxT("w:type"), wxEmptyString);
            if (typeValue != wxT("auto") && typeValue != wxT("nil"))
            {
                wxTextAttrDimension tableWidth(GetDimension(child, wxT("w:w")));
                attr.GetTextBoxAttr().GetSize().GetWidth() = tableWidth;
            }
        }
        else if (name == wxT("w:jc"))
        {
            // Alignment. start, end, center
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("start") || value == wxT("left"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
            else if (value == wxT("end") || value == wxT("right"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
            else if (value == wxT("center"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_CENTER);
        }
        else if (name == wxT("w:shd"))
        {
            wxColour colour = GetShadeColour(child);
            if (colour.IsOk())
                attr.SetBackgroundColour(colour);
        }

        child = child->GetNext();
    }

    ResetBadAttributes(attr);

    return true;
}

// See http://officeopenxml.com/WPstyleTableStyles.php
bool wxRichTextDOCXHandler::ParseTableConditionalFormatting(const wxXmlNode* node, const wxString& styleId, wxRichTextProperties& properties)
{
    wxRichTextTableTemplate templ;
    templ.SetName(styleId + wxT("_Template"));

    // This is the preferred ordering, so we overwrite in the correct order.
    wxArrayString cmdOrdering;
    cmdOrdering.Add(wxT("wholeTable"));
    cmdOrdering.Add(wxT("band1Horz"));
    cmdOrdering.Add(wxT("band2Horz"));
    cmdOrdering.Add(wxT("band1Vert"));
    cmdOrdering.Add(wxT("band2Vert"));
    cmdOrdering.Add(wxT("firstCol"));
    cmdOrdering.Add(wxT("firstRow"));
    cmdOrdering.Add(wxT("lastCol"));
    cmdOrdering.Add(wxT("lastRow"));
    cmdOrdering.Add(wxT("neCell"));
    cmdOrdering.Add(wxT("nwCell"));
    cmdOrdering.Add(wxT("seCell"));
    cmdOrdering.Add(wxT("swCell"));

    // First accumulate commands here, then reorder
    wxRichTextTableTemplate tempTempl;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();
        if (name == wxT("w:tblStylePr"))
        {
            wxRichTextTableTemplateCmd cmd;
            wxString typeName = child->GetAttribute(wxT("w:type"), wxEmptyString);
            wxRichTextAttr cellAttr, paraAttr;

            cmd.SetName(typeName);

            wxXmlNode* paraProperties = FindChildNode(wxT("w:pPr"), child);
            if (paraProperties)
                ParseParagraphAttributes(paraAttr, paraProperties);

            wxXmlNode* runProperties = FindChildNode(wxT("w:rPr"), child);
            if (runProperties)
            {
#ifdef wxHAVE_RICHTEXT2
                wxRichTextProperties properties;
                ParseCharacterAttributes(paraAttr, runProperties, properties);
#else
                ParseCharacterAttributes(paraAttr, runProperties);
#endif
            }
            
            // Parse and apply to cell formatting. insideH and insideV can be ignored, I think.
            // Note presence of nil borders.
            wxXmlNode* tblProperties = FindChildNode(wxT("w:tblPr"), child);
            if (tblProperties)
            {
                wxRichTextProperties dummyProperties;
                wxRichTextAttr tblAttr;
                ParseTableAttributes(tblAttr, tblProperties, dummyProperties);
                tblAttr.GetTextBoxAttr().GetOutline().Reset();
                cellAttr.Apply(tblAttr);
            }
            
            wxXmlNode* trProperties = FindChildNode(wxT("w:trPr"), child);
            if (trProperties)
            {
                wxRichTextProperties dummyProperties;
                ParseTableRowFormatting(cellAttr, trProperties, dummyProperties);
            }

            wxXmlNode* cellProperties = FindChildNode(wxT("w:tcPr"), child);
            if (cellProperties)
            {
                wxRichTextProperties dummyProperties;
                ParseTableCellFormatting(cellAttr, cellProperties, dummyProperties);
            }

            cellAttr.GetTextBoxAttr().GetOutline().Reset();

            cmd.m_cellAttr = cellAttr;
            cmd.m_cellAttr.Apply(paraAttr); // Combine with cell attributes since we will split them later
            // cmd.m_paragraphFormattingAttr = paraAttr;

            // The borders will apply to each cell, not the group.
            cmd.SetBorderModeCells();

            // TODO: must somehow take into account insideH, insideV border values for groups
            // of cells. But how?? Generate multiple specifications for commands that deal
            // with multiple cells.

            if (typeName == wxT("firstRow"))
            {
                cmd.m_colFrom = wxT("1");
                cmd.m_colTo = wxT("$LASTCOL$");
                cmd.m_rowFrom = wxT("1");
                cmd.m_rowTo = wxT("1");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("lastRow"))
            {
                cmd.m_colFrom = wxT("1");
                cmd.m_colTo = wxT("$LASTCOL$");
                cmd.m_rowFrom = wxT("$LASTROW$");
                cmd.m_rowTo = wxT("$LASTROW$");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("firstCol"))
            {
                cmd.m_colFrom = wxT("1");
                cmd.m_colTo = wxT("1");
                cmd.m_rowFrom = wxT("1");
                cmd.m_rowTo = wxT("$LASTROW$");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("lastCol"))
            {
                cmd.m_colFrom = wxT("$LASTCOL$");
                cmd.m_colTo = wxT("$LASTCOL$");
                cmd.m_rowFrom = wxT("1");
                cmd.m_rowTo = wxT("$LASTROW$");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("band1Horz"))
            {
                cmd.SetAllColsRows();
                // Odd rows, but Word starts from zero, so swap
                //cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingOddRows);
                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenRows);
            }
            else if (typeName == wxT("band2Horz"))
            {
                cmd.SetAllColsRows();
                //cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenRows);
                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenRows);
            }
            else if (typeName == wxT("band1Vert"))
            {
                cmd.SetAllColsRows();
                //cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingOddColumns);
                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenColumns);
            }
            else if (typeName == wxT("band2Vert"))
            {
                cmd.SetAllColsRows();
                //cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingEvenColumns);
                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingOddColumns);
            }
            else if (typeName == wxT("neCell"))
            {
                cmd.m_colFrom = wxT("$LASTCOL$");
                cmd.m_colTo = wxT("$LASTCOL$");
                cmd.m_rowFrom = wxT("1");
                cmd.m_rowTo = wxT("1");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("nwCell"))
            {
                cmd.m_colFrom = wxT("1");
                cmd.m_colTo = wxT("1");
                cmd.m_rowFrom = wxT("1");
                cmd.m_rowTo = wxT("1");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("seCell"))
            {
                cmd.m_colFrom = wxT("$LASTCOL$");
                cmd.m_colTo = wxT("$LASTCOL$");
                cmd.m_rowFrom = wxT("$LASTROW$");
                cmd.m_rowTo = wxT("$LASTROW$");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("swCell"))
            {
                cmd.m_colFrom = wxT("1");
                cmd.m_colTo = wxT("1");
                cmd.m_rowFrom = wxT("$LASTROW$");
                cmd.m_rowTo = wxT("$LASTROW$");

                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }
            else if (typeName == wxT("wholeTable"))
            {
                cmd.SetAllColsRows();
                cmd.SetCellApplicationType(wxRichTextTableTemplateCmd::CellFormattingAll);
            }

            tempTempl.AddCommand(cmd);
        }

        child = child->GetNext();
    }

    // Find commands matching the ordered names and add to the template.
    // We may have added multiple commands matching the names,
    // to handle e.g. horizontal and vertical internal borders.
    size_t i;
    for (i = 0; i < cmdOrdering.GetCount(); i++)
    {
        wxString toFind = cmdOrdering[i] + wxT("*");

        size_t j;
        for (j = 0; j < tempTempl.GetCommands().GetCount(); j++)
        {
            wxString cmdName = tempTempl.GetCommands()[j].GetName();
            if (cmdName.Matches(toFind))
                templ.AddCommand(tempTempl.GetCommands()[j]);
        }
    }

    m_tableTemplates.AddTemplate(templ);

    return true;
}

bool wxRichTextDOCXHandler::RemoveVetoedConditionalFormatting(wxRichTextProperties& properties, wxRichTextTableTemplate& templ)
{
    // ConditionalFormattingFirstRow, ConditionalFormattingLastRow,
    // ConditionalFormattingFirstColumn, ConditionalFormattingLastColumn,
    // ConditionalFormattingNoHBand, ConditionalFormattingNoVBand

    wxArrayString toRemove;

    if (properties.GetPropertyString(wxT("ConditionalFormattingFirstRow")) == wxT("0"))
        toRemove.Add(wxT("firstRow"));

    if (properties.GetPropertyString(wxT("ConditionalFormattingLastRow")) == wxT("0"))
        toRemove.Add(wxT("lastRow"));

    if (properties.GetPropertyString(wxT("ConditionalFormattingFirstColumn")) == wxT("0"))
        toRemove.Add(wxT("firstCol"));

    if (properties.GetPropertyString(wxT("ConditionalFormattingLastColumn")) == wxT("0"))
        toRemove.Add(wxT("lastCol"));

    if (properties.GetPropertyString(wxT("ConditionalFormattingNoHBand")) == wxT("1"))
    {
        toRemove.Add(wxT("band1Horz"));
        toRemove.Add(wxT("band2Horz"));
    }

    if (properties.GetPropertyString(wxT("ConditionalFormattingNoVBand")) == wxT("1"))
    {
        toRemove.Add(wxT("band1Vert"));
        toRemove.Add(wxT("band2Vert"));
    }

    size_t i;
    for (i = 0; i < toRemove.GetCount(); i++)
    {
        wxString toFind = toRemove[i] + wxT("*");

        size_t j;
        for (j = 0; j < templ.GetCommands().GetCount(); j++)
        {
            wxString cmdName = templ.GetCommands()[j].GetName();
            if (cmdName.Matches(toFind))
            {
                templ.GetCommands().RemoveAt(j);
                j --;
            }
        }
    }

    return true;
}

// Parse row formatting
// http://officeopenxml.com/WPtableRowProperties.php
bool wxRichTextDOCXHandler::ParseTableRowFormatting(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties)
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();

        if (name == wxT("w:cantSplit"))
        {
            // Unimplemented
        }
        else if (name == wxT("w:hidden"))
        {
            // Unimplemented
        }
        else if (name == wxT("w:jc"))
        {
            // Alignment. start, end, center
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("start") || value == wxT("left"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
            else if (value == wxT("end") || value == wxT("right"))
                attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
            else if (value == wxT("center"))
               attr.SetAlignment(wxTEXT_ALIGNMENT_CENTER);
        }

        else if (name == wxT("w:tblCellSpacing"))
        {
            wxTextAttrDimension dim(GetDimension(child, wxT("w:w")));
            if (dim.IsValid())
            {
                attr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
                attr.GetTextBoxAttr().GetPadding().GetTop() = dim;
                attr.GetTextBoxAttr().GetPadding().GetRight() = dim;
                attr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
            }
        }
        else if (name == wxT("w:tblHeader"))
        {
            // Need to look at this within the row itself. Probably not used in a style.
        }
        else if (name == wxT("w:trHeight"))
        {
            wxString ruleValue = child->GetAttribute(wxT("w:hRule"), wxEmptyString);
            wxTextAttrDimension rowHeight(GetDimension(child, wxT("w:val")));
            if (ruleValue == wxT("exact"))
                attr.GetTextBoxAttr().GetSize().GetHeight() = rowHeight;
            else if (ruleValue == wxT("atLeast"))
                attr.GetTextBoxAttr().GetMinSize().GetHeight() = rowHeight;
            else if (ruleValue == wxT("auto"))
            {
                // Ignore
            }
        }

        child = child->GetNext();
    }
    ResetBadAttributes(attr);
    return true;
}

// Parse cell formatting
bool wxRichTextDOCXHandler::ParseTableCellFormatting(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties)
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();

        if (name == wxT("w:gridSpan"))
        {
            // Use only when we encounter the actual cell.
            // However, check whether conditional formatting can contain spans.
        }
        else if (name == wxT("w:hideMark"))
        {
            // Unimplemented
        }
        else if (name == wxT("w:noWrap"))
        {
            // Unimplemented
        }
        else if (name == wxT("w:shd"))
        {
            wxColour colour = GetShadeColour(child);
            if (colour.IsOk())
                attr.SetBackgroundColour(colour);
        }
        else if (name == wxT("w:tcBorders"))
        {
            ParseTableBorders(attr, child, false /* no w:space */);
        }
        else if (name == wxT("w:tcFitText"))
        {
            // Contract or expand text in a cell. Unimplemented.
        }
        else if (name == wxT("w:tcMar"))
        {
            ParseMargins(attr, child);
        }
        else if (name == wxT("w:tcW"))
        {
            wxString typeStr = child->GetAttribute(wxT("w:type"), wxEmptyString);
            if (typeStr == wxT("auto") || typeStr == wxT("nil"))
            {
                // Do nothing
            }
            else
            {
                // TODO: is it OK to have a percentage?
                attr.GetTextBoxAttr().GetSize().GetWidth() = GetDimension(child, wxT("w:w"));
            }
        }
        else if (name == wxT("w:vAlign"))
        {
            wxString value = child->GetAttribute(wxT("w:val"), wxEmptyString);
            if (value == wxT("top"))
                attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);
            else if (value == wxT("center"))
                attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);
            else if (value == wxT("bottom"))
                attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM);
        }
        else if (name == wxT("w:vMerge"))
        {
            // Parse when we're looking at the cells. Can this be mentioned in the table style?
        }

        child = child->GetNext();
    }
    ResetBadAttributes(attr);
    return true;
}

/// Get dimension
wxTextAttrDimension wxRichTextDOCXHandler::GetDimension(const wxString& value, const wxString& type)
{
    wxTextAttrDimension dim;
    if (value == wxT("nil") || value == wxT("none"))
    {
        dim.SetValue(0, wxTEXT_ATTR_UNITS_PERCENTAGE);
        return dim;
    }

    // For borders only
    if (type == wxT("8pt"))
    {
        int valueInt = wxAtoi(value);
        int dimValue = (int) ((double(valueInt) * 100.0 / 8.0) + 0.5);
        dim.SetValue(dimValue, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
        return dim;
    }
    else if (type == wxT("pt")) // Use for w:space in paragraphs
    {
        // 1 pt = 1/72 of an inch
        // Since this is mainly for paragraphs, use tenths of a mm rather than 100ths of a point.
        int valueInt = wxAtoi(value);
        int dimValue = (int) ((double(valueInt) * 254.0/72.0) + 0.5);
        dim.SetValue(dimValue, wxTEXT_ATTR_UNITS_TENTHS_MM);
        return dim;
    }
    else if (type == wxT("emu")) // Use for drawing dimensions
    {
        long valueInt = wxAtol(value);
        int dimValue = m_scaler->EMUToTenthsMM(valueInt);
        dim.SetValue(dimValue, wxTEXT_ATTR_UNITS_TENTHS_MM);
        return dim;
    }

    wxString defaultTypeName = wxT("dxa");
    bool isPercent = false;
    int v = m_scaler->ConvertFromDOCX(value, type, defaultTypeName, & isPercent);
    if (isPercent)
        dim.SetValue(v, wxTEXT_ATTR_UNITS_PERCENTAGE);
    else
        dim.SetValue(v, wxTEXT_ATTR_UNITS_TENTHS_MM);

    return dim;
}

wxTextAttrDimension wxRichTextDOCXHandler::GetDimension(const wxXmlNode* node, const wxString& attrName, const wxString& type)
{
    wxString typeName = node->GetAttribute(wxT("w:type"), wxEmptyString);
    if (typeName.IsEmpty())
        typeName = type;

    wxString value = node->GetAttribute(attrName, wxEmptyString);
    if (value.IsEmpty())
        return wxTextAttrDimension();
    else
        return GetDimension(value, typeName);
}

bool wxRichTextDOCXHandler::ParseTable(const wxXmlNode* const node, wxRichTextCompositeObject* parent, int documentDepth)
{
    // Let's give ourselves the option to switch border policy, but ODT can't handle an overall
    // table border, and the table properties dialog is also geared to using cell borders
    // to form the outer border.
    bool convertTableBordersToCellBorders = true;

    wxRichTextTable table;

    wxRichTextAttr tableAttrFromTableStyle, tableLocalAttr;

    // Extra properties:
    // CellMarginLeft/Top/Right/Bottom, Caption, Layout (fixed/autofit),
    // ColumnBandSize, RowBandSize,
    // ConditionalFormattingFirstRow, ConditionalFormattingLastRow,
    // ConditionalFormattingFirstColumn, ConditionalFormattingLastColumn,
    // ConditionalFormattingNoHBand, ConditionalFormattingNoVBand
    wxRichTextProperties tablePropertiesFromTableStyle, tableLocalProperties;

    wxRichTextAttr rowLocalAttr;
    wxRichTextProperties rowLocalProperties; // None set for rows at present

    wxRichTextAttr cellLocalAttr;
    // By default, cells are top-aligned, though HTML default is centre-aligned.
    // But try setting defaults in CSS first.
    // cellLocallAttr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);

    wxRichTextProperties cellLocalProperties; // None set for cells at present

    wxString originalTableStyleName;
    wxString tableStyle;
    wxXmlNode* tablePropertiesNode = FindChildNode(wxT("w:tblPr"), node);
    wxRichTextBoxStyleDefinition* tableDef = NULL;

    // First apply default table style, if any.
    if (!m_defaultTableStyle.IsEmpty())
    {
        wxString defaultTableStyle = FindStyleNameForStyleId(m_defaultTableStyle);
        wxRichTextBoxStyleDefinition* defaultTableDef = m_fastStyleSheet.FindBoxStyle(defaultTableStyle);

        if (defaultTableDef)
        {
            tableAttrFromTableStyle = m_fastStyleSheet.GetStyleMergedWithBase(defaultTableDef);
            tableAttrFromTableStyle.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            tableAttrFromTableStyle.GetTextBoxAttr().SetFlags(tableAttrFromTableStyle.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

            tablePropertiesFromTableStyle = defaultTableDef->GetProperties();

            // May be overridden by local definitions below
            GetCellMarginsFromProperties(cellLocalAttr, tablePropertiesFromTableStyle);
        }
    }

    if (tablePropertiesNode)
    {
        wxXmlNode* tableStyleNode = FindChildNode(wxT("w:tblStyle"), tablePropertiesNode);
        if (tableStyleNode)
        {
            originalTableStyleName = tableStyleNode->GetAttribute(wxT("w:val"), wxEmptyString);
            if (!originalTableStyleName.IsEmpty())
                tableStyle = FindStyleNameForStyleId(originalTableStyleName);

            tableDef = m_fastStyleSheet.FindBoxStyle(tableStyle);

            if (tableDef)
            {
                // Merge these attributes and properties with the ones from the default table style, if any.

                wxRichTextAttr attr = m_fastStyleSheet.GetStyleMergedWithBase(tableDef);
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(tableAttrFromTableStyle.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

                tableAttrFromTableStyle.Apply(attr);
                tablePropertiesFromTableStyle.MergeProperties(tableDef->GetProperties());
                
                // May be overridden by local definitions below
                GetCellMarginsFromProperties(cellLocalAttr, tablePropertiesFromTableStyle);
            }
        }

        ParseTableAttributes(tableLocalAttr, tablePropertiesNode, tableLocalProperties);

        GetCellMarginsFromProperties(cellLocalAttr, tableLocalProperties);
    }

    wxString tableCaption = tableLocalProperties.GetPropertyString(wxT("TableTitle"));
    if (tableCaption.IsEmpty())
        tableCaption = tableLocalProperties.GetPropertyString(wxT("Title"));
    wxString tableDescr = tableLocalProperties.GetPropertyString(wxT("Description"));
    
    // Find any row or cell formatting box styles that we created when parsing the table style.
    wxRichTextAttr rowAttrFromTableStyle, cellAttrFromTableStyle;
    if (!tableStyle.IsEmpty())
    {
        wxString rowBoxStyleName = originalTableStyleName + wxT("_RowFormatting");
        wxRichTextBoxStyleDefinition* rowBoxStyle = m_fastStyleSheet.FindBoxStyle(rowBoxStyleName);
        if (rowBoxStyle)
        {
            rowAttrFromTableStyle = rowBoxStyle->GetStyle();
            rowAttrFromTableStyle.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            rowAttrFromTableStyle.GetTextBoxAttr().SetFlags(rowAttrFromTableStyle.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

            m_fastStyleSheet.RemoveBoxStyle(rowBoxStyle, true);
        }

        wxString cellBoxStyleName = originalTableStyleName + wxT("_CellFormatting");
        wxRichTextBoxStyleDefinition* cellBoxStyle = m_fastStyleSheet.FindBoxStyle(cellBoxStyleName);

        if (cellBoxStyle)
        {
            cellAttrFromTableStyle = cellBoxStyle->GetStyle();
            cellAttrFromTableStyle.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            cellAttrFromTableStyle.GetTextBoxAttr().SetFlags(cellAttrFromTableStyle.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

            m_fastStyleSheet.RemoveBoxStyle(cellBoxStyle, true);
        }
    }

    // TODO: caption and description. Neither is used in presentation; only used by e.g. HTML.

    // TODO: conditional formatting
    wxXmlNode* tableConditionalFormattingNode = FindChildNode(wxT("w:tblStylePr"), node); // table conditional formatting
    if (tableConditionalFormattingNode)
    {
        Log(_("Ignoring conditional table formatting"));
    }

    wxXmlNode* rowFormattingNode = FindChildNode(wxT("w:trPr"), node); // table row formatting
    if (rowFormattingNode)
        ParseTableRowFormatting(rowLocalAttr, rowFormattingNode, rowLocalProperties);

    wxXmlNode* cellFormattingNode = FindChildNode(wxT("w:tcPr"), node); // table cell formatting
    if (cellFormattingNode)
        ParseTableCellFormatting(cellLocalAttr, cellFormattingNode, cellLocalProperties);

    wxArrayInt columnSizes;
    wxXmlNode* gridNode = FindChildNode(wxT("w:tblGrid"), node);
    if (gridNode)
    {
        wxXmlNode* child = gridNode->GetChildren();
        while (child)
        {
            wxString name = child->GetName();
            if (name == wxT("w:gridCol"))
            {
                wxTextAttrDimension dim(GetDimension(child, wxT("w:w")));
                if (dim.IsValid())
                    columnSizes.Add(dim.GetValue());
                else
                    columnSizes.Add(0); // Auto-size
            }

            child = child->GetNext();
        }
    }

    wxRichTextAttr overallTableAttr = tableAttrFromTableStyle;
    overallTableAttr.Apply(tableLocalAttr);

    table.GetAttributes() = overallTableAttr;

    // If we have no inter-cell padding, we assume that borders are collapsed.
    if (!table.GetAttributes().GetTextBoxAttr().GetPadding().IsValid())
    {
        table.GetAttributes().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);

        // We don't want a separate table border, if we can help it, because we can't represent it
        // in ODT.
        convertTableBordersToCellBorders = true;
    }
    else
    {
        // We have a separate table border, so we'll need to maintain it,
        // and do something clever when it comes to ODT.
        convertTableBordersToCellBorders = false;
    }

    int colCount = columnSizes.GetCount();

    // Count the number of rows in the table, and check the number of columns.
    int rowCount = 0;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();
        if (name == wxT("w:tr"))
        {
            int thisColCount = 0;

            wxXmlNode* cellNode = child->GetChildren();
            while (cellNode)
            {
                if (cellNode->GetName() == wxT("w:tc"))
                    thisColCount ++;

                cellNode = cellNode->GetNext();
            }

            if (thisColCount > colCount)
                colCount = thisColCount;

            rowCount ++;
        }

        child = child->GetNext();
    }

    // Create the table
    wxASSERT(rowCount > 0);
    wxASSERT(colCount > 0);
    if (rowCount == 0 || colCount == 0)
        return false;

    table.CreateTable(rowCount, colCount);

    // First compute spans, since we'll need them for border setting later.
    int currentRow = 0;
    child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();
        if (name == wxT("w:tr"))
        {
            int currentCol = 0;
            wxXmlNode* cellNode = child->GetChildren();
            while (cellNode)
            {
                if (cellNode->GetName() == wxT("w:tc"))
                {
                    wxRichTextCell* cell = table.GetCell(currentRow, currentCol);
                    if (cell)
                    {
                        int gridSpan = 0;
                        wxXmlNode* thisCellFormattingNode = FindChildNode(wxT("w:tcPr"), cellNode);
                        if (thisCellFormattingNode)
                        {
                            wxXmlNode* gridSpanNode = FindChildNode(wxT("w:gridSpan"), thisCellFormattingNode);
                            if (gridSpanNode)
                                gridSpan = wxAtoi(gridSpanNode->GetAttribute(wxT("w:val"), wxEmptyString));

                            wxXmlNode* vMergeNode = FindChildNode(wxT("w:vMerge"), thisCellFormattingNode);
                            if (vMergeNode)
                            {
                                wxString vMergeValue = vMergeNode->GetAttribute(wxT("w:val"), wxEmptyString);
                                if (vMergeValue == wxT("restart"))
                                    cell->GetProperties().SetProperty(wxT("VMerge"), wxString(wxT("restart")));
                                else
                                    cell->GetProperties().SetProperty(wxT("VMerge"), wxString(wxT("continue")));
                            }
                        }

                        if (gridSpan > 1)
                        {
                            cell->SetColSpan(gridSpan);
                            currentCol += (gridSpan-1); // Subtract 1 since we will increment it below as well.
                        }
                    }
                    currentCol ++;
                }

                cellNode = cellNode->GetNext();
            }

            currentRow ++;
        }

        child = child->GetNext();
    }

    // Compute the rowspans from vmerged cells
    int row, col;
    for (row = 0; row < rowCount; row ++)
    {
        for (col = 0; col < colCount; col ++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell)
            {
                wxString vMerge = cell->GetProperties().GetPropertyString(wxT("VMerge"));
                if (!vMerge.IsEmpty())
                {
                    if (vMerge == wxT("restart"))
                    {
                        int r2;
                        for (r2 = row+1; r2 <= rowCount; r2++)
                        {
                            if (r2 == rowCount)
                            {
                                cell->SetRowSpan(r2 - row);
                                break;
                            }
                            else
                            {
                                wxRichTextCell* otherCell = table.GetCell(r2, col);
                                if (otherCell)
                                {
                                    wxString vMerge2 = otherCell->GetProperties().GetPropertyString(wxT("VMerge"));
                                    if (vMerge2.IsEmpty() || (vMerge2 == wxT("restart")))
                                    {
                                        // Stop
                                        cell->SetRowSpan(r2 - row);
                                        break;
                                    }
                                    else if (vMerge2 == wxT("continue"))
                                    {
                                        // Not needed any more
                                        otherCell->GetProperties().Remove(wxT("VMerge"));
                                    }
                                }
                            }
                        }

                        // Not needed any more
                        cell->GetProperties().Remove(wxT("VMerge"));
                    }
                }
            }
        }
    }

    // Now properly look at the rows and cells in the table,
    // parsing cell content.

    currentRow = 0;
    child = node->GetChildren();
    while (child)
    {
        wxString name = child->GetName();
        if (name == wxT("w:tr"))
        {
            wxRichTextAttr thisRowAttr;
            wxRichTextProperties thisRowProperties;
            wxXmlNode* thisRowFormattingNode = FindChildNode(wxT("w:trPr"), child); // table row formatting
            if (thisRowFormattingNode)
                ParseTableRowFormatting(thisRowAttr, thisRowFormattingNode, thisRowProperties);

            wxRichTextAttr overallRowAttr = rowAttrFromTableStyle;
            overallRowAttr.Apply(rowLocalAttr);
            overallRowAttr.Apply(thisRowAttr);

            int currentCol = 0;
            wxXmlNode* cellNode = child->GetChildren();
            while (cellNode)
            {
                if (cellNode->GetName() == wxT("w:tc"))
                {
                    wxRichTextCell* cell = table.GetCell(currentRow, currentCol);
                    if (cell)
                    {
                        wxRichTextAttr thisCellAttr;
                        wxRichTextProperties thisCellProperties;
                        int gridSpan = wxMax(1, cell->GetColSpan());
                        int rowSpan = wxMax(1, cell->GetRowSpan());
                        wxXmlNode* thisCellFormattingNode = FindChildNode(wxT("w:tcPr"), cellNode);
                        if (thisCellFormattingNode)
                        {
                            ParseTableCellFormatting(thisCellAttr, thisCellFormattingNode, thisCellProperties);
                            wxXmlNode* gridSpanNode = FindChildNode(wxT("w:gridSpan"), thisCellFormattingNode);
                            if (gridSpanNode)
                                gridSpan = wxAtoi(gridSpanNode->GetAttribute(wxT("w:val"), wxEmptyString));
                        }

                        if (gridSpan > 1)
                        {
                            currentCol += (gridSpan-1); // Subtract 1 since we will increment it below as well.
                        }

                        wxRichTextAttr overallCellAttr = cellAttrFromTableStyle;

                        // Convert table borders to cell border, if we're at the edge.
                        if (convertTableBordersToCellBorders)
                        {
                            if (currentRow == 0 && overallTableAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid())
                                overallCellAttr.GetTextBoxAttr().GetBorder().GetTop() = overallTableAttr.GetTextBoxAttr().GetBorder().GetTop();
                            if (((currentRow+rowSpan) >= rowCount) && overallTableAttr.GetTextBoxAttr().GetBorder().GetBottom().IsValid())
                                overallCellAttr.GetTextBoxAttr().GetBorder().GetBottom() = overallTableAttr.GetTextBoxAttr().GetBorder().GetBottom();
                            if (currentCol == 0 && overallTableAttr.GetTextBoxAttr().GetBorder().GetLeft().IsValid())
                                overallCellAttr.GetTextBoxAttr().GetBorder().GetLeft() = overallTableAttr.GetTextBoxAttr().GetBorder().GetLeft();
                            if (((currentCol+gridSpan) >= colCount) && overallTableAttr.GetTextBoxAttr().GetBorder().GetRight().IsValid())
                                overallCellAttr.GetTextBoxAttr().GetBorder().GetRight() = overallTableAttr.GetTextBoxAttr().GetBorder().GetRight();
                        }

                        // Whether or not we're using the overall table border, we need to use
                        // the horizontal and vertical border specified in the table style, if available.
                        // The table outline top border represents horizontal lines, and outline left border
                        // represents vertical lines.
                        if ((currentRow < (rowCount-1)) && overallTableAttr.GetTextBoxAttr().GetOutline().GetTop().IsValid())
                            overallCellAttr.GetTextBoxAttr().GetBorder().GetBottom() = overallTableAttr.GetTextBoxAttr().GetBorder().GetTop();
                        if ((currentCol < (colCount-1)) && overallTableAttr.GetTextBoxAttr().GetOutline().GetLeft().IsValid())
                            overallCellAttr.GetTextBoxAttr().GetBorder().GetRight() = overallTableAttr.GetTextBoxAttr().GetBorder().GetLeft();

                        overallCellAttr.Apply(cellLocalAttr);
                        overallCellAttr.Apply(thisCellAttr);

                        if (overallRowAttr.GetTextBoxAttr().GetSize().GetHeight().IsValid())
                            overallCellAttr.GetTextBoxAttr().GetSize().GetHeight() = overallRowAttr.GetTextBoxAttr().GetSize().GetHeight();

                        if ((currentCol < (int) columnSizes.GetCount()) && !overallCellAttr.GetTextBoxAttr().GetSize().GetWidth().IsValid())
                            overallCellAttr.GetTextBoxAttr().GetSize().GetWidth().SetValue(columnSizes[currentCol], wxTEXT_ATTR_UNITS_TENTHS_MM);

                        // Optimize away zero-width borders
                        OptimizeBorders(overallCellAttr);

                        // May include character formatting, which we'll sort out below.
                        cell->GetAttributes() = overallCellAttr;

                        cell->Clear();

                        // Parse the cell content
                        wxRichTextCompositeObject* p = cell;
                        WriteDOCXChildren(cellNode, & p, documentDepth+1);

                    }
                    currentCol ++;
                }

                cellNode = cellNode->GetNext();
            }

            currentRow ++;
        }

        child = child->GetNext();
    }

    if (convertTableBordersToCellBorders)
        table.GetAttributes().GetTextBoxAttr().GetBorder().Reset();
    // We abused the outline to store horizontal and vertical borders.
    table.GetAttributes().GetTextBoxAttr().GetOutline().Reset();

    if (!tableCaption.IsEmpty())
        table.GetProperties().SetProperty(wxT("TableTitle"), tableCaption);
    if (!tableDescr.IsEmpty())
        table.GetProperties().SetProperty(wxT("Description"), tableDescr);

    // Apply conditional formatting, if any.
    wxString tableTemplateName = originalTableStyleName + wxT("_Template");
    int templateIdx = m_tableTemplates.FindByName(tableTemplateName);
    if (templateIdx != wxNOT_FOUND)
    {
        // ColumnBandSize, RowBandSize,
        int colBandSize = 1, rowBandSize = 1;
        if (tablePropertiesFromTableStyle.HasProperty(wxT("ColumnBandSize")))
            colBandSize = wxAtoi(tablePropertiesFromTableStyle.GetPropertyString(wxT("ColumnBandSize")));
        if (tablePropertiesFromTableStyle.HasProperty(wxT("RowBandSize")))
            rowBandSize = wxAtoi(tablePropertiesFromTableStyle.GetPropertyString(wxT("RowBandSize")));

        if (colBandSize > 1 || rowBandSize > 1)
        {
            wxString tableName = tableCaption;
            if (tableName.IsEmpty())
                tableName = tableStyle;
            // TOTRANSLATE
            wxString msg = wxString::Format(wxT("Sorry, conditional table formatting row bands and column bands greater than 1 are not implemented. Conditional formatting will be omitted for table %s."), tableName.c_str());
            Log(msg);
        }
        else
        {
            wxRichTextTableTemplate templ = m_tableTemplates.GetTemplates()[templateIdx];
            RemoveVetoedConditionalFormatting(tableLocalProperties, templ);

            wxRichTextTableApplyData applyData;
            applyData.m_sheet = m_fastStyleSheet.GetStyleSheet();
            applyData.m_filter.m_noReset = true; // don't reset cell attributes
            applyData.m_filter.m_paragraphStyle = false;
            templ.Apply(& table, applyData);
        }
    }

    // Next, check all cells have formatting.
    for (row = 0; row < rowCount; row ++)
    {
        for (col = 0; col < colCount; col ++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell)
            {
                ApplyStylesToContainerParagraphs(cell, cell->GetAttributes(), true);
            }
        }
    }

    wxRichTextParagraphLayoutBox* container = wxDynamicCast(parent, wxRichTextParagraphLayoutBox);
    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);

    if (!para && container)
    {
        // Make a paragraph with the correct alignment for the table
        wxString standardParagraphStyle = GetDefaultParagraphStyleName();

        wxString basicTableParagraphStyleName = wxT("Table Container Paragraph");

        wxRichTextParagraphStyleDefinition* tableStyleDef = m_fastStyleSheet.FindParagraphStyle(basicTableParagraphStyleName);
        wxRichTextParagraphStyleDefinition* standardStyleDef = m_fastStyleSheet.FindParagraphStyle(standardParagraphStyle);
        if (!tableStyleDef)
        {
            wxString baseStyleName = GetDefaultParagraphStyleName();
            wxRichTextAttr attr;
            attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            attr.SetParagraphSpacingBefore(0);
            attr.SetParagraphSpacingAfter(0);
            attr.SetLineSpacing(10);

            if (!standardStyleDef || !standardStyleDef->GetStyle().HasFontSize() || !standardStyleDef->GetStyle().HasFontFaceName())
            {
                attr.SetFontSize(12);
                attr.SetFontFaceName(wxT("Times New Roman"));
            }

            attr.SetParagraphStyleName(basicTableParagraphStyleName);

            tableStyleDef = new wxRichTextParagraphStyleDefinition(basicTableParagraphStyleName);
            tableStyleDef->SetBaseStyle(baseStyleName);
            tableStyleDef->SetStyle(attr);

            m_fastStyleSheet.AddParagraphStyle(tableStyleDef);
        }

        wxRichTextAttr existingTableParagraphAttr = m_fastStyleSheet.GetStyleMergedWithBase(tableStyleDef);
        existingTableParagraphAttr.SetParagraphStyleName(wxEmptyString);
        existingTableParagraphAttr.SetFlags(existingTableParagraphAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

        wxString thisTableParagraphStyleName = tableStyleDef->GetName();
        wxRichTextAttr neededForThisTable;
        if (table.GetAttributes().HasAlignment())
            neededForThisTable.SetAlignment(table.GetAttributes().GetAlignment());

        if (m_pendingParagraphBreak && documentDepth <= 1)
        {
            neededForThisTable.SetPageBreak(true);
            m_pendingParagraphBreak = false;
        }

        if ((neededForThisTable.HasAlignment() && neededForThisTable.GetAlignment() != existingTableParagraphAttr.GetAlignment()) ||
            neededForThisTable.HasPageBreak())
        {
            wxAutomaticStylesHelper helper;
            bool createdNewStyle = false;
            wxRichTextParagraphStyleDefinition* autoTableStyleDef =
                helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), neededForThisTable, tableStyleDef->GetName(), createdNewStyle, wxEmptyString);
            if (autoTableStyleDef)
                thisTableParagraphStyleName = autoTableStyleDef->GetName();
        }

        wxRichTextAttr attr;
        attr.SetParagraphStyleName(thisTableParagraphStyleName);
        container->AddParagraph(wxEmptyString);
        para = RichTextUtilities::GetLastParagraph(*container);
        para->GetAttributes() = attr;
    }

    if (!para)
    {
        wxASSERT(false);
        return false;
    }
    else
    {
        para->AppendChild(table.Clone());
    }

    return true;
}

// CellMarginLeft/Top/Right/Bottom. Actually this is 'padding' in wxRTC terminology:
// spacing between the cell border and the cell contents.
bool wxRichTextDOCXHandler::GetCellMarginsFromProperties(wxRichTextAttr& attr, const wxRichTextProperties& properties)
{
    if (properties.HasProperty(wxT("CellMarginLeft")))
        attr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(properties.GetPropertyLong(wxT("CellMarginLeft")), wxTEXT_ATTR_UNITS_TENTHS_MM);
    if (properties.HasProperty(wxT("CellMarginRight")))
        attr.GetTextBoxAttr().GetPadding().GetRight().SetValue(properties.GetPropertyLong(wxT("CellMarginRight")), wxTEXT_ATTR_UNITS_TENTHS_MM);
    if (properties.HasProperty(wxT("CellMarginTop")))
        attr.GetTextBoxAttr().GetPadding().GetTop().SetValue(properties.GetPropertyLong(wxT("CellMarginTop")), wxTEXT_ATTR_UNITS_TENTHS_MM);
    if (properties.HasProperty(wxT("CellMarginBottom")))
        attr.GetTextBoxAttr().GetPadding().GetBottom().SetValue(properties.GetPropertyLong(wxT("CellMarginBottom")), wxTEXT_ATTR_UNITS_TENTHS_MM);

    return true;
}

/// Splits a single container/paragraph style and ensures the container paragraphs have correct styles.
bool wxRichTextDOCXHandler::ApplyStylesToContainerParagraphs(wxRichTextParagraphLayoutBox* container, const wxRichTextAttr& allAttr,
        bool applyToContainer)
{
    wxString defaultStyleName = GetDefaultParagraphStyleName();

    if (container->GetChildren().GetCount() == 0)
    {
        wxRichTextAttr attr;
        attr.SetParagraphStyleName(defaultStyleName);
        container->AddParagraph(wxEmptyString);
        RichTextUtilities::GetFirstParagraph(*container)->SetAttributes(attr);
    }

    // Split into box and paragraph styles
    wxRichTextAttr cellAttr, paraAttr;
    wxRichTextAttr allAttr1 = allAttr;
    allAttr1.SetFlags(allAttr1.GetFlags() & wxTEXT_ATTR_BACKGROUND_COLOUR);
    cellAttr.Apply(allAttr1);

    // Make sure zero-width borders are removed
    OptimizeBorders(cellAttr);

    wxRichTextAttr allAttr2 = allAttr;
    allAttr2.SetFlags(allAttr2.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
    allAttr2.GetTextBoxAttr().Reset();
    paraAttr.Apply(allAttr2);

    if (applyToContainer)
        container->GetAttributes() = cellAttr;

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
                wxRichTextParagraphStyleDefinition* existingDef = m_fastStyleSheet.FindParagraphStyle(baseStyleName);
#if 0
                // Also we need to check the original style sheet, which we cleared out of the way
                // in order to do a clean parse of styles.
                if (!existingDef)
                    existingDef = parseData.originalStyleSheet.FindParagraphStyle(baseStyleName);
#endif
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
                wxAutomaticStylesHelper helper;
                bool createdNewStyle = false;            
                wxRichTextParagraphStyleDefinition* def =
                    helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), paraAttr, baseStyleName, createdNewStyle, wxEmptyString);
                if (createdNewStyle)
                    m_fastStyleSheet.Refresh();

                if (def)
                {
                    para->GetAttributes() = m_fastStyleSheet.GetStyleMergedWithBase(def);
                    para->GetAttributes().SetParagraphStyleName(def->GetName());
                }
            }
        }
        else if (para->GetAttributes().GetParagraphStyleName().IsEmpty())
        {
            para->GetAttributes().SetParagraphStyleName(defaultStyleName);
        }

        it.NextParagraph();
    }
    return true;
}

// Parse a text box, returning true if it found one in the "w:drawing" node passed to it.
bool wxRichTextDOCXHandler::ParseTextBox(const wxXmlNode* const node, wxRichTextCompositeObject** parentPtr)
{
    // A text box uses this structure:
    // w:drawing
    //   wp:inline/wp:anchor
    //     a:graphic
    //       a:graphicData
    //         wps:wsp
    //           wps:spPr - shape properties including a:solidFill
    //           wps:txbx
    //             w:txbxContent
    //               w:p - finally, paragraphs.
    // node is the w:drawing element.

    // Also when grouped:
    //       a:graphicData
    //         wpg:wgp
    //           wps:wsp
    //             wps:spPr - shape properties including a:solidFill
    //             wps:txbx
    //               w:txbxContent
    //                 w:p - finally, paragraphs.

    // Units: EMUs. Yet another unit.
    // http://startbigthinksmall.wordpress.com/2010/01/04/points-inches-and-emus-measuring-units-in-office-open-xml/
    // One inch equates to 914400 EMUs and a centimeter is 360000.

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
    wxASSERT(para != NULL);
    if (!para)
    {
        return false;
    }

    wxXmlNode* inlineNode = FindChildNode(wxT("wp:inline"), node);
    wxXmlNode* anchorNode = FindChildNode(wxT("wp:anchor"), node);
    wxXmlNode* inlineOrAnchorNode = inlineNode;
    if (!inlineOrAnchorNode)
        inlineOrAnchorNode = anchorNode;

    if (!inlineOrAnchorNode)
        return false;

    wxXmlNode* graphicNode = FindChildNode(wxT("a:graphic"), inlineOrAnchorNode);
    if (!graphicNode)
        return false;

    wxXmlNode* graphicDataNode = FindChildNode(wxT("a:graphicData"), graphicNode);
    if (!graphicDataNode)
        return false;

    wxXmlNode* wspNode = FindChildNode(wxT("wps:wsp"), graphicDataNode);

    if (!wspNode)
    {
        wxXmlNode* groupNode = FindChildNode(wxT("wpg:wgp"), graphicDataNode);
        if (groupNode)
        {
            wspNode = FindChildNode(wxT("wps:wsp"), groupNode);
            if (!wspNode)
                return false;
        }
    }

    bool addNewParagraph = false;
    wxRichTextAttr boxAttr;
    wxRichTextAttr originalParaAttr = para->GetAttributes();
    ParseCommonAnchorAttributes(anchorNode, boxAttr, parentPtr, addNewParagraph);

    wxRichTextProperties nonVisualProperties;

    if (inlineOrAnchorNode)
    {
        wxXmlNode* docPrNode = FindChildNode(wxT("wp:docPr"), inlineOrAnchorNode);
        if (docPrNode)
        {
            // So far, just detect any link
            ParseNonVisualObjectProperties(docPrNode, nonVisualProperties);
        }
    }

    wxRichTextBox* box = ParseTextBoxDetails(wspNode, parentPtr, boxAttr, nonVisualProperties);
    if (!box)
        return false;

    para->AppendChild(box);

    if (addNewParagraph && para->GetParent())
    {
        wxRichTextParagraph* newPara = new wxRichTextParagraph;
        newPara->GetAttributes() = originalParaAttr;

        // Start a new paragraph for any further text after this box.
        wxRichTextCompositeObject* pc = wxDynamicCast(para->GetParent(), wxRichTextCompositeObject);
        pc->AppendChild(newPara);
        (* parentPtr) = newPara;
    }

    return true;
}

// Parse a text box, returning true if it found one in the "w:drawing" node passed to it.
wxRichTextBox* wxRichTextDOCXHandler::ParseTextBoxDetails(const wxXmlNode* wspNode, wxRichTextCompositeObject** parentPtr, wxRichTextAttr& attr, wxRichTextProperties& nonVisualProperties)
{
    // A text box uses this structure:
    // w:drawing
    //   wp:inline/wp:anchor
    //     a:graphic
    //       a:graphicData
    //         wps:wsp
    //           wps:spPr - shape properties including a:solidFill
    //           wps:txbx
    //             w:txbxContent
    //               w:p - finally, paragraphs.
    // node is the w:drawing element.

    // Also when grouped:
    //       a:graphicData
    //         wpg:wgp
    //           wps:wsp
    //             wps:spPr - shape properties including a:solidFill
    //             wps:txbx
    //               w:txbxContent
    //                 w:p - finally, paragraphs.

    // Units: EMUs. Yet another unit.
    // http://startbigthinksmall.wordpress.com/2010/01/04/points-inches-and-emus-measuring-units-in-office-open-xml/
    // One inch equates to 914400 EMUs and a centimeter is 360000.

    if (!wspNode)
        return NULL;

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

    // Get the colours from this
    wxXmlNode* shapePropertiesNode = FindChildNode(wxT("wps:spPr"), wspNode);
    wxXmlNode* textBoxNode = FindChildNode(wxT("wps:txbx"), wspNode);
    if (!textBoxNode)
        return NULL;

    wxXmlNode* contentNode = FindChildNode(wxT("w:txbxContent"), textBoxNode);
    if (!contentNode)
        return NULL;

    wxRichTextBox* box = new wxRichTextBox;
    wxRichTextAttr boxAttr;

    if (!nonVisualProperties.GetPropertyString(wxT("Title")).IsEmpty())
        box->GetProperties().SetProperty(wxT("Title"), nonVisualProperties.GetPropertyString(wxT("Title")));

    // What about description? Nothing in HTML. But for now, if we have it,
    // set it for possible future reference. Can be output to ODT, for example.
    if (!nonVisualProperties.GetPropertyString(wxT("Description")).IsEmpty())
        box->GetProperties().SetProperty(wxT("Description"), nonVisualProperties.GetPropertyString(wxT("Description")));

    wxTextAttrDimension width, height, xOffset, yOffset;
    wxColour backgroundColour, borderColour;
    wxTextAttrBorder border;
    if (GetBuffer(parent))
         boxAttr = GetBuffer(parent)->GetBasicStyle();
    boxAttr.GetTextBoxAttr().GetMargins().Reset();

    if (shapePropertiesNode)
    {
        wxXmlNode* xfrm = FindChildNode(wxT("a:xfrm"), shapePropertiesNode);
        if (xfrm)
        {
            wxXmlNode* ext = FindChildNode(wxT("a:ext"), xfrm);
            if (ext)
            {
                width = GetDimension(ext, wxT("cx"), wxT("emu"));
                height = GetDimension(ext, wxT("cy"), wxT("emu"));
            }
            wxXmlNode* offset = FindChildNode(wxT("a:off"), xfrm);
            if (offset)
            {
                xOffset = GetDimension(offset, wxT("x"), wxT("emu"));
                yOffset = GetDimension(offset, wxT("y"), wxT("emu"));
            }
        }

        boxAttr.GetTextBoxAttr().GetWidth() = width;
        boxAttr.GetTextBoxAttr().GetHeight() = height;

        wxXmlNode* geometry = FindChildNode(wxT("a:prstGeom"), shapePropertiesNode);
        if (geometry)
        {
            wxString prst = geometry->GetAttribute(wxT("prst"), wxEmptyString);
            if (prst == wxT("roundRect"))
            {
                // There doesn't seem to be a radius specified in the DOCX file, so guess one.
                boxAttr.GetTextBoxAttr().SetCornerRadius(wxTextAttrDimension(20, wxTEXT_ATTR_UNITS_TENTHS_MM));

                /*
                    <wps:spPr bwMode="auto">
					    <a:xfrm>
						    <a:off x="1181100" y="6105525"/>
						    <a:ext cx="5410200" cy="1024890"/>
					    </a:xfrm>
					    <a:prstGeom prst="roundRect">
						    <a:avLst>
							    <a:gd name="adj" fmla="val 3532"/>
						    </a:avLst>
					    </a:prstGeom>

                    Small value when radius is very small: 3532
                    Large value: 50000
                    Not so large value: 36184
                    Default value: not present

                    This value does not depend on the size of the rectangle - it's the same whether we shrink
                    or expand the rectangle size. However the radius may shrink. So the radius is relative to
                    the size of the rectangle even, if if the fmla value isn't.

                    So, let's say that 50000 is the largest value representing half of the smallest dimension
                    of the rectangle. So radius in cm = value * (smallest dim/2) / 50000
                */
                wxXmlNode* avList = FindChildNode(wxT("a:avLst"), geometry);
                if (avList)
                {
                    wxXmlNode* gd = avList->GetChildren();
                    while (gd)
                    {
                        if (gd->GetAttribute(wxT("name"), wxEmptyString) == wxT("adj"))
                        {
                            if (gd->HasAttribute(wxT("fmla")))
                            {
                                wxString fmla = gd->GetAttribute(wxT("fmla"), wxEmptyString);
                                if (!fmla.IsEmpty() && fmla.Find(wxT("val ")) == 0)
                                {
                                    long val = wxAtoi(fmla.AfterFirst(wxT(' ')));
                                    if (val > 0)
                                    {
                                        if (width.IsValid() && height.IsValid() &&
                                            width.GetUnits() == height.GetUnits() &&
                                            width.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE &&
                                            height.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
                                        {
                                            long smallestDimension = width.GetValue() > height.GetValue() ? height.GetValue() : width.GetValue();
                                            long radius = long((double(smallestDimension) / 2.0) * double(val) / 50000);
                                            if (radius > 0)
                                                boxAttr.GetTextBoxAttr().SetCornerRadius(wxTextAttrDimension(radius, width.GetUnits()));
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        gd = gd->GetNext();
                    }
                }
            }
        }
        
        wxXmlNode* solidFill = FindChildNode(wxT("a:solidFill"), shapePropertiesNode);
        if (solidFill)
        {
            backgroundColour = GetSolidFillColour(solidFill);
            if (backgroundColour.IsOk())
                boxAttr.SetBackgroundColour(backgroundColour);
        }

        wxXmlNode* line = FindChildNode(wxT("a:ln"), shapePropertiesNode);
        if (line)
            ParseLine(line, boxAttr);

#if wxRICHTEXT_USE_SHADOW
        wxXmlNode* effectLst = FindChildNode(wxT("a:effectLst"), shapePropertiesNode);
        if (effectLst)
        {
            ParseBoxEffects(effectLst, boxAttr);
        }
#endif
    }

    wxXmlNode* bodyPr = FindChildNode(wxT("wps:bodyPr"), wspNode);
    if (bodyPr)
    {
        // Various properties which we may not be able to deal with. Perhaps wrap can be used
        // to determine whether it's floating or not.
        // Do all margins in a text box apply within the box? Probably. What about box padding?
        // lIns = left inset? Assume so.
        // <wps:bodyPr rot="0" vert="horz" wrap="square" lIns="91440" tIns="45720" rIns="91440" bIns="45720" anchor="t" anchorCtr="0">
        boxAttr.GetTextBoxAttr().GetPadding().GetLeft() = GetDimension(bodyPr, wxT("lIns"), wxT("emu"));
        boxAttr.GetTextBoxAttr().GetPadding().GetTop() = GetDimension(bodyPr, wxT("tIns"), wxT("emu"));
        boxAttr.GetTextBoxAttr().GetPadding().GetRight() = GetDimension(bodyPr, wxT("rIns"), wxT("emu"));
        boxAttr.GetTextBoxAttr().GetPadding().GetBottom() = GetDimension(bodyPr, wxT("bIns"), wxT("emu"));
    }

    if (!border.IsDefault())
    {
        boxAttr.GetTextBoxAttr().GetBorder().GetLeft() = border;
        boxAttr.GetTextBoxAttr().GetBorder().GetTop() = border;
        boxAttr.GetTextBoxAttr().GetBorder().GetRight() = border;
        boxAttr.GetTextBoxAttr().GetBorder().GetBottom() = border;
    }

    box->GetAttributes() = boxAttr;
    //para->AppendChild(box);

    wxRichTextCompositeObject* p = box;

    // CHECK that not having a parent at this point is OK: TEST with text boxes
    WriteDOCXChildren(contentNode, & p, 2);

    return box;
}

// Parse an object group, if it exists
bool wxRichTextDOCXHandler::ParseObjectGroup(const wxXmlNode* drawingNode, wxRichTextCompositeObject** parentPtr)
{
    // A text box uses this structure:
    // w:drawing
    //   wp:inline/wp:anchor
    //     a:graphic
    //       a:graphicData
    //         wps:wsp
    //           wps:spPr - shape properties including a:solidFill
    //           wps:txbx
    //             w:txbxContent
    //               w:p - finally, paragraphs.
    // node is the w:drawing element.

    // Also when grouped:
    //       a:graphicData
    //         wpg:wgp
    //           wps:wsp
    //             wps:spPr - shape properties including a:solidFill
    //             wps:txbx
    //               w:txbxContent
    //                 w:p - finally, paragraphs.

    // Units: EMUs. Yet another unit.
    // http://startbigthinksmall.wordpress.com/2010/01/04/points-inches-and-emus-measuring-units-in-office-open-xml/
    // One inch equates to 914400 EMUs and a centimeter is 360000.

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
    wxASSERT(para != NULL);
    if (!para)
    {
        return false;
    }

    wxXmlNode* inlineNode = FindChildNode(wxT("wp:inline"), drawingNode);
    wxXmlNode* anchorNode = FindChildNode(wxT("wp:anchor"), drawingNode);
    wxXmlNode* inlineOrAnchorNode = inlineNode;
    if (!inlineOrAnchorNode)
        inlineOrAnchorNode = anchorNode;

    if (!inlineOrAnchorNode)
        return false;

    wxXmlNode* graphicNode = FindChildNode(wxT("a:graphic"), inlineOrAnchorNode);
    if (!graphicNode)
        return false;

    wxXmlNode* graphicDataNode = FindChildNode(wxT("a:graphicData"), graphicNode);
    if (!graphicDataNode)
        return false;

    wxXmlNode* groupNode = FindChildNode(wxT("wpg:wgp"), graphicDataNode);
    if (!groupNode)
        return false;

    bool addNewParagraph = false;
    wxRichTextAttr outerBoxAttr;
    if (GetBuffer(parent))
        outerBoxAttr = GetBuffer(parent)->GetBasicStyle();
    outerBoxAttr.GetTextBoxAttr().GetMargins().Reset();

    wxRichTextAttr originalParaAttr = para->GetAttributes();
    ParseCommonAnchorAttributes(anchorNode, outerBoxAttr, parentPtr, addNewParagraph);
    wxRichTextBox* outerBox = new wxRichTextBox;

    wxRichTextProperties nonVisualProperties;
    if (inlineOrAnchorNode)
    {
        wxXmlNode* docPrNode = FindChildNode(wxT("wp:docPr"), inlineOrAnchorNode);
        if (docPrNode)
        {
            // So far, just detect any link
            ParseNonVisualObjectProperties(docPrNode, nonVisualProperties);
        }
    }

    outerBox->SetAttributes(outerBoxAttr);

    // Create paragraph object for the outer box.
    // Or use current paragraph?
    if (!para)
    {
        para = new wxRichTextParagraph(parent);
        para->GetAttributes().SetParagraphStyleName(originalParaAttr.GetParagraphStyleName());
        parent->AppendChild(para);
    }
    para->AppendChild(outerBox);

    wxXmlNode* groupChildNode = groupNode->GetChildren();
    while (groupChildNode)
    {
        if (groupChildNode->GetName() == wxT("wps:wsp"))
        {
            wxXmlNode* wspNode = groupChildNode;
            wxRichTextAttr boxAttr;
            wxRichTextProperties thisNonVisualProperties;

            // Separate paragraph inside the outer box for each element of the group
            wxRichTextParagraph* groupElementParagraph = new wxRichTextParagraph(outerBox);
            groupElementParagraph->GetAttributes().SetParagraphStyleName(originalParaAttr.GetParagraphStyleName());
            outerBox->AppendChild(groupElementParagraph);

            (* parentPtr) = groupElementParagraph;

            wxRichTextBox* box = ParseTextBoxDetails(wspNode, parentPtr, boxAttr, thisNonVisualProperties);
            if (box)
                groupElementParagraph->AppendChild(box);
        }
        else if (groupChildNode->GetName() == wxT("pic:pic"))
        {
            wxXmlNode* picNode = groupChildNode;
            wxRichTextAttr imageAttr;
            wxRichTextProperties thisNonVisualProperties;

            // Separate paragraph inside the outer box for each element of the group
            wxRichTextParagraph* groupElementParagraph = new wxRichTextParagraph(outerBox);
            groupElementParagraph->GetAttributes().SetParagraphStyleName(originalParaAttr.GetParagraphStyleName());
            outerBox->AppendChild(groupElementParagraph);

            (* parentPtr) = groupElementParagraph;

            wxRichTextObject* image = ParseImageDrawingDetails(picNode, parentPtr, imageAttr, thisNonVisualProperties);
            if (image)
                groupElementParagraph->AppendChild(image);
        }
        groupChildNode = groupChildNode->GetNext();
    }

    // Start a new paragraph
    wxRichTextParagraph* newPara = new wxRichTextParagraph;
    newPara->GetAttributes() = originalParaAttr;

    // Start a new paragraph for any further text after this box.
    wxRichTextCompositeObject* pc = wxDynamicCast(para->GetParent(), wxRichTextCompositeObject);
    pc->AppendChild(newPara);
    (* parentPtr) = newPara;

    return true;
}


// Parse shadow, etc.
/*
  Shadow

  Under <wps:spPr>:

  <a:effectLst>
	<a:outerShdw blurRad="50800" dist="38100" dir="13500000" algn="br" rotWithShape="0">
		<a:prstClr val="black">
			<a:alpha val="40000"/>
		</a:prstClr>
	</a:outerShdw>
  </a:effectLst>

  See:
  http://www.officeopenxml.com/drwSp-effects.php
*/
bool wxRichTextDOCXHandler::ParseBoxEffects(wxXmlNode*effectLst, wxRichTextAttr& boxAttr)
{
#if wxRICHTEXT_USE_SHADOW
    wxXmlNode* shadowNode = FindChildNode(wxT("a:outerShdw"), effectLst);
    if (shadowNode)
    {
        wxTextAttrDimension& width = boxAttr.GetTextBoxAttr().GetWidth();
        wxTextAttrDimension& height = boxAttr.GetTextBoxAttr().GetHeight();

        wxTextAttrDimension blur = GetDimension(shadowNode, wxT("blurRad"), wxT("emu"));
        wxTextAttrDimension dist = GetDimension(shadowNode, wxT("dist"), wxT("emu"));
        wxString alignment = shadowNode->GetAttribute(wxT("algn"), wxEmptyString);
        long dir = wxAtol(shadowNode->GetAttribute(wxT("dir"), wxEmptyString));
        long szX = wxAtol(shadowNode->GetAttribute(wxT("sx"), wxEmptyString));
        //long szY = wxAtol(shadowNode->GetAttribute(wxT("sy"), wxEmptyString));
        double angleRadians = 2*M_PI * dir/21600000.0;

        long x = (long)(float(dist.GetValue()) * cos(angleRadians) + 0.5);
        long y = (long)(float(dist.GetValue()) * sin(angleRadians) + 0.5);

        wxTextAttrShadow& shadow = boxAttr.GetTextBoxAttr().GetShadow();
        shadow.SetBlurDistance(blur);

        wxTextAttrUnits units = dist.GetUnits();
        if (units == 0)
            units = wxTEXT_ATTR_UNITS_TENTHS_MM;

        shadow.SetOffsetX(wxTextAttrDimension(x, units));
        shadow.SetOffsetY(wxTextAttrDimension(y, units));

        if (szX != 0 && width.IsValid() && width.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            // The sx value is a percentage, so use this to calculate the spread (extra shadow size).
            float proportion = (((szX / 1000.0) - 100.0) / 100.0);
            shadow.SetSpread(wxTextAttrDimension(width.GetValue() * proportion, width.GetUnits()));
        }

        shadow.SetValid(true);

        // set the relevant margin(s) based on position and spread
        if (width.IsValid() && height.IsValid() &&
            width.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && height.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            RichTextUtilities::SetMarginsForShadow(boxAttr);
        }

        // These are actually irrelevant.
#if 0
        if (alignment == wxT("b")) // bottom
        {
            shadow.SetOffsetX(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
            shadow.SetOffsetY(dist);
        }
        else if (alignment == wxT("bl")) // bottom left
        {
            shadow.SetOffsetX(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
            shadow.SetOffsetY(dist);
        }
        else if (alignment == wxT("br")) // bottom right
        {
            shadow.SetOffsetX(dist);
            shadow.SetOffsetY(dist);
        }
        else if (alignment == wxT("ctr")) // centre
        {
            // Not sure about this
            shadow.SetOffsetX(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
            shadow.SetOffsetY(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
            shadow.SetSpread(dist);
        }
        else if (alignment == wxT("l")) // left
        {
            shadow.SetOffsetX(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
            shadow.SetOffsetY(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
        }
        else if (alignment == wxT("r")) // right
        {
            shadow.SetOffsetX(dist);
            shadow.SetOffsetY(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
        }
        else if (alignment == wxT("t")) // top
        {
            shadow.SetOffsetX(wxTextAttrDimension(0, wxTEXT_ATTR_UNITS_TENTHS_MM));
            shadow.SetOffsetY(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
        }
        else if (alignment == wxT("tl")) // top left
        {
            shadow.SetOffsetX(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
            shadow.SetOffsetY(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
        }
        else if (alignment == wxT("tr")) // top right
        {
            shadow.SetOffsetX(dist);
            shadow.SetOffsetY(wxTextAttrDimension(- dist.GetValue(), dist.GetUnits()));
        }
#endif

        wxXmlNode* rgbNode = FindChildNode(wxT("a:srgbClr"), shadowNode);
        wxXmlNode* presetNode = FindChildNode(wxT("a:prstClr"), shadowNode);
        if (rgbNode)
        {
            wxString rgb = wxString(wxT("#")) + shadowNode->GetAttribute(wxT("val"), wxEmptyString);
            wxString alpha = FindChildAttributeValue(wxT("a:alpha"), wxT("val"), rgbNode);
            shadow.SetColour(wxColour(rgb));

            if (!alpha.IsEmpty())
                shadow.SetOpacity(wxTextAttrDimension(wxAtol(alpha)/1000, wxTEXT_ATTR_UNITS_PERCENTAGE));
        }
        if (presetNode)
        {
            wxString preset = shadowNode->GetAttribute(wxT("val"), wxEmptyString);
            wxString alpha = FindChildAttributeValue(wxT("a:alpha"), wxT("val"), presetNode);
            shadow.SetColour(wxColour(preset));

            if (!alpha.IsEmpty())
                shadow.SetOpacity(wxTextAttrDimension(wxAtol(alpha)/1000, wxTEXT_ATTR_UNITS_PERCENTAGE));
        }
    }
#endif
    return true;
}

// Reset attributes that are zero and shouldn't be
void wxRichTextDOCXHandler::ResetBadAttributes(wxRichTextAttr& attr)
{
    if (attr.GetTextBoxAttr().GetWidth().IsValid() && attr.GetTextBoxAttr().GetWidth().GetValue() == 0)
    {
        attr.GetTextBoxAttr().GetWidth().Reset();
    }
    if (attr.GetTextBoxAttr().GetHeight().IsValid() && attr.GetTextBoxAttr().GetHeight().GetValue() == 0)
    {
        attr.GetTextBoxAttr().GetHeight().Reset();
    }
    if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue() == 0)
    {
        attr.GetTextBoxAttr().GetMaxSize().GetWidth().Reset();
    }
    if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue() == 
        0)
    {
        attr.GetTextBoxAttr().GetMaxSize().GetHeight().Reset();
    }
}


// Parse an image within a drawing element, returning true if it found one in the "w:drawing" node passed to it.
bool wxRichTextDOCXHandler::ParseImageDrawing(const wxXmlNode* const node, wxRichTextCompositeObject** parentPtr)
{
    // An image uses this structure:
    // w:drawing
    //   wp:inline/wp:anchor
    //     a:graphic
    //       a:graphicData
    //         pic:pic
    //           pic:nvPicPr
    //           pic:blipFill
    //           pic:spPr
    //             a:xfrm
    //             a:prstGeom
    //             a:effectLst
    //             a:ln
    // node is the w:drawing element.

    // 2023-02-11: Also might be grouped:
    //     a:graphic
    //       a:graphicData
    //         wpg:wgp
    //           pic:pic

    // Units: EMUs. Yet another unit.
    // http://startbigthinksmall.wordpress.com/2010/01/04/points-inches-and-emus-measuring-units-in-office-open-xml/
    // One inch equates to 914400 EMUs and a centimeter is 360000.

    if (!GetImportImages())
        return false;

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);

    wxXmlNode* inlineNode = FindChildNode(wxT("wp:inline"), node);
    wxXmlNode* anchorNode = FindChildNode(wxT("wp:anchor"), node);
    wxXmlNode* inlineOrAnchorNode = inlineNode;
    if (!inlineOrAnchorNode)
        inlineOrAnchorNode = anchorNode;

    if (!inlineOrAnchorNode)
        return false;

    wxXmlNode* graphicNode = FindChildNode(wxT("a:graphic"), inlineOrAnchorNode);
    if (!graphicNode)
        return false;

    wxXmlNode* graphicDataNode = FindChildNode(wxT("a:graphicData"), graphicNode);
    if (!graphicDataNode)
        return false;

    wxXmlNode* groupNode = FindChildNode(wxT("wpg:wgp"), graphicDataNode);

    wxXmlNode* picNode = FindChildNode(wxT("pic:pic"), graphicDataNode);

    // If not there, find in group
    if (!picNode && groupNode)
        picNode = FindChildNode(wxT("pic:pic"), groupNode);

    if (!picNode)
        return false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextProperties nonVisualProperties;
#endif

    if (inlineOrAnchorNode)
    {
        wxXmlNode* docPrNode = FindChildNode(wxT("wp:docPr"), inlineOrAnchorNode);
        if (docPrNode)
        {
            // So far, just detect any link
            ParseNonVisualObjectProperties(docPrNode
#ifdef wxHAVE_RICHTEXT2
                , nonVisualProperties
#endif
                );
        }
    }

    bool addNewParagraph = false;
    wxRichTextAttr attr;
    wxRichTextAttr originalParaAttr = para->GetAttributes();
    ParseCommonAnchorAttributes(anchorNode, attr, parentPtr, addNewParagraph);

    if (inlineOrAnchorNode)
    {
        wxXmlNode* docPrNode = FindChildNode(wxT("wp:docPr"), inlineOrAnchorNode);
        if (docPrNode)
        {
            // So far, just detect any link
            ParseNonVisualObjectProperties(docPrNode
#ifdef wxHAVE_RICHTEXT2
                , nonVisualProperties
#endif
                );
        }
    }

    wxRichTextObject* newImage = ParseImageDrawingDetails(picNode, parentPtr, attr, nonVisualProperties);

    if (newImage)
    {
        wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );
        parent->AppendChild(newImage);
    }

    if (addNewParagraph && para->GetParent())
    {
        wxRichTextParagraph* newPara = new wxRichTextParagraph;
        newPara->GetAttributes() = originalParaAttr;

        // Start a new paragraph for any further text after this image.
        wxRichTextCompositeObject* pc = wxDynamicCast(para->GetParent(), wxRichTextCompositeObject);
        pc->AppendChild(newPara);
        (* parentPtr) = newPara;
    }

    // Retuns true if an image was parsed at all, not whether it was loaded successfully.
    return newImage != NULL;
}

// Parse an image within a drawing element, returning the image object
wxRichTextObject* wxRichTextDOCXHandler::ParseImageDrawingDetails(const wxXmlNode* picNode, wxRichTextCompositeObject** parentPtr, wxRichTextAttr& attr, wxRichTextProperties& nonVisualProperties)
{
    // An image uses this structure:
    // w:drawing
    //   wp:inline/wp:anchor
    //     a:graphic
    //       a:graphicData
    //         pic:pic
    //           pic:nvPicPr
    //           pic:blipFill
    //           pic:spPr
    //             a:xfrm
    //             a:prstGeom
    //             a:effectLst
    //             a:ln
    // node is the w:drawing element.

    // 2023-02-11: Also might be grouped:
    //     a:graphic
    //       a:graphicData
    //         wpg:wgp
    //           pic:pic

    // Units: EMUs. Yet another unit.
    // http://startbigthinksmall.wordpress.com/2010/01/04/points-inches-and-emus-measuring-units-in-office-open-xml/
    // One inch equates to 914400 EMUs and a centimeter is 360000.

    if (!GetImportImages())
        return NULL;

    if (!picNode)
        return NULL;

    wxRichTextObject* newImage = NULL;

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

#if 0
    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);

    wxXmlNode* inlineNode = FindChildNode(wxT("wp:inline"), node);
    wxXmlNode* anchorNode = FindChildNode(wxT("wp:anchor"), node);
    wxXmlNode* inlineOrAnchorNode = inlineNode;
    if (!inlineOrAnchorNode)
        inlineOrAnchorNode = anchorNode;

    if (!inlineOrAnchorNode)
        return NULL;
#endif

    if (!picNode)
        return NULL;

    // TODO: pic:nvPicPr, pic:spPr
    wxXmlNode* blipFill = FindChildNode(wxT("pic:blipFill"), picNode);
    if (!blipFill)
        return NULL;
    wxXmlNode* blip = FindChildNode(wxT("a:blip"), blipFill);
    if (!blip)
        return NULL;

    wxXmlNode* spPr = FindChildNode(wxT("pic:spPr"), picNode);
    
    // Find the size
    wxTextAttrDimension width, height, xOffset, yOffset;
    double rotation = 0.0;
    if (spPr)
    {
        wxXmlNode* xfrm = FindChildNode(wxT("a:xfrm"), spPr);
        if (xfrm)
        {
            wxString rotValue = xfrm->GetAttribute(wxT("rot"), wxEmptyString);
            // Convert to degrees
            rotation = double(wxAtol(rotValue)) / 60000.0;

            wxXmlNode* ext = FindChildNode(wxT("a:ext"), xfrm);
            if (ext && GetRespectSpecifiedImageSize())
            {
                width = GetDimension(ext, wxT("cx"), wxT("emu"));
                height = GetDimension(ext, wxT("cy"), wxT("emu"));
            }
            wxXmlNode* offset = FindChildNode(wxT("a:off"), xfrm);
            if (offset)
            {
                xOffset = GetDimension(offset, wxT("x"), wxT("emu"));
                yOffset = GetDimension(offset, wxT("y"), wxT("emu"));
            }
        }
    }

    if (width.IsValid())
        attr.GetTextBoxAttr().GetWidth() = width;
    if (height.IsValid())
        attr.GetTextBoxAttr().GetHeight() = height;

    if (spPr)
    {
        wxXmlNode* effectListNode = FindChildNode(wxT("a:effectLst"), spPr);
        if (effectListNode)
        {
            ParseBoxEffects(effectListNode, attr);
        }
    }

    // Find the srcRect for cropping, if any. The units are percent * 1000.
    wxXmlNode* srcRect = FindChildNode(wxT("a:srcRect"), blipFill);
    long srcLeft = 0, srcTop = 0, srcRight = 0, srcBottom = 0;
    bool cropImage = false;
    if (srcRect)
    {
        cropImage = true;

        if (srcRect->HasAttribute(wxT("l")))
            srcLeft = wxAtol(srcRect->GetAttribute(wxT("l"), wxEmptyString));
        if (srcRect->HasAttribute(wxT("t")))
            srcTop = wxAtol(srcRect->GetAttribute(wxT("t"), wxEmptyString));
        if (srcRect->HasAttribute(wxT("r")))
            srcRight = wxAtol(srcRect->GetAttribute(wxT("r"), wxEmptyString));
        if (srcRect->HasAttribute(wxT("b")))
            srcBottom = wxAtol(srcRect->GetAttribute(wxT("b"), wxEmptyString));
    }

    // Find the background colour and border, if any
    wxXmlNode* solidFill = FindChildNode(wxT("a:solidFill"), spPr);
    if (solidFill)
    {
        wxColour backgroundColour = GetSolidFillColour(solidFill);
        if (backgroundColour.IsOk())
            attr.SetBackgroundColour(backgroundColour);
    }

    wxXmlNode* line = FindChildNode(wxT("a:ln"), spPr);
    if (line)
        ParseLine(line, attr);

    wxString graphicName;

    bool isEmbed = false;
    bool isLink = false;
    wxString blipId;

    if (blip->HasAttribute(wxT("r:embed")))
    {
        isEmbed = true;
        blipId = blip->GetAttribute(wxT("r:embed"), wxEmptyString);
    }
    else if (blip->HasAttribute(wxT("r:link")))
    {
        isLink = true;
        blipId = blip->GetAttribute(wxT("r:link"), wxEmptyString);
    }

    wxString filename;
    wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + blipId);
    if (it != m_relationIdToTarget.end())
    {
        wxRichTextImageBlock imageBlock;
        bool loadedImage = false;
        wxString svgFilename;

        if (isEmbed)
        {
            filename = wxFileNameFromPath(it->second);
            int idx = m_imageNames.Index(filename);
            if (idx != -1)
            {
                if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                    return NULL;

                loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1);
            }
        }
        else if (isLink)
        {
            wxString originalFilename = it->second;
            filename = originalFilename;

            filename = FileUtilities::URLToNativePath(filename);
#if 0
            if (filename.Find(wxT("file://")) == 0)
            {
                wxFileName f = wxFileSystem::URLToFileName(filename);
                filename = f.GetFullPath();
            }
#endif

            if (!wxFileExists(filename))
            {
                wxASSERT(!GetSourceFilename().IsEmpty());
                wxString f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
                if (wxFileExists(f))
                    filename = f;
                else
                {
                    f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + filename;
                    if (wxFileExists(f))
                        filename = f;
                }
            }

            if (wxFileExists(filename))
            {
                if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                    return NULL;

                loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1, true /* load directly */);
            }
            else
                Log(wxString::Format(_("Sorry, could not find linked image file %s."), filename.c_str()));
        }

        if (rotation != 0.0)
        {
            if (loadedImage && imageBlock.IsOk())
            {
                // Recognise 3 main angles of rotation
                if (rotation == 90.0 || rotation == 180.0 || rotation == 270.0)
                {
                    int rotationCount = int((rotation / 90.0) + 0.5);
                    int i;
                    wxImage image;
                    if (imageBlock.Load(image))
                    {
                        for (i = 0; i < rotationCount; i++)
                            image = image.Rotate90();
                        imageBlock.MakeImageBlock(image, imageBlock.GetImageType());

                        if (rotation == 90.0 || rotation == 270.0)
                        {
                            if (attr.GetTextBoxAttr().GetWidth().IsValid() && attr.GetTextBoxAttr().GetHeight().IsValid())
                            {
                                wxTextAttrDimension width = attr.GetTextBoxAttr().GetWidth();
                                attr.GetTextBoxAttr().GetWidth() = attr.GetTextBoxAttr().GetHeight();
                                attr.GetTextBoxAttr().GetHeight() = width;
                            }
                        }
                    }
                }
            }
        }

        if (cropImage && loadedImage && imageBlock.IsOk())
        {
            wxImage image;
            if (imageBlock.Load(image))
            {
                int w = image.GetWidth();
                int h = image.GetHeight();

                // These are the pixels to crop from the respective part of the image.
                int cropLeft = 0, cropTop = 0, cropRight = 0, cropBottom = 0;
                wxRect cropRect;
                if (srcLeft > 0)
                    cropLeft = (int) (double(w) * double(srcLeft)/100000.0);
                if (srcRight > 0)
                    cropRight = (int) (double(w) * double(srcRight)/100000.0);
                if (srcTop > 0)
                    cropTop = (int) (double(h) * double(srcTop)/100000.0);
                if (srcBottom > 0)
                    cropBottom = (int) (double(h) * double(srcBottom)/100000.0);

                cropRect.x = cropLeft;
                cropRect.y = cropTop;
                cropRect.width = w - cropRight - cropLeft;
                cropRect.height = h - cropBottom - cropTop;

                image = image.GetSubImage(cropRect);
                if (image.IsOk())
                {
                    wxBitmapType imageType = imageBlock.GetImageType();
                    // Work around a problem saving TIFFs due to unseekable streams
                    if (imageType == wxBITMAP_TYPE_TIF)
                        imageType = wxBITMAP_TYPE_PNG;
                    imageBlock.Clear();
                    imageBlock.MakeImageBlock(image, imageType);
                }
            }
        }

        // TODO: if svg file exists, make a drawing object. Possibly even if we have no bitmap.

        if (!loadedImage)
        {
            // Do nothing
        }
        else if (loadedImage)
        {
            bool processed = false;
            if (!svgFilename.IsEmpty() && wxFileExists(svgFilename) && GetImportVectorImagesAsDrawings())
            {
                wxRichTextSpecialObjectTemplate* drawingTempl = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object"));
                if (drawingTempl)
                {
                    wxRichTextImageField* field = new wxRichTextImageField;

                    wxRichTextDrawingInfo imageInfo;
                    if (imageBlock.IsOk())
                        imageInfo.m_imageBlock = imageBlock;
                    imageInfo.m_attr = attr;
                    imageInfo.m_svgContent = LoadTextFile(svgFilename);
                    imageInfo.m_showImage = imageInfo.m_imageBlock.IsOk();
                    imageInfo.m_tag = wxT("drawing");
                    imageInfo.m_name = graphicName;
                    imageInfo.m_altText = nonVisualProperties.GetPropertyString(wxT("Description"));
                    imageInfo.m_title = nonVisualProperties.GetPropertyString(wxT("Title"));

                    ApplyCurrentURL(parent, field, attr);
                    imageInfo.m_attr = field->GetAttributes();
                    field->SetAttributes(wxRichTextAttr());

                    field->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));

                    imageInfo.CopyTo(field);

#if 0
                    // Set title - no field in image info for this
                    if (!nonVisualProperties.GetPropertyString(wxT("Title")).IsEmpty())
                        field->GetProperties().SetProperty(wxT("Title"), nonVisualProperties.GetPropertyString(wxT("Title")));
#endif

                    field->UpdateAttributesForKindOfContent();

#if 0
                    wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                    parent->AppendChild(field);
#endif
                    newImage = field;

                    processed = true;
                }
            }

            if (!processed)
            {
                wxRichTextImage* rti = new wxRichTextImage(imageBlock);

                if (rti)
                {
                    rti->SetAttributes(attr);
#ifdef wxHAVE_RICHTEXT2
                    if (!filename.IsEmpty() /* && wxImageBlock::DetermineImageType(filename) != -1 */)
                    {
                        // Avoid clash with Jutoh output, if name starts with "image"
                        wxString fname(wxFileNameFromPath(filename));
                        FileUtilities::StripExtension(fname);
                        if (fname.Find(wxT("image")) == 0)
                            fname = wxString(wxT("imported-")) + fname;
                        rti->GetProperties().SetProperty(wxT("Name"), fname);
                    }
#endif
                    if (!nonVisualProperties.GetPropertyString(wxT("Title")).IsEmpty())
                        rti->GetProperties().SetProperty(wxT("Title"), nonVisualProperties.GetPropertyString(wxT("Title")));
                    if (!nonVisualProperties.GetPropertyString(wxT("Description")).IsEmpty())
                        rti->GetProperties().SetProperty(wxT("Alt"), nonVisualProperties.GetPropertyString(wxT("Description")));

                    ApplyCurrentURL(parent, rti, rti->GetAttributes());
#if 0
                    wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );
                    parent->AppendChild(rti);
#endif
                    newImage = rti;
                }
            }
        }

        if (!svgFilename.IsEmpty())
            wxRemoveFile(svgFilename);
    }

    // TODO in parent code
#if 0
    if (addNewParagraph && para->GetParent())
    {
        wxRichTextParagraph* newPara = new wxRichTextParagraph;
        newPara->GetAttributes() = originalParaAttr;

        // Start a new paragraph for any further text after this image.
        wxRichTextCompositeObject* pc = wxDynamicCast(para->GetParent(), wxRichTextCompositeObject);
        pc->AppendChild(newPara);
        (* parentPtr) = newPara;
    }
#endif

    return newImage;
}

// Parse attributes common to images and text boxes, sorting out floating mode, padding, alignment, etc.
bool wxRichTextDOCXHandler::ParseCommonAnchorAttributes(wxXmlNode* anchorNode, wxRichTextAttr& attr, wxRichTextCompositeObject** parentPtr, bool& addNewParagraph)
{
    addNewParagraph = false;

    wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;
    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);

    if (anchorNode)
    {
        wxTextAttrDimension distT = GetDimension(anchorNode, wxT("distT"), wxT("emu"));
        wxTextAttrDimension distB = GetDimension(anchorNode, wxT("distB"), wxT("emu"));
        wxTextAttrDimension distL = GetDimension(anchorNode, wxT("distL"), wxT("emu"));
        wxTextAttrDimension distR = GetDimension(anchorNode, wxT("distR"), wxT("emu"));
        if (distT.IsValid())
            attr.GetTextBoxAttr().GetPadding().GetTop() = distT;
        if (distB.IsValid())
            attr.GetTextBoxAttr().GetPadding().GetBottom() = distB;
        if (distL.IsValid())
            attr.GetTextBoxAttr().GetPadding().GetLeft() = distL;
        if (distR.IsValid())
            attr.GetTextBoxAttr().GetPadding().GetRight() = distR;

        bool isFloating = false;
        bool isCentred = false;

        wxXmlNode* positionHNode = FindChildNode(wxT("wp:positionH"), anchorNode);
        if (positionHNode)
        {
            wxXmlNode* alignNode = FindChildNode(wxT("wp:align"), positionHNode);
            if (alignNode)
            {
                wxString alignment = GetNodeContent(alignNode).Lower();
                if (alignment == wxT("right"))
                {
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
                    isFloating = true;
                }
                else if (alignment == wxT("left"))
                {
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                    isFloating = true;
                }
                else if (alignment == wxT("center"))
                {
                    isCentred = true;
                }
            }
        }

        if (isCentred && para)
        {
            // Assign a centred paragraph style to the parent
            wxString paraStyle = para->GetAttributes().GetParagraphStyleName();
            if (!paraStyle.IsEmpty())
            {
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(paraStyle);
                if (def)
                {
                    wxRichTextAttr combinedAttr = m_fastStyleSheet.GetStyleMergedWithBase(def);
                    if (!(combinedAttr.HasAlignment() && combinedAttr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE &&
                          (!combinedAttr.HasLeftIndent() || (combinedAttr.GetLeftIndent() == 0 && combinedAttr.GetLeftSubIndent() == 0)) &&
                          (!combinedAttr.HasRightIndent() || (combinedAttr.GetRightIndent() == 0))))
                    {
                        wxRichTextAttr attr = def->GetStyle();
                        if (combinedAttr.HasLeftIndent())
                            attr.SetLeftIndent(0, 0);
                        if (combinedAttr.HasRightIndent())
                            attr.SetRightIndent(0);
                        if (!combinedAttr.HasAlignment() || (combinedAttr.GetAlignment() != wxTEXT_ALIGNMENT_CENTRE))
                            attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);

                        attr.SetParagraphStyleName(wxEmptyString);
                        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                        wxString baseStyle = def->GetBaseStyle();

                        bool createdNewStyle;
                        wxAutomaticStylesHelper helper;
                        wxRichTextParagraphStyleDefinition* newDef = helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), attr, baseStyle, createdNewStyle);
                        if (newDef)
                        {
                            m_fastStyleSheet.AddParagraphStyle(newDef);
                            para->GetAttributes().SetParagraphStyleName(newDef->GetName());
                        }

                        addNewParagraph = true;
                    }
                }
            }
        }

        // 2017-01-12
        if (!isFloating && !isCentred)
        {
            wxXmlNode* wrapSquareNode = FindChildNode(wxT("wp:wrapSquare"), anchorNode);
            wxXmlNode* wrapTightNode = FindChildNode(wxT("wp:wrapTight"), anchorNode);
            wxXmlNode* wrapThroughNode = FindChildNode(wxT("wp:wrapThrough"), anchorNode);
            wxXmlNode* wrapTopAndBottomNode = FindChildNode(wxT("wp:wrapTopAndBottom"), anchorNode);
            wxXmlNode* wrapNoneNode = FindChildNode(wxT("wp:wrapNone"), anchorNode);

            wxUnusedVar(wrapThroughNode);
            wxUnusedVar(wrapTopAndBottomNode);
            wxUnusedVar(wrapNoneNode);

            // Only make it floating if specific criteria are met
            if (wrapSquareNode || wrapTightNode)
            {
                wxXmlNode* n = wrapSquareNode;
                if (!n)
                    n = wrapTightNode;
                wxString wrapMode = n->GetAttribute(wxT("wrapText"), wxEmptyString);

                if (wrapMode == wxT("left"))
                {
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
                    isFloating = true;
                }
                // Approximate bothSides/largest by floating left
                else if (wrapMode == wxT("right") || wrapMode == wxT("bothSides") || wrapMode == wxT("largest"))
                {
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                    isFloating = true;
                }
            }
        }

        wxXmlNode* positionVNode = FindChildNode(wxT("wp:positionV"), anchorNode);
        if (positionVNode && isFloating && GetImportRelativePositions())
        {
            if (positionVNode->GetAttribute(wxT("relativeFrom"), wxEmptyString) == wxT("paragraph"))
            {
                wxXmlNode* offsetNode = FindChildNode(wxT("wp:posOffset"), positionVNode);
                if (offsetNode)
                {
                    wxTextAttrDimension dimOffset = GetDimension(GetNodeContent(offsetNode), wxT("emu"));
                    // Don't allow negative offsets since it could mess up layout
                    if (dimOffset.IsValid() && dimOffset.GetValue() > 0)
                    {
                        dimOffset.SetPosition(wxTEXT_BOX_ATTR_POSITION_RELATIVE);
                        attr.GetTextBoxAttr().GetPosition().GetTop() = dimOffset;
                    }
                }
            }
        }
    }

    return true;
}

/// Parse a line (a:ln) element
bool wxRichTextDOCXHandler::ParseLine(wxXmlNode* line, wxRichTextAttr& attr)
{
    if (line && !FindChildNode(wxT("a:noFill"), line))
    {
        wxTextAttrBorder border;
        if (line->HasAttribute(wxT("w")))
            border.SetWidth(GetDimension(line, wxT("w"), wxT("emu")));
        else
            // Assume a default
            border.SetWidth(wxTextAttrDimension(1, wxTEXT_ATTR_UNITS_POINTS));

        if (border.GetWidth().GetValue() > 0)
        {
            int lineType = wxTEXT_BOX_ATTR_BORDER_SOLID;
            wxXmlNode* lineTypeNode = FindChildNode(wxT("a:prstDash"), line);
            if (lineTypeNode)
            {
                wxString typeStr = lineTypeNode->GetAttribute(wxT("val"), wxEmptyString);
                if (typeStr == wxT("dash") || typeStr == wxT("dashDot") ||
                    typeStr == wxT("lgDash") || typeStr == wxT("lgDashDot") || typeStr == wxT("lgDashDotDot") ||
                    typeStr == wxT("sysDash") || typeStr == wxT("sysDashDot") || typeStr == wxT("sysDashDotDot"))
                {
                    lineType = wxTEXT_BOX_ATTR_BORDER_DASHED;
                }
                else if (typeStr == wxT("dot") || typeStr == wxT("sysDot"))
                    lineType = wxTEXT_BOX_ATTR_BORDER_DOTTED;
                else if (typeStr == wxT("solid"))
                    lineType = wxTEXT_BOX_ATTR_BORDER_SOLID;
            }
            border.SetStyle(lineType);
        }

        wxXmlNode* solidFill = FindChildNode(wxT("a:solidFill"), line);
        if (solidFill)
        {
            wxColour borderColour = GetSolidFillColour(solidFill);
            if (borderColour.IsOk())
                border.SetColour(borderColour);
        }

        if (!border.IsDefault())
        {
            attr.GetTextBoxAttr().GetBorder().GetLeft() = border;
            attr.GetTextBoxAttr().GetBorder().GetTop() = border;
            attr.GetTextBoxAttr().GetBorder().GetRight() = border;
            attr.GetTextBoxAttr().GetBorder().GetBottom() = border;
        }
    }
    return true;
}

#endif
    // wxHAVE_RICHTEXT2

// Parse settings.xml
bool wxRichTextDOCXHandler::ParseSettingsXML(wxXmlNode* rootNode)
{
    wxXmlNode* node = FindChildNode(wxT("w:mirrorMargins"), rootNode);
    if (node)
        GetDocumentProperties().m_mirrorMargins = (!node->HasAttribute(wxT("w:val")) || node->GetAttribute(wxT("w:val"), wxEmptyString) == wxT("true"));
    else
        GetDocumentProperties().m_mirrorMargins = false;

    return true;
}

// Gets the colour either from a RGB value or from a theme
wxColour wxRichTextDOCXHandler::GetSolidFillColour(wxXmlNode* solidFill)
{
    wxColour colour;
    wxXmlNode* rgbClr = FindChildNode(wxT("a:srgbClr"), solidFill);
    wxXmlNode* hslClr = FindChildNode(wxT("a:hslClr"), solidFill);
    wxXmlNode* schemeClr = FindChildNode(wxT("a:schemeClr"), solidFill);
    wxXmlNode* presetClr = FindChildNode(wxT("a:prstClr"), solidFill);
 
    if (rgbClr)
    {
        colour = wxColour(wxString(wxT("#")) + rgbClr->GetAttribute(wxT("val"), wxEmptyString));
    }
    else if (hslClr)
    {
        // hue is an 'angle', sat and lum are percentages with % sign or 1000 * percentage.
        // Hue in wxRGBToHSL is an angle between 0 and 360.
        // Office ST_PositiveFixedAngle is specified in 60000ths of a degree.

        // <a:solidFill>
        // <a:hslClr hue="14400000" sat="100%" lum="50%">
        // </a:solidFill>
        // <a:solidFill>
        // <a:hslClr hue="0" sat="100%" lum="50%">
        // <a:hue val="14400000"/>
        // <a:hslClr/>
        // </a:solidFill>

        wxString hueStr, satStr, lumStr;
        int hue = 0, sat = 0, lum = 0;

        if (hslClr->HasAttribute(wxT("hue")))
            hueStr = hslClr->GetAttribute(wxT("hue"), wxEmptyString);
        else
        {
            wxXmlNode* hueNode = FindChildNode(wxT("a:hue"), hslClr);
            if (hueNode)
                hueStr = hueNode->GetAttribute(wxT("val"), wxEmptyString);
        }

        if (hslClr->HasAttribute(wxT("sat")))
            satStr = hslClr->GetAttribute(wxT("sat"), wxEmptyString);
        else
        {
            wxXmlNode* satNode = FindChildNode(wxT("a:sat"), hslClr);
            if (satNode)
                satStr = satNode->GetAttribute(wxT("val"), wxEmptyString);
        }

        if (hslClr->HasAttribute(wxT("lum")))
            lumStr = hslClr->GetAttribute(wxT("lum"), wxEmptyString);
        else
        {
            wxXmlNode* lumNode = FindChildNode(wxT("a:lum"), hslClr);
            if (lumNode)
                lumStr = lumNode->GetAttribute(wxT("val"), wxEmptyString);
        }

        if (!hueStr.IsEmpty() && !satStr.IsEmpty() && !lumStr.IsEmpty())
        {
            hue = (int) (wxAtol(hueStr)/(long)60000);

            if (satStr.Find(wxT("%")) != wxNOT_FOUND)
                sat = wxAtoi(satStr);
            else
                sat = wxAtoi(satStr) / 1000;

            if (lumStr.Find(wxT("%")) != wxNOT_FOUND)
                lum = wxAtoi(lumStr);
            else
                lum = wxAtoi(lumStr) / 1000;

            wxRGBToHSL rgbToHSL(hue, sat, lum);

            colour = rgbToHSL.GetColour();
        }
    }
    else if (presetClr)
    {
        // TODO, maybe
    }
    else if (schemeClr)
    {
        wxString accentValue = schemeClr->GetAttribute(wxT("val"), wxEmptyString);
        colour = GetThemeAccentColour(wxT("Office"), accentValue);

        wxXmlNode* lumMod = FindChildNode(wxT("a:lumMod"), schemeClr);
        if (lumMod)
        {
            // Adjust the luminance
            // See: http://msdn.microsoft.com/en-us/library/dd560821(v=office.12).aspx
            int percent = wxAtoi(lumMod->GetAttribute(wxT("val"), wxEmptyString)) / 1000;

            // From datautils.h
            wxRGBToHSL rgbToHSL(colour);
            rgbToHSL.BrightenPercentage(percent);

            colour = rgbToHSL.GetColour();
        }
    }
    return colour;
}

// Gets the shade colour either from a RGB value or from a theme
wxColour wxRichTextDOCXHandler::GetShadeColour(wxXmlNode* shadeNode)
{
    wxString fillColor = shadeNode->GetAttribute(wxT("w:fill"), wxEmptyString);
    wxString themeFill = shadeNode->GetAttribute(wxT("w:themeFill"), wxEmptyString);
    wxString themeFillTint = shadeNode->GetAttribute(wxT("w:themeFillTint"), wxEmptyString);
    wxString themeFillShade = shadeNode->GetAttribute(wxT("w:themeFillShade"), wxEmptyString);

    // fill (background colour), color (foreground pattern colour), val (pattern)
    // Ignore w:val, w:color, w:themeColor, w:themeTint, w:themeShade which are for shading patterns.
    // One day maybe.

    if (!fillColor.IsEmpty() && fillColor != wxT("auto"))
    {
        return wxColour(wxString(wxT("#")) + fillColor);
    }
    if (!themeFill.IsEmpty())
    {
        wxColour colour = GetThemeAccentColour(wxT("Office"), themeFill);
        if (colour.IsOk())
        {
            if (!themeFillShade.IsEmpty())
            {
                // Convert hex value to decimal and turn it into a percentage.
                int dec = wxHexToDec(themeFillShade);
                int percent = 100 * dec / 255; // according to ECMA International
                
                wxRGBToHSL rgbToHSL(colour);
                rgbToHSL.DarkenPercentage(percent);
                colour = rgbToHSL.GetColour();
            }

            if (!themeFillTint.IsEmpty())
            {
                // Convert hex value to decimal and turn it into a percentage.
                int dec = wxHexToDec(themeFillTint);
                int percent = 100 * dec / 255; // according to ECMA International
                
                wxRGBToHSL rgbToHSL(colour);
                rgbToHSL.BrightenPercentage(percent);
                colour = rgbToHSL.GetColour();
            }
        }
    }

    return wxColour();
}

bool wxRichTextDOCXHandler::ParseContent(const wxXmlNode* const root,
        wxRichTextParagraphLayoutBox* parent)
{
    if (!Notify(_("Parsing content")))
        return false;

    // Find document body text
    wxArrayString request;
    request.Add(wxT("w:document"));
    request.Add(wxT("w:body"));

    const wxXmlNode* node;
    if ((node = FindXmlBranch(request, root)))
    {
        // Write all the text by (recurently) walking through the paragraph level and below
        wxRichTextCompositeObject* p = parent;
        return WriteDOCXChildren(node, & p, 1);
    }

    return false;
}

// Parses a theme XML file and extracts theme colours
bool wxRichTextDOCXHandler::ParseThemeFile(wxXmlNode* root)
{
    wxArrayString request;
    request.Add(wxT("a:theme"));
    request.Add(wxT("a:themeElements"));

    const wxXmlNode* node;
    if ((node = FindXmlBranch(request, root)))
    {
        wxXmlNode* schemeNode = node->GetChildren();
        while (schemeNode)
        {
            if (schemeNode->GetName() == wxT("a:clrScheme"))
            {
                wxString schemeName = schemeNode->GetAttribute(wxT("name"), wxEmptyString);
                wxXmlNode* elementNode = schemeNode->GetChildren();
                while (elementNode)
                {
                    // No, not just accent. See: http://www.schemacentral.com/sc/ooxml/t-w_ST_ThemeColor.html
                    // if (elementNode->GetName().Matches(wxT("a:accent*")))

                    {
                        wxString accentName = elementNode->GetName().AfterFirst(wxT(':'));
                        wxString fullName = schemeName + wxT("-") + accentName;
                        wxString colourValue = FindChildAttributeValue(wxT("a:srgbClr"), wxT("val"), elementNode);
                        if (colourValue.IsEmpty())
                            colourValue = FindChildAttributeValue(wxT("a:sysClr"), wxT("lastClr"), elementNode);

                        if (!colourValue.IsEmpty())
                            m_themeColours[fullName] = colourValue;

                    }
                    elementNode = elementNode->GetNext();
                }                
            }
            else if (schemeNode->GetName() == wxT("a:fontScheme"))
            {
                wxString schemeName = schemeNode->GetAttribute(wxT("name"), wxEmptyString);
                m_fontTheme = schemeName;

                wxXmlNode* majorFontNode = FindChildNode(wxT("a:majorFont"), schemeNode);
                wxXmlNode* minorFontNode = FindChildNode(wxT("a:minorFont"), schemeNode);

                if (majorFontNode)
                {
                    wxString fontName = FindChildAttributeValue(wxT("a:latin"), wxT("typeface"), majorFontNode);
                    if (!fontName.IsEmpty())
                        m_themeMajorFonts[schemeName] = fontName;
                }

                if (minorFontNode)
                {
                    wxString fontName = FindChildAttributeValue(wxT("a:latin"), wxT("typeface"), minorFontNode);
                    if (!fontName.IsEmpty())
                        m_themeMinorFonts[schemeName] = fontName;
                }
            }

            schemeNode = schemeNode->GetNext();
        }
    }

    return true;
}

// Gets the theme accent colour
wxColour wxRichTextDOCXHandler::GetThemeAccentColour(const wxString& themeName, const wxString& accentName)
{
    wxString fullName = themeName + wxT("-") + accentName;
    const wxDOCXStringToStringHashMap::iterator& it = m_themeColours.find(fullName);
    if (it != m_themeColours.end())
        return wxColour(wxString(wxT("#")) + it->second);
    else
        return wxColour();
}

// Finds and parses the comment in the raw comment document XML, returning information we need
bool wxRichTextDOCXHandler::FindComment(const wxString& id, wxString& text, wxString& author, wxString& initials, wxString& date)
{
    if (!m_commentsDocument.GetRoot())
        return false;

    wxArrayString request;
    request.Add(wxT("w:comments"));

    wxXmlNode* commentsNode;
    if ((commentsNode = FindXmlBranch(request, m_commentsDocument.GetRoot())))
    {
        wxXmlNode* commentNode = commentsNode->GetChildren();
        while (commentNode)
        {
            if (commentNode->GetName() == wxT("w:comment"))
            {
                wxString thisId = commentNode->GetAttribute(wxT("w:id"), wxEmptyString);
                if (thisId == id)
                {
                    author = commentNode->GetAttribute(wxT("w:author"), wxEmptyString);
                    initials = commentNode->GetAttribute(wxT("w:initials"), wxEmptyString);
                    date = commentNode->GetAttribute(wxT("w:date"), wxEmptyString);

                    wxRichTextBuffer buffer;
                    wxRichTextCompositeObject* p = & buffer;
                    WriteDOCXChildren(commentNode, & p, 2);
                    buffer.UpdateRanges();
                    text = buffer.GetText();
                    return true;
                }
            }

            commentNode = commentNode->GetNext();
        }
    }
    return false;
}

// Are these 2 integers approximately equal?
static bool wxApproxEq(int a, int b, int tolerance)
{
    if ((b >= (a - tolerance) && b <= (a + tolerance)) ||
        (a >= (b - tolerance) && a <= (b + tolerance)))
        return true;
    else
        return false;
}


bool wxRichTextDOCXHandler::WriteDOCXChildren(const wxXmlNode* xml,
        wxRichTextCompositeObject** parentPtr,
        int documentDepth,
        const wxRichTextAttr* original_attr,
        const wxString& currentListStyleName,
        int currentListLevel,
        int currentListNumber,
        int* currentListItemChildCount
        )
{
    // Separate variable to allow for const xml parameter and thus allow
    // to any wxXmlNode const method to call this one
    wxXmlNode *node = xml->GetChildren();

    // Cumulative result of parsing
    bool result = true; // Expect success, collect any failures

    // Loop through all the children nodes
    while (node)
    {
        // Do this here in case *parentPtr was changed in the loop.
        wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

#if 0 // def __WXDEBUG__
        if (sm_visitedNodes.Find((wxObject*) node))
        {
            wxASSERT_MSG(false, wxT("We already visited this node! Recursion detected."));
        }

        sm_visitedNodes.Append((wxObject*) node);
#endif

        // Make ready initial attributes setting:
        // basic style eventually modified by upper hierarchy objects styling
        // JACS: I don't think we need to take the basic style here.
        wxRichTextAttr attr; // (m_richTextBuffer->GetBasicStyle());
        if (original_attr)
            attr.Apply(*original_attr);

        wxString node_name = node->GetName();

        //----------------------------------
        // Deal with new paragraphs
        if (node_name == wxT("w:p"))
        {
            if (parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                parent = wxDynamicCast(parent->GetParent(), wxRichTextCompositeObject);

            if (parent)
            {
                // Create paragraph object
                wxRichTextParagraph* paragraph = new wxRichTextParagraph;

                // This is the paragraph created at the current level, which may be 'paragraph'
                // or it may be a box paragraph we create further down, in which case we
                // need to change where we mark the page break.
                wxRichTextParagraph* paragraphAtThisLevel = paragraph;

                bool foundPageBreak = HasPageBreak(node);
                bool pageBreakAtEnd = false;
                bool pageBreakAtStart = false;
                if (foundPageBreak)
                {
                    // Find how many content objects come after the page break.
                    int contentBeforeCount = 0, contentAfterCount = 0;
                    CountContentBeforeAndAfterPageBreak(node, contentBeforeCount, contentAfterCount);
                    if (contentBeforeCount == 0)
                        pageBreakAtStart = true;
                    if (contentAfterCount == 0)
                        pageBreakAtEnd = true;
                }

                // When loading from clipboard data, a partial paragraph is indicated
                // by a lack of a w:rsidP attribute
                if (!node->HasAttribute(wxT("w:rsidP")) && GetBuffer(parent))
                    GetBuffer(parent)->SetPartialParagraph(true);

                if (pageBreakAtStart && pageBreakAtEnd && documentDepth == 1)
                {
                    // Ignore this empty paragraph and add a page break to the next paragraph.
                    // Word tends to leave a new blank paragraph when a page break is added, which
                    // seems wrong.
                    m_pendingParagraphBreak = true;
                    delete paragraph;
                    paragraph = NULL;
                    paragraphAtThisLevel = NULL;
                }
                else
                {
                    m_firstObjectAfterBreak = NULL;

                    // Note that the page break was left over from the previous paragraph
                    // Still won't cater for the case where we have a break at the end
                    // of the previous paragraph, and then a break in the middle of this paragraph.
                    bool hasPageBreak = (documentDepth == 1 && m_pendingParagraphBreak) || (foundPageBreak && pageBreakAtStart);

                    // Don't reset para break flag if not at the top level - could be parsing header etc.
                    if (documentDepth == 1)
                        m_pendingParagraphBreak = false;
                    wxString defaultStyleName = GetDefaultParagraphStyleName();
                    wxString styleName = defaultStyleName;

                    wxRichTextParagraphStyleDefinition* def = NULL;
                    wxRichTextListStyleDefinition* listDef = NULL;
                    wxXmlNode* paragraphProperties = FindChildNode(wxT("w:pPr"), node);
                    wxXmlNode* numProperties = NULL;
                    wxXmlNode* borderProperties = NULL;
                    int level = -1;
                    wxString numId;
                    bool vanishThisParagraph = false;

                    // Only used if we have heading numbering, i.e. if the paragraph style itself
                    // is linked with a list style.
                    //wxString bulletText;
                    //wxRichTextAttr bulletTextAttr;

                    if (paragraphProperties)
                    {
                        numProperties = FindChildNode(wxT("w:numPr"), paragraphProperties);
                        borderProperties = FindChildNode(wxT("w:pBdr"), paragraphProperties);

                        wxXmlNode* runNode = FindChildNode(wxT("w:rPr"), paragraphProperties);
                        if (runNode)
                        {
                            wxXmlNode* firstNode = runNode->GetChildren();
                            if (firstNode && !firstNode->GetNext() && firstNode->GetName() == wxT("w:vanish"))
                                vanishThisParagraph = true;
                        }
                    }

                    bool isAListItem = false;                
                    //bool isAHeadingListItem = false;                

                    if (numProperties)
                    {
                        // It's possible that there is a w:numPr element, but a missing numId,
                        // so check and if missing, don't try to make it a list.
                        wxString levelStr = FindChildAttributeValue(wxT("w:ilvl"), wxT("w:val"), numProperties);
                        if (!levelStr.IsEmpty())
                            level = wxAtoi(levelStr);

                        numId = FindChildAttributeValue(wxT("w:numId"), wxT("w:val"), numProperties);

                        if (level >= 0 && !numId.IsEmpty())
                        {
                            isAListItem = true;
                        }
                    }

                    if (paragraphProperties || (hasPageBreak && (GetFlags() & wxRICHTEXT_HANDLER_DOCX_REMOVE_PAGE_BREAKS) == 0))
                    {
                        if (paragraphProperties)
                        {
                            wxString styleName1 = FindChildAttributeValue(wxT("w:pStyle"), wxT("w:val"), paragraphProperties);
                            if (!styleName1.IsEmpty())
                            {
                                styleName = styleName1;
                                wxString s = FindStyleNameForStyleId(styleName);
                                if (!s.IsEmpty())
                                    styleName = s;
                            }
                        }

                        def = m_fastStyleSheet.FindParagraphStyle(styleName);
                        if (def && def->GetStyle().HasPageBreak())
                            hasPageBreak = true;

                        wxASSERT(def != NULL);

                        if (!def)
                        {
                            def = new wxRichTextParagraphStyleDefinition;
                            m_fastStyleSheet.AddParagraphStyle(def);
                            def->SetName(styleName);
                            wxRichTextAttr a;
                            a.SetParagraphStyleName(styleName);
                            def->SetStyle(a);

                            Log(wxString::Format(_("Warning: the style %s was used, but not defined in the document style sheet. A blank style has been added to the style sheet, which you may need to edit after import."), styleName.c_str()));
                        }

                        wxRichTextAttr fullAttr = def->GetStyleMergedWithBase(m_fastStyleSheet.GetStyleSheet());

                        // It's possible that we have a list style association, but no outline level.
                        // It's probably defaulting to zero.
                        if (fullAttr.HasListStyleName() && !fullAttr.GetOutlineLevel())
                            fullAttr.SetOutlineLevel(0);

                        // Check whether there is a list style associated with this paragraph style.
                        // This is treated as a heading list item, which must be expanded in the buffer
                        // because we can't cope with these items in wxRTC/HTML/etc, yet.
                        // (ebooks don't allow setting the current list item number, etc.)
                        if (def && !isAListItem && fullAttr.HasOutlineLevel())
                        {
                            int outlineLevel = fullAttr.GetOutlineLevel();

                            // Must reset this in case they differ. Should put this in original code!
                            // Or, could reset this association when we've read the content, so we don't
                            // get the outline being overridden when styles are applied.
                            fullAttr.SetOutlineLevel(outlineLevel);
                            if (fullAttr.HasListStyleName())
                            {
                                listDef = m_fastStyleSheet.FindListStyle(fullAttr.GetListStyleName());
                                level = fullAttr.GetOutlineLevel();

                                //isAHeadingListItem = true;
                                isAListItem = true;
                            }
                        }

                        // Add ad hoc properties, if any

                        if (paragraphProperties || hasPageBreak)
                        {
                            wxRichTextAttr paraAttr;
#ifdef wxHAVE_RICHTEXT2
                            wxRichTextProperties richTextProperties;
#endif
                            if (paragraphProperties)
                            {
                                // Ad hoc properties - so create a style for it
                                ParseParagraphAttributes(paraAttr, paragraphProperties, parent, paragraph
#ifdef wxHAVE_RICHTEXT2
                                    , & richTextProperties
#endif
                                    );

                                // TODO: parse w:rPr for character attributes, and merge
                                // However, the reason this hasn't been a problem so far is (I think)
                                // because Word also adds these character attributes to the w:r span,
                                // in addition to w:rPr. But empty paragraphs will have those attributes
                                // which Jutoh would then ignore.
                            }

                            if (hasPageBreak)
                                paraAttr.SetPageBreak(true);

                            if (paraAttr.HasPageBreak())
                                hasPageBreak = true;

                            if (GetFlags() & wxRICHTEXT_HANDLER_DOCX_REMOVE_PAGE_BREAKS)
                                paraAttr.SetFlags(paraAttr.GetFlags() & ~wxTEXT_ATTR_PAGE_BREAK);

                            // Suppress a left indent if we're within a list (doesn't work for continuation items unfortunately)
                            if (isAListItem)
                                paraAttr.SetFlags(paraAttr.GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT);

                            if (paraAttr.GetFlags() != 0)
                            {
                                if (styleName.IsEmpty())
                                {
                                    // A named style will have defaults, but this inline style might not have.
                                    // TODO: if we implement document defaults, should we do this dynamically rather
                                    // than on import?
                                    if (!paraAttr.HasFontFaceName())
                                        paraAttr.SetFontFaceName(m_defaultStyle.GetFontFaceName());
                                    if (!paraAttr.HasFontSize())
                                        paraAttr.SetFontSize(m_defaultStyle.GetFontSize());
                                }

                                // Find or create a suitable automatic style
                                wxAutomaticStylesHelper helper;
                                bool createdNewStyle = false;
                                def = helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), paraAttr, styleName, createdNewStyle);

                                // Register with the fast style sheet
                                if (createdNewStyle)
                                {
#ifdef wxHAVE_RICHTEXT2
                                    def->GetProperties().MergeProperties(richTextProperties);
#endif
                                    m_fastStyleSheet.AddParagraphStyle(def);
                                }

                                attr.Apply(paraAttr);
                                styleName = def->GetName();
                            }
                        }
                        if (isAListItem)
                        {
                            // Record whether there wasn't an explicit numId in the paragraph properties,
                            // which may imply no reset of list number
                            bool noExplicitNum = numId.IsEmpty();
                            if (numId.IsEmpty())
                            {
                                // See if the style itself (or a base style) has a numId. It is overridden at the paragraph
                                // level so only find if numId was empty at this point.
                                wxString s(styleName);
                                while (!s.IsEmpty() && numId.IsEmpty())
                                {
                                    wxRichTextParagraphStyleDefinition* d = m_fastStyleSheet.FindParagraphStyle(s);
                                    wxDOCXStringToStringHashMap::iterator it = m_styleNameToListNumId.find(s);
                                    if (it != m_styleNameToListNumId.end())
                                    {
                                        numId = it->second;
                                        break;
                                    }
                                    else
                                    {
                                        if (d)
                                            s = d->GetBaseStyle();
                                        else
                                        {
                                            s = wxEmptyString;
                                            break;
                                        }
                                    }
                                }
                            }

                            if (!listDef)
                            {
                                wxDOCXStringToStringHashMap::iterator it = m_numIndirection.find(numId);
                                if (it != m_numIndirection.end())
                                {
                                    wxString listDefId = it->second;

                                    wxString s = FindStyleNameForStyleId(listDefId + wxT(" _list"));
                                    if (!s.IsEmpty())
                                        listDefId = s;

                                    listDef = m_fastStyleSheet.FindListStyle(listDefId);
                                }
                            }

                            if (level >= 0 && level < 10 && listDef)
                            {
                                wxRichTextDOCXNumberingItem item;
                                bool foundNumItem = false;
                                wxRichTextDOCXNumberingItemMap::iterator it = m_numberingMap.find(wxAtoi(numId));
                                if (it != m_numberingMap.end())
                                {
                                    item = it->second;
                                    foundNumItem = true;
                                }

                                wxString listName = listDef->GetName();

                                wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(level);
                                int listStartNumber = 1;
                                if (levelAttr && levelAttr->HasBulletNumber())
                                    listStartNumber = levelAttr->GetBulletNumber();

                                int currentListLevel = m_listStacks.GetCurrentListLevel(listName, numId);

                                // This is how we know whether we're starting a new list.
                                // The uniquness of w:numId that
                                // determines whether we're in the same or a different list.
                                // So check against the current state of the stack.
                                // Potential problem: only allowed to have one list style/num id combination 'active'
                                // at a time.
                                int idx = m_listStacks.FindStack(listName);

                                // In fact m_numId can be different within the same list, so only reset
                                // if we have an explicit numbering id in this paragraph,
                                // and the numbering item specifies an override for this level.

                                if (idx != -1 && m_listStacks.GetItems()[idx].m_numId != numId)
                                {
                                    if (!noExplicitNum && foundNumItem && item.m_startOverrides[currentListLevel] != -1)
                                    {
                                        int startNum = item.m_startOverrides[currentListLevel];
                                        m_listStacks.ResetListLevels(listName, numId, level);
                                        // Will be incremented
                                        m_listStacks.SetListLevelNumber(listName, numId, level, startNum-1);
                                    }
                                }

                                if (level > currentListLevel)
                                {
                                    m_listStacks.ResetListLevels(listName, numId, level);
                                    m_listStacks.SetListLevelNumber(listName, numId, level, listStartNumber);
                                }
                                else if (level <= currentListLevel)
                                    m_listStacks.IncListLevelNumber(listName, numId, level);

                                m_listStacks.SetCurrentListLevel(listName, numId, level);
                                attr.SetBulletNumber(m_listStacks.GetListLevelNumber(listName, numId, level));
                            }

                            if (listDef)
                            {
                                attr.SetOutlineLevel(level);
                                attr.SetListStyleName(listDef->GetName());
                            }
                        }
                        else
                        {
                            // Is this paragraph a continuation paragraph?
                            // Check if the indent is the same as the last known paragraph.
                            // Note that this is a heuristic, and doesn't work if there are previous
                            // list items at different levels above the new paragraph.

                            if (def && def->GetStyle().HasLeftIndent() && parent && parent->GetChildren().GetCount() > 0)
                            {
                                wxRichTextParagraph* lastPara = wxDynamicCast(parent->GetChild(parent->GetChildren().GetCount()-1), wxRichTextParagraph);
                                if (lastPara && lastPara->GetRange().GetLength() > 1 && lastPara->GetAttributes().HasListStyleName() && lastPara->GetAttributes().HasOutlineLevel())
                                {
                                    wxRichTextListStyleDefinition* listDef = m_fastStyleSheet.FindListStyle(lastPara->GetAttributes().GetListStyleName());
                                    if (listDef)
                                    {
                                        wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(lastPara->GetAttributes().GetOutlineLevel());
                                        if (levelAttr)
                                        {
                                            int levelIndent = levelAttr->GetLeftIndent() + levelAttr->GetLeftSubIndent();
                                            int thisIndent = def->GetStyle().GetLeftIndent();
                                            // Allow for rounding errors - allow 2 tenths of a mm tolerance
                                            if (wxApproxEq(levelIndent, thisIndent, 2))
                                            {
                                                wxRichTextAttr newAttr = attr;

                                                // Indentation matches - so assume this is a continuation paragraph

                                                isAListItem = true;

                                                attr.SetListStyleName(lastPara->GetAttributes().GetListStyleName());
                                                attr.SetOutlineLevel(lastPara->GetAttributes().GetOutlineLevel());
                                                attr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);

                                                // Make a new paragraph style minus indentation
                                                newAttr.SetParagraphStyleName(wxEmptyString);
                                                newAttr.SetLeftIndent(0);
                                                newAttr.SetFlags(newAttr.GetFlags() & ~(wxTEXT_ATTR_TABS|wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_LEFT_INDENT));

                                                if (newAttr.GetFlags() == 0)
                                                {
                                                    styleName = defaultStyleName;
                                                    def = m_fastStyleSheet.FindParagraphStyle(styleName);
                                                }
                                                else
                                                {
                                                    // Find or create a suitable automatic style
                                                    wxAutomaticStylesHelper helper;
                                                    bool createdNewStyle = false;
                                                    wxString baseStyle = def->GetBaseStyle();
                                                    if (baseStyle.IsEmpty())
                                                        baseStyle = defaultStyleName;
                                                    def = helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), newAttr, baseStyle, createdNewStyle);

                                                    // Register with the fast style sheet
                                                    if (createdNewStyle)
                                                        m_fastStyleSheet.AddParagraphStyle(def);

                                                    styleName = def->GetName();
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    wxRichTextCompositeObject* actualParent = parent;

#ifdef wxHAVE_RICHTEXT2
                    // If the paragraph has a border, make a text box for the paragraph.
                    // The indents and before/afer paragraph spacing are applied to the outer paragraph,
                    // while the border w:space attributes become the box padding.
                    // We need to make two new paragraph styles:
                    // (1) Outer, with surrounding spacing but no other styles applied.
                    //     Although, font styles are harmless so leave.
                    // (2) Inner, with line spacing, font, text colour, list etc.
                    //
                    // Also, we need to set the following box styles:
                    // - background colour
                    // - padding, from border w:space
                    // - borders
                    //
                    // Do we create new auto styles from scratch or try to have base style
                    // of the original paragraph? Use the current paragraph style if possible
                    // and find the minimum set of changes. Assume that some things don't need to
                    // explicitly overridden, but just removed, e.g. outline.
                    // Remove list style from outer style if it exists.
                    // But remember to use it in the inner paragraph if necessary! Especially
                    // since we're relying on paragraph style names and not the attr we found.

                    // For the borders, if any
                    wxRichTextAttr boxAttr;
                    if (def)
                        boxAttr = def->GetStyle();

                    if (borderProperties)
                    {
                        ParseTableBorders(boxAttr, borderProperties, true /* parse w:space as padding */);
                    }

                    if (boxAttr.GetTextBoxAttr().GetFlags() != 0)
                    {
                        //if (!boxAttr.GetTextBoxAttr().GetBorder().IsDefault())
                        if (boxAttr.GetTextBoxAttr().GetBorder().GetLeft().IsValid() &&
                            boxAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid() &&
                            boxAttr.GetTextBoxAttr().GetBorder().GetRight().IsValid() &&
                            boxAttr.GetTextBoxAttr().GetBorder().GetBottom().IsValid())
                        {
                            wxAutomaticStylesHelper helper;
                            bool createdNewStyle1 = false, createdNewStyle2 = false;

                            wxRichTextAttr attrOuter;
                            wxRichTextAttr attrInner;

                            if (def)
                            {
                                attrOuter = m_fastStyleSheet.GetStyleMergedWithBase(def);
                                attrOuter.SetFlags(attrOuter.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                                attrInner = attrOuter;
                            }

                            attrOuter.GetTextBoxAttr().Reset();
                            attrInner.GetTextBoxAttr().Reset();

                            // First, outer. Any indentation will already be present.
                            attrOuter.SetFlags(attrOuter.GetFlags() &
                                ~(wxTEXT_ATTR_OUTLINE_LEVEL|wxTEXT_ATTR_TABS|wxTEXT_ATTR_LIST_STYLE_NAME|wxTEXT_ATTR_TEXT_COLOUR|wxTEXT_ATTR_BACKGROUND_COLOUR));
                            if (attrOuter.HasLineSpacing() && attrOuter.GetLineSpacing() != 10)
                                attrOuter.SetLineSpacing(10);

                            // Now the inner.
                            attrInner.SetFlags(attrInner.GetFlags() &
                                ~(wxTEXT_ATTR_LEFT_INDENT|wxTEXT_ATTR_RIGHT_INDENT|wxTEXT_ATTR_PARA_SPACING_AFTER|wxTEXT_ATTR_PARA_SPACING_BEFORE));

                            // The box attributes.
                            if (attr.HasBackgroundColour())
                                boxAttr.SetBackgroundColour(attr.GetBackgroundColour());

                            wxRichTextParagraphStyleDefinition* outerParaDef = helper.CreateMinimalParagraphStyle(m_fastStyleSheet.GetStyleSheet(), attrOuter, styleName, createdNewStyle1);
                            wxRichTextParagraphStyleDefinition* innerParaDef = helper.CreateMinimalParagraphStyle(m_fastStyleSheet.GetStyleSheet(), attrInner, styleName, createdNewStyle2);

                            if (attr.HasListStyleName())
                                attrInner.SetListStyleName(attr.GetListStyleName());

                            if (createdNewStyle1 || createdNewStyle2)
                                m_fastStyleSheet.Refresh();

                            // Use a text box for this paragraph only
                            wxRichTextBox* box = new wxRichTextBox;
                            if (GetBuffer(parent))
                                box->GetAttributes() = GetBuffer(parent)->GetBasicStyle();
                            box->GetAttributes().Apply(boxAttr); // Will include padding from w:space

                            actualParent = box;

                            // Create paragraph object for the box.
                            wxRichTextParagraph* boxParagraph = new wxRichTextParagraph(parent);
                            boxParagraph->GetAttributes().SetParagraphStyleName(outerParaDef->GetName());

                            parent->AppendChild(boxParagraph);

                            boxParagraph->AppendChild(box);

                            paragraphAtThisLevel = boxParagraph;
                            if (hasPageBreak)
                            {
                                wxRichTextAttr a(boxParagraph->GetAttributes());
                                a.SetPageBreak(true);
                                boxParagraph->SetAttributes(a);
                            }

                            // Now reset the style and attributes for use below when appending the inner paragraph.
                            styleName = innerParaDef->GetName();
                            attr = attrInner;
                        }
                    }
#endif

                    if (vanishThisParagraph)
                    {
                        delete paragraph;
                    }
                    else
                    {
                        /// Completed bookmarks may appear at the same level as a paragraph.
                        /// Delay such bookmarks until the next available paragraph to avoid
                        /// them being placed at the wrong position, e.g. before a page break.
                        size_t i;
                        for (i = 0; i < m_delayedBookmarks.GetCount(); i++)
                        {
                            wxString bookmarkName = m_delayedBookmarks[i];
#ifdef wxHAVE_RICHTEXT2
                            wxRichTextReferenceRecord* refRecord = NULL;
                            if (GetImportCrossReferences() && GetRefTemplate() && (refRecord = FindReferenceRecord(bookmarkName)))
                            {
                                refRecord->m_type = wxRichTextReferenceRecord::Reference;

                                if (!refRecord->m_startObject && refRecord->m_delayingStart)
                                {
                                    refRecord->m_startObject = CreateReferenceTag(paragraph, bookmarkName, bookmarkName, true /* start */);
                                    refRecord->m_delayingStart = false;
                                }
                                if (!refRecord->m_endObject && refRecord->m_delayingEnd)
                                {
                                    refRecord->m_endObject = CreateReferenceTag(paragraph, bookmarkName, bookmarkName, false /* end */);
                                    refRecord->m_delayingEnd = false;
                                }
                            }
                            else
#endif
                            {
                                wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), paragraph, bookmarkName);
                            }
                        }
                        m_delayedBookmarks.Clear();

#if 0
                        // If we have explicitly expanded a bullet, insert it first.
                        if (!bulletText.IsEmpty())
                        {
                            wxRichTextPlainText* text = new wxRichTextPlainText;
                            text->SetText(bulletText);
                            text->SetAttributes(bulletTextAttr);
                            paragraph->AppendChild(text);
                        }
#endif

                        if (hasPageBreak && !m_pageBreaks.Find(paragraphAtThisLevel))
                            m_pageBreaks.Append(paragraphAtThisLevel);

                        // If this paragraph has named style, set it
                        if (!styleName.IsEmpty())
                        {
                            attr.SetParagraphStyleName(styleName);
                            {
                                // Don't do notification every time
                                static int sm_paraNotification = 0;
                                sm_paraNotification ++;
                                if (sm_paraNotification >= 50)
                                {
                                    sm_paraNotification = 0;
                                    if (!Notify(wxString::Format(_("Processing paragraph %s"), styleName.c_str())))
                                        return false;
                                }
                            }
                        }

                        // Set attributes for this object, using wxMakeTextAttrEx to minimize
                        // excess font creation which can exhaust resources in Windows
                        paragraph->SetAttributes(wxMakeTextAttrEx(attr, m_fontTable));

                        wxASSERT( wxDynamicCast(actualParent, wxRichTextParagraph) == NULL );

                        // Append paragraph object to the parent one
                        actualParent->AppendChild(paragraph);

                        // Process children.
                        wxRichTextCompositeObject* p = paragraph;
                        result &= WriteDOCXChildren(node, & p, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);

                        // We already take into a page break found at the start
                        if (pageBreakAtStart)
                            m_pendingParagraphBreak = false;

                        // Interpret a single bottom border as an hrule
                        if (boxAttr.GetTextBoxAttr().GetBottomBorder().IsValid() &&
                            (boxAttr.GetTextBoxAttr().GetBottomBorder().GetWidth().GetValue() > 0) &&
                            !boxAttr.GetTextBoxAttr().GetTopBorder().IsValid() &&
                            !boxAttr.GetTextBoxAttr().GetLeftBorder().IsValid() &&
                            !boxAttr.GetTextBoxAttr().GetRightBorder().IsValid())
                        {
                            wxRichTextHRuleInfo info;
                            info.Copy(boxAttr.GetTextBoxAttr().GetBottomBorder());
                            if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
                                wxRichTextHRuleObjectTemplate::AppendHRule(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), paragraph, info);
                        }

                        if (paragraph->GetChildren().GetCount() == 0)
                        {
                            paragraph->AppendChild(new wxRichTextPlainText(wxEmptyString, paragraph));
                        }
                        else
                        {
                            // TODO: we only break a paragraph divided by a page break if we are removing
                            // breaks from the styles, to avoid code complication.
                            // We should also eventually take into account the case where the user
                            // has opted to keep breaks.
                            // However, we would then need to recompute attributes for both paragraphs,
                            // since the page break would need to be removed from the first of the two
                            // paragraphs and added to the second, taking into account ad hoc attributes.

                            bool removingPageBreaks = ((GetFlags() & wxRICHTEXT_HANDLER_DOCX_REMOVE_PAGE_BREAKS) != 0);

                            // If we had text after the page break, we should reset the pending page break variable
                            // so we don't repeat it in the next paragraph.
                            bool hasContentBeforeAndAfter = false;
                            if (m_firstObjectAfterBreak)
                                hasContentBeforeAndAfter = HasContentBeforeAndAfter(paragraph, m_firstObjectAfterBreak);

                            if (hasContentBeforeAndAfter)
                                m_pendingParagraphBreak = false;

                            // Now check if we need to split the paragraph in two, if there was
                            // a paragraph break separating meaningful content.
                            if (hasPageBreak && hasContentBeforeAndAfter && removingPageBreaks && !isAListItem)
                            {
                                wxRichTextObjectList::compatibility_iterator node = paragraph->GetChildren().Find(m_firstObjectAfterBreak);
                                if (node)
                                {
                                    wxRichTextParagraph* newPara = new wxRichTextParagraph;

                                    // Transfer the after-break objects to the new paragraph
                                    while (node)
                                    {
                                        wxRichTextObject* obj = node->GetData();
                                        wxRichTextObjectList::compatibility_iterator next = node->GetNext();
                                        paragraph->RemoveChild(obj);
                                        newPara->AppendChild(obj);
                                        node = next;
                                    }

                                    // TODO: if we're taking paragraph breaks into account,
                                    // generate a new paragraph style

                                    if (newPara->GetChildCount() > 0)
                                    {
                                        wxRichTextAttr attr1 = paragraph->GetAttributes();
                                        wxString guessedParaStyle = GuessParagraphStyleFromCharacterStyle(newPara);
                                        if (!guessedParaStyle.IsEmpty())
                                            attr1.SetParagraphStyleName(guessedParaStyle);

                                        newPara->SetAttributes(attr1);
                                        actualParent->AppendChild(newPara);

                                        // The page break has now changed positions
                                        m_pageBreaks.DeleteObject(paragraph);
                                        m_pageBreaks.Append(newPara);
                                    }
                                    else
                                        delete newPara;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (node_name == wxT("w:hyperlink"))
        {
            wxString targetId = node->GetAttribute(wxT("r:id"), wxEmptyString);
            wxString anchor = node->GetAttribute(wxT("w:anchor"), wxEmptyString);

            wxString hyperlink;

            if (!targetId.IsEmpty())
            {
                wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + targetId);
                if (it != m_relationIdToTarget.end())
                {
                    hyperlink = it->second;
                }
            }

            if (!anchor.IsEmpty())
                hyperlink += (wxString(wxT("#")) + GetValidBookmark(anchor));

            if (!hyperlink.IsEmpty())
                PushHyperlink(hyperlink);

            WriteDOCXChildren(node, parentPtr, documentDepth+1, NULL, currentListStyleName, currentListLevel, currentListNumber);

            if (!hyperlink.IsEmpty())
                PopHyperlink();
        }
        else if (node_name == wxT("w:bookmarkStart"))
        {
            wxString bookmarkId = node->GetAttribute(wxT("w:id"), wxEmptyString);
            wxString name = GetValidBookmark(node->GetAttribute(wxT("w:name"), wxEmptyString));

            // Add to stack of bookmarks
            m_bookmarkStackIds.Add(bookmarkId);
            m_bookmarkStackNames.Add(name);
            m_bookmarkStackUsageCounts.Add(0);

            if (node->GetNext() && node->GetNext()->GetName() == wxT("w:bookmarkEnd"))
            {
                wxString nextBookmarkId = node->GetNext()->GetAttribute(wxT("w:id"), wxEmptyString);
                // Check the ids are the same. Also, _GoBack seems to be for internal Word use only.
                // Same for OLE_LINK.
                if (bookmarkId == nextBookmarkId && name != wxT("_GoBack") && name.Find(wxT("OLE_LINK")) == wxNOT_FOUND)
                {
                    // Insert as a field
                    // wxASSERT(parent->IsKindOf(CLASSINFO(wxRichTextParagraph)));
                    
                    if (GetSpecialObjectTemplates())
                    {
                        if (parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                        {
                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, name);
                            m_bookmarkStackUsageCounts[m_bookmarkStackUsageCounts.GetCount()-1] ++;
                        }
                        // Sometimes a bookmark is not inside a paragraph, so make one.
                        else if (parent->IsKindOf(CLASSINFO(wxRichTextParagraphLayoutBox)))
                        {
                            m_delayedBookmarks.Add(name);
                            m_bookmarkStackUsageCounts[m_bookmarkStackUsageCounts.GetCount()-1] ++;
                        }
                    }
                }                
            }
            else
            {
                // In non-advanced-wxRTC mode, the bookmark will be assigned when the text object is created,
                // so do nothing.

#ifdef wxHAVE_RICHTEXT2
                if (GetImportCrossReferences() && GetRefTemplate() && name != wxT("_GoBack") && name.Find(wxT("OLE_LINK")) == wxNOT_FOUND)
                {
                    wxRichTextReferenceRecord* refRecord = FindOrCreateReferenceRecord(name);
                    refRecord->m_type = wxRichTextReferenceRecord::Reference;

                    if (parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                    {
                        refRecord->m_startObject = CreateReferenceTag((wxRichTextParagraph*) parent, name, name, true /* start */);
                    }
                    else
                    {
                        // Not in a paragraph, so wait until we have a paragraph to create the tag.
                        refRecord->m_delayingStart = true;
                        m_delayedBookmarks.Add(name);
                    }
                }
#endif
            }
        }
        else if (node_name == wxT("w:bookmarkEnd"))
        {
            wxString bookmarkId = node->GetAttribute(wxT("w:id"), wxEmptyString);

            if (m_bookmarkStackIds.GetCount() > 0)
            {
                // Word can actually create overlapping bookmarks so we need to search for the id
                // in the stack. Crazy but true.
                bool found = false;
                size_t i;
                for (i = 0; i < m_bookmarkStackIds.GetCount(); i++)
                {
                    if (m_bookmarkStackIds[i] == bookmarkId)
                    {
                        bool wasUsed = (m_bookmarkStackUsageCounts[i] > 0);
                        wxString name = m_bookmarkStackNames[i];

                        m_bookmarkStackIds.RemoveAt(i);
                        m_bookmarkStackNames.RemoveAt(i);
                        m_bookmarkStackUsageCounts.RemoveAt(i);
                        found = true;

                        if (name != wxT("_GoBack") && name.Find(wxT("OLE_LINK")) == wxNOT_FOUND)
                        {
#ifdef wxHAVE_RICHTEXT2
                            wxRichTextReferenceRecord* refRecord = NULL;
                            if (GetImportCrossReferences() && GetRefTemplate() && (refRecord = FindReferenceRecord(name)))
                            {
                                // Try to append to the last paragraph if we were a child of the buffer directly
                                wxRichTextCompositeObject* actualParent = parent;
                                if (!parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                                {
                                    if (parent->GetChildCount() > 0)
                                        actualParent = wxDynamicCast(parent->GetChild(parent->GetChildCount()-1), wxRichTextCompositeObject);
                                }

                                if (actualParent && actualParent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                                {
                                    if (!refRecord->m_startObject)
                                        refRecord->m_startObject = CreateReferenceTag((wxRichTextParagraph*) actualParent, name, name, true /* start */);
                                    refRecord->m_endObject = CreateReferenceTag((wxRichTextParagraph*) actualParent, name, name, false /* end */);
                                }
                                else
                                {
                                    // Not in a paragraph, so wait until we have a paragraph to create the tag.
                                    refRecord->m_delayingEnd = true;
                                    m_delayedBookmarks.Add(name);
                                }
                            }
                            else
#endif
                            {
                                if (!wasUsed)
                                {
                                    // Insert as a field
                                    // wxASSERT(parent->IsKindOf(CLASSINFO(wxRichTextParagraph)));

                                    if (GetSpecialObjectTemplates())
                                    {
                                        if (parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, name);
                                        // Sometimes a bookmark is not inside a paragraph, so delay until the next paragraph is processed.
                                        else if (parent->IsKindOf(CLASSINFO(wxRichTextParagraphLayoutBox)))
                                        {
                                            m_delayedBookmarks.Add(name);
                                        }
                                    }
                                }
                            }
                        }

                        break;
                    }
                }

                // In case IDs weren't used
                if (!found)
                {
                    int idx = m_bookmarkStackIds.GetCount()-1;
                    m_bookmarkStackIds.RemoveAt(idx);
                    m_bookmarkStackNames.RemoveAt(idx);
                    m_bookmarkStackUsageCounts.RemoveAt(idx);
                }
            }
        }
        else if (node_name == wxT("w:footnoteReference") || node_name == wxT("w:endnoteReference"))
        {
#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (GetSpecialObjectTemplates())
            {
                wxString id = node->GetAttribute(wxT("w:id"), wxEmptyString);
                if (!id.IsEmpty())
                {
                    wxDOCXStringToBufferHashMap::iterator end;
                    wxDOCXStringToBufferHashMap::iterator it;
                    if (node_name == wxT("w:footnoteReference"))
                    {
                         it = m_footnotes.find(id);
                         end = m_footnotes.end();
                    }
                    else
                    {
                         it = m_endnotes.find(id);
                         end = m_endnotes.end();
                    }

                    if (it != end)
                    {
                        wxRichTextSpecialObject footnoteObj(wxT("footnote"), GetSpecialObjectTemplates());
                        if (footnoteObj.IsValid())
                        {
                            wxRichTextFootnote footnote;
                            // Don't leave (auto) if footnote, since in endnotes mode
                            // footnotes would then become endnotes.
                            // But if want to force all notes to be footnotes, simply
                            // choose footnotes mode in Jutoh.
                            if (node_name == wxT("w:endnoteReference"))
                                footnote.SetFootnoteMode(2);
                            else
                                footnote.SetFootnoteMode(1);
                            
                            footnote.SetBookmark1(wxString(wxT("Footnote")) + id);
                            footnote.CopyFromBuffer(* (it->second));
                            footnote.CopyTo(footnoteObj);
                            footnoteObj.GetTemplate()->UpdateFieldLabels(footnoteObj);
                            footnoteObj.GetTemplate()->AppendImage(parent, footnoteObj);
                        }
                    }
                }
            }
#endif
        }
        else if (node_name == wxT("w:fldChar"))
        {
            wxString type = node->GetAttribute(wxT("w:fldCharType"), wxEmptyString);
            if (type == wxT("begin"))
            {
                m_fieldText = wxEmptyString;
                m_inField = true;
            }
            else if (type == wxT("end") || type == wxT("separate"))
            {
                ProcessField(m_fieldText, parent, type, original_attr);

                m_fieldText = wxEmptyString;
                m_inField = false;
            }
        }
        else if (node_name == wxT("w:fldSimple"))
        {
            wxString value = node->GetAttribute(wxT("w:instr"), wxEmptyString);
            // TODO
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:instrText"))
        {
            wxString content;

            wxXmlNode* child = node->GetChildren();
            while (child)
            {
                if (child->GetType() == wxXML_TEXT_NODE)
                    content += child->GetContent();
                child = child->GetNext();
            }

            if (m_inField)
                m_fieldText += content;
        }
        else if (node_name == wxT("w:ins"))
        {
            // Inserted run text, from editing
            WriteDOCXChildren(node, parentPtr, documentDepth, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:del"))
        {
            // Deleted text: ignore
        }
        else if (node_name == wxT("w14:contentPart"))
        {
            // A CT_WordContentPart element that specifies a graphical object represented by arbitrary XML stored in a referenced part.
            // In other words ignore.
        }
        else if (node_name == wxT("w:r"))
        {
            wxRichTextAttr characterAttr;
            wxString styleName;
            wxXmlNode* characterProperties = FindChildNode(wxT("w:rPr"), node);

            if (characterProperties)
                styleName = FindChildAttributeValue(wxT("w:rStyle"), wxT("w:val"), characterProperties);

            // If this paragraph has named style, set it
            if (!styleName.IsEmpty())
            {
                wxString s = FindStyleNameForStyleId(styleName);
                if (!s.IsEmpty())
                    styleName = s;
            }
            
            if (characterProperties)
            {
                wxRichTextAttr characterAttr2;

                // Parse ad hoc properties
#ifdef wxHAVE_RICHTEXT2
                wxRichTextProperties properties;
                ParseCharacterAttributes(characterAttr2, characterProperties, properties);
#else
                ParseCharacterAttributes(characterAttr2, characterProperties);
#endif

                
                if ((characterAttr2.GetFlags() != 0)
#ifdef wxHAVE_RICHTEXT2
                    || (properties.GetCount() > 0)
#endif
                    )
                {
#ifdef wxHAVE_RICHTEXT2
                    if (styleName.IsEmpty() && properties.GetCount() > 0)
                        styleName = wxT("Current + Properties");
#endif
                    wxAutomaticStylesHelper helper;
                    bool createdNewStyle = false;

                    // Pass properties so we can match on that if we have properties
                    wxRichTextCharacterStyleDefinition* def = helper.FindOrCreateAutoCharacterStyle(m_fastStyleSheet.GetStyleSheet(),
                        //characterAttr2, styleName, createdNewStyle, wxEmptyString, false
                        characterAttr2, styleName /* base style */, createdNewStyle, styleName, false
#ifdef wxHAVE_RICHTEXT2
                        , & properties
#endif
                        );

                    if (def)
                    {
                        if (createdNewStyle)
                        {
                            // Register with the fast style sheet
                            m_fastStyleSheet.AddCharacterStyle(def);
                        }
                        characterAttr = def->GetStyle();
                        styleName = def->GetName();
                    }
                }
            }
            
            if (!styleName.IsEmpty())
                characterAttr.SetCharacterStyleName(styleName);

            WriteDOCXChildren(node, parentPtr, documentDepth+1, & characterAttr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:ptab"))
        {
            // Absolute positioning tab. Do nothing.
            // http://webapp.docx4java.org/OnlineDemo/ecma376/WordML/ptab.html
	        //<w:r>
		    // <w:ptab w:relativeTo="margin" w:alignment="right" w:leader="none"/>
	        //</w:r>
        }
        else if (node_name == wxT("w:t") ||
                node_name == wxT("w:tab") ||
                node_name == wxT("w:br") ||
                node_name == wxT("w:cr") ||
                //node_name == wxT("w:sectPr") ||
                node_name == wxT("w:softHyphen") ||
                node_name == wxT("w:noBreakHyphen") ||
                node_name == wxT("w:wordJoiner") ||
                node_name == wxT("w:sym"))
        {
            wxString content;

            if (node_name == wxT("w:softHyphen"))
            {
                // Is this correct?
                wxChar ch = (wxChar) 173;
                content += ch;
            }
            else if (node_name == wxT("w:noBreakHyphen"))
            {
                // 8209 doesn't always display correctly in the editor, but works in ADE and Kindle Previewer.
                content += (wxChar) 8209;
            }
            else if (node_name == wxT("w:wordJoiner"))
            {
                // TODO: create a word joiner object, assuming Google AI isn't lying about there being
                // a w:wordJoiner tag.
                content += (wxChar) 8288;
            }
            else if (node_name == wxT("w:t"))
            {
                wxXmlNode* child = node->GetChildren();
                while (child)
                {
                    if (child->GetType() == wxXML_TEXT_NODE)
                        content += child->GetContent();
                    child = child->GetNext();
                }
                
                wxString odtLineBreak = (wxChar) 8232;
                content.Replace(odtLineBreak, wxEmptyString);
            }
            else if (node_name == wxT("w:tab"))
            {
                const wxChar tabChar = wxT('\t');
                content = tabChar;
            }
            else if (node_name == wxT("w:cr"))
            {
                const wxChar richTextLineBreakChar = (wxChar) 29;
                content = richTextLineBreakChar;
            }
            else if (node_name == wxT("w:br"))
            {
                // Type can be page, column, text-wrapping
                wxString value = node->GetAttribute(wxT("w:type"), wxEmptyString);
                if (value == wxT("page"))
                {
                    // We deal with it when we first encounter the paragraph
                    m_pendingParagraphBreak = true;
                }
                else if (value.IsEmpty() || value == wxT("text-wrapping"))
                {
                    const wxChar richTextLineBreakChar = (wxChar) 29;
                    content = richTextLineBreakChar;
                }
            }
#if 0
            else if (node_name == wxT("w:sectPr"))
            {
                m_pendingParagraphBreak = true;
            }
#endif
            else if (node_name == wxT("w:sym"))
            {
                int unicodeSymbol = 0;
                wxString fontFace = node->GetAttribute(wxT("w:font"), wxEmptyString);
                wxString symbol = node->GetAttribute(wxT("w:char"), wxEmptyString);
                wxString descr;

                int symbolDec = DataUtilities::HexToDec(symbol);
                int originalSymbol = symbolDec;

                int offset = 61440; // subtract F000
                if (symbolDec > offset)
                    symbolDec = symbolDec - offset;

                if (originalSymbol == 61485)
                {
                    // This seems to indiocate en-dash
                    unicodeSymbol = 8211;
                }
                else if (fontFace == wxT("Wingdings"))
                {
                    int actualChar = FindUnicodeForWingding(symbolDec, descr);
                    if (actualChar != -1)
                        unicodeSymbol = actualChar;
                    else if (!descr.IsEmpty())
                        content << wxT("{MISSING SYMBOL ") << descr << wxT("}");
                    else
                        content << wxT("{MISSING SYMBOL}");
                }
                else if (fontFace == wxT("Symbol"))
                {
                    // TODO: must add mapping for symbol. Meanwhile, here are a few common ones.
                    // http://www.alanwood.net/demos/symbol.html
                    if (symbolDec == 176) // degree
                        unicodeSymbol = 176;
                    else if (symbolDec == 177) // plus-minus
                        unicodeSymbol = 177;
                    else if (symbolDec == 180) // multiiplication
                        unicodeSymbol = 215;
                    else if (symbolDec == 184) // division
                        unicodeSymbol = 247;
                    else if (symbolDec == 210) // registered (serif)
                        unicodeSymbol = 174;
                    else if (symbolDec == 211) //copyright (serif)
                        unicodeSymbol = 169;
                    else if (symbolDec == 216) // not
                        unicodeSymbol = 172;
                    else if (symbolDec == 226) // registered (sans-serif)
                        unicodeSymbol = 174;
                    else if (symbolDec == 227) // copyright (sans-serif)
                        unicodeSymbol = 169;
                    else if (symbolDec < 126)
                        unicodeSymbol = symbolDec;
                    else
                    {
                        content << wxT("{MISSING SYMBOL}");
                    }
                }
                else
                {
                    content << wxT("{MISSING SYMBOL}");
                }

                if (unicodeSymbol == 0)
                {
                    wxString sym(symbol);
                    if (!descr.IsEmpty())
                        sym << wxT(" (") << descr << wxT(")");

                    wxString msg = wxString::Format(_("Warning: did not find a Unicode equivalent for symbol %s, font %s. Please search for MISSING SYMBOL in the text."), sym.c_str(), fontFace.c_str());
                    Log(msg);
                }

                if (unicodeSymbol != 0)
                {
                    content += (wxChar) unicodeSymbol;
                }
            }

            if (!content.IsEmpty())
            {
                if (!m_tabToSpaces.IsEmpty())
                    content.Replace(wxT("\t"), m_tabToSpaces);

                if (GetCaptureText())
                {
                    m_capturedText += content;
                }
                else
                {
                    wxArrayString arrContent;
                    wxString specialCharacters;
                    specialCharacters << (wxChar) 8203;
                    size_t i;
                    int idx = 0;
                    arrContent.Add(wxEmptyString);
                    for (i = 0; i < content.Length(); i++)
                    {
                        int specialCharIdx = specialCharacters.Find(content[i]);
                        if (specialCharIdx != wxNOT_FOUND)
                        {
                            if (!arrContent[idx].IsEmpty())
                            {
                                wxString str;
                                str << specialCharacters[specialCharIdx];
                                arrContent.Add(str);
                            }
                            else
                            {
                                arrContent[idx] << specialCharacters[specialCharIdx];
                            }
                            arrContent.Add(wxEmptyString);
                            idx = arrContent.GetCount()-1;
                        }
                        else
                            arrContent[idx] << content[i];
                    }
                    if (arrContent[idx].IsEmpty())
                        arrContent.RemoveAt(idx);

                    for (i = 0; i < arrContent.GetCount(); i++)
                    {
                        wxString content2 = arrContent[i];
                        bool processed = false;
#ifdef wxHAVE_RICHTEXT2
                        if (content2.Length() == 1 && specialCharacters.Find(content2[0]) != wxNOT_FOUND)
                        {
                            if (GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("element")))
                            {
                                wxChar ch = content2[0];
                                if (ch == (wxChar) 8203)
                                {
                                    wxRichTextField* field = new wxRichTextField;

                                    field->GetProperties().SetProperty(wxT("object-name"), wxT("element"));
                                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("element"));
                                    field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));
                                    field->GetProperties().SetProperty(wxT("Tag"), wxT("wbr"));
                                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("wbr"));

                                    if (parent)
                                    {
                                        wxASSERT(original_attr != NULL);
                                        if (original_attr)
                                        {
                                            // Applies these attributes and if present, current bookmark/URL
                                            ApplyCurrentURL(parent, field, * original_attr);
                                        }

                                        wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                                        if (m_pendingParagraphBreak && !m_firstObjectAfterBreak)
                                            m_firstObjectAfterBreak = field;

                                        parent->AppendChild(field);
                                    }
                                    else
                                        delete field;

                                    processed = true;
                                }
                            }
                        }
#endif

                        if (!processed)
                        {
                            wxRichTextPlainText *text =
                                new wxRichTextPlainText(content2);
                            wxASSERT(original_attr != NULL);
                            if (original_attr)
                            {
                                // Applies these attributes and if present, current bookmark/URL
                                ApplyCurrentURL(parent, text, * original_attr);
                            }

                            wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                            if (m_pendingParagraphBreak && !m_firstObjectAfterBreak)
                                m_firstObjectAfterBreak = text;

                            parent->AppendChild(text);
                        }
                    }
                }
            }
        }
        else if (node_name == wxT("w:rPr") || node_name == wxT("w:pPr")) // dealt with elsewhere
        {
        }
        else if (node_name == wxT("w:tcPr"))
        {
            // Table cell properties dealt with in ParseTable
        }
        else if (node_name == wxT("w:sectPr"))
        {
            m_pendingParagraphBreak = true;

#ifdef wxHAVE_RICHTEXT2
            ProcessSectionProperties(node, parent);
#endif
        }
        else if (node_name == wxT("w:lang"))
        {
        }
        else if (node_name == wxT("v:shapetype"))
        {
        }
        else if (node_name == wxT("v:stroke"))
        {
        }
        else if (node_name == wxT("v:formulas"))
        {
        }
        else if (node_name == wxT("w:noProof"))
        {
        }
        else if (node_name == wxT("w:footnoteRef") || node_name == wxT("w:endnoteRef"))
        {
        }
        else if (node_name == wxT("w:lastRenderedPageBreak"))
        {
            // Ignore since is dependent on pagination
            // http://msdn.microsoft.com/en-GB/library/documentformat.openxml.wordprocessing.lastrenderedpagebreak.aspx
        }
        else if (node_name == wxT("w:tbl"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseTable(node, parent, documentDepth);
#endif
        }
        else if (node_name == wxT("w:smartTag"))
        {
            // Just process the children.
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:drawing") || node_name == wxT("wp:inline") || node_name == wxT("a:graphic") || node_name == wxT("a:graphicData"))
        {
            size_t count = m_currentHyperlinkNames.GetCount();
            bool processed = false;
#ifdef wxHAVE_RICHTEXT2
            if (node_name == wxT("w:drawing"))
            {
                // A text box uses this structure:
                // w:drawing
                //   wp:inline/wp:anchor
                //     a:graphic
                //       a:graphicData
                //         wps:wsp
                //           wps:spPr - shape properties including a:solidFill
                //           wps:txbx
                //             w:txbxContent
                //               w:p - finally, paragraphs.

                // Can be both image and text box if in a group.
                // If grouped, make a text box for both
                if (ParseObjectGroup(node, parentPtr))
                {
                    processed = true;
                }
                else
                {
                    if (ParseTextBox(node, parentPtr))
                        processed = true;
                    else if (ParseImageDrawing(node, parentPtr))
                        processed = true;
                }
            }
#endif

            if (!processed)
                WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);

            if (node_name == wxT("w:drawing"))
            {
                // In case we had a URL from a:hlinkClick
                // In case there were several links, loop
                while (m_currentHyperlinkNames.GetCount() > count)
                    PopHyperlink();
            }
        }
        else if (node_name == wxT("w:sdt"))
        {
            // Structured document tag for e.g. citations
            // Just process the children.
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:sdtContent"))
        {
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:sdtPr") || node_name == wxT("w:sdtEndPr"))
        {
            // Structured document tag properties: ignore for now
        }
        else if (node_name == wxT("wp:extent"))
        {
        }
        else if (node_name == wxT("wp:effectExtent"))
        {
        }
        else if (node_name == wxT("wp:docPr"))
        {
            // Drawing Object Non-Visual Properties
            // Can include <a:hlinkClick>
            // Won't reach here normally in wxRTC2 because we handle it per-object
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties nonVisualProperties;
#endif
            ParseNonVisualObjectProperties(node
#ifdef wxHAVE_RICHTEXT2
                , nonVisualProperties
#endif
                );
        }
        else if (node_name == wxT("wp:cNvGraphicFramePr"))
        {
        }
        else if (node_name == wxT("w:proofErr"))
        {
            // Error e.g. spelling, grammar
        }
        else if (node_name == wxT("mc:AlternateContent") ||
                 node_name == wxT("mc:Choice") ||
                 node_name == wxT("wp:anchor") ||
                 node_name == wxT("wpg:wgp") ||
                 node_name == wxT("wps:wsp") ||
                 node_name == wxT("wps:spPr") ||
                 node_name == wxT("wps:txbx") ||
                 node_name == wxT("w:txbxContent") ||
                 node_name == wxT("v:textbox")
            )
        {
            // Markup compatibility; complex content e.g. OLE objects.
            // May be able to extract some images and text.
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("wpg:wgp"))
        {
            // Drawing
        }
        // See http://officeopenxml.com/drwPicFloating.php, http://officeopenxml.com/drwPicFloating-textWrap.php
        // http://officeopenxml.com/drwSp-effects.php

        else if (node_name == wxT("wp:simplePos") ||
                 node_name == wxT("wp:positionH") ||
                 node_name == wxT("wp:positionV") ||
                 node_name == wxT("wp:wrapTopAndBottom") ||
                 node_name == wxT("wp:wrapNone") ||
                 node_name == wxT("wp:wrapTight") ||
                 node_name == wxT("wp14:sizeRelH") ||
                 node_name == wxT("wp14:sizeRelV") ||
                 node_name == wxT("wp:wrapSquare") ||
                 node_name == wxT("wpg:cNvGrpSpPr") ||
                 node_name == wxT("wpg:grpSpPr") ||
                 node_name == wxT("wpg:grpSp") ||
                 node_name == wxT("wps:cNvPr") ||
                 node_name == wxT("wps:cNvSpPr") ||
                 node_name == wxT("wps:cNvCnPr") ||
                 node_name == wxT("a:xfrm") ||
                 node_name == wxT("a:prstGeom") ||
                 node_name == wxT("a:noFill") ||
                 node_name == wxT("a:ln") ||
                 node_name == wxT("a:extLst") ||
                 node_name == wxT("a:solidFill") ||
                 node_name == wxT("a:effectLst") ||
                 node_name == wxT("wps:bodyPr")
                 )
        {
        }
        else if (node_name == wxT("mc:Fallback"))
        {
            // Assume that mc:Choice contains the correct format, since we'll duplicate
            // it with the fallback.
        }
        else if (node_name == wxT("wp:anchor"))
        {
            // Image anchor
        }
        else if (node_name == wxT("wps:style"))
        {
        }
        else if (node_name == wxT("o:OLEObject"))
        {
            // OLE object
            // See tests/customer/christine
        }
        else if (node_name == wxT("w:object"))
        {
            // An object contains a v:shape that may have v:imagedata pointing to an image
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("v:shape"))
        {
            // This will normally be dealt with elsewhere (search for v:shape) except in Jutoh 1.x
            /*
                <w:object w:dxaOrig="9607" w:dyaOrig="7189">
					<v:shape id="_x0000_i1026" type="#_x0000_t75" style="width:389.5pt;height:291.55pt" o:ole="" o:bordertopcolor="this" o:borderleftcolor="this" o:borderbottomcolor="this" o:borderrightcolor="this">
						<v:imagedata r:id="rId10" o:title=""/>
						<w10:bordertop type="single" width="4" shadow="t"/>
						<w10:borderleft type="single" width="4" shadow="t"/>
						<w10:borderbottom type="single" width="4" shadow="t"/>
						<w10:borderright type="single" width="4" shadow="t"/>
					</v:shape>
					<o:OLEObject Type="Embed" ProgID="PowerPoint.Slide.12" ShapeID="_x0000_i1026" DrawAspect="Content" ObjectID="_1384599817" r:id="rId11"/>
				</w:object>
            */

            // Might want to get the parent object node and get the original size.
            // Or, assuming one shape per object, deal with it in the w:object test.
            wxXmlNode* imageData = FindChildNode(wxT("v:imagedata"), node);
            if (imageData)
            {
                wxString imageId = imageData->GetAttribute(wxT("r:id"), wxEmptyString);
                if (!imageId.IsEmpty())
                {
                    wxString graphicName;
                    wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + imageId);
                    if (it != m_relationIdToTarget.end())
                    {
                        wxString filename = wxFileNameFromPath(it->second);

                        int idx = m_imageNames.Index(filename);
                        if (idx != -1)
                        {
                            if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                                return false;

                            wxString svgFilename;
                            wxRichTextImageBlock imageBlock;
                            bool loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1);
                            if (!loadedImage || !imageBlock.IsOk())
                            {
                                // Nothing
                            }
                            else if (loadedImage && imageBlock.IsOk())
                            {
                                wxRichTextImage* rti = new wxRichTextImage(imageBlock);

                                if (rti)
                                {
                                    rti->SetAttributes(attr);                                            

                                    ApplyCurrentURL(parent, rti, attr);

                                    wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                                    parent->AppendChild(rti);

#ifdef wxHAVE_RICHTEXT2
                                    // Avoid clash with Jutoh output, if name starts with "image"
                                    wxString fname(wxFileNameFromPath(filename));
                                    FileUtilities::StripExtension(fname);
                                    if (fname.Find(wxT("image")) == 0)
                                        fname = wxString(wxT("imported-")) + fname;

                                    rti->GetProperties().SetProperty(wxT("Name"), fname);
#endif
                                }
                            }
                        }
                    }
                }
            }
        }

        // Remove old code when we're sure about the new code
#ifndef wxHAVE_RICHTEXT2
        else if (node_name == wxT("pic:pic"))
        {
            // TODO: pic:nvPicPr, pic:spPr
            wxXmlNode* blipFill = FindChildNode(wxT("pic:blipFill"), node);
            if (blipFill)
            {
                wxXmlNode* blip = FindChildNode(wxT("a:blip"), blipFill);
                if (blip)
                {
                    wxString graphicName;

                    bool isEmbed = false;
                    bool isLink = false;
                    wxString blipId;
                    
                    if (blip->HasAttribute(wxT("r:embed")))
                    {
                        isEmbed = true;
                        blipId = blip->GetAttribute(wxT("r:embed"), wxEmptyString);
                    }
                    else if (blip->HasAttribute(wxT("r:link")))
                    {
                        isLink = true;
                        blipId = blip->GetAttribute(wxT("r:link"), wxEmptyString);
                    }
                    
                    wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + blipId);
                    if (it != m_relationIdToTarget.end())
                    {
                        wxRichTextImageBlock imageBlock;
                        bool loadedImage = false;
                        wxString svgFilename;

                        if (isEmbed)
                        {
                            wxString filename = wxFileNameFromPath(it->second);
                            int idx = m_imageNames.Index(filename);
                            if (idx != -1)
                            {
                                if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                                    return false;

                                loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1);
                            }
                        }
                        else if (isLink)
                        {
                            wxString originalFilename = it->second;
                            wxString filename = originalFilename;
                            filename = FileUtilities::URLToNativePath(filename);
#if 0
                            if (filename.Find(wxT("file://")) == 0)
                            {
                                wxFileName f = wxFileSystem::URLToFileName(filename);
                                filename = f.GetFullPath();
                            }
#endif
                            if (!wxFileExists(filename))
                            {
                                wxASSERT(!GetSourceFilename().IsEmpty());
                                wxString f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
                                if (wxFileExists(f))
                                    filename = f;
                                else
                                {
                                    f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + filename;
                                    if (wxFileExists(f))
                                        filename = f;
                                }
                            }

                            if (wxFileExists(filename))
                            {
                                if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                                    return false;

                                wxString svgFilename;
                                loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1, true /* load directly */);
                            }
                            else
                                Log(wxString::Format(_("Sorry, could not find linked image file %s."), filename.c_str()));
                        }

                        if (!loadedImage || !imageBlock.IsOk())
                        {
                            // Nothing
                        }
                        else if (loadedImage && imageBlock.IsOk())
                        {
                            wxRichTextImage* rti = new wxRichTextImage(imageBlock);

                            if (rti)
                            {
                                rti->SetAttributes(attr);                                            

#ifdef wxHAVE_RICHTEXT2
                                // Avoid clash with Jutoh output, if name starts with "image"
                                wxString fname(wxFileNameFromPath(filename));
                                FileUtilities::StripExtension(fname);
                                if (fname.Find(wxT("image")) == 0)
                                    fname = wxString(wxT("imported-")) + fname;
                                rti->GetProperties().SetProperty(wxT("Name"), fname);
#endif
                                ApplyCurrentURL(parent, rti, attr);

                                wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                                parent->AppendChild(rti);
                            }
                        }
                    }
                }
            }
        }
#endif
        else if (node_name == wxT("w:pict"))
        {
            // TODO: v:shapetype
            wxXmlNode* shape = FindChildNode(wxT("v:shape"), node);
            wxXmlNode* rectNode = FindChildNode(wxT("v:rect"), node);
            wxXmlNode* shapeOrRect = NULL;
            if (shape)
                shapeOrRect = shape;
            else if (rectNode)
                shapeOrRect = rectNode;

            wxXmlNode* textBoxNode = NULL;
            wxXmlNode* imageData = NULL;
            if (shapeOrRect)
            {
                textBoxNode = FindChildNode(wxT("v:textbox"), shapeOrRect);
                imageData = FindChildNode(wxT("v:imagedata"), shapeOrRect);
            }

            //bool foundContent = false;
            if (shape && imageData)
            {
#ifdef wxHAVE_RICHTEXT2
                wxString styleStr = shape->GetAttribute(wxT("style"), wxEmptyString);
                if (!styleStr.IsEmpty() && GetRespectSpecifiedImageSize())
                {
                    wxRichTextHTMLAdvHandler htmlHandler;
                    wxString widthStr = GetStyleAttributeValue(styleStr, wxT("width"));
                    if (!widthStr.IsEmpty())
                        attr.GetTextBoxAttr().GetWidth() = htmlHandler.ParseRichTextDimension(widthStr, false /* allow points */);
                    wxString heightStr = GetStyleAttributeValue(styleStr, wxT("height"));
                    if (!heightStr.IsEmpty())
                        attr.GetTextBoxAttr().GetHeight() = htmlHandler.ParseRichTextDimension(heightStr, false /* allow points */);
                }
#endif
                wxString graphicName;

                wxString rId = imageData->GetAttribute(wxT("r:id"), wxEmptyString);
                wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + rId);
                if (it != m_relationIdToTarget.end())
                {
                    wxString filename = wxFileNameFromPath(it->second);

                    int idx = m_imageNames.Index(filename);
                    if (idx != -1)
                    {
                        if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                            return false;

                        wxString svgFilename;
                        wxRichTextImageBlock imageBlock;
                        bool loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1);
                        if (!loadedImage || !imageBlock.IsOk())
                        {
                            // Nothing
                        }
                        else if (loadedImage && imageBlock.IsOk())
                        {
                            wxRichTextImage* rti = new wxRichTextImage(imageBlock);                                    

                            if (rti)
                            {
                                rti->SetAttributes(attr);
#ifdef wxHAVE_RICHTEXT2
                                // Avoid clash with Jutoh output, if name starts with "image"
                                wxString fname(wxFileNameFromPath(filename));
                                FileUtilities::StripExtension(fname);
                                if (fname.Find(wxT("image")) == 0)
                                    fname = wxString(wxT("imported-")) + fname;
                                rti->GetProperties().SetProperty(wxT("Name"), fname);
#endif
                                ApplyCurrentURL(parent, rti, attr);

                                wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                                parent->AppendChild(rti);
                            }
                        }
                    }
                    else
                    {
                        wxString originalFilename = it->second;
                        wxString filename = originalFilename;

                        filename = FileUtilities::URLToNativePath(filename);
#if 0
                        if (filename.Find(wxT("file://")) == 0)
                        {
                            wxFileName f = wxFileSystem::URLToFileName(filename);
                            filename = f.GetFullPath();
                        }
#endif

                        if (!wxFileExists(filename))
                        {
                            wxASSERT(!GetSourceFilename().IsEmpty());
                            wxString f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
                            if (wxFileExists(f))
                                filename = f;
                            else
                            {
                                f = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + filename;
                                if (wxFileExists(f))
                                    filename = f;
                            }
                        }

                        if (wxFileExists(filename))
                        {
                            if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                                return false;

                            wxRichTextImageBlock imageBlock;
                            wxString svgFilename;
                            bool loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1, true /* load directly */);
                            if (!loadedImage || !imageBlock.IsOk())
                            {
                                // Nothing
                            }
                            else if (loadedImage && imageBlock.IsOk())
                            {
                                wxRichTextImage* rti = new wxRichTextImage(imageBlock);                                    

                                if (rti)
                                {
                                    rti->SetAttributes(attr);
#ifdef wxHAVE_RICHTEXT2
                                    // Avoid clash with Jutoh output, if name starts with "image"
                                    wxString fname(wxFileNameFromPath(filename));
                                    FileUtilities::StripExtension(fname);
                                    if (fname.Find(wxT("image")) == 0)
                                        fname = wxString(wxT("imported-")) + fname;
                                    rti->GetProperties().SetProperty(wxT("Name"), fname);
#endif
                                    ApplyCurrentURL(parent, rti, attr);

                                    wxASSERT( wxDynamicCast(parent, wxRichTextParagraph) != NULL );

                                    parent->AppendChild(rti);
                                }
                            }
                        }
                        else
                            Log(wxString::Format(_("Sorry, could not find linked image file %s."), filename.c_str()));
                    }
                }
            }
#ifdef wxHAVE_RICHTEXT2
            else if (shapeOrRect)
            {
                // Try parsing a text box with hierarchy w:pict - v:rect/v:shape - v:textbox - w:txbxContent
                if (textBoxNode)
                {
                    wxRichTextHTMLAdvHandler htmlHandler;
                    wxString styleStr = shapeOrRect->GetAttribute(wxT("style"), wxEmptyString);
                    if (!styleStr.IsEmpty())
                    {
                        wxString widthStr = GetStyleAttributeValue(styleStr, wxT("width"));
                        if (!widthStr.IsEmpty())
                            attr.GetTextBoxAttr().GetWidth() = htmlHandler.ParseRichTextDimension(widthStr, false /* allow points */);

                        wxString heightStr = GetStyleAttributeValue(styleStr, wxT("height"));
                        if (!heightStr.IsEmpty())
                            attr.GetTextBoxAttr().GetHeight()  = htmlHandler.ParseRichTextDimension(heightStr, false /* allow points */);

                        // v:rect has this for margins: mso-wrap-distance-left:56.7pt;mso-wrap-distance-right:0pt;
                        wxString wrapLeft = GetStyleAttributeValue(styleStr, wxT("mso-wrap-distance-left"));
                        if (!wrapLeft.IsEmpty())
                        {
                            attr.GetTextBoxAttr().GetMargins().GetLeft() = htmlHandler.ParseRichTextDimension(wrapLeft, false /* allow points */);
                            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
                        }

                        wxString wrapRight = GetStyleAttributeValue(styleStr, wxT("mso-wrap-distance-right"));
                        if (!wrapLeft.IsEmpty())
                        {
                            attr.GetTextBoxAttr().GetMargins().GetRight() = htmlHandler.ParseRichTextDimension(wrapRight, false /* allow points */);
                            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());
                        }

                        wxString wrapTop = GetStyleAttributeValue(styleStr, wxT("mso-wrap-distance-top"));
                        if (!wrapTop.IsEmpty())
                        {
                            attr.GetTextBoxAttr().GetMargins().GetTop() = htmlHandler.ParseRichTextDimension(wrapTop, false /* allow points */);
                            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
                        }

                        wxString wrapBottom = GetStyleAttributeValue(styleStr, wxT("mso-wrap-distance-bottom"));
                        if (!wrapBottom.IsEmpty())
                        {
                            attr.GetTextBoxAttr().GetMargins().GetBottom() = htmlHandler.ParseRichTextDimension(wrapBottom, false /* allow points */);
                            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());
                        }
                    }

                    wxString strokeColour = shapeOrRect->GetAttribute(wxT("strokecolor"), wxEmptyString);
                    wxString strokeWeight = shapeOrRect->GetAttribute(wxT("strokeweight"), wxEmptyString);
                    wxString inset = textBoxNode->GetAttribute(wxT("inset"), wxEmptyString);

                    if (!strokeColour.IsEmpty())
                        attr.GetTextBoxAttr().GetBorder().SetColour(wxColour(strokeColour));
                    if (!strokeWeight.IsEmpty())
                    {
                        attr.GetTextBoxAttr().GetBorder().SetWidth(htmlHandler.ParseRichTextDimension(strokeWeight, true /* allow points */));
                        attr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
                    }
                    if (!inset.IsEmpty())
                    {
                        wxArrayString paddingArray;
                        paddingArray = DataUtilities::StringToArray(inset, wxT(","));
                        if (paddingArray.GetCount() == 4)
                        {
                            attr.GetTextBoxAttr().GetPadding().GetLeft() = htmlHandler.ParseRichTextDimension(paddingArray[0], false /* allow points */);
                            attr.GetTextBoxAttr().GetPadding().GetTop() = htmlHandler.ParseRichTextDimension(paddingArray[1], false /* allow points */);
                            attr.GetTextBoxAttr().GetPadding().GetRight() = htmlHandler.ParseRichTextDimension(paddingArray[2], false /* allow points */);
                            attr.GetTextBoxAttr().GetPadding().GetBottom() = htmlHandler.ParseRichTextDimension(paddingArray[3], false /* allow points */);
                        }
                    }

                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT( para != NULL );

                    if (para)
                    {
                        wxRichTextBox* box = new wxRichTextBox;
                        box->GetAttributes() = attr;
                        para->AppendChild(box);

                        wxRichTextCompositeObject* p = box;
                        WriteDOCXChildren(textBoxNode, & p, 2);
                    }
                }
                else
                {
                    // Not a text box; perhaps a horizontal rule.
                    if (shapeOrRect->HasAttribute(wxT("o:hralign")) || shapeOrRect->HasAttribute(wxT("o:hr"))
                        || shapeOrRect->HasAttribute(wxT("o:hrpct")))
                    {
                        wxString hrStyle(shapeOrRect->GetAttribute(wxT("style"), wxEmptyString));
                        wxString hrAlign(shapeOrRect->GetAttribute(wxT("o:hralign"), wxEmptyString));
                        // Can be "t". What else? Maybe this is 'true'
                        //wxString hr(shapeOrRect->GetAttribute(wxT("o:hr"), wxEmptyString));
                        // Can be "gray", or RGB colour prefixed by #.
                        wxString fillColourStr(shapeOrRect->GetAttribute(wxT("fillcolor"), wxEmptyString));
                        // Not sure what stroked does (t/f)
                        //wxString stroked(rectNode->GetAttribute(wxT("stroked"), wxEmptyString));
                        // 't' if using solid colour, not shade
                        wxString noShade(shapeOrRect->GetAttribute(wxT("o:hrnoshade"), wxEmptyString));

                        wxString widthStr = GetStyleAttributeValue(hrStyle, wxT("width"));
                        wxString heightStr = GetStyleAttributeValue(hrStyle, wxT("height"));
                        wxString percentStr = shapeOrRect->GetAttribute(wxT("o:hrpct"), wxEmptyString);
                        int percent = wxAtoi(percentStr) / 10;

                        if (fillColourStr.Find(wxT('#')) == wxNOT_FOUND)
                        {
                            wxColour colour(fillColourStr);
                            if (colour.IsOk())
                                fillColourStr = colour.GetAsString(wxC2S_HTML_SYNTAX);
                            else
                                fillColourStr = wxEmptyString;
                        }
                        else
                            fillColourStr.UpperCase();

                        wxRichTextHRuleInfo info;
#if 1
                        // Shaded doesn't work in ADE, so make it work by default.
                        info.SetStyle(wxRichTextHRuleInfo::Style_Default);
#else
                        info.SetStyle(noShade == wxT('t') ? wxRichTextHRuleInfo::Style_SolidBorder : wxRichTextHRuleInfo::Style_Shaded);
#endif
                        info.SetColour(fillColourStr);
                        info.SetBackgroundColour(fillColourStr);
                        if (widthStr != wxT("0"))
                            info.SetWidth(widthStr);

                        // If o:hrpct is absent, it's 100%. If it's zero, we use an absolute width.
                        if (percentStr.IsEmpty())
                            info.SetWidth(wxT("100%"));
                        else if (percent > 0)
                            info.SetWidth(wxString::Format(wxT("%d%%"), percent));
                        if (heightStr != wxT("0"))
                            info.SetHeight(heightStr);
                        if (hrAlign == wxT("center"))
                            info.SetAlignment(wxRichTextHRuleInfo::Alignment_Centre);
                        else if (hrAlign == wxT("left"))
                            info.SetAlignment(wxRichTextHRuleInfo::Alignment_Left);
                        else if (hrAlign == wxT("right"))
                            info.SetAlignment(wxRichTextHRuleInfo::Alignment_Right);

                        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                        wxASSERT( para != NULL );

                        if (para && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
                        {
                            wxRichTextHRuleObjectTemplate::AppendHRule(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), parent, info);
                        }
                    }
                }
            }
#endif
        }
        else if (node_name == wxT("w:commentRangeStart"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString id = node->GetAttribute(wxT("w:id"), wxEmptyString);
            wxRichTextNoteInfo info;
            if (FindComment(id, info.m_text, info.m_author, info.m_initials, info.m_date) && GetSpecialObjectTemplates())
            {
                if (info.m_initials.IsEmpty() && !info.m_author.IsEmpty())
                {
                    wxString initials = DataUtilities::GetInitialsForName(info.m_author);
                    if (initials.Length() > 1)
                        info.m_initials = initials;
                }

                wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("comment"));
                if (templ && parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                {
                    wxRichTextField* field = new wxRichTextField;
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("object-name"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));
                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("Tag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("TagId"), id);
                    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("!"));
                    info.TransferTo(field->GetProperties());
                    parent->AppendChild(field);
                }
            }
#endif
        }
        else if (node_name == wxT("w:commentRangeEnd"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString id = node->GetAttribute(wxT("w:id"), wxEmptyString);
            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("comment"));
                if (templ && parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                {
                    wxRichTextField* field = new wxRichTextField;
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("object-name"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("Tag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("TagId"), id);
                    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("!"));
                    parent->AppendChild(field);
                }
            }
#endif
        }
        else if (node_name == wxT("w:annotationRef"))
        {
        }
        else if (node_name == wxT("w:commentReference"))
        {
        }
        else if (node_name == wxT("w:smartTagPr"))
        {
        }
        else if (node_name == wxT("m:rPr"))
        {
        }
        else if (node_name == wxT("w:moveTo") || node_name == wxT("w:moveFrom"))
        {
            // Editing markers; need to take into account children
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("w:moveToRangeStart"))
        {
        }
        else if (node_name == wxT("w:moveToRangeEnd"))
        {
        }
        else if (node_name == wxT("w:moveFromRangeStart"))
        {
        }
        else if (node_name == wxT("w:moveFromRangeEnd"))
        {
        }
        else if (node_name == wxT("m:oMath") || node_name == wxT("m:r") || node_name == wxT("m:t") || node_name == wxT("m:oMathPara"))
        {
            // m:t is plain text
            WriteDOCXChildren(node, parentPtr, documentDepth+1, & attr, currentListStyleName, currentListLevel, currentListNumber);
        }
        else if (node_name == wxT("pic:pic"))
        {
            // Processed elsewhere
        }
        else if (node_name == wxT("a:gradFill"))
        {
        }
        else
        {
            Log(wxString::Format(_("Unrecognised element: %s"), node_name.c_str()));
        }

        node = node->GetNext();
    } // while(node)

#if 0
    if (!result)
    {
        wxLogDebug(wxT("Result = 0"));
    }
#endif

    return result;
}

// Drawing object non-visual properties
bool wxRichTextDOCXHandler::ParseNonVisualObjectProperties(wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
    )
{
    // wp:docPr
    // Drawing Object Non-Visual Properties
    // Can include <a:hlinkClick>
    wxXmlNode* linkClick = FindChildNode(wxT("a:hlinkClick"), node);
    if (linkClick)
    {
        wxString targetId = linkClick->GetAttribute(wxT("r:id"), wxEmptyString);
        wxString anchor = node->GetAttribute(wxT("w:anchor"), wxEmptyString);
        wxString hyperlink;

        if (!targetId.IsEmpty())
        {
            wxDOCXStringToStringHashMap::iterator it = m_relationIdToTarget.find(m_currentXMLFilename + wxT(":") + targetId);
            if (it != m_relationIdToTarget.end())
            {
                hyperlink = it->second;
            }
        }

        if (!anchor.IsEmpty())
            hyperlink += (wxString(wxT("#")) + GetValidBookmark(anchor));

        if (!hyperlink.IsEmpty())
            PushHyperlink(hyperlink);
    }
#ifdef wxHAVE_RICHTEXT2
    wxString name = node->GetAttribute(wxT("name"), wxEmptyString);
    wxString title = node->GetAttribute(wxT("title"), wxEmptyString);
    wxString descr = node->GetAttribute(wxT("descr"), wxEmptyString);

    if (!name.IsEmpty())
        properties.SetProperty(wxT("Name"), name);
    if (!title.IsEmpty())
        properties.SetProperty(wxT("Title"), title);
    if (!descr.IsEmpty())
        properties.SetProperty(wxT("Description"), descr);
#endif
    return true;
}

// Detect where in the paragraph a page break is
bool wxRichTextDOCXHandler::CountContentBeforeAndAfterPageBreak(wxXmlNode* node, int& contentBeforeCount, int& contentAfterCount)
{
    bool countingBefore = true;
    bool countingAfter = false;
    return CountContentBeforeAndAfterPageBreak(node, countingBefore, countingAfter, contentBeforeCount, contentAfterCount);
}

bool wxRichTextDOCXHandler::CountContentBeforeAndAfterPageBreak(wxXmlNode* node, bool& countingBefore, bool& countingAfter, int& contentBeforeCount, int& contentAfterCount)
{
    wxString name = node->GetName();
    if ((name == wxT("w:br") && node->GetAttribute(wxT("w:type"), wxEmptyString) == wxT("page"))
        || name == wxT("w:sectPr")
        )
    {
        countingBefore = false;
        countingAfter = true;
    }
    else if (name == wxT("v:shape") || name == wxT("w:object") || name == wxT("w:pict") ||
             name == wxT("w:drawing") || name == wxT("wp:inline") || name == wxT("a:graphic") || name == wxT("a:graphicData") ||
             name == wxT("w:t") || name == wxT("w:tab") || name == wxT("w:br") ||
             name == wxT("w:softHyphen") || name == wxT("w:noBreakHyphen") ||
             name == wxT("w:bookmarkStart") || name == wxT("w:bookmarkEnd") ||
             name == wxT("w:sym") || name == wxT("w:instrText") || name == wxT("w:fldSimple") || name == wxT("w:fldChar") ||
             name == wxT("w:footnoteReference") || name == wxT("w:endnoteReference") || name == wxT("w:hyperlink"))
    {
        if (countingBefore)
            contentBeforeCount ++;
        if (countingAfter)
            contentAfterCount ++;
    }

    wxXmlNode *child = node->GetChildren();
    while (child)
    {
        CountContentBeforeAndAfterPageBreak(child, countingBefore, countingAfter, contentBeforeCount, contentAfterCount);
        child = child->GetNext();
    }

    return true;
}

// Applies the current url/bookmark to the object
bool wxRichTextDOCXHandler::ApplyCurrentURL(wxRichTextCompositeObject* parent, wxRichTextObject* obj, const wxRichTextAttr& originalAttr)
{
    // We can have nested bookmarks, so emit all but first bookmarks if we have several on the go.
    size_t i;
    if (m_bookmarkStackNames.GetCount() > 0)
    {
        for (i = 0; i < m_bookmarkStackNames.GetCount()-1; i++)
        {
            wxString bookmarkName = m_bookmarkStackNames[i];
            
#ifdef wxHAVE_RICHTEXT2
            if (GetRefTemplate() && FindReferenceRecord(bookmarkName))
            {
                // Do nothing if we're creating ref objects instead of bookmarks
            }
            else
#endif
            {
                // Only ever store one bookmark with the same name
                if (m_bookmarkStackUsageCounts[i] == 0)
                {
                    if (GetSpecialObjectTemplates())
                    {
                        if (bookmarkName != wxT("_GoBack") && bookmarkName.Find(wxT("OLE_LINK")) == wxNOT_FOUND)
                        {
                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, bookmarkName);
                            m_bookmarkStackUsageCounts[i] ++;
                        }
                    }
                }
            }
        }
    }

    wxString bookmarkName;
    if (m_bookmarkStackNames.GetCount() > 0)
    {
        int idx = m_bookmarkStackNames.GetCount()-1;
        bookmarkName = m_bookmarkStackNames[idx];

        // Only ever store one bookmark with the same name
        if (m_bookmarkStackUsageCounts[idx] > 0)
            bookmarkName = wxEmptyString;
        else
            m_bookmarkStackUsageCounts[idx] ++;
    }

    // _GoBack seems to be for internal Word use only
    if (bookmarkName == wxT("_GoBack") || bookmarkName.Find(wxT("OLE_LINK")) != wxNOT_FOUND)
        bookmarkName = wxEmptyString;

#ifdef wxHAVE_RICHTEXT2
    if (!bookmarkName.IsEmpty() && GetRefTemplate() && FindReferenceRecord(bookmarkName))
    {
        // Do nothing if we're creating ref objects instead of bookmarks
        bookmarkName = wxEmptyString;
    }
#endif
    
    wxRichTextAttr attr = originalAttr;

    wxString hyperlink = GetHyperlinkHead();

    if (!bookmarkName.IsEmpty() && !hyperlink.IsEmpty())
    {
        // If we have both a bookmark and a URL, output the bookmark
        // as an object.
        if (GetSpecialObjectTemplates())
        {
            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, bookmarkName);
            bookmarkName = wxEmptyString;
        }
    }
    
    wxRichTextURLParser urlParser;
    
    if (!bookmarkName.IsEmpty())
        urlParser.SetBookmark(bookmarkName);
    
    if (!hyperlink.IsEmpty())
        urlParser.SetURL(hyperlink);

    if (urlParser.HasBookmark() || urlParser.HasURL())
        attr.SetURL(wxRichTextSpecialObject::SetActualURL(attr.GetURL(), urlParser.CreateContainerURL()));

    obj->SetAttributes(attr);

    return true;
}

// Does this paragraph contain a page break?
bool wxRichTextDOCXHandler::HasPageBreak(const wxXmlNode* node)
{
    if (node->GetName() == wxT("w:br"))
    {
        wxString value = node->GetAttribute(wxT("w:type"), wxEmptyString);
        if (value == wxT("page"))
            return true;
    }

    // Actually, reply on m_pendingParagraphBreak or we'll prematurely beak.
#if 0
    if (node->GetName() == wxT("w:sectPr"))
        return true;
#endif
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (HasPageBreak(child))
            return true;

        child = child->GetNext();
    }

    return false;
}

// Does this paragraph have significant content before and after this object?
bool wxRichTextDOCXHandler::HasContentBeforeAndAfter(wxRichTextParagraph* para, wxRichTextObject* obj)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().Find(obj);
    if (!node)
        return false;
    if (node == para->GetChildren().GetFirst() || node == para->GetChildren().GetLast())
        return false;

    bool hasContentBefore = false, hasContentAfter = false;

    {
        wxRichTextObjectList::compatibility_iterator n = node->GetPrevious();
        while (n)
        {
            wxRichTextObject* obj = n->GetData();
            wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
            if (text && !text->GetText().IsEmpty())
            {
                hasContentBefore = true;
                break;
            }
            n = n->GetPrevious();
        }
    }
    
    {
        wxRichTextObjectList::compatibility_iterator n = node;
        while (n)
        {
            wxRichTextObject* obj = n->GetData();
            wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
            if (text && !text->GetText().IsEmpty())
            {
                hasContentAfter = true;
                break;
            }
            n = n->GetNext();
        }
    }

    return hasContentBefore && hasContentAfter;
}

// Use linked styles to see if we can guess what the paragraph was intended to be,
// e.g. when splitting a paragraph that has a page break in it
wxString wxRichTextDOCXHandler::GuessParagraphStyleFromCharacterStyle(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator n = para->GetChildren().GetFirst();
    while (n)
    {
        wxRichTextObject* obj = n->GetData();
        wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
        if (text && !text->GetText().IsEmpty() && text->GetAttributes().HasCharacterStyleName())
        {
            wxDOCXStringToStringHashMap::iterator it = m_styleNameToLinkedStyleId.find(text->GetAttributes().GetCharacterStyleName());
            if (it != m_styleNameToLinkedStyleId.end())
            {
                wxString styleId = it->second;

                wxString s = FindStyleNameForStyleId(styleId);
                if (!s.IsEmpty())
                {
                    wxString paraStyleName = s;
                    if (m_richTextBuffer->GetStyleSheet()->FindParagraphStyle(paraStyleName))
                    {
                        return paraStyleName;
                    }
                }
            }
        }
        n = n->GetNext();
    }

    return wxEmptyString;
}

// Processes field text and adds suitable content if recognised
// See http://office.microsoft.com/en-us/word-help/field-codes-xe-index-entry-field-HP005186216.aspx
bool wxRichTextDOCXHandler::ProcessField(const wxString& fieldText, wxRichTextCompositeObject* parent, const wxString& fieldPart, const wxRichTextAttr* attr)
{
    // Parse field XE "Text" [Switches]
    wxDOCXField field;
    bool success = false;
    if (!fieldText.IsEmpty())
        success = field.ParseField(fieldText);
    else
    {
        // If there is no field text, it means we already parsed it and added it to
        // the stack, awaiting and "end" part of the field.
        if (m_fields.GetCount() > 0)
        {
            field = m_fields[m_fields.GetCount()-1];
            success = true;
        }
    }

    if (success)
    {
        if (field.GetType() == wxT("xe"))
        {
#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            // We need to be able to interpret \: as a regular :
            // replace \: with $COLON$, then replace.
            wxString fieldData = field.GetData();
            fieldData.Replace(wxT("\\:"), wxT("$COLON$"));
            wxArrayString entries = DataUtilities::StringToArray(fieldData, wxT(":"));

            size_t i;
            for (i = 0; i < entries.GetCount(); i++)
                entries[i].Replace(wxT("$COLON$"), wxT(":"));

            wxString entry;
            wxString key1;
            wxString key2;
            wxString key3;
            wxString seeReference;
            wxString type(wxT("0")); // normal index entry

            // Reverse ordering since in Jutoh, entry is the most specific (last in hierarchy)
            if (entries.GetCount() > 4)
            {
                entry = entries[entries.GetCount()-1];
                key1 = entries[0];
                key2 = entries[1];
                key3 = entries[2];
                // So we don't actually lose the text of entries beyond our 4-level implementation
                size_t j;
                for (j = 3; j < entries.GetCount()-1; j++)
                {
                    key3 << wxT(", ") << entries[j];
                }
            }
            else if (entries.GetCount() == 4)
            {
                entry = entries[3];
                key1 = entries[0];
                key2 = entries[1];
                key3 = entries[2];
            }
            else if (entries.GetCount() == 3)
            {
                entry = entries[2];
                key1 = entries[0];
                key2 = entries[1];
            }
            else if (entries.GetCount() == 2)
            {
                entry = entries[1];
                key1 = entries[0];
            }
            else if (entries.GetCount() > 0) // Catch all
            {
                entry = entries[0];
            }

            if (field.HasSwitch(wxT("t")))
            {
                wxString seeValue = field.FindSwitchValue(wxT("t"));
                wxString seeValueLower = seeValue.Lower();
                wxString seeAlso = wxT("see also");
                wxString see = wxT("see");
                if (seeValueLower.Find(seeAlso) == 0)
                {
                    seeReference = seeValue.Mid(seeAlso.Length() + 1);
                    type = wxT("2");
                }
                else if (seeValueLower.Find(see) == 0)
                {
                    seeReference = seeValue.Mid(see.Length() + 1);
                    type = wxT("1");
                }
            }

            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(wxT("index-entry"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.SetProperty(wxT("Entry"), entry);
                        specialObject.SetProperty(wxT("Key1"), key1);
                        specialObject.SetProperty(wxT("Key2"), key2);
                        specialObject.SetProperty(wxT("Key3"), key3);
                        if (!seeReference.IsEmpty())
                        {
                            specialObject.SetProperty(wxT("Type"), type);
                            specialObject.SetProperty(wxT("See"), seeReference);
                        }
                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                        if (obj && attr && !attr->IsDefault())
                            obj->SetAttributes(*attr);
                    }
                }
            }
#else
            Log(_("Index mark currently unsupported."));
#endif
        }
        else if (field.GetType() == wxT("hyperlink"))
        {
            if (fieldPart == wxT("separate"))
            {
                wxString url = field.GetData();
                wxString bookmark;
                if (field.HasSwitch(wxT("l")))
                    bookmark = field.FindSwitchValue(wxT("l"));
                // /o is the switch for screen tip, but no need to parse it

                wxString hyperlink = url;
                if (!bookmark.IsEmpty())
                    hyperlink += (wxString(wxT("#")) + GetValidBookmark(bookmark));

                m_fields.Add(field);

                PushHyperlink(hyperlink);

                // If we have any bookmarks, we ought to emit them now
            }
            else if (fieldPart == wxT("end"))
            {
                PopHyperlink();

                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
            }
        }
        else if (field.GetType() == wxT("index"))
        {
        }
        else if (field.GetType() == wxT("toc"))
        {
        }
#ifdef wxHAVE_RICHTEXT2
        else if (field.GetType() == wxT("date") && GetImportCrossReferences() &&
                GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("date")))
        {
            // http://www.bettersolutions.com/word/WOO733/LA446216511.htm
            if (fieldPart == wxT("separate"))
            {
                m_fields.Add(field);
                m_capturedText = wxEmptyString;
                SetCaptureText(true);
            }
            else if (fieldPart == wxT("end"))
            {
                wxString format = field.FindSwitchValue(wxT("@"));
                // TODO: translate h:mm am/pm, dddd, MMMM d etc.

                wxString value = m_capturedText;
                wxRichTextSpecialObject specialObject(wxT("date"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.SetProperty(wxT("Field-Value"), value);
                        specialObject.SetProperty(wxT("Field-Date"), wxEmptyString);
                        specialObject.SetProperty(wxT("Field-Date format"), wxT("$year$-$month-number-zero-padded$-$day-zero-padded$"));
                        specialObject.SetProperty(wxT("Field-Date mode"), wxT("Dynamic"));
                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                        if (obj)
                            specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                        if (obj && attr && !attr->IsDefault())
                            obj->SetAttributes(*attr);
                    }
                }

                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
                m_capturedText = wxEmptyString;
                SetCaptureText(false);
            }
        }
#endif
#ifdef wxHAVE_RICHTEXT2
        else if (field.GetType() == wxT("seq") && GetImportCrossReferences() &&
                GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("sequence")))
        {
            // http://www.bettersolutions.com/word/WOO733/VS342132521.htm
            if (fieldPart == wxT("separate"))
            {
                m_fields.Add(field);
                m_capturedText = wxEmptyString;
                SetCaptureText(true);
            }
            else if (fieldPart == wxT("end"))
            {
                wxString data = field.GetData();
                wxString value = m_capturedText;
                wxString category, bookmark;
                if (data.Find(wxT(' ')) != wxNOT_FOUND)
                {
                    category = data.BeforeFirst(wxT(' '));
                    bookmark = data.AfterFirst(wxT(' '));
                }
                else
                {
                    category = data;

                    // If we don't have a bookmark (id), make one up.
                    wxString hex(DataUtilities::GenerateRandomHexNumber(3));
                    bookmark = wxString::Format(wxT("%s-%s"), category.c_str(), hex.c_str());
                }
                wxRichTextReferenceRecord* refRecord = FindOrCreateReferenceRecord(bookmark);
                refRecord->m_type = wxRichTextReferenceRecord::Sequence;

                // Add the sequence definition if it doesn't yet exist
                int idx = GetExtraStyles().GetSequenceDefinitions().FindDefinition(category);
                if (idx == wxNOT_FOUND)
                {
                    wxRichTextSequenceDefinition def(category);
                    GetExtraStyles().GetSequenceDefinitions().AddDefinition(def);
                    idx = (int) (GetExtraStyles().GetSequenceDefinitions().GetDefinitions().GetCount()-1);
                }
                wxRichTextSequenceDefinition& def = GetExtraStyles().GetSequenceDefinitions().GetDefinitions()[idx];
                if (field.HasSwitch(wxT("Arabic")))
                    def.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
                else if (field.HasSwitch(wxT("Alphabetic")) || field.HasSwitch(wxT("ALPHABETIC")))
                    def.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER;
                else if (field.HasSwitch(wxT("alphabetic")))
                    def.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER;
                else if (field.HasSwitch(wxT("roman")))
                    def.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER;
                else if (field.HasSwitch(wxT("Roman")) || field.HasSwitch(wxT("ROMAN")))
                    def.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER;
                // Not implemented: Ordinal (1st, 2nd, 3rd), CardText (One, Two, Three),
                // Hex, DollarText, Upper, Lower, FirstCap, Caps (title case)

                wxRichTextSpecialObject specialObject(wxT("sequence"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.SetProperty(wxT("Field-Category"), category);
                        specialObject.SetProperty(wxT("Field-Name"), bookmark);
                        specialObject.SetProperty(wxT("Field-Value"), value);
                        if (field.HasSwitch(wxT("r")))
                        {
                            wxString resetTo(field.FindSwitchValue(wxT("r")));
                            specialObject.SetProperty(wxT("Field-Formula"), resetTo);
                        }
                        else if (field.HasSwitch(wxT("c")))
                        {
                            specialObject.SetProperty(wxT("Field-Formula"), wxT("+0"));
                        }
                        else if (field.HasSwitch(wxT("s")))
                        {
                            // TODO: Resets the sequence number at the heading level following the "s".
                            // For example, { SEQ figure \s 2 } starts numbering at the Heading 2 style.
                        }
                        else if (field.HasSwitch(wxT("h")))
                        {
                            // TODO: Hides the field result. Use it to refer to a Seq field in a cross-reference
                            // without printing the number. For example, you might want to refer to a numbered
                            // chapter but not print the chapter number.
                            // The \h switch doesn't hide the field result if a Format (\*) switch is also present.
                        }

                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                        if (obj)
                        {
                            specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                            if (attr && !attr->IsDefault())
                                obj->SetAttributes(*attr);
                        }
                    }
                }

                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
                m_capturedText = wxEmptyString;
                SetCaptureText(false);
            }
        }
#endif
        else if ((field.GetType() == wxT("ref") || field.GetType() == wxT("pageref"))
#ifdef wxHAVE_RICHTEXT2
                && GetImportCrossReferences() && GetRefTemplate() && GetCrossRefTemplate()
#endif
                )
        {
#ifdef wxHAVE_RICHTEXT2
            if (GetRefTemplate() && GetCrossRefTemplate())
            {
                if (fieldPart == wxT("separate"))
                {
                    m_fields.Add(field);
                    m_capturedText = wxEmptyString;
                    SetCaptureText(true);
                }
                else if (fieldPart == wxT("end"))
                {
                    wxString name = GetValidBookmark(field.GetData());
                    wxString content = m_capturedText;
                    wxRichTextReferenceRecord* refRecord = FindOrCreateReferenceRecord(name);
                    refRecord->m_usageCount ++;

                    wxRichTextSpecialObject specialObject(wxT("cross-ref"), GetSpecialObjectTemplates());
                    if (specialObject.IsValid() && specialObject.GetTemplate())
                    {
                        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                        wxASSERT(para != NULL);

                        if (para != NULL)
                        {
                            // See: http://www.bettersolutions.com/word/WOO733/LR345728511.htm
                            // Note that we don't have as many options as ODT/Jutoh, because
                            // it simply takes text from ref-bracketed content rather than intelligently
                            // deciding where to get it from. So the insert-cross-reference function in Word
                            // will place bookmarks at different points rather than storing different formats.
                            // However, Jutoh will still be able to cope with this method.

                            wxString format;
                            bool hyperlink = field.HasSwitch(wxT("h"));
                            if (field.GetType() == wxT("pageref"))
                                format = wxT("Page");
                            else if (field.HasSwitch(wxT("p")))
                                format = wxT("Above/below");
                            else if (field.HasSwitch(wxT("w")))
                                format = wxT("Number with context");
                            else
                                format = wxT("Text"); // the default

                            // Don't know if it's Sequence, Reference or Bookmark yet so assume
                            // Bookmark.
                            specialObject.SetProperty(wxT("FieldType"), wxT("cross-ref"));
                            specialObject.SetProperty(wxT("Field-Type"), wxT("Bookmark"));

                            specialObject.SetProperty(wxT("Field-Link"), (wxString(wxT("#")) + name));
                            specialObject.SetProperty(wxT("Field-Value"), content);
                            if (format == wxT("Page"))
                                specialObject.SetProperty(wxT("Field-Page number"), content);
                            else
                                specialObject.SetProperty(wxT("Field-Page number"), wxEmptyString);

                            specialObject.SetProperty(wxT("Field-Format"), format);
                            specialObject.SetProperty(wxT("Field-Hyperlink"), hyperlink);
                            specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                            wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(para, specialObject);
                            if (obj)
                                specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                            if (obj && attr && !attr->IsDefault())
                                obj->SetAttributes(*attr);
                        }
                    }

                    if (m_fields.GetCount() > 0)
                        m_fields.RemoveAt(m_fields.GetCount()-1);
                    m_capturedText = wxEmptyString;
                    SetCaptureText(false);
                }
            }
#endif
        }
        else if (field.GetType() == wxT("pageref") && GetImportCrossReferences())
        {
#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS && defined(wxHAVE_RICHTEXT2)
            if (fieldPart == wxT("separate"))
            {
                m_fields.Add(field);
                m_capturedText = wxEmptyString;
                SetCaptureText(true);
            }
            else if (fieldPart == wxT("end"))
            {
                wxString url = field.GetData();
                if (GetSpecialObjectTemplates())
                {
                    wxRichTextSpecialObject specialObject(wxT("cross-ref"), GetSpecialObjectTemplates());
                    if (specialObject.IsValid() && specialObject.GetTemplate())
                    {
                        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                        wxASSERT(para != NULL);

                        if (para != NULL)
                        {
#if 0
                            specialObject.SetProperty(wxT("Field-Link"), (wxString(wxT("#")) + GetValidBookmark(url)));
                            specialObject.SetProperty(wxT("Field-Page link text"), m_capturedText);
                            specialObject.SetProperty(wxT("Field-Hyperlink text"), wxT("here"));
#endif
                            specialObject.SetProperty(wxT("FieldType"), wxT("page-ref"));
                            specialObject.SetProperty(wxT("Field-Link"), (wxString(wxT("#")) + GetValidBookmark(url)));
                            specialObject.SetProperty(wxT("Field-Value"), m_capturedText);
                            specialObject.SetProperty(wxT("Field-Type"), wxT("Bookmark"));
                            specialObject.SetProperty(wxT("Field-Format"), wxT("Page"));
                            specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                            wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                            if (obj)
                                specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                            if (obj && attr && !attr->IsDefault())
                                obj->SetAttributes(*attr);
                        }
                    }
                }
                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
                m_capturedText = wxEmptyString;
                SetCaptureText(false);
            }
#else
            Log(wxT("Pageref currently unsupported."));
#endif
        }
        else if (field.GetType() == wxT("page"))
        {
#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (fieldPart == wxT("separate"))
            {
                m_fields.Add(field);
                m_capturedText = wxEmptyString;
                SetCaptureText(true);
            }
            else if (fieldPart == wxT("end"))
            {
                wxString url = field.GetData();
                if (GetSpecialObjectTemplates())
                {
                    wxRichTextSpecialObject specialObject(wxT("page-number"), GetSpecialObjectTemplates());
                    if (specialObject.IsValid() && specialObject.GetTemplate())
                    {
                        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                        wxASSERT(para != NULL);

                        if (para != NULL)
                        {
                            wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                            if (obj && attr && !attr->IsDefault())
                                obj->SetAttributes(*attr);
                        }
                    }
                }
                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
                m_capturedText = wxEmptyString;
                SetCaptureText(false);
            }
#else
            Log(wxT("Page number currently unsupported."));
#endif
        }
#ifdef wxHAVE_RICHTEXT2
        else if (field.GetType() == wxT("citation") && GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("bib-ref")))
        {
#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (fieldPart == wxT("separate"))
            {
                m_fields.Add(field);
                m_capturedText = wxEmptyString;
                SetCaptureText(true);
            }
            else if (fieldPart == wxT("end"))
            {
                wxString data = field.GetData();
                wxRichTextSpecialObject specialObject(wxT("bib-ref"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    if (GetBibliographyDB())
                    {
                        int idx = GetBibliographyDB()->FindByShortName(data);
                        if (idx != wxNOT_FOUND)
                        {
                            wxRichTextBibRef bib = GetBibliographyDB()->GetBibRefs()[idx];
                            bib.SetProperty(wxT("Custom citation"), m_capturedText); // Save the original citation text, we might need it later

                            wxArrayString rtcTypeNames, docxTypeNames;
                            wxRichTextBibRef::GetDOCXTypeMapping(rtcTypeNames, docxTypeNames);

                            wxString bibType = bib.GetProperty(wxT("Type"));
                            int idx2 = docxTypeNames.Index(bibType.Lower());
                            if (idx2 != wxNOT_FOUND)
                                bib.SetProperty(wxT("Type"), rtcTypeNames[idx2]);

                            bib.CopyTo(specialObject);
                        }
                    }

                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                        if (obj && attr && !attr->IsDefault())
                            obj->SetAttributes(*attr);
                    }
                }
                if (m_fields.GetCount() > 0)
                    m_fields.RemoveAt(m_fields.GetCount()-1);
                m_capturedText = wxEmptyString;
                SetCaptureText(false);
            }
#else
            Log(wxT("Citations currently unsupported."));
#endif
        }
#endif
    }

    return true;
}

// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
// to massage it for HTML.
wxString wxRichTextDOCXHandler::GetValidBookmark(const wxString& bookmark)
{
    wxString bm(bookmark);
    bm.Replace(wxT(":"), wxT("_"));
    bm.Replace(wxT(" "), wxT("_"));
    bm.Replace(wxT("#"), wxEmptyString);
    return bm;
}

// Finds a node in the children
wxXmlNode* wxRichTextDOCXHandler::FindChildNode(const wxString& name, const wxXmlNode* root) const
{
    wxXmlNode* node = root->GetChildren();
    while (node)
    {
        if (node->GetName() == name)
        {
            return node;
        }
        node = node->GetNext();
    }
    return NULL;
}

// Finds an attribute value in the children
wxString wxRichTextDOCXHandler::FindChildAttributeValue(const wxString& nodeName, const wxString& attrName, const wxXmlNode* root) const
{
    wxString value;
    wxXmlNode* node = FindChildNode(nodeName, root);
    if (node)
        node->GetAttribute(attrName, & value);

    return value;
}

// Returns the text under the given node
wxString wxRichTextDOCXHandler::GetNodeContent(const wxXmlNode* const node)
{
    wxString content;
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (child->GetType() == wxXML_TEXT_NODE)
            content += child->GetContent();
        child = child->GetNext();
    }
    return content;
}

wxXmlNode* wxRichTextDOCXHandler::FindXmlBranch(const wxArrayString &node_names,
        wxXmlNode* root)
{
    const wxXmlNode* node = root; // Currently compared node (const to guard
    // XML content during processing)
    int level(node_names.Count()); // Number of levels to dive into

    // Cycle through all the levels we have requested names for
    while (node && level)
    {
        // On each level seek through all siblings searching for matching name
        do
        {
            // We can stop searching on the current level if we just found the matching node
            if (node->GetName() == node_names[node_names.Count() - level])
            {
                if (--level) // If there still is next level,
                    // next level will be children of the found node
                    node = node->GetChildren();
                break; // Anyways we exit the current siblings loop
            }
        } while ((node = node->GetNext()));
    }
    // We remove guarding const to allow for the result to be used freely
    return const_cast<wxXmlNode*> (node);
}

const wxXmlNode* wxRichTextDOCXHandler::FindXmlBranch(
        const wxArrayString &node_names, const wxXmlNode* const root)
{
    // We can safely use non-const version for const parameters as we know
    // for sure it actually does not modify the XML content.
    // So just remove (and restore) constness formally.
    return FindXmlBranch(node_names, const_cast<wxXmlNode*> (root));
}

const wxString wxRichTextDOCXHandler::GetTypeDescription(
        const wxXmlNode * const node) const
{
    static const wxChar * const description[] =
    { wxT("wxXML_ELEMENT_NODE"), wxT("wxXML_ATTRIBUTE_NODE"), wxT("wxXML_TEXT_NODE"), wxT("wxXML_CDATA_SECTION_NODE"), wxT("wxXML_ENTITY_REF_NODE"), wxT("wxXML_ENTITY_NODE"), wxT("wxXML_PI_NODE"), wxT("wxXML_COMMENT_NODE"), wxT("wxXML_DOCUMENT_NODE"), wxT("wxXML_DOCUMENT_TYPE_NODE"), wxT("wxXML_DOCUMENT_FRAG_NODE"), wxT("wxXML_NOTATION_NODE"), wxT("wxXML_HTML_DOCUMENT_NODE") };

    return description[node->GetType() - 1];
}

wxString wxRichTextDOCXHandler::GetReadableStyleName(const wxString& name)
{
    wxString name1(name);
    name1.Replace(wxT("_20_"), wxT(" "));
    return name1;
}

// Get the value of a CSS-like attribute
wxString wxRichTextDOCXHandler::GetStyleAttributeValue(const wxString& styleStr, const wxString& attrName)
{
    int pos = styleStr.Find(attrName + wxT(":"));
    if (pos != wxNOT_FOUND)
    {
        wxString value = styleStr.Mid(pos).AfterFirst(wxT(':')).BeforeFirst(wxT(';'));
        return value;
    }
    else
        return wxEmptyString;
}

#ifdef wxHAVE_RICHTEXT2
// Add/subtract dim2 to/from dim1 if we can convert the unit. Use this to reduce width/height
// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
bool wxRichTextDOCXHandler::AddDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2, int sign)
{
    if (dim1.IsValid() && dim2.IsValid())
    {
        if (dim1.GetUnits() == dim2.GetUnits())
            dim1.SetValue(dim1.GetValue() + (sign * dim2.GetValue()), dim1.GetUnits());
        else if (dim1.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && dim2.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            int dpi = 96;
            if (m_scaler)
                dpi = int(0.5 + (m_scaler->GetPixelsPerMMWidth() / 25.4));

            wxTextAttrDimensionConverter converter(dpi);
            if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                dim1.SetValue(dim1.GetValue() + (sign * converter.GetPixels(dim2)), wxTEXT_ATTR_UNITS_PIXELS);
            else if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                dim1.SetValue(dim1.GetValue() + (sign * converter.GetTenthsMM(dim2)), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
    }

    return true;
}

bool wxRichTextDOCXHandler::SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2)
{
    return AddDimension(dim1, dim2, -1);
}
#endif

// Get buffer from obj or m_richTextBuffer
wxRichTextBuffer* wxRichTextDOCXHandler::GetBuffer(wxRichTextObject* obj) const
{
    if (obj)
    {
        wxRichTextBuffer* buf = obj->GetBuffer();
        if (buf)
            return buf;
    }
    return m_richTextBuffer;
}

void wxRichTextDOCXHandler::Log(const wxString& msg)
{
    if (!m_errorLog.IsEmpty() && msg != wxT("\n"))
        m_errorLog += wxT("\n");
    m_errorLog += msg;
}

// Use progress notifier to notify app about progress.
bool wxRichTextDOCXHandler::Notify(const wxString& msg)
{
    if (GetProgress())
        return GetProgress()->UpdateDetail(msg);
    else
        return true;
}

// Load name -> filename map from HTML file
bool wxRichTextDOCXHandler::LoadHtmlImageMapping(const wxString& sourceFilename)
{
    if (sourceFilename.IsEmpty())
        return false;

    wxString htmlFilename = sourceFilename;
    FileUtilities::StripExtension(htmlFilename);
    htmlFilename += wxT(".html");

    if (wxFileExists(htmlFilename))
    {
        m_htmlImageNames.Clear();
        m_htmlImageFilenames.Clear();

        wxString encoding = FileUtilities::FindHtmlEncoding(htmlFilename);
        wxFileInputStream stream(htmlFilename);
        
        wxSimpleHtmlParser parser;
        if (parser.ParseStream(stream, encoding))
        {
            wxSimpleHtmlTag* tag = parser.GetTopLevelTag()->GetChildren();
            
            while (tag)
            {
                if (tag->NameIs(wxT("img")))
                {
                    if (tag->IsOpen())
                    {
                        wxString imageFilename, name;
                        tag->GetAttributeValue(imageFilename, wxT("src"));
                        tag->GetAttributeValue(name, wxT("name"));

                        if (!name.IsEmpty() && m_htmlImageNames.Index(name) == wxNOT_FOUND)
                        {
                            m_htmlImageNames.Add(name);
                            m_htmlImageFilenames.Add(imageFilename);
                        }
                    }
                }
                tag = tag->GetNext();
            }
        }
    }

    return true;
}

bool wxRichTextDOCXHandler::HasHtmlImageMapping() const
{
    return m_htmlImageNames.GetCount() > 0;
}

wxString wxRichTextDOCXHandler::GetHtmlImageForName(const wxString& name) const
{
    int idx = m_htmlImageNames.Index(name);
    if (idx != -1)
    {
        wxString filename = m_htmlImageFilenames[idx];
        if (!m_sourceFilename.IsEmpty())
            filename = FileUtilities::AppendPaths(wxPathOnly(m_sourceFilename), filename);
        return filename;
    }
    else
        return wxEmptyString;
}

// Pop hyperlink from the stack, if there is one
wxString wxRichTextDOCXHandler::PopHyperlink()
{
    if (m_currentHyperlinkNames.GetCount() > 0)
    {
        wxString url = m_currentHyperlinkNames[m_currentHyperlinkNames.GetCount()-1];
        m_currentHyperlinkNames.RemoveAt(m_currentHyperlinkNames.GetCount()-1);
        return url;
    }
    else
        return wxEmptyString;
}

// Get most recent hyperlink
wxString wxRichTextDOCXHandler::GetHyperlinkHead() const
{
    if (m_currentHyperlinkNames.GetCount() > 0)
        return m_currentHyperlinkNames[m_currentHyperlinkNames.GetCount()-1];
    else
        return wxEmptyString;
}

// Finds the Unicode character for the Wingding symbol,
// or returns -1 if not found or not implemented.
int wxRichTextDOCXHandler::FindUnicodeForWingding(int w, wxString& descr)
{
    InitWingdingUnicodeMapping();

    int idx = m_wingdingMappingFrom.Index(w);
    if (idx == -1)
        return -1;
    int ch = m_wingdingMappingTo[idx];
    if (ch == 0)
    {
        descr = m_wingdingMappingNames[idx];
        return -1;
    }
    else
        return ch;
}

#define ADDWINGDING(a, b, name) m_wingdingMappingFrom.Add(a); m_wingdingMappingTo.Add(b); m_wingdingMappingNames.Add(name)

// Create mapping from Wingdings to Unicode
// See http://www.alanwood.net/demos/wingdings.html
void wxRichTextDOCXHandler::InitWingdingUnicodeMapping()
{
    if (m_wingdingMappingFrom.GetCount() > 0)
        return;

    ADDWINGDING(33, 9999, wxT("pencil"));
    ADDWINGDING(34, 9986, wxT("scisssors"));
    ADDWINGDING(35, 9985, wxT("scissors cutting"));
    ADDWINGDING(36, 128083, wxT("eyeglasses"));
    ADDWINGDING(37, 128276, wxT("bell"));
    ADDWINGDING(38, 128214, wxT("book"));
    ADDWINGDING(39, 0, wxT("candle"));
    ADDWINGDING(40, 9742, wxT("black telephone"));
    ADDWINGDING(41, 9990, wxT("telephone location sign"));
    ADDWINGDING(42, 9993, wxT("envelope"));
    ADDWINGDING(43, 0, wxT("envelop with address and stamp"));
    ADDWINGDING(44, 128234, wxT("closed mailbox with lowered flag"));
    ADDWINGDING(45, 128235, wxT("closed mailbox with raised flag"));
    ADDWINGDING(46, 128236, wxT("open mailbox with raised flag"));
    ADDWINGDING(47, 128237, wxT("open mailbox with lowered flag"));
    ADDWINGDING(48, 128193, wxT("file folder"));
    ADDWINGDING(49, 128194, wxT("open file folder"));
    ADDWINGDING(50, 128196, wxT("page facing up"));
    ADDWINGDING(51, 0, wxT("printed page"));
    ADDWINGDING(52, 0, wxT("stack of printed pages"));
    ADDWINGDING(53, 0, wxT("filing cabinet"));
    ADDWINGDING(54, 8987, wxT("hourglass"));
    ADDWINGDING(55, 9000, wxT("keyboard"));
    ADDWINGDING(56, 0, wxT("mouse"));
    ADDWINGDING(57, 0, wxT("trackball"));
    ADDWINGDING(58, 128187, wxT("personal computer"));
    ADDWINGDING(59, 0, wxT("hard disk"));
    ADDWINGDING(60, 128190, wxT("floppy disk"));
    ADDWINGDING(61, 0, wxT("5.25in floppy disk"));
    ADDWINGDING(62, 9991, wxT("tape drive"));
    ADDWINGDING(63, 9997, wxT("writing hand"));
    ADDWINGDING(64, 0, wxT("writing left hand"));
    ADDWINGDING(65, 9996, wxT("victory hand"));
    ADDWINGDING(66, 128076, wxT("OK hand sign"));
    ADDWINGDING(67, 128077, wxT("thumbs up sign"));
    ADDWINGDING(68, 128078, wxT("thumbs down sign"));
    ADDWINGDING(69, 9756, wxT("white left pointing index"));
    ADDWINGDING(70, 9758, wxT("white right pointing index"));
    ADDWINGDING(71, 9757, wxT("white up pointing index"));
    ADDWINGDING(72, 9759, wxT("white down pointing index"));
    ADDWINGDING(73, 9995, wxT("raised hand"));
    ADDWINGDING(74, 9786, wxT("white smiling face"));
    ADDWINGDING(75, 128528, wxT("neutral face"));
    ADDWINGDING(76, 9785, wxT("white frowning face"));
    ADDWINGDING(77, 128163, wxT("bomb"));
    ADDWINGDING(78, 9760, wxT("skull and crossbones"));
    ADDWINGDING(79, 9872, wxT("white flag"));
    ADDWINGDING(80, 128681, wxT("trangular flag on post"));
    ADDWINGDING(81, 9992, wxT("airplane"));
    ADDWINGDING(82, 9788, wxT("white sun with rays"));
    ADDWINGDING(83, 128167, wxT("droplet"));
    ADDWINGDING(84, 10052, wxT("snowflake"));
    ADDWINGDING(85, 0, wxT("white latin cross"));
    ADDWINGDING(86, 10014, wxT("shadowed white latin cross"));
    ADDWINGDING(87, 0, wxT("celtic cross"));
    ADDWINGDING(88, 10016, wxT("maltese cross"));
    ADDWINGDING(89, 10117, wxT("star of david"));
    ADDWINGDING(90, 9770, wxT("star and crescent"));
    ADDWINGDING(91, 9775, wxT("yin yang"));
    ADDWINGDING(92, 2384, wxT("Devanagari Om"));
    ADDWINGDING(93, 9784, wxT("wheel of dharma"));
    ADDWINGDING(94, 9800, wxT("aries"));
    ADDWINGDING(95, 9801, wxT("taurus"));
    ADDWINGDING(96, 9802, wxT("gemini"));
    ADDWINGDING(97, 9803, wxT("cancer"));
    ADDWINGDING(98, 9804, wxT("leo"));
    ADDWINGDING(99, 9805, wxT("virgo"));
    ADDWINGDING(100, 9806, wxT("libra"));
    ADDWINGDING(101, 9807, wxT("scorpio"));
    ADDWINGDING(102, 9808, wxT("sagittarius"));
    ADDWINGDING(103, 9809, wxT("capricorn"));
    ADDWINGDING(104, 9810, wxT("aquarius"));
    ADDWINGDING(105, 9811, wxT("pisces"));
    ADDWINGDING(106, 38, wxT("ampersand (italic, lower-case)"));
    ADDWINGDING(107, 38, wxT("ampersand (italic)"));
    ADDWINGDING(108, 9679, wxT("black circle"));
    ADDWINGDING(109, 10061, wxT("shadowed white circle"));
    ADDWINGDING(110, 9632, wxT("black square"));
    ADDWINGDING(111, 9633, wxT("white square"));
    ADDWINGDING(112, 0, wxT("bold white square"));
    ADDWINGDING(113, 10065, wxT("lower right shadowed white square"));
    ADDWINGDING(114, 10066, wxT("upper right shadowed white square"));
    ADDWINGDING(115, 11047, wxT("black medium lozenge"));
    ADDWINGDING(116, 10731, wxT("black lozenge"));
    ADDWINGDING(117, 9670, wxT("black diamond"));
    ADDWINGDING(118, 10070, wxT("black diamond minus white X"));
    ADDWINGDING(119, 11045, wxT("black medium diamond"));
    ADDWINGDING(120, 8999, wxT("X in a rectangle box"));
    ADDWINGDING(121, 9043, wxT("APL functional symbol quad up caret"));
    ADDWINGDING(122, 8984, wxT("place of interest sign"));
    ADDWINGDING(123, 10048, wxT("white florette"));
    ADDWINGDING(124, 10047, wxT("black florette"));
    ADDWINGDING(125, 10077, wxT("Heavy double turned comma quotation mark ornament"));
    ADDWINGDING(126, 10078, wxT("Heavy double comma quotation mark ornament"));
    ADDWINGDING(127, 9647, wxT("white vertical rectangle"));
    ADDWINGDING(128, 9450, wxT("circled digit zero"));
    ADDWINGDING(129, 9312, wxT("circled digit one"));
    ADDWINGDING(130, 9313, wxT("circled digit two"));
    ADDWINGDING(131, 9314, wxT("circled digit three"));
    ADDWINGDING(132, 9315, wxT("circled digit four"));
    ADDWINGDING(133, 9316, wxT("circled digit five"));
    ADDWINGDING(134, 9317, wxT("circled digit six"));
    ADDWINGDING(135, 9318, wxT("circled digit seven"));
    ADDWINGDING(136, 9319, wxT("circled digit eight"));
    ADDWINGDING(137, 9320, wxT("circled digit nine"));
    ADDWINGDING(138, 9321, wxT("circled digit ten"));
    ADDWINGDING(139, 9471, wxT("negative circled digit zero"));
    ADDWINGDING(140, 10102, wxT("dingbat negative circled digit one"));
    ADDWINGDING(141, 10103, wxT("dingbat negative circled digit two"));
    ADDWINGDING(142, 10104, wxT("dingbat negative circled digit three"));
    ADDWINGDING(143, 10105, wxT("dingbat negative circled digit four"));
    ADDWINGDING(144, 10106, wxT("dingbat negative circled digit five"));
    ADDWINGDING(145, 10107, wxT("dingbat negative circled digit six"));
    ADDWINGDING(146, 10108, wxT("dingbat negative circled digit seven"));
    ADDWINGDING(147, 10109, wxT("dingbat negative circled digit eight"));
    ADDWINGDING(148, 10110, wxT("dingbat negative circled digit nine"));
    ADDWINGDING(149, 10111, wxT("dingbat negative circled digit ten"));
    ADDWINGDING(150, 0, wxT("Bud and leaf north east"));
    ADDWINGDING(151, 0, wxT("Bud and leaf north west"));
    ADDWINGDING(152, 0, wxT("Bud and leaf south west"));
    ADDWINGDING(153, 0, wxT("Bud and leaf south east"));
    ADDWINGDING(154, 0, wxT("Bold vine leaf north east"));
    ADDWINGDING(155, 0, wxT("Bold vine leaf north west"));
    ADDWINGDING(156, 0, wxT("Bold vine leaf south west"));
    ADDWINGDING(157, 0, wxT("Bold vine leaf south east"));
    ADDWINGDING(158, 193, wxT("middle dot"));
    ADDWINGDING(159, 8226, wxT("bullet"));
    ADDWINGDING(160, 9642, wxT("black small square"));
    ADDWINGDING(161, 9675, wxT("white circle"));
    ADDWINGDING(162, 11093, wxT("heavy large cirle"));
    ADDWINGDING(163, 0, wxT("extra bold white circle"));
    ADDWINGDING(164, 9673, wxT("fisheye"));
    ADDWINGDING(165, 9678, wxT("bullseye"));
    ADDWINGDING(166, 0, wxT("Upper right shadowed white circle"));
    ADDWINGDING(167, 9642, wxT("black small square"));
    ADDWINGDING(168, 9723, wxT("white medium square"));
    ADDWINGDING(169, 0, wxT("Black three pointed star"));
    ADDWINGDING(170, 10022, wxT("black four pointed star"));
    ADDWINGDING(171, 9733, wxT("black star"));
    ADDWINGDING(172, 10038, wxT("Six pointed black star"));
    ADDWINGDING(173, 10036, wxT("Eight pointed black star"));
    ADDWINGDING(174, 10041, wxT("Twelve pointed black star"));
    ADDWINGDING(175, 10037, wxT("Eight pointed pinwheel star"));
    ADDWINGDING(176, 0, wxT("Square register mark"));
    ADDWINGDING(177, 8982, wxT("Position indicator"));
    ADDWINGDING(178, 10209, wxT("White concave-sided diamond"));
    ADDWINGDING(179, 8977, wxT("Square lozenge"));
    ADDWINGDING(180, 0, wxT("Question mark in white diamond"));
    ADDWINGDING(181, 10026, wxT("Circled white star"));
    ADDWINGDING(182, 10032, wxT("Shadowed white star"));
    ADDWINGDING(183, 128336, wxT("Clock face one oclock"));
    ADDWINGDING(184, 128337, wxT("Clock face two oclock"));
    ADDWINGDING(185, 128338, wxT("Clock face three oclock"));
    ADDWINGDING(186, 128339, wxT("Clock face four oclock"));
    ADDWINGDING(187, 128340, wxT("Clock face five oclock"));
    ADDWINGDING(188, 128341, wxT("Clock face six oclock"));
    ADDWINGDING(189, 128342, wxT("Clock face seven oclock"));
    ADDWINGDING(190, 128343, wxT("Clock face eight oclock"));
    ADDWINGDING(191, 128344, wxT("Clock face nine oclock"));
    ADDWINGDING(192, 128345, wxT("Clock face ten oclock"));
    ADDWINGDING(193, 128346, wxT("Clock face eleven oclock"));
    ADDWINGDING(194, 128347, wxT("Clock face twelve oclock"));
    ADDWINGDING(195, 0, wxT("White arrow pointing downwards then curving leftwards"));
    ADDWINGDING(196, 0, wxT("White arrow pointing downwards then curving rightwards"));
    ADDWINGDING(197, 0, wxT("White arrow pointing upwards then curving leftwards"));
    ADDWINGDING(198, 0, wxT("White arrow pointing upwards then curving rightwards"));
    ADDWINGDING(199, 0, wxT("White arrow pointing leftwards then curving upwards"));
    ADDWINGDING(200, 0, wxT("White arrow pointing rightwards then curving upwards"));
    ADDWINGDING(201, 0, wxT("White arrow pointing leftwards then curving downwards"));
    ADDWINGDING(202, 0, wxT("White arrow pointing rightwards then curving downwards"));
    ADDWINGDING(203, 0, wxT("Quilt square 2"));
    ADDWINGDING(204, 0, wxT("Black quilt square 2"));
    ADDWINGDING(205, 0, wxT("Leaf counterclockwise south west"));
    ADDWINGDING(206, 0, wxT("Leaf counterclockwise north west"));
    ADDWINGDING(207, 0, wxT("Leaf counterclockwise south east"));
    ADDWINGDING(208, 0, wxT("Leaf counterclockwise north east"));
    ADDWINGDING(209, 0, wxT("Leaf north west"));
    ADDWINGDING(210, 0, wxT("Leaf south west"));
    ADDWINGDING(211, 0, wxT("Leaf north east"));
    ADDWINGDING(212, 0, wxT("Leaf south east"));
    ADDWINGDING(213, 9003, wxT("Erase to the left"));
    ADDWINGDING(214, 8998, wxT("Erase to the right"));
    ADDWINGDING(215, 0, wxT("Three-D top-lighted leftwards arrowhead"));
    ADDWINGDING(216, 10146, wxT("Three-D top-lighted rightwards arrowhead"));
    ADDWINGDING(217, 0, wxT("Three-D right-lighted upwards arrowhead"));
    ADDWINGDING(218, 0, wxT("Three-D left-lighted downwards arrowhead"));
    ADDWINGDING(219, 0, wxT("Circled heavy white leftwards arrow"));
    ADDWINGDING(220, 10162, wxT("Circled heavy white rightwards arrow"));
    ADDWINGDING(221, 0, wxT("Circled heavy white upwards arrow"));
    ADDWINGDING(222, 0, wxT("Circled heavy white downwards arrow"));
    ADDWINGDING(223, 0, wxT("Wide-headed leftwards arrow"));
    ADDWINGDING(224, 0, wxT("Wide-headed rightwards arrow"));
    ADDWINGDING(225, 0, wxT("Wide-headed upwards arrow"));
    ADDWINGDING(226, 0, wxT("Wide-headed downwards arrow"));
    ADDWINGDING(227, 0, wxT("Wide-headed north west arrow"));
    ADDWINGDING(228, 0, wxT("Wide-headed north east arrow"));
    ADDWINGDING(229, 0, wxT("Wide-headed south west arrow"));
    ADDWINGDING(230, 0, wxT("Wide-headed south east arrow"));
    ADDWINGDING(231, 0, wxT("Heavy wide-headed leftwards arrow"));
    ADDWINGDING(232, 10132, wxT("Heavy wide-headed rightwards arrow"));
    ADDWINGDING(233, 0, wxT("Heavy wide-headed upwards arrow"));
    ADDWINGDING(234, 0, wxT("Heavy wide-headed downwards arrow"));
    ADDWINGDING(235, 0, wxT("Heavy wide-headed north west arrow"));
    ADDWINGDING(236, 0, wxT("Heavy wide-headed north east arrow"));
    ADDWINGDING(237, 0, wxT("Heavy wide-headed south west arrow"));
    ADDWINGDING(238, 0, wxT("Heavy wide-headed south east arrow"));
    ADDWINGDING(239, 8678, wxT("Leftwards white arrow"));
    ADDWINGDING(240, 8680, wxT("Rightwards white arrow"));
    ADDWINGDING(241, 8679, wxT("Upwards white arrow"));
    ADDWINGDING(242, 8681, wxT("Downwards white arrow"));
    ADDWINGDING(243, 11012, wxT("Left right white arrow"));
    ADDWINGDING(244, 8691, wxT("Up down white arrow"));
    ADDWINGDING(245, 11008, wxT("North east white arrow"));
    ADDWINGDING(246, 11009, wxT("North west white arrow"));
    ADDWINGDING(247, 11011, wxT("South west white arrow"));
    ADDWINGDING(248, 11010, wxT("South east white arrow"));
    ADDWINGDING(249, 9645, wxT("White rectangle"));
    ADDWINGDING(250, 9643, wxT("White small square"));
    ADDWINGDING(251, 10007, wxT("Ballot X"));
    ADDWINGDING(252, 10003, wxT("Check mark"));
    ADDWINGDING(253, 9746, wxT("Ballot box with X (font-weight:bold)"));
    ADDWINGDING(254, 9745, wxT("Ballot box with check (font-weight:bold)"));
    ADDWINGDING(255, 0, wxT("Windows logo"));
}

// Finds the style name for the style id
wxString wxRichTextDOCXHandler::FindStyleNameForStyleId(const wxString& id) const
{
    wxDOCXStringToStringHashMap::const_iterator it = m_styleIdToName.find(id);
    if (it != m_styleIdToName.end())
    {
        return it->second;
    }
    else
        return wxString();
}

#ifdef wxHAVE_RICHTEXT2
// Utilities to help convert bookmarks to references where necessary.

wxRichTextReferenceRecord* wxRichTextDOCXHandler::FindReferenceRecord(const wxString& refName) const
{
    return wxRichTextReferenceUtilities::FindReferenceRecord(m_references, refName);
}

wxRichTextReferenceRecord* wxRichTextDOCXHandler::CreateReferenceRecord(const wxString& refName)
{
    return wxRichTextReferenceUtilities::CreateReferenceRecord(m_references, refName);
}

wxRichTextReferenceRecord* wxRichTextDOCXHandler::FindOrCreateReferenceRecord(const wxString& refName)
{
    return wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(m_references, refName);
}

void wxRichTextDOCXHandler::DeleteReferenceRecord(const wxString& refName)
{
    wxRichTextReferenceUtilities::DeleteReferenceRecord(m_references, refName);
}

wxRichTextObject* wxRichTextDOCXHandler::CreateReferenceTag(wxRichTextParagraph* parent, const wxString& refName, const wxString& tagId, bool isStart)
{
    return wxRichTextReferenceUtilities::CreateReferenceTag(parent, refName, tagId, isStart);
}

void wxRichTextDOCXHandler::ClearReferenceRecords()
{
    wxRichTextReferenceUtilities::ClearReferenceRecords(m_references);
}

// Turn ref objects back into bookmarks if there are no references to it.
int wxRichTextDOCXHandler::ResolveBookmarksOrReferences(wxRichTextBuffer& buffer)
{
    return wxRichTextReferenceUtilities::ResolveBookmarksOrReferences(m_references, buffer);
}

// Set the types of the cross references based on what we've converted the original ref objects to.
int wxRichTextDOCXHandler::FixCrossReferences(wxRichTextBuffer& buffer)
{
    return wxRichTextReferenceUtilities::FixCrossReferences(m_references, buffer);
}

wxRichTextSpecialObjectTemplate* wxRichTextDOCXHandler::GetRefTemplate() const
{
    return wxRichTextReferenceUtilities::GetRefTemplate();
}

wxRichTextSpecialObjectTemplate* wxRichTextDOCXHandler::GetCrossRefTemplate() const
{
    return wxRichTextReferenceUtilities::GetCrossRefTemplate();
}

// Deduce outline style from listified-headings, and reset the list style for these paragraphs
// because they don't work and we use the outline system instead.
bool wxRichTextDOCXHandler::ConvertHeadingsToOutline(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer)
{
    return wxRichTextReferenceUtilities::ConvertHeadingsToOutline(sheet, buffer, GetExtraStyles());
}

// Fix contextual spacing: we can't represent it in Jutoh, so create extra styles
// with the spacing fixed.
// TODO: actually should use the difference between next para spacing and this spacing as per:
// https://docs.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.contextualspacing?view=openxml-2.8.1
// But this is a reasonable approximation.
int wxRichTextDOCXHandler::FixContextualSpacing(wxRichTextParagraphLayoutBox& buffer)
{
    int count = 0;

    wxRichTextIterator it(& buffer, wxRichTextIterator::NORECURSE);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();

        wxRichTextParagraph* previousPara = wxDynamicCast(RichTextUtilities::GetPreviousSibling(para), wxRichTextParagraph);
        wxRichTextParagraph* nextPara = wxDynamicCast(RichTextUtilities::GetNextSibling(para), wxRichTextParagraph);

        if (para->GetAttributes().HasParagraphStyleName())
        {
            bool suppressParaSpacingBefore = false;
            bool suppressParaSpacingAfter = false;
            bool contextualSpacing = false;
            wxRichTextParagraphStyleDefinition* paraDef = m_fastStyleSheet.FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
            wxRichTextAttr attr;
            if (paraDef)
            {
                // Apply defaults
                wxRichTextStyleSheetDefaults styleSheetDefaults(m_fastStyleSheet.GetStyleSheet());
                attr = styleSheetDefaults.GetDefaultAttributes();

                attr.Apply(m_fastStyleSheet.GetStyleMergedWithBase(paraDef));

                // Go up the hierarchy to check on contextual spacing

                wxString styleName = para->GetAttributes().GetParagraphStyleName();
                int count = 0;
                while (!styleName.IsEmpty())
                {
                    // Loop detection
                    if (count > 100)
                        break;
                    wxRichTextParagraphStyleDefinition* p = m_fastStyleSheet.FindParagraphStyle(styleName);
                    if (!p)
                        break;
                    if (p)
                    {
                        const wxRichTextProperties& props = p->GetProperties();
                        if (props.HasProperty(wxT("ContextualSpacing")))
                        {
                            contextualSpacing = true;

                            if (!props.GetPropertyBool(wxT("ContextualSpacing")))
                                contextualSpacing = false;

                            // As soon as we've identified contextual spacing in a style,
                            // or are cancelling it, stop.
                            break;
                        }
                        
                        styleName = p->GetBaseStyle();
                    }

                    count ++;
                }
            }

            if (contextualSpacing)
            {
                if (previousPara && (para->GetAttributes().GetParagraphStyleName() == previousPara->GetAttributes().GetParagraphStyleName()) &&
                    attr.HasParagraphSpacingBefore() && (attr.GetParagraphSpacingBefore() != 0))
                {
                    suppressParaSpacingBefore = true;
                }
                if (nextPara && (para->GetAttributes().GetParagraphStyleName() == nextPara->GetAttributes().GetParagraphStyleName()) &&
                    attr.HasParagraphSpacingAfter() && (attr.GetParagraphSpacingAfter() != 0))
                {
                    suppressParaSpacingAfter = true;
                }

                if (suppressParaSpacingBefore || suppressParaSpacingAfter)
                {
                    wxRichTextAttr newAttr = paraDef->GetStyle();

                    wxString newStyleName = para->GetAttributes().GetParagraphStyleName();
                    if (suppressParaSpacingBefore && suppressParaSpacingAfter)
                    {
                        newStyleName << wxT(" ") << wxT("No Space");
                        newAttr.SetParagraphSpacingBefore(0);
                        newAttr.SetParagraphSpacingAfter(0);
                    }
                    else if (suppressParaSpacingBefore)
                    {
                        newStyleName << wxT(" ") << wxT("No Space Before");
                        newAttr.SetParagraphSpacingBefore(0);
                    }
                    else if (suppressParaSpacingAfter)
                    {
                        newStyleName << wxT(" ") << wxT("No Space After");
                        newAttr.SetParagraphSpacingAfter(0);
                    }

                    newAttr.SetParagraphStyleName(newStyleName);

                    wxRichTextParagraphStyleDefinition* newDef = m_fastStyleSheet.FindParagraphStyle(newStyleName);

                    if (!newDef)
                    {
                        newDef = new wxRichTextParagraphStyleDefinition(* paraDef);
                        newDef->SetName(newStyleName);
                        newDef->SetStyle(newAttr);
                        m_fastStyleSheet.AddParagraphStyle(newDef);
                    }

                    para->GetAttributes().SetParagraphStyleName(newStyleName);

                    count ++;
                }
            }
        }

        wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* obj = node->GetData();
            wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
            wxRichTextBox* box = wxDynamicCast(obj, wxRichTextBox);
            if (table)
            {
                size_t i;
                for (i = 0; i < table->GetChildCount(); i++)
                {
                    wxRichTextCell* cell = wxDynamicCast(table->GetChild(i), wxRichTextCell);
                    if (cell)
                    {
                        count += FixContextualSpacing(* cell);
                    }
                }
            }
            else if (box)
            {
                count += FixContextualSpacing(* box);
            }
            else
            {
                if (wxRichTextSpecialObject::IsBufferObject(obj))
                {
                    // Recurse into other objects that contain a buffer of further content
                    wxRichTextSpecialObject specialObject(obj);
                    wxRichTextBufferObjectInfo info(specialObject);
                    wxRichTextBuffer objBuffer;
                    info.CopyToBuffer(objBuffer);
                    
                    int subcount = FixContextualSpacing(objBuffer);

                    if (subcount > 0)
                    {                    
                        info.CopyFromBuffer(objBuffer);
                        info.CopyTo(specialObject);
                        specialObject.Apply(obj);
                    }
                }
            }

            node = node->GetNext();
        }

        it.NextParagraph();
    }

    return count;
}

// Reset the contextual spacing flags
void wxRichTextDOCXHandler::ResetContextualSpacingFlags()
{
    size_t i;
    for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
    {
        m_fastStyleSheet.GetParagraphStyle(i)->GetProperties().Remove(wxT("ContextualSpacing"));
    }
}

#endif

// Set the number of hard spaces to replace tabs with
void wxRichTextDOCXHandler::SetTabsToSpaces(int n)
{
    if (n > 0)
        m_tabToSpaces = wxString((size_t) n, (wxChar) 160);
    else
        m_tabToSpaces = wxEmptyString;
}

bool wxDOCXGraphicsStyle::ApplyDOCXGraphicsStyleMergedWithBase(
        wxString style_name, t_wxDOCXGraphicsStyleHash styles_map)
{
    // Pointer to the currently found style (if any)
    t_wxDOCXGraphicsStyleHash::iterator it;
    wxDOCXGraphicsStyle* style;

    // We are not allowed to apply default style by "name"
    if (style_name.IsEmpty())
        return false;

    // Apply recurently all the base styles from the current towards default one
    it = styles_map.find(style_name);
    while (it != styles_map.end())
    {
        // Get the style found
        style = it->second;
        // Apply it
        ApplyDOCXGraphicsStyle(style);
        // Return successfully if default style was already applied
        if (style->m_name.IsEmpty())
            return true;
        // And get its base style to continue recursively
        it = styles_map.find(style->m_base_name);
    }
    // Some style was not found, so report failure
    return false;
}

bool wxDOCXGraphicsStyle::ApplyDOCXGraphicsStyle(wxDOCXGraphicsStyle* style)
{
    // Cumulates result to be returned, starting with "no change"
    bool changed = false;

    // Change any not yet changed attributes contained in the given style
    if ((!(flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_TOPMARGIN)) && (style->flags
            & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_TOPMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_TOPMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_BOTTOMMARGIN))
            && (style->flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_BOTTOMMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_BOTTOMMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_LEFTMARGIN)) && (style->flags
            & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_LEFTMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_LEFTMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_RIGHTMARGIN))
            && (style->flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_RIGHTMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_RIGHTMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_HORIZONTALPOS))
            && (style->flags & wxRICHTEXTDOCXGRAPHICSATTR_FLAG_HORIZONTALPOS))
    {
        m_horizontal_pos = style->m_horizontal_pos;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_HORIZONTALPOS;
        changed = true;
    }

    return changed;
}

// Static field definition (to allow for styles to persist between various documents)
// wxRichTextStyleSheet wxRichTextDOCXHandler::m_styleSheet;

// Constructor grabs scale of the window on it's construction.
wxDOCXScaler::wxDOCXScaler(wxWindow* window)
{
    m_emMMScaleFactor = 0.2;

    if (window)
    {
        // Get temporary device context of the window,
        // just to allow for measuring it's dimensions
        wxWindowDC dc(window);
        // Get reference dimensions of window both in pixels and millimeters
        dc.GetSize(&m_wpix, &m_hpix);
        dc.GetSizeMM(&m_wmm, &m_hmm);
        // Compute multiplicative coeficients from milimeters to pixels
        m_width_coef = 10.0 * m_wpix / m_wmm;
        // JACS: don't want distortion, so make the coefficients the same.
        m_height_coef = m_width_coef;
        m_height_coef = 10.0 * m_hpix / m_hmm;
    }
    else
    {
        wxScreenDC dc;
        // Get reference dimensions of window both in pixels and millimeters
        dc.GetSize(&m_wpix, &m_hpix);
        dc.GetSizeMM(&m_wmm, &m_hmm);
        // Compute multiplicative coeficients from milimeters to pixels
        m_width_coef = 10.0 * m_wpix / m_wmm;
        // JACS: don't want distortion, so make the coefficients the same.
        m_height_coef = m_width_coef;
        // m_height_coef = 10.0 * m_hpix / m_hmm;
    }
}

// Returns image (eventually) scaled according to DOCX format ("NN.XXcm") size strings
wxImage wxDOCXScaler::ScaleImage(wxImage *image, wxString odt_width, wxString odt_height)
{
    if (!image->IsOk())
        return *image;

    // Required size
    int width = DOCXHeightCmToPixels(odt_width);
    int height = DOCXHeightCmToPixels(odt_height);

    // Flag cumulating if any resize is needed
    bool resize = false;

    // Filter for too small changes to prevent unnecessary resizing distortions
    if ((static_cast<double>(width) / image->GetWidth()) <= 1.01 &&
            (static_cast<double>(width) / image->GetWidth()) >= 0.99 )
    {
       width = image->GetWidth();
    }
    else
    {
        resize = true;
    };
    if ((static_cast<double>(height) / image->GetHeight()) <= 1.01 &&
            (static_cast<double>(height) / image->GetHeight()) >= 0.99 )
    {
       height = image->GetWidth();
    }
    else
    {
        resize = true;
    };

    // Scale only if needed, return original image otherwise
    if (resize)
        return image->Scale(width, height, wxIMAGE_QUALITY_HIGH);
    else

        return *image;
}

// Converts dxa (20th of a point) to tenths of a mm
int wxDOCXScaler::DXAToTenthsMM(int dxa)
{
    // ((dxa/20) / 72) * 2.54 // cm

    // ((dxa/20) / 72) * 254; // tenths of a mm
    // = (dxa / 1440) * 254
    // = dxa  * 254 / 1440
    // = dxa * 0.176388889

    int value = (int)((double(dxa) * 0.176388889) + 0.5);
    return value;
}

// Converts EMU to tenths of a mm
int wxDOCXScaler::EMUToTenthsMM(long emu)
{
    // 1 cm = 360000 emu
    // 1 mm = 36000 emu
    // 1 tenths of a mm = 3600 emu
    int value = (int) (emu / 3600);
    return value;
}

// Converts eighths of a point to tenths of a mm
int wxDOCXScaler::EighthsPtToTenthsMM(int eighthsPt)
{
    // ((eighthsPt/8) / 72) * 2.54 // cm

    // ((eighthsPt/8) / 72) * 254; // tenths of a mm
    // = (eighthsPt / 576) * 254
    // = eighthsPt * 254 / 576
    // = eighthsPt * 0.440972222

    int value = (int)((double(eighthsPt) * 0.440972222) + 0.5);
    return value;
}

// Converts from 100*em to 10*mm
long wxDOCXScaler::EmToTenthsMM(long em)
{
    // Roughly 5 mm to an em
    long tenthsMM = (int) ((em / GetEmMMScaleFactor() / 10.0) + 0.5);
    return tenthsMM;
}

// Converts from 10*mm to 100*em
long wxDOCXScaler::TenthsMMToEm(long value)
{
    return (int) ((value*GetEmMMScaleFactor() * 10.0) + 0.5);
}

// Convert using whatever units are appropriate to the current content:
// supply a default for this attribute, and the actual type found (if any)
// out of dxa, emu, pct
int wxDOCXScaler::ConvertFromDOCX(long value, const wxString& typeName, const wxString& defaultTypeName, bool* isPercent)
{
    if (isPercent)
        *isPercent = false;
    wxString t = typeName;
    if (t.IsEmpty())
        t = defaultTypeName;
    if (t.IsEmpty())
        t = wxT("dxa");
    if (t == wxT("dxa"))
        return DXAToTenthsMM(value);
    else if (t == wxT("8pt")) // eighths of a point
        return EighthsPtToTenthsMM(value);
    else if (t == wxT("emu"))
        return EMUToTenthsMM(value);
    else if (t == wxT("ch"))
    {
        return EmToTenthsMM(value);
    }
    else if (t == wxT("pct"))
    {
        if (isPercent)
            *isPercent = true;
        return int((double(value) / 50.0) + 0.5);
    }
    else
        return 0;
}

int wxDOCXScaler::ConvertFromDOCX(const wxString& valueStr, const wxString& typeName, const wxString& defaultTypeName, bool* isPercent)
{
    if (valueStr.Find(wxT("%")) != wxNOT_FOUND)
    {
        double value = DataUtilities::LocaleIndependentStringToDouble(valueStr);
        int percent = int(value + 0.5);
        *isPercent = true;
        return percent;
    }
    return ConvertFromDOCX(wxAtol(valueStr), typeName, defaultTypeName, isPercent);
}


WX_DEFINE_OBJARRAY(wxDOCXFieldArray);

void wxDOCXField::Copy(const wxDOCXField& field)
{
    m_type = field.m_type;
    m_data = field.m_data;
    m_switchValues = field.m_switchValues;
    m_switchTypes = field.m_switchTypes;
}

void wxDOCXField::Reset()
{
    m_type = wxEmptyString;
    m_data = wxEmptyString;
    m_switchValues.Clear();
    m_switchTypes.Clear();
}

bool wxDOCXField::ParseField(const wxString& field)
{
    Reset();

    // Probably leading/trailing space should be inserted into document, but
    // ignore that for now.
    wxString f(field);
    f.Trim(true);
    f.Trim(false);

    wxStringParser parser(f);
    if (parser.ConsumeSymbol(m_type, wxT("\\")))
    {
        m_type = m_type.Lower();
        parser.ConsumeSpace();
        if (!parser.IsEmpty())
        {
            if (parser.GetFirst() != wxT('\\'))
                parser.ConsumeString(m_data, wxT("\\"));
        }

        // Now parse switches
        while (!parser.IsEmpty())
        {
            parser.ConsumeSpace();

            if (!parser.IsEmpty() && parser.GetFirst() == wxT('\\'))
            {
                parser.ConsumeFirst();
                if (!parser.IsEmpty())
                {
                    wxString switchType, switchValue;

                    // Syntax is either:
                    // \* generalswitch [arg]
                    // or
                    // \SPECIFICSWITCH [arg] (e.g. \r 1)
                    if (parser.GetFirst() == wxT('*'))
                    {
                        parser.ConsumeFirst();
                        parser.ConsumeSpace();

                        parser.ConsumeSymbol(switchType, wxT("\\"));
                    }
                    else
                    {
                        switchType << parser.GetFirst();
                        parser.ConsumeFirst();
                    }

                    parser.ConsumeSpace();

                    if (!parser.IsEmpty() && parser.GetFirst() != wxT('\\'))
                    {
                        parser.ConsumeString(switchValue, wxT("\\"));
                        parser.ConsumeSpace();
                    }

                    if (!switchType.IsEmpty())
                    {
                        m_switchTypes.Add(switchType);
                        m_switchValues.Add(switchValue);
                    }
                }
                else
                    break;
            }
            else
                break;
        }
    }

    return true;
}

wxString wxDOCXField::FindSwitchValue(const wxString& switchType) const
{
    int idx = m_switchTypes.Index(switchType);
    if (idx != wxNOT_FOUND)
        return m_switchValues[idx];
    else
        return wxEmptyString;
}

bool wxDOCXField::HasSwitch(const wxString& switchType) const
{
    int idx = m_switchTypes.Index(switchType);
    return idx != wxNOT_FOUND;
}

WX_DEFINE_OBJARRAY(wxDOCXListStackArray);

void wxDOCXListStack::Copy(const wxDOCXListStack& item)
{
    Init();
    m_listType = item.m_listType;
    m_numId = item.m_numId;
    ResetListLevels(0);
}

void wxDOCXListStack::ResetListLevels(int from)
{
    size_t i;
    for (i = from; i < 10; i++)
        m_listLevelCount[i] = 0;
}

void wxDOCXListStacks::Copy(const wxDOCXListStacks& stacks)
{
    m_items.Clear();

    size_t i;
    for (i = 0; i < stacks.m_items.GetCount(); i++)
        m_items.Add(stacks.m_items[i]);
}

void wxDOCXListStacks::Clear()
{
    m_items.Clear();
}

void wxDOCXListStacks::Reset()
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        m_items[i].ResetListLevels();
        m_items[i].m_numId = wxEmptyString;
    }
}

int wxDOCXListStacks::FindStack(const wxString& listType)
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
        if (m_items[i].m_listType == listType)
            return (int) i;
    return -1;
}

int wxDOCXListStacks::FindOrCreateStack(const wxString& listType, const wxString& numId)
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
        if (m_items[i].m_listType == listType)
            return (int) i;
    
    wxDOCXListStack stack;
    stack.m_listType = listType;
    stack.m_numId = numId;
    stack.ResetListLevels(0);
    m_items.Add(stack);
    return (int) m_items.GetCount()-1;
}

void wxDOCXListStacks::ResetListLevels(const wxString& listType, const wxString& numId, int from)
{
    int idx = FindOrCreateStack(listType, numId);
    m_items[idx].ResetListLevels(from);
    m_items[idx].m_numId = numId;
}

void wxDOCXListStacks::SetListLevelNumber(const wxString& listType, const wxString& numId, int level, int value)
{
    int idx = FindOrCreateStack(listType, numId);
    m_items[idx].m_listLevelCount[level] = value;
}

void wxDOCXListStacks::IncListLevelNumber(const wxString& listType, const wxString& numId, int level)
{
    int idx = FindOrCreateStack(listType, numId);
    int counter = m_items[idx].m_listLevelCount[level];
    counter ++;
    m_items[idx].m_listLevelCount[level] = counter;
}

int wxDOCXListStacks::GetListLevelNumber(const wxString& listType, const wxString& numId, int level)
{
    int idx = FindOrCreateStack(listType, numId);
    return m_items[idx].m_listLevelCount[level];
}

int wxDOCXListStacks::GetCurrentListLevel(const wxString& listType, const wxString& numId)
{
    int idx = FindOrCreateStack(listType, numId);
    return m_items[idx].m_currentListLevel;
}

void wxDOCXListStacks::SetCurrentListLevel(const wxString& listType, const wxString& numId, int level)
{
    int idx = FindOrCreateStack(listType, numId);
    m_items[idx].m_currentListLevel = level;
}

// 16-bit unsigned integer
static unsigned int getshort(FILE *fp)
{
  int c, c1;
  c = getc(fp);  c1 = getc(fp);
  unsigned int res = ((unsigned int) c) + (((unsigned int) c1) << 8);
  return res;
}

// 16-bit signed integer
static int getsignedshort(FILE *fp)
{
  int c, c1;
  c = getc(fp);  c1 = getc(fp);
#if 0
   // this is not used value, no need to execute it
  int testRes = ((unsigned int) c) + (((unsigned int) c1) << 8);
#endif
  unsigned long res1 = ((unsigned int) c) + (((unsigned int) c1) << 8);
  int res;
  if (res1 > 32767)
    res = (int)(res1 - 65536);
  else
    res = (int)(res1);
  return res;
}

// 32-bit integer
static long getint(FILE *fp)
{
  int c, c1, c2, c3;
  c = getc(fp);  c1 = getc(fp);  c2 = getc(fp);  c3 = getc(fp);
  long res = (long)((long) c) +
         (((long) c1) << 8) +
         (((long) c2) << 16) +
         (((long) c3) << 24);
  return res;
}

/* Placeable metafile header
struct mfPLACEABLEHEADER {
    DWORD  key;         // 32-bit
    HANDLE hmf;         // 16-bit
    RECT   bbox;        // 4x16 bit
    WORD   inch;        // 16-bit
    DWORD  reserved;    // 32-bit
    WORD   checksum;    // 16-bit
};
*/

// See: http://msdn.microsoft.com/en-us/library/windows/desktop/ms534075%28v=vs.85%29.aspx

bool wxDOCXCopyPlaceableToMetafile(const wxString& placeableFilename, wxRect& rect, int& twipsPerInch, wxString& metafilename)
{
    FILE *handle = wxFopen(placeableFilename.c_str(), wxT("rb"));
    if (!handle) return false;

    // Read placeable metafile header, if any
    long key = getint(handle);

    if (key == (long) 0x9AC6CDD7)
    {
        /* long hmf = */ getshort(handle);
        int iLeft, iTop, iRight, iBottom;

        // The bounding rect is in twips
        iLeft = getsignedshort(handle);
        iTop = getsignedshort(handle);
        iRight = getsignedshort(handle);
        iBottom = getsignedshort(handle);

        rect.x = iLeft;
        rect.y = iTop;
        rect.SetRight(iRight);
        rect.SetBottom(iBottom);

        // Number of twips per inch used to represent the image
        // Usually 1440 twips per inch.
        // 720 means 'twice its normal size'
        twipsPerInch = getshort(handle);

        /* long reserved = */ getint(handle);
        /* int checksum = */ getshort(handle);
        /*
        double widthInUnits = (double)right - left;
        double heightInUnits = (double)bottom - top;
        *width = (int)((widthInUnits*1440.0)/inch);
        *height = (int)((heightInUnits*1440.0)/inch);
        */

        metafilename = placeableFilename + wxT(".mf");
        if (wxFileExists(metafilename))
            wxRemoveFile(metafilename);
        FILE* handle2 = wxFopen(metafilename.c_str(), wxT("wb"));
        if (handle2)
        {
            while (!feof(handle))
            {
                putc(getc(handle), handle2);
            }
            fclose(handle);
            fclose(handle2);

            return true;
        }
        else
        {
            fclose(handle);
            return false;
        }
    }
    else
        return false;
}

void wxRichTextDOCXNumberingItem::Init()
{
    m_numId = -1;
    m_abstractNumId = -1;
    size_t i;
    for (i = 0; i < 10; i++)
        m_startOverrides.Add(-1);
}

void wxRichTextDOCXNumberingItem::Copy(const wxRichTextDOCXNumberingItem& item)
{
    m_numId = item.m_numId;
    m_abstractNumId = item.m_abstractNumId;
    m_startOverrides = item.m_startOverrides;
}
