/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtextodtimport.cpp
// Purpose:     ODT (OASIS Open Document) format file handler  implementation
// Author:      Pavel Mendl
// Modified by: Julian Smart
// Created:     2009-01-02
// RCS-ID:      $Id: richtextodt.cpp 64 2009-03-05 09:50:33Z pavel $
// Copyright:   (c) Pavel Mendl, Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __WXMSW__
#include "wx/msw/enhmeta.h"
#endif

#include "wx/wfstream.h"
#include "wx/paper.h"

#include "richtextutils/richtextodtimport.h"
#include "richtextutils/richtextodt.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextindexobject.h"
#include "imageutils/imageblock.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"
#include "uiutils/progressnotifier.h"
#include "uiutils/uiutils.h"

#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtextfootnotes.h"
#include "richtextutils/richtextimageobject.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextnote.h"
#endif
#endif

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextdrawinginfo.h"
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextbibref.h"
#endif

#include "wx/xml/xml.h"
#include "wx/arrstr.h"
#include "wx/tokenzr.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/zipstrm.h"
#include "wx/dcclient.h"
#include "wx/fontenum.h"
#include "xmlutils/htmlparser.h"

#if wxCHECK_VERSION(2,9,0)
#define wxXmlProperty wxXmlAttribute
#else
#define HasAttribute HasProp
#endif

IMPLEMENT_DYNAMIC_CLASS(wxODTGraphicsStyle, wxObject)
IMPLEMENT_VARIANT_OBJECT(wxODTGraphicsStyle)

double GetODTDouble(const wxString &str)
{
    wxString decimal_point = wxString::Format(wxT("%f"), +1.0)[1];
    wxString param = str;
    param.Replace(wxT("."), decimal_point);
    double d;
    param.ToDouble(&d);
    return d;
}

// Convert if necessary
double GetODTCm(const wxString &str)
{
    // Assume default is cm.
    double v = GetODTDouble(str);
    if (str.Find(wxT("in")) != -1)
        v = v * 2.54;
    else if (str.Find(wxT("mm")) != -1)
        v = v / 10.0;
    else if (str.Find(wxT("pt")) != -1)
        v = v / 28.346456692913384;
    return v;
}

static wxString CreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName);

// Not needed now (based on misunderstanding about strange characters, actually introduced when adding wxRTC line breaks)
static wxString RemoveUnwantedCharacters(const wxString& text)
{
    return text;
}

static wxXmlNode* wxXmlFindNode(wxXmlNode* p, const wxString& name)
{
    wxXmlNode* n = p->GetChildren();
    while (n)
    {
        if (n->GetName() == name)
            return n;
        n = n->GetNext();
    }
    return NULL;
}

#ifdef __WXDEBUG__
wxList  wxRichTextODTImportHandler::sm_visitedNodes;
#endif

void wxRichTextODTImportHandler::Init()
{
    m_fontSubstitutionTable = NULL;
    m_fontSubstitutionMethod = FontSubstitution_IfFontNotFound;
    m_ensureEssentialParagraphAttributesSet = true;
    m_maxImageWidth = 800;
    m_maxImageHeight = -1;
    m_maxImageWidthForOptimization = 800;
    m_vectorImageImportScale = 100;
    m_importImages = true;
    m_importRelativePositions = true;
    m_respectSpecifiedImageSize = true;
    m_importCrossReferences = false;
    m_removeDirectCharacterFormattingFromParagraphStyles = false;
    m_defaultFaceName = wxT("Times New Roman");

#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
    m_specialObjectTemplates = NULL;
#endif
    m_progressNotifier = NULL;
    m_applyStyleSheetDefaults = false;
    m_captureText = false;
    m_importVectorImagesAsDrawings = false;
}

void wxRichTextODTImportHandler::Reset()
{
    m_bookmarkStackNames.Clear();
    m_bookmarkStackUsageCounts.Clear();

    m_currentIndexEntry = wxEmptyString;
    m_inIndexEntry = false;
    m_currentIndexKey1 = wxEmptyString;
    m_currentIndexKey2 = wxEmptyString;
    m_currentIndexKey3 = wxEmptyString;

    m_imageFilenames.Clear();
    m_imageNames.Clear();
    m_pageBreaks.Clear();
    m_fastStyleSheet.Clear();
    m_characterStyleStack.Clear();

    m_defaultParagraphAttr = wxRichTextAttr();
    m_defaultCharacterAttr = wxRichTextAttr();
    m_defaultTableAttr = wxRichTextAttr();
    m_defaultTableRowAttr = wxRichTextAttr();
    m_defaultTableColumnAttr = wxRichTextAttr();
    m_defaultTableCellAttr = wxRichTextAttr();

    m_foundDefaultParagraphStyle = wxEmptyString;
    m_defaultPageLayoutName = wxEmptyString;

    m_fontNameMapping.clear();
    m_imageFileNameToGraphicNameMapping.clear();
    m_paragraphStyleNameToListStyleNameMapping.clear();

    m_capturedText = wxEmptyString;
    m_captureText = false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextReferenceUtilities::ClearReferenceRecords(m_references);
#endif

    m_properties.GetDetailedProperties().Clear();

    m_outlineHeadingStyles.Clear();
}

/// Load an image that has previously been extracted to a file
bool wxRichTextODTImportHandler::LoadImageFromFile(const wxString& graphicName, const wxString& name1, wxRichTextImageBlock& imageBlock, wxString& svgFilename, int width, int height, bool loadDirectly)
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

    if (FileUtilities::GetExtension(name).Lower() == wxT("svg") && GetImportVectorImagesAsDrawings())
    {
        svgFilename = filename;
        return true;
    }
    
    // Image is simply read in into hash map keyed by its name
    if (FileUtilities::GetExtension(name).Lower() == wxT("wmf"))
    {
        bool hasSVGFilename = false;
        if (wxFileExists(filename))
        {
            if (GetImportVectorImagesAsDrawings())
                hasSVGFilename = ConvertWMFToSVG(filename, svgFilename);

#ifdef __WXMSW__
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
                            
                return imageBlock.IsOk();
            }
#endif
        }

        if (hasSVGFilename)
        {
            return true;
        }
        else
        {        
            Log(wxString::Format(_("Sorry, could not convert metafile %s to a bitmap."), name.c_str()));
        }

        return false;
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

#if 0
        if (FileUtilities::GetExtension(filename).Lower() == wxT("svm"))
        {
            FILE *ifile, *ofile;
	        ifile = fopen(filename.mb_str(), "rb");
            if (ifile)
            {
                int lastChar = 0, thisChar = 0;
                bool foundStart = false;
                while (thisChar != EOF && !foundStart)
                {
                    thisChar = fgetc(ifile);
                    if ((lastChar == (int) 'B') && (thisChar == 'M'))
                    {
                        foundStart = true;
                        break;
                    }
                    else
                    {
                        lastChar = thisChar;
                    }
                }
                
                if (foundStart)
                {
                    FileUtilities::StripExtension(filename);
                    filename += wxT(".bmp");
                    
                    ofile = fopen(filename.mb_str(), "wb");
                    if (ofile)
                    {
                        fputc(lastChar, ofile);
                        fputc(thisChar, ofile);

                        while (thisChar != EOF)
                        {
                            thisChar = fgetc(ifile);
                            if (thisChar != EOF)
                                fputc(thisChar, ofile);
                        }
                        fclose(ofile);

                        bitmapType = wxBITMAP_TYPE_BMP;
                    }
                }
                fclose(ifile);
            }
        }
#endif

        if (bitmapType != -1)
        {
            wxImage image;
            if (imageBlock.MakeImageBlock(filename, (wxBitmapType) bitmapType, image, false))
            {
                imageBlock.Load(image);
                if (image.IsOk())
                {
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
                            // Work around a problem saving TIFFs due to unseekable streams
                            if (bitmapType == wxBITMAP_TYPE_TIF)
                                bitmapType = wxBITMAP_TYPE_PNG;
                            imageBlock.MakeImageBlock(image, (wxBitmapType) bitmapType, 80);
                        }
                    }

                    if (image.GetWidth() >= wxRICHTEXT_ODT_LARGE_IMAGE_WIDTH || image.GetHeight() >= wxRICHTEXT_ODT_LARGE_IMAGE_HEIGHT)
                    {
                        wxString fname = wxFileNameFromPath(filename);
                        Log(wxString::Format(_("%s is a large image which may cause application performance problems. Consider specifying image resizing."), fname.c_str()));
                    }
                    
                    return imageBlock.IsOk();
                }
            }
            return false;
        }
        return false;
    }
}

/// Convert a WMF to an SVG if possible.
bool wxRichTextODTImportHandler::ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename)
{
    if (!GetImportVectorImagesAsDrawings() || m_wmfToSVGConverter.IsEmpty())
        return false;

    wxString log;
    bool success = wxMetaFileUtils::ConvertWMFToSVG(wmfFilename, svgFilename, m_wmfToSVGConverter, log);
    if (!log.IsEmpty())
        Log(log);

    return success;
}

#if wxUSE_STREAMS
bool wxRichTextODTImportHandler::DoLoadFile(wxRichTextBuffer *buffer,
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
    m_scaler = new wxODTScaler(buffer->GetRichTextCtrl());

    // Result identification
    enum result result = wxODTHANDLER_RESULT_FAILURE; // Result is failure if not stated otherwise

    // The content.xml internal file of ODT is parsed into this,
    // and we need that its life extents over all the method body as we retry
    // eventual unsuccessful parsing after reading all the ODT document
    wxXmlDocument content;

    wxZipEntry* entry = NULL; // NULLed to allow for harmless delete
    // Loop through all entries (internal files of ODT format) and process styles.xml and content.xml
    while (delete entry, // Delete the old entry, as we received it with ownership
    entry = NULL, // and null to prevent double deletion (after the cycle end)
    entry = zip->GetNextEntry()) // Now loop while we have some new entry
    {

        const wxString internal_name(entry->GetInternalName());

        //-----------------------------------------
        if (internal_name == wxT("styles.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            wxXmlDocument xml;
            xml.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (!xml.IsOk())
            {
                // Parsing to XML failed so not much to do
                continue; // so move to next entry
            }

            // Parse the XML just read
            Notify(_("Parsing styles"));
            ParseStyles(xml.GetRoot());

        } // if (internal_name == wxT("styles.xml"))
        else

        //-----------------------------------------
        if (internal_name == wxT("meta.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            wxXmlDocument xml;
            xml.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (!xml.IsOk())
            {
                // Parsing to XML failed so not much to do
                continue; // so move to next entry
            }

            // Parse the XML just read
            ParseMetadata(xml.GetRoot());

        } // if (internal_name == wxT("styles.xml"))
        else

        //-----------------------------------------
        if (internal_name == wxT("content.xml"))
        {
            if (!Notify(wxString::Format(_("Reading XML file %s"), internal_name.c_str())))
                return false;

            // Read XML document from current entry
            content.Load(*zip, wxT("UTF-8"), wxXMLDOC_KEEP_WHITESPACE_NODES);
            if (content.IsOk())
                // We have populated content, so we have to process it at the end anyways
                result = wxODTHANDLER_RESULT_POSTPONED;
            else
                // Parsing to XML failed so not much to do:
                // as content is principal the method fails immediately
                break;

#if 0
            // Suppress error messages this time since we'll try again later
            wxLogNull logNull;

            // Parse the XML just read
            ParseStyles(content.GetRoot());
            if (ParseContent(content.GetRoot())) // Just test, if we have already all we do need
            {
                // No, not sure we should do this, we miss out parsing styles.xml.

                // break; // and if so exit the cycle to process it immediately
            }
#endif

        } // else if (internal_name == wxT("content.xml"))
        else
        //-----------------------------------------
        if (wxImageBlock::DetermineImageType(internal_name) != -1 ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("wmf") ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("svg") ||
            FileUtilities::GetExtension(internal_name).Lower() == wxT("svm"))
        // if (internal_name.BeforeFirst('/') == wxT("Pictures"))
        {
            if (GetImportImages())
            {
                int bitmapType = wxImageBlock::DetermineImageType(internal_name);

                if (bitmapType != -1
#ifdef __WXMSW__
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("wmf")
#endif
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("svm")
                    || FileUtilities::GetExtension(internal_name).Lower() == wxT("svg")
                    )
                {
                    if (!Notify(wxString::Format(_("Extracting image %s"), internal_name.c_str())))
                        return false;

                    wxString tempFilename = FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), wxFileNameFromPath(internal_name));

                    {
                        wxFileOutputStream fileStream(tempFilename);
                        FileUtilities::BufferedCopy(*zip, fileStream);
                    }

                    m_imageNames.Add(internal_name);
                    m_imageFilenames.Add(tempFilename);
                }
                else
                {
                    wxString shortName = wxFileNameFromPath(internal_name);
                    Log(wxString::Format(_("Sorry, could not handle this type of image: %s"), shortName.c_str()));
                }
            }
        }
#ifdef wxHAVE_RICHTEXT2
        else if (wxFileNameFromPath(internal_name) == wxT("content.xml") && internal_name != wxT("content.xml"))
        {
            // An embedded object: write as if it were an embedded image
            wxString tempFilename;
            int i = 1;
            do
            {
                tempFilename = FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), wxString::Format(wxT("content_%d.xml"), i));
                i ++;
            } while (wxFileExists(tempFilename));

            {
                wxFileOutputStream fileStream(tempFilename);
                FileUtilities::BufferedCopy(*zip, fileStream);
            }

            m_imageNames.Add(wxPathOnly(internal_name));
            m_imageFilenames.Add(tempFilename);
        }
#endif
    }; //   while ((entry = zip->GetNextEntry()))

    delete entry; // Eventually delete the current entry, as we received it with ownership.
    delete zip; // Delete the zip stream created from input stream inside this method.

#ifdef __WXDEBUG__
    sm_visitedNodes.Clear();
#endif

    if (result == wxODTHANDLER_RESULT_POSTPONED) // If we have still to parse content
    {
        Notify(_("Parsing styles"));
        ParseStyles(content.GetRoot());

        // Check if we can successfuly parse content now
        if (ParseContent(content.GetRoot(), m_richTextBuffer))
            result = wxODTHANDLER_RESULT_DONE;
    }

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
#if 0
        for (t_wxODTImageHashMap_wxImplementation_HashTable::iterator iter = m_images.begin(); iter != m_images.end(); iter++)
        {
            // imageNames.Add(iter->first);
            wxRichTextImageBlock* imageBlock = iter->second;
            iter->second = NULL;
            delete imageBlock;
        }
        m_images.clear();
#endif
    }

    // JACS: let's clean up any unnecessary styles and reduce automatically-named
    // styles.

    if (!Notify(_("Cleaning up style sheet")))
        return false;

#if 0 // def __WXDEBUG__
    wxLogDebug(wxT("Paragraph style names before cleanup:"));
    size_t i;
    for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        wxString name(def->GetName());
        wxLogDebug(name);
    }    
#endif

    if (buffer->GetStyleSheet())
    {
        size_t i;

#ifdef wxHAVE_RICHTEXT2
        // Delete all box styles since they are mostly automatic
        while (m_fastStyleSheet.GetBoxStyleCount() > 0)
        {
            wxRichTextBoxStyleDefinition* def = m_fastStyleSheet.GetBoxStyle(0);
            m_fastStyleSheet.RemoveBoxStyle(def, true);
        }
#endif

        // First apply the base style to each paragraph style without a base class,
        // since the base style is derived from the default paragraph style.
        for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            // Make sure there is always a valid base style
            if (!def->GetBaseStyle().IsEmpty() && !m_fastStyleSheet.FindParagraphStyle(def->GetBaseStyle()))
                def->SetBaseStyle(GetDefaultParagraphStyleName());

            // Only flesh out base styles with defaults if were not in applying-defaults-to-stylesheet mode
            if (!GetApplyStyleSheetDefaults() && def->GetBaseStyle().IsEmpty())
            {
                wxRichTextAttr baseAttr = m_richTextBuffer->GetBasicStyle();
                baseAttr.Apply(def->GetStyle());
                def->GetStyle() = baseAttr;
            }
        }

        wxArrayString paragraphMappingFrom, paragraphMappingTo, paragraphStylesToDelete, baseParagraphStyles;
        wxArrayString characterMappingFrom, characterMappingTo, characterStylesToDelete, baseCharacterStyles;

        // Now remove page breaks if requested, and also make a note
        // of all the page breaks in the document in case we need
        // them for splitting up the document into sections.
        wxRichTextObjectList::compatibility_iterator node = buffer->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
            wxASSERT (para != NULL);
            
            if (para && para->GetAttributes().HasParagraphStyleName())
            {
                wxString styleName = para->GetAttributes().GetParagraphStyleName();
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(styleName);
                if (def && ((def->GetBaseStyle().IsEmpty() && def->GetStyle().HasPageBreak()) ||
                            (!def->GetBaseStyle().IsEmpty() && m_fastStyleSheet.GetStyleMergedWithBase(def).HasPageBreak())))
                {
                    m_pageBreaks.Append(para);

                    if (def->GetStyle().HasPageBreak())
                    {                   
                        // Now eliminate the page break and create a new style
                        // for the paragraph, if necessary
                        if (GetFlags() & wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS)
                        {
                            // No longer replace the style - we'll simply remove all page breaks from the
                            // styles. But we will just check if removing the page break renders
                            // the style empty.
                            wxRichTextAttr attr1 = m_fastStyleSheet.GetStyleMergedWithBase(def);
                            if ((attr1.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_PAGE_BREAK)) == 0)
                                para->GetAttributes().SetParagraphStyleName(GetDefaultParagraphStyleName());
                            para->GetAttributes().SetFlags(para->GetAttributes().GetFlags() & ~wxTEXT_ATTR_PAGE_BREAK);
                        }
                    }
                }

#ifdef wxHAVE_RICHTEXT2
                if (para && def && def->GetProperties().HasProperty(wxT("MasterPageStyle")))
                    para->GetProperties().SetProperty(wxT("MasterPageStyle"), def->GetProperties().GetPropertyString(wxT("MasterPageStyle")));
                if (para && def && def->GetProperties().HasProperty(wxT("PageStartNumber")))
                    para->GetProperties().SetProperty(wxT("PageStartNumber"), def->GetProperties().GetPropertyLong(wxT("PageStartNumber")));
#endif
            }
            
            node = node->GetNext();
        }
        
        for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            if (GetFlags() & wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS)
                def->GetStyle().SetFlags(def->GetStyle().GetFlags() & ~wxTEXT_ATTR_PAGE_BREAK);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr advancedAttr;
            advancedAttr.CopyFrom(def->GetProperties());
#endif

            // Make sure there is always a valid base style DONE ABOVE NOW
            // if (!def->GetBaseStyle().IsEmpty() && !m_fastStyleSheet.FindParagraphStyle(def->GetBaseStyle()))
            //    def->SetBaseStyle(wxT("Normal"));

            bool added = false;
            bool done = false;
            bool isShortName = ((def->GetName().Length() > 1 && def->GetName()[0] == wxT('P') && def->GetName().Mid(1).IsNumber()) ||
                                (def->GetName().Length() > 2 && def->GetName().Left(2) == wxT("MP") && def->GetName().Mid(2).IsNumber()));

            // We will try to find both Jutoh-written automatic styles, and LO/OO-written automatic styles.
            // For more reliability, we could probably set a property for automatic styles taken from the relevant
            // parts of the content or styles XML files.
            if (isShortName || wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
            {
                if (!def->GetBaseStyle().IsEmpty() &&
                     (((def->GetStyle().GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) == 0)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                     && (advancedAttr.IsDefault())
#endif
                     ))
                {
                    paragraphMappingFrom.Add(def->GetName());
                    paragraphMappingTo.Add(def->GetBaseStyle());
                    paragraphStylesToDelete.Add(def->GetName());
                    added = true;
                }
                else
                {
                    wxRichTextAttr attr1 = def->GetStyleMergedWithBase(buffer->GetStyleSheet());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    wxRichTextAdvancedAttr advancedAttr1 = RichTextUtilities::GetAdvancedStyleMergedWithBase(buffer->GetStyleSheet(), def);
#endif
                    attr1.SetParagraphStyleName(wxEmptyString);
                    attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                    wxRichTextParagraphStyleDefinition* baseDef = NULL;
                    if (!def->GetBaseStyle().IsEmpty())
                        baseDef = m_fastStyleSheet.FindParagraphStyle(def->GetBaseStyle());
                    if (baseDef)
                    {
                        wxRichTextAttr attr2 = baseDef->GetStyleMergedWithBase(buffer->GetStyleSheet());
                        attr2.SetParagraphStyleName(wxEmptyString);
                        attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                        wxRichTextAdvancedAttr advancedAttr2 = RichTextUtilities::GetAdvancedStyleMergedWithBase(buffer->GetStyleSheet(), baseDef);
#endif

                        if ((attr1 == attr2)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                            && (advancedAttr1 == advancedAttr2)
#endif
                            )
                        {
                            paragraphMappingFrom.Add(def->GetName());
                            paragraphMappingTo.Add(def->GetBaseStyle());
                            paragraphStylesToDelete.Add(def->GetName());
                            added = true;
                            done = true;
                        }
                    }
                    if (!done && isShortName)
                    {
                        // Make a nicer name. Assumption: these P... paragraph styles are not
                        // the base for any other style.
                        wxString newName = CreateAutoStyleName(def->GetStyle(), def->GetBaseStyle());
                        wxString rootName = newName;
                        wxString newName2 = rootName;
                        int n = 1;
                        wxRichTextParagraphStyleDefinition* existingDef;
                        while ((existingDef = m_fastStyleSheet.FindParagraphStyle(newName2)))
                        {
                            wxRichTextAttr attr3;
                            attr3 = existingDef->GetStyleMergedWithBase(buffer->GetStyleSheet());
                            attr3.SetParagraphStyleName(wxEmptyString);
                            attr3.SetFlags(attr3.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                            wxRichTextAdvancedAttr advancedAttr3 = RichTextUtilities::GetAdvancedStyleMergedWithBase(buffer->GetStyleSheet(), existingDef);
#endif

                            if ((attr1 == attr3)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                && (advancedAttr1 == advancedAttr3)
#endif
                                )
                            {
                                // It's the same style, so remove this one and use the other one
                                paragraphMappingFrom.Add(def->GetName());
                                paragraphMappingTo.Add(existingDef->GetName());
                                paragraphStylesToDelete.Add(def->GetName());
                                added = true;

                                break;
                            }

                            newName2 = wxString::Format(wxT("%s (%d)"), rootName.c_str(), n);
                            n ++;
                        }

                        if (!existingDef)
                        {
                            wxString oldName = def->GetName();
                            
                            def->GetStyle().SetParagraphStyleName(newName2);
                            def->SetName(newName2);
                            
                            m_fastStyleSheet.ReplaceParagraphStyleName(def, oldName, newName2);
                            
                            paragraphMappingFrom.Add(oldName);
                            paragraphMappingTo.Add(def->GetName());
                        }
                    }
                }
            }

            // Make a note that this style is being used as a base style, so we don't try to remove it
            if (!added && !def->GetBaseStyle().IsEmpty() && baseParagraphStyles.Index(def->GetBaseStyle()) == -1)
                baseParagraphStyles.Add(def->GetBaseStyle());

#ifdef wxHAVE_RICHTEXT2
            // Remove now-redundant properties
            if (def->GetProperties().HasProperty(wxT("MasterPageStyle")))
                def->GetProperties().Remove(wxT("MasterPageStyle"));
            if (def->GetProperties().HasProperty(wxT("PageStartNumber")))
                def->GetProperties().Remove(wxT("PageStartNumber"));
#endif
        }

        for (i = 0; i < paragraphStylesToDelete.GetCount(); i++)
        {
            wxString toRemove(paragraphStylesToDelete[i]);
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(toRemove);
            if (def && baseParagraphStyles.Index(toRemove) == -1)
                m_fastStyleSheet.RemoveParagraphStyle(def, true);
        }

        for (i = 0; i < m_fastStyleSheet.GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = m_fastStyleSheet.GetCharacterStyle(i);

            // Make sure there is always a valid base style
            if (!def->GetBaseStyle().IsEmpty() && !m_fastStyleSheet.FindCharacterStyle(def->GetBaseStyle()))
                def->SetBaseStyle(wxEmptyString);

            bool added = false;
            bool done = false;
            if ((def->GetName().Length() > 1 && def->GetName()[0] == wxT('T') && def->GetName().Mid(1).IsNumber()) ||
                (def->GetName().Length() > 2 && def->GetName().Left(2) == wxT("MT") && def->GetName().Mid(2).IsNumber()))
            {
                if (!def->GetBaseStyle().IsEmpty() && (def->GetStyle().GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) == 0)
                {
                    characterMappingFrom.Add(def->GetName());
                    characterMappingTo.Add(def->GetBaseStyle());
                    characterStylesToDelete.Add(def->GetName());
                    added = true;
                }
                else
                {
                    wxRichTextAttr attr1 = def->GetStyleMergedWithBase(buffer->GetStyleSheet());
                    attr1.SetCharacterStyleName(wxEmptyString);
                    attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

                    wxRichTextCharacterStyleDefinition* baseDef = NULL;
                    if (!def->GetBaseStyle().IsEmpty())
                        baseDef = m_fastStyleSheet.FindCharacterStyle(def->GetBaseStyle());
                    if (baseDef)
                    {
                        // See if the base definition is all we need
                        wxRichTextAttr attr2 = baseDef->GetStyleMergedWithBase(buffer->GetStyleSheet());
                        attr2.SetCharacterStyleName(wxEmptyString);
                        attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

                        if (attr1 == attr2)
                        {
                            characterMappingFrom.Add(def->GetName());
                            characterMappingTo.Add(def->GetBaseStyle());
                            characterStylesToDelete.Add(def->GetName());
                            added = true;
                            done = true;
                        }
                    }
                    else if ((attr1.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) == 0)
                    {
                        // Relies on not having used this style anywhere in the buffer due to it being empty
                        characterStylesToDelete.Add(def->GetName());
                        done = true;
                    }

                    if (!done)
                    {
                        // Make a nicer name. Assumption: these T... paragraph styles are not
                        // the base for any other style.
                        wxString newName = CreateAutoStyleName(def->GetStyle(), def->GetBaseStyle());
                        wxString rootName = newName;
                        wxString newName2 = rootName;
                        int n = 1;
                        wxRichTextCharacterStyleDefinition* existingDef;
                        while ((existingDef = m_fastStyleSheet.FindCharacterStyle(newName2)))
                        {
                            wxRichTextAttr attr3;
                            attr3 = existingDef->GetStyleMergedWithBase(buffer->GetStyleSheet());
                            attr3.SetCharacterStyleName(wxEmptyString);
                            attr3.SetFlags(attr3.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

                            if (attr1 == attr3)
                            {
                                // It's the same style, so remove this one and use the other one
                                characterMappingFrom.Add(def->GetName());
                                characterMappingTo.Add(existingDef->GetName());
                                characterStylesToDelete.Add(def->GetName());
                                added = true;
                                break;
                            }

                            newName2 = wxString::Format(wxT("%s (%d)"), rootName.c_str(), n);
                            n ++;
                        }

                        if (!existingDef)
                        {
                            wxString oldName = def->GetName();
                            
                            def->GetStyle().SetCharacterStyleName(newName2);
                            def->SetName(newName2);
                            
                            m_fastStyleSheet.ReplaceCharacterStyleName(def, oldName, newName2);
                            
                            characterMappingFrom.Add(oldName);
                            characterMappingTo.Add(def->GetName());
                        }
                    }
                }
            }
            
            // Make a note that this style is being used as a base style, so we don't try to remove it
            if (!added && !def->GetBaseStyle().IsEmpty() && baseCharacterStyles.Index(def->GetBaseStyle()) == -1)
                baseCharacterStyles.Add(def->GetBaseStyle());
        }
        for (i = 0; i < characterStylesToDelete.GetCount(); i++)
        {
            wxString toRemove(characterStylesToDelete[i]);
            wxRichTextCharacterStyleDefinition* def = m_fastStyleSheet.FindCharacterStyle(toRemove);
            if (def && baseCharacterStyles.Index(toRemove) == -1)
                m_fastStyleSheet.RemoveCharacterStyle(def, true);
        }

        // If using new defaults mode, apply the defaults to the style
        if (GetApplyStyleSheetDefaults() && buffer->GetStyleSheet())
        {
            wxRichTextStyleSheetDefaults styleSheetDefaults(buffer->GetStyleSheet());

            wxRichTextAttr initialDefaults;
            initialDefaults.SetParagraphSpacingBefore(0);
            initialDefaults.SetParagraphSpacingAfter(0);
            initialDefaults.SetLineSpacing(10);
            initialDefaults.SetLeftIndent(0, 0);
            initialDefaults.SetRightIndent(0);
            initialDefaults.SetFontSize(12);

            wxRichTextAttr attr;
            attr.Apply(initialDefaults);
            attr.Apply(m_defaultParagraphAttr);

            styleSheetDefaults.SetDefaultAttributes(attr);
        }

        wxRichTextODTImportHandler::CleanUpBuffer(buffer, buffer,
            paragraphMappingFrom,
            paragraphMappingTo,
            characterMappingFrom,
            characterMappingTo);

#ifdef wxHAVE_RICHTEXT2
        // Cleanup headers and footers too.
        // TODO: duplicate the style sheet for the project's style sheet
        for (i = 0; i < GetExtraStyles().GetMasterPageStyles().GetCount(); i++)
        {
            wxRichTextMasterPageStyle& masterStyle = GetExtraStyles().GetMasterPageStyles()[i];
            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_header,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);
            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_headerFirstPage,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);
            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_headerLeftPage,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);

            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_footer,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);
            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_footerFirstPage,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);
            wxRichTextODTImportHandler::CleanUpBuffer(buffer, & masterStyle.m_footerLeftPage,
                paragraphMappingFrom, paragraphMappingTo, characterMappingFrom, characterMappingTo);
        }
#endif

        // Now check if face names are present on our system
        wxFontEnumerator fontEnum;
        fontEnum.EnumerateFacenames();
        wxArrayString systemFonts = fontEnum.GetFacenames();

        // Old
#if 0
        wxArrayString matches, replacements;
        matches.Add(wxT("Times")); replacements.Add(wxT("Times New Roman"));
        matches.Add(wxT("Roman")); replacements.Add(wxT("Times New Roman"));
#ifdef __WXMSW__
        matches.Add(wxT("Swiss")); replacements.Add(wxT("Arial"));
#else
        matches.Add(wxT("Swiss")); replacements.Add(wxT("Helvetica"));
#endif   
        for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
            if (def->GetStyle().HasFontFaceName())
            {
                wxString oldFaceName(def->GetStyle().GetFontFaceName());
                wxString faceName(m_defaultFaceName);
                if (systemFonts.Index(oldFaceName) == -1)
                {
                    size_t j;
                    for (j = 0; j < matches.GetCount(); j++)
                    {
                        int idx = oldFaceName.Find(matches[j]);
                        if (idx != -1)
                        {
                            faceName = replacements[j];
                            break;
                        }
                    }
                    def->GetStyle().SetFontFaceName(faceName);
                }
            }
        }
#endif

        wxStringTable fallbackTable;
        fallbackTable.AddString(wxT("Times"), wxT("Times New Roman"));
        fallbackTable.AddString(wxT("Roman"), wxT("Times New Roman"));
#ifdef __WXMSW__
        fallbackTable.AddString(wxT("Swiss"), wxT("Arial"));
#else
        fallbackTable.AddString(wxT("Swiss"), wxT("Helvetica"));
#endif

        // Compatibility with old behaviour: only process paragraph styles, and
        // only use our fallback table to use similar face names.
        if (GetFontSubstitutionMethod() == FontSubstitution_Compatibility)
        {
            for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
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
            for (i = 0; i < m_fastStyleSheet.GetStyleCount(); i++)
            {
                wxRichTextStyleDefinition* def = m_fastStyleSheet.GetStyle(i);
                if (def->GetStyle().HasFontFaceName())
                {
                    wxString faceName;

                    // If minimal, only use the basic fallback table
                    if (GetFontSubstitutionMethod() == FontSubstitution_Minimal)
                        faceName = RichTextUtilities::SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
                    else
                        faceName = SubstituteFont(def->GetStyle().GetFontFaceName(), systemFonts, & fallbackTable);
                    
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
                                faceName = SubstituteFont(attr->GetFontFaceName(), systemFonts, & fallbackTable);

                            attr->SetFontFaceName(faceName);
                        }
                    }
                }
            }
        }

        // Do font substitution for default attributes, if any
        if (GetApplyStyleSheetDefaults() && buffer->GetStyleSheet())
        {
            wxRichTextStyleSheetDefaults styleSheetDefaults(buffer->GetStyleSheet());

            wxRichTextAttr attr = styleSheetDefaults.GetDefaultAttributes();
            if (attr.HasFontFaceName())
            {
                wxString faceName;
                // If minimal, only use the basic fallback table
                if (GetFontSubstitutionMethod() == FontSubstitution_Minimal)
                    faceName = RichTextUtilities::SubstituteFont(attr.GetFontFaceName(), systemFonts, FontSubstitution_IfFontNotFound, m_defaultFaceName, NULL, & fallbackTable);
                else
                    faceName = SubstituteFont(attr.GetFontFaceName(), systemFonts, & fallbackTable);
                attr.SetFontFaceName(faceName);
                styleSheetDefaults.SetDefaultAttributes(attr);
            }
        }
    }

#ifdef wxHAVE_RICHTEXT2
    if (GetImportCrossReferences())
    {
        wxRichTextReferenceUtilities::ResolveBookmarksOrReferences(m_references, * m_richTextBuffer);
        wxRichTextReferenceUtilities::FixCrossReferences(m_references, * m_richTextBuffer);
        wxRichTextReferenceUtilities::ClearReferenceRecords(m_references);
    }

    // Detect whether the outline was enabled
    GetExtraStyles().GetOutlineStyles().AddDefaultOutlineStyleIfNecessary();
    wxRichTextOutlineStyle& outlineStyle = GetExtraStyles().GetOutlineStyles().GetStyles()[0];

#if 1
    // Determine outline styles from those that had default-outline-level
    size_t i;
    for (i = 0; i < m_outlineHeadingStyles.GetCount(); i++)
    {
        wxString styleName(m_outlineHeadingStyles[i]);
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        if (def && def->GetStyle().HasOutlineLevel() && def->GetStyle().GetOutlineLevel() >= 0 && def->GetStyle().GetOutlineLevel() < (int) outlineStyle.GetItems().GetCount())
        {
            wxODTStringToStringHashMap::const_iterator it = m_paragraphStyleNameToListStyleNameMapping.find(def->GetName());
            // If the corresponding style:list-style-name attribute value is empty, it means
            // an empty paragraph style in the outline style. This in turn means ignore this outline level.
            if (it != m_paragraphStyleNameToListStyleNameMapping.end() && it->second.IsEmpty())
                outlineStyle.GetItems()[def->GetStyle().GetOutlineLevel()].m_paragraphStyle = wxEmptyString;
            else
                outlineStyle.GetItems()[def->GetStyle().GetOutlineLevel()].m_paragraphStyle = def->GetName();
        }
    }
#else
    // Determine outline style names from styles that have outline levels
    size_t i;
    for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()) && def->GetStyle().HasOutlineLevel() && def->GetStyle().GetOutlineLevel() >= 0 && def->GetStyle().GetOutlineLevel() < (int) outlineStyle.GetItems().GetCount())
        {
            outlineStyle.GetItems()[def->GetStyle().GetOutlineLevel()].m_paragraphStyle = def->GetName();
        }
    }
#endif

    GetExtraStyles().GetOutlineStyles().SetEnableAutoNumbering(wxRichTextReferenceUtilities::IsOutlineEnabled(outlineStyle));
    if (GetExtraStyles().GetOutlineStyles().GetEnableAutoNumbering())
    {
        wxArrayInt levels;
        wxRichTextOutlineStyle::InitLevels(levels);
        outlineStyle.RenumberHeadings(* m_richTextBuffer, levels, true /* renumber, not remove */);
    }
#endif

#if 0
    wxLogDebug(wxT("Paragraph style names at end of import:"));
    for (i = 0; i < m_fastStyleSheet.GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.GetParagraphStyle(i);
        wxString name(def->GetName());
        wxLogDebug(name);
    }    
#endif
    
    // When all is loaded, we just apply the style sheet. The idea behind is, that each
    // piece of text has names of it's styles set and applying the (both before text and after text
    // collected) styles in style sheet will thus properly style all texts.
    // This works excellent for paragraph styles, but is currently not supported for character styles
    // in wxRTF library. For this reason workaround is implemented by passing attributes as last
    // parameter in wxRichTextODTImportHandler::WriteODTChildren. Should support be added in wxRTF library,
    // this workaround should be removed as well and straighten to the above mentioned concept.
    if (buffer->GetStyleSheet() /* && (GetFlags() & wxRICHTEXT_HANDLER_APPLY_STYLE_SHEET) */)
    {
        if (!Notify(_("Applying style sheet")))
            return false;

        if (!GetApplyStyleSheetDefaults())
        {
            wxRichTextAttr initialDefaults;
            initialDefaults.SetParagraphSpacingBefore(0);
            initialDefaults.SetParagraphSpacingAfter(0);
            initialDefaults.SetLineSpacing(10);
            initialDefaults.SetLeftIndent(0, 0);
            initialDefaults.SetRightIndent(0);
            initialDefaults.SetFontSize(12);
            initialDefaults.Apply(m_defaultParagraphAttr);

            // If we're not using the defaults within the style sheet, apply
            // the defaults to the base paragraph styles.
            size_t i;
            for (i = 0; i < buffer->GetStyleSheet()->GetParagraphStyleCount(); i++)
            {
                wxRichTextParagraphStyleDefinition* def = buffer->GetStyleSheet()->GetParagraphStyle(i);

                if (def->GetBaseStyle().IsEmpty())
                {
                    wxRichTextAttr attr(initialDefaults);
                    attr.Apply(def->GetStyle());
                    def->SetStyle(attr);
                }
            }
        }

        if (GetEnsureEssentialParagraphAttributesSet())
            RichTextUtilities::EnsureEssentialAttributesSet(buffer->GetStyleSheet());

        // TODO: must use own version and make it efficient (don't recreate font
        // for each paragraph as we do now, because definition doesn't contain
        // font so when we convert, we recreate font).
        wxAutomaticStylesHelper helper(buffer);
        helper.ApplyStyleSheet(buffer->GetStyleSheet());
    }

    // Ensure case-insensitive links are set to the actual bookmarks
    RichTextUtilities::FixCaseInsensitiveLinks(*buffer);

    // Scaler must be released before return
    delete m_scaler;
    m_scaler = NULL;
    // and result depends on whether all parsing was done properly
    return result == wxODTHANDLER_RESULT_DONE;
}
#endif

// Substitute font
wxString wxRichTextODTImportHandler::SubstituteFont(const wxString& facename, const wxArrayString& systemFonts, wxStringTable* fallbackTable)
{
    return RichTextUtilities::SubstituteFont(facename, systemFonts, GetFontSubstitutionMethod(), m_defaultFaceName, GetFontSubstitutionTable(), fallbackTable);

#if 0
    if (GetFontSubstitutionMethod() == FontSubstitution_None)
        return facename;

    if (GetFontSubstitutionMethod() == FontSubstitution_IfFontNotFound && systemFonts.Index(facename) != wxNOT_FOUND)
        return facename;

    if (GetFontSubstitutionTable())
    {
        size_t i;
        for (i = 0; i < GetFontSubstitutionTable()->GetCount(); i++)
        {
            if (GetFontSubstitutionTable()->GetName(i) == facename)
            {
                wxString value = GetFontSubstitutionTable()->GetStringRaw(i);
                wxArrayString values = DataUtilities::StringToArray(GetFontSubstitutionTable()->GetStringRaw(i), wxT(","));
                size_t j;
                for (j = 0; j < values.GetCount(); j++)
                {
                    wxString fontName = values[j];
                    fontName.Trim(true);
                    fontName.Trim(false);

                    if (systemFonts.Index(fontName) != wxNOT_FOUND)
                        return fontName;
                }

                if (GetFontSubstitutionMethod() == FontSubstitution_Always && values.GetCount() > 0)
                {
                    wxString fontName = values[0];
                    fontName.Trim(true);
                    fontName.Trim(false);
                    return fontName;
                }
            }
        }
    }

    if (fallbackTable)
    {
        size_t i;
        for (i = 0; i < fallbackTable->GetCount(); i++)
        {
            if (facename.Index(fallbackTable->GetName(i)) != wxNOT_FOUND)
            {
                wxString value = fallbackTable->GetStringRaw(i);
                wxArrayString values = DataUtilities::StringToArray(fallbackTable->GetStringRaw(i), wxT(","));
                size_t j;
                for (j = 0; j < values.GetCount(); j++)
                {
                    wxString fontName = values[j];
                    fontName.Trim(true);
                    fontName.Trim(false);

                    if (systemFonts.Index(fontName) != wxNOT_FOUND)
                        return fontName;
                }
            }
        }
    }

    return m_defaultFaceName;
#endif
}

int wxRichTextODTImportHandler::CleanUpBuffer(wxRichTextBuffer* actualBuffer, wxRichTextParagraphLayoutBox* buffer,
        wxArrayString& paragraphMappingFrom,
        wxArrayString& paragraphMappingTo,
        wxArrayString& characterMappingFrom,
        wxArrayString& characterMappingTo)
{
    int changeCount = 0;
    wxString standardParagraphStyle = GetDefaultParagraphStyleName();

    buffer->UpdateRanges();

    wxRichTextIterator it(buffer);

    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        if (para)
        {
            if (para->GetAttributes().HasParagraphStyleName())
            {
                int idx = paragraphMappingFrom.Index(para->GetAttributes().GetParagraphStyleName());
                if (idx != -1)
                {
                    para->GetAttributes().SetParagraphStyleName(paragraphMappingTo[idx]);
                    changeCount ++;
                }

                // Check that the style exists at all - a bug in Open/LibreOffice can mean the definition is not saved
                if (!m_fastStyleSheet.FindParagraphStyle(para->GetAttributes().GetParagraphStyleName()))
                    para->GetAttributes().SetParagraphStyleName(standardParagraphStyle);
            }

            // Accumulate the flags used within the paragraph so we can see whether we can
            // convert directly-formatted paragraph style to paragraph style + character formatting.
            long accumulatedFlags = 0;
            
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
                    else
                    {
                        accumulatedFlags |= obj->GetAttributes().GetFlags();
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
                            int thisChangeCount = CleanUpBuffer(actualBuffer, & footnote.GetParagraphs(),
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

            // Try to move direct formatting from the paragraph to the text, e.g. Normal + Italic -> Normal (and italic text for all
            // objects). Don't do this if there are any relevant styles already in the text objects,
            // because this would indicate a clash that's hard to sort out (these should override the paragraph formatting).
            if (GetRemoveDirectCharacterFormattingFromParagraphStyles() &&
                para->GetAttributes().HasParagraphStyleName() &&
                wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
            {
                RichTextUtilities::MoveDirectFormattingFromParagraph(para, & m_fastStyleSheet, actualBuffer, buffer, accumulatedFlags);
            }
#if 0
            {
                // To begin with, only undo the direct formatting if the paragraph ONLY has character direct
                // formatting. Later, we'll try to do it when there's also direct paragraph formatting, such
                // as alignment.
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
                if (def && !def->GetBaseStyle().IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetBaseStyle()))
                {
                    long flags = (def->GetStyle().GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
                    long paraFlags = (flags & wxTEXT_ATTR_PARAGRAPH);
                    long charFlags = (flags & wxTEXT_ATTR_CHARACTER);
                    if ((charFlags != 0)) // && (charFlags & accumulatedFlags) == 0)   // Avoid clashing with existing similar attributes
                    {
                        wxRichTextParagraph* paraCopy = NULL;
                        if ((charFlags & accumulatedFlags) != 0)
                            paraCopy = new wxRichTextParagraph(* para);

                        // Let's try to make character attributes into text object attributes
                        // instead of an automatic paragraph style.
                        wxRichTextAttr tempAttr(def->GetStyle());
                        tempAttr.SetFlags(charFlags);
                        wxRichTextAttr charAttr;
                        charAttr.Apply(tempAttr);
                        // Now we have just the character attributes.
                        wxASSERT(actualBuffer->GetStyleSheet() != NULL);
                        wxAutomaticStylesHelper helper(actualBuffer);
                        helper.SetFocusObject(para->GetParentContainer());
                        helper.SetStyle(para->GetRange().FromInternal(), charAttr, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);

                        if (paraFlags != 0)
                        {
                            // We still have some paragraph attributes left, so make an automatic style.
                            wxRichTextAttr tempAttr(def->GetStyle());
                            tempAttr.SetFlags(paraFlags);
                            wxRichTextAttr paraAttr;
                            paraAttr.Apply(tempAttr);

                            bool createdStyle = false;
                            
                            wxRichTextParagraphStyleDefinition* newDef = helper.FindOrCreateAutoParagraphStyle(paraAttr, def->GetBaseStyle(), createdStyle);
                            if (createdStyle)
                                m_fastStyleSheet.Refresh();

                            if (newDef)
                            {
                                para->GetAttributes() = paraAttr;
                                para->GetAttributes().SetParagraphStyleName(newDef->GetName());
                            }
                        }
                        else
                        {
                            // We have no attributes left, so we can revert to the base paragraph style.
                            wxRichTextParagraphStyleDefinition* baseDef = m_fastStyleSheet.FindParagraphStyle(def->GetBaseStyle());
                            if (baseDef)
                            {
                                para->GetAttributes() = baseDef->GetStyle();
                                para->GetAttributes().SetParagraphStyleName(baseDef->GetName());
                            }
                        }

                        if (paraCopy)
                        {
                            // Apply old character styles again where they need to override the
                            // previously applied paragraph attributes. Use the original paragraph with the original
                            // styles and objects.
                            buffer->UpdateRanges();
                            
                            wxRichTextObjectList::compatibility_iterator childNode = paraCopy->GetChildren().GetFirst();
                            while (childNode)
                            {
                                wxRichTextObject* obj = childNode->GetData();
                                if (obj->GetAttributes().GetFlags() & charAttr.GetFlags())
                                {
                                    wxRichTextAttr tempAttr2(obj->GetAttributes());
                                    tempAttr2.SetFlags((tempAttr2.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~(wxTEXT_ATTR_URL|wxTEXT_ATTR_CHARACTER_STYLE_NAME));
                                    wxRichTextAttr charAttr2;
                                    charAttr2.Apply(tempAttr2);

                                    helper.SetFocusObject(para->GetParentContainer());
                                    helper.SetStyle(obj->GetRange().FromInternal(), charAttr2, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);
                                }
                                childNode = childNode->GetNext();
                            }

                            wxASSERT(paraCopy->GetParent() == NULL);

                            delete paraCopy;
                        }
                    }
                }
            }
#endif
        }
        
        it.NextParagraph();
    }

    return changeCount;
}

int wxRichTextODTImportHandler::ParseStyles(wxXmlNode* root)
{
    // Initialize count of already processed styles to zero
    int count = 0;

    // Traverse whole tree
    // -------------------
    // Main loop enumerates all siblings (if any) in a row
    for (wxXmlNode* node = root; node; node = node->GetNext())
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

bool wxRichTextODTImportHandler::ParseNodeForStyles(wxXmlNode* node)
{
    // Choose what (and if) information about some supported style this node carries:
    const wxString node_name(node->GetName());

    // Dealing with normal, named style:
    //----------------------------------
    if (node_name == wxT("style:style")
#ifdef wxHAVE_RICHTEXT2
        // || node_name == wxT("style:page-layout")
#endif
        )
    {
        wxVariant result = ParseNodeStyle(node);

        // If no style parsed, mark failure
        if (result.IsNull())
            return false;

        // Text (character or paragraph) style parsed
        if (result.IsValueKindOf(CLASSINFO(wxRichTextStyleDefinition)))
        {
            // style is added into m_styleSheet field
            wxRichTextStyleDefinition* style = wxGetVariantCast(result, wxRichTextStyleDefinition);
            if (style->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)) && m_richTextBuffer->GetStyleSheet() && !m_fastStyleSheet.FindParagraphStyle(style->GetName()))
            {
                m_fastStyleSheet.AddStyle(style);
            }
            else if (style->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)) && m_richTextBuffer->GetStyleSheet() && !m_fastStyleSheet.FindCharacterStyle(style->GetName()))
            {
                m_fastStyleSheet.AddStyle(style);
            }
            else if (style->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)) && m_richTextBuffer->GetStyleSheet() && !m_fastStyleSheet.FindListStyle(style->GetName()))
            {
                m_fastStyleSheet.AddStyle(style);
            }
#ifdef wxHAVE_RICHTEXT2
            else if (style->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)) && m_richTextBuffer->GetStyleSheet() && !m_fastStyleSheet.FindBoxStyle(style->GetName()))
            {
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
        if (result.IsValueKindOf(CLASSINFO(wxODTGraphicsStyle)))
        {

            // Insert attributes into map, hashed on style name
            wxODTGraphicsStyle* attr = wxGetVariantCast(result, wxODTGraphicsStyle);
            if (!attr->GetName().IsEmpty()) // we know the cast will succeed from the above test
            {
                t_wxODTGraphicsStyleHash::value_type value(attr->GetName(),
                        attr);
                m_graphicsStyleHash.insert(value);
                return true;
            }
        }
    } else // if (node_name == wxT("style:style"))

    // Dealing with the default style:
    //----------------------------------
    if (node_name == wxT("style:default-style"))
    {
        const wxString family(node->GetAttribute(wxT("style:family"), wxEmptyString));

        wxRichTextODTParseStyleResult result = ParseNodeStyle(node);
        // If no style parsed, mark failure
        if (result.IsNull())
            return false;

        // Text (character or paragraph) style parsed
        if (result.IsValueKindOf(CLASSINFO(wxRichTextStyleDefinition)))
        {
            // buffer's basic style is set accordingly
            wxRichTextStyleDefinition *style = wxGetVariantCast(result, wxRichTextStyleDefinition);
            wxRichTextAttr attr = style->GetStyle();

            // 2020-02-20: this doesn't make sense - we keep setting it to different styles.
            // Keep for compatibility, if not in new defaults behaviour mode.
            if (!GetApplyStyleSheetDefaults())
                m_richTextBuffer->SetBasicStyle(attr);

            if (family == wxT("paragraph"))
                m_defaultParagraphAttr = attr;
            else if (family == wxT("text"))
                m_defaultCharacterAttr = attr;
            else if (family == wxT("table"))
                m_defaultTableAttr = attr;
            else if (family == wxT("table-row"))
                m_defaultTableRowAttr = attr;
            else if (family == wxT("table-column"))
                m_defaultTableColumnAttr = attr;
            else if (family == wxT("table-cell"))
                m_defaultTableCellAttr = attr;

            // Nameless style isn't added to the sheet, so delete.
            delete style;
            return true;
        } else

        // Graphics (image related) style parsed
        if (result.IsValueKindOf(CLASSINFO(wxODTGraphicsStyle)))
        {
            // Get attributes and (as this is the default style) change name
            // to conventional default's empty name and erase eventual base style name as well
            wxODTGraphicsStyle* attr = wxGetVariantCast(result, wxODTGraphicsStyle);
            // we know the cast will succeed from the above test
            attr->SetBaseName(wxEmptyString);
            attr->SetName(wxEmptyString);

            // Insert attributes into map, hashed as default
            t_wxODTGraphicsStyleHash::value_type value(wxEmptyString, attr);
            m_graphicsStyleHash.insert(value);

            return true;
        }
    } else // if (node_name == wxT("style:default-style"))
    if (node_name == wxT("text:list-style"))
    {
        wxString styleName = GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:name"), wxEmptyString)));
        if (m_richTextBuffer->GetStyleSheet() && !m_fastStyleSheet.FindListStyle(styleName))
        {
            wxRichTextListStyleDefinition* listDef = new wxRichTextListStyleDefinition(styleName);
            
            // true/false
            // wxString consecutiveNumbering = node->GetAttribute(wxT("text:consecutive-numbering"), wxEmptyString);
            wxXmlNode* listStyleNode = node->GetChildren();
            while (listStyleNode)
            {
                if (listStyleNode->GetType() == wxXML_TEXT_NODE)
                {
                    // Don't use this
                }
                else
                {
                    wxRichTextAttr levelAttr;
                    wxString numPrefix, numSuffix;
                    int displayLevels = 0;
                    ParseListLevel(listStyleNode, levelAttr, numPrefix, numSuffix, displayLevels);
                    int level = levelAttr.GetOutlineLevel();
                    if (level >= 0 && level < 10)
                    {
                        listDef->SetLevelAttributes(level, levelAttr);
                    }
                }
                
                listStyleNode = listStyleNode->GetNext();
            }

            m_fastStyleSheet.AddListStyle(listDef);
        }

        return true;
    }
#ifdef wxHAVE_RICHTEXT2
    else if (node_name == wxT("text:outline-style"))
    {
        GetExtraStyles().GetOutlineStyles().AddDefaultOutlineStyleIfNecessary();
        wxRichTextOutlineStyle& outlineStyle = GetExtraStyles().GetOutlineStyles().GetStyles()[0];

        wxString styleName = GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:name"), wxEmptyString)));
        outlineStyle.m_name = styleName;

        outlineStyle.GetItems().Clear();

        // true/false
        // wxString consecutiveNumbering = node->GetAttribute(wxT("text:consecutive-numbering"), wxEmptyString);
        wxXmlNode* listStyleNode = node->GetChildren();
        while (listStyleNode)
        {
            if (listStyleNode->GetType() == wxXML_TEXT_NODE)
            {
                // Don't use this
            }
            else if (listStyleNode->GetName() == wxT("text:outline-level-style"))
            {
                wxRichTextAttr levelAttr;
                wxString numPrefix, numSuffix;
                int displayLevels = 0;
                ParseListLevel(listStyleNode, levelAttr, numPrefix, numSuffix, displayLevels);

                wxRichTextOutlineStyleItem item;
                item.m_level = levelAttr.GetOutlineLevel() + 1; // Starts from 1 in wxRichTextOutlineStyleItem
                item.m_numberingStyle = levelAttr.GetBulletStyle();
                item.m_startAt = 1;
                item.m_separatorBefore = numPrefix;
                item.m_separatorAfter = numSuffix;
                if (displayLevels > 0)
                    item.m_showSubLevels = displayLevels;

                // Filled in later from styles.
                item.m_paragraphStyle = wxString::Format(wxT("Heading %d"), item.m_level);
                wxString charStyle = GetReadableStyleName(RemoveUnwantedCharacters(listStyleNode->GetAttribute(wxT("style:style-name"), wxEmptyString)));
                if (!charStyle.IsEmpty())
                    item.m_characterStyle = charStyle;

                outlineStyle.GetItems().Add(item);
            }

            listStyleNode = listStyleNode->GetNext();
        }

        return true;
    }
    else if (node_name == wxT("number:date-style") || node_name == wxT("number:time-style"))
    {
        // http://books.evc-cit.info/odbook/ch05.html
        wxString styleName = node->GetAttribute(wxT("style:name"), wxEmptyString);
        wxString value;

        wxXmlNode* styleNode = node->GetChildren();
        while (styleNode)
        {
            wxString n(styleNode->GetName());
            bool isLong = (styleNode->GetAttribute(wxT("number:style"), wxEmptyString) == wxT("long"));
            bool isTextual = (styleNode->GetAttribute(wxT("number:textual"), wxEmptyString) == wxT("true"));
            if (n == wxT("number:year"))
            {
                value += wxT("$year$");
            }
            else if (n == wxT("number:month"))
            {
                if (isLong && isTextual)
                    value += wxT("$month-name$");
                else if (!isLong && isTextual)
                    value += wxT("$month-name-abbrev$");
                else if (isLong && !isTextual)
                    value += wxT("$month-number$");
                else if (!isLong && !isTextual)
                    value += wxT("$month-number-zero-padded$");
                else
                    value += wxT("$month-number$");
            }
            else if (n == wxT("number:day"))
            {
                if (isLong)
                    value += wxT("$day-zero-padded$");
                else
                    value += wxT("$day$");
            }
            else if (n == wxT("number:day-of-week"))
            {
                if (isLong)
                    value += wxT("$weekday$");
                else
                    value += wxT("$weekday-abbrev$");
            }
            else if (n == wxT("number:hours"))
            {
                if (isLong)
                    value += wxT("$hours-zero-padded$");
                else
                    value += wxT("$hours$");
            }
            else if (n == wxT("number:minutes"))
            {
                if (isLong)
                    value += wxT("$minutes-zero-padded$");
                else
                    value += wxT("$miutes$");
            }
            else if (n == wxT("number:seconds"))
            {
                if (isLong)
                    value += wxT("$seconds-zero-padded$");
                else
                    value += wxT("$seconds$");
            }
            else if (n == wxT("number:am-pm"))
            {
                // TODO: locale
                value += wxT("$am-pm$");
            }
            else if (n == wxT("number:text"))
            {
                wxString text = GetChildText(styleNode);
                if (text.IsEmpty())
                    text = wxT(" ");
                value += text;
            }

            styleNode = styleNode->GetNext();
        }

        if (!value.IsEmpty())
        {
            wxRichTextMiscStyle miscStyle(styleName);
            miscStyle.SetValue(value);
            miscStyle.SetType(node_name == wxT("number:date-style") ? wxT("date-style") : wxT("time-style"));
            GetExtraStyles().GetMiscStyles().AddDefinition(miscStyle);
        }
    }
#endif
    else if (node_name == wxT("office:font-face-decls"))
    {
        wxXmlNode* fontFaceDeclNode = node->GetChildren();
        while (fontFaceDeclNode)
        {
            if (fontFaceDeclNode->GetName() == wxT("style:font-face"))
            {
                wxString styleName = fontFaceDeclNode->GetAttribute(wxT("style:name"), wxEmptyString);
                wxString familyName = fontFaceDeclNode->GetAttribute(wxT("svg:font-family"), wxEmptyString);
                if (!styleName.IsEmpty() && !familyName.IsEmpty())
                {
                    // Remove single quotes
                    if (familyName[0] == wxT('\''))
                        familyName = familyName.Mid(1);
                    if (!familyName.IsEmpty() && familyName[familyName.Length()-1] == wxT('\''))
                        familyName = familyName.Mid(0, familyName.Length()-1);

                    m_fontNameMapping[styleName] = familyName;
                }
            }

            fontFaceDeclNode = fontFaceDeclNode->GetNext();
        }

        return true;
    }
#ifdef wxHAVE_RICHTEXT2
    else if (node_name == wxT("style:page-layout"))
    {
        wxRichTextPageLayoutStyle style;
        if (ParsePageLayoutStyle(node, style))
            GetExtraStyles().AddPageLayoutStyle(style);

        return true;
    }
    else if (node_name == wxT("office:master-styles"))
    {
        wxXmlNode* masterStyleNode = FindChildNode(wxT("style:master-page"), node);
        if (masterStyleNode)
        {
            m_defaultPageLayoutName = masterStyleNode->GetAttribute(wxT("style:page-layout-name"), wxEmptyString);
        }

        masterStyleNode = node->GetChildren();
        while (masterStyleNode)
        {
            if (masterStyleNode->GetName() == wxT("style:master-page"))
            {
                wxRichTextMasterPageStyle style;
                if (ParseMasterPageStyle(masterStyleNode, style))
                {
                    GetExtraStyles().AddMasterPageStyle(style);

                    if (style.m_name == wxT("Standard"))
                        m_defaultPageLayoutName = style.m_pageLayoutName;
                }
            }
            masterStyleNode = masterStyleNode->GetNext();
        }

        return true;
    }
    else if (node_name == wxT("text:notes-configuration"))
    {
        wxString noteClass = node->GetAttribute(wxT("text:note-class"), wxEmptyString);
        wxString numFormat = node->GetAttribute(wxT("style:num-format"), wxEmptyString);
        int numStyle = ParseNumberFormat(numFormat);
        if (numStyle != 0)
        {
            if (noteClass == wxT("footnote"))
                GetExtraStyles().GetFootnotesInfo().SetFootnotesNumberingStyle(numStyle);
            else if (noteClass == wxT("endnote"))
                GetExtraStyles().GetFootnotesInfo().SetEndnotesNumberingStyle(numStyle);
        }

        return true;
    }
#endif

    return false; // No other style oriented nodes supported so far
}

// Parse an outline or list level specification
bool wxRichTextODTImportHandler::ParseListLevel(wxXmlNode* listStyleNode, wxRichTextAttr& levelAttr,
    wxString& numPrefix, wxString& numSuffix, int& displayLevels)
{
    int level = wxAtoi(listStyleNode->GetAttribute(wxT("text:level"), wxEmptyString)) - 1;
    displayLevels = wxAtoi(listStyleNode->GetAttribute(wxT("text:display-levels"), wxEmptyString));
    wxString textStyleName = GetReadableStyleName(RemoveUnwantedCharacters(listStyleNode->GetAttribute(wxT("text:style-name"), wxEmptyString)));
    numPrefix = listStyleNode->GetAttribute(wxT("style:num-prefix"), wxEmptyString);
    numSuffix = listStyleNode->GetAttribute(wxT("style:num-suffix"), wxEmptyString);
    wxString numFormat = listStyleNode->GetAttribute(wxT("style:num-format"), wxEmptyString);
    wxString bulletChar = listStyleNode->GetAttribute(wxT("text:bullet-char"), wxEmptyString);
    wxString fontName;
    wxString listLevelPositionSpaceMode; // e.g. label-alignment
    wxString labelFollowedBy; // e.g. listtab
    double tabStopPosition = 0.0;
    double textIndent = 0.0; // typically negative
    double marginLeft = 0.0;
    double spaceBeforeBullet = 0.0;
    double minLabelWidth = 0.0;

    bool isBullet = true;
    if (listStyleNode->GetName() == wxT("text:list-level-style-bullet"))
        isBullet = true;
    else if (listStyleNode->GetName() == wxT("text:list-level-style-number"))
        isBullet = false;
    else if (listStyleNode->HasAttribute(wxT("style:num-format")))
        isBullet = false;

    wxXmlNode* levelNode = listStyleNode->GetChildren();
    while (levelNode)
    {
        if (levelNode->GetName() == wxT("style:list-level-properties"))
        {
            listLevelPositionSpaceMode = levelNode->GetAttribute(wxT("text:list-level-position-and-space-mode"), wxEmptyString);
            spaceBeforeBullet = GetODTCm(levelNode->GetAttribute(wxT("text:space-before"), wxEmptyString))*100.0;
            minLabelWidth = GetODTCm(levelNode->GetAttribute(wxT("text:min-label-width"), wxEmptyString))*100.0;

            wxXmlNode* propertiesNode = levelNode->GetChildren();
            while (propertiesNode)
            {
                if (propertiesNode->GetName() == wxT("style:list-level-label-alignment"))
                {
                    labelFollowedBy = propertiesNode->GetAttribute(wxT("text:label-followed-by"), wxEmptyString);
                    tabStopPosition = GetODTCm(propertiesNode->GetAttribute(wxT("text:list-tab-stop-position"), wxEmptyString))*100.0;
                    textIndent = GetODTCm(propertiesNode->GetAttribute(wxT("fo:text-indent"), wxEmptyString))*100.0;
                    marginLeft = GetODTCm(propertiesNode->GetAttribute(wxT("fo:margin-left"), wxEmptyString))*100.0;
                }

                propertiesNode = propertiesNode->GetNext();
            }
        }
        else if (levelNode->GetName() == wxT("style:text-properties"))
        {
            fontName = GetFontFamilyName(levelNode->GetAttribute(wxT("style:font-name"), wxEmptyString));
        }

        levelNode = levelNode->GetNext();
    }

    levelAttr.SetOutlineLevel(level);

    int indent = (int) textIndent;
    if (indent == 0.0)
        indent = (int) -minLabelWidth;

    levelAttr.SetLeftIndent((int) (spaceBeforeBullet+marginLeft+indent), -indent);

    wxArrayInt tabStops;
    tabStops.Add((int) tabStopPosition);
    levelAttr.SetTabs(tabStops);

    if (isBullet)
    {
        if (!fontName.IsEmpty())
            levelAttr.SetBulletFont(fontName);
        int bulletStyle = wxTEXT_ATTR_BULLET_STYLE_SYMBOL;
        levelAttr.SetBulletStyle(bulletStyle);

        // Check for invalid characters in bullet text that could cause XML load/save problems
        size_t c;
        for (c = 0; c < bulletChar.Length(); c++)
        {
            int ch = (int) bulletChar[c];
            if (ch < 32)
            {
                bulletChar = wxEmptyString;
                break;
            }
        }

        if (!bulletChar.IsEmpty())
            levelAttr.SetBulletText(bulletChar);
    }
    else
    {
        int bulletStyle = ParseNumberFormat(numFormat);

        if (numPrefix.Contains(wxT("(")) && numSuffix.Contains(wxT(")")))
            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_PARENTHESES;
        else if (!numPrefix.Contains(wxT("(")) && numSuffix.Contains(wxT(")")))
            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS;

        if (numSuffix.Contains(wxT(".")))
            bulletStyle |= wxTEXT_ATTR_BULLET_STYLE_PERIOD;

        levelAttr.SetBulletStyle(bulletStyle);
    }

    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Parse a master page style
bool wxRichTextODTImportHandler::ParseMasterPageStyle(wxXmlNode* masterStyleNode, wxRichTextMasterPageStyle& style)
{
    style.m_name = GetReadableStyleName(RemoveUnwantedCharacters(masterStyleNode->GetAttribute(wxT("style:name"), wxEmptyString)));
    style.m_pageLayoutName = GetReadableStyleName(RemoveUnwantedCharacters(masterStyleNode->GetAttribute(wxT("style:page-layout-name"), wxEmptyString)));
    style.m_nextStyleName = GetReadableStyleName(RemoveUnwantedCharacters(masterStyleNode->GetAttribute(wxT("style:next-style-name"), wxEmptyString)));

    wxXmlNode* headerNode = FindChildNode(wxT("style:header"), masterStyleNode);
    wxXmlNode* firstHeaderNode = FindChildNode(wxT("style:header-first"), masterStyleNode);
    wxXmlNode* leftHeaderNode = FindChildNode(wxT("style:header-left"), masterStyleNode);

    wxXmlNode* footerNode = FindChildNode(wxT("style:footer"), masterStyleNode);
    wxXmlNode* firstFooterNode = FindChildNode(wxT("style:footer-first"), masterStyleNode);
    wxXmlNode* leftFooterNode = FindChildNode(wxT("style:footer-left"), masterStyleNode);

    if (headerNode)
    {
        wxRichTextCompositeObject* h = & style.m_header;
        WriteODTChildren(headerNode, & h);
    }

    if (firstHeaderNode)
    {
        wxRichTextCompositeObject* h = & style.m_headerFirstPage;
        WriteODTChildren(firstHeaderNode, & h);
    }

    if (leftHeaderNode)
    {
        wxRichTextCompositeObject* h = & style.m_headerLeftPage;
        WriteODTChildren(leftHeaderNode, & h);
    }

    if (footerNode)
    {
        wxRichTextCompositeObject* f = & style.m_footer;
        WriteODTChildren(footerNode, & f);
    }

    if (firstFooterNode)
    {
        wxRichTextCompositeObject* f = & style.m_footerFirstPage;
        WriteODTChildren(firstFooterNode, & f);
    }

    if (leftFooterNode)
    {
        wxRichTextCompositeObject* f = & style.m_footerLeftPage;
        WriteODTChildren(leftFooterNode, & f);
    }

    wxRichTextPageLayoutStyle* layoutStyle = GetExtraStyles().FindPageLayoutStyle(style.m_pageLayoutName);
    if (layoutStyle)
    {
        layoutStyle->m_headerStyle.m_enabled = (headerNode != NULL || firstHeaderNode != NULL || leftHeaderNode != NULL);
        layoutStyle->m_headerStyle.m_sameFirst = (firstHeaderNode == NULL);
        layoutStyle->m_headerStyle.m_sameLeftRight = (leftHeaderNode == NULL);

        layoutStyle->m_footerStyle.m_enabled = (footerNode != NULL || firstFooterNode != NULL || leftFooterNode != NULL);
        layoutStyle->m_footerStyle.m_sameFirst = (firstFooterNode == NULL);
        layoutStyle->m_footerStyle.m_sameLeftRight = (leftFooterNode == NULL);
    }

    return true;
}

// Parse a page layout style
bool wxRichTextODTImportHandler::ParsePageLayoutStyle(wxXmlNode* pageLayoutNode, wxRichTextPageLayoutStyle& style)
{
    style.m_name = GetReadableStyleName(RemoveUnwantedCharacters(pageLayoutNode->GetAttribute(wxT("style:name"), wxEmptyString)));

    wxXmlNode* childNode = pageLayoutNode->GetChildren();
    while (childNode)
    {
        if (childNode->GetName() == wxT("style:page-layout-properties"))
        {
            // Parse margin and size attributes
            ParseParagraphStyleProperties(childNode, style.m_pageSize, wxEmptyString);

            wxSize paperSize = wxSize(style.m_pageSize.GetTextBoxAttr().GetWidth().GetValue(), style.m_pageSize.GetTextBoxAttr().GetHeight().GetValue());
            wxPrintPaperType* paperType = wxThePrintPaperDatabase->FindPaperType(paperSize);
            if (paperType && paperType->GetId() != wxPAPER_NONE)
            {
                style.m_paperSize = paperType->GetId();
                style.m_pageSize.GetTextBoxAttr().GetWidth().Reset();
                style.m_pageSize.GetTextBoxAttr().GetHeight().Reset();
            }

            if (childNode->HasAttribute(wxT("style:num-format")))
            {
                wxString numFormat = childNode->GetAttribute(wxT("style:num-format"), wxEmptyString);
                style.m_numberingStyle = ParseNumberFormat(numFormat);
            }

            if (childNode->HasAttribute(wxT("style:page-usage")))
            {
                wxString pageUsage = childNode->GetAttribute(wxT("style:page-usage"), wxEmptyString);
                if (pageUsage == wxT("mirrored"))
                    style.m_layoutMode = wxRichTextPageLayoutStyle::LayoutMode_Mirrored;
                else if (pageUsage == wxT("left"))
                    style.m_layoutMode = wxRichTextPageLayoutStyle::LayoutMode_OnlyLeft;
                else if (pageUsage == wxT("right"))
                    style.m_layoutMode = wxRichTextPageLayoutStyle::LayoutMode_OnlyRight;
                else
                    style.m_layoutMode = wxRichTextPageLayoutStyle::LayoutMode_RightAndLeft;
            }
        }
        else if (childNode->GetName() == wxT("style:header-style"))
        {
            ParseParagraphStyleProperties(childNode, style.m_headerStyle.m_attr, wxEmptyString);
        }
        else if (childNode->GetName() == wxT("style:footer-style"))
        {
            ParseParagraphStyleProperties(childNode, style.m_footerStyle.m_attr, wxEmptyString);
        }
        childNode = childNode->GetNext();
    }
    return true;
}

#endif

wxRichTextODTParseStyleResult wxRichTextODTImportHandler::ParseNodeStyle(wxXmlNode* node)
{
    // Get the style:family to filter supported ones and choose type of the style from it
    wxString family(node->GetAttribute(wxT("style:family"), wxEmptyString));
    if (node->GetName() == wxT("style:page-layout"))
        family = wxT("page-layout");

    if ((family == wxT("text")) || (family == wxT("paragraph"))
#ifdef wxHAVE_RICHTEXT2
        || (family == wxT("table")) || (family == wxT("table-row")) ||
           (family == wxT("table-column")) || (family == wxT("table-cell")) ||
           (family == wxT("page-layout"))
#endif
        )
    {
        return ParseNodeTextStyle(node);
    } else if (family == wxT("graphic"))
    {
        return ParseNodeGraphicStyle(node);
    }

    return wxNullVariant;
}

wxRichTextODTParseStyleResult wxRichTextODTImportHandler::ParseNodeTextStyle(wxXmlNode* node)
{
    // To build return value;
    wxRichTextODTParseStyleResult result;

    // Get the style:family to filter supported ones and choose type of the style from it
    wxString family(node->GetAttribute(wxT("style:family"), wxEmptyString));

    // Should be obsolete now we're parsing page layouts properly
    if (node->GetName() == wxT("style:page-layout"))
        family = wxT("page-layout");

    // Get eventual style name (empty for default styles)
    wxString name(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:name"), wxEmptyString))));

    // Get eventual base style name (empty if this style has no base style)
    wxString base_name(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:parent-style-name"), wxEmptyString))));

    // Get any master page style associated with this style
    wxString masterPageStyleName(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:master-page-name"), wxEmptyString))));

    wxRichTextAttr attr;
    if (node->HasAttribute(wxT("style:outline-level")))
    {
        attr.SetOutlineLevel(wxAtoi(node->GetAttribute(wxT("style:outline-level"), wxEmptyString)) - 1);
    }
    else if (node->HasAttribute(wxT("style:default-outline-level")))
    {
        attr.SetOutlineLevel(wxAtoi(node->GetAttribute(wxT("style:default-outline-level"), wxEmptyString)) - 1);

        m_outlineHeadingStyles.Add(name);

        if (node->HasAttribute(wxT("style:list-style-name")))
        {
            // If this is present but empty, it indicates that the corresponding outline style's paragraph style name
            // is empty.
            wxString listStyleName = GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("style:list-style-name"), wxEmptyString)));
            m_paragraphStyleNameToListStyleNameMapping[name] = listStyleName;
        }

    }

    // We are so far not interested in other style properties,
    // rather we are interested in children's ones, as they carry
    // the style attributes definitions. So we set new clean
    // attributes definition and collect all supported attributes from
    // properties of the children into it. However if style definition
    // does not have children, we are not interested in it.

    // JACS: actually we have to be interested in it because it may be used.
    // So ignore the fact it has no properties, and clean up the styles and content later.
    node = node->GetChildren();

    // We can construct proper kind of style object already,
    // as we know its kind from the style family
    wxRichTextStyleDefinition *style = NULL;
    if (family == wxT("text"))
        style = new wxRichTextCharacterStyleDefinition;
    else if (family == wxT("paragraph"))
        style = new wxRichTextParagraphStyleDefinition;
#ifdef wxHAVE_RICHTEXT2
    else if (family == wxT("table"))
    {
        style = new wxRichTextBoxStyleDefinition;
        style->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Table")));
    }
    else if (family == wxT("table-row"))
    {
        style = new wxRichTextBoxStyleDefinition;
        style->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Row")));
    }
    else if (family == wxT("table-column"))
    {
        style = new wxRichTextBoxStyleDefinition;
        style->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Column")));
    }
    else if (family == wxT("table-cell"))
    {
        style = new wxRichTextBoxStyleDefinition;
        style->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Cell")));
    }
    else if (family == wxT("page-layout"))
    {
        style = new wxRichTextBoxStyleDefinition;
        style->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("PageLayout")));
    }
#endif

    if (!style)
        return result;

    // For all but default styles we set the style name
    if (!name.IsEmpty())
    {
        style->SetName(name);
    }
    // We set base style name as well, if one defined
    if (!base_name.IsEmpty())
    {
        style->SetBaseStyle(base_name);
    }

#ifdef wxHAVE_RICHTEXT2
    if (!masterPageStyleName.IsEmpty())
        style->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyleName);
#endif

    // Heuristic - the first named style we find with no base style can be viewed as the default style, usually 'Standard',
    // and can take on the default style we previously parsed.
    if (family == wxT("paragraph") && !name.IsEmpty() && base_name.IsEmpty())
    {
        if (m_foundDefaultParagraphStyle.IsEmpty())
            m_foundDefaultParagraphStyle = name;

        if (GetApplyStyleSheetDefaults())
        {
            // New behaviour: don't apply the default attributes to new paragraph styles,
            // since they will be combined dynamically with them.
        }
        else
        {
            // Old behaviour: apply defaults to the all the base styles
            // See later processing for where this is done now.

            // Make some firm defaults such that if the paragraph defaults omit them, we are not prone
            // to the paragraph defaults in a later-written ODT file being different (e.g. taken from "Normal").
            // The Standard paragraph style will override those defaults.
            // Do this for any paragraph style that has no base name.
#if 0
            wxRichTextAttr initialDefaults;
            initialDefaults.SetParagraphSpacingBefore(0);
            initialDefaults.SetParagraphSpacingAfter(0);
            initialDefaults.SetLineSpacing(10);
            initialDefaults.SetLeftIndent(0, 0);
            initialDefaults.SetRightIndent(0);
            initialDefaults.SetFontSize(12);

            attr.Apply(initialDefaults);
            attr.Apply(m_defaultParagraphAttr);
#endif
        }
    }

    // Now we are ready to scan children for attributes (node properties describing them)
    ParseParagraphStyleProperties(node, attr, family
#ifdef wxHAVE_RICHTEXT2
                , & style->GetProperties()
#endif
        );
    
    style->SetStyle(attr);

    return style;
}

void wxRichTextODTImportHandler::ParseParagraphStyleProperties(wxXmlNode* parentNode, wxRichTextAttr& attr, const wxString& family
#ifdef wxHAVE_RICHTEXT2
    , wxRichTextProperties* properties
#endif
    )
{
    wxXmlNode* node = parentNode;

    // Now we are ready to scan children for attributes (node properties describing them)
    while (node)
    {
        for (wxXmlProperty *prop = node->GetAttributes(); prop; prop
                = prop->GetNext())
        {
            const wxString prop_name(prop->GetName());

            // CHARACTER STYLE PROPERTIES
            // --------------------------
            if (prop_name == wxT("fo:font-weight") /* || prop_name == wxT("style:font-weight-complex") */)
            {
                if (prop->GetValue() == wxT("bold"))
                    attr.SetFontWeight(wxFONTWEIGHT_BOLD);
                else if (prop->GetValue() == wxT("normal"))
                    attr.SetFontWeight(wxFONTWEIGHT_NORMAL);
            }
            else if (prop_name == wxT("fo:font-style") /* || prop_name == wxT("style:font-style-complex") */)
            {
                if (prop->GetValue() == wxT("italic"))
                {
                    attr.SetFontStyle(wxFONTSTYLE_ITALIC);
                }
                else if (prop->GetValue() == wxT("normal"))
                {
                    attr.SetFontStyle(wxFONTSTYLE_NORMAL);
                }
            }
            else if (prop_name == wxT("style:text-underline-style"))
            {
                if (prop->GetValue() == wxT("none"))
                    attr.SetFontUnderlined(false);
                else
                    attr.SetFontUnderlined(true);
            }
            else if (prop_name == wxT("fo:font-size") /* || prop_name == wxT("style:font-size-complex") */)
            {
                unsigned long pt = 0;
                prop->GetValue().ToULong(&pt);
                if (prop->GetValue().Find(wxT("%")) != -1)
                    attr.SetFontSize(int((12.0 * double(pt)) / 100.0));
                else
                    attr.SetFontSize(pt);

                // Sanity check to avoid crash on Mac
                if (attr.HasFontSize() && attr.GetFontSize() < 2)
                    attr.SetFontSize(2);
            } else if (prop_name == wxT("style:font-name") /* || prop_name == wxT("style:font-name-complex") */)
            {
                attr.SetFontFaceName(GetFontFamilyName(prop->GetValue()));
            }
            else if (prop_name == wxT("fo:color"))
            {
                wxColour textColour;
                wxString strColour = prop->GetValue();
                textColour.Set(strColour);

                attr.SetTextColour(textColour);
            }
            else if (prop_name == wxT("fo:background-color"))
            {
                wxString strColour = prop->GetValue();
                if (strColour == wxT("transparent"))
                {
                    // Do nothing if transparent
                }
                else
                {
                    wxColour bgColour;
                    bgColour.Set(strColour);

                    attr.SetBackgroundColour(bgColour);
                }
            }
            else if (prop_name == wxT("fo:text-transform"))
            {
                wxString value = prop->GetValue();
                if (value == wxT("uppercase"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_CAPITALS|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_CAPITALS|attr.GetTextEffectFlags());
                }
#if 0
                // NO: this is specified in fo:font-variant
                else if (value == wxT("small-caps"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS|attr.GetTextEffectFlags());
                }
#endif
                else if (value == wxT("none"))
                {
                    // If we explicitly say there is no transformation, then we will need to override
                    // any such flags when combining attributes.
                    attr.SetTextEffects(~wxTEXT_ATTR_EFFECT_CAPITALS & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_CAPITALS | attr.GetTextEffectFlags());
                }
            }
            else if (prop_name == wxT("fo:font-variant"))
            {
                wxString value = prop->GetValue();
                if (value == wxT("small-caps"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS|attr.GetTextEffectFlags());
                }
                else if (value == wxT("normal"))
                {
                    attr.SetTextEffects(~wxTEXT_ATTR_EFFECT_SMALL_CAPITALS & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS|attr.GetTextEffectFlags());
                }
            }
            else if (prop_name == wxT("fo:text-shadow"))
            {
                if (prop->GetValue() != wxT("none"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SHADOW|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SHADOW|attr.GetTextEffectFlags());
                }
                else
                {
                    attr.SetTextEffects(~wxTEXT_ATTR_EFFECT_SHADOW & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SHADOW|attr.GetTextEffectFlags());
                }
            }
            else if (prop_name == wxT("style:text-outline"))
            {
                if (prop->GetValue() == wxT("true"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_OUTLINE|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_OUTLINE|attr.GetTextEffectFlags());
                }
                else if (prop->GetValue() == wxT("false"))
                {
                    attr.SetTextEffects(~wxTEXT_ATTR_EFFECT_OUTLINE & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_OUTLINE|attr.GetTextEffectFlags());
                }
            }
            else if (prop_name == wxT("style:text-position"))
            {
                wxString value = prop->GetValue();
                // Can be e.g. "super 58%"
                if (value.Find(wxT("super")) != wxNOT_FOUND)
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUPERSCRIPT|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUPERSCRIPT|attr.GetTextEffectFlags());
                }
                else if (value.Find(wxT("sub")) != wxNOT_FOUND)
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUBSCRIPT|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUBSCRIPT|attr.GetTextEffectFlags());
                }
                else
                {
                    // Look at the number first number - roughly speaking, negative for subscript, positive for superscript.
                    int n = 0;
                    wxSscanf(value.c_str(), wxT("%d"), & n);
                    if (n > 0)
                    {
                        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUPERSCRIPT|attr.GetTextEffects());
                        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUPERSCRIPT|attr.GetTextEffectFlags());
                    }
                    else if (n < 0)
                    {
                        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUBSCRIPT|attr.GetTextEffects());
                        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUBSCRIPT|attr.GetTextEffectFlags());
                    }
                }
            }
            else if (prop_name == wxT("style:font-relief"))
            {
                if (prop->GetValue() == wxT("embossed"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_EMBOSS|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_EMBOSS|attr.GetTextEffectFlags());
                }
                else if (prop->GetValue() == wxT("engraved"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_ENGRAVE|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_ENGRAVE|attr.GetTextEffectFlags());
                }
                else if (prop->GetValue() == wxT("none"))
                {
                    attr.SetTextEffects(~(wxTEXT_ATTR_EFFECT_EMBOSS|wxTEXT_ATTR_EFFECT_ENGRAVE) & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_EMBOSS|wxTEXT_ATTR_EFFECT_ENGRAVE|attr.GetTextEffectFlags());
                }
            }
            else if (prop_name == wxT("style:text-line-through-style"))
            {
                if (prop->GetValue() == wxT("solid"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_STRIKETHROUGH|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH|attr.GetTextEffectFlags());
                }
                else if (prop->GetValue() == wxT("double"))
                {
                    attr.SetTextEffects(wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH|attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH|attr.GetTextEffectFlags());
                }
                else if (prop->GetValue() == wxT("none"))
                {
                    attr.SetTextEffects(~wxTEXT_ATTR_EFFECT_STRIKETHROUGH & attr.GetTextEffects());
                    attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH|attr.GetTextEffectFlags());
                }
            }
            

            // PARAGRAPH/BOX STYLE PROPERTIES
            // --------------------------

            else if (prop_name == wxT("fo:margin-bottom"))
            {
                if ((family == wxT("text")) || (family == wxT("paragraph")))
                {
                    double d = GetODTCm(prop->GetValue());
                    attr.SetParagraphSpacingAfter(int(d * 100));
                }
#ifdef wxHAVE_RICHTEXT2
                else
                {
                    attr.GetTextBoxAttr().GetMargins().GetBottom() = ParseRichTextDimension(prop->GetValue());
                }
#endif
            }
            else if (prop_name == wxT("fo:margin-top"))
            {
                if ((family == wxT("text")) || (family == wxT("paragraph")))
                {
                    double d = GetODTCm(prop->GetValue());
                    attr.SetParagraphSpacingBefore(int(d * 100));
                }
#ifdef wxHAVE_RICHTEXT2
                else
                {
                    attr.GetTextBoxAttr().GetMargins().GetTop() = ParseRichTextDimension(prop->GetValue());
                }
#endif
            }
            else if (prop_name == wxT("fo:margin-left"))
            {
                if ((family == wxT("text")) || (family == wxT("paragraph")))
                {
                    double d = GetODTCm(prop->GetValue()) * 100;
                    attr.SetLeftIndent(attr.GetLeftIndent(), int(d - attr.GetLeftIndent()));
                }
#ifdef wxHAVE_RICHTEXT2
                else
                {
                    attr.GetTextBoxAttr().GetMargins().GetLeft() = ParseRichTextDimension(prop->GetValue());
                }
#endif
            }
            else if (prop_name == wxT("fo:margin-right"))
            {
                if ((family == wxT("text")) || (family == wxT("paragraph")))
                {
                    double d = GetODTCm(prop->GetValue()) * 100;
                    attr.SetRightIndent(int(d));
                }
#ifdef wxHAVE_RICHTEXT2
                else
                {
                    attr.GetTextBoxAttr().GetMargins().GetRight() = ParseRichTextDimension(prop->GetValue());
                }
#endif
            }
            else if (prop_name == wxT("fo:margin"))
            {
#ifdef wxHAVE_RICHTEXT2
                if ((family == wxT("text")) || (family == wxT("paragraph")))
                {
                    // Not relevant to text or paragraphs
                }
                else
                {
                    wxTextAttrDimension dim(ParseRichTextDimension(prop->GetValue()));
                    attr.GetTextBoxAttr().GetMargins().GetTop() = dim;
                    attr.GetTextBoxAttr().GetMargins().GetRight() = dim;
                    attr.GetTextBoxAttr().GetMargins().GetBottom() = dim;
                    attr.GetTextBoxAttr().GetMargins().GetLeft() = dim;
                }
#endif
            }

            else if (prop_name == wxT("fo:padding-bottom"))
            {
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetPadding().GetBottom() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("fo:padding-top"))
            {
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetPadding().GetTop() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("fo:padding-left"))
            {
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetPadding().GetLeft() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("fo:padding-right"))
            {
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetPadding().GetRight() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("fo:padding"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrDimension dim(ParseRichTextDimension(prop->GetValue()));
                attr.GetTextBoxAttr().GetPadding().GetTop() = dim;
                attr.GetTextBoxAttr().GetPadding().GetRight() = dim;
                attr.GetTextBoxAttr().GetPadding().GetBottom() = dim;
                attr.GetTextBoxAttr().GetPadding().GetLeft() = dim;
#endif
            }

            // TODO: handle double borders, somehow.
            // style:border-line-width="innerwidth spacing outerwidth"
            else if (prop_name == wxT("style:border-line-width"))
            {
            }

            else if (prop_name == wxT("fo:border"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrBorder border(ParseBorder(prop->GetValue()));
                attr.GetTextBoxAttr().GetBorder().GetTop() = border;
                attr.GetTextBoxAttr().GetBorder().GetLeft() = border;
                attr.GetTextBoxAttr().GetBorder().GetRight() = border;
                attr.GetTextBoxAttr().GetBorder().GetBottom() = border;
#endif
            }
            else if (prop_name == wxT("fo:border-left"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrBorder border(ParseBorder(prop->GetValue()));
                attr.GetTextBoxAttr().GetBorder().GetLeft() = border;
#endif
            }
            else if (prop_name == wxT("fo:border-top"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrBorder border(ParseBorder(prop->GetValue()));
                attr.GetTextBoxAttr().GetBorder().GetTop() = border;
#endif
            }
            else if (prop_name == wxT("fo:border-right"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrBorder border(ParseBorder(prop->GetValue()));
                attr.GetTextBoxAttr().GetBorder().GetRight() = border;
#endif
            }
            else if (prop_name == wxT("fo:border-bottom"))
            {
#ifdef wxHAVE_RICHTEXT2
                wxTextAttrBorder border(ParseBorder(prop->GetValue()));
                attr.GetTextBoxAttr().GetBorder().GetBottom() = border;
#endif
            }
#ifdef wxHAVE_RICHTEXT2
#if wxRICHTEXT_USE_SHADOW
            else if (prop_name == wxT("style:shadow"))
            {
                wxArrayString shadow = DataUtilities::StringToArray(prop->GetValue(), wxT(" "));
                if (shadow.GetCount() > 2)
                {
                    wxColour colour(shadow[0]);
                    wxTextAttrDimension offsetX = ParseRichTextDimension(shadow[1], true);
                    wxTextAttrDimension offsetY = ParseRichTextDimension(shadow[2], true);
                    
                    attr.GetTextBoxAttr().GetShadow().SetValid(true);
                    attr.GetTextBoxAttr().GetShadow().SetColour(colour);
                    attr.GetTextBoxAttr().GetShadow().SetOffsetX(offsetX);
                    attr.GetTextBoxAttr().GetShadow().SetOffsetY(offsetY);
                }
            }
            else if (prop_name == wxT("draw:shadow-opacity"))
            {
                wxTextAttrDimension opacity = ParseRichTextDimension(prop->GetValue());
                attr.GetTextBoxAttr().GetShadow().SetOpacity(opacity);
            }
#endif
#endif
            else if (prop_name == wxT("style:width"))
            {
                // Used in "table" family
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetSize().GetWidth() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("style:column-width"))
            {
                // Used in "table-column" family.
                // Can we handle "style:rel-column-width"?
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetSize().GetWidth() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("style:rel-column-width"))
            {
                // Can't handle at present. Assume that the column width is given.
            }
            else if (prop_name == wxT("style:row-height"))
            {
                // Used in "table-row" family.
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetSize().GetHeight() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("style:use-optimal-row-height"))
            {
                // Used in "table-row" family.
                // Assume this is the case anyway, if no absolute height.
            }
            else if (prop_name == wxT("style:min-row-height"))
            {
                // Used in "table-row" family.
                // Might not be used in wxRTC implementation.
#ifdef wxHAVE_RICHTEXT2
                attr.GetTextBoxAttr().GetMinSize().GetHeight() = ParseRichTextDimension(prop->GetValue());
#endif
            }
            else if (prop_name == wxT("table:align"))
            {
                // Used in "table" family.
#ifdef wxHAVE_RICHTEXT2
                wxString alignment = prop->GetValue();
                if (alignment == wxT("margins"))
                {
                    attr.GetTextBoxAttr().GetSize().SetWidth(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
                    attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                }
                else if (alignment == wxT("center"))
                {
                    attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                }
                else if (alignment == wxT("left"))
                {
                    attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
                }
                else if (alignment == wxT("right"))
                {
                    attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
                }
#endif
            }
            else if (prop_name == wxT("table:border-model"))
            {
                // Used in "table" family.
#ifdef wxHAVE_RICHTEXT2
                if (prop->GetValue() == wxT("collapsing"))
                {
                    attr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);
                }
                else
                {
                    attr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_NONE);
                }
#endif
            }

            else if (prop_name == wxT("fo:vertical-align"))
            {
                // Used in "table-cell" family.
#ifdef wxHAVE_RICHTEXT2
                if (prop->GetValue() == wxT("top"))
                    attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);
                else if (prop->GetValue() == wxT("middle"))
                    attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);
                else if (prop->GetValue() == wxT("bottom"))
                    attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM);
#endif
            }
            else if (prop_name == wxT("style:horizontal-pos"))
            {
#ifdef wxHAVE_RICHTEXT2
                // Shouldn't deduce wrapping from this attribute, I don't think.
                // These just specify how the positions are calculated.
                // Is it OK for left and right? I think so, since in LibreOffice,
                // the x position can't be set if left or right, implying floating to left
                // or right.
                if (prop->GetValue() == wxT("left"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                else if (prop->GetValue() == wxT("right"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
#if 0
                else if (prop->GetValue() == wxT("from-left"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                    // If we reinstate this, test for GetImportRelativePositions()
                    //attr.GetTextBoxAttr().GetLeft().SetPosition(wxTEXT_BOX_ATTR_POSITION_RELATIVE);
                else if (prop->GetValue() == wxT("from-right"))
                    //attr.GetTextBoxAttr().GetRight().SetPosition(wxTEXT_BOX_ATTR_POSITION_RELATIVE);
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
                else if (prop->GetValue() == wxT("center"))
                {
                    // Correct where we process the image by centring the paragraph
                }
#endif
#endif
            }
            else if (prop_name == wxT("style:wrap"))
            {
#ifdef wxHAVE_RICHTEXT2
                // An image may be marked as parallel even though it's really none
                if (prop->GetValue() == wxT("none") || prop->GetValue() == wxT("parallel"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_NONE);
                else if (prop->GetValue() == wxT("before"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
                else if (prop->GetValue() == wxT("after"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                else if (prop->GetValue() == wxT("through"))
                {
                    // Don't have the ability to place images on text
                }
                else if (prop->GetValue() == wxT("dynamic"))
                {
                    // Not sure what this means, but is the default for the base Graphics style
                    // so don't inherit and make all images wrapping.
                }
                else if (prop->GetValue() == wxT("left"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
                else if (prop->GetValue() == wxT("right"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
                // An image may be marked as parallel even though it's really none
                else if (prop->GetValue() == wxT("none") || prop->GetValue() == wxT("parallel"))
                    attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_NONE);
#endif
            }

            else if (prop_name == wxT("fo:text-indent"))
            {
                double d = GetODTCm(prop->GetValue()) * 100;
                attr.SetLeftIndent(int(attr.GetLeftIndent() + attr.GetLeftSubIndent() + d), (int) (-d));
            }
            else if (prop_name == wxT("fo:break-before"))
            {
                wxString breakBefore = prop->GetValue();
                bool isPageBreak = (breakBefore == wxT("page") || breakBefore == wxT("even-page") || breakBefore == wxT("odd-page"));
                if (/* ((GetFlags() & wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS) == 0) && */ isPageBreak)
                    attr.SetPageBreak(true);
            }
            else if (prop_name == wxT("fo:keep-with-next"))
            {
#ifdef wxHAVE_RICHTEXT2
                if (prop->GetValue() == wxT("always"))
                    attr.SetFlags(attr.GetFlags()|wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER);
#endif
            }
            else if (prop_name == wxT("fo:text-align"))
            {
                const wxString align(prop->GetValue());
                if (align == wxT("justify"))
                    // Notice: wxTEXT_ALIGNMENT_JUSTIFIED is not implemented yet in wxRTF
                    attr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);
                else if (align == wxT("start")) // The "start" text is only deduced from the (unusual)
                    // "end" one. "start" itself was not directly observed
                    // in any *.ODT file
                    attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
                else if (align == wxT("end"))
                    attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
                else if (align == wxT("center"))
                    attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            }
            else if (prop_name == wxT("fo:line-height"))
            {
                wxString strLineHeight = prop->GetValue();
                if (strLineHeight.Find(wxT("%")) != wxNOT_FOUND)
                {
                    strLineHeight.Replace(wxT("%"), wxEmptyString);
                    double d = GetODTDouble(prop->GetValue())/10.0;
                    if (d > 0.0)
                    {
                        // Don't set less than 100% line spacing
                        if (d < 10.0)
                            d = 10.0;
                        attr.SetLineSpacing((int) d);
                    }
                }
                else
                {
                    // Absolute line height; let's very roughly estimate the line height as a 
                    // proportion.
                    // Say 12pt text is about 20 pixels high
                    int pixels = m_scaler->ODTHeightCmToPixels(prop->GetValue());

                    double proportion = wxMax(10, 10*double(pixels)/20.0);

                    if (proportion > 0.0)
                    {
                        // Don't set less than 100% line spacing
                        if (proportion < 10.0)
                            proportion = 10.0;
                        attr.SetLineSpacing((int) proportion);
                    }
                }
            }
#ifdef wxHAVE_RICHTEXT2
            // Used in style:page-layout
            else if (node->GetName() == wxT("style:page-layout-properties") && prop_name == wxT("fo:page-width"))
            {
                attr.GetTextBoxAttr().GetWidth() = ParseRichTextDimension(prop->GetValue());
            }
            else if (node->GetName() == wxT("style:page-layout-properties") && prop_name == wxT("fo:page-height"))
            {
                attr.GetTextBoxAttr().GetHeight() = ParseRichTextDimension(prop->GetValue());
            }
            else if (prop_name == wxT("style:page-number") && properties)
            {
                if (prop->GetValue() != wxT("auto"))
                    properties->SetProperty(wxT("PageStartNumber"), (long) wxAtoi(prop->GetValue()));
            }
            else if (prop_name == wxT("draw:fill"))
            {
                if (prop->GetValue() == wxT("solid"))
                {
                    attr.SetBackgroundColour(wxColour(parentNode->GetAttribute(wxT("draw:fill-color"), wxEmptyString)));
                }
            }
            else if (prop_name == wxT("draw:stroke"))
            {
                wxString strokeValue = prop->GetValue();
                wxString strokeWidthStr = parentNode->GetAttribute(wxT("svg:stroke-width"), wxEmptyString);
                wxString strokeColourStr = parentNode->GetAttribute(wxT("svg:stroke-color"), wxEmptyString);
                wxString strokeDashStr = parentNode->GetAttribute(wxT("draw:stroke-dash"), wxEmptyString);
                if (strokeValue != wxT("none") && !strokeWidthStr.IsEmpty() && !strokeColourStr.IsEmpty())
                {
                    wxTextAttrBorder border;
                    border.SetWidth(ParseRichTextDimension(strokeWidthStr));
                    border.SetColour(wxColour(strokeColourStr));
                    if (strokeValue == wxT("dash"))
                    {
                        if (strokeDashStr.Lower().Find(wxT("dot")) != wxNOT_FOUND)
                            border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DOTTED);
                        else
                            border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DASHED);
                    }
                    else
                    {
                        border.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
                    }
                    attr.GetTextBoxAttr().GetLeftBorder() = border;
                    attr.GetTextBoxAttr().GetTopBorder() = border;
                    attr.GetTextBoxAttr().GetRightBorder() = border;
                    attr.GetTextBoxAttr().GetBottomBorder() = border;
                }
            }
#endif

        } // for(wxXmlProperty *prop = node->GetProperties() ...
        node = node->GetNext(); // Move to next child now
    } // while(node)

    if (parentNode)
    {
        // Now parse the children
        wxXmlNode* paraPropNode = FindNode(wxT("style:paragraph-properties"), parentNode);
        if (paraPropNode)
        {
            wxXmlNode* child = paraPropNode->GetChildren();
            while (child)
            {
                if (child->GetName() == wxT("style:drop-cap"))
                {
                    wxRichTextAdvancedAttr advancedAttr;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    wxString strlineCount = child->GetAttribute(wxT("style:lines"), wxEmptyString);
                    wxString strLength = child->GetAttribute(wxT("style:length"), wxEmptyString);
                    wxString strDistance = child->GetAttribute(wxT("style:distance"), wxEmptyString);
                    wxString strCharStyleName = child->GetAttribute(wxT("style:style-name"), wxEmptyString);

                    advancedAttr.SetDropCapsEnabled(true);
                    if (strLength == wxT("word"))
                        advancedAttr.m_dropCapsWordCount = 1;
                    else if (!strLength.IsEmpty())
                    {
                        advancedAttr.m_dropCapsCharCount = wxAtoi(strLength);
                        if (advancedAttr.m_dropCapsCharCount < 2)
                            advancedAttr.m_dropCapsCharCount = 2;
                    }

                    if (!strCharStyleName.IsEmpty())
                        advancedAttr.m_dropCapsCharacterStyle = GetReadableStyleName(RemoveUnwantedCharacters(strCharStyleName));

                    if (!strDistance.IsEmpty())
                        advancedAttr.m_dropCapsSpaceToText = strDistance;

                    if (properties)
                        advancedAttr.CopyTo(* properties);
#endif
                }

                child = child->GetNext();
            }
        }
    }
}

wxRichTextODTParseStyleResult wxRichTextODTImportHandler::ParseNodeGraphicStyle(wxXmlNode* node)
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
    wxODTGraphicsStyle* style;
    style = new wxODTGraphicsStyle;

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
#ifdef wxHAVE_RICHTEXT2
            ParseParagraphStyleProperties(node, style->m_attr, wxT("graphic"));
#endif

            // -------------- HORIZONTAL POSITION (alignment) --------------
            wxString horizontal_pos = node->GetAttribute(wxT("style:horizontal-pos"), wxEmptyString);

            if (horizontal_pos == wxT("left"))
            {
                style->SetHorizontalPosition(
                        wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT);
            } else if (horizontal_pos == wxT("center"))
            {
                style->SetHorizontalPosition(
                        wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE);
            } else if (horizontal_pos == wxT("right"))
            {
                style->SetHorizontalPosition(
                        wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT);
            } else if (horizontal_pos == wxT("from-left"))
            {
                style->SetHorizontalPosition(
                        wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_LEFT);
            } else if (horizontal_pos == wxT("from-right"))
            {
                style->SetHorizontalPosition(
                        wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_RIGHT);
            }

            // -------------- MARGINS --------------
            if (node->HasAttribute(wxT("fo:margin-bottom")))
            {
                style->SetBottomMargin((int) GetODTCm(node->GetAttribute(wxT("fo:margin-bottom"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-left")))
            {
                style->SetLeftMargin((int) GetODTCm(node->GetAttribute(wxT("fo:margin-left"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-right")))
            {
                style->SetRightMargin((int) GetODTCm(node->GetAttribute(wxT("fo:margin-right"), wxEmptyString)) * 100);
            } else if (node->HasAttribute(wxT("fo:margin-top")))
            {
                style->SetTopMargin((int) GetODTCm(node->GetAttribute(wxT("fo:margin-top"), wxEmptyString)) * 100);
            }
        }
        node = node->GetNext();
    }

    // We have to build proper return value from the style
    wxRichTextODTParseStyleResult result = style;
    return result;
}

bool wxRichTextODTImportHandler::ParseContent(wxXmlNode* root, wxRichTextParagraphLayoutBox* parent)
{
    if (!Notify(_("Parsing content")))
        return false;

    // Find document body text
    wxArrayString request;
    request.Add(wxT("office:document-content"));
    request.Add(wxT("office:body"));
    request.Add(wxT("office:text"));

    wxXmlNode* node;
    if ((node = FindXmlBranch(request, root)))
    {
        // Write all the text by (recursively) walking through the paragraph level and below
        wxRichTextCompositeObject* p = parent;
        return WriteODTChildren(node, & p);
    }

    return false;
}

bool wxRichTextODTImportHandler::WriteODTChildren(wxXmlNode* xml,
        wxRichTextCompositeObject** parentPtr,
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
#if 0 // def __WXDEBUG__
        if (sm_visitedNodes.Find((wxObject*) node))
        {
            wxASSERT_MSG(false, wxT("We already visited this node! Recursion detected."));
        }

        sm_visitedNodes.Append((wxObject*) node);
#endif
        // Do this here in case *parentPtr was changed in the loop.
        wxRichTextCompositeObject* parent = parentPtr ? (*parentPtr) : NULL;

        // Make ready initial attributes setting:
        // basic style eventually modified by upper hierarchy objects styling
        // JACS: I don't think we need to take the basic style here.
        wxRichTextAttr attr; // (m_richTextBuffer->GetBasicStyle());
        if (original_attr)
            attr.Apply(*original_attr);

        // Get node and style names of this node ready for further processing
        wxString style_name = GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("text:style-name"), wxEmptyString)));
        wxString node_name = node->GetName();

        //----------------------------------
        // Deal with new paragraphs
        if (node_name == wxT("text:p") || node_name == wxT("text:h"))
        {
            if (style_name.IsEmpty())
                style_name = wxT("Standard");

            // If this paragraph has named style, set it
            if (!style_name.IsEmpty())
            {
                attr.SetParagraphStyleName(style_name);
                {
                    // Don't do notification every time
                    static int sm_paraNotification = 0;
                    sm_paraNotification ++;
                    if (sm_paraNotification >= 50)
                    {
                        sm_paraNotification = 0;
                        if (!Notify(wxString::Format(_("Processing paragraph %s"), style_name.c_str())))
                            return false;
                    }
                }
            }

            bool haveBox = false;
            wxRichTextAttr defAttr;

            if (parent)
            {
                wxRichTextCompositeObject* actualParent = parent;
#ifdef wxHAVE_RICHTEXT2
                wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(style_name);
                if (def)
                {
                    defAttr = m_fastStyleSheet.GetStyleMergedWithBase(def);
                    defAttr.SetFlags(defAttr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                    if (defAttr.GetTextBoxAttr().GetBorder().GetLeft().IsValid() &&
                        defAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid() &&
                        defAttr.GetTextBoxAttr().GetBorder().GetRight().IsValid() &&
                        defAttr.GetTextBoxAttr().GetBorder().GetBottom().IsValid())
                    {
                        haveBox = true;

                        // Make a text box
                        wxAutomaticStylesHelper helper;
                        bool createdNewStyle1 = false, createdNewStyle2 = false;

                        wxRichTextAttr attrOuter = defAttr;
                        wxRichTextAttr attrInner = defAttr;

                        wxRichTextAttr boxAttr;
                        boxAttr.GetTextBoxAttr().GetBorder() = defAttr.GetTextBoxAttr().GetBorder();
                        attrOuter.GetTextBoxAttr().Reset();
                        attrInner.GetTextBoxAttr().Reset();

                        // Give the padding to the box
                        boxAttr.GetTextBoxAttr().GetPadding() = defAttr.GetTextBoxAttr().GetPadding();

                        // Calculate width of box from the page size - margins. Otherwise
                        // the box will auto-size, and on output to ODT, the size will have to be guessed.
                        // Also for DOCX!!!
                        if (!m_defaultPageLayoutName.IsEmpty())
                        {
                            //wxRichTextBoxStyleDefinition* pageLayoutDef = m_fastStyleSheet.FindBoxStyle(m_defaultPageLayoutName);
                            wxRichTextPageLayoutStyle* pageLayoutDef = GetExtraStyles().FindPageLayoutStyle(m_defaultPageLayoutName);
                            if (pageLayoutDef)
                            {
                                //wxRichTextAttr layoutAttr = pageLayoutDef->GetStyle();
                                wxRichTextAttr layoutAttr = pageLayoutDef->GetPageSize();

                                if (layoutAttr.GetTextBoxAttr().GetWidth().IsValid() &&
                                    layoutAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                                {
                                    int pageWidth = layoutAttr.GetTextBoxAttr().GetWidth().GetValue();
                                    if (layoutAttr.GetTextBoxAttr().GetMargins().GetLeft().IsValid() &&
                                        layoutAttr.GetTextBoxAttr().GetMargins().GetLeft().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                                    {
                                        pageWidth -= layoutAttr.GetTextBoxAttr().GetMargins().GetLeft().GetValue();
                                    }
                                    
                                    if (layoutAttr.GetTextBoxAttr().GetMargins().GetRight().IsValid() &&
                                        layoutAttr.GetTextBoxAttr().GetMargins().GetRight().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                                    {
                                        pageWidth -= layoutAttr.GetTextBoxAttr().GetMargins().GetRight().GetValue();
                                    }

                                    if (defAttr.HasLeftIndent())
                                        pageWidth -= defAttr.GetLeftIndent();
                                    if (defAttr.HasRightIndent())
                                        pageWidth -= defAttr.GetRightIndent();

                                    boxAttr.GetTextBoxAttr().GetSize().SetWidth(pageWidth, wxTEXT_ATTR_UNITS_TENTHS_MM);
                                }
                            }
                        }

                        // First, outer. Any indentation will already be present.
                        attrOuter.SetFlags(attrOuter.GetFlags() &
                            ~(wxTEXT_ATTR_OUTLINE_LEVEL|wxTEXT_ATTR_TABS|wxTEXT_ATTR_LIST_STYLE_NAME|wxTEXT_ATTR_TEXT_COLOUR|wxTEXT_ATTR_BACKGROUND_COLOUR));
                        if (attrOuter.HasLineSpacing() && attrOuter.GetLineSpacing() != 10)
                            attrOuter.SetLineSpacing(10);

                        // Now the inner.
                        attrInner.SetFlags(attrInner.GetFlags() &
                            ~(wxTEXT_ATTR_LEFT_INDENT|wxTEXT_ATTR_RIGHT_INDENT|wxTEXT_ATTR_PARA_SPACING_AFTER|wxTEXT_ATTR_PARA_SPACING_BEFORE));

                        // The box attributes.
                        if (defAttr.HasBackgroundColour())
                            boxAttr.SetBackgroundColour(defAttr.GetBackgroundColour());

                        wxRichTextParagraphStyleDefinition* outerParaDef = helper.CreateMinimalParagraphStyle(m_fastStyleSheet.GetStyleSheet(), attrOuter, GetDefaultParagraphStyleName(), createdNewStyle1);
                        wxRichTextParagraphStyleDefinition* innerParaDef = helper.CreateMinimalParagraphStyle(m_fastStyleSheet.GetStyleSheet(), attrInner, GetDefaultParagraphStyleName(), createdNewStyle2);

                        if (attr.HasListStyleName())
                            attrInner.SetListStyleName(attr.GetListStyleName());

                        if (createdNewStyle1 || createdNewStyle2)
                            m_fastStyleSheet.Refresh();

                        // Use a text box for this paragraph only
                        wxRichTextBox* box = new wxRichTextBox;
                        if (m_richTextBuffer)
                            box->GetAttributes() = m_richTextBuffer->GetBasicStyle();
                        box->GetAttributes().Apply(boxAttr); // Will include padding from w:space

                        actualParent = box;

                        // Create paragraph object for the box.
                        wxRichTextParagraph* boxParagraph = new wxRichTextParagraph(parent);
                        boxParagraph->GetAttributes().SetParagraphStyleName(outerParaDef->GetName());
                        
                        parent->AppendChild(boxParagraph);

                        boxParagraph->AppendChild(box);

                        attr.SetParagraphStyleName(innerParaDef->GetName());
                    }
                }
#endif

                // Create paragraph object
                wxRichTextParagraph* paragraph =
                        new wxRichTextParagraph(actualParent);

                // Set attributes for this object, using wxMakeTextAttrEx to minimize
                // excess font creation which can exhaust resources in Windows
                paragraph->SetAttributes(wxMakeTextAttrEx(attr, m_fontTable));

                // Append paragraph object to the parent one
                actualParent->AppendChild(paragraph);

                if (!currentListStyleName.IsEmpty())
                {
                    paragraph->GetAttributes().SetListStyleName(currentListStyleName);
                    paragraph->GetAttributes().SetOutlineLevel(currentListLevel);
                    paragraph->GetAttributes().SetBulletNumber(currentListNumber);

                    if (currentListItemChildCount)
                    {
                        (*currentListItemChildCount) ++;
                        if ((*currentListItemChildCount) > 1)
                            paragraph->GetAttributes().SetBulletStyle(paragraph->GetAttributes().GetBulletStyle() | wxTEXT_ATTR_BULLET_STYLE_CONTINUATION);
                    }
                }
                else
                {
                    int outlineLevel = -1;
                    if (node->HasAttribute(wxT("text:outline-level")))
                        outlineLevel = wxAtoi(node->GetAttribute(wxT("text:outline-level"), wxEmptyString)) - 1;
                    else if (node->HasAttribute(wxT("text:default-outline-level")))
                        outlineLevel = wxAtoi(node->GetAttribute(wxT("text:default-outline-level"), wxEmptyString)) - 1;
                    if (outlineLevel >= 0)
                        paragraph->GetAttributes().SetOutlineLevel(outlineLevel);
                }

                // Process children for any text eventually contained in them with the same style
                // JACS: don't pass the paragraph style down
                wxRichTextCompositeObject* p = paragraph;

                result &= WriteODTChildren(node, & p, NULL, currentListStyleName, currentListLevel, currentListNumber);

                if (paragraph->GetChildren().GetCount() == 0)
                {
                    paragraph->AppendChild(new wxRichTextPlainText(wxEmptyString, paragraph));
                }

                // Check whether we have a horizontal rule, by virtue of the bottom border being valid.
                if (!haveBox && !defAttr.GetTextBoxAttr().GetBorder().GetLeft().IsValid() &&
                        !defAttr.GetTextBoxAttr().GetBorder().GetTop().IsValid() &&
                        !defAttr.GetTextBoxAttr().GetBorder().GetRight().IsValid() &&
                        (defAttr.GetTextBoxAttr().GetBorder().GetBottom().IsValid() && defAttr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth().GetValue() > 0))
                {
                    wxRichTextHRuleInfo info;
                    info.Copy(defAttr.GetTextBoxAttr().GetBottomBorder());
                    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
                        wxRichTextHRuleObjectTemplate::AppendHRule(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), paragraph, info);
                }

            } else
            { // If we are just checking, enough is to check all children with the given style
                result &= WriteODTChildren(node, NULL, NULL /* &attr */, currentListStyleName, currentListLevel, currentListNumber);
            }
        } else
        if (node_name == wxT("text:index-body") || node_name == wxT("text:index-title"))
        {
            // Find the last paragraph in the buffer so we can find the first one in the index
            wxRichTextObjectList::compatibility_iterator lastNode = parent->GetChildren().GetLast();

            result &= WriteODTChildren(node, & parent, NULL, currentListStyleName, currentListLevel, currentListNumber);

#ifdef wxHAVE_RICHTEXT2
            if (node_name == wxT("text:index-body") && lastNode && lastNode->GetNext())
            {
                // Make a note to set the guide type to "toc" later if appropriate
                wxRichTextParagraph* p = wxDynamicCast(lastNode->GetNext()->GetData(), wxRichTextParagraph);
                if (p)
                {
                    if (node->GetParent()->GetName() == wxT("text:table-of-content"))
                        p->GetProperties().SetProperty(wxT("GuideType"), wxT("toc"));
                }
            }
#endif
        } else
        if (node_name == wxT("text:table-of-content"))
        {
            result &= WriteODTChildren(node, & parent, NULL, currentListStyleName, currentListLevel, currentListNumber);
        } else
        if (node_name == wxT("text:bibliography") || node_name == wxT("text:table-index") || node_name == wxT("text:illustration-index") || node_name == wxT("text:user-index"))
        {
            // TODO: parse text:illustration-index-source, text:table-index-source, text:bibliography-source,
            // text:user-index-source and create appropriate sequences
            result &= WriteODTChildren(node, & parent, NULL, currentListStyleName, currentListLevel, currentListNumber);
#if 0
            wxRichTextField* field = new wxRichTextField;
            field->GetProperties().SetProperty(wxT("FieldType"), wxT("bibliography"));
            field->GetProperties().SetProperty(wxT("object-name"), wxT("bibliography"));
            parent->AppendChild(field);
#endif
        } else if (node_name == wxT("text:illustration-index-source") || node_name == wxT("text:table-index-source") || node_name == wxT("text:bibliography-source") || node_name == wxT("text:user-index-source"))
        {
            // Do nothing, yet. See above.
        } else
        if (node_name == wxT("text:list"))
        {
            wxString listStyleName;
            int listLevel = 0;
            int listNumber = 0;

            if (!style_name.IsEmpty())
            {
                // Start a new list style
                listStyleName = style_name;
                listLevel = 0;
            }
            else
            {
                listStyleName = currentListStyleName;
                listLevel = currentListLevel + 1;
            }

            wxXmlNode *listNode = node->GetChildren();
            while (listNode)
            {
                if (listNode->GetName() == wxT("text:list-item") || listNode->GetName() == wxT("text:list-header"))
                {
                    listNumber ++;

                    if (listNode->HasAttribute(wxT("text:start-value")))
                    {
                        listNumber = wxAtoi(listNode->GetAttribute(wxT("text:start-value"), wxT("1")));
                    }

                    // The paragraphs within a list item will count themselves
                    int currentListChildCount = 0;
                    result &= WriteODTChildren(listNode, & parent, NULL, listStyleName, listLevel, listNumber, & currentListChildCount);
                }

                listNode = listNode->GetNext();
            }
        } else
        //----------------------------------
        // Deal with text spans (ODF term for character style application range inside paragraph)
        // If this text span has named style, pass it to children text objects
        if (node_name == wxT("text:span"))
        {
            bool haveValidCharacterStyle = PushCharacterStyle(style_name);
            
#if 0
            // Set new character style (if set by name) additionally to current style
            if (!style_name.IsEmpty())
                attr.SetCharacterStyleName(style_name);
#endif

            // Process children for any text eventually contained in them with the same style
            result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

            if (haveValidCharacterStyle)
                PopCharacterStyle();
        } else
        //----------------------------------
        // Deal with text spans (ODF term for character style application range inside paragraph)
        // If this text span has named style, pass it to children text objects
        if (node_name == wxT("text:a"))
        {
            bool haveValidCharacterStyle = PushCharacterStyle(style_name);
            wxString ref = GetValidURL(node->GetAttribute(wxT("xlink:href"), wxEmptyString));

            // If of the form Figure!0|sequence, can be translated into a bookmark
            // #refFigure0. Not a dynamically updateable reference, but better than nothing
            // and less complicated than turning into a proper reference.
            if (ref.Find(wxT('|')) != wxNOT_FOUND)
                ref = ref.BeforeFirst(wxT('|'));
            else
            {
                // Pipe might be encoded as %7C
                int idx = ref.Find(wxT("%7C"));
                if (idx != wxNOT_FOUND)
                {
                    ref = ref.Left(idx);
                }
            }
            if (ref.Find(wxT('!')) != wxNOT_FOUND)
            {
                wxString hashChar;
                if (ref[0] == wxT('#'))
                {
                    hashChar = wxT("#");
                    ref = ref.AfterFirst(wxT('#'));
                }

                ref = hashChar + wxT("ref") + ref.BeforeFirst(wxT('!')) + ref.AfterFirst(wxT('!'));
            }

            if (!ref.IsEmpty())
                attr.SetURL(ref);

            // Process children for any text eventually contained in them with the same style
            result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

            if (haveValidCharacterStyle)
                PopCharacterStyle();
        } else
#if 0
        // Deal with bookmark
        if (node_name == wxT("text:bookmark"))
        {
            // Insert this kind of standalone bookmark with special object since it takes
            // up no space in the document.
            wxString bookmark = GetValidBookmark(node->GetAttribute(wxT("text:name"), wxEmptyString));
            bool treatAsStart = false;

            // First check if this is effectively a bookmark-start.
            wxXmlNode* bookmarkNode = node->GetNext();
            while (bookmarkNode)
            {
                if (bookmarkNode->GetName() == wxT("text:bookmark-end"))
                {
                    wxString bookmark2 = GetValidBookmark(bookmarkNode->GetAttribute(wxT("text:name"), wxEmptyString));
                    if (bookmark2 == bookmark)
                    {
                        treatAsStart = true;
                        break;
                    }
                }
                bookmarkNode = bookmarkNode->GetNext();
            }

            if (treatAsStart)
            {
                m_bookmarkStackNames.Add(bookmark);
                m_bookmarkStackUsageCounts.Add(0);

                // Process children for any text eventually contained in them with the same style
                result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
            }
            else
            {                
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
                if (GetSpecialObjectTemplates())
                    wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, bookmark);
                else
#endif
                {
                    Log(wxString::Format(_("Sorry, text:bookmark (%s) with no intervening text is not currently supported. Try marking a region of text instead."),
                        bookmark.c_str()));
                }
            }
        } else
#endif
        // Deal with bookmark
        if (node_name == wxT("text:bookmark") || node_name == wxT("text:bookmark-start") || node_name == wxT("text:reference-mark-start"))
        {
            wxString bookmark = GetValidBookmark(node->GetAttribute(wxT("text:name"), wxEmptyString));
            wxRichTextSpecialObjectTemplate* templ = NULL;
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            
            if (GetImportCrossReferences() && GetSpecialObjectTemplates())
                templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("ref"));

            bool treatAsStart = false;

            if (node_name == wxT("text:bookmark"))
            {
                // First check if this is effectively a bookmark-start.
                wxXmlNode* bookmarkNode = node->GetNext();
                while (bookmarkNode)
                {
                    if (bookmarkNode->GetName() == wxT("text:bookmark-end"))
                    {
                        wxString bookmark2 = GetValidBookmark(bookmarkNode->GetAttribute(wxT("text:name"), wxEmptyString));
                        if (bookmark2 == bookmark)
                        {
                            treatAsStart = true;
                            break;
                        }
                    }
                    bookmarkNode = bookmarkNode->GetNext();
                }
            }

#ifdef wxHAVE_RICHTEXT2
            if (GetImportCrossReferences() &&
                (node_name == wxT("text:reference-mark-start") || node_name == wxT("text:bookmark-start") || treatAsStart) &&
                templ && para)
            {
                wxRichTextObject* field = wxRichTextReferenceUtilities::CreateReferenceTag(para, bookmark, bookmark, true);
                wxRichTextReferenceRecord* refRecord = wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(m_references, bookmark);
                refRecord->m_type = wxRichTextReferenceRecord::Reference;
                refRecord->m_startObject = field;
            }
            else
#endif
            if (node_name == wxT("text:bookmark") && !treatAsStart)
            {
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
                if (GetSpecialObjectTemplates())
                    wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, bookmark);
                else
#endif
                {
                    Log(wxString::Format(_("Sorry, text:bookmark (%s) with no intervening text is not currently supported. Try marking a region of text instead."),
                        bookmark.c_str()));
                }
            }
            else
            {
                m_bookmarkStackNames.Add(bookmark);
                m_bookmarkStackUsageCounts.Add(0);
            }

            // Process children for any text eventually contained in them with the same style
            result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
        } else
        // Deal with bookmark
        if (node_name == wxT("text:bookmark-end") || node_name == wxT("text:reference-mark-end"))
        {
            wxRichTextSpecialObjectTemplate* templ = NULL;
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            wxString bookmark = GetValidBookmark(node->GetAttribute(wxT("text:name"), wxEmptyString));
            
            if (GetImportCrossReferences() && GetSpecialObjectTemplates())
                templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("ref"));

#ifdef wxHAVE_RICHTEXT2
            if (GetImportCrossReferences() && (node_name == wxT("text:reference-mark-end") || node_name == wxT("text:bookmark-end"))
                && templ && para)
            {
                wxRichTextReferenceRecord* refRecord = wxRichTextReferenceUtilities::FindReferenceRecord(m_references, bookmark);
                wxRichTextObject* field = wxRichTextReferenceUtilities::CreateReferenceTag(para, bookmark, bookmark, false);
                if (refRecord)
                    refRecord->m_endObject = field;
            }
            else
#endif
            {
                if (m_bookmarkStackNames.GetCount() > 0)
                {
                    // Pop the bookmark off the stack and if we haven't used it,
                    // insert a bookmark object.
                    int idx = m_bookmarkStackNames.GetCount()-1;
                    wxString bookmark = m_bookmarkStackNames[idx];
                    int usageCount = m_bookmarkStackUsageCounts[idx];

                    m_bookmarkStackNames.RemoveAt(idx);
                    m_bookmarkStackUsageCounts.RemoveAt(idx);

                    if (usageCount == 0)
                    {
                        if (GetSpecialObjectTemplates())
                            wxRichTextBookmarkObjectTemplate::AppendBookmark(GetSpecialObjectTemplates(), parent, bookmark);
                    }
                }
            }

            // Process children for any text eventually contained in them with the same style
            result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
        } else
        // Deal with index entry
        if (node_name == wxT("text:alphabetical-index-mark"))
        {
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            // TODO: do entities get converted with string? E.g. &amp; &quot;
            wxString entry = node->GetAttribute(wxT("text:string-value"), wxEmptyString);
            wxString key1 = node->GetAttribute(wxT("text:key1"), wxEmptyString);
            wxString key2 = node->GetAttribute(wxT("text:key2"), wxEmptyString);
#if wxRICHTEXT_USE_FOUR_LEVELS
            wxString key3 = node->GetAttribute(wxT("text:key3"), wxEmptyString);
#endif

            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(wxT("index-entry"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    specialObject.SetProperty(wxT("Entry"), entry);
                    specialObject.SetProperty(wxT("Key1"), key1);
                    specialObject.SetProperty(wxT("Key2"), key2);
#if wxRICHTEXT_USE_FOUR_LEVELS
                    specialObject.SetProperty(wxT("Key3"), key3);
#endif
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                    wxRichTextAttr charAttr;
                    if (obj && CombineCharacterStyles(charAttr))
                        obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                }
            }
#else
            Log(_("Index mark currently unsupported."));
#endif
        } else
        // Deal with index entry start
        // E.g.
        // <text:alphabetical-index-mark-start text:id="IMark153126516" text:key1="one" text:key2="two"/>

        if (node_name == wxT("text:alphabetical-index-mark-start"))
        {
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            m_inIndexEntry = true;
            m_currentIndexEntry = wxEmptyString;
            m_currentIndexKey1 = node->GetAttribute(wxT("text:key1"), wxEmptyString);
            m_currentIndexKey2 = node->GetAttribute(wxT("text:key2"), wxEmptyString);
#if wxRICHTEXT_USE_FOUR_LEVELS
            m_currentIndexKey3 = node->GetAttribute(wxT("text:key3"), wxEmptyString);
#endif
#else
            Log(_("Index mark currently unsupported."));
#endif
        } else
        // Deal with index entry end
        // E.g.
        // <text:alphabetical-index-mark-end text:id="IMark153126516"/>
        // What we could do is collect all the text from the start, e.g.
        // in a single string variable in which we collect all text from the start
        // of an index marker. When we process mark-end, we insert an object
        // as above.

        if (node_name == wxT("text:alphabetical-index-mark-end"))
        {
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(wxT("index-entry"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    specialObject.SetProperty(wxT("Entry"), m_currentIndexEntry);
                    specialObject.SetProperty(wxT("Key1"), m_currentIndexKey1);
                    specialObject.SetProperty(wxT("Key2"), m_currentIndexKey2);
#if wxRICHTEXT_USE_FOUR_LEVELS
                    specialObject.SetProperty(wxT("Key3"), m_currentIndexKey3);
#endif
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                    wxRichTextAttr charAttr;
                    if (obj && CombineCharacterStyles(charAttr))
                        obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                }
            }

            m_inIndexEntry = false;
            m_currentIndexEntry = wxEmptyString;
            m_currentIndexKey1 = wxEmptyString;
            m_currentIndexKey2 = wxEmptyString;
            m_currentIndexKey3 = wxEmptyString;
#endif
        } else
        if (node->GetName() == wxT("text:sequence-decls"))
        {
#ifdef wxHAVE_RICHTEXT2
            /*
		<text:sequence-decls>
			<text:sequence-decl text:display-outline-level="0" text:name="Table"/>
			<text:sequence-decl text:display-outline-level="0" text:name="Figure"/>
			<text:sequence-decl text:display-outline-level="0" text:name="Picture"/>
		</text:sequence-decls>
            */
            wxXmlNode* seqNode = node->GetChildren();
            while (seqNode)
            {
                if (seqNode->GetName() == wxT("text:sequence-decl"))
                {
                    wxString name(seqNode->GetAttribute(wxT("text:name"), wxEmptyString));
                    wxString outlineLevel(seqNode->GetAttribute(wxT("text:display-outline-level"), wxEmptyString));
                    wxString sepCharacter(seqNode->GetAttribute(wxT("text:separation-character"), wxEmptyString));

                    int idx = GetExtraStyles().GetSequenceDefinitions().FindDefinition(name);
                    if (idx == wxNOT_FOUND)
                    {
                        GetExtraStyles().GetSequenceDefinitions().GetDefinitions().Add(wxRichTextSequenceDefinition(name));
                        idx = (int) (GetExtraStyles().GetSequenceDefinitions().GetCount() - 1);
                    }

                    wxRichTextSequenceDefinition& def = GetExtraStyles().GetSequenceDefinitions().GetDefinitions()[idx];

                    if (!outlineLevel.IsEmpty())
                        def.m_restartAtLevel = wxAtoi(outlineLevel) - 1;

                    if (!sepCharacter.IsEmpty())
                        def.m_chapterNumberSeparator = sepCharacter;
                }
                seqNode = seqNode->GetNext();
            }
#endif
        } else
        if (node_name == wxT("text:sequence"))
        {
#ifdef wxHAVE_RICHTEXT2
            // <text:sequence text:name="Figure" text:formula="ooow:Figure+1" style:num-format="1">2</text:sequence>
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            wxASSERT(para != NULL);

            wxString name(node->GetAttribute(wxT("text:name"), wxEmptyString));
            if (GetImportCrossReferences() && para)
            {
                if (GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("sequence")))
                {
                    wxString refName(GetValidBookmark(node->GetAttribute(wxT("text:ref-name"), wxEmptyString)));
                    wxString numFormat(node->GetAttribute(wxT("style:num-format"), wxEmptyString));
                    wxString formula(node->GetAttribute(wxT("text:formula"), wxEmptyString));
                    
                    SetCaptureText(true);
                    WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

                    wxString refText = m_capturedText;
                    m_capturedText = wxEmptyString;
                    SetCaptureText(false);

                    wxRichTextSpecialObject specialObject(wxT("sequence"), GetSpecialObjectTemplates());
                    if (specialObject.IsValid() && specialObject.GetTemplate())
                    {
                        if (para != NULL)
                        {
                            specialObject.SetProperty(wxT("Field-Category"), name);
                            specialObject.SetProperty(wxT("Field-Name"), refName);
                            specialObject.SetProperty(wxT("Field-Value"), refText);
                            // Currently we can only deal with e.g. +1, 1, +0, and NAME+1 if NAME is the
                            // same category name as this.
                            if (!formula.IsEmpty())
                            {
                                // E.g. "ooow:+1"
                                formula = formula.AfterFirst(wxT(':'));

                                // Strip off name of category if it's the same as this one
                                if (formula.Length() >= name.Length() && formula.Mid(0, name.Length()) == name)
                                    formula = formula.Mid(name.Length());

                                if (!formula.IsEmpty() && (formula[0] == wxT('+') || formula[0] == wxT('-') || wxIsdigit(formula[0])))
                                    specialObject.SetProperty(wxT("Field-Formula"), formula);
                            }

                            specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                            wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                            if (obj)
                                specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                        }

                        wxRichTextReferenceRecord* refRecord = wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(m_references, refName);
                        refRecord->m_usageCount ++;

                        // Add the sequence definition if it doesn't yet exist (may have been added
                        // during sequence-decl parsing)
                        int idx = GetExtraStyles().GetSequenceDefinitions().FindDefinition(name);

                        if (idx == wxNOT_FOUND)
                        {
                            wxRichTextSequenceDefinition def(name);
                            GetExtraStyles().GetSequenceDefinitions().AddDefinition(def);
                            idx = (int) (GetExtraStyles().GetSequenceDefinitions().GetDefinitions().GetCount()-1);
                        }

                        wxRichTextSequenceDefinition& def = GetExtraStyles().GetSequenceDefinitions().GetDefinitions()[idx];
                        def.m_numberingStyle = ParseNumberFormat(numFormat);
                    }
                }
                else
                    result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
            }
            else
            {
                Log(wxString::Format(_("Sequence currently unsupported (%s)."), name.c_str()));

                result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
            }
#endif
        } else
#ifdef wxHAVE_RICHTEXT2
        if ((node_name == wxT("text:date") || node_name == wxT("text:time")) && GetImportCrossReferences() &&
            GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("date")))
        {
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            wxASSERT(para != NULL);

            SetCaptureText(true);
            WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

            wxString dateText = m_capturedText;
            m_capturedText = wxEmptyString;
            SetCaptureText(false);

            wxRichTextSpecialObject specialObject(wxT("date"), GetSpecialObjectTemplates());
            if (specialObject.IsValid() && specialObject.GetTemplate())
            {
                wxString date;
                if (node_name == wxT("text:date"))
                {
                    date = node->GetAttribute(wxT("text:date-value"), wxEmptyString);
                    specialObject.SetProperty(wxT("Field-Date format"), wxT("$year$-$month-number-zero-padded$-$day-zero-padded$"));
                }
                else
                {
                    date = node->GetAttribute(wxT("text:time-value"), wxEmptyString);
                    specialObject.SetProperty(wxT("Field-Date format"), wxT("$hour-zero-padded$:$minute-zero-padded$:$second-zero-padded$"));
                }

                wxString dateStyleName = node->GetAttribute(wxT("style:data-style-name"), wxEmptyString);
                int idx = GetExtraStyles().GetMiscStyles().FindDefinition(dateStyleName);
                if (idx != wxNOT_FOUND)
                {
                    wxString value = GetExtraStyles().GetMiscStyles().GetDefinitions()[idx].GetValue();
                    specialObject.SetProperty(wxT("Field-Date format"), value);
                }

                wxString isFixed = node->GetAttribute(wxT("text:fixed"), wxEmptyString);
                if (para != NULL)
                {
                    specialObject.SetProperty(wxT("Field-Value"), dateText);
                    specialObject.SetProperty(wxT("Field-Date"), date);
                    if (isFixed == wxT("true"))
                        specialObject.SetProperty(wxT("Field-Date mode"), wxT("Static"));
                    else
                        specialObject.SetProperty(wxT("Field-Date mode"), wxT("Dynamic"));
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                    if (obj)
                        specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                }
            }
        } else
#endif
#ifdef wxHAVE_RICHTEXT2
        if (node_name == wxT("text:variable-set") && GetImportCrossReferences() &&
            GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("variable-set")))
        {
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            wxASSERT(para != NULL);

            SetCaptureText(true);
            WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

            wxString variableText = m_capturedText;
            m_capturedText = wxEmptyString;
            SetCaptureText(false);

            wxRichTextSpecialObject specialObject(wxT("variable-set"), GetSpecialObjectTemplates());
            if (specialObject.IsValid() && specialObject.GetTemplate())
            {
                wxString variableName = node->GetAttribute(wxT("text:name"), wxEmptyString);
                if (para != NULL)
                {
                    specialObject.SetProperty(wxT("Field-Value"), variableText);
                    specialObject.SetProperty(wxT("Field-Name"), variableName);
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                    if (obj)
                        specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                }
            }
        } else
#endif
#ifdef wxHAVE_RICHTEXT2
        if (node_name == wxT("text:variable-get") && GetImportCrossReferences() &&
            GetSpecialObjectTemplates() && GetSpecialObjectTemplates()->FindObjectTemplate(wxT("variable-get")))
        {
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            wxASSERT(para != NULL);

            SetCaptureText(true);
            WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

            wxString variableText = m_capturedText;
            m_capturedText = wxEmptyString;
            SetCaptureText(false);

            wxRichTextSpecialObject specialObject(wxT("variable-get"), GetSpecialObjectTemplates());
            if (specialObject.IsValid() && specialObject.GetTemplate())
            {
                wxString variableName = node->GetAttribute(wxT("text:name"), wxEmptyString);
                if (para != NULL)
                {
                    specialObject.SetProperty(wxT("Field-Value"), variableText);
                    specialObject.SetProperty(wxT("Field-Name"), variableName);
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                    if (obj)
                        specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());
                }
            }
        } else
#endif
#ifdef wxHAVE_RICHTEXT2
        if (node_name == wxT("text:bookmark-ref") || node_name == wxT("text:reference-ref") || node_name == wxT("text:sequence-ref"))
        {
            // Note: refFormat is empty if the As Page Style field type is used, i.e. inheriting reference format from page style.
            // Could assume "text".
            // Possible values for text:reference-format:
            // text, page, direction, chapter, number, number-no-superior, number-all-superior, ...
            // See https://tools.oasis-open.org/issues/browse/OFFICE-2917
            wxString refFormat(node->GetAttribute(wxT("text:reference-format"), wxEmptyString));
            wxString refName(GetValidBookmark(node->GetAttribute(wxT("text:ref-name"), wxEmptyString)));
#if 0
            if (refFormat == wxT("page"))
            {
                SetCaptureText(true);
                WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
                
                wxString refText = m_capturedText;
                m_capturedText = wxEmptyString;
                SetCaptureText(false);

                if (GetSpecialObjectTemplates())
                {
                    wxRichTextSpecialObject specialObject(wxT("page-ref"), GetSpecialObjectTemplates());
                    if (specialObject.IsValid() && specialObject.GetTemplate())
                    {
                        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                        wxASSERT(para != NULL);

                        if (para != NULL)
                        {
                            wxRichTextReferenceRecord* refRecord = wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(m_references, bookmark);
                            refRecord->m_usageCount ++;

                            specialObject.SetProperty(wxT("Field-Link"), (wxString(wxT("#")) + refName));
                            specialObject.SetProperty(wxT("Field-Page link text"), refText);
                            specialObject.SetProperty(wxT("Field-Hyperlink text"), wxT("here"));
                            specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                            wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                            
                            wxRichTextAttr charAttr;
                            if (obj && CombineCharacterStyles(charAttr))
                                obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                        }
                    }
                }
            }
            else
#endif

            if (GetImportCrossReferences() && GetSpecialObjectTemplates() &&
                GetSpecialObjectTemplates()->FindObjectTemplate(wxT("cross-ref")))
            {
                // See http://ask.libreoffice.org/en/question/11182/how-can-i-make-a-cross-reference-to-a-text-box-using-the-name-of-the-text-box/?answer=17814#post-id-17814
                SetCaptureText(true);
                WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

                wxString refText = m_capturedText;
                m_capturedText = wxEmptyString;
                SetCaptureText(false);

                wxRichTextSpecialObject specialObject(wxT("cross-ref"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        wxString format(wxT("Text"));
                        if (refFormat == wxT("text"))
                            format = wxT("Text");
                        else if (refFormat == wxT("chapter"))
                            format = wxT("Chapter");
                        else if (refFormat == wxT("page"))
                            format = wxT("Page");
                        else if (refFormat == wxT("number"))
                            format = wxT("Number");
                        else if (refFormat == wxT("number-no-superior"))
                            format = wxT("Number no context");
                        else if (refFormat == wxT("number-all-superior"))
                            format = wxT("Number with context");
                        else if (refFormat == wxT(""))
                            format = wxT("As page style");
                        else if (refFormat == wxT("direction"))
                            format = wxT("Above/below");
                        // sequence-ref: turn value into Number
                        else if (refFormat == wxT("value"))
                            format = wxT("Number");
                        else if (refFormat == wxT("category-and-value"))
                            format = wxT("Category and number");
                        else if (refFormat == wxT("caption"))
                            format = wxT("Caption text");

                        // We should be setting the type definitively when we post-process, since we
                        // may be replacing ref with bookmark.
                        if (node_name == wxT("text:sequence-ref"))
                            specialObject.SetProperty(wxT("Field-Type"), wxT("Sequence"));
                        else if (node_name == wxT("text:reference-ref"))
                            specialObject.SetProperty(wxT("Field-Type"), wxT("Reference"));
                        else
                            specialObject.SetProperty(wxT("Field-Type"), wxT("Bookmark"));

                        specialObject.SetProperty(wxT("Field-Link"), (wxString(wxT("#")) + refName));
                        specialObject.SetProperty(wxT("Field-Value"), refText);
                        specialObject.SetProperty(wxT("Field-Format"), format);
                        specialObject.SetProperty(wxT("Field-Hyperlink"), true); // The default; configurable?
                        if (format == wxT("Page"))
                            specialObject.SetProperty(wxT("Field-Page number"), refText);
                        else
                            specialObject.SetProperty(wxT("Field-Page number"), wxEmptyString);

                        //specialObject.SetProperty(wxT("FieldObjectNameOverride"), refText);
                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);
                        if (obj)
                            specialObject.GetTemplate()->UpdateFieldValues(specialObject.GetTemplate()->GetName(), obj->GetProperties());

                        wxRichTextReferenceRecord* refRecord = wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(m_references, refName);
                        refRecord->m_usageCount ++;

                        wxRichTextAttr charAttr;
                        if (obj && CombineCharacterStyles(charAttr))
                            obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                    }
                }
            }
            else if (refFormat == wxT("text")) // fallback if not processing cross-references properly
            {
                // Just the same as a normal hyperlink, unless of course we want it to update dynamically.
                // In which case, consider making page-ref into bookmark-ref and generalising (DONE above using cross-ref)
                // But for now, at least make it a link.
                bool haveValidCharacterStyle = PushCharacterStyle(style_name);
                if (!refName.IsEmpty())
                    attr.SetURL(wxString(wxT("#")) + refName);

                // Process children for any text eventually contained in them with the same style
                result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);

                if (haveValidCharacterStyle)
                    PopCharacterStyle();
            }
            else
            {
                result &= WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
            }
        } else
        if (node_name == wxT("text:bibliography-mark"))
        {
            SetCaptureText(true);
            WriteODTChildren(node, & parent, &attr, currentListStyleName, currentListLevel, currentListNumber);
            wxString refText = m_capturedText;
            m_capturedText = wxEmptyString;
            SetCaptureText(false);

            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(wxT("bib-ref"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.SetProperty(wxT("Field-Custom citation"), refText);

                        wxArrayString rtcNames, odtNames;
                        wxRichTextBibRef::GetODTMapping(rtcNames, odtNames);

                        wxXmlProperty* prop = node->GetAttributes();
                        while (prop)
                        {
                            wxString name = prop->GetName();
                            name.Replace(wxT("text:"), wxEmptyString);
                            wxString value = prop->GetValue();
                            int idx = odtNames.Index(name);
                            if (idx == wxNOT_FOUND)
                                Log(wxString::Format(wxT("Unknown bibliography reference attribute %s"), name.c_str()));
                            else
                            {
                                wxString rtcName = rtcNames[idx];
                                specialObject.SetProperty(wxString(wxT("Field-")) + rtcName, value);
                            }
                            prop = prop->GetNext();
                        }

                        wxArrayString rtcTypeNames, odtTypeNames;
                        wxRichTextBibRef::GetODTTypeMapping(rtcTypeNames, odtTypeNames);

                        wxString bibType = specialObject.GetProperty(wxT("Field-Type"));
                        int idx2 = odtTypeNames.Index(bibType.Lower());
                        if (idx2 != wxNOT_FOUND)
                            specialObject.SetProperty(wxT("Field-Type"), rtcTypeNames[idx2]);

                        specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);

                        wxRichTextAttr charAttr;
                        if (obj && CombineCharacterStyles(charAttr))
                            obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                    }
                }
            }

        }
        else
#endif
        if (node_name == wxT("office:annotation"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString name(node->GetAttribute(wxT("office:name"), wxEmptyString));

            wxRichTextNoteInfo info;
            info.m_author = GetChildText(wxT("dc:creator"), node);
            info.m_date = GetChildText(wxT("dc:date"), node);
            info.m_initials = GetChildText(wxT("meta:creator-initials"), node);
            if (!info.m_author.IsEmpty() && info.m_initials.IsEmpty())
            {
                wxString initials = DataUtilities::GetInitialsForName(info.m_author);
                if (initials.Length() > 1)
                    info.m_initials = initials;
            }

            wxRichTextBuffer localBuffer;
            wxRichTextCompositeObject* p = & localBuffer;

            /* result &= */ WriteODTChildren(node, & p);
            localBuffer.UpdateRanges();
            info.m_text = localBuffer.GetText();

            wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("comment"));
            if (templ && parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
            {
                {
                    wxRichTextField* field = new wxRichTextField;
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("object-name"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));
                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("Tag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("TagId"), name);
                    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("!"));
                    info.TransferTo(field->GetProperties());
                    parent->AppendChild(field);
                }

                {
                    wxRichTextField* field = new wxRichTextField;
                    field->GetProperties().SetProperty(wxT("FieldType"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("object-name"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
                    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("Tag"), wxT("comment"));
                    field->GetProperties().SetProperty(wxT("TagId"), name);
                    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("!"));
                    parent->AppendChild(field);
                }
            }
#endif
        } else
        if (node_name == wxT("office:annotation-end"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString name(node->GetAttribute(wxT("office:name"), wxEmptyString));
            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("comment"));
                if (templ && parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                {
                    // If we've already added an end comment field, delete it.
                    wxRichTextIterator it(parent->GetBuffer(), wxRichTextIterator::RECURSE);
                    it.FirstObject();
                    while (it.HasObject())
                    {
                        wxRichTextField* field = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
                        if (field && field->GetProperties().GetPropertyString(wxT("FieldType")) == wxT("comment") &&
                            field->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes") &&
                            field->GetProperties().GetPropertyString(wxT("TagId")) == name)
                        {
                            it.DeleteCurrentObject();
                            break;
                        }
                        it.NextObject();
                    }

                    {
                        wxRichTextField* field = new wxRichTextField;
                        field->GetProperties().SetProperty(wxT("FieldType"), wxT("comment"));
                        field->GetProperties().SetProperty(wxT("object-name"), wxT("comment"));
                        field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
                        field->GetProperties().SetProperty(wxT("ActualTag"), wxT("comment"));
                        field->GetProperties().SetProperty(wxT("Tag"), wxT("comment"));
                        field->GetProperties().SetProperty(wxT("TagId"), name);
                        field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("!"));
                        parent->AppendChild(field);
                    }
                }
            }
#endif
        } else
        //----------------------------------
        // Deal with plain text portions
        if (node->GetType() == wxXML_TEXT_NODE ||
            node_name == wxT("text:line-break") ||
            node_name == wxT("text:s") ||
            node_name == wxT("text:tab"))
        {
            if (parent && parent->IsKindOf(CLASSINFO(wxRichTextParagraph)))
            {
                const wxString richTextLineBreak = wxRichTextLineBreakChar; // 29 (0x1d)
                wxString content;
                if (node->GetType() == wxXML_TEXT_NODE)
                    content = node->GetContent();
                else if (node_name == wxT("text:line-break"))
                    content = richTextLineBreak;
                else if (node_name == wxT("text:tab"))
                    content = wxT("\t");
                else if (node_name == wxT("text:s"))
                {
                    content = wxT(" ");
                    wxString spaceCount = node->GetAttribute(wxT("text:c"), wxEmptyString);
                    
                    // Add further spaces in addition to the one we just added, because one is always implied anyway.
                    if (!spaceCount.IsEmpty())
                        content.Pad(wxAtoi(spaceCount));
                }
                
                const wxString odtLineBreak = (wxChar) 8232;
                content.Replace(odtLineBreak, wxEmptyString);

                if (!m_tabToSpaces.IsEmpty())
                    content.Replace(wxT("\t"), m_tabToSpaces);
                
                //wxLogDebug(content);
                
                if (m_inIndexEntry)
                    m_currentIndexEntry += content;

                if (GetCaptureText())
                {
                    m_capturedText += content;
                }
                else
                {
                    // TODO: convert any special characters to their object equivalent,
                    // e.g. such as 8203 to a wbr element.
                    // We can do this by first making an array of text fragments
                    // e.g. hello, 8203, there. Then loop through these.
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
                        wxTextAttrEx attr2;

                        // Use the current character style stack to get the attributes
                        // and apply them to the text fragment
                        if (CombineCharacterStyles(attr))
                        {
                            // and set as this text attributes.
                            // Set attributes for this object, using wxMakeTextAttrEx to minimize
                            // excess font creation which can exhaust resources in Windows
                            attr2 = wxMakeTextAttrEx(attr, m_fontTable);
                        }
                        else
                        {
                            // text->SetAttributes(attr);
                            if (attr.HasURL())
                                attr2.SetURL(attr.GetURL());
                        }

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

                                    field->SetAttributes(attr2);

                                    if (parent)
                                        parent->AppendChild(field);
                                    else
                                        delete field;

                                    processed = true;
                                }
                            }
                        }
#endif

                        if (!processed)
                        {
                            // First we create the corresponding text object
                            wxRichTextPlainText *text =
                                new wxRichTextPlainText(content2, parent);

                            text->SetAttributes(attr2);

                            if (m_bookmarkStackNames.GetCount() > 0)
                            {
                                // If we already have a URL, we can't support URL + bookmark together, so delay
                                // application of bookmark until the bookmark-end tag.

#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
                                if (attr.HasURL())
                                {
                                    // Do nothing: we'll insert a bookmark later
                                }
                                else
#endif
                                {
                                    int idx = m_bookmarkStackNames.GetCount()-1;

                                    // Only ever store one bookmark with the same name
                                    if (m_bookmarkStackUsageCounts[idx] == 0)
                                    {
                                        wxString bookmark = m_bookmarkStackNames[idx];
                                        text->GetAttributes().SetURL(wxT("bookmark:") + bookmark);
                                        m_bookmarkStackUsageCounts[idx] ++;
                                    }
                                }
                            }

                            // Now we can append text object into the parent one (if not just a test)
                            if (parent)
                                parent->AppendChild(text);
                            else
                            {
                                delete text; // We must delete text if not passed to parent

                                // JACS: is the following code redundant? It's unlikely that we could
                                // get here since we now don't pass the attributes down to children.

                                // As we are checking for full parsing we have to check paragraph styles too
                                // (we do not need this when populating, as it was checked already)
                                if (attr.HasParagraphStyleName())
                                {
                                    if (m_richTextBuffer->GetStyleSheet())
                                    {
                                        if (!(m_fastStyleSheet.FindParagraphStyle(
                                            attr.GetParagraphStyleName())))
                                        {
                                            // If we can not find used style, we must declare failure
                                            wxString styleName(attr.GetParagraphStyleName());
                                            Log(wxString::Format(_("Could not find paragraph style \"%s\"."), styleName.c_str()));
                                            // result = false;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else
        //----------------------------------
        // Deal with groups of drawing shapes which may contain frames and text boxes
        if (node_name == wxT("draw:g"))
        {
            wxRichTextParagraph* parent_paragraph = wxDynamicCast(parent, wxRichTextParagraph);
            if (parent_paragraph)
                result &= WriteODTChildren(node, parentPtr, & attr, currentListStyleName, currentListLevel);
        } else
        //----------------------------------
        // Deal with images and text boxes
        if (node_name == wxT("draw:frame") || node_name == wxT("draw:custom-shape"))
        {
            wxRichTextParagraph* parent_paragraph = wxDynamicCast(parent, wxRichTextParagraph);

            if (!parent_paragraph && parent->IsKindOf(CLASSINFO(wxRichTextBuffer)))
            {
                parent_paragraph = new wxRichTextParagraph;
                parent_paragraph->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                parent->AppendChild(parent_paragraph);
            }

            wxODTGraphicsStyle odt_style;
            wxString graphics_style(GetReadableStyleName(RemoveUnwantedCharacters(node->GetAttribute(wxT("draw:style-name"), wxEmptyString))));
            if (!graphics_style.IsEmpty())
            {
                // Set graphics styles recursively and remember, if all of them found
                /* result &= */ odt_style.ApplyODTGraphicsStyleMergedWithBase(
                        graphics_style, m_graphicsStyleHash);
            }

            wxString graphicName(node->GetAttribute(wxT("draw:name"), wxEmptyString));
            wxString originalGraphicName(graphicName); // For easier debugging
            wxString anchor_type = node->GetAttribute(wxT("text:anchor-type"), wxEmptyString);

            wxRichTextAttr frameAttr;

            wxString widthStr = node->GetAttribute(wxT("svg:width"), wxEmptyString);
            wxString heightStr = node->GetAttribute(wxT("svg:height"), wxEmptyString);
            wxString title(GetChildText(wxT("svg:title"), node));
            wxString altText(GetChildText(wxT("svg:desc"), node));
            if (altText.IsEmpty())
            {
                altText = title;
                title = wxEmptyString;
            }

            // style:rel-height, style:rel-width
            wxString relWidthStr = node->GetAttribute(wxT("style:rel-width"), wxEmptyString);
            wxString relHeightStr = node->GetAttribute(wxT("style:rel-height"), wxEmptyString);

            // If we specify a height relative to the page, in the style (not frame) we get:
            // loext:rel-height-rel="page"
            // I don't think we can easily parse this and differentiate between relative to display size and
            // paragraph, so only take relative width into account.

            int width = -1;
            int height = -1;

#ifdef wxHAVE_RICHTEXT2
            frameAttr.GetTextBoxAttr() = odt_style.m_attr.GetTextBoxAttr();
            if (odt_style.m_attr.HasBackgroundColour())
                frameAttr.SetBackgroundColour(odt_style.m_attr.GetBackgroundColour());

            // Use a relative size if at all possible, and ignore the absolute size.
            if (!relWidthStr.IsEmpty() && relWidthStr.Find(wxT("%")) != wxNOT_FOUND)
            {
                frameAttr.GetTextBoxAttr().GetWidth() = ParseRichTextDimension(relWidthStr, true);
            }
            else
            {
                // Don't actually scale the image; just give it suitable dimensions.
                if (!widthStr.IsEmpty())
                    frameAttr.GetTextBoxAttr().GetWidth() = ParseRichTextDimension(widthStr, true);
                if (!heightStr.IsEmpty())
                    frameAttr.GetTextBoxAttr().GetHeight() = ParseRichTextDimension(heightStr, true);
            }
            if (anchor_type == wxT("as-char") &&
                    (frameAttr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT ||
                        frameAttr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT))
            {
                frameAttr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_NONE);
            }
#endif

            if (!GetRespectSpecifiedImageSize())
            {
                frameAttr.GetTextBoxAttr().GetWidth().Reset();
                frameAttr.GetTextBoxAttr().GetHeight().Reset();
            }

#ifndef wxHAVE_RICHTEXT2
            if (!widthStr.IsEmpty() && !heightStr.IsEmpty() && GetRespectSpecifiedImageSize())
            {
                width = m_scaler->ODTWidthCmToPixels(GetODTCm(widthStr));
                height = m_scaler->ODTHeightCmToPixels(GetODTCm(heightStr));

                if (width == 0)
                    width = -1;
                if (height == 0)
                    height = -1;
            }
#endif
            wxRichTextImageBlock imageBlock;
            wxString svgContent;
            wxString mathMLContent;
            int imageCount = 0;
            bool adjustedSize = false;

            if (parent_paragraph)
            {
                bool breakParagraphHere = false;
                wxString originalParagraphStyleName = parent_paragraph->GetAttributes().GetParagraphStyleName();

                // Node containing image inside the frame
                wxXmlNode* image_node = node->GetChildren();

                while (image_node)
                {
                    if (image_node->GetName() == wxT("draw:image"))
                    {
#ifdef wxHAVE_RICHTEXT2
                        if (!adjustedSize)
                        {
                            // Take padding from total size to get image size
                            AdjustSize(frameAttr, true);
                            adjustedSize = true;
                        }
#endif

                        if (GetImportImages())
                        {
                            wxString svgFilename;
                            bool loadedImage = false;

                            wxString imageName = image_node->GetAttribute(wxT("xlink:href"), wxEmptyString);

                            // Store file name/graphic name for telling which images are duplicates
                            if (!graphicName.IsEmpty())
                            {
                                wxODTStringToStringHashMap::const_iterator it = m_imageFileNameToGraphicNameMapping.find(imageName);
                                if (it != m_imageFileNameToGraphicNameMapping.end())
                                    graphicName = it->second;
                                else
                                    m_imageFileNameToGraphicNameMapping[imageName] = graphicName;
                            }

                            bool isAbsoluteFilename = (wxNOT_FOUND != imageName.Find(wxT("file://")));

                            if (isAbsoluteFilename)
                            {
                                wxFileName f = wxFileSystem::URLToFileName(imageName);
                                wxString originalFilename = f.GetFullPath();
                                wxString filename = originalFilename;

                                if (!wxFileExists(filename) && !GetSourceFilename().IsEmpty())
                                    filename = wxPathOnly(GetSourceFilename()) + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
                            
                                if (wxFileExists(filename))
                                {
                                    if (!Notify(wxString::Format(_("Processing image %s"), filename.c_str())))
                                        return false;

                                    loadedImage = LoadImageFromFile(graphicName, filename, imageBlock, svgFilename, -1, -1, true /* load directly */);
                                }
                                else
                                    Log(wxString::Format(_("Sorry, could not find linked image file %s."), originalFilename.c_str()));
                            }
                            else
                            {
                                int idx = m_imageNames.Index(imageName);
                                if (idx != -1)
                                {
                                    if (!Notify(wxString::Format(_("Processing image %s"), imageName.c_str())))
                                        return false;

                                    loadedImage = LoadImageFromFile(graphicName, imageName, imageBlock, svgFilename, width, height);
                                }
                            }

                            if (loadedImage)
                            {
#ifdef wxHAVE_RICHTEXT2
                                if (!svgFilename.IsEmpty() && wxFileExists(svgFilename) && GetImportVectorImagesAsDrawings())
                                {
                                    //wxRichTextDrawingObjectTemplate* drawingTempl = wxDynamicCast(GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")), wxRichTextDrawingObjectTemplate);
                                    wxRichTextSpecialObjectTemplate* drawingTempl = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object"));
                                    if (drawingTempl)
                                    {
                                        svgContent = FileUtilities::LoadTextFileIntoString(svgFilename);
                                    }
                                }
#endif
                                imageCount ++;
                            }
                        }
                    }
                    else if (image_node->GetName() == wxT("draw:object"))
                    {
#ifdef wxHAVE_RICHTEXT2
                        if (!adjustedSize)
                        {
                            // Take padding from total size to get image size
                            AdjustSize(frameAttr, true);
                            adjustedSize = true;
                        }

                        // See if we can find a MathML object
                        wxString path = image_node->GetAttribute(wxT("xlink:href"), wxEmptyString);
                        if (path.Find(wxT("./")) != wxNOT_FOUND)
                            path = path.Mid(2);
                        if (path.Last() == wxT('/'))
                            path = path.Mid(0, path.Length()-1);
                        int idx = m_imageNames.Index(path);
                        if (idx != wxNOT_FOUND)
                        {
                            wxString xmlPath = m_imageFilenames[idx];
                            if (wxFileExists(xmlPath))
                            {
                                wxXmlDocument doc;
                                if (doc.Load(xmlPath) && doc.GetRoot()->GetName().Find(wxT("math")) != wxNOT_FOUND)
                                {
                                    mathMLContent = FileUtilities::LoadTextFileIntoString(xmlPath);
                                    imageCount ++;
                                }
                            }
                        }
#endif
                    }
                    else if (image_node->GetName() == wxT("draw:text-box"))
                    {
#ifdef wxHAVE_RICHTEXT2
                        if (image_node->HasAttribute(wxT("fo:min-height")))
                        {
                            wxTextAttrDimension minHeight(ParseRichTextDimension(image_node->GetAttribute(wxT("fo:min-height"), wxEmptyString), true));
                            if (minHeight.IsValid())
                                frameAttr.GetTextBoxAttr().GetMinSize().GetHeight() = minHeight;
                        }
                        if (image_node->HasAttribute(wxT("fo:min-width")))
                        {
                            wxTextAttrDimension minWidth(ParseRichTextDimension(image_node->GetAttribute(wxT("fo:min-width"), wxEmptyString), true));
                            if (minWidth.IsValid())
                                frameAttr.GetTextBoxAttr().GetMinSize().GetWidth() = minWidth;
                        }

                        // Add margins to total size to get text box size
                        if (!adjustedSize)
                        {
                            AdjustSize(frameAttr, false);
                            adjustedSize = true;
                        }

                        wxRichTextBox* textBox = new wxRichTextBox;
                        if (m_richTextBuffer)
                            textBox->GetAttributes() = m_richTextBuffer->GetBasicStyle();
                        textBox->GetAttributes().Apply(frameAttr);
                        if (!graphicName.IsEmpty())
                            textBox->GetProperties().SetProperty(wxT("Name"), graphicName);

                        if (!title.IsEmpty())
                            textBox->GetProperties().SetProperty(wxT("Title"), title);
                        
                        // Currently no place to edit this in Jutoh representation. But set it just in case.
                        if (!altText.IsEmpty())
                            textBox->GetProperties().SetProperty(wxT("Description"), altText);

                        if (anchor_type == wxT("paragraph"))
                        {
                            if (frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_LEFT &&
                                frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_RIGHT)
                            {
                                if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE)
                                {
                                    ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_CENTRE);
                                    breakParagraphHere = true;
                                }
                                else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT)
                                {
                                    ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_LEFT);
                                    breakParagraphHere = true;
                                }
                                else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT)
                                {
                                    ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_RIGHT);
                                    breakParagraphHere = true;
                                }
                            }
                        }

                        if (parent_paragraph)
                            parent_paragraph->AppendChild(textBox);
                        
                        wxRichTextCompositeObject* p = textBox;
                        result &= WriteODTChildren(image_node, & p, & attr, currentListStyleName, currentListLevel);

#else
                        if (parent_paragraph && parent_paragraph->GetParent())
                        {
                            wxRichTextCompositeObject* p = wxDynamicCast(parent_paragraph->GetParent(), wxRichTextCompositeObject);
                            result &= WriteODTChildren(image_node, & p, & attr, currentListStyleName, currentListLevel);
                        }
#endif
                    }
                    else if (image_node->GetName() == wxT("text")) // can be whitespace
                    {
                    }
                    else if (image_node->GetName() == wxT("svg:desc"))
                    {
                        // done above
                    }
                    else if (image_node->GetName() == wxT("svg:title"))
                    {
                        // done above
                    }
                    else if (image_node->GetName() == wxT("text:p"))
                    {
                        // done below
                    }
                    else if (image_node->GetName() == wxT("draw:enhanced-geometry"))
                    {
                    }
                    else
                    {
                        wxString imageNodeName = image_node->GetName();
                        Log(wxString::Format(_("Ignored frame element: %s."), imageNodeName.c_str()));
                    }
                    image_node = image_node->GetNext();
                }

#ifdef wxHAVE_RICHTEXT2
                // A text box may be couched as a draw:custom-shape with paragraph children
                if (node_name == wxT("draw:custom-shape") && wxXmlFindNode(node, wxT("text:p")))
                {
                    if (node->HasAttribute(wxT("fo:min-height")))
                    {
                        wxTextAttrDimension minHeight(ParseRichTextDimension(node->GetAttribute(wxT("fo:min-height"), wxEmptyString), true));
                        if (minHeight.IsValid())
                            frameAttr.GetTextBoxAttr().GetMinSize().GetHeight() = minHeight;
                    }
                    if (node->HasAttribute(wxT("fo:min-width")))
                    {
                        wxTextAttrDimension minWidth(ParseRichTextDimension(node->GetAttribute(wxT("fo:min-width"), wxEmptyString), true));
                        if (minWidth.IsValid())
                            frameAttr.GetTextBoxAttr().GetMinSize().GetWidth() = minWidth;
                    }

                    // Add margins to total size to get text box size
                    if (!adjustedSize)
                    {
                        AdjustSize(frameAttr, false);
                        adjustedSize = true;
                    }

                    wxRichTextBox* textBox = new wxRichTextBox;
                    if (m_richTextBuffer)
                        textBox->GetAttributes() = m_richTextBuffer->GetBasicStyle();
                    textBox->GetAttributes().Apply(frameAttr);
                    if (!graphicName.IsEmpty())
                        textBox->GetProperties().SetProperty(wxT("Name"), graphicName);

                    if (!title.IsEmpty())
                        textBox->GetProperties().SetProperty(wxT("Title"), title);
                        
                    // Currently this won't be editable in Jutoh, but add this for future reference.
                    if (!altText.IsEmpty())
                        textBox->GetProperties().SetProperty(wxT("Description"), altText);

                    if (anchor_type == wxT("paragraph"))
                    {
                        if (frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_LEFT &&
                            frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_RIGHT)
                        {
                            if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE)
                            {
                                ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_CENTRE);
                                breakParagraphHere = true;
                            }
                            else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT)
                            {
                                ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_LEFT);
                                breakParagraphHere = true;
                            }
                            else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT)
                            {
                                ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_RIGHT);
                                breakParagraphHere = true;
                            }
                        }
                    }

                    if (parent_paragraph)
                        parent_paragraph->AppendChild(textBox);
                        
                    wxRichTextCompositeObject* p = textBox;
                    result &= WriteODTChildren(node, & p, & attr, currentListStyleName, currentListLevel);
                }
#endif

                if (imageCount > 0)
                {
                    bool processed = false;
#ifdef wxHAVE_RICHTEXT2
                    if ((!svgContent.IsEmpty() || !mathMLContent.IsEmpty()) && GetImportVectorImagesAsDrawings())
                    {
                        //wxRichTextDrawingObjectTemplate* drawingTempl = wxDynamicCast(GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")), wxRichTextDrawingObjectTemplate);
                        wxRichTextSpecialObjectTemplate* drawingTempl = GetSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object"));

                        if (drawingTempl)
                        {
                            wxRichTextImageField* field = new wxRichTextImageField;

                            wxRichTextDrawingInfo imageInfo;
                            if (imageBlock.IsOk())
                                imageInfo.m_imageBlock = imageBlock;
                            imageInfo.m_attr = frameAttr;
                            imageInfo.m_svgContent = svgContent;
                            imageInfo.m_mathMLContent = mathMLContent;
                            imageInfo.m_showImage = imageInfo.m_imageBlock.IsOk();
                            imageInfo.m_title = title;
                            imageInfo.m_altText = altText;
                            imageInfo.m_name = GetRootImageName(graphicName);
                            if (!mathMLContent.IsEmpty())
                                imageInfo.m_tag = wxT("mathml");
                            else
                                imageInfo.m_tag = wxT("drawing");

                            field->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                            field->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));

                            imageInfo.CopyTo(field);

                            field->UpdateAttributesForKindOfContent();

                            wxASSERT( wxDynamicCast(parent_paragraph, wxRichTextParagraph) != NULL );

                            parent_paragraph->AppendChild(field);

                            if (anchor_type == wxT("paragraph"))
                            {
                                if (frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_LEFT &&
                                    frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_RIGHT)
                                {
                                    if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_CENTRE);
                                        breakParagraphHere = true;
                                    }
                                    else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_LEFT);
                                        breakParagraphHere = true;
                                    }
                                    else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_RIGHT);
                                        breakParagraphHere = true;
                                    }
                                }
                            }

                            processed = true;
                        }
                    }
#endif

                    if (!processed)
                    {
                        wxRichTextImage* rti = new wxRichTextImage(imageBlock, parent);
                        rti->GetAttributes() = frameAttr;
#ifdef wxHAVE_RICHTEXT2
                        if (!graphicName.IsEmpty())
                            rti->GetProperties().SetProperty(wxT("Name"), GetRootImageName(graphicName));
#endif

                        if (rti)
                        {
                            if (anchor_type == wxT("paragraph"))
                            {
                                if (frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_LEFT &&
                                    frameAttr.GetTextBoxAttr().GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_RIGHT)
                                {
                                    if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_CENTRE);
                                        breakParagraphHere = true;
                                    }
                                    else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_LEFT);
                                        breakParagraphHere = true;
                                    }
                                    else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT)
                                    {
                                        ApplyAlignmentToParentParagraph(parent_paragraph, wxTEXT_ALIGNMENT_RIGHT);
                                        breakParagraphHere = true;
                                    }
                                }
#if 0
                                wxTextAttrEx attr = parent_paragraph->GetAttributes();
                                if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT ||
                                    odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_LEFT)
                                    attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
                                else if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE)
                                    attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                                if (odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT ||
                                    odt_style.GetHorizontalPosition() == wxODTGraphicsStyle::wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_RIGHT)
                                    attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);

                                parent_paragraph->SetAttributes(attr);
#endif
                            }
                            parent_paragraph->AppendChild(rti);

#ifdef wxHAVE_RICHTEXT2
                            rti->GetProperties().SetProperty(wxT("Name"), GetRootImageName(graphicName));
                            rti->GetProperties().SetProperty(wxT("Title"), title);
                            rti->GetProperties().SetProperty(wxT("Alt"), altText);
#else
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
                            wxRichTextImageInfo imageInfo;
                            imageInfo.SetName(GetRootImageName(graphicName));
                            imageInfo.SetAltText(altText);

                            wxRichTextSpecialObject obj(wxT("image-properties"), GetSpecialObjectTemplates());
                            imageInfo.CopyTo(obj);

                            obj.Apply(rti);
#endif
#endif
                        }
                    }
                }

                // If the image is on its own in LibreOffice, on account of being aligned but not floating,
                // then break here to avoid text appearing next to the text box.
                if (breakParagraphHere && parent_paragraph->GetParent())
                {
                    wxRichTextParagraph* newPara = new wxRichTextParagraph;
                    newPara->GetAttributes() = parent_paragraph->GetAttributes();
                    newPara->GetAttributes().SetParagraphStyleName(originalParagraphStyleName);

                    // Start a new paragraph for any further text after this box.
                    wxRichTextCompositeObject* pc = wxDynamicCast(parent_paragraph->GetParent(), wxRichTextCompositeObject);
                    pc->AppendChild(newPara);
                    parent = newPara;
                    parent_paragraph = newPara;
                    (* parentPtr) = newPara;
                }
            }
        }
        else if (node_name == wxT("text:note"))
        {
            wxString id = node->GetAttribute(wxT("text:id"), wxEmptyString);
            wxString footnoteClass = node->GetAttribute(wxT("text:note-class"), wxEmptyString);

            wxRichTextParagraph* parent_paragraph = wxDynamicCast(parent, wxRichTextParagraph);
            if (parent_paragraph && parent_paragraph->GetParent())
            {
                wxRichTextCompositeObject* p = wxDynamicCast(parent_paragraph->GetParent(), wxRichTextCompositeObject);

                wxXmlNode* noteBody = wxXmlFindNode(node, wxT("text:note-body"));
                if (noteBody)
                {
#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
                    if (GetSpecialObjectTemplates())
                    {
                        wxRichTextSpecialObject footnoteObj(wxT("footnote"), GetSpecialObjectTemplates());
                        if (footnoteObj.IsValid())
                        {
                            wxRichTextFootnote footnote;

                            // Don't use parent attribute for this, since then a style meant for the footnote number
                            // will be applied to the whole thing.
                            wxRichTextAttr footnoteAttr;
                            wxArrayString oldCharacterStyles = m_characterStyleStack;
                            m_characterStyleStack.Clear();

                            wxRichTextCompositeObject* p = & footnote.m_paragraphs;

                            result &= WriteODTChildren(noteBody, & p, & footnoteAttr, wxEmptyString, -1);
                            
                            m_characterStyleStack = oldCharacterStyles;

                            footnote.SetBookmark1(id);
                            
                            if (footnoteClass == wxT("endnote"))
                                footnote.SetFootnoteMode(2);
                            else
                                footnote.SetFootnoteMode(1);

                            footnote.CopyTo(footnoteObj);

                            footnoteObj.GetTemplate()->UpdateFieldLabels(footnoteObj);
                            footnoteObj.GetTemplate()->AppendImage(parent, footnoteObj);
                        }
                    }
                    else
#endif
                    {
                        Log(_("Footnote: text will be output at the point of citation."));
                        result &= WriteODTChildren(noteBody, & p, & attr, wxEmptyString, -1);
                    }
                }
            }
        }
        else if (node_name == wxT("text:soft-page-break"))
        {
            // We don't care about this one
        }
        else if (node_name == wxT("text:section"))
        {
        /*
		    <text:section text:style-name="Sect1" text:name="Section1">
         */
            result &= WriteODTChildren(node, & parent, & attr, currentListStyleName, currentListLevel);
        }
        else if (node_name == wxT("table:table"))
        {
#ifdef wxHAVE_RICHTEXT2
            ParseTable(node, parent);
#else
            Log(_("Tables are not currently supported. Please use a picture instead."));
            // result &= WriteODTChildren(node, & parent, & attr, currentListStyleName, currentListLevel);
#endif
        }
        else if (node_name == wxT("office:forms"))
        {
            // Silently ignore
        }
        else if (node_name == wxT("dc:creator"))
        {
            // Dealt with separately
        }
        else if (node_name == wxT("meta:creator-initials"))
        {
            // Dealt with separately
        }
        else if (node_name == wxT("dc:date"))
        {
            // Dealt with separately
        }
        else if (node_name == wxT("text:chapter"))
        {
#ifdef wxHAVE_RICHTEXT2
            wxString displayType = node->GetAttribute(wxT("text:display"), wxEmptyString);
            int outlineLevel = wxAtoi(node->GetAttribute(wxT("text:outline-level"), wxEmptyString));
            if (GetSpecialObjectTemplates())
            {
                wxRichTextSpecialObject specialObject(wxT("chapter"), GetSpecialObjectTemplates());
                if (specialObject.IsValid() && specialObject.GetTemplate())
                {
                    wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
                    wxASSERT(para != NULL);

                    if (para != NULL)
                    {
                        specialObject.SetProperty(wxT("Field-Display type"), displayType);
                        specialObject.SetProperty(wxT("Field-Outline level"), (long) outlineLevel);
                        wxRichTextObject* obj = specialObject.GetTemplate()->AppendImage(parent, specialObject);

                        wxRichTextAttr charAttr;
                        if (obj && CombineCharacterStyles(charAttr))
                            obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                    }
                }
            }
#endif
        }
        else if (node_name == wxT("text:page-number"))
        {
#ifdef wxHAVE_RICHTEXT2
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

                        wxRichTextAttr charAttr;
                        if (obj && CombineCharacterStyles(charAttr))
                            obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));
                    }
                }
            }
#endif
        }
        else if (node_name == wxT("text:table-of-content-source"))
        {
        }
        else if (node_name == wxT("svg:title"))
        {
        }
        else if (node_name == wxT("svg:desc"))
        {
        }
        else if (node_name == wxT("draw:enhanced-geometry"))
        {
        }
        else if (node_name == wxT("text:title") || node_name == wxT("text:initial-creator") ||
            node_name == wxT("text:creation-date") || node_name == wxT("text:creation-time") ||
            node_name == wxT("text:file-name") || node_name == wxT("text:modification-date") ||
            node_name == wxT("text:modification-time") || node_name == wxT("text:editing-duration") ||
            node_name == wxT("text:creator") || node_name == wxT("loext:sender-initials") ||
            node_name == wxT("text:description") || node_name == wxT("text:subject") ||
            node_name == wxT("text:keywords") || node_name == wxT("text:editing-cycles") ||
            node_name == wxT("text:page-count") || node_name == wxT("text:word-count") ||
            node_name == wxT("text:paragraph-count") || node_name == wxT("text:character-count") ||
            node_name == wxT("text:table-count") || node_name == wxT("text:image-count") ||
            node_name == wxT("text:object-count") || node_name == wxT("text:meta-field")
            )
        {
            wxString text = GetChildText(node);
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            if (!text.IsEmpty() && para)
            {
                wxRichTextPlainText* obj = new wxRichTextPlainText(text);
                wxRichTextAttr charAttr;
                if (obj && CombineCharacterStyles(charAttr))
                    obj->SetAttributes(wxMakeTextAttrEx(charAttr, m_fontTable));

                para->AppendChild(obj);
            }
        }
        else if (node_name == wxT("text:tracked-changes") || node_name == wxT("text:change") ||
                 node_name == wxT("text:change-start") || node_name == wxT("text:change-end"))
        {
        }
        else
        {
            Log(wxString::Format(_("Unrecognised element: %s"), node_name.c_str()));

            // Actually we shouldn't just output the element's text, since it might not
            // be appropriate if it's part of some object that shouldn't be directly seen in the text.
#if 0
            wxString text = GetChildText(node);
            wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);
            if (!text.IsEmpty() && para)
            {
                para->AppendChild(new wxRichTextPlainText(text));
            }
#endif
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

// Apply the specified alignment to the parent paragraph, in order to align an object.
bool wxRichTextODTImportHandler::ApplyAlignmentToParentParagraph(wxRichTextParagraph* para, wxTextAttrAlignment alignment)
{
    wxString paraStyle = para->GetAttributes().GetParagraphStyleName();
    if (!paraStyle.IsEmpty())
    {
        wxRichTextParagraphStyleDefinition* def = m_fastStyleSheet.FindParagraphStyle(paraStyle);
        if (def)
        {
            wxRichTextAttr combinedAttr = m_fastStyleSheet.GetStyleMergedWithBase(def);
            if (!(combinedAttr.HasAlignment() && combinedAttr.GetAlignment() == alignment &&
                (!combinedAttr.HasLeftIndent() || (combinedAttr.GetLeftIndent() == 0 && combinedAttr.GetLeftSubIndent() == 0)) &&
                (!combinedAttr.HasRightIndent() || (combinedAttr.GetRightIndent() == 0))))
            {
                wxRichTextAttr attr = def->GetStyle();
                if (combinedAttr.HasLeftIndent())
                    attr.SetLeftIndent(0, 0);
                if (combinedAttr.HasRightIndent())
                    attr.SetRightIndent(0);
                if (!combinedAttr.HasAlignment() || (combinedAttr.GetAlignment() != alignment))
                    attr.SetAlignment(alignment);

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
                
                return true;
            }
        }
    }
    return false;
}

// Strip the #XYZ suffix that we used to make it unique
wxString wxRichTextODTImportHandler::GetRootImageName(const wxString& imageName)
{
    if (imageName.Find(wxT("#")) != wxNOT_FOUND)
        return imageName.BeforeFirst(wxT('#'));
    else
        return imageName;
}

#ifdef wxHAVE_RICHTEXT2
bool wxRichTextODTImportHandler::ParseTable(wxXmlNode* node, wxRichTextCompositeObject* parent)
{
    wxRichTextTable table;

    wxString tableName = node->GetAttribute(wxT("table:name"), wxEmptyString);
    wxString tableStyleName = node->GetAttribute(wxT("table:style-name"), wxEmptyString);

    table.GetProperties().SetProperty(wxT("Name"), tableName);

    wxRichTextAttr tableAttr = m_defaultTableAttr;
    wxString masterPageStyleName;
    int pageNumber = -1;

    if (!tableStyleName.IsEmpty())
    {
        wxRichTextBoxStyleDefinition* tableDef = m_fastStyleSheet.FindBoxStyle(tableStyleName);
        if (tableDef)
        {
            if (tableDef->GetProperties().HasProperty(wxT("MasterPageStyle")))
                masterPageStyleName = tableDef->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
            if (tableDef->GetProperties().HasProperty(wxT("PageStartNumber")))
                pageNumber = (int) tableDef->GetProperties().GetPropertyLong(wxT("PageStartNumber"));

            wxRichTextAttr attr(m_fastStyleSheet.GetStyleMergedWithBase(tableDef));

            // Don't store the association with a box style - we'll remove them all since they are
            // pretty much all automatic styles.
            attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

            tableAttr.Apply(attr);
        }
    }

    // Add margins to total size since currently this is what the wxRTC editor requires
    AdjustSize(tableAttr, false);

    table.GetAttributes() = tableAttr;

    // Find the size of the table
    int rowCount = 0;
    int colCount = 0;

    int headerRows = 0;

    int colDefinitionCount = 0;
    wxRichTextAttrArray columnDefinitions;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (child->GetName() == wxT("table:table-column"))
        {
            wxString colStyleName = child->GetAttribute(wxT("table:style-name"), wxEmptyString);
            wxString numColsRepeatedStr = child->GetAttribute(wxT("table:number-columns-repeated"), wxEmptyString);
            int numColsRepeated = 1;
            if (!numColsRepeatedStr.IsEmpty())
                numColsRepeated = wxAtoi(numColsRepeatedStr);

            wxRichTextAttr colAttr = m_defaultTableColumnAttr;
            wxRichTextBoxStyleDefinition* colDef = m_fastStyleSheet.FindBoxStyle(colStyleName);
            if (colDef)
            {
                wxRichTextAttr attr = m_fastStyleSheet.GetStyleMergedWithBase(colDef);

                // Don't store the association with a box style - we'll remove them all since they are
                // pretty much all automatic styles.
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

                colAttr.Apply(attr);
            }

            int i;
            for (i = 0; i < numColsRepeated; i++)
            {
                columnDefinitions.Add(colAttr);
            }

            colDefinitionCount += numColsRepeated;
        }
        else if (child->GetName() == wxT("table:table-header-rows"))
        {
            wxXmlNode* child2 = child->GetChildren();
            while (child2)
            {
                if (child2->GetName() == wxT("table:table-row"))
                {
                    rowCount ++;
                    headerRows ++;
                }
                child2 = child2->GetNext();
            }
        }
        else if (child->GetName() == wxT("table:table-row"))
        {
            rowCount ++;

            int thisColCount = 0;

            wxXmlNode* child2 = child->GetChildren();
            while (child2)
            {
                if ((child2->GetName() == wxT("table:table-cell")) || (child2->GetName() == wxT("table:covered-table-cell")))
                {
                    thisColCount ++;
                }
                child2 = child2->GetNext();
            }

            if (thisColCount > colCount)
                colCount = thisColCount;
        }

        child = child->GetNext();
    }

    if (rowCount > 0 && colCount > 0)
    {
        table.CreateTable(rowCount, colCount);
        table.SetParent(parent);

        if (headerRows > 0)
            table.GetProperties().SetProperty(wxT("HeaderRows"), (long) headerRows);

        // Now parse the table rows

        int row = 0;

        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            if (child->GetName() == wxT("table:table-header-rows"))
            {
                wxXmlNode* child2 = child->GetChildren();
                while (child2)
                {
                    if (child2->GetName() == wxT("table:table-row"))
                    {
                        ParseTableRow(& table, child2, row, columnDefinitions, parent);

                        row ++;
                    }
                    child2 = child2->GetNext();
                }
            }
            else if (child->GetName() == wxT("table:table-row"))
            {
                ParseTableRow(& table, child, row, columnDefinitions, parent);

                row ++;
            }

            child = child->GetNext();
        }

        int col = 0;

        // Check the cells for integrity
        for (row = 0; row < rowCount; row ++)
        {
            for (col = 0; col < colCount; col ++)
            {
                wxRichTextCell* cell = table.GetCell(row, col);

                if (cell->GetChildren().GetCount() == 0)
                {
                    wxRichTextAttr attr;
                    attr.SetParagraphStyleName(GetDefaultParagraphStyleName());
                    cell->AddParagraph(wxEmptyString);
                    RichTextUtilities::GetFirstParagraph(*cell)->SetAttributes(attr);
                }
                else
                {
                    wxRichTextIterator it(cell, wxRichTextIterator::NORECURSE);
                    it.FirstParagraph();
                    while (it.HasParagraph())
                    {
                        wxRichTextParagraph* p = it.GetCurrentParagraph();
                        if (!p->GetAttributes().HasParagraphStyleName())
                            p->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                        it.NextParagraph();
                    }
                }
            }
        }

        // If we found "margins" in the style, it means stretch to fill the page, so set the width
        // accordingly. DONE IN STYLE PARSING
#if 0
        if (table.GetAttributes().HasAlignment() && (table.GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED))
        {
            table.GetAttributes().GetTextBoxAttr().GetSize().SetWidth(100, wxTEXT_ATTR_UNITS_PERCENTAGE);
        }
#endif

        wxRichTextParagraphLayoutBox* container = wxDynamicCast(parent, wxRichTextParagraphLayoutBox);
        wxRichTextParagraph* para = wxDynamicCast(parent, wxRichTextParagraph);

        if (!para && container)
        {
            // Make a paragraph with the correct alignment for the table
            wxString standardParagraphStyle = GetDefaultParagraphStyleName();

            wxString basicTableParagraphStyleName = wxT("Table Container Paragraph");

            wxRichTextParagraphStyleDefinition* tableStyleDef = m_fastStyleSheet.FindParagraphStyle(basicTableParagraphStyleName);
            if (!tableStyleDef)
            {
                wxString baseStyleName = GetDefaultParagraphStyleName();
                wxRichTextAttr attr;
                attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
                attr.SetParagraphSpacingBefore(0);
                attr.SetParagraphSpacingAfter(0);
                attr.SetLineSpacing(10);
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
            if (table.GetAttributes().HasPageBreak())
                neededForThisTable.SetPageBreak(true);

            if (neededForThisTable.HasPageBreak() || (neededForThisTable.HasAlignment() &&
                  neededForThisTable.GetAlignment() != existingTableParagraphAttr.GetAlignment()))
            {
                wxAutomaticStylesHelper helper;
                bool createdNewStyle = false;
                wxRichTextParagraphStyleDefinition* autoTableStyleDef =
                    helper.FindOrCreateAutoParagraphStyle(m_fastStyleSheet.GetStyleSheet(), neededForThisTable, tableStyleDef->GetName(), createdNewStyle, wxEmptyString);
                if (createdNewStyle)
                    m_fastStyleSheet.Refresh();
                if (autoTableStyleDef)
                    thisTableParagraphStyleName = autoTableStyleDef->GetName();
            }

            wxRichTextAttr attr;
            attr.SetParagraphStyleName(thisTableParagraphStyleName);
            container->AddParagraph(wxEmptyString);
            para = RichTextUtilities::GetLastParagraph(*container);
            para->GetAttributes() = attr;

            // Any master page style name has to be associated with the parent paragraph.
            if (!masterPageStyleName.IsEmpty())
                para->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyleName);
            if (pageNumber > -1)
                para->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageNumber);
        }

        table.SetParent(NULL);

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
    else
        return false;
    
    return true;
}

bool wxRichTextODTImportHandler::ParseTableRow(wxRichTextTable* table, wxXmlNode* rowNode,
    int row, const wxRichTextAttrArray& columnDefinitions, wxRichTextCompositeObject* parent)
{
    wxTextAttrDimension cellHeight;
    wxRichTextAttr rowAttr = m_defaultTableRowAttr;

    wxString rowStyleName = rowNode->GetAttribute(wxT("table:style-name"), wxEmptyString);
    if (!rowStyleName.IsEmpty())
    {
        wxRichTextBoxStyleDefinition* rowDef = m_fastStyleSheet.FindBoxStyle(rowStyleName);
        if (rowDef)
        {
            wxRichTextAttr attr(m_fastStyleSheet.GetStyleMergedWithBase(rowDef));
            attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
            rowAttr.Apply(attr);
        }
    }
    
    if (rowAttr.GetTextBoxAttr().GetSize().GetHeight().IsValid() && rowAttr.GetTextBoxAttr().GetSize().GetHeight().GetValue() > 0)
        cellHeight = rowAttr.GetTextBoxAttr().GetSize().GetHeight();

    wxXmlNode* child = rowNode->GetChildren();

    int col = 0;
    while (child)
    {
        if (child->GetName() == wxT("table:table-cell"))
        {
            wxRichTextCell* cell = table->GetCell(row, col);
            if (cell)
            {
                int colSpanning = 0, rowSpanning = 0;
                wxString colSpanningStr = child->GetAttribute(wxT("table:number-columns-spanned"), wxEmptyString);
                wxString rowSpanningStr = child->GetAttribute(wxT("table:number-rows-spanned"), wxEmptyString);
                if (!colSpanningStr.IsEmpty())
                    colSpanning = wxAtoi(colSpanningStr);
                if (!rowSpanningStr.IsEmpty())
                    rowSpanning = wxAtoi(rowSpanningStr);

                if (colSpanning > 0)
                    cell->SetColSpan(colSpanning);
                if (rowSpanning > 0)
                    cell->SetRowSpan(rowSpanning);

                // Start with global defaults
                wxRichTextAttr cellAttr = m_defaultTableCellAttr;

                // Apply the column definition.
                if (col < (int) columnDefinitions.GetCount())
                    cellAttr.Apply(columnDefinitions[col]);
                        
                wxString cellStyleName = child->GetAttribute(wxT("table:style-name"), wxEmptyString);
                if (!cellStyleName.IsEmpty())
                {
                    // Apply a style definition, if available.
                    wxRichTextBoxStyleDefinition* cellDef = m_fastStyleSheet.FindBoxStyle(cellStyleName);
                    if (cellDef)
                    {
                        wxRichTextAttr attr(m_fastStyleSheet.GetStyleMergedWithBase(cellDef));

                        // Don't store the association with a box style - we'll remove them all since they are
                        // pretty much all automatic styles.
                        attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                        attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

                        cellAttr.Apply(attr);
                    }
                }
                
                cell->Clear();

                if (cellHeight.IsValid())
                    cellAttr.GetTextBoxAttr().GetSize().GetHeight() = cellHeight;
                cell->GetAttributes() = cellAttr;

                // Now parse the cell's contents
                wxRichTextCompositeObject* p = cell;
                WriteODTChildren(child, & p);
            }

            col ++;
        }
        else if (child->GetName() == wxT("table:covered-table-cell"))
        {
            col ++;
        }

        child = child->GetNext();
    }

    return true;
}

// Splits number from units and returns a dimension in suitable units
wxTextAttrDimension wxRichTextODTImportHandler::ParseRichTextDimension(const wxString& dim, bool allowPoints)
{
    wxTextAttrDimension textDim;
    wxString number;

    if (dim == wxT("auto") || dim == wxT("inherit") || dim == wxT("scale"))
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
#if 0
    else if ((pos = dim.Find(wxT("em"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = EmToMM(DataUtilities::LocaleIndependentStringToDouble(number));
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
#endif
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
#if 0
            int numInt = (int) (num + 0.5);
            textDim.SetValue(numInt, wxTEXT_ATTR_UNITS_POINTS);
#endif
            return textDim;
        }
        else
        {
            // 1 pt = 1/72 of an inch
            int tenthsMM = (int) (num * 254.0 / 72.0);
            if (tenthsMM == 0 && num > 0.0)
                tenthsMM = 1;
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
#if 0
        if (!units.IsEmpty())
        {
            Log(wxString::Format(_("Sorry, did not recognize units %s. Assuming pixels."), units.c_str()));
        }
#endif
        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PIXELS);
        return textDim;
    }

    return textDim;
}

// Parses border style
wxTextAttrBorder wxRichTextODTImportHandler::ParseBorder(const wxString& borderValue)
{
    wxTextAttrBorder border;
    wxStringTokenizer tokenizer(borderValue, wxT(" "));
    if (tokenizer.HasMoreTokens())
    {
        wxString width = tokenizer.GetNextToken();

        // TODO: handle thin/thick properly in wxRTC and check for it wherever possible

        // TODO: handle double borders, somehow.
        // style:border-line-width="innerwidth spacing outerwidth"

        if (width == wxT("none"))
            return border;
        else if (width == wxT("thin"))
        {
            border.GetWidth().SetValue(1, wxTEXT_ATTR_UNITS_TENTHS_MM);
            //border.GetWidth().SetValue(wxTEXT_BOX_ATTR_BORDER_THIN); // Units will be wrong - how should this work?
        }
        else if (width == wxT("thick"))
        {
            border.GetWidth().SetValue(10, wxTEXT_ATTR_UNITS_TENTHS_MM);
            //border.GetWidth().SetValue(wxTEXT_BOX_ATTR_BORDER_THICK); // Units will be wrong - how should this work?
        }
        else
            border.GetWidth() = ParseRichTextDimension(width, true /* allow points in borders */);

        if (tokenizer.HasMoreTokens())
        {
            wxString borderStyle = tokenizer.GetNextToken();
            if (borderStyle == wxT("none"))
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_NONE);
            else if (borderStyle == wxT("solid"))
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
            else if (borderStyle == wxT("dashed"))
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DASHED);
            else if (borderStyle == wxT("dotted"))
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DOTTED);
            else if (borderStyle == wxT("double"))
            {
                // TODO: implement wxTEXT_BOX_ATTR_BORDER_DOUBLE in wxRTC
                // Meanwhile, use wxTEXT_BOX_ATTR_BORDER_SOLID.
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
                // border.SetStyle(wxTEXT_BOX_ATTR_BORDER_DOUBLE);
            }
            else
                border.SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);

            if (tokenizer.HasMoreTokens())
            {
                wxString colour = tokenizer.GetNextToken();
                border.SetColour(wxColour(colour));
            }
        }
    }

    return border;
}

#endif

void wxRichTextODTImportHandler::ParseMetadata(wxXmlNode* root)
{
    wxXmlNode* node = FindChildNode(wxT("office:meta"), root);
    if (node)
    {
        wxString subject = GetChildText(wxT("dc:subject"), node);
        wxString title = GetChildText(wxT("dc:title"), node);
        wxString description = GetChildText(wxT("dc:description"), node);
        wxString initialCreator = GetChildText(wxT("meta:initial-creator"), node);
        wxString creator = GetChildText(wxT("dc:creator"), node);
        wxString lang = GetChildText(wxT("dc:language"), node);
        wxString keywords = GetChildText(wxT("dc:keywords"), node);
        // Each keyword is a separate element, so use GetChildrenText
        if (keywords.IsEmpty())
            keywords = GetChildrenText(wxT("meta:keyword"), node);
        wxString creationDate = GetChildText(wxT("meta:creation-date"), node);
        wxString modificationDate = GetChildText(wxT("dc:date"), node);
        wxString editingCycles = GetChildText(wxT("meta:editing-cycles"), node);

        m_properties.m_subject = subject;
        m_properties.m_title = title;
        m_properties.m_description = description;
        m_properties.m_keywords = keywords;
        m_properties.m_documentVersion = editingCycles;

        if (!initialCreator.IsEmpty() && !creator.IsEmpty())
        {
            m_properties.m_author = creator;
            m_properties.m_originalCreator = initialCreator;
        }
        else
        {
            if (!initialCreator.IsEmpty())
            {
                m_properties.m_author = initialCreator;
                m_properties.m_originalCreator = initialCreator;
            }
            else if (!creator.IsEmpty())
            {
                m_properties.m_author = creator;
                m_properties.m_originalCreator = creator;
            }
        }

        m_properties.m_language = lang;
        m_properties.m_createdDate = creationDate;
        m_properties.m_lastModifiedDate = modificationDate;

        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            wxString name = child->GetName();

            wxRichTextElement* element = m_properties.GetDetailedProperties().FindOrCreateElement(name);
            wxXmlProperty* p = child->GetAttributes();
            while (p)
            {
                element->SetAttributeValue(p->GetName(), p->GetValue());
                p = p->GetNext();
            }

            // Now get the value, if any
            wxString value;
            wxXmlNode* c = child->GetChildren();
            while (c)
            {
                if (c->GetType() == wxXML_TEXT_NODE)
                    value += c->GetContent();
                c = c->GetNext();
            }

            if (!value.IsEmpty())
                element->SetAttributeValue(wxT("Value"), value);

            child = child->GetNext();
        }

        m_properties.ParseODTCustomDocumentProperties(node);
    }
}

// Finds a node in the children
wxXmlNode* wxRichTextODTImportHandler::FindChildNode(const wxString& name, wxXmlNode* root) const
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

// Finds a node
wxXmlNode* wxRichTextODTImportHandler::FindNode(const wxString& name, wxXmlNode* root) const
{
    wxXmlNode* node = root;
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
wxString wxRichTextODTImportHandler::FindChildAttributeValue(const wxString& nodeName, const wxString& attrName, wxXmlNode* root) const
{
    wxString value;
    wxXmlNode* node = FindChildNode(nodeName, root);
    if (node)
        node->GetAttribute(attrName, & value);

    return value;
}

// Finds the text for the given child, if any
wxString wxRichTextODTImportHandler::GetChildText(const wxString& nodeName, wxXmlNode* root) const
{
    wxString value;
    wxXmlNode* node = FindChildNode(nodeName, root);
    if (node)
        return GetChildText(node);
    return value;
}

// Finds the text in multiple nodes of the same name, and appends using the given separator.
wxString wxRichTextODTImportHandler::GetChildrenText(const wxString& nodeName, wxXmlNode* root, const wxString& sep) const
{
    wxString value;
    wxXmlNode* child = root->GetChildren();
    while (child)
    {
        if (child->GetName() == nodeName)
        {
            wxString childText = GetChildText(child);
            if (!childText.IsEmpty() && !value.IsEmpty())
                value += sep;
            value += childText;
        }
        child = child->GetNext();
    }
    return value;
}

wxString wxRichTextODTImportHandler::GetChildText(wxXmlNode* node) const
{
    wxString value;
    if (node)
    {
        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            if (child->GetType() == wxXML_TEXT_NODE)
                value += child->GetContent();
            child = child->GetNext();
        }
    }
    return value;
}

// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
// to massage it for HTML.
wxString wxRichTextODTImportHandler::GetValidBookmark(const wxString& bookmark, bool exceptHash)
{
    wxString bm(bookmark);
    bm.Replace(wxT(":"), wxT("_"));
    bm.Replace(wxT(" "), wxT("_"));
    if (!exceptHash)
        bm.Replace(wxT("#"), wxEmptyString);
    return bm;
}

// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
// to massage it for HTML.
wxString wxRichTextODTImportHandler::GetValidURL(const wxString& url)
{
    // Only transform local bookmarks
    if (url.Find(wxT("#")) == 0)
    {
        return GetValidBookmark(url, true /* exceptHash */);
    }
    else
        return url;
}

// Get the correct font family name with reference to the mapping (from style:font-face declarations)
wxString wxRichTextODTImportHandler::GetFontFamilyName(const wxString& fontName) const
{
    wxODTStringToStringHashMap::const_iterator it = m_fontNameMapping.find(fontName);
    if (it != m_fontNameMapping.end())
    {
        return it->second;
    }
    return fontName;
}

wxXmlNode* wxRichTextODTImportHandler::FindXmlBranch(const wxArrayString &node_names,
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

#if 0
const wxXmlNode* wxRichTextODTImportHandler::FindXmlBranch(const wxArrayString &node_names, wxXmlNode* root)
{
    // We can safely use non-const version for const parameters as we know
    // for sure it actually does not modify the XML content.
    // So just remove (and restore) constness formally.
    return FindXmlBranch(node_names, root);
}
#endif

const wxString wxRichTextODTImportHandler::GetTypeDescription(wxXmlNode* node) const
{
    static const wxChar * const description[] =
    { wxT("wxXML_ELEMENT_NODE"), wxT("wxXML_ATTRIBUTE_NODE"), wxT("wxXML_TEXT_NODE"), wxT("wxXML_CDATA_SECTION_NODE"), wxT("wxXML_ENTITY_REF_NODE"), wxT("wxXML_ENTITY_NODE"), wxT("wxXML_PI_NODE"), wxT("wxXML_COMMENT_NODE"), wxT("wxXML_DOCUMENT_NODE"), wxT("wxXML_DOCUMENT_TYPE_NODE"), wxT("wxXML_DOCUMENT_FRAG_NODE"), wxT("wxXML_NOTATION_NODE"), wxT("wxXML_HTML_DOCUMENT_NODE") };

    return description[node->GetType() - 1];
}

wxString wxRichTextODTImportHandler::GetReadableStyleName(const wxString& name)
{
    wxString name1(name);
    name1.Replace(wxT("_20_"), wxT(" "));
    name1.Replace(wxT("_28_"), wxT("("));
    name1.Replace(wxT("_29_"), wxT(")"));
    name1.Replace(wxT("_5F_"), wxT("_"));
    name1.Replace(wxT("_5f_"), wxT("_"));
    return name1;
}

void wxRichTextODTImportHandler::Log(const wxString& msg)
{
    if (!m_errorLog.IsEmpty() && msg != wxT("\n"))
        m_errorLog += wxT("\n");
    m_errorLog += msg;
}

// Use progress notifier to notify app about progress.
bool wxRichTextODTImportHandler::Notify(const wxString& msg)
{
    if (GetProgress())
        return GetProgress()->UpdateDetail(msg);
    else
        return true;
}

// Pushes the character style onto the stack if it's not empty;
// returns false if empty
bool wxRichTextODTImportHandler::PushCharacterStyle(const wxString& name)
{
    if (name.IsEmpty())
        return false;
    wxRichTextCharacterStyleDefinition* def = m_fastStyleSheet.FindCharacterStyle(name);
    if (def)
    {
        wxRichTextAttr attr(m_fastStyleSheet.GetStyleMergedWithBase(def));
        if (0 != (attr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME))
        {
            m_characterStyleStack.Add(name);
            return true;
        }
    }
    return false;
}

// Pops the character style from the stack
void wxRichTextODTImportHandler::PopCharacterStyle()
{
    if (m_characterStyleStack.GetCount() > 0)
    {
        m_characterStyleStack.RemoveAt(m_characterStyleStack.GetCount()-1);
    }
}

// Combines character attributes in the stack, if there are any
bool wxRichTextODTImportHandler::CombineCharacterStyles(wxRichTextAttr& attr)
{
    wxString url;
    if (attr.HasURL())
        url = attr.GetURL();
                        
    if (m_characterStyleStack.GetCount() == 0)
    {
        return false;
    }
    else if (m_characterStyleStack.GetCount() == 1)
    {
        // If possible, use the original style name when there's only one
        // active character style.
        wxString name = m_characterStyleStack[0];
        wxRichTextStyleDefinition* style = m_fastStyleSheet.FindCharacterStyle(name);
        if (style)
        {
            wxRichTextAttr tempAttr(m_fastStyleSheet.GetStyleMergedWithBase(style));
            if ((tempAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) != 0)
            {
                attr.Apply(tempAttr);
                
                // don't want to wipe out URL which is ad-hoc 'content' and not defined
                // in a style definition.
                if (!url.IsEmpty())
                    attr.SetURL(url);

                return true;
            }
        }
    }
    else if (m_characterStyleStack.GetCount() > 1)
    {
        // We have to create or reuse an automatic style because we have several
        // active character style.
        wxRichTextAttr tempAttr;
        size_t i;
        for (i = 0; i < m_characterStyleStack.GetCount(); i ++)
        {
            wxString name = m_characterStyleStack[i];
            wxRichTextStyleDefinition* style = m_fastStyleSheet.FindCharacterStyle(name);
            if (style)
            {
                wxRichTextAttr tempAttr2(m_fastStyleSheet.GetStyleMergedWithBase(style));
                if ((tempAttr2.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME) != 0)
                {
                    tempAttr.Apply(tempAttr2);
                }
            }
        }

        tempAttr.SetFlags(tempAttr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
        if (tempAttr.GetFlags() != 0)
        {
            wxAutomaticStylesHelper helper;
            bool createdNewStyle = false;
            wxRichTextCharacterStyleDefinition* def = helper.FindOrCreateAutoCharacterStyle(m_fastStyleSheet.GetStyleSheet(), tempAttr, wxEmptyString, createdNewStyle);
            if (def)
            {
                if (createdNewStyle)
                {
                    // Refresh the fast style sheet since we changed the underlying sheet
                    m_fastStyleSheet.SetStyleSheet(m_fastStyleSheet.GetStyleSheet());
                }

                tempAttr = def->GetStyle();
                tempAttr.SetCharacterStyleName(def->GetName());

                attr.Apply(tempAttr);
                
                // don't want to wipe out URL which is ad-hoc 'content' and not defined
                // in a style definition.
                if (!url.IsEmpty())
                    attr.SetURL(url);

                return true;
            }
        }
    }
    return false;
}

// Returns the default paragraph style name
wxString wxRichTextODTImportHandler::GetDefaultParagraphStyleName()
{
    if (!m_foundDefaultParagraphStyle.IsEmpty())
        return m_foundDefaultParagraphStyle;
    else if (m_fastStyleSheet.FindParagraphStyle(wxT("Standard")))
        return wxT("Standard");
    else
        return wxT("Normal");
}

// Load name -> filename map from HTML file
bool wxRichTextODTImportHandler::LoadHtmlImageMapping(const wxString& sourceFilename)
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

bool wxRichTextODTImportHandler::HasHtmlImageMapping() const
{
    return m_htmlImageNames.GetCount() > 0;
}

wxString wxRichTextODTImportHandler::GetHtmlImageForName(const wxString& name) const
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

#ifdef wxHAVE_RICHTEXT2

// Add/subtract dim2 to/from dim1 if we can convert the unit. Use this to reduce width/height
// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
bool wxRichTextODTImportHandler::AddDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2, int sign)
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

bool wxRichTextODTImportHandler::SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2)
{
    return AddDimension(dim1, dim2, -1);
}

// Convert from Jutoh to ODT size.
// Images: Jutoh size is image size, ODT size includes padding
// Text boxes and tables: Jutoh size is everything including margins and padding,
//   ODT size includes padding only.
bool wxRichTextODTImportHandler::AdjustSize(wxRichTextAttr& attr, bool isImage)
{
    if (isImage)
    {
        // Width
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

        // Height
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());

        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());

        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());
    }
    else
    {
        // Width
        AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        // Height
        AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());

        AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());

        AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());
    }

    return true;
}

bool wxRichTextODTImportHandler::AdjustSize(double& widthCm, double& heightCm, const wxRichTextAttr& attr, bool isImage)
{
    wxRichTextAttr attr1(attr);
    attr1.GetTextBoxAttr().GetSize().SetWidth((int) (widthCm * 100), wxTEXT_ATTR_UNITS_TENTHS_MM);
    attr1.GetTextBoxAttr().GetSize().SetHeight((int) (heightCm * 100), wxTEXT_ATTR_UNITS_TENTHS_MM);

    AdjustSize(attr1, isImage);

    widthCm = float(attr1.GetTextBoxAttr().GetSize().GetWidth().GetValue()) / 100.0;
    heightCm = float(attr1.GetTextBoxAttr().GetSize().GetHeight().GetValue()) / 100.0;

    return true;
}
#endif

// Converts a bullet style from an ODT number format to wxRTC format
int wxRichTextODTImportHandler::ParseNumberFormat(const wxString& numFormat)
{
    int iNumFormat;
    if (numFormat == wxT("1"))
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
    else if (numFormat == wxT("A"))
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER;
    else if (numFormat == wxT("a"))
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER;
    else if (numFormat == wxT("I"))
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER;
    else if (numFormat == wxT("i"))
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER;
    else if (numFormat.IsEmpty())
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_NONE;
    else
        iNumFormat = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
    return iNumFormat;
}

// Set the number of hard spaces to replace tabs with
void wxRichTextODTImportHandler::SetTabsToSpaces(int n)
{
    if (n > 0)
        m_tabToSpaces = wxString((size_t) n, (wxChar) 160);
    else
        m_tabToSpaces = wxEmptyString;
}

bool wxODTGraphicsStyle::ApplyODTGraphicsStyleMergedWithBase(
        wxString style_name, t_wxODTGraphicsStyleHash styles_map)
{
    // Pointer to the currently found style (if any)
    t_wxODTGraphicsStyleHash::iterator it;
    wxODTGraphicsStyle* style;

    // We are not allowed to apply default style by "name"
    if (style_name.IsEmpty())
        return false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextAttrArray attrs;
#endif

    // Apply recurently all the base styles from the current towards default one
    it = styles_map.find(style_name);
    while (it != styles_map.end())
    {
        // Get the style found
        style = it->second;

#ifdef wxHAVE_RICHTEXT2
        attrs.Add(style->m_attr);
#endif
        // Apply it
        ApplyODTGraphicsStyle(style);
        // Return successfully if default style was already applied
        if (style->m_name.IsEmpty())
            break;
        // And get its base style to continue recursively
        it = styles_map.find(style->m_base_name);
    }

#ifdef wxHAVE_RICHTEXT2
    // Now apply in reverse order
    int i;
    for (i = (attrs.GetCount()-1); i >= 0; i--)
        m_attr.Apply(attrs[i]);
#endif

    return true;
}

bool wxODTGraphicsStyle::ApplyODTGraphicsStyle(wxODTGraphicsStyle* style)
{
    // Cumulates result to be returned, starting with "no change"
    bool changed = false;

    // Change any not yet changed attributes contained in the given style
    if ((!(flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_TOPMARGIN)) && (style->flags
            & wxRICHTEXTODTGRAPHICSATTR_FLAG_TOPMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_TOPMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_BOTTOMMARGIN))
            && (style->flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_BOTTOMMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_BOTTOMMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_LEFTMARGIN)) && (style->flags
            & wxRICHTEXTODTGRAPHICSATTR_FLAG_LEFTMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_LEFTMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_RIGHTMARGIN))
            && (style->flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_RIGHTMARGIN))
    {
        m_margin.top = style->m_margin.top;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_RIGHTMARGIN;
        changed = true;
    }
    if ((!(flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_HORIZONTALPOS))
            && (style->flags & wxRICHTEXTODTGRAPHICSATTR_FLAG_HORIZONTALPOS))
    {
        m_horizontal_pos = style->m_horizontal_pos;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_HORIZONTALPOS;
        changed = true;
    }

    return changed;
}

// Static field definition (to allow for styles to persist between various documents)
// wxRichTextStyleSheet wxRichTextODTImportHandler::m_styleSheet;

// Constructor grabs scale of the window on it's construction.
wxODTScaler::wxODTScaler(wxWindow* window)
{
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

// Returns image (eventually) scaled according to ODT format ("NN.XXcm") size strings
wxImage wxODTScaler::ScaleImage(wxImage *image, wxString odt_width, wxString odt_height)
{
    if (!image->IsOk())
        return *image;

    // Required size
    int width = ODTHeightCmToPixels(odt_width);
    int height = ODTHeightCmToPixels(odt_height);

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

/// Create a suitable name for an automatic paragraph style
wxString CreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName)
{
    return wxAutomaticStylesHelper::DoCreateAutoStyleName(style, baseStyleName);
}

#ifdef wxHAVE_RICHTEXT2

// Utilities used when parsing references

wxRichTextReferenceRecord* wxRichTextReferenceUtilities::FindReferenceRecord(const wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName)
{
    const wxRichTextStringToReferenceRecordHashMap::const_iterator it = references.find(refName);
    if (it != references.end())
        return it->second;
    return NULL;
}

wxRichTextReferenceRecord* wxRichTextReferenceUtilities::CreateReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName)
{
    wxRichTextReferenceRecord* record = new wxRichTextReferenceRecord;
    references[refName] = record;
    return record;
}

wxRichTextReferenceRecord* wxRichTextReferenceUtilities::FindOrCreateReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName)
{
    wxRichTextReferenceRecord* record = FindReferenceRecord(references, refName);
    if (!record)
        record = CreateReferenceRecord(references, refName);
    return record;
}

void wxRichTextReferenceUtilities::DeleteReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName)
{
    wxRichTextStringToReferenceRecordHashMap::iterator it = references.find(refName);
    if (it != references.end())
    {
        delete it->second;
        references.erase(it);
    }
}

wxRichTextObject* wxRichTextReferenceUtilities::CreateReferenceTag(wxRichTextParagraph* parent, const wxString& refName, const wxString& tagId, bool isStart)
{
    wxRichTextField* field = new wxRichTextField;
    field->GetProperties().SetProperty(wxT("FieldType"), wxT("ref"));
    field->GetProperties().SetProperty(wxT("object-name"), wxT("ref"));
    if (isStart)
        field->GetProperties().SetProperty(wxT("StartTag"), wxT("yes"));
    else
        field->GetProperties().SetProperty(wxT("EndTag"), wxT("yes"));
    field->GetProperties().SetProperty(wxT("ActualTag"), wxT("ref"));
    field->GetProperties().SetProperty(wxT("Tag"), wxT("ref"));
    field->GetProperties().SetProperty(wxT("TagId"), tagId); // identifies the matching tags
    if (isStart)
        field->GetProperties().SetProperty(wxT("Id"), refName);
    field->GetProperties().SetProperty(wxT("FieldObjectNameOverride"), wxT("ref"));
    field->GetProperties().SetProperty(wxT("FieldValueLabel"), refName);
    parent->AppendChild(field);
    return field;
}

void wxRichTextReferenceUtilities::ClearReferenceRecords(wxRichTextStringToReferenceRecordHashMap& references)
{
    wxRichTextStringToReferenceRecordHashMap::iterator it = references.begin();
    while (it != references.end())
    {
        delete it->second;
        it ++;
    }
    references.clear();
}

// Turn ref objects back into bookmarks if there are no references to it.
int wxRichTextReferenceUtilities::ResolveBookmarksOrReferences(wxRichTextStringToReferenceRecordHashMap& references, wxRichTextBuffer& buffer)
{
    wxRichTextObjectPtrArray toDelete;
    int changeCount = 0;
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextField* obj = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
        it.NextObject();

        if (obj && (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("ref") &&
                    obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes")))
        {
            wxString refName = obj->GetProperties().GetPropertyString(wxT("Id"));
            wxRichTextReferenceRecord* refRecord = FindReferenceRecord(references, refName);
            wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTag(obj);
            bool useURL = false;
            
            // Replace the start tag if necessary
            if (refRecord)
            {
                wxRichTextCompositeObject* p = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
                wxRichTextObjectList::compatibility_iterator node = p->GetChildren().Find(obj);

                // If only one text object between the two, set it in the URL instead of creating a new
                // bookmark object.
                if (node && endTag && node->GetNext() && node->GetNext()->GetNext() &&
                    node->GetNext()->GetNext()->GetData() == endTag &&
                    toDelete.Index(endTag) == wxNOT_FOUND)
                {
                    wxRichTextPlainText* textObj = wxDynamicCast(node->GetNext()->GetData(), wxRichTextPlainText);
                    if (textObj && toDelete.Index(obj) == wxNOT_FOUND)
                    {
                        wxRichTextURLParser urlParser(textObj->GetAttributes().GetURL());
                        // Actually it's OK to combine a URL and bookmark in the same object.
                        if (!urlParser.HasBookmark() /* && !urlParser.HasURL() */)
                        {
                            urlParser.SetBookmark(refName);
                            textObj->GetAttributes().SetURL(urlParser.CreateContainerURL());
                            changeCount ++;
                            useURL = true;
                            toDelete.Add(obj);
                            refRecord->m_type = wxRichTextReferenceRecord::Bookmark;
                            toDelete.Add(endTag);
                        }
                    }
                }

                // If we didn't use the reference object, make it into a bookmark instead to minimize clutter.
                if (!useURL && refRecord->m_usageCount == 0 && endTag && p && node && toDelete.Index(endTag) == wxNOT_FOUND)
                {
                    toDelete.Add(endTag);

                    //wxRichTextCompositeObject* p2 = wxDynamicCast(endTag->GetParent(), wxRichTextCompositeObject);
                    //wxRichTextObjectList::compatibility_iterator node2 = p2->GetChildren().Find(endTag);
                    wxRichTextAttr attr(obj->GetAttributes());
                    obj->SetParent(NULL);
                    delete obj;
                    obj = new wxRichTextField;
                    obj->GetProperties().SetProperty(wxT("object-name"), wxT("bookmark"));
                    obj->GetProperties().SetProperty(wxT("FieldType"), wxT("bookmark"));
                    obj->GetProperties().SetProperty(wxT("URL"), wxString(wxT("bookmark:")) + refName);
                    node->SetData(obj);
                    obj->SetParent(p);

                    refRecord->m_type = wxRichTextReferenceRecord::Bookmark;

                    changeCount ++;
                }
            }
        }
        else if (obj && wxRichTextSpecialObject::IsBufferObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subCount = ResolveBookmarksOrReferences(references, objBuffer);
            changeCount += subCount;
            if (subCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }
        }
    }

    size_t i;
    for (i = 0; i < toDelete.GetCount(); i++)
    {
        wxRichTextCompositeObject* p = wxDynamicCast(toDelete[i]->GetParent(), wxRichTextCompositeObject);
        if (p)
            p->RemoveChild(toDelete[i], true);
    }

    return changeCount;
}

// Set the types of the cross references based on what we've converted the original ref objects to.
int wxRichTextReferenceUtilities::FixCrossReferences(wxRichTextStringToReferenceRecordHashMap& references, wxRichTextBuffer& buffer)
{
    int changeCount = 0;
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextField* obj = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
        if (obj && (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("cross-ref")))
        {
            wxString refName = obj->GetProperties().GetPropertyString(wxT("Field-Link"));
            refName.Replace(wxT("#"), wxEmptyString);
            wxRichTextReferenceRecord* refRecord = FindReferenceRecord(references, refName);
            if (refRecord)
            {
                if (refRecord->m_type == wxRichTextReferenceRecord::Bookmark)
                    obj->GetProperties().SetProperty(wxT("Field-Type"), wxT("Bookmark"));
                else if (refRecord->m_type == wxRichTextReferenceRecord::Reference)
                    obj->GetProperties().SetProperty(wxT("Field-Type"), wxT("Reference"));
                else if (refRecord->m_type == wxRichTextReferenceRecord::Sequence)
                    obj->GetProperties().SetProperty(wxT("Field-Type"), wxT("Sequence"));
                changeCount ++;
            }
            else
                obj->GetProperties().SetProperty(wxT("Field-Type"), wxT("Bookmark"));
        }
        else if (obj && wxRichTextSpecialObject::IsBufferObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subCount = FixCrossReferences(references, objBuffer);
            changeCount += subCount;
            if (subCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }
        }

        it.NextObject();
    }
    return changeCount;
}

wxRichTextSpecialObjectTemplate* wxRichTextReferenceUtilities::GetRefTemplate()
{
    wxRichTextSpecialObjectTemplate* templ = NULL;
            
    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
        templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("ref"));

    return templ;
}

wxRichTextSpecialObjectTemplate* wxRichTextReferenceUtilities::GetCrossRefTemplate()
{
    wxRichTextSpecialObjectTemplate* templ = NULL;
            
    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
        templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("cross-ref"));

    return templ;
}

// Deduce outline style from listified-headings, and reset the list style for these paragraphs
// because list styles don't work for headings and we use the outline system instead.
bool wxRichTextReferenceUtilities::ConvertHeadingsToOutline(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer, wxRichTextExtraStyles& extraStyles)
{
    int changes = 0;
    bool foundOutline = false;
    if (!sheet)
        return false;

    wxArrayInt outlineStatus;
    int i;
    for (i = 0; i < 10; i ++)
    {
        outlineStatus.Add(0);
    }

    extraStyles.GetOutlineStyles().AddDefaultOutlineStyleIfNecessary();

    wxString headingPattern(wxT("Heading *"));

    changes = ConvertHeadingsToOutlineHelper(sheet, buffer, headingPattern, outlineStatus, extraStyles);

    if (changes > 0 && outlineStatus[0] != 0)
        foundOutline = true;

    if (foundOutline)
        extraStyles.GetOutlineStyles().SetEnableAutoNumbering(true);

    return foundOutline;
}

// Deduce outline style from listified-headings. Jutoh content doesn't use lists for outlines, so must remove
// the list formatting.
int wxRichTextReferenceUtilities::ConvertHeadingsToOutlineHelper(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer,
    const wxString& headingPattern, wxArrayInt& outlineStatus, wxRichTextExtraStyles& extraStyles)
{
    int changes = 0;
    wxRichTextOutlineStyle& outlineStyle = extraStyles.GetOutlineStyles().GetStyles()[0];

    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();

        if (para->GetAttributes().HasParagraphStyleName() && para->GetAttributes().GetParagraphStyleName().Matches(headingPattern) &&
            para->GetAttributes().HasOutlineLevel() && para->GetAttributes().HasListStyleName() &&
            (para->GetAttributes().GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER|wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)))
        {
            wxString listStyleName = para->GetAttributes().GetListStyleName();
            para->GetAttributes().SetListStyleName(wxEmptyString);
            para->GetAttributes().SetFlags(para->GetAttributes().GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);
            // Outline is zero-based
            int level = para->GetAttributes().GetOutlineLevel();

            changes ++;

            if (level >= 0 && level < 10)
            {
                if (outlineStatus[level] == 0)
                {
                    wxString actualParagraphStyle(para->GetAttributes().GetParagraphStyleName());
                    if (wxAutomaticStylesHelper::IsAutomaticStyle(actualParagraphStyle))
                    {
                        wxRichTextParagraphStyleDefinition* paraDef = sheet->FindParagraphStyle(actualParagraphStyle);
                        if (paraDef && !paraDef->GetBaseStyle().IsEmpty())
                            actualParagraphStyle = paraDef->GetBaseStyle();
                    }

                    wxRichTextListStyleDefinition* listDef = sheet->FindListStyle(listStyleName);
                    if (listDef)
                    {
                        outlineStyle.GetItems()[level].m_paragraphStyle = actualParagraphStyle;

                        wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(level);
                        // In Word, if the paragraph style defined in the list doesn't match the heading style,
                        // then we're not auto-numbering this heading, so set the bullet style to none
                        // to indicate we shouldn't enable numbering.
                        if (levelAttr && levelAttr->HasParagraphStyleName() && levelAttr->GetParagraphStyleName() != actualParagraphStyle)
                        {
                            outlineStyle.GetItems()[level].m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_NONE;
                        }
                        else if (levelAttr && levelAttr->HasBulletStyle())
                        {
                            outlineStyle.GetItems()[level].m_numberingStyle = levelAttr->GetBulletStyle();
                        }
                        else
                            outlineStyle.GetItems()[level].m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_PERIOD;
                    }

                    // Done this level, save time by not doing again.
                    outlineStatus[level] = 1;
                }
            }
        }

        it.NextParagraph();
    }

    wxRichTextIterator it2(& buffer);
    it2.FirstObject();
    while (it2.HasObject())
    {
        wxRichTextObject* obj = it2.GetCurrentObject();
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subCount = ConvertHeadingsToOutlineHelper(sheet, objBuffer, headingPattern, outlineStatus, extraStyles);
            changes += subCount;
            if (subCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }
        }

        it2.NextObject();
    }

    return changes;
}

// Deduce outline enabled/disabled status by whether any outline element is enabled
bool wxRichTextReferenceUtilities::IsOutlineEnabled(wxRichTextOutlineStyle& outline)
{
    size_t i;
    for (i = 0; i < outline.GetItems().GetCount(); i++)
    {
        wxRichTextOutlineStyleItem& item = outline.GetItems()[i];
        if (item.m_numberingStyle != wxTEXT_ATTR_BULLET_STYLE_NONE)
            return true;
    }
    return false;
}

#endif
    // wxHAVE_RICHTEXT2
