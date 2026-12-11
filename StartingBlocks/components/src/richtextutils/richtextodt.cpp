/////////////////////////////////////////////////////////////////////////////
// Name:        richtextodt.cpp
// Purpose:     OpenDocument Writer I/O for wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-27
// RCS-ID:      $Id: richtextodt.cpp,v 1.6 2007/11/03 20:18:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if wxUSE_RICHTEXT

#include "wx/arrimpl.cpp"
#include "wx/paper.h"
#include "wx/richtext/richtextstyles.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtexthtml_adv.h"

#include "richtextutils/richtextodt.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"
#include "epubutils/epub_utils.h"

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/zipstrm.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

// Writing outline level for normal paragraphs causes RTF/DOC export problems
// (spurious indentation) and doesn't seem to perform a useful function in OO anyway,
// so don't write the outline number. However, we still use the outline number
// internally to denote headings.
// JACS: 2011-08-03 - experimentally enabling but the default is not to process it.
#define wxODT_WRITE_OUTLINES 1

#include "richtextutils/richtextautostyles.h"

#if wxRICHTEXT_ODT_HANDLER_HANDLE_SPECIAL_OBJECTS
#include "richtextutils/richtextspecial.h"
#endif

WX_DEFINE_OBJARRAY(wxRichTextODTImageInfoArray)

#include "uiutils/progressnotifier.h"

IMPLEMENT_DYNAMIC_CLASS(wxRichTextODTHandler, wxRichTextFileHandler)

static wxString wxToCLocale(const wxString& str)
{
    wxString str2(str);
    str2.Replace(wxT(","), wxT("."));
    return str2;
}

#ifdef wxHAVE_RICHTEXT2
static double wxRichTextODTHandlerDimToCm(wxRichTextODTHandler& handler, const wxTextAttrDimension& dim)
{
    double v = 0.0;
    if (dim.IsValid())
    {
        if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
            v = handler.PixelsToCm(dim.GetValue());
        else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
            v = double(dim.GetValue()) / 100.0;
        else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_POINTS)
            // 1 pt = 1/72 of an inch
            v = double(dim.GetValue()) * 2.54 / 72.0;
        else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
            v = double(dim.GetValue()) * 2.54 / 7200.0;
    }
    return v;
}
#endif

int wxRichTextODTHandler::sm_fileCounter = 1;
int wxRichTextODTHandler::sm_objectCounter = 1;
wxArrayString wxRichTextODTHandler::sm_automaticStyles;
bool wxRichTextODTHandler::sm_imageSharing = false;
wxRichTextODTImageInfoArray wxRichTextODTHandler::sm_imageInfo;
wxRichTextODTStringHashMap* wxRichTextODTHandler::sm_abbreviatedStyleHashMap;
int wxRichTextODTHandler::sm_styleSheetOptimizationOptions = 0;

wxRichTextODTHandler::wxRichTextODTHandler(const wxString& name, const wxString& ext, int type)
    : wxRichTextFileHandler(name, ext, type), m_buffer(NULL), m_inTable(false)
{
#if wxRICHTEXT_ODT_HANDLER_HANDLE_SPECIAL_OBJECTS
    m_specialObjectTemplates = NULL;
#endif
    m_maxImageWidth = -1;
    m_maxImageHeight = -1;
    m_maxImageWidthPercentage = false;
    m_maxImageWidthForOptimization = 800;
    m_optimizeImagesForWord = false;
    m_progressNotifier = NULL;
    m_flattenImages = false;
    m_jpegImageQuality = 80;
    m_imageDPI = 0;
    m_recompressJPEGImages = false;
    m_convertGIFImagesToPNG = false;
    m_useSpecifiedImageFilenames = false;
    m_useSVGImages = true;
    m_textSizeAdjustment = 0;
    m_orphans = -1;
    m_widows = -1;

    m_allowedAttributes = wxTEXT_ATTR_ALL;
    m_allowRelativePositions = true;
    m_dpi = 96;
    sm_objectCounter = 1;
    m_addBlankParagraphs = true;
    m_avoidBreaksInTables = false;
    m_estimateTableColumnWidths = false;

    m_footnoteMode = FootnoteMode_Footnotes;

    m_softHyphenationTable = NULL;
    m_abbreviationTable = NULL;
    m_guillemetMode = GuillemetMode_None;
}

/// Can we handle this filename (if using files)? By default, checks the extension.
bool wxRichTextODTHandler::CanHandle(const wxString& filename) const
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    return (ext.Lower() == wxT("odt"));
}

/// Save ODT file
/// Note: not virtual in 2.8, so we must use wxRichTextODTHandler directly
bool wxRichTextODTHandler::SaveFile(wxRichTextBuffer *buffer, const wxString& filename)
{
    wxString rootDir = FileUtilities::GetTempDirectory();
    if (!wxDirExists(rootDir))
    {
        if (GetProgress())
            GetProgress()->Hide();

        wxLogError(_("Sorry, could not find a temporary directory for writing ODT file."));
        return false;
    }
    
    //wxString encoding = wxT("UTF-8");
    //wxCSConv conv(encoding);
    
    wxString tmpDir = rootDir + wxFILE_SEP_PATH + wxT("odtfile");
    wxString metaDir = tmpDir + wxFILE_SEP_PATH + wxT("META-INF");
    wxString pictureDir = tmpDir + wxFILE_SEP_PATH + wxT("Pictures");
    wxString manifestFile = metaDir + wxFILE_SEP_PATH + wxT("manifest.xml");
    wxString contentFile = tmpDir + wxFILE_SEP_PATH + wxT("content.xml");
    wxString metaFile = tmpDir + wxFILE_SEP_PATH + wxT("meta.xml");
    wxString settingsFile = tmpDir + wxFILE_SEP_PATH + wxT("settings.xml");
    wxString stylesFile = tmpDir + wxFILE_SEP_PATH + wxT("styles.xml");
    wxString mimetypeFile = tmpDir + wxFILE_SEP_PATH + wxT("mimetype");
    
    if (!wxDirExists(tmpDir))
    {
        bool success = wxMkdir(tmpDir) ;
        wxASSERT( success );
        wxUnusedVar(success);
    }
    if (!wxDirExists(metaDir))
    {
        bool success = wxMkdir(metaDir) ;
        wxASSERT( success );
        wxUnusedVar(success);
    }
    if (!wxDirExists(pictureDir))
    {
        bool success = wxMkdir(pictureDir) ;
        wxASSERT( success );
        wxUnusedVar(success);
    }
    
    if (m_properties.m_generator.IsEmpty())
        m_properties.m_generator = wxT("wxWidgets");
    
    CreateManifestXml(manifestFile);
    // Causes corruption message in LibreOffice
    // 2020-05-23: reinstating for SoftOffice. Corruption was probably something else - or maybe
    // related to compression.
    CreateMimetypeFile(mimetypeFile);

    CreateMetaXml(metaFile, m_properties);

    CreateSettingsXml(settingsFile);

    {
        wxFileOutputStream stream(contentFile);
        
        if (!SaveFile(buffer, stream))
            return false; // TODO: clean up files and directories        
    }
    
    WriteStyles(stylesFile, buffer->GetStyleSheet(), GetDocumentProperties());
    
    // Zip them up into a single file
    
    wxSetWorkingDirectory(tmpDir);
    
    wxArrayString imageFilesToRemove;
    
    // Using built in wxWidgets archive classes
    wxArrayString filesToZipList, archiveNames;

    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("mimetype"));
    archiveNames.Add(wxT("mimetype"));
    
    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("content.xml"));
    archiveNames.Add(wxT("content.xml"));
    
    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("meta.xml"));
    archiveNames.Add(wxT("meta.xml"));
    
    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("settings.xml"));
    archiveNames.Add(wxT("settings.xml"));
    
    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("styles.xml"));
    archiveNames.Add(wxT("styles.xml"));
    
    filesToZipList.Add(tmpDir + wxFILE_SEP_PATH + wxT("META-INF") + wxFILE_SEP_PATH + wxT("manifest.xml"));
    archiveNames.Add(wxT("META-INF/manifest.xml"));

    // Process the images that have been added during translation of the rich text buffer
    size_t i;
    for (i = 0; i < GetTemporaryImageLocations().GetCount(); i++)
    {
        wxString f = GetTemporaryImageLocations()[i];
        filesToZipList.Add(f);
        imageFilesToRemove.Add(f);
        
        wxString relativePath = wxT("Pictures/") + wxFileNameFromPath(f);
        archiveNames.Add(relativePath);            
    }

    // Process any embedded objects (e.g. MathML)
    wxArrayString foldersToRemove;
    for (i = 0; i < m_embeddedObjectLocations.GetCount(); i++)
    {
        wxString f = m_embeddedObjectLocations[i];
        wxString fName = m_embeddedObjectNames[i];
        filesToZipList.Add(f);
        imageFilesToRemove.Add(f);
        foldersToRemove.Add(wxPathOnly(f));
        
        archiveNames.Add(fName);            
    }
    
    bool success = CreateZipArchive(filename, filesToZipList, archiveNames);
    
    // Now delete the files and directories created
    wxRemoveFile(manifestFile);
    wxRemoveFile(contentFile);
    wxRemoveFile(metaFile);
    wxRemoveFile(settingsFile);
    wxRemoveFile(stylesFile);
    
    for (i = 0; i < imageFilesToRemove.GetCount(); i++)
    {
        wxRemoveFile(tmpDir + wxFILE_SEP_PATH + imageFilesToRemove[i]);
    }
    
    for (i = 0; i < foldersToRemove.GetCount(); i++)
    {
        wxRmdir(foldersToRemove[i]);
    }

    //wxSetWorkingDirectory(wxGetApp().GetAppDir());
    
    wxRmdir(metaDir);
    wxRmdir(tmpDir);
    wxRmdir(pictureDir);
    
    if (!success)
    {
        if (GetProgress())
            GetProgress()->Hide();

        wxLogError(_("Could not write to OpenDocument file."));
        return false;
    }

    return true;
}


#if wxUSE_STREAMS
bool wxRichTextODTHandler::DoLoadFile(wxRichTextBuffer *WXUNUSED(buffer), wxInputStream& WXUNUSED(stream))
{
    return false;
}

bool wxRichTextODTHandler::DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream)
{
    if (!Notify(_("Writing ODT file")))
        return false;

    m_buffer = buffer;

    Reset();

    if (buffer->GetStyleSheet())
    {
        // Paragraph spacing only gets inherited properly if both are specified, so fix
        // the style sheet.
        RichTextUtilities::FixStyleSheetForODTInheritance(buffer->GetStyleSheet());
    }

    wxTextOutputStream str(stream, wxEOL_UNIX);

    wxRichTextODTContainerContext containerContext;

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextDrawingContext context(buffer);
    context.EnableVirtualAttributes(false);
    buffer->Defragment(context);
#else
    buffer->Defragment();
#endif
    buffer->UpdateRanges();

    OutputContainer(buffer, buffer, str, containerContext);

    str << wxT("\n");

    m_buffer = NULL;

    return true;
}

/// Output the contents of the buffer
bool wxRichTextODTHandler::OutputContainer(wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox* container, wxTextOutputStream& str, wxRichTextODTContainerContext& containerContext, bool noParaTags)
{
    // Make sure there are no unnamed styles in the buffer
    wxAutomaticStylesHelper helper(container);
    helper.SetBuffer(buffer); // in case couldn't be deduced from container
    helper.EnsureStylesAreNamed();

    wxTextAttrEx currentParaStyle = buffer ? buffer->GetAttributes() : container->GetAttributes();
    wxTextAttrEx currentCharStyle = buffer ? buffer->GetAttributes() : container->GetAttributes();

    int paragraphCount = 1;

    wxRichTextObjectList::compatibility_iterator node = container->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* thisPara = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        wxASSERT (thisPara != NULL);

        if (thisPara && thisPara->GetAttributes().GetParagraphStyleName() != wxT("HTML"))
        {
#ifdef __WXDEBUG__
            if (!thisPara->GetParent())
            {
                int j = 0;
                j ++;
            }
#endif

            // Some objects must be emitted without a paragraph tag, such as tables.
            // So we need to emit content before and after this kind of object as separate paragraphs.
            // Make a list of paragraph and other objects, and flatten the hierarchy if necessary.
            // Eliminate empty paragraphs.

            wxList flattenedObjectList;
            wxList processedObjects;
            wxList paragraphsToDelete; // In the course of flattening, we may create temporary paragraphs.

            FlattenParagraph(thisPara, flattenedObjectList, paragraphsToDelete);

            wxList::compatibility_iterator node3 = flattenedObjectList.GetFirst();
            while (node3)
            {
                wxRichTextObject* paraOrObject = (wxRichTextObject*) node3->GetData();
                wxRichTextParagraph* para = wxDynamicCast(paraOrObject, wxRichTextParagraph);

#ifdef wxHAVE_RICHTEXT2
                wxRichTextTable* table = wxDynamicCast(paraOrObject, wxRichTextTable);
                if (table)
                {
                    wxRichTextODTContainerContext tableContext;

                    // Close list if there's one open, since it's not valid to have a table within a list (strangely).
                    if (!containerContext.m_currentListStyle.IsEmpty() && (containerContext.m_currentListLevel >= 0))
                        containerContext.CloseListLevels(this, str, containerContext.m_currentListLevel, -1);

                    OutputTable(buffer, table, str, tableContext);
                    processedObjects.Append(paraOrObject);
                }
                else
#endif

                if (para)
                {
                    bool suppressParaTags = ShouldOmitParagraphTags(para) || noParaTags;

                    wxTextAttrEx paraStyle(para->GetCombinedAttributes());

                    if (!suppressParaTags)
                        BeginParagraphFormatting(para, currentParaStyle, paraStyle, str, containerContext);
#if 0
                    if (!Notify(wxString::Format(_("Processing paragraph %d"), paragraphCount)))
                        return false;
#endif
#ifdef wxHAVE_RICHTEXT2
                    // Treat an object id as another bookmark
                    wxString paraPropId = para->GetProperties().GetPropertyString(wxT("Id"));
                    if (!paraPropId.IsEmpty() && !suppressParaTags) // no bookmarks outside paragraphs
                    {
                        // Will be terminated at the end of the paragraph
                        BeginBookmark(paraPropId, str);
                    }
#endif

                    paragraphCount ++;

                    wxRichTextObjectList::compatibility_iterator node2 = para->GetChildren().GetFirst();
                    while (node2)
                    {
                        wxRichTextObject* obj = node2->GetData();
                        bool ignoreThisObject = false;

                        //if (!ignoreThisObject && !processedObjects.Find(obj))
                        if (!processedObjects.Find(obj))
                        {
#ifdef wxHAVE_RICHTEXT2
                            // Treat an object id as another bookmark
                            wxString propId = obj->GetProperties().GetPropertyString(wxT("Id"));
                            if (!propId.IsEmpty() && !suppressParaTags)
                            {
                                BeginBookmark(propId, str);
                                EndBookmark(str);
                            }
#endif

                            wxString url;
#ifdef wxHAVE_RICHTEXT2
                            // JACS: why would we not get the URL in this case? Reverting.
                            //if (!obj->IsKindOf(CLASSINFO(wxRichTextField)))
                            if (!wxRichTextSpecialObject::IsXRef(obj))
#endif
                                url = wxRichTextSpecialObject::GetActualURL(obj);

                            if (!url.IsEmpty() && !suppressParaTags)
                            {
                                wxRichTextURLParser urlParser(url);
                                if (urlParser.HasBookmark())
                                {
                                    wxString bookmark = urlParser.GetBookmark();
                                    if (!bookmark.IsEmpty())
                                    {
                                        BeginBookmark(bookmark, str);
                                    }
                                }
                                else
                                {
                                    // A URL not a bookmark, but we might need to end the current bookmark.
                                    EndBookmark(str);
                                }
                            }
                            else
                            {
                                // No URL: see if we need to end one
                                EndBookmark(str);
                            }

                            HandleSpecialObject(obj, buffer, container, str, containerContext, ignoreThisObject);

                            if (!ignoreThisObject)
                            {
                                wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
                                if (textObj /* && textObj->GetRange().GetLength() > 0 && !textObj->IsEmpty() */)
                                {
                                    wxString text = textObj->GetText();
                                    wxTextAttrEx charStyle(para->GetCombinedAttributes(obj->GetAttributes()));

                                    if (!text.IsEmpty() || textObj->GetAttributes().HasURL())
                                        ProcessText(textObj, text, currentCharStyle, charStyle, paraStyle, str);
                                }

                                wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
                                if (image && (!image->IsEmpty() || image->GetImageBlock().GetData()))
                                {
                                    BeginURL(image, str);

                                    bool haveWrittenImage = false;
                                    // This code now removed because it erroneously writes the same values for 2 images with the
                                    // same name. Now we only refrain from writing the actual image data.
#if 0
                                    if (GetUseSpecifiedImageFilenames())
                                    {
                                        // Check if we already have an image with this exact name - use this one
#ifndef wxHAVE_RICHTEXT2
                                        if (wxRichTextSpecialObject::IsSpecialObject(image))
#endif
                                        {
                                            wxRichTextImageInfo imageInfo(image);
                                            int zIndex = -1;
#ifdef wxHAVE_RICHTEXT2
                                            if (image->GetProperties().HasProperty(wxT("ZIndex")))
                                                zIndex = image->GetProperties().GetPropertyLong(wxT("ZIndex"));
#endif

                                            wxString graphicName = imageInfo.m_name;
                                            if (!graphicName.IsEmpty())
                                            {
                                                int idx = FindImageInfo(graphicName);
                                                if (idx != -1)
                                                {
                                                    const wxRichTextODTImageInfo& info = sm_imageInfo[idx];
                                                    AddImage(str, imageInfo, info.m_styleName, graphicName, info.m_url, info.m_svgUrl, wxEmptyString, info.m_widthCm, info.m_heightCm,
                                                        info.m_relativeWidth, info.m_relativeHeight
#ifdef wxHAVE_RICHTEXT2
                                                        , & image->GetAttributes(), zIndex
#endif
														);
                                                    haveWrittenImage = true;
                                                }
                                            }
                                        }
                                    }
#endif

                                    if (!haveWrittenImage)
                                    {
                                        bool writeActualImage = true;
                                        if (GetUseSpecifiedImageFilenames())
                                        {
                                            // Check if we already have an image with this exact name - use this one
#ifndef wxHAVE_RICHTEXT2
                                            if (wxRichTextSpecialObject::IsSpecialObject(image))
#endif
                                            {
                                                wxRichTextImageInfo imageInfo(image);
                                                wxString graphicName = imageInfo.m_name;
                                                if (!graphicName.IsEmpty())
                                                {
                                                    int idx = FindImageInfo(graphicName);
                                                    if (idx != -1)
                                                    {
                                                        writeActualImage = false;
                                                    }
                                                }
                                            }
                                        }

                                        if (WriteImage(str, image, buffer->GetStyleSheet(), writeActualImage))
                                        {
                                        }
                                    }

                                    EndURL(image, str);
                                }
                            }
#ifdef wxHAVE_RICHTEXT2
                            wxRichTextBox* textBox = wxDynamicCast(obj, wxRichTextBox);
                            if (textBox && (textBox->GetClassInfo() == CLASSINFO(wxRichTextBox)))
                            {
                                wxRichTextODTContainerContext textBoxContext;
                                OutputTextBox(buffer, textBox, str, textBoxContext);
                            }
#endif

                        } // already processed
                        
                        processedObjects.Append(obj);

                        node2 = node2->GetNext();
                    }

                    // End bookmark, if any
                    if (!suppressParaTags)
                        EndBookmark(str);

                    if (!suppressParaTags)
                        EndParagraphFormatting(para, currentParaStyle, paraStyle, str, containerContext);

                    str << wxT("\n");                    
                }

                node3 = node3->GetNext(); // running through the possibly flattened list of objects
            }

            wxList::compatibility_iterator np = paragraphsToDelete.GetFirst();
            while (np)
            {
                wxRichTextParagraph* p = (wxRichTextParagraph*) np->GetData();
                delete p;
                np = np->GetNext();
            }

        }
        node = node->GetNext();
    }

    // Close list
    if (!containerContext.m_currentListStyle.IsEmpty() && (containerContext.m_currentListLevel >= 0))
        containerContext.CloseListLevels(this, str, containerContext.m_currentListLevel, -1);
    
    return true;
}

bool wxRichTextODTHandler::FlattenParagraph(wxRichTextParagraph* para, wxList& flattenedObjectList, wxList& paragraphsToDelete)
{
#ifdef wxHAVE_RICHTEXT2
    bool mustFlatten = false;
    wxRichTextObject* onlyObjectToAppend = NULL; // If we know we're the only object, just append

    // First check if we should flatten this paragraph.
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);

        if (table)
        {
            if ((table->GetRange().GetStart() == para->GetRange().GetStart()) && (table->GetRange().GetEnd() == para->GetRange().GetEnd()-1))
            {
                onlyObjectToAppend = table;
            }
            else
            {
                mustFlatten = true;
            }
            break;
        }

        node = node->GetNext();
    }    

    if (onlyObjectToAppend)
    {
        flattenedObjectList.Append(onlyObjectToAppend);
    }
    else if (mustFlatten)
    {
        wxRichTextParagraph* currentParaWithRemovedObjects = NULL;
        
        node = para->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* obj = node->GetData();
            wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);

            if (table)
            {
                if (currentParaWithRemovedObjects)
                {
                    long start = 0;
                    long end;
                    currentParaWithRemovedObjects->CalculateRange(start, end);
                    if (end == start)
                    {
                        // Only one object in the paragraph so no need to
                        // keep track of any remaining objects in the paragraph, which requires
                        // a new paragraph object.
                        delete currentParaWithRemovedObjects;
                        currentParaWithRemovedObjects = NULL;
                    }
                    else
                    {
                        // Put the paragraph with objects gathered so far in the list,
                        // record that we must delete this paragraph later,
                        // and reset the current para pointer.
                        flattenedObjectList.Append(currentParaWithRemovedObjects);
                        paragraphsToDelete.Append(currentParaWithRemovedObjects);
                        currentParaWithRemovedObjects = NULL;
                    }
                }

                flattenedObjectList.Append(table);
            }
            else
            {
                if (!currentParaWithRemovedObjects)
                {
                    currentParaWithRemovedObjects = new wxRichTextParagraph;
                    currentParaWithRemovedObjects->GetAttributes() = para->GetAttributes();
                }
                currentParaWithRemovedObjects->AppendChild(obj->Clone());
            }

            node = node->GetNext();
        }

        // Add remaining chunk, if any.
        
        if (currentParaWithRemovedObjects)
        {
            long start = 0;
            long end;
            currentParaWithRemovedObjects->CalculateRange(start, end);
            if (end == start)
            {
                delete currentParaWithRemovedObjects;
                currentParaWithRemovedObjects = NULL;
            }
            else
            {
                flattenedObjectList.Append(currentParaWithRemovedObjects);
                paragraphsToDelete.Append(currentParaWithRemovedObjects);
                currentParaWithRemovedObjects = NULL;
            }
        }
    }
    else
    {
        flattenedObjectList.Append(para);
    }

#else
    flattenedObjectList.Append(para);
#endif

    return true;
}

bool wxRichTextODTHandler::HandleSpecialObject(wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox* container,
        wxTextOutputStream& str, wxRichTextODTContainerContext& context, bool& ignoreThisObject)
{
#if wxRICHTEXT_ODT_HANDLER_HANDLE_SPECIAL_OBJECTS
    if (wxRichTextSpecialObject::IsSpecialObject(obj) && obj->GetRange().GetLength() > 0)
    {
        // Process special object
        if (GetSpecialObjectTemplates())
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.IsValid())
            {
                if (specialObject.FindAndApplyTemplate(GetSpecialObjectTemplates()) && specialObject.GetTemplate())
                {
                    int parseBehaviour = specialObject.GetTemplate()->GetParseBehaviour(specialObject, obj, wxRichTextSpecialObjectTemplate::Format_ODT);
                    if (specialObject.GetTemplate()->CanGenerateODT(specialObject, obj))
                    {
                        wxString styleName = obj->GetAttributes().GetCharacterStyleName();

                        if (!styleName.IsEmpty() && specialObject.GetTemplate()->CanApplyOwnAttributes(obj))
                            str << wxT("<text:span text:style-name=\"") << GetODTStyleName(styleName) << wxT("\">");

                        if (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_ProvideBuffer)
                        {
                            // Provide recursion into an object's children
                            wxRichTextBuffer localContainer;
                            localContainer.SetStyleSheet(buffer->GetStyleSheet());
                            str << specialObject.GetTemplate()->GenerateODTStart(specialObject, obj, 0, & localContainer, this);
                            if (localContainer.GetChildCount() > 0)
                            {
                                if (!localContainer.GetStyleSheet())
                                    localContainer.SetStyleSheet(buffer->GetStyleSheet());

                                bool noParaTags = (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_NoBufferParagraphs) != 0;

                                wxRichTextODTContainerContext containerContext2;
                                OutputContainer(buffer, & localContainer, str, containerContext2, noParaTags);

                                localContainer.SetStyleSheet(NULL);
                            }
                        }
                        else
                        {
                            str << specialObject.GetTemplate()->GenerateODTStart(specialObject, obj, 0, buffer, this);
                        }

                        str << specialObject.GetTemplate()->GenerateODTEnd(specialObject, obj, 0);

                        if (!styleName.IsEmpty() && specialObject.GetTemplate()->CanApplyOwnAttributes(obj))
                            str << wxT("</text:span>");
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
    return true;
}

// See if we should omit paragraph beginning and end
// because a special object wants to be on its own.
bool wxRichTextODTHandler::ShouldOmitParagraphTags(wxRichTextCompositeObject* para)
{
#if wxRICHTEXT_ODT_HANDLER_HANDLE_SPECIAL_OBJECTS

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
        if (obj && obj->GetRange().GetLength() > 0 && (!obj->IsEmpty() || imageObj))
            nonEmptyObjectCount ++;

        if (obj && obj->GetRange().GetLength() > 0 && wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.IsValid())
            {
                if (GetSpecialObjectTemplates())
                {
                    wxRichTextSpecialObjectTemplate* templ = GetSpecialObjectTemplates()->FindObjectTemplate(specialObject.GetName());
                    if (templ &&
                        (wxRichTextSpecialObjectTemplate::Parse_NoParagraph & templ->GetParseBehaviour(specialObject, obj, wxRichTextSpecialObjectTemplate::Format_ODT)))
                    {
                        shouldOmit = true;
                    }
                }
            }
        }
        
        node2 = node2->GetNext();
    }

    // Only non-empty object should be the special one
    return shouldOmit && (nonEmptyObjectCount == 1);
#endif
    return false;
}

void wxRichTextODTHandler::ProcessText(wxRichTextObject* obj, const wxString& text1, const wxTextAttrEx& currentCharStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& str)
{
    BeginCharacterFormatting(obj, currentCharStyle, charStyle, paraStyle, str);
    
    wxString text = ProcessContent(text1);
    
    wxString toReplace = wxRichTextLineBreakChar;
    text.Replace(toReplace, wxT("<text:line-break/>"));
    text.Replace(wxT("\t"), wxT("<text:tab/>"));
    
    str << text;
    
    EndCharacterFormatting(obj, currentCharStyle, charStyle, paraStyle, str);
}

void wxRichTextODTHandler::BeginCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream)
{
    BeginURL(obj, stream);

    wxString styleName = thisStyle.GetCharacterStyleName();

    if (!styleName.IsEmpty())
        stream << wxT("<text:span text:style-name=\"") << GetODTStyleName(styleName) << wxT("\">");

    // TODO: if there is no style name, we should find/create an automatic character style. E.g. Current + Italic
#if 0
    else
    {
        if (thisStyle.GetFont().GetWeight() == wxBOLD && paraStyle.GetFont().GetWeight() != wxBOLD)
            stream << wxT("<text:span text:style-name=\"AutoBold\">");
        
        if (thisStyle.GetFont().GetStyle() == wxITALIC && paraStyle.GetFont().GetStyle() != wxITALIC)
            stream << wxT("<text:span text:style-name=\"AutoItalic\">");
        
        if (thisStyle.GetFont().GetUnderlined() && !paraStyle.GetFont().GetUnderlined())
            stream << wxT("<text:span text:style-name=\"AutoUnderline\">");
    }
#endif
}

void wxRichTextODTHandler::EndCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream)
{
    wxString styleName = thisStyle.GetCharacterStyleName();

    if (!styleName.IsEmpty())
        stream << wxT("</text:span>");
#if 0
    else
    {
        if (thisStyle.GetFont().GetUnderlined() && !paraStyle.GetFont().GetUnderlined())
            stream << wxT("</text:span>");
        
        if (thisStyle.GetFont().GetStyle() == wxITALIC && paraStyle.GetFont().GetStyle() != wxITALIC)
            stream << wxT("</text:span>");
        
        if (thisStyle.GetFont().GetWeight() == wxBOLD && paraStyle.GetFont().GetWeight() != wxBOLD)
            stream << wxT("</text:span>");
    }    
#endif

    EndURL(obj, stream);
}

// Start outputting a bookmark
void wxRichTextODTHandler::BeginBookmark(const wxString& bookmark, wxTextOutputStream& stream)
{
    if (!bookmark.IsEmpty())
    {
        // End any current bookmark that isn't this one
        if (!m_currentBookmarkName.IsEmpty() && m_currentBookmarkName != bookmark)
        {
            EndBookmark(stream);
        }

        if (m_currentBookmarkName != bookmark && m_bookmarks.Index(bookmark) == wxNOT_FOUND)
        {
            m_bookmarks.Add(bookmark);
            m_currentBookmarkName = bookmark;

            wxString id = m_currentBookmarkName;
            wxMakeBookmarkValid(id);

            stream << wxT("<text:bookmark-start text:name=\"") << id << wxT("\"/>");
        }
    }    
}

// End a bookmark, if there is one
void wxRichTextODTHandler::EndBookmark(wxTextOutputStream& stream)
{
    if (!m_currentBookmarkName.IsEmpty())
    {
        wxString id = m_currentBookmarkName;
        wxMakeBookmarkValid(id);

        stream << wxT("<text:bookmark-end text:name=\"") << id << wxT("\"/>");
        m_currentBookmarkName = wxEmptyString;
    }
}

/// Begin URL formatting
void wxRichTextODTHandler::BeginURL(wxRichTextObject* obj, wxTextOutputStream& stream)
{
    wxString url = wxRichTextSpecialObject::GetActualURL(obj);
    if (!url.IsEmpty())
    {
        wxRichTextURLParser urlParser(url);

        if (urlParser.HasURL())
        {
            url = urlParser.GetURL();

            int idx = url.Find(wxT("href=\""));
            if (idx != wxNOT_FOUND)
            {
                // Extract just the link from this advanced URL specification
                url = url.Mid(idx + 6);
                url = url.BeforeFirst(wxT('"'));
            }
            else
                url = NormalizeText(url, false /* no line break */);
            // Word doesn't like preceding or trailing spaces
            url.Trim(true); url.Trim(false);
            stream << wxT("<text:a xlink:type=\"simple\" xlink:href=\"") << url << wxT("\">");
        }
    }
}

/// End URL formatting
void wxRichTextODTHandler::EndURL(wxRichTextObject* obj, wxTextOutputStream& stream)
{
    wxString url = wxRichTextSpecialObject::GetActualURL(obj);
    if (!url.IsEmpty())
    {
        wxRichTextURLParser urlParser(url);

        if (urlParser.HasURL())
            stream << wxT("</text:a>");
    }
}

/// Begin paragraph formatting
void wxRichTextODTHandler::BeginParagraphFormatting(wxRichTextObject* obj, const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
                                                    wxRichTextODTContainerContext& containerContext)
{
    wxString styleName = thisStyle.GetParagraphStyleName();
    if (styleName.IsEmpty())
        styleName = wxT("Normal");

    bool createdAutoStyle = false;
    wxRichTextStyleSheet* styleSheet = NULL;
    if (obj->GetBuffer())
        styleSheet = obj->GetBuffer()->GetStyleSheet();
    else if (m_buffer)
        styleSheet = m_buffer->GetStyleSheet();


#ifdef wxHAVE_RICHTEXT2
    wxString masterPageStyle = obj->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
    int pageStartNumber = -1;
    if (obj->GetProperties().HasProperty(wxT("PageStartNumber")))
        pageStartNumber = (int) obj->GetProperties().GetPropertyLong(wxT("PageStartNumber"));
#endif

    if (thisStyle.HasPageBreak() && GetAddBlankParagraphs())
    {
        // Need to emit a blank paragraph before a page break, or Word doesn't justfiy the final paragraph
        // properly - even if we export from LibreOffice and then open in Word.
        bool havePreviousEmptyPara = false;
        wxRichTextObject* previousPara = RichTextUtilities::GetPreviousSibling(obj);
        if (previousPara && previousPara->GetRange().GetLength() <= 1)
            havePreviousEmptyPara = true;
        if (!havePreviousEmptyPara)
            stream << wxT("<text:p text:style-name=\"Standard\"></text:p>\n");
    }

    if (thisStyle.HasListStyleName())
    {
        int thisLevel = thisStyle.GetOutlineLevel();

        if (containerContext.m_currentListStyle.IsEmpty())
        {
            // Start new list
            containerContext.OpenListLevels(this, stream, thisStyle, thisStyle.GetListStyleName(), -1, thisLevel);
        }
        else if (thisStyle.GetListStyleName() != containerContext.m_currentListStyle)
        {
            // Close list levels and start new one
            if (containerContext.m_currentListLevel >= 0)
                containerContext.CloseListLevels(this, stream, containerContext.m_currentListLevel, -1);
            containerContext.OpenListLevels(this, stream, thisStyle, thisStyle.GetListStyleName(), containerContext.m_currentListLevel, thisLevel);
        }
        else
        {
            // The list style is the same; check if the level changed
            if (thisLevel > containerContext.m_currentListLevel)
            {
                containerContext.OpenListLevels(this, stream, thisStyle, wxEmptyString, containerContext.m_currentListLevel, thisLevel);
            }
            else if (thisLevel < containerContext.m_currentListLevel)
            {
                containerContext.CloseListLevels(this, stream, containerContext.m_currentListLevel, thisLevel);

                stream << wxT("</text:list-item>\n");
                stream << wxT("<text:list-item");
                if (thisStyle.HasBulletNumber() && thisStyle.GetBulletNumber() > 1)
                    stream << wxT(" text:start-value=\"") << wxString::Format(wxT("%d"), thisStyle.GetBulletNumber()) << wxT("\"");

                stream << wxT(">\n");
            }
            else
            {
                // Don't close and open list item if we're a continuation item
#if 1 // def wxHAVE_RICHTEXT2
                if (thisStyle.HasBulletStyle() && (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION))
                {
                    // Do nothing
                }
                else
#endif
                {
                    stream << wxT("</text:list-item>\n");
                    stream << wxT("<text:list-item");
                    if (thisStyle.HasBulletNumber() && thisStyle.GetBulletNumber() > 1)
                        stream << wxT(" text:start-value=\"") << wxString::Format(wxT("%d"), thisStyle.GetBulletNumber()) << wxT("\"");
                    stream << wxT(">\n");
                }
            }

            containerContext.m_currentListLevel = thisLevel;
        }

        containerContext.m_currentListStyle = thisStyle.GetListStyleName();

        // In ODT, a paragraph in a list item must refer to a style that references back to
        // this list style. So, create an auto-style that does that.

        wxRichTextParagraphStyleDefinition* def = NULL;
        if (styleSheet)
            def = styleSheet->FindParagraphStyle(styleName);
        if (def && (def->GetStyle().GetListStyleName() != thisStyle.GetListStyleName()))
        {
            wxRichTextAttr attr;
            wxString parentDef;

            // If it's an auto style, replace the existing auto style. Otherwise,
            // the existing style can be the parent of the new style.
            if (IsAutomaticStyle(styleName))
            {
                parentDef = def->GetBaseStyle();
                attr = def->GetStyle();
                attr.SetParagraphStyleName(wxEmptyString);
            }
            else
            {
                // If the existing style is just an ordinary style, the only style we
                // need in our new auto style is the list style name.
                parentDef = styleName;
            }
            attr.SetListStyleName(thisStyle.GetListStyleName());

            wxAutomaticStylesHelper helper(obj->GetBuffer());

            bool createdNew = false;
            wxRichTextParagraphStyleDefinition* newAutoStyle = NULL;

#ifdef wxHAVE_RICHTEXT2
            if (!masterPageStyle.IsEmpty())
            {
                newAutoStyle = helper.CreateUniqueAutoParagraphStyle(styleSheet,
                    attr, parentDef, wxEmptyString, wxT("Master Page"));
                if (newAutoStyle)
                {
                    newAutoStyle->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyle);

                    if (pageStartNumber > -1)
                        newAutoStyle->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageStartNumber);

                    createdNew = true;
                }
            }
            else if (pageStartNumber > -1)
            {
                // If there is a page number to be associated with the style, we must make sure that our
                // new style is unique and won't be reused by subsequently created auto styles.
                newAutoStyle = helper.CreateUniqueAutoParagraphStyle(styleSheet,
                    attr, parentDef, wxEmptyString, wxT("Start Page Numbering"));
                if (newAutoStyle)
                {
                    newAutoStyle->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageStartNumber);
                    createdNew = true;
                }
            }
            else
#endif
            {
                newAutoStyle = helper.FindOrCreateAutoParagraphStyle(attr, parentDef, createdNew);
            
            }

            // Now we use the name of our new (or found) auto style instead of the current paragraph style
            if (newAutoStyle)
                styleName = newAutoStyle->GetName();

            if (createdNew && !styleName.IsEmpty())
            {
                // Don't notify of style change since these are temporary styles that should be cleaned up later;
                // but save so automatic styles can be deleted later.
                // The app must call PurgeAutomaticStyles after the sheet is written.
                AddAutomaticStyle(styleName);

                createdAutoStyle = true;
            }
        }
    }
    else
    {
        // Close list
        if (!containerContext.m_currentListStyle.IsEmpty())
            containerContext.CloseListLevels(this, stream, containerContext.m_currentListLevel, -1);

        containerContext.m_currentListStyle = wxEmptyString;
    }

    // Need an auto style if we have a page break
    if (!createdAutoStyle &&
        (thisStyle.HasPageBreak()
#ifdef wxHAVE_RICHTEXT2
        || !masterPageStyle.IsEmpty()
        || pageStartNumber > -1
#endif
        ))
    {
        wxRichTextAttr attr;
        wxString parentDef;
        
        wxRichTextParagraphStyleDefinition* def = NULL;
        if (styleSheet)
            def = styleSheet->FindParagraphStyle(styleName);
        if (def && obj->GetBuffer())
        {
            wxAutomaticStylesHelper helper(obj->GetBuffer());            
            bool createdNew = false;
            wxRichTextParagraphStyleDefinition* newAutoStyle = NULL;

            // If it's an auto style, replace the existing auto style. Otherwise,
            // the existing style can be the parent of the new style.
            if (IsAutomaticStyle(styleName))
            {
                parentDef = def->GetBaseStyle();
                attr = def->GetStyle();
                attr.SetParagraphStyleName(wxEmptyString);
            }
            else
            {
                // If the existing style is just an ordinary style, the only style we
                // need in our new auto style is the current style name.
                parentDef = styleName;
            }

            if (thisStyle.HasPageBreak())
                attr.SetPageBreak();

            if (thisStyle.HasListStyleName())
                attr.SetListStyleName(thisStyle.GetListStyleName());
            
#ifdef wxHAVE_RICHTEXT2
            if (!masterPageStyle.IsEmpty())
            {
                // If there is a master style to be associated with the style, we must make sure that our
                // new style is unique and won't be reused by subsequently created auto styles.
                newAutoStyle = helper.CreateUniqueAutoParagraphStyle(obj->GetBuffer()->GetStyleSheet(),
                    attr, parentDef, wxEmptyString, wxT("Master Page"));
                if (newAutoStyle)
                {
                    newAutoStyle->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyle);

                    if (pageStartNumber > -1)
                        newAutoStyle->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageStartNumber);

                    createdNew = true;
                }
            }
            else if (pageStartNumber > -1)
            {
                // If there is a page number to be associated with the style, we must make sure that our
                // new style is unique and won't be reused by subsequently created auto styles.
                newAutoStyle = helper.CreateUniqueAutoParagraphStyle(obj->GetBuffer()->GetStyleSheet(),
                    attr, parentDef, wxEmptyString, wxT("Start Page Numbering"));

                if (newAutoStyle)
                {
                    newAutoStyle->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageStartNumber);
                    createdNew = true;
                }
            }
            else
#endif
            if (thisStyle.HasPageBreak())
            {
                newAutoStyle = helper.FindOrCreateAutoParagraphStyle(attr, parentDef, createdNew);
            }
            
            if (newAutoStyle)
            {
                // Now we use the name of our new (or found) auto style instead of the current paragraph style
                styleName = newAutoStyle->GetName();

                if (createdNew)
                {
                    // Don't notify of style change since these are temporary styles that should be cleaned up later;
                    // but save so automatic styles can be deleted later.
                    // The app must call PurgeAutomaticStyles after the sheet is written.
                    AddAutomaticStyle(styleName);
                }
            }
        }
    }

    wxString textType(wxT("p"));

#if wxODT_WRITE_OUTLINES
    if (GetFlags() & wxRICHTEXT_ODT_HANDLER_USE_OUTLINE)
    {
        //if (thisStyle.HasOutlineLevel() && !thisStyle.HasBulletStyle())
        if (thisStyle.HasOutlineLevel() && !thisStyle.HasListStyleName())
            textType = wxT("h");
    }
#endif

    stream << wxT("<text:") << textType << wxT(" text:style-name=\"") << GetODTStyleName(styleName) << wxT("\"");

#if wxODT_WRITE_OUTLINES
    if (GetFlags() & wxRICHTEXT_ODT_HANDLER_USE_OUTLINE)
    {
        // Write text:outline-level for headers, but not for list items
        if (thisStyle.HasOutlineLevel() && !thisStyle.HasListStyleName())
            stream << wxT(" text:outline-level=\"") << (thisStyle.GetOutlineLevel()+1) << wxT("\"");
    }
#endif

    stream << wxT(">");

}

/// End paragraph formatting
void wxRichTextODTHandler::EndParagraphFormatting(wxRichTextObject* obj, const wxTextAttrEx& WXUNUSED(currentStyle), const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
                                                  wxRichTextODTContainerContext& containerContext)
{
    wxString textType(wxT("p"));

#if wxODT_WRITE_OUTLINES
    if (GetFlags() & wxRICHTEXT_ODT_HANDLER_USE_OUTLINE)
    {
        //if (thisStyle.HasOutlineLevel() && !thisStyle.HasBulletStyle())
        if (thisStyle.HasOutlineLevel() && !thisStyle.HasListStyleName())
            textType = wxT("h");
    }
#endif
    stream << wxT("</text:") << textType << wxT(">\n");
}

/// Close n levels
bool wxRichTextODTContainerContext::CloseListLevels(wxRichTextODTHandler* handler, wxTextOutputStream& stream, int from, int to)
{
    int i;
    for (i = from; i > to; i--)
    {
        stream << wxT("</text:list-item>\n");
        stream << wxT("</text:list>\n");
    }

    m_currentListLevel = to;

    return true;
}

/// Open levels
bool wxRichTextODTContainerContext::OpenListLevels(wxRichTextODTHandler* handler, wxTextOutputStream& stream, const wxRichTextAttr& style, const wxString& listStyle, int from, int to)
{
    int i;
    for (i = from; i < to; i++)
    {
        stream << wxT("<text:list");
        if (i == -1 && !listStyle.IsEmpty())
            stream << wxT(" text:style-name=\"") << handler->GetODTStyleName(listStyle) << wxT("\"");
        stream << wxT(">\n");

        int startValue = 1;
        if (style.HasBulletNumber() && style.GetBulletNumber() > 1)
            startValue = style.GetBulletNumber();

        stream << wxString::Format(wxT("<text:list-item text:start-value=\"%d\">\n"), startValue);
    }

    m_currentListLevel = to;

    return true;
}

bool wxRichTextODTHandler::WriteImage(wxTextOutputStream& stream, wxRichTextImage* imageObj, wxRichTextStyleSheet* sheet, bool writeActualImage)
{
    wxString specifiedGraphicName;
    if (!GetImageDir().IsEmpty())
    {
        if (!Notify(wxString::Format(wxT("Processing image Image%d"), sm_fileCounter)))
            return false;

        wxRichTextImageInfo info;
        wxRichTextAttr attr = imageObj->GetAttributes();
#ifdef wxHAVE_RICHTEXT2
        wxRichTextImageInfo::PropertiesToInfo(imageObj->GetProperties(), info, imageObj);
#endif

        if (wxRichTextSpecialObject::IsSpecialObject(imageObj->GetAttributes().GetURL()))
        {
            wxRichTextSpecialObject obj(imageObj);
            info.CopyFrom(obj);
#ifdef wxHAVE_RICHTEXT2
            wxRichTextImageInfo::ConvertToStandardAttributes(info, attr);
#endif
        }

        wxImage image;
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
        image = imageObj->GetImage();
#endif

        return WriteImage(stream, info, attr, imageObj->GetImageBlock(), image, sheet, imageObj, writeActualImage);
    }
    return false;
}

bool wxRichTextODTHandler::WriteImage(wxTextOutputStream& stream, wxRichTextImageInfo& info, const wxRichTextAttr& attr1, wxRichTextImageBlock& imageBlock, wxImage& image, wxRichTextStyleSheet* sheet, wxRichTextObject* obj, bool writeActualImage)
{
    // Allow attr to be changed
    wxRichTextAttr attr(attr1);

    wxString specifiedGraphicName = info.m_name;

    // Clean up name for use as a file name
    if (!specifiedGraphicName.IsEmpty())
        specifiedGraphicName = FileUtilities::MakeValidFilename(specifiedGraphicName, true /* allow spaces */, true /* allow period */, false /* allow Unicode */);

    wxString graphicName;
    wxString imageUrl;
    wxString imageFilename;
    
    double widthCm = 0.0;
    double heightCm = 0.0;

    int relativeWidth = 0;
    int relativeHeight = 0;

    // Pixel width/height, if any
    int actualWidth = -1;
    int actualHeight = -1;

    wxString imageDir = GetImageDir();
    if (!imageDir.IsEmpty() && (imageBlock.GetData() || image.Ok()))
    {
#if !defined(wxHAVE_RICHTEXT2)
        if (!image.Ok() && imageBlock.GetData())
            imageBlock.Load(image);
        if (image.Ok() && !imageBlock.GetData())
        {
            if (imageBlock.GetImageType() == wxBITMAP_TYPE_ANY || imageBlock.GetImageType() == -1)
                imageBlock.SetImageType(wxBITMAP_TYPE_PNG);

            imageBlock.MakeImageBlock(image, imageBlock.GetImageType());
        }
#endif

        wxString ext(imageBlock.GetExtension());
        int imageFormat = imageBlock.GetImageType();

        bool convertToJPEG = (!info.m_preserveOriginalFormat && (GetFlags() & wxRICHTEXT_ODT_HANDLER_CONVERT_IMAGES_TO_JPEG) &&
            (m_recompressJPEGImages || (imageFormat != wxBITMAP_TYPE_JPEG)));
        bool resizeImage = false;

        bool convertToPNG = false;
        if (imageFormat == wxBITMAP_TYPE_GIF && GetConvertGIFImagesToPNG() && !info.m_preserveOriginalFormat)
        {
            convertToJPEG = false;
            convertToPNG = true;
        }

        wxImage imageToUse;

        if (GetMaxImageWidth() > 0 || GetMaxImageHeight() > 0)
        {
#if defined(wxHAVE_RICHTEXT2)
            wxImage actualImage;
            imageBlock.Load(actualImage);
#else
            wxImage& actualImage = image;
            if (!image.Ok())
                imageBlock.Load(image);
#endif
            if (actualImage.Ok() && (convertToJPEG || convertToPNG || imageFormat != wxBITMAP_TYPE_GIF))
            {
                int newWidth = actualImage.GetWidth();
                int newHeight = actualImage.GetHeight();

                if (GetMaxImageWidthPercentage() && GetMaxImageWidth() > 0)
                {
                    double scale = double(GetMaxImageWidth()) / 100.0;
                    int width = int((scale * actualImage.GetWidth()) + 0.5);
                    int height = int((scale * actualImage.GetHeight()) + 0.5);

                    if ((width < actualImage.GetWidth()) &&
                        (GetMaxImageWidthForOptimization() > 0 && actualImage.GetWidth() <= GetMaxImageWidthForOptimization()))
                    {
                        imageToUse = actualImage.Scale(actualImage.GetWidth()*2, actualImage.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                        imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                    }
                    else
                        imageToUse = actualImage.Scale(width, height, wxIMAGE_QUALITY_HIGH);

                    resizeImage = true;

                    actualWidth = width;
                    actualHeight = height;
                }
                else if (!GetMaxImageWidthPercentage() && ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), newWidth, newHeight))
                {
                    int width = newWidth;
                    int height = newHeight;
                    if ((width < actualImage.GetWidth()) &&
                        (GetMaxImageWidthForOptimization() > 0 && actualImage.GetWidth() <= GetMaxImageWidthForOptimization()))
                    {
                        imageToUse = actualImage.Scale(actualImage.GetWidth()*2, actualImage.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                        imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                    }
                    else
                        imageToUse = actualImage.Scale(width, height, wxIMAGE_QUALITY_HIGH);

                    resizeImage = true;

                    actualWidth = width;
                    actualHeight = height;
                }
            }
        }

        if (convertToJPEG)
        {
#if !defined(wxHAVE_RICHTEXT2)
            if (!image.Ok())
                imageBlock.Load(image);
#endif       
            ext = wxT("jpg");
            imageFormat = wxBITMAP_TYPE_JPEG;
        }
        else if (convertToPNG)
        {
#if !defined(wxHAVE_RICHTEXT2)
            if (!image.Ok())
                imageBlock.Load(image);
#endif       
            ext = wxT("png");
            imageFormat = wxBITMAP_TYPE_PNG;
        }

#if !defined(wxHAVE_RICHTEXT2)
        if (GetFlattenImages() && imageFormat != wxBITMAP_TYPE_JPEG && !image.Ok())
            imageBlock.Load(image);
#endif

        const wxImage *im = NULL;

#if defined(wxHAVE_RICHTEXT2)
        wxImage actualImage;
        imageBlock.Load(actualImage);
#else
        wxImage& actualImage = image;
#endif
        if (imageToUse.Ok())
            im = & imageToUse;
        else
            im = & actualImage;

        // TODO: take image quality into account. We would then need to make a temp
        // copy of the image (if not == imageToUse) in order to set the quality option.
        if (GetUseSpecifiedImageFilenames() && !specifiedGraphicName.IsEmpty())
        {
            wxString stripped = specifiedGraphicName;
            FileUtilities::StripExtension(stripped);
            stripped = GetRootImageName(stripped);
            imageFilename = wxString::Format(wxT("%s/%s.%s"), imageDir.c_str(), stripped.c_str(), ext.c_str());
        }
        else
            imageFilename = wxString::Format(wxT("%s/Image%d.%s"), imageDir.c_str(), sm_fileCounter, ext.c_str());

        // Don't bother loading/processing the image if we want to flatten but the image is not one
        // that needs flattening (JPEG)
        if ((imageFormat != wxBITMAP_TYPE_GIF) && (resizeImage || convertToJPEG || convertToPNG || (GetFlattenImages() && imageFormat != wxBITMAP_TYPE_JPEG && (im->Ok() && (im->HasAlpha() || im->HasMask())))))
        {
            if (im->Ok())
            {
                wxImage newImage = (*im);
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
                    wxColour backgroundColour(*wxWHITE);

                    if (GetFlattenImagesMode().Lower() == wxT("white"))
                        backgroundColour = *wxWHITE;
                    else if (GetFlattenImagesMode().Lower() == wxT("black"))
                        backgroundColour = *wxBLACK;
                    else if (GetFlattenImagesMode().Lower() == wxT("parent") && obj)
                        backgroundColour = RichTextUtilities::GetEffectiveBackgroundColour(obj);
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

                if (writeActualImage)
                    newImage.SaveFile(imageFilename, (wxBitmapType) imageFormat);
            }
        }
        else
        {
            // Just write the original block, faster
            if (writeActualImage)
                imageBlock.Write(imageFilename);
        }

        if (writeActualImage)
            m_imageLocations.Add(imageFilename);

        wxString graphicName = wxFileNameFromPath(imageFilename);
        FileUtilities::StripExtension(graphicName);

        if (!specifiedGraphicName.IsEmpty())
            graphicName = specifiedGraphicName;
        
        imageUrl = wxT("Pictures/") + wxFileNameFromPath(imageFilename);

        if (actualWidth == -1)
            actualWidth = actualImage.GetWidth();
        if (actualHeight == -1)
            actualHeight = actualImage.GetHeight();
        
        widthCm = PixelsToCm(actualWidth);
        heightCm = PixelsToCm(actualHeight);
    }

    if (graphicName.IsEmpty())
    {
        graphicName = wxString::Format(wxT("Graphic%d"), sm_fileCounter);
    }

#ifdef wxHAVE_RICHTEXT2
    // If we have specified the size, use that instead.
    // Assume only one dimension is important since the
    // other can be calculated from it. Actually no.
    if (attr.GetTextBoxAttr().GetWidth().IsValid())
    {
        if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
        {
            widthCm = PixelsToCm(attr.GetTextBoxAttr().GetWidth().GetValue());
            if (actualWidth > 0 && actualHeight > 0)
                heightCm = widthCm * float(actualHeight)/float(actualWidth);
        }
        else if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        {
            widthCm = attr.GetTextBoxAttr().GetWidth().GetValue() / 100.0;
            if (actualWidth > 0 && actualHeight > 0)
                heightCm = widthCm * float(actualHeight)/float(actualWidth);
        }
        else if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            relativeWidth = attr.GetTextBoxAttr().GetWidth().GetValue();
        }
    }
    if (attr.GetTextBoxAttr().GetHeight().IsValid())
    {
        if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
        {
            heightCm = PixelsToCm(attr.GetTextBoxAttr().GetHeight().GetValue());
            if (actualHeight > 0 && actualWidth > 0)
                widthCm = heightCm * float(actualWidth)/float(actualHeight);
        }
        else if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        {
            heightCm = attr.GetTextBoxAttr().GetHeight().GetValue() / 100.0;
            if (actualHeight > 0 && actualWidth > 0)
                widthCm = heightCm * float(actualWidth)/float(actualHeight);
        }
        else if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            relativeHeight = attr.GetTextBoxAttr().GetHeight().GetValue();
        }
    }

    // May need to increase the image size to account for padding
    AdjustSize(widthCm, heightCm, attr, true);

#else
    // Use specified size in non-wxRTC2 if not percent
    if (!info.m_width.IsEmpty())
    {
        int value = 0;
        wxRichTextImageInfo::DimensionType dimType = info.ConvertStringToDimension(info.m_width, value);
        if (dimType == wxRichTextImageInfo::Dimension_Pixels)
        {
            widthCm = PixelsToCm(value);
            heightCm = widthCm * float(actualHeight)/float(actualWidth);
        }
        else if (dimType == wxRichTextImageInfo::Dimension_TenthsMM)
        {
            widthCm = float(value) / 100.0;
            heightCm = widthCm * float(actualHeight)/float(actualWidth);
        }
        else if (dimType == wxRichTextImageInfo::Dimension_Percentage)
        {
            relativeWidth = value;
        }
    }
    else if (!info.m_height.IsEmpty())
    {
        int value = 0;
        wxRichTextImageInfo::DimensionType dimType = info.ConvertStringToDimension(info.m_height, value);
        if (dimType == wxRichTextImageInfo::Dimension_Pixels)
        {
            heightCm = PixelsToCm(value);
            widthCm = heightCm * float(actualWidth)/float(actualHeight);
        }
        else if (dimType == wxRichTextImageInfo::Dimension_TenthsMM)
        {
            heightCm = float(value) / 100.0;
            widthCm = heightCm * float(actualWidth)/float(actualHeight);
        }
        else if (dimType == wxRichTextImageInfo::Dimension_Percentage)
        {
            relativeHeight = value;
        }
    }
#endif

    // Make sure the image isn't bigger than the page.
    // The size actually takes into account margins.
    float paperWidth, paperHeight;
    if (m_properties.GetContentSize(paperWidth, paperHeight) && actualWidth > 0 && actualHeight > 0)
    {
        // If we specified a relative size, it's relative to the available page
        // width. Making the assumption we're not in a text box, let's
        // calculate the image size in absolute terms.
        if (relativeWidth > 0)
        {
            widthCm = paperWidth*(float(relativeWidth)/100.0);
            heightCm = widthCm * float(actualHeight)/float(actualWidth);
        }
        else if (relativeHeight > 0)
        {
            heightCm = paperHeight*(float(relativeHeight)/100.0);
            widthCm = widthCm * float(actualWidth)/float(actualHeight);
        }

#ifdef wxHAVE_RICHTEXT2
        // Apply a maximum size statically, because fo:max-width, fo:max-height doesn't seem to
        // have any effect within LibreOffice.

        float ratio = widthCm / heightCm;
        if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue() > 0)
        {
            double maxWidth = 0.0, maxHeight = 0.0;
            if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                maxWidth = paperWidth * float(attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue()) / 100.0;
                maxHeight = maxWidth / ratio;
            }
            else
            {
                maxWidth = wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetMaxSize().GetWidth());
                maxHeight = maxWidth / ratio;
            }

            if (widthCm > maxWidth)
            {
                widthCm = maxWidth;
                heightCm = maxHeight;
            }
        }

        if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() && (attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue() > 0) && !attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid())
        {
            double maxWidth = 0.0, maxHeight = 0.0;
            if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                maxHeight = paperHeight * float(attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue()) / 100.0;
                maxWidth = maxHeight * ratio;
            }
            else
            {
                maxHeight = wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetMaxSize().GetHeight());
                maxWidth = maxHeight * ratio;
            }

            if (heightCm > maxHeight)
            {
                widthCm = maxWidth;
                heightCm = maxHeight;
            }
        }
#endif

        // Calculate the smallest required scale to fit both dimensions on the page.
        double scaleX = 1.0, scaleY = 1.0, scale = 1.0;
        if (widthCm > paperWidth)
            scaleX = paperWidth / widthCm;
        if (heightCm > paperHeight)
            scaleY = paperHeight / heightCm;

        scale = (scaleX < scaleY) ? scaleX : scaleY;

        if (scale != 1.0)
        {
            widthCm = widthCm * scale;
            heightCm = heightCm * scale;
        }
    }
    
    int zIndex = -1;
#ifdef wxHAVE_RICHTEXT2
    wxString frameStyle = FindOrCreateFrameStyle(attr, sheet);
    if (obj && obj->GetProperties().HasProperty(wxT("ZIndex")))
        zIndex = obj->GetProperties().GetPropertyLong(wxT("ZIndex"));
#else
    wxString frameStyle = wxT("fr1");
#endif
        
    AddImage(stream, info, frameStyle, graphicName, imageUrl, info.m_svg, info.m_mathML, widthCm, heightCm, relativeWidth, relativeHeight, & attr, zIndex);

    if (!specifiedGraphicName.IsEmpty())
    {
        wxRichTextODTImageInfo info2;
        info2.m_widthCm = widthCm;
        info2.m_heightCm = heightCm;
        // No, this is relative to the original image size, and we don't
        // specify this via the UI, so don't use it.
#if 0
        info2.m_relativeWidth = relativeWidth;
        info2.m_relativeHeight = relativeHeight;
#endif
        info2.m_styleName = frameStyle;
        info2.m_graphicName = graphicName;
        info2.m_filename = imageFilename;
        info2.m_specifiedName = specifiedGraphicName;
        info2.m_url = imageUrl;
        info2.m_svgUrl = info.m_svg;

        sm_imageInfo.Add(info2);
    }
        
    sm_fileCounter ++;

    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Write a vector image, usually SVG
bool wxRichTextODTHandler::WriteVectorImage(wxTextOutputStream& stream, wxRichTextStyleSheet* sheet, wxRichTextImageInfo& info,
    const wxRichTextAttr& attr1, const wxString& imageSource, const wxString& ext, wxString& imageUrl, bool addImageToContent)
{
    wxRichTextAttr attr(attr1);

    if (!GetImageDir().IsEmpty())
    {
        wxString specifiedGraphicName = info.m_name;

        wxString imageDir = GetImageDir();

        int actualWidth = -1;
        int actualHeight = -1;
        
        wxString imageFilename(wxString::Format(wxT("%s/Image%d.%s"), imageDir.c_str(), sm_fileCounter, ext.c_str()));

        FileUtilities::WriteText(imageFilename, imageSource);
        
        m_imageLocations.Add(imageFilename);
        
        // Make this unique in case we also have a bitmap version
        wxString graphicName = wxFileNameFromPath(imageFilename);
        FileUtilities::StripExtension(graphicName);
        graphicName << wxT("_") << ext;

        if (!specifiedGraphicName.IsEmpty())
            graphicName = specifiedGraphicName;
        
        imageUrl = wxT("Pictures/") + wxFileNameFromPath(imageFilename);

#if 0
        // TODO: parse SVG?
        if (actualWidth == -1)
            actualWidth = actualImage.GetWidth();
        if (actualHeight == -1)
            actualHeight = actualImage.GetHeight();
#endif

        double widthCm = PixelsToCm(actualWidth);
        double heightCm = PixelsToCm(actualHeight);

        int relativeWidth = 0;
        int relativeHeight = 0;

        // If we have specified the size, use that instead.
        // Assume only one dimension is important since the
        // other can be calculated from it. Actually for SVG images, no, need to calculate them individually
        // since we don't have the actual size (unless we parse the SVG file)
        if (attr.GetTextBoxAttr().GetWidth().IsValid())
        {
            if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
            {
                widthCm = PixelsToCm(attr.GetTextBoxAttr().GetWidth().GetValue());
                if (actualHeight != -1 && actualWidth != -1)
                    heightCm = widthCm * float(actualHeight)/float(actualWidth);
            }
            else if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
            {
                widthCm = attr.GetTextBoxAttr().GetWidth().GetValue() / 100.0;
                if (actualHeight != -1 && actualWidth != -1)
                    heightCm = widthCm * float(actualHeight)/float(actualWidth);
            }
            else if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                relativeWidth = attr.GetTextBoxAttr().GetWidth().GetValue();
            }
        }

        if (attr.GetTextBoxAttr().GetHeight().IsValid())
        {
            if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
            {
                heightCm = PixelsToCm(attr.GetTextBoxAttr().GetHeight().GetValue());
                if (actualHeight != -1 && actualWidth != -1)
                    widthCm = heightCm * float(actualWidth)/float(actualHeight);
            }
            else if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
            {
                heightCm = attr.GetTextBoxAttr().GetHeight().GetValue() / 100.0;
                if (actualHeight != -1 && actualWidth != -1)
                    widthCm = heightCm * float(actualWidth)/float(actualHeight);
            }
            else if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                relativeHeight = attr.GetTextBoxAttr().GetHeight().GetValue();
            }
        }

        // Make sure the image isn't bigger than the page.
        // The size actually takes into account margins.
        float paperWidth, paperHeight;
        if (m_properties.GetContentSize(paperWidth, paperHeight))
        {
            // If we specified a relative size, it's relative to the available page
            // width. Making the assumption we're not in a text box, let's
            // calculate the image size in absolute terms.
            if (relativeWidth > 0)
            {
                widthCm = paperWidth*(float(relativeWidth)/100.0);
                if (actualHeight != -1 && actualWidth != -1)
                    heightCm = widthCm * float(actualHeight)/float(actualWidth);
            }
            if (relativeHeight > 0)
            {
                heightCm = paperHeight*(float(relativeHeight)/100.0);
                if (actualHeight != -1 && actualWidth != -1)
                    widthCm = widthCm * float(actualWidth)/float(actualHeight);
            }

            if (widthCm > paperWidth)
            {
                widthCm = paperWidth;
                if (actualHeight != -1 && actualWidth != -1)
                    heightCm = widthCm * float(actualHeight)/float(actualWidth);
            }
            else if (heightCm > paperHeight)
            {
                heightCm = paperHeight;
                if (actualHeight != -1 && actualWidth != -1)
                    widthCm = heightCm * float(actualWidth)/float(actualHeight);
            }
        }
        
        // May need to increase the image size to account for padding
        AdjustSize(widthCm, heightCm, attr, true);

        if (addImageToContent)
        {
            wxString frameStyle = FindOrCreateFrameStyle(attr, sheet);

            AddImage(stream, info, frameStyle, graphicName, imageUrl, wxEmptyString, wxEmptyString, widthCm, heightCm, relativeWidth, relativeHeight, & attr);

            if (!specifiedGraphicName.IsEmpty())
            {
                wxRichTextODTImageInfo info2;
                info2.m_widthCm = widthCm;
                info2.m_heightCm = heightCm;
                info2.m_styleName = frameStyle;
                info2.m_graphicName = graphicName;
                info2.m_specifiedName = specifiedGraphicName;
                info2.m_filename = imageFilename;
                info2.m_url = imageUrl;

                sm_imageInfo.Add(info2);
            }
        }
        
        sm_fileCounter ++;
    }

    return true;
}
#endif

#ifdef wxHAVE_RICHTEXT2
wxString wxRichTextODTHandler::FindOrCreateFrameStyle(const wxRichTextAttr& attr, wxRichTextStyleSheet* sheet)
{
    const wxTextBoxAttr& box = attr.GetTextBoxAttr();

    // TODO: deal with further attributes in due course, such as relative position.
    // Note: these attributes are per draw:text-box, NOT per frame style:
    // fo:min-width, fo:min-height, fo:max-width, fo:max-height
    
    //if ((!box.GetPadding().IsValid() && !box.GetBorder().IsValid() && !box.GetOutline().IsValid() && !box.HasFloatMode()) || !sheet)
    if (box.IsDefault() || !sheet)
        return wxT("fr1");

    int counter = 2;
    bool createdNewStyle = false;
    wxAutomaticStylesHelper helper;
    wxRichTextBoxStyleDefinition* def = helper.FindOrCreateAutoBoxStyle(
        sheet, attr, wxT("fr"), createdNewStyle, counter);

    if (!def)
        return wxT("fr1");
    else
    {
        if (createdNewStyle)
            AddAutomaticStyle(def->GetName());
        return def->GetName();
    }
}
#endif

/// Add an image reference
bool wxRichTextODTHandler::AddImage(wxTextOutputStream& stream, const wxString& imageStyle, const wxString& imageName,
    const wxString& imageUrl, const wxString& vectorImageUrl, const wxString& mathObjectUrl, double widthCm, double heightCm,
    int relativeWidth, int relativeHeight, wxRichTextAttr* attr, int zIndex)
{
    wxRichTextImageInfo imageInfo;
    return AddImage(stream, imageInfo, imageStyle, imageName, imageUrl, vectorImageUrl, mathObjectUrl, widthCm, heightCm, relativeWidth, relativeHeight, attr, zIndex);
}

/// Add an image reference
bool wxRichTextODTHandler::AddImage(wxTextOutputStream& stream, const wxRichTextImageInfo& imageInfo, const wxString& imageStyle, const wxString& WXUNUSED(imageName),
    const wxString& imageUrl, const wxString& vectorImageUrl, const wxString& mathObjectUrl, double widthCm, double heightCm,
    int relativeWidth, int relativeHeight, wxRichTextAttr* attr, int zIndex)
{
    // Must be unique, even if the image name isn't
    wxString drawName = wxString::Format(wxT("drawFrame%d"), sm_objectCounter);
    sm_objectCounter ++;

    wxString actualURL;
    if (!imageInfo.m_url.IsEmpty())
    {
        wxRichTextURLParser parser(imageInfo.m_url);
        actualURL = NormalizeText(parser.GetURL(), false /* no line break */);
        actualURL.Trim(true); actualURL.Trim(false);
    }

    if (!actualURL.IsEmpty())
        stream << wxT("<draw:a xlink:type=\"simple\" xlink:href=\"") << actualURL << wxT("\">");

    stream << wxT("<draw:frame draw:style-name=\"") << GetODTStyleName(imageStyle) << wxT("\" draw:name=\"") << NormalizeText(drawName, false /* no line break */) << wxT("\"");
    wxString anchorType = wxT("as-char");
#ifdef wxHAVE_RICHTEXT2
    // Arguably this should be wxTEXT_BOX_ATTR_POSITION_ABSOLUTE to be relative to the parent as per the comment
    // in richtextbuffer.h, but on the other hand, relative to the parent would imply the overall box/page not paragraph,
    // perhaps?
    if (attr && (attr->GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT ||
                 attr->GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT ||
                 attr->GetTextBoxAttr().GetPosition().GetLeft().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE ||
                 attr->GetTextBoxAttr().GetPosition().GetTop().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE))
    {
        anchorType = wxT("paragraph");

        // CHECK that these are optional. Otherwise set to 0.
        if (GetAllowRelativePositions())
        {
            wxTextAttrDimensionConverter converter(72);
            if (attr->GetTextBoxAttr().GetPosition().GetLeft().IsValid())
            {
                if (attr->GetTextBoxAttr().GetLeft().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                {
                    stream << wxT(" svg:x=\"") << wxToCLocale(wxString::Format(wxT("%d"), attr->GetTextBoxAttr().GetLeft().GetValue())) << wxT("%\"");
                }
                else
                {
                    int tenthsMM = converter.GetTenthsMM(attr->GetTextBoxAttr().GetLeft());
                    stream << wxT(" svg:x=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), tenthsMM/10.0)) << wxT("mm\"");
                }
            }
            if (attr->GetTextBoxAttr().GetPosition().GetTop().IsValid())
            {
                if (attr->GetTextBoxAttr().GetTop().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                {
                    stream << wxT(" svg:y=\"") << wxToCLocale(wxString::Format(wxT("%d"), attr->GetTextBoxAttr().GetTop().GetValue())) << wxT("%\"");
                }
                else
                {
                    int tenthsMM = converter.GetTenthsMM(attr->GetTextBoxAttr().GetTop());
                    stream << wxT(" svg:y=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), tenthsMM/10.0)) << wxT("mm\"");
                }
            }
        }
    }
#endif
    stream << wxT(" text:anchor-type=\"") << anchorType << wxT("\"");
    if (widthCm > 0)
        stream << wxT(" svg:width=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), widthCm)) << wxT("cm\"");
    if (heightCm > 0)
        stream << wxT(" svg:height=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), heightCm)) << wxT("cm\"");
    if (relativeWidth > 0)
    {
        stream << wxT(" style:rel-width=\"") << relativeWidth << wxT("%\"");
        if (relativeHeight == 0)
            stream << wxT(" style:rel-height=\"scale\"");
    }
    if (relativeHeight > 0)
    {
        stream << wxT(" style:rel-height=\"") << relativeHeight << wxT("%\"");
        if (relativeWidth == 0)
            stream << wxT(" style:rel-width=\"scale\"");
    }
#if 0
    // Make images scale properly if no relative size specified
    if (relativeWidth <= 0 && relativeHeight <= 0)
    {
        stream << wxT(" style:rel-height=\"scale\"");
    }
#endif
    if (zIndex != -1)
    {
        stream << wxT(" draw:z-index=\"") << zIndex << wxT("\"");
        // stream << wxT(" draw:z-index=\"0\"");
    }

    stream << wxT(">");

    if (!imageUrl.IsEmpty())
    {
        wxString imageUrl2(imageUrl);
        // Word doesn't like preceding or trailing spaces
        imageUrl2.Trim(true); imageUrl2.Trim(false);
        stream << wxT("<draw:image xlink:href=\"") << imageUrl2 << wxT("\" xlink:type=\"simple\" xlink:show=\"embed\" xlink:actuate=\"onLoad\"/>");
    }

    // We can specify multiple image formats
    if (!vectorImageUrl.IsEmpty() && GetUseSVGImages())
    {
        wxString vectorImageUrl2(vectorImageUrl);
        // Word doesn't like preceding or trailing spaces
        vectorImageUrl2.Trim(true); vectorImageUrl2.Trim(false);
        stream << wxT("<draw:image xlink:href=\"") << vectorImageUrl2 << wxT("\" xlink:type=\"simple\" xlink:show=\"embed\" xlink:actuate=\"onLoad\"/>");
    }

    if (!mathObjectUrl.IsEmpty())
    {
        wxString mathObjectUrl2(mathObjectUrl);
        // Word doesn't like preceding or trailing spaces
        mathObjectUrl2.Trim(true); mathObjectUrl2.Trim(false);
        stream << wxT("<draw:object xlink:href=\"./") << mathObjectUrl2 << wxT("\" xlink:type=\"simple\" xlink:show=\"embed\" xlink:actuate=\"onLoad\"/>");
    }

    // Alt text should be represented in ODT by svg:title. But if we have title AND alt text,
    // map title to svg:title and alt text to svg:desc. Not 100% convinced this is right yet,
    // but our title attribute is a new one and previously alt text mapped to svg:title.

    wxString altText(NormalizeText(imageInfo.GetAltText(), false));
    wxString title(NormalizeText(imageInfo.GetTitle(), false));

    if (title.IsEmpty() && !altText.IsEmpty())
    {
        title = altText;
        altText = wxEmptyString;
    }

    if (!title.IsEmpty())
        stream << wxT("<svg:title>") << title << wxT("</svg:title>");
    if (!altText.IsEmpty())
        stream << wxT("<svg:desc>") << altText << wxT("</svg:desc>");

    stream << wxT("</draw:frame>");

    if (!actualURL.IsEmpty())
        stream << wxT("</draw:a>");

    return true;
}

// Add an embedded object such as MathML as a content.xml file, and returns the name of the
// object: the root folder in the zip file (content.xml is implied).
wxString wxRichTextODTHandler::AddEmbeddedXMLObject(const wxString& objectContent)
{
    int i = 1;
    wxString tempFilename, objectFolder;
    do
    {
        tempFilename = FileUtilities::GetTempDirectory() + wxFILE_SEP_PATH + wxString::Format(wxT("content%d.xml"), i);
        i ++;
    } while (wxFileExists(tempFilename));

    FileUtilities::WriteText(tempFilename, objectContent);

    i = 1;
    do
    {
        objectFolder = wxString::Format(wxT("Object%d"), i);
        i ++;
    } while (m_embeddedObjectNames.Index(objectFolder + wxT("/content.xml")) != wxNOT_FOUND);

    m_embeddedObjectNames.Add(objectFolder + wxT("/content.xml"));
    m_embeddedObjectLocations.Add(tempFilename);

    return objectFolder;
}

// Add a paragraph start
bool wxRichTextODTHandler::AddParaStart(wxTextOutputStream& stream, const wxString& style)
{
    stream << wxT("<text:p text:style-name=\"") << style << wxT("\">");
    return true;
}

/// Add a paragraph end
bool wxRichTextODTHandler::AddParaEnd(wxTextOutputStream& stream)
{
    stream << wxT("</text:p>");
    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Output the table
bool wxRichTextODTHandler::OutputTable(wxRichTextBuffer* buffer, wxRichTextTable* table1, wxTextOutputStream& str, wxRichTextODTContainerContext& containerContext)
{
    wxString masterPageStyle;
    int pageStartNumber = -1;
    if (table1->GetParent())
    {
        masterPageStyle = table1->GetParent()->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
        if (table1->GetParent()->GetProperties().HasProperty(wxT("PageStartNumber")))
            pageStartNumber = (int) table1->GetParent()->GetProperties().GetPropertyLong(wxT("PageStartNumber"));
    }

    wxRichTextTable table(*table1);
    table.SetParent(table1->GetParent()); // Necessary for GetBuffer() to function
    wxAutomaticStylesHelper helper(buffer);

    // Set the alignment according to the containing paragraph, since the table won't exist within
    // a paragraph in ODT
    if (/* !table.GetAttributes().HasAlignment() && */ table.GetParent()->GetAttributes().HasAlignment() &&
        (table.GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_CENTRE ||
         table.GetParent()->GetAttributes().GetAlignment() == wxTEXT_ALIGNMENT_RIGHT))
    {
        table.GetAttributes().SetAlignment(table.GetParent()->GetAttributes().GetAlignment());
    }

    // Run a simplified spanning computation because the wxRichTextTable::Layout version takes into
    // account dimensions and that doesn't match the way cells are specified or omitted in HTML.
    RichTextUtilities::ComputeTableSpanning(& table);

    // 2019-01-06
    // Avoid rows without cells, which is syntactically correct
    {
        int redundantRowCount = 0, redundantColumnCount = 0;
        if (RichTextUtilities::HasRedundantCells(& table, redundantRowCount, redundantColumnCount))
        {
            wxRichTextTable* newTable = new wxRichTextTable;
            newTable->wxRichTextBox::Copy(table);

            if (RichTextUtilities::RemoveRedundantCells(& table, newTable))
            {
                table.Copy(* newTable);
                table.SetParent(table1->GetParent());

                newTable->SetParent(NULL);
                delete newTable;
            }
        }
    }

    // Get the absolute columns widths so we can calculate the width of the table
    // from the columns, if not specified already.
    wxTextAttrDimensionConverter converter(72);

    // Estimate it from the available page size
    float contentWidth = 0.0, contentHeight = 0.0;
    if (!m_properties.GetContentSize(contentWidth, contentHeight) || (contentWidth == float(0.0)))
    {
        contentWidth = float(21.0); contentHeight = float(29.7);
    }

    wxTextAttrDimension estimatedTableWidth;
    if (table.GetAttributes().GetTextBoxAttr().GetWidth().IsValid())
    {
        if (table.GetAttributes().GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            estimatedTableWidth = wxTextAttrDimension(int(100.0 * contentWidth * double(table.GetAttributes().GetTextBoxAttr().GetWidth().GetValue())/ 100.0));
        }
        else
        {
            estimatedTableWidth = converter.GetTenthsMM(table.GetAttributes().GetTextBoxAttr().GetWidth());
        }
    }
    else
        estimatedTableWidth = wxTextAttrDimension(int(100.0 * contentWidth));

    // TODO: repeat the loop below and build up actual column widths where they are specified.
    // Then go through them again and if not defined, try to find remaining widths by dividing up
    // remaining space. Actually, don't repeat, merge with similar loop below.

    wxArrayInt absoluteColumnWidths;    // The absolute widths that were explicitly specified
    wxArrayInt estimatedColumnWidths;   // The absolute widths that were specified or estimated
    wxArrayInt percentageColumnWidths;  // The percentage widths, where specified

    int totalAbsoluteTableWidth = 0;
    bool haveAllColumnWidths = true;
    int row, col;
    for (col = 0; col < table.GetColumnCount(); col++)
    {
        absoluteColumnWidths.Add(0);
        estimatedColumnWidths.Add(0);
        percentageColumnWidths.Add(0);

        wxTextAttrDimension maxPercentageWidth(0, wxTEXT_ATTR_UNITS_PERCENTAGE);
        wxTextAttrDimension maxAbsoluteWidthTenthsMM(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        for (row = 0; row < table.GetRowCount(); row++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell->IsShown())
            {
                const wxRichTextAttr& attr = cell->GetAttributes();
                if (attr.GetTextBoxAttr().GetWidth().IsValid())
                {
                    if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                    {
                        if (attr.GetTextBoxAttr().GetWidth().GetValue() > maxPercentageWidth.GetValue())
                            maxPercentageWidth = attr.GetTextBoxAttr().GetWidth();
                    }
                    else
                    {
                        int tenthsMM = converter.GetTenthsMM(attr.GetTextBoxAttr().GetWidth());
                        if (tenthsMM > maxAbsoluteWidthTenthsMM.GetValue())
                            maxAbsoluteWidthTenthsMM.SetValue(tenthsMM, wxTEXT_ATTR_UNITS_TENTHS_MM);
                    }
                }
            }
        }

        if (maxAbsoluteWidthTenthsMM.GetValue() == 0)
            haveAllColumnWidths = false;
        else
            totalAbsoluteTableWidth += maxAbsoluteWidthTenthsMM.GetValue();

        if (maxPercentageWidth.IsValid() && maxPercentageWidth.GetValue() > 0)
        {
            percentageColumnWidths[col] = maxPercentageWidth.GetValue();
        }

        if (maxAbsoluteWidthTenthsMM.IsValid() && maxAbsoluteWidthTenthsMM.GetValue() > 0)
        {
            absoluteColumnWidths[col] = maxAbsoluteWidthTenthsMM.GetValue();
            estimatedColumnWidths[col] = maxAbsoluteWidthTenthsMM.GetValue();
        }

        if (percentageColumnWidths[col] > 0 && estimatedColumnWidths[col] == 0)
        {
            int w = (int) (double(estimatedTableWidth.GetValue()) * double(percentageColumnWidths[col]) / 100.0);
            estimatedColumnWidths[col] = w;
        }
    }

    // Estimate the remaining column widths
    {
        int spaceTaken = 0;
        int unspecifiedColumns = 0;
        for (col = 0; col < table.GetColumnCount(); col++)
        {
            if (estimatedColumnWidths[col] == 0)
                unspecifiedColumns ++;
            else
                spaceTaken += estimatedColumnWidths[col];
        }

        if (unspecifiedColumns > 0)
        {
            // Divide the remaining space evenly amongst the unspecified columns
            int spaceRemaining = wxMax(0, estimatedTableWidth.GetValue() - spaceTaken);
            int spacePerColumn = int(double(spaceRemaining) / double(unspecifiedColumns));
            // Don't want columns to be zero width
            if (spacePerColumn <= 0)
                spacePerColumn = 50;
            for (col = 0; col < table.GetColumnCount(); col++)
            {
                if (estimatedColumnWidths[col] == 0)
                    estimatedColumnWidths[col] = spacePerColumn;
            }
        }
    }
    
    // Set the table width if we have absolute column widths; otherwise the table
    // will not be correctly sized.
    if (haveAllColumnWidths && !table.GetAttributes().GetTextBoxAttr().GetWidth().IsValid() && totalAbsoluteTableWidth > 0)
    {
        table.GetAttributes().GetTextBoxAttr().GetWidth().SetValue(totalAbsoluteTableWidth, wxTEXT_ATTR_UNITS_TENTHS_MM);
    }

    // Create a box style for the overall table attributes
    int tableCounter = 1;
    bool createdNewStyle = false;
    wxRichTextBoxStyleDefinition* tableDef = NULL;

    wxRichTextAttr extraAttributes;
    if (table1->GetParent() && table1->GetParent()->GetAttributes().HasPageBreak())
        extraAttributes.SetPageBreak();

#ifdef wxHAVE_RICHTEXT2
    if (table1->GetParent() && (table1->GetParent()->GetAttributes().HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER) ||
        IsPageBreakAfterSuppressing(table1->GetParent()->GetAttributes().GetParagraphStyleName())))
    {
        extraAttributes.AddFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER);
    }
#endif

    bool needNewStyle = false;
    if (!masterPageStyle.IsEmpty() || pageStartNumber > -1 || !extraAttributes.IsDefault())
        needNewStyle = true;

    if (needNewStyle)
    {
#if 0
        if (table1->GetParent() && table1->GetParent()->GetAttributes().HasPageBreak())
            table.GetAttributes().SetPageBreak();
#endif
        table.GetAttributes().Apply(extraAttributes);

        tableDef = helper.CreateUniqueAutoBoxStyle(buffer->GetStyleSheet(), table.GetAttributes(), wxT("TableStyle"), tableCounter);

        if (!masterPageStyle.IsEmpty())
            tableDef->GetProperties().SetProperty(wxT("MasterPageStyle"), masterPageStyle);

        if (pageStartNumber > -1)
            tableDef->GetProperties().SetProperty(wxT("PageStartNumber"), (long) pageStartNumber);

        createdNewStyle = true;
    }
    else
        tableDef = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), table.GetAttributes(), wxT("TableStyle"), createdNewStyle, tableCounter);

    // Set property for avoiding page breaks
    wxString pageBreakInside = table1->GetProperties().GetPropertyString(wxT("Page break inside"));
    if ((pageBreakInside == wxT("avoid")) || GetAvoidBreaksInTables())
        tableDef->GetProperties().SetProperty(wxT("Page break inside"), wxT("avoid"));

    // Must not reuse definitions for different box style types

    wxASSERT(!tableDef->GetProperties().HasProperty(wxT("BoxStyleType")) || tableDef->GetProperties().GetPropertyString(wxT("BoxStyleType")) == wxT("Table"));

    tableDef->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Table")));
    wxString boxStyleName = tableDef->GetName();
    if (createdNewStyle)
        AddAutomaticStyle(boxStyleName);

    wxString tableName = table.GetProperties().GetPropertyString(wxT("Name"));

    str << wxT("<table:table");

    // TODO: is it allowed to have an empty name? Or should we generate it?
    if (!tableName.IsEmpty())
        str << wxT(" table:name=\"") << GetODTStyleName(tableName) << wxT("\"");
    
    str << wxT(" table:style-name=\"") << GetODTStyleName(boxStyleName) << wxT("\">\n");

    // First, calculate the maximum column width and create column styles

    for (col = 0; col < table.GetColumnCount(); col++)
    {
        wxTextAttrDimension maxPercentageWidth(0, wxTEXT_ATTR_UNITS_PERCENTAGE);
        wxTextAttrDimension maxAbsoluteWidthTenthsMM(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        for (row = 0; row < table.GetRowCount(); row++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell->IsShown())
            {
                const wxRichTextAttr& attr = cell->GetAttributes();
                if (attr.GetTextBoxAttr().GetWidth().IsValid())
                {
                    if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                    {
                        if (attr.GetTextBoxAttr().GetWidth().GetValue() > maxPercentageWidth.GetValue())
                            maxPercentageWidth = attr.GetTextBoxAttr().GetWidth();
                    }
                    else
                    {
                        int tenthsMM = converter.GetTenthsMM(attr.GetTextBoxAttr().GetWidth());
                        if (tenthsMM > maxAbsoluteWidthTenthsMM.GetValue())
                            maxAbsoluteWidthTenthsMM.SetValue(tenthsMM, wxTEXT_ATTR_UNITS_TENTHS_MM);
                    }
                }
            }
        }

        wxRichTextAttr columnAttr;
        if (maxAbsoluteWidthTenthsMM.GetValue() > 0)
            columnAttr.GetTextBoxAttr().GetWidth() = maxAbsoluteWidthTenthsMM;
        else if (maxPercentageWidth.GetValue() > 0)
            columnAttr.GetTextBoxAttr().GetWidth() = maxPercentageWidth;

        wxRichTextProperties properties;

        if (GetEstimateTableColumnWidths())
        {
            // wxRTC can't store two values at once, so store absolute width value in a property
            // if we're setting a percentage value.
            if (!columnAttr.GetTextBoxAttr().GetWidth().IsValid())
                columnAttr.GetTextBoxAttr().GetWidth() = wxTextAttrDimension(estimatedColumnWidths[col]);
            else if (columnAttr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                properties.SetProperty(wxT("ColumnWidth"), (long) estimatedColumnWidths[col]);
        }

        int colCounter = 1;
        bool createdNewStyle = false;
        wxRichTextBoxStyleDefinition* colDef = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), columnAttr, wxT("TableColumnStyle"), createdNewStyle, colCounter, properties.GetCount() > 0 ? & properties : NULL);
        if (createdNewStyle)
            AddAutomaticStyle(colDef->GetName());
        bool wasColumn = true;
        wxString oldType = colDef->GetProperties().GetPropertyString(wxT("BoxStyleType"));
        if (!oldType.IsEmpty())
            wasColumn = (oldType == wxT("Column"));
        
        // Unused in release mode
        wxUnusedVar(wasColumn);

        // Must not reuse definitions for different box style types
        wxASSERT(!colDef->GetProperties().HasProperty(wxT("BoxStyleType")) || wasColumn);
        wxString boxStyleName = colDef->GetName();
        colDef->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Column")));

        str << wxT("<table:table-column table:style-name=\"") << GetODTStyleName(boxStyleName) << wxT("\"/>\n");
    }

    int numberHeaderRows = 0;
    if (table.GetProperties().HasProperty(wxT("HeaderRows")))
        numberHeaderRows = wxMin(table.GetRowCount(), table.GetProperties().GetPropertyLong(wxT("HeaderRows")));
    int headerStartRow = -1, headerEndRow = -1;
    if (numberHeaderRows > 0)
    {
        headerStartRow = 0;
        headerEndRow = headerStartRow + numberHeaderRows - 1;
    }

    // Output the cells

    for (row = 0; row < table.GetRowCount(); row++)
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
            if (headerStartRow != -1 && row == headerStartRow)
                str << wxT("<table:table-header-rows>\n");

            // See if there's a height we should be using; if so, create a row style.
            wxTextAttrDimension maxAbsoluteHeightTenthsMM(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
            for (col = 0; col < table.GetColumnCount(); col++)
            {
                wxRichTextCell* cell = table.GetCell(row, col);
                if (cell->IsShown())
                {
                    const wxRichTextAttr& cellAttr = cell->GetAttributes();
                    if (cellAttr.GetTextBoxAttr().GetHeight().IsValid() && cellAttr.GetTextBoxAttr().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
                    {
                        int tenthsMM = converter.GetTenthsMM(cellAttr.GetTextBoxAttr().GetHeight());
                        if (tenthsMM > maxAbsoluteHeightTenthsMM.GetValue())
                            maxAbsoluteHeightTenthsMM.SetValue(tenthsMM, wxTEXT_ATTR_UNITS_TENTHS_MM);
                    }
                }
            }

            if (maxAbsoluteHeightTenthsMM.GetValue() > 0)
            {
                wxRichTextAttr rowAttr;
                rowAttr.GetTextBoxAttr().GetHeight() = maxAbsoluteHeightTenthsMM;
                int rowCounter = 1;
                bool createdNewStyle = false;
                wxRichTextBoxStyleDefinition* rowDef = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), rowAttr, wxT("TableRowStyle"), createdNewStyle, rowCounter);
                if (createdNewStyle)
                    AddAutomaticStyle(rowDef->GetName());

                // Must not reuse definitions for different box style types
                wxASSERT(!rowDef->GetProperties().HasProperty(wxT("BoxStyleType")) || rowDef->GetProperties().GetPropertyString(wxT("BoxStyleType")) == wxT("Row"));
                wxString boxStyleName = rowDef->GetName();
                rowDef->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Row")));

                str << wxT("<table:table-row table:style-name=\"") << GetODTStyleName(boxStyleName) << wxT("\">\n");
            }
            else
                str << wxT("<table:table-row>\n");

            for (col = 0; col < table.GetColumnCount(); col++)
            {
                wxRichTextCell* cell = table.GetCell(row, col);
                if (cell->IsShown())
                {
                    wxRichTextAttr cellAttr = cell->GetAttributes();
                    cellAttr.GetTextBoxAttr().GetWidth().Reset();
                    cellAttr.GetTextBoxAttr().GetHeight().Reset();

                    int cellCounter = 1;
                    bool createdNewStyle = false;
                    wxRichTextBoxStyleDefinition* cellDef = helper.FindOrCreateAutoBoxStyle(buffer->GetStyleSheet(), cellAttr, wxT("TableCellStyle"), createdNewStyle, cellCounter);
                    if (createdNewStyle)
                        AddAutomaticStyle(cellDef->GetName());

                    // Must not reuse definitions for different box style types
                    wxASSERT(!cellDef->GetProperties().HasProperty(wxT("BoxStyleType")) || cellDef->GetProperties().GetPropertyString(wxT("BoxStyleType")) == wxT("Cell"));
                    wxString boxStyleName = cellDef->GetName();
                    cellDef->GetProperties().SetProperty(wxT("BoxStyleType"), wxString(wxT("Cell")));

                    str << wxT("<table:table-cell table:style-name=\"") << GetODTStyleName(boxStyleName) << wxT("\"");

                    if (cell->GetColSpan() > 1)
                        str << wxT(" table:number-columns-spanned=\"") << wxString::Format(wxT("%d"), cell->GetColSpan()) << wxT("\"");

                    if (cell->GetRowSpan() > 1)
                        str << wxT(" table:number-rows-spanned=\"") << wxString::Format(wxT("%d"), cell->GetRowSpan()) << wxT("\"");

                    str << wxT(" office:value-type=\"string\"");

                    str << wxT(">\n");

                    OutputContainer(buffer, cell, str, containerContext);

                    str << wxT("</table:table-cell>\n");
                }
                else
                {
                    str << wxT("<table:covered-table-cell/>\n");
                }
            }
            str << wxT("</table:table-row>\n");

            if (headerEndRow != -1 && row == headerEndRow)
                str << wxT("</table:table-header-rows>\n");
        }
    }

    str << wxT("</table:table>\n");

    table.SetParent(NULL);

    return true;
}

// Output the text box
bool wxRichTextODTHandler::OutputTextBox(wxRichTextBuffer* buffer, wxRichTextBox* textBox, wxTextOutputStream& stream, wxRichTextODTContainerContext& containerContext)
{
    wxString boxStyleName;
    if (textBox->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
        boxStyleName = textBox->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
    else
        boxStyleName = FindOrCreateFrameStyle(textBox->GetAttributes(), buffer->GetStyleSheet());

    // Generate unique name if not specified. In fact, must ensure uniqueness
    // or the ODT file can fail to load, with no proper error message.
    //wxString boxName = textBox->GetProperties().GetPropertyString(wxT("Name"));
    wxString boxName;
    //if (boxName.IsEmpty())
    {
        boxName = wxString::Format(wxT("drawFrame%d"), sm_objectCounter);
        sm_objectCounter ++;
    }

    stream << wxT("<draw:frame draw:style-name=\"") << GetODTStyleName(boxStyleName) << wxT("\"");
    if (!boxName.IsEmpty())
        stream << wxT(" draw:name=\"") << NormalizeText(boxName, false /* no line break */) << wxT("\"");

    // TODO: if we don't have a width, we must at least supply a min-width or the box will
    // not be sized correctly.

    wxRichTextAttr attr = textBox->GetAttributes();

    // May need to increase the text box size to account for margin
    AdjustSize(attr, false);

    double width = wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetWidth());
    double height = wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetHeight());

    wxString anchorType = wxT("as-char");
#ifdef wxHAVE_RICHTEXT2
    // Arguably this should be wxTEXT_BOX_ATTR_POSITION_ABSOLUTE to be relative to the parent as per the comment
    // in richtextbuffer.h, but on the other hand, relative to the parent would imply the overall box/page not paragraph,
    // perhaps?
    if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT ||
        attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT ||
        attr.GetTextBoxAttr().GetPosition().GetLeft().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE ||
        attr.GetTextBoxAttr().GetPosition().GetTop().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
    {
        anchorType = wxT("paragraph");

        if (GetAllowRelativePositions())
        {
            wxTextAttrDimensionConverter converter(72);
            if (attr.GetTextBoxAttr().GetPosition().GetLeft().IsValid() && attr.GetTextBoxAttr().GetPosition().GetLeft().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
            {
                if (attr.GetTextBoxAttr().GetLeft().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                {
                    stream << wxT(" svg:x=\"") << wxToCLocale(wxString::Format(wxT("%d"), attr.GetTextBoxAttr().GetLeft().GetValue())) << wxT("%\"");
                }
                else
                {
                    int tenthsMM = converter.GetTenthsMM(attr.GetTextBoxAttr().GetLeft());
                    stream << wxT(" svg:x=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), tenthsMM/10.0)) << wxT("mm\"");
                }
            }
            if (attr.GetTextBoxAttr().GetPosition().GetTop().IsValid() && attr.GetTextBoxAttr().GetPosition().GetTop().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
            {
                if (attr.GetTextBoxAttr().GetTop().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                {
                    stream << wxT(" svg:y=\"") << wxToCLocale(wxString::Format(wxT("%d"), attr.GetTextBoxAttr().GetTop().GetValue())) << wxT("%\"");
                }
                else
                {
                    int tenthsMM = converter.GetTenthsMM(attr.GetTextBoxAttr().GetTop());
                    stream << wxT(" svg:y=\"") << wxToCLocale(wxString::Format(wxT("%.2f"), tenthsMM/10.0)) << wxT("mm\"");
                }
            }
        }
    }
#endif

    stream << wxT(" text:anchor-type=\"") << anchorType << wxT("\"");

    if (attr.GetTextBoxAttr().GetWidth().IsValid() && (attr.GetTextBoxAttr().GetWidth().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE) && (width > 0))
        stream << wxToCLocale(wxString::Format(wxT(" svg:width=\"%.2fcm\""), width));
    if ((attr.GetTextBoxAttr().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE) && (height > 0))
        stream << wxToCLocale(wxString::Format(wxT(" svg:height=\"%.2fcm\""), height));

    if (attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        stream << wxT(" style:rel-width=\"") << attr.GetTextBoxAttr().GetWidth().GetValue() << wxT("%\"");
    }

    if (attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        stream << wxT(" style:rel-height=\"") << attr.GetTextBoxAttr().GetHeight().GetValue() << wxT("%\"");
    }

    // It's important to have a minimum width if no size is specified, otherwise
    // the box will be made far too narrow. It doesn't seem to matter if the minimum width
    // is tiny, it still triggers auto sizing.
    wxTextAttrDimension minWidthDim = attr.GetTextBoxAttr().GetMinSize().GetWidth();
    if (!minWidthDim.IsValid() && !attr.GetTextBoxAttr().GetSize().GetWidth().IsValid())
        minWidthDim.SetValue(200, wxTEXT_ATTR_UNITS_TENTHS_MM);

    int zIndex = -1;
    if (textBox->GetProperties().HasProperty(wxT("ZIndex")))
        zIndex = textBox->GetProperties().GetPropertyLong(wxT("ZIndex"));

    if (zIndex != -1)
        stream << wxT(" draw:z-index=\"") << zIndex << wxT("\"");
    stream << wxT(">\n");
    stream << wxT("<draw:text-box");
    if (minWidthDim.IsValid() && minWidthDim.GetValue() > 0)
    {
        if (minWidthDim.GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            stream << wxString::Format(wxT(" fo:min-width=\"%d%%\""), minWidthDim.GetValue());
        else
            stream << wxToCLocale(wxString::Format(wxT(" fo:min-width=\"%.2fcm\""), wxRichTextODTHandlerDimToCm(*this, minWidthDim)));
    }
    if (attr.GetTextBoxAttr().GetMinSize().GetHeight().IsValid() && attr.GetTextBoxAttr().GetMinSize().GetHeight().GetValue() > 0)
    {
        if (attr.GetTextBoxAttr().GetMinSize().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            stream << wxString::Format(wxT(" fo:min-height=\"%d%%\""), attr.GetTextBoxAttr().GetMinSize().GetHeight().GetValue());
        else
            stream << wxToCLocale(wxString::Format(wxT(" fo:min-height=\"%.2fcm\""), wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetMinSize().GetHeight())));
    }
    if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue() > 0)
    {
        if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            stream << wxString::Format(wxT(" fo:max-width=\"%d%%\""), attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue());
        else
            stream << wxToCLocale(wxString::Format(wxT(" fo:max-width=\"%.2fcm\""), wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetMaxSize().GetWidth())));
    }
    if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue() > 0)
    {
        if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            stream << wxString::Format(wxT(" fo:max-height=\"%d%%\""), attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue());
        else
            stream << wxToCLocale(wxString::Format(wxT(" fo:max-height=\"%.2fcm\""), wxRichTextODTHandlerDimToCm(*this, attr.GetTextBoxAttr().GetMaxSize().GetHeight())));
    }
    stream << wxT(">\n");

    OutputContainer(buffer, textBox, stream, containerContext);

    stream << wxT("</draw:text-box>\n");
    // Alt text should be represented in ODT by svg:title. But if we have title AND alt text,
    // map title to svg:title and alt text to svg:desc. Not 100% convinced this is right yet,
    // but our title attribute is a new one and previously alt text mapped to svg:title.

    wxString descr(NormalizeText(textBox->GetProperties().GetPropertyString(wxT("Description")), false));
    wxString title(NormalizeText(textBox->GetProperties().GetPropertyString(wxT("Title")), false));
    if (title.IsEmpty() && !descr.IsEmpty())
    {
        title = descr;
        descr = wxEmptyString;
    }
    if (!title.IsEmpty())
        stream << wxT("<svg:title>") << title << wxT("</svg:title>");
    if (!descr.IsEmpty())
        stream << wxT("<svg:desc>") << descr << wxT("</svg:desc>");

    stream << wxT("</draw:frame>");

    return true;
}

#endif

const wxChar* wxRichTextODTHandler::GetMimeType(int imageType)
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

// exim-style base64 encoder
wxChar* wxRichTextODTHandler::b64enc( unsigned char* input, size_t in_len )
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

/// Create a zip file from actual filenames and corresponding archive names.
bool wxRichTextODTHandler::CreateZipArchive(const wxString& zipArchiveName, const wxArrayString& filenames, const wxArrayString& archiveNames)
{
    // Now copy the files into the archive
    if (wxFileExists(zipArchiveName))
        wxRemoveFile(zipArchiveName);

    wxFFileOutputStream outputStr(zipArchiveName);
    if (!outputStr.Ok())
        return false;

    wxZipOutputStream zipStream(outputStr, -1, wxConvUTF8);

    bool success = true;

    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxString filename = filenames[i];
        wxString archiveName = archiveNames[i];
        
        if (wxFileExists(filename))
        {
            wxZipEntry* zipEntry = new wxZipEntry(archiveName);
            if (archiveName == wxT("mimetype"))
                zipEntry->SetMethod(wxZIP_METHOD_STORE);
            else
                zipEntry->SetMethod(wxZIP_METHOD_DEFLATE);
            zipStream.PutNextEntry(zipEntry);

            if (!FileUtilities::CopyFileToStream(zipStream, filename))
            {
                success = false;
                wxLogError(_("Could not add %s to archive."), (const wxChar*) filename);
            }
        }
    }

    zipStream.Close();
    return success;
}

/// Create meta.xml
bool wxRichTextODTHandler::CreateMetaXml(const wxString& filename, const wxRichTextDocumentProperties& properties)
{
    wxString generator = NormalizeText(properties.m_generator);
    wxString author = NormalizeText(properties.m_author);
    wxString initialCreator = NormalizeText(properties.m_originalCreator);
    wxString title = NormalizeText(properties.m_title);
    wxString description = NormalizeText(properties.m_description);
    wxString subject = NormalizeText(properties.m_subject);
    wxString language = NormalizeText(properties.m_language);
    wxString creationDate = NormalizeText(properties.m_createdDate);
    wxString modificationDate = NormalizeText(properties.m_lastModifiedDate);

    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        wxTextOutputStream stream(fstream, wxEOL_NATIVE
#if wxUSE_UNICODE
            , wxConvUTF8
#endif
            );
        
        stream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>") << wxT("\n");

        // 2020-05-23: attempt to bring the file headings up to date causes corruption error in LO.
        // So for now revert to older format.
#if 0
        stream << wxT("<office:document-meta xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:grddl=\"http://www.w3.org/2003/g/data-view#\" xmlns:ooo=\"http://openoffice.org/2004/office\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" office:version=\"1.2\">\n");
#else
        stream << wxT("<!DOCTYPE office:document-meta PUBLIC \"-//OpenOffice.org//DTD OfficeDocument 1.0//EN\" \"office.dtd\">") << wxT("\n");
        stream << wxT("<office:document-meta xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" xmlns:ooo=\"http://openoffice.org/2004/office\" office:version=\"1.0\">\n") << wxT("\n");
#endif
        stream << wxT(" <office:meta>") << wxT("\n");

        if (!generator.IsEmpty())
            stream << wxT("  <meta:generator>") << generator << wxT("</meta:generator>\n");

        if (!language.IsEmpty())
            stream << wxT("  <dc:language>") << language << wxT("</dc:language>") << wxT("\n");

        // This works
        if (!title.IsEmpty())
            stream << wxT("  <dc:title>") << title << wxT("</dc:title>") << wxT("\n");

        // Wow, this seems to work when transferring to PDF, at least with LibreOffice 3.5,
        // and OpenOffice 3.3.0.
        // See: http://3monkeyweb.com/3monkeys/2007/01/15/openoffice-odt-opened-up-part-2-meta-and-settings/

        if (initialCreator.IsEmpty())
            initialCreator = author;
        
        if (!initialCreator.IsEmpty())
            stream << wxT("  <meta:initial-creator>") << initialCreator << wxT("</meta:initial-creator>") << wxT("\n");

        if (!author.IsEmpty())
            stream << wxT("  <dc:creator>") << author << wxT("</dc:creator>") << wxT("\n");

        if (!creationDate.IsEmpty())
            stream << wxT("  <meta:creation-date>") << creationDate << wxT("</meta:creation-date>") << wxT("\n");

        if (!modificationDate.IsEmpty())
            stream << wxT("  <dc:date>") << modificationDate << wxT("</dc:date>") << wxT("\n");

        if (!subject.IsEmpty())
            stream << wxT("  <dc:subject>") << subject << wxT("</dc:subject>") << wxT("\n");

        if (!description.IsEmpty())
            stream << wxT("  <dc:description>") << description << wxT("</dc:description>") << wxT("\n");

        // keywords: multiple meta:keyword
        wxArrayString keywords = DataUtilities::StringToArray(properties.m_keywords, wxT(",;"));
        size_t i;
        for (i = 0; i < keywords.GetCount(); i++)
        {
            wxString keyword = NormalizeText(keywords[i]);
            stream << wxT("  <meta:keyword>") << keyword << wxT("</meta:keyword>") << wxT("\n");
        }

        // custom properties
        for (i = 0; i < properties.GetDetailedProperties().GetProperties().GetCount(); i++)
        {
            const wxRichTextElement& element = properties.GetDetailedProperties().GetProperties()[i];
            if (!element.GetAttributeValue(wxT("custom-type")).IsEmpty())
            {
                wxString name = element.GetName();
                wxString value = NormalizeText(element.GetAttributeValue(wxT("Value")));
                stream << wxT("    <meta:user-defined meta:name=\"") << name << wxT("\"");
                stream << wxT(" meta:value-type=\"string\">");
                stream << value << wxT("</meta:user-defined>\n");;
            }
        }

        stream << wxT(" </office:meta>") << wxT("\n");
        stream << wxT("</office:document-meta>") << wxT("\n");

        return true;
    }

    return false;    
}

/// Create settings.xml
bool wxRichTextODTHandler::CreateSettingsXml(const wxString& filename)
{
    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        wxTextOutputStream stream(fstream, wxEOL_NATIVE
#if wxUSE_UNICODE
            , wxConvUTF8
#endif
            );
        
        stream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");

        // 2020-05-23: attempt to bring the file headings up to date causes corruption error in LO.
        // So for now revert to older format.
#if 0
        stream << wxT("<office:document-settings xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:ooo=\"http://openoffice.org/2004/office\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:config=\"urn:oasis:names:tc:opendocument:xmlns:config:1.0\" office:version=\"1.2\">\n");
#else
        stream << wxT("<office:document-settings xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:config=\"urn:oasis:names:tc:opendocument:xmlns:config:1.0\" xmlns:ooo=\"http://openoffice.org/2004/office\" office:version=\"1.0\">\n");
#endif
        stream << wxT("</office:document-settings>\n");

        return true;
    }

    return false;
}

/// Create manifest.xml
bool wxRichTextODTHandler::CreateManifestXml(const wxString& filename)
{
    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        wxTextOutputStream stream(fstream, wxEOL_NATIVE
#if wxUSE_UNICODE
            , wxConvUTF8
#endif
            );
        
        stream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        // 2020-05-23: attempt to bring the file headings up to date causes corruption error in LO.
        // So for now revert to older format.
#if 0
        stream << wxT("<manifest:manifest xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\" manifest:version=\"1.2\" xmlns:loext=\"urn:org:documentfoundation:names:experimental:office:xmlns:loext:1.0\">\n");
#else
        stream << wxT("<!DOCTYPE manifest:manifest PUBLIC \"-//OpenOffice.org//DTD Manifest 1.0//EN\" \"Manifest.dtd\">\n");
        stream << wxT("<manifest:manifest xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\">\n");
#endif
        stream << wxT("<manifest:file-entry manifest:media-type=\"application/vnd.oasis.opendocument.text\" manifest:full-path=\"/\"/>\n");
        //stream << wxT("<manifest:file-entry manifest:media-type=\"\" manifest:full-path=\"Pictures/\"/>\n");
        stream << wxT("<manifest:file-entry manifest:media-type=\"text/xml\" manifest:full-path=\"content.xml\"/>\n");
        stream << wxT("<manifest:file-entry manifest:media-type=\"text/xml\" manifest:full-path=\"styles.xml\"/>\n");
        stream << wxT("<manifest:file-entry manifest:media-type=\"text/xml\" manifest:full-path=\"meta.xml\"/>\n");
        stream << wxT("<manifest:file-entry manifest:media-type=\"text/xml\" manifest:full-path=\"settings.xml\"/>\n");

        size_t i;
        for (i = 0; i < m_embeddedObjectNames.GetCount(); i++)
        {
            wxString name(m_embeddedObjectNames[i]);
            stream << wxT("<manifest:file-entry manifest:media-type=\"text/xml\" manifest:full-path=\"") << name << wxT("\"/>\n");
            stream << wxT("<manifest:file-entry manifest:media-type=\"application/vnd.oasis.opendocument.formula\" manifest:full-path=\"") << wxPathOnly(name) << wxT("/\" manifest:version=\"1.2\"/>\n");
        }

        stream << wxT("</manifest:manifest>\n");
        return true;
    }

    return false;
}

/// Create mimetype
bool wxRichTextODTHandler::CreateMimetypeFile(const wxString& filename)
{
    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        wxTextOutputStream stream(fstream, wxEOL_NATIVE
#if wxUSE_UNICODE
            , wxConvUTF8
#endif
            );
        
        stream << wxT("application/vnd.oasis.opendocument.text");
        return true;
    }

    return false;
}

/// Write a paragraph style
bool wxRichTextODTHandler::WriteParagraphStyle(wxTextOutputStream& stream,
                                     wxRichTextParagraphStyleDefinition* pStyle,
                                     wxRichTextStyleSheet* styleSheet,
                                     bool defaultStyle,
                                     const wxRichTextAttr& defaultAttr)
{
    wxRichTextAttr attr;
    // Only have to apply document defaults if there is no base style.
    if (pStyle->GetBaseStyle().IsEmpty())
        attr = defaultAttr;

    attr.Apply(pStyle->GetStyle());

    wxString styleName, nextStyle, parentStyle;
    styleName = pStyle->GetName();
    nextStyle = pStyle->GetNextStyle();
    parentStyle = pStyle->GetBaseStyle();
#ifdef wxHAVE_RICHTEXT2
    wxString masterPageStyle = pStyle->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
    int pageStartNumber = -1;
    if (pStyle->GetProperties().HasProperty(wxT("PageStartNumber")))
        pageStartNumber = (int) pStyle->GetProperties().GetPropertyLong(wxT("PageStartNumber"));
#endif

    if (defaultStyle)
    {
        stream << wxT("<style:default-style style:family=\"paragraph\">\n");
    }
    else
    {
        wxString displayName = NormalizeText(styleName, false /* no line break */);
        stream << wxT("<style:style style:name=\"") << GetODTStyleName(styleName) << wxT("\"");
        if (GetODTStyleName(styleName) != displayName)
            stream << wxT(" style:display-name=\"") << displayName << wxT("\"");
        stream << wxT(" style:family=\"paragraph\"");

        if (!nextStyle.IsEmpty())
            stream << wxT(" style:next-style-name=\"") << GetODTStyleName(nextStyle) << wxT("\"");

        if (!parentStyle.IsEmpty())
            stream << wxT(" style:parent-style-name=\"") << GetODTStyleName(parentStyle) << wxT("\"");

        if (attr.HasListStyleName())
            stream << wxT(" style:list-style-name=\"") << GetODTStyleName(attr.GetListStyleName()) << wxT("\"");

#if wxODT_WRITE_OUTLINES
#if 1
        // New strategy 2019-06-04: only write if matches against the outline, since
        // otherwise chapter headings can be taken from the wrong style if there are multiple
        // default outline levels. See also Tools | Chapter Numbering in LibreOffice, which shows
        // which styles have been determined to belong in the outline - from style:default-outline-level.
#ifdef wxHAVE_RICHTEXT2
        if (GetFlags() & wxRICHTEXT_ODT_HANDLER_USE_OUTLINE)
        {
            int level = GetExtraStyles().GetOutlineStyles().FindLevelForStyle(styleName);
            if (level != -1)
                stream << wxT(" style:default-outline-level=\"") << level+1 << wxT("\"");
        }
#endif
#else
        if (GetFlags() & wxRICHTEXT_ODT_HANDLER_USE_OUTLINE)
        {
            // If we add style:list-style-name="", we can edit the outline in the program, but it doesn't
            // use the standard outline, so breaks automatic numbering via the outline.
            if (attr.HasOutlineLevel() /* && !attr.HasBulletStyle() */)
                // stream << wxT(" style:default-outline-level=\"") << attr.GetOutlineLevel()+1 << wxT("\" style:list-style-name=\"\"");
                stream << wxT(" style:default-outline-level=\"") << attr.GetOutlineLevel()+1 << wxT("\"");
#ifdef wxHAVE_RICHTEXT2
            else
            {
                // We can also deduce an outline from the default outline styles
                int level = GetExtraStyles().GetOutlineStyles().FindLevelForStyle(styleName);
                if (level != -1)
                    //stream << wxT(" style:default-outline-level=\"") << level+1 << wxT("\" style:list-style-name=\"\"");
                    stream << wxT(" style:default-outline-level=\"") << level+1 << wxT("\"");
            }
#endif
        }
#endif
#endif

#ifdef wxHAVE_RICHTEXT2
        if (!masterPageStyle.IsEmpty() && GetExtraStyles().FindMasterPageStyle(masterPageStyle))
            stream << wxT(" style:master-page-name=\"") << GetODTStyleName(masterPageStyle) << wxT("\"");
#endif

        stream << wxT(">\n");
    }

    // Paragraph styles
    stream << wxT("<style:paragraph-properties");

    if (m_widows > -1)
    {
        stream << wxT(" fo:widows=\"") << wxString::Format(wxT("%d"), m_widows) << wxT("\"");
    }

    if (m_orphans > -1)
    {
        stream << wxT(" fo:orphans=\"") << wxString::Format(wxT("%d"), m_orphans) << wxT("\"");
    }

#ifdef wxHAVE_RICHTEXT2
    // See whether this paragraph is register-true reference style
    int p;
    // Now write custom page layout styles
    for (p = 0; p < (int) GetExtraStyles().GetPageLayoutStyles().GetCount(); p++)
    {
        const wxRichTextPageLayoutStyle& style = GetExtraStyles().GetPageLayoutStyles()[p];
        if (style.GetRegisterTrue() && style.GetRegisterTrueParagraphStyle() == styleName)
        {
            stream << wxT(" style:register-true=\"true\"");
            break;
        }
    }
#endif

    // For now, left indent is used to specify list level and so cannot also be used to
    // indent the paragraph. Therefore, don't emit indentation for paragraph styles
    // that refer back to a list style - OpenOffice will do the list item indentation
    // automatically by virtue of the level.
    if (attr.HasLeftIndent() && !attr.HasListStyleName())
    {
        wxString indentStr;
        indentStr << wxToCLocale(wxString::Format(wxT("%.1f"), (float) ((attr.GetLeftIndent() + attr.GetLeftSubIndent())/10.0)));
        stream << wxT(" fo:margin-left=\"") << indentStr << wxT("mm\"");

        // First line indent
        if (attr.GetLeftSubIndent() == 0)
            stream << wxT(" fo:text-indent=\"0mm\"");
        else
            stream << wxT(" fo:text-indent=\"") << wxToCLocale(wxString::Format(wxT("%.1f"), (float) - (attr.GetLeftSubIndent()/10.0))) << wxT("mm\"");

        // stream << wxT(" style:auto-text-indent=\"false\"\n");
    }
    
    if (attr.HasRightIndent())
        stream << wxT(" fo:margin-right=\"") << wxToCLocale(wxString::Format(wxT("%.1f"), (float) (attr.GetRightIndent()/10.0))) << wxT("mm\"");

    if (attr.HasParagraphSpacingBefore())
    {
        stream << wxT(" fo:margin-top=\"") << wxToCLocale(wxString::Format(wxT("%.1f"), (float) (attr.GetParagraphSpacingBefore()/10.0))) << wxT("mm\"");
    }

    if (attr.HasParagraphSpacingAfter())
    {
        stream << wxT(" fo:margin-bottom=\"") << wxToCLocale(wxString::Format(wxT("%.1f"), (float) (attr.GetParagraphSpacingAfter()/10.0))) << wxT("mm\"");
    }

    /* Line spacing in rich text attributes is single/double etc. whereas in ODT it's an absolute
     * size. We have to estimate it assuming an arbitrary point size.
     */

    if (attr.HasLineSpacing() && (GetAllowedAttributes() & wxTEXT_ATTR_LINE_SPACING))
    {
        if (attr.GetLineSpacing() == wxTEXT_ATTR_LINE_SPACING_NORMAL)
        {
            // Do nothing. Or rather, specify normal line spacing, in case we need to
            // override a parent style.
            stream << wxT(" fo:line-height=\"100%\"");
        }
        else
        {
            //int lineSpacing = (int) (12.0 * ((attr.GetLineSpacing() - 10.0)/ 10.0));
            int lineSpacing = 10 * attr.GetLineSpacing();
            stream << wxT(" fo:line-height=\"") << wxString::Format(wxT("%d"), lineSpacing) << wxT("%\"");
        }
    }

    if (attr.HasPageBreak())
    {
        stream << wxT(" fo:break-before=\"page\"");
    }

#ifdef wxHAVE_RICHTEXT2
    if (attr.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER) || (pStyle && IsPageBreakAfterSuppressing(pStyle->GetName())))
    {
        stream << wxT(" fo:keep-with-next=\"always\"");
    }
#endif

    if (attr.HasAlignment())
    {
        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            stream << wxT(" fo:text-align=\"center\"");

        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_LEFT)
            stream << wxT(" fo:text-align=\"start\"");

        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            stream << wxT(" fo:text-align=\"end\"");

        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
            stream << wxT(" fo:text-align=\"justify\"");
    }
#ifdef wxHAVE_RICHTEXT2
    if (pageStartNumber > -1)
    {
        stream << wxT(" style:page-number=\"") << wxString::Format(wxT("%d"), pageStartNumber) << wxT("\"");
    }
    else if (!masterPageStyle.IsEmpty())
    {
        // See if we can find a starting number
        wxRichTextMasterPageStyle* masterPageStyleDef = GetExtraStyles().FindMasterPageStyle(masterPageStyle);
        if (masterPageStyleDef)
        {
            wxRichTextPageLayoutStyle* pageLayoutStyle = GetExtraStyles().FindPageLayoutStyle(masterPageStyleDef->GetPageLayoutName());
            if (pageLayoutStyle && pageLayoutStyle->GetSpecifyStartNumber())
            {
                stream << wxT(" style:page-number=\"") << wxString::Format(wxT("%d"), pageLayoutStyle->GetStartNumber()) << wxT("\"");
            }
        }
    }
#endif

    if (GetLineNumberingStyle().GetEnabled())
    {
        if (GetLineNumberingStyle().ExcludeFromNumbering(pStyle->GetName()))
            stream << wxT(" text:number-lines=\"false\"");

        if (GetLineNumberingStyle().RestartNumbering(pStyle->GetName()))
            stream << wxT(" text:line-number=\"1\"");
    }

    stream << wxT(">\n"); // End of _start_ tag of paragraph-properties

    if (attr.HasTabs())
    {
        stream << wxT("<style:tab-stops>\n");
        size_t i;
        for (i = 0; i < attr.GetTabs().GetCount(); i++)
        {
            stream << wxT("  <style:tab-stop style:position=\"") << wxToCLocale(wxString::Format(wxT("%.1f"), (float) (attr.GetTabs()[i]/10.0))) << wxT("mm\" style:type=\"left\"/>\n");
        }
        stream << wxT("</style:tab-stops>\n");
    }

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr advancedAttr;
    advancedAttr.CopyFrom(pStyle->GetProperties());
    if (advancedAttr.HasDropCaps() && advancedAttr.GetDropCapsEnabled() &&
        (advancedAttr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_DROP_CAPS))
    {
        stream << wxT("<style:drop-cap");
        stream << wxT(" style:lines=\"") << wxString::Format(wxT("%d"), advancedAttr.m_dropCapsLineCount) << wxT("\"");
        if (advancedAttr.m_dropCapsWordCount > 0)
            stream << wxT(" style:length=\"word\"");
        else if (advancedAttr.m_dropCapsCharCount > 1 && (advancedAttr.m_dropCapsWordCount == 0))
            stream << wxT(" style:length=\"") << wxString::Format(wxT("%d"), advancedAttr.m_dropCapsCharCount) << wxT("\"");
        if (!advancedAttr.m_dropCapsSpaceToText.IsEmpty())
        {
            // Convert units from CSS-style units
            wxRichTextHTMLAdvHandler htmlHandler;
            double unitsInMM = htmlHandler.ParseDimension(advancedAttr.m_dropCapsSpaceToText);
            stream << wxT(" style:distance=\"") << wxString::Format(wxT("%.2fmm"), unitsInMM) << wxT("\"");
        }
        if (!advancedAttr.m_dropCapsCharacterStyle.IsEmpty())
        {
            stream << wxT(" style:style-name=\"") << GetODTStyleName(advancedAttr.m_dropCapsCharacterStyle) << wxT("\"");
        }
        stream << wxT("/>");
    }
#endif

    // End of paragraph text properties
    stream << wxT("</style:paragraph-properties>\n");

    // Write text properties
    WriteTextStyleProperties(stream, pStyle, styleSheet, defaultStyle, pStyle->GetBaseStyle().IsEmpty() ? defaultAttr : wxRichTextAttr());

    if (defaultStyle)
    {
        stream << wxT("</style:default-style>\n");
    }
    else
    {
        stream << wxT("</style:style>\n");
    }

    return true;
}

/// Write a character style
bool wxRichTextODTHandler::WriteCharacterStyle(wxTextOutputStream& stream,
                                     wxRichTextCharacterStyleDefinition* cStyle,
                                     wxRichTextStyleSheet* styleSheet)
{
    // const wxRichTextAttr& attr = cStyle->GetStyle();

    wxString styleName = cStyle->GetName();
    wxString parentStyle = cStyle->GetBaseStyle();
    wxString displayName = NormalizeText(styleName, false /* no line break */);

    stream << wxT("<style:style style:name=\"") << GetODTStyleName(styleName) << wxT("\"");
    if (GetODTStyleName(styleName) != displayName)
        stream << wxT(" style:display-name=\"") << displayName << wxT("\"");
    stream << wxT(" style:family=\"text\"");

    if (!parentStyle.IsEmpty())
        stream << wxT(" style:parent-style-name=\"") << GetODTStyleName(parentStyle) << wxT("\"");

    stream << wxT(">\n");

    WriteTextStyleProperties(stream, cStyle, styleSheet, false);

    stream << wxT("</style:style>\n");

    return true;
}

/// Write a list style
bool wxRichTextODTHandler::WriteListStyle(wxTextOutputStream& stream,
                                     wxRichTextListStyleDefinition* lStyle,
                                     wxRichTextStyleSheet* styleSheet)
{
    wxString styleName, nextStyle, parentStyle;
    styleName = lStyle->GetName();

    wxString displayName = NormalizeText(styleName, false /* no line break */);

/* No next or parent style for ODT lists
    nextStyle = lStyle->GetNextStyle();
    parentStyle = lStyle->GetBaseStyle();
*/

    stream << wxT("<text:list-style style:name=\"") << GetODTStyleName(styleName) << wxT("\"");
    if (GetODTStyleName(styleName) != displayName)
        stream << wxT(" style:display-name=\"") << displayName << wxT("\"");

    stream << wxT(">\n");
    
    // There are no text or paragraph properties associated with an ODT list style;
    // these will have to be merged with the paragraph style used by paragraphs
    // within list items. When we define an automatic paragraph style for
    // each item, we will merge in both the list properties, and the list level
    // properties. We could in fact define a new style for each level, which
    // specific automatic paragraph styles could inherit from, but that's
    // probably overcomplicated.

    // WriteTextStyleProperties(stream, lStyle, styleSheet, false);

    int i;
    for (i = 0; i < lStyle->GetLevelCount(); i++)
    {
        wxRichTextAttr& levelAttr = * (lStyle->GetLevelAttributes(i));

        bool isNumeric = 0 != (levelAttr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER|wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER|wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER));
        wxString textStyle;

        if (isNumeric)
        {
            // Is numeric
            stream << wxT("<text:list-level-style-number");
            textStyle = wxT("Numbering_20_Symbols");
        }
        else
        {
            // Is bullet
            stream << wxT("<text:list-level-style-bullet");
            textStyle = wxT("Bullet_20_Symbols");
        }

        stream << wxT(" text:level=\"") << (i+1) << wxT("\"");

        stream << wxT(" text:style-name=\"") << GetODTStyleName(textStyle) << wxT("\"");

        wxString prefix(wxT(" "));
        if (levelAttr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PARENTHESES)
            prefix += wxT("(");
        
        wxString suffix;
        if (levelAttr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PERIOD)
            suffix += wxT(".");
        if (levelAttr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_PARENTHESES|wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS))
            suffix += wxT(")");
        suffix += wxT(" ");
        
        stream << wxT(" style:num-prefix=\"") << prefix << wxT("\"");
        stream << wxT(" style:num-suffix=\"") << suffix << wxT("\"");

        if (isNumeric)
        {
            wxString numFormat = GetNumberFormat(levelAttr.GetBulletStyle());
            // Should be some number format
            if (numFormat.IsEmpty())
                numFormat = wxT("1");

            stream << wxT(" style:num-format=\"") << numFormat << wxT("\">\n");
        }
        else
        {
            wxString bullet;
            if (levelAttr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_SYMBOL)
            {
                bullet = levelAttr.GetBulletText().Mid(0,1);

                // Can't be e.g. '7' or fails to load
                if (bullet.IsEmpty() || (bullet[0] < 32))
                {
                    wxChar ch = 0x2022;
                    bullet = wxString(ch);
                }
            }
            else if (levelAttr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_STANDARD)
            {
                bullet = GetBulletInfo().FindBulletSymbolForName(levelAttr.GetBulletName());
                if (bullet.IsEmpty())
                    bullet = GetBulletInfo().FindBulletSymbolForName(wxT("standard/circle"));
                // Can't be e.g. '7' or fails to load
                if (bullet.IsEmpty() || (bullet[0] < 32))
                {
                    wxChar ch = 0x2022;
                    bullet = wxString(ch);
                }
            }
            else
            {
                // Other types are not supported
                bullet = wxT("*");
            }
            stream << wxT(" text:bullet-char=\"") << bullet << wxT("\"");
            stream << wxT(">\n");

            wxString fontName = levelAttr.GetBulletFont();
            if (!fontName)
                fontName = GetBulletInfo().GetBulletFont();

            stream << wxT("  <style:text-properties style:font-name=\"") << fontName << wxT("\"/>\n");
        }

        if (levelAttr.HasLeftIndent())
        {
            double spaceBefore = levelAttr.GetLeftIndent()/ 10.0;
            stream << wxT("<style:list-level-properties");
            stream << wxT(" text:space-before=\"") << wxToCLocale(wxString::Format(wxT("%.2g"), spaceBefore)) << wxT("mm\"");

            if (levelAttr.GetLeftSubIndent() > 0)
            {
                double minLabelWidth = levelAttr.GetLeftSubIndent() / 10.0;
                stream << wxT(" text:min-label-width=\"") << wxToCLocale(wxString::Format(wxT("%.2g"), minLabelWidth)) << wxT("mm\"");
            }
            stream << wxT("/>\n");
        }
        
        if (isNumeric)
            stream << wxT("</text:list-level-style-number>\n");
        else
            stream << wxT("</text:list-level-style-bullet>\n");
    }

    stream << wxT("</text:list-style>\n");

    return true;
}

// Converts a bullet style to an ODT number format
wxString wxRichTextODTHandler::GetNumberFormat(int flags)
{
    wxString numFormat;
    if (flags & wxTEXT_ATTR_BULLET_STYLE_ARABIC)
        numFormat = wxT("1");
    else if (flags & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
        numFormat = wxT("A");
    else if (flags & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
        numFormat = wxT("a");
    else if (flags & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
        numFormat = wxT("I");
    else if (flags & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
        numFormat = wxT("i");

    // No, must be able to specify the empty string for no numbering.
    //if (numFormat.IsEmpty())
    //    numFormat = wxT("1");
    return numFormat;
}

static inline bool wxTextEffectEnabled(const wxRichTextAttr& attr, int effect)
{
    return (attr.HasTextEffect(effect) && (attr.GetTextEffects() & effect) == effect);
}

static inline bool wxTextEffectDisabled(const wxRichTextAttr& attr, int effect)
{
    return (attr.HasTextEffect(effect) && (attr.GetTextEffects() & effect) == 0);
}

/// Write text properties
bool wxRichTextODTHandler::WriteTextStyleProperties(wxTextOutputStream& stream,
                                     wxRichTextStyleDefinition* pStyle,
                                     wxRichTextStyleSheet* styleSheet,
                                     bool defaultStyle,
                                     const wxRichTextAttr& defaultAttr)
{
    bool hasAsian = false; // TODO

    // 2020-06-02: apply the default, which might come from the overall defaults
    // defined in the style sheet.
#if 1
    wxRichTextAttr attr = defaultAttr;
    attr.Apply(pStyle->GetStyle());
#else
    const wxRichTextAttr& attr = pStyle->GetStyle();
#endif

    // Character properties
    stream << wxT("<style:text-properties");

    if (attr.HasTextEffects())
    {
        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_CAPITALS))
            stream << wxT(" fo:text-transform=\"uppercase\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_CAPITALS))
            stream << wxT(" fo:text-transform=\"none\"");
        else if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
            stream << wxT(" fo:font-variant=\"small-caps\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
            stream << wxT(" fo:font-variant=\"normal\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_SHADOW))
            stream << wxT(" fo:text-shadow=\"1pt 1pt\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_SHADOW))
            stream << wxT(" fo:text-shadow=\"none\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_OUTLINE))
            stream << wxT(" style:text-outline=\"true\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_OUTLINE))
            stream << wxT(" style:text-outline=\"false\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_SUPERSCRIPT))
            stream << wxT(" style:text-position=\"super\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_SUBSCRIPT))
            stream << wxT(" style:text-position=\"sub\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_EMBOSS))
            stream << wxT(" style:font-relief=\"embossed\"");
        else if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_ENGRAVE))
            stream << wxT(" style:font-relief=\"engraved\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_EMBOSS) || wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_ENGRAVE))
            stream << wxT(" style:font-relief=\"none\"");

        if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_STRIKETHROUGH))
            stream << wxT(" style:text-line-through-style=\"solid\"");
        else if (wxTextEffectEnabled(attr, wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH))
            stream << wxT(" style:text-line-through-style=\"double\"");
        else if (wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_STRIKETHROUGH) || wxTextEffectDisabled(attr, wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH))
            stream << wxT(" style:text-line-through-style=\"none\"");
    }

    if (attr.HasFontItalic())
    {
        if (attr.GetFontStyle() == wxFONTSTYLE_ITALIC)
            stream << wxT(" fo:font-style=\"italic\"");
        else
            stream << wxT(" fo:font-style=\"normal\"");
    }

    if (attr.HasFontWeight())
    {
        if (attr.GetFontWeight() == wxFONTWEIGHT_BOLD)
            stream << wxT(" fo:font-weight=\"bold\"");
        else
            stream << wxT(" fo:font-weight=\"normal\"");
    }

    if (attr.HasFontUnderlined())
    {
        if (attr.GetFontUnderlined())
            stream << wxT(" style:text-underline-style=\"solid\" style:text-underline-width=\"auto\" style:text-underline-color=\"font-color\"");
            // stream << wxT(" style:text-underline-style=\"single\" style:text-underline-color=\"font-color\"");
        else
            stream << wxT(" style:text-underline-style=\"none\"");
    }

    if (attr.HasFontFaceName())
    {
        wxString fontFace = NormalizeText(attr.GetFontFaceName());
        
        if (!fontFace.IsEmpty())
        {
            wxString asian;
            if (hasAsian) // TODO
                asian = wxT("-asian");
            stream << wxT(" style:font-name") << asian << wxT("=\"") << fontFace << wxT("\"");
        }
    }
    
    if (attr.HasFontSize())
    {
#ifdef wxHAVE_RICHTEXT2
        if (attr.HasFontPixelSize())
        {
            int pxSize = attr.GetFontSize();
            wxString strPxSize;
            strPxSize.Printf(wxT("%dpx"), pxSize);
            stream << wxT(" fo:font-size=\"") << strPxSize << wxT("\"");
        }
        else
#endif
        {
            int pointSize = attr.GetFontSize() + m_textSizeAdjustment/10;
            wxString strPtSize;
            strPtSize.Printf(wxT("%dpt"), pointSize);
            stream << wxT(" fo:font-size=\"") << strPtSize << wxT("\"");
        }
    }

    if (attr.HasTextColour() && (GetAllowedAttributes() & wxTEXT_ATTR_TEXT_COLOUR))
    {
        wxString colour = attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX);
        stream << wxT(" fo:color=\"") << colour << wxT("\"");
    }

    if (attr.HasBackgroundColour() && (GetAllowedAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        wxString colour = attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
        stream << wxT(" fo:background-color=\"") << colour << wxT("\"");
    }

#ifdef wxHAVE_RICHTEXT2
    if (pStyle->GetProperties().HasProperty(wxT("Letter spacing")))
    {
        wxString value = pStyle->GetProperties().GetProperty(wxT("Letter spacing"));
        if (value != wxT("normal") && value != wxT("inherited") && value != wxT("initial"))
        {
            stream << wxT(" fo:letter-spacing=\"") << value << wxT("\"");
        }
    }
#endif

    // Don't add default hyphenation if default style, or can't switch off.
    if (
#ifdef wxHAVE_RICHTEXT2
        !pStyle->GetStyle().HasTextEffect(wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION) &&
#endif
        !IsHyphenationSuppressing(pStyle->GetName()) &&
        !defaultStyle)
    {
        stream << wxT(" fo:hyphenate=\"true\" fo:hyphenation-remain-char-count=\"2\" fo:hyphenation-push-char-count=\"2\"");
    }

    if (defaultStyle)
    {
        // Global language
        if (!m_properties.m_language.IsEmpty())
        {
            wxString l = m_properties.m_language;
            l.Replace(wxT("_"), wxT("-"));

            wxString language, country;
            
            if (l.Find(wxT('-')) != wxNOT_FOUND)
            {
                language = l.BeforeFirst(wxT('-'));
                country = l.AfterLast(wxT('-'));
            }
            else
                language = l;
            
            if (!language.IsEmpty())
                stream << wxT(" fo:language=\"") << language << wxT("\"");
            if (!country.IsEmpty())
                stream << wxT(" fo:country=\"") << country << wxT("\"");
        }

        // If we eventually make colour user-settable, we'll move some of this
        // up
        // stream << wxT(" fo:color=\"#000000\" fo:language=\"en\" fo:country=\"US\" style:font-name-complex=\"Arial Unicode MS\" style:font-size-complex=\"12pt\" style:language-complex=\"none\" style:country-complex=\"none\" fo:hyphenate=\"false\" fo:hyphenation-remain-char-count=\"2\" fo:hyphenation-push-char-count=\"2\" fo:hyphenation-ladder-count=\"no-limit\" style:text-autospace=\"ideograph-alpha\" style:punctuation-wrap=\"hanging\" style:line-break=\"strict\" style:tab-stop-distance=\"2.205cm\"\n");
    }

    stream << wxT("/>\n");

    return true;
}

#ifdef wxHAVE_RICHTEXT2

static wxString wxRichTextODTHandlerGetBorderSpec(wxRichTextODTHandler& handler, const wxTextAttrBorder& border)
{
    if (border.IsValid())
    {
        wxString borderWidth(wxT("thin"));
        wxString borderStyle(wxT("solid"));
        wxString borderColour(wxT("#000000"));

        if (border.HasWidth() && border.GetWidth().IsValid())
        {
            if (border.GetWidth().GetValue() == wxTEXT_BOX_ATTR_BORDER_THIN)
                borderWidth = wxT("thin");
            else if (border.GetWidth().GetValue() == wxTEXT_BOX_ATTR_BORDER_THICK)
                borderWidth = wxT("thick");
            else if (border.GetWidth().GetValue() == wxTEXT_BOX_ATTR_BORDER_MEDIUM)
                borderWidth = wxT("thin");
            else if (border.GetWidth().GetValue() > 0)
            {
                wxTextAttrDimensionConverter converter(handler.GetDPI());

                if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                {
                    borderWidth = wxToCLocale(wxString::Format(wxT("%.2fmm"), converter.ConvertPixelsToTenthsMM(border.GetWidth().GetValue())/10.0));
                    // Doesn't seem to like pixels
                    // borderWidth = wxString::Format(wxT("%dpx"), border.GetWidth().GetValue());
                }
                else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                    borderWidth = wxToCLocale(wxString::Format(wxT("%.2fmm"), float(border.GetWidth().GetValue())/10.0));
                else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_POINTS)
                    borderWidth = wxString::Format(wxT("%dpt"), (int) border.GetWidth().GetValue());
                else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
                    borderWidth = wxToCLocale(wxString::Format(wxT("%.2fpt"), float(border.GetWidth().GetValue())/100.0));
            }
        }

        if (border.HasStyle())
        {
            if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_SOLID)
                borderStyle = wxT("solid");
            else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOUBLE)
                borderStyle = wxT("double");
            else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DASHED)
                borderStyle = wxT("dashed");
            else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOTTED)
                borderStyle = wxT("dotted");
            else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_NONE)
                borderStyle = wxT("none");
            else
                borderStyle = wxT("solid");
        }

        if (border.HasColour())
        {
            wxColour col(border.GetColour());
            borderColour = col.GetAsString(wxC2S_HTML_SYNTAX);
        }

        return borderWidth + wxT(" ") + borderStyle + wxT(" ") + borderColour;
    }
    return wxEmptyString;
}

/// Write a box style
bool wxRichTextODTHandler::WriteBoxStyle(wxTextOutputStream& stream,
                                         wxRichTextBoxStyleDefinition* bStyle,
                                         wxRichTextStyleSheet* styleSheet)
{
    wxString masterPageStyle = bStyle->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
    int pageStartNumber = -1;
    if (bStyle->GetProperties().HasProperty(wxT("PageStartNumber")))
        pageStartNumber = (int) bStyle->GetProperties().GetPropertyLong(wxT("PageStartNumber"));

    wxString boxStyleType = wxT("Graphic");

    if (bStyle->GetProperties().HasProperty(wxT("BoxStyleType")))
        boxStyleType = bStyle->GetProperties().GetPropertyString(wxT("BoxStyleType"));

    wxString styleFamily;
    wxString parentStyleName;
    wxString propertiesElementName;

    if (boxStyleType == wxT("Graphic"))
    {
        styleFamily = wxT("graphic");
        propertiesElementName = wxT("style:graphic-properties");
        parentStyleName = wxT("Graphics");
    }
    else if (boxStyleType == wxT("Table"))
    {
        styleFamily = wxT("table");
        propertiesElementName = wxT("style:table-properties");
    }
    else if (boxStyleType == wxT("Row"))
    {
        styleFamily = wxT("table-row");
        propertiesElementName = wxT("style:table-row-properties");
    }
    else if (boxStyleType == wxT("Column"))
    {
        styleFamily = wxT("table-column");
        propertiesElementName = wxT("style:table-column-properties");
    }
    else if (boxStyleType == wxT("Cell"))
    {
        styleFamily = wxT("table-cell");
        propertiesElementName = wxT("style:table-cell-properties");
    }

    double marginTop = 0.0, marginBottom = 0.0, marginLeft = 0.0, marginRight = 0.0;
    double paddingTop = 0.0, paddingBottom = 0.0, paddingLeft = 0.0, paddingRight = 0.0;
    double width = 0.0, height = 0.0;

    const wxRichTextAttr& attr = bStyle->GetStyle();
    wxTextBoxAttr box = attr.GetTextBoxAttr();

    wxRichTextAttr combinedAttr = bStyle->GetStyleMergedWithBase(styleSheet);
    wxTextBoxAttr combinedAttrBox = combinedAttr.GetTextBoxAttr();

    if (boxStyleType == wxT("Table"))
    {
        // Alas, no overall border or padding between overall border and cells.
        box.GetBorder().Reset();
        box.GetPadding().Reset();
    }

    marginTop = wxRichTextODTHandlerDimToCm(*this, box.GetTopMargin());
    marginBottom = wxRichTextODTHandlerDimToCm(*this, box.GetBottomMargin());
    marginLeft = wxRichTextODTHandlerDimToCm(*this, box.GetLeftMargin());
    marginRight = wxRichTextODTHandlerDimToCm(*this, box.GetRightMargin());

    paddingTop = wxRichTextODTHandlerDimToCm(*this, box.GetTopPadding());
    paddingBottom = wxRichTextODTHandlerDimToCm(*this, box.GetBottomPadding());
    paddingLeft = wxRichTextODTHandlerDimToCm(*this, box.GetLeftPadding());
    paddingRight = wxRichTextODTHandlerDimToCm(*this, box.GetRightPadding());

    width = wxRichTextODTHandlerDimToCm(*this, box.GetWidth());
    height = wxRichTextODTHandlerDimToCm(*this, box.GetHeight());

    if (boxStyleType != wxT("Cell") && boxStyleType != wxT("Table") &&
        boxStyleType != wxT("Row") && boxStyleType != wxT("Column"))
    {
        // In a text box, padding will not be shown unless there is a border. So fake
        // a border if necessary after looking at the combined attributes to check a base style
        // doesn't supply them.
        if (!combinedAttrBox.GetTopBorder().IsValid() || (combinedAttrBox.GetTopBorder().GetWidth().GetValue() == 0))
        {
            box.GetTopBorder().GetWidth().SetValue(10, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            if (attr.HasBackgroundColour())
                box.GetTopBorder().SetColour(attr.GetBackgroundColour());
            else
                box.GetTopBorder().SetColour(*wxWHITE);
            box.GetTopBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
        }
        if (!combinedAttrBox.GetBottomBorder().IsValid() || (combinedAttrBox.GetBottomBorder().GetWidth().GetValue() == 0))
        {
            box.GetBottomBorder().GetWidth().SetValue(10, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            if (attr.HasBackgroundColour())
                box.GetBottomBorder().SetColour(attr.GetBackgroundColour());
            else
                box.GetBottomBorder().SetColour(*wxWHITE);
            box.GetBottomBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
        }
        if (!combinedAttrBox.GetLeftBorder().IsValid() || (combinedAttrBox.GetLeftBorder().GetWidth().GetValue() == 0))
        {
            box.GetLeftBorder().GetWidth().SetValue(10, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            if (attr.HasBackgroundColour())
                box.GetLeftBorder().SetColour(attr.GetBackgroundColour());
            else
                box.GetLeftBorder().SetColour(*wxWHITE);
            box.GetLeftBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
        }
        if (!combinedAttrBox.GetRightBorder().IsValid() || (combinedAttrBox.GetRightBorder().GetWidth().GetValue() == 0))
        {
            box.GetRightBorder().GetWidth().SetValue(10, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            if (attr.HasBackgroundColour())
                box.GetRightBorder().SetColour(attr.GetBackgroundColour());
            else
                box.GetRightBorder().SetColour(*wxWHITE);
            box.GetRightBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
        }
    }

    wxString styleName = bStyle->GetName();
    wxString displayName = NormalizeText(bStyle->GetName());

    if (!bStyle->GetBaseStyle().IsEmpty())
        parentStyleName = bStyle->GetBaseStyle();

    stream << wxT("<style:style style:name=\"") << GetODTStyleName(styleName) << wxT("\" style:family=\"") << styleFamily << wxT("\"");
    if (GetODTStyleName(styleName) != displayName)
        stream << wxT(" style:display-name=\"") << displayName << wxT("\"");
    if (!parentStyleName.IsEmpty())
        stream << wxT(" style:parent-style-name=\"") << GetODTStyleName(parentStyleName) << wxT("\"");

    if (!masterPageStyle.IsEmpty() && GetExtraStyles().FindMasterPageStyle(masterPageStyle))
        stream << wxT(" style:master-page-name=\"") << GetODTStyleName(masterPageStyle) << wxT("\"");

    stream << wxT(">\n");
    stream << wxT("    <") << propertiesElementName << wxT(" ");
    
    if (marginTop != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:margin-top=\"%.2fcm\" "), marginTop));
    if (marginBottom != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:margin-bottom=\"%.2fcm\" "), marginBottom));
    if (marginLeft != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:margin-left=\"%.2fcm\" "), marginLeft));
    if (marginRight != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:margin-right=\"%.2fcm\" "), marginRight));

    if (paddingTop != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:padding-top=\"%.2fcm\" "), paddingTop));
    if (paddingBottom != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:padding-bottom=\"%.2fcm\" "), paddingBottom));
    if (paddingLeft != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:padding-left=\"%.2fcm\" "), paddingLeft));
    if (paddingRight != 0.0)
        stream << wxToCLocale(wxString::Format(wxT("fo:padding-right=\"%.2fcm\" "), paddingRight));

    if (propertiesElementName == wxT("style:graphic-properties"))
    {
        if (box.GetMinSize().GetWidth().IsValid() && box.GetMinSize().GetWidth().GetValue() > 0)
        {
            if (box.GetMinSize().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                stream << wxString::Format(wxT("fo:min-width=\"%d%%\" "), box.GetMinSize().GetWidth().GetValue());
            else
                stream << wxToCLocale(wxString::Format(wxT("fo:min-width=\"%.2fcm\" "), wxRichTextODTHandlerDimToCm(*this, box.GetMinSize().GetWidth())));
        }
        if (box.GetMinSize().GetHeight().IsValid() && box.GetMinSize().GetHeight().GetValue() > 0)
        {
            if (box.GetMinSize().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                stream << wxString::Format(wxT("fo:min-height=\"%d%%\" "), box.GetMinSize().GetHeight().GetValue());
            else
                stream << wxToCLocale(wxString::Format(wxT("fo:min-height=\"%.2fcm\" "), wxRichTextODTHandlerDimToCm(*this, box.GetMinSize().GetHeight())));
        }
        if (box.GetMaxSize().GetWidth().IsValid() && box.GetMaxSize().GetWidth().GetValue() > 0)
        {
            if (box.GetMaxSize().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                stream << wxString::Format(wxT("fo:max-width=\"%d%%\" "), box.GetMaxSize().GetWidth().GetValue());
            else
                stream << wxToCLocale(wxString::Format(wxT("fo:max-width=\"%.2fcm\" "), wxRichTextODTHandlerDimToCm(*this, box.GetMaxSize().GetWidth())));
        }
        if (box.GetMaxSize().GetHeight().IsValid() && box.GetMaxSize().GetHeight().GetValue() > 0)
        {
            if (box.GetMaxSize().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
                stream << wxString::Format(wxT("fo:max-height=\"%d%%\" "), box.GetMaxSize().GetHeight().GetValue());
            else
                stream << wxToCLocale(wxString::Format(wxT("fo:max-height=\"%.2fcm\" "), wxRichTextODTHandlerDimToCm(*this, box.GetMaxSize().GetHeight())));
        }
    }

    if (box.GetLeftBorder().IsValid() && box.GetLeftBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, box.GetLeftBorder()));
        stream << wxT("fo:border-left=\"") << s << wxT("\" ");
    }
    else if (boxStyleType == wxT("Cell"))
        stream << wxT("fo:border-left=\"none\" ");

    if (box.GetRightBorder().IsValid() && box.GetRightBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, box.GetRightBorder()));
        stream << wxT("fo:border-right=\"") << s << wxT("\" ");
    }
    else if (boxStyleType == wxT("Cell"))
        stream << wxT("fo:border-right=\"none\" ");

    if (box.GetTopBorder().IsValid() && box.GetTopBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, box.GetTopBorder()));
        stream << wxT("fo:border-top=\"") << s << wxT("\" ");
    }
    else if (boxStyleType == wxT("Cell"))
        stream << wxT("fo:border-top=\"none\" ");

    if (box.GetBottomBorder().IsValid() && box.GetBottomBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, box.GetBottomBorder()));
        stream << wxT("fo:border-bottom=\"") << s << wxT("\" ");
    }
    else if (boxStyleType == wxT("Cell"))
        stream << wxT("fo:border-bottom=\"none\" ");

    if (attr.HasBackgroundColour() && (GetAllowedAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        wxString colour = attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
        stream << wxT("fo:background-color=\"") << colour << wxT("\" ");
    }
    else
    {
        // Make it transparent
        stream << wxT("fo:background-color=\"#ffffff\" style:background-transparency=\"100%\" ");
    }

#if wxRICHTEXT_USE_SHADOW
    if (attr.GetTextBoxAttr().GetShadow().IsValid())
    {
        wxString shadowStyle;
        wxColour colour(*wxLIGHT_GREY);
        if (attr.GetTextBoxAttr().GetShadow().HasColour())
            colour = attr.GetTextBoxAttr().GetShadow().GetColour();
        if (attr.GetTextBoxAttr().GetShadow().GetOpacity().IsValid())
        {
            // Let's pretend our background is always white. Calculate a colour value
            // from this and the opacity.
            double p = attr.GetTextBoxAttr().GetShadow().GetOpacity().GetValue() / 100.0;
            colour.Set((1.0 - p)*255 + p*colour.Red(), (1.0 - p)*255 + p*colour.Green(), (1.0 - p)*255 + p*colour.Blue());
        }

        shadowStyle << colour.GetAsString(wxC2S_HTML_SYNTAX);
        shadowStyle << wxT(" ");
        shadowStyle << wxRichTextPageLayoutStyle::GetCm(attr.GetTextBoxAttr().GetShadow().GetOffsetX(), wxT("0cm"));
        shadowStyle << wxT(" ");
        shadowStyle << wxRichTextPageLayoutStyle::GetCm(attr.GetTextBoxAttr().GetShadow().GetOffsetY(), wxT("0cm"));
        stream << wxT("style:shadow=\"") << shadowStyle << wxT("\" ");
#if 0
        // This doesn't seem to work in LibreOffice, so change the colour above instead.
        if (attr.GetTextBoxAttr().GetShadow().GetOpacity().IsValid())
        {
            stream << wxT("draw:shadow-opacity=\"") << GetDimension(attr.GetTextBoxAttr().GetShadow().GetOpacity()) << wxT("\" ");
        }
#endif
    }
#endif

    if (pageStartNumber > -1)
        stream << wxT("style:page-number=\"") << wxString::Format(wxT("%d"), pageStartNumber) << wxT("\" ");
    else
    {
        if (!masterPageStyle.IsEmpty())
        {
            // See if we can find a starting number
            wxRichTextMasterPageStyle* masterPageStyleDef = GetExtraStyles().FindMasterPageStyle(masterPageStyle);
            if (masterPageStyleDef)
            {
                wxRichTextPageLayoutStyle* pageLayoutStyle = GetExtraStyles().FindPageLayoutStyle(masterPageStyleDef->GetPageLayoutName());
                if (pageLayoutStyle && pageLayoutStyle->GetSpecifyStartNumber())
                {
                    stream << wxT("style:page-number=\"") << wxString::Format(wxT("%d"), pageLayoutStyle->GetStartNumber()) << wxT("\" ");
                }
            }
        }
    }

    if (boxStyleType == wxT("Table"))
    {
        if (box.GetWidth().IsValid())
        {
            if (box.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                stream << wxToCLocale(wxString::Format(wxT("style:rel-width=\"%d%%\" "), box.GetWidth().GetValue()));
            }
            else if (box.GetWidth().GetValue() > 0)
            {
                stream << wxToCLocale(wxString::Format(wxT("style:width=\"%.2fcm\" "), width));
            }
        }

        if (attr.HasAlignment())
        {
            if (attr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
                stream << wxT("table:align=\"center\" ");
            else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_LEFT)
                stream << wxT("table:align=\"left\" ");
            else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
                stream << wxT("table:align=\"right\" ");
            else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
                stream << wxT("table:align=\"margins\" ");
        }

        if (box.HasCollapseBorders() && (box.GetCollapseBorders() == wxTEXT_BOX_ATTR_COLLAPSE_FULL))
        {
            stream << wxT("table:border-model=\"collapsing\" ");
        }

        if (bStyle->GetProperties().GetPropertyString(wxT("Page break inside")) == wxT("avoid"))
        {
            stream << wxT("style:may-break-between-rows=\"false\" ");
        }
    }

    if (boxStyleType == wxT("Column"))
    {
        int estimatedColumnWidth = 0;
        if (bStyle->GetProperties().HasProperty(wxT("ColumnWidth")))
            estimatedColumnWidth = bStyle->GetProperties().GetPropertyLong(wxT("ColumnWidth"));

        if (box.GetWidth().IsValid())
        {
            // Might need to specify both - not sure. If so, set the proprtion width as a poperty on the style and ensure
            // we don't reuse column styles - add extra argument to FindOrCreateBoxStyle.
            // Or, just steal another property e.g. max width.
            if (box.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            {
                // All widths should add up to 65535.
                int val = (int) (65535.0 * (float(box.GetWidth().GetValue()) / 100.0));
                stream << wxToCLocale(wxString::Format(wxT("style:rel-column-width=\"%d*\" "), val));

                if (estimatedColumnWidth > 0)
                    stream << wxToCLocale(wxString::Format(wxT("style:column-width=\"%.2fcm\" "), double(estimatedColumnWidth) / 100.0));
            }
            else if (box.GetWidth().GetValue() > 0)
            {
                stream << wxToCLocale(wxString::Format(wxT("style:column-width=\"%.2fcm\" "), width));
            }
        }
        else
        {
            if (estimatedColumnWidth > 0)
                stream << wxToCLocale(wxString::Format(wxT("style:column-width=\"%.2fcm\" "), double(estimatedColumnWidth) / 100.0));
        }
    }

    if (boxStyleType == wxT("Row"))
    {
        if (box.GetHeight().IsValid())
        {
            if (box.GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && box.GetHeight().GetValue() > 0)
            {
                stream << wxToCLocale(wxString::Format(wxT("style:row-height=\"%.2fcm\" "), height));
            }
        }
        else
            stream << wxT("style:use-optimal-row-height=\"true\" ");

        if (box.GetMinSize().GetHeight().IsValid())
        {
            if (box.GetMinSize().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && box.GetMinSize().GetHeight().GetValue() > 0)
            {
                double minHeight = wxRichTextODTHandlerDimToCm(*this, box.GetMinSize().GetHeight());
                stream << wxToCLocale(wxString::Format(wxT("style:min-row-height=\"%.2fcm\" "), minHeight));
            }
        }
    }

    if (boxStyleType == wxT("Cell"))
    {
        if (box.HasVerticalAlignment())
        {
            wxString vertAlignment;
            if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP)
                vertAlignment = wxT("top");
            else if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
                vertAlignment = wxT("middle");
            else if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
                vertAlignment = wxT("bottom");

            if (!vertAlignment.IsEmpty())
                // *Not* fo:vertical-align.
                stream << wxT("style:vertical-align=\"") << vertAlignment << wxT("\" ");        
        }
    }

    // TODO for each border, if double. We should include this in wxTextBoxAttr somehow.
    // style:border-line-width="0.5mm 0.25mm 1mm"

    if (box.HasFloatMode())
    {
        if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT || box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            stream << wxT("style:wrap=\"parallel\" ");
#if 0
        if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
            stream << wxT("style:wrap=\"left\" ");
        else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            stream << wxT("style:wrap=\"right\" ");
#endif
        else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_NONE)
            stream << wxT("style:wrap=\"none\" ");

        // Without this, the image can flow onto the document footer
        if (box.GetFloatMode() != wxTEXT_BOX_ATTR_FLOAT_NONE)
            stream << wxT("style:flow-with-text=\"true\" ");

        // We're missing parallel (text on both sides), dynamic ('optimal' page wrap in OO), run-through
        // (text appears behind the frame).
        // Consider adding these to wxWidgets.
    }

    if (boxStyleType == wxT("Graphic"))
    {
        // TODO: positioning, alignment

        // If we anchor as character, we can't wrap.
        // We can anchor to paragraph, then we can wrap.
        // (Presumably I didn't mean 'anchor as character' here because this is a per-image/box setting
        // and we usually use as-char - so we mean the horizontal-rel value.

        if (box.GetTop().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
        {
            if (GetAllowRelativePositions())
                stream << wxT("style:vertical-pos=\"from-top\" style:vertical-rel=\"paragraph-content\" ");
            else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT || box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
                stream << wxT("style:vertical-pos=\"top\" style:vertical-rel=\"paragraph\" ");
        }
        else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT || box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
        {
            stream << wxT("style:vertical-pos=\"top\" style:vertical-rel=\"paragraph\" ");
        }
        else
        {
            if (box.HasVerticalAlignment())
            {
                if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
                    stream << wxT("style:vertical-pos=\"middle\" ");
                else if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP)
                    stream << wxT("style:vertical-pos=\"top\" ");
                else if (box.GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
                    stream << wxT("style:vertical-pos=\"bottom\" ");
            }
            stream << wxT("style:vertical-rel=\"text\" ");
        }

        if (box.GetLeft().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
        {
            if (GetAllowRelativePositions())
                stream << wxT("style:horizontal-pos=\"from-left\" style:horizontal-rel=\"paragraph\" ");
            else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
            {
                stream << wxT("style:horizontal-pos=\"left\" ");
                stream << wxT("style:horizontal-rel=\"paragraph\" ");
            }
            else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            {
                stream << wxT("style:horizontal-pos=\"right\" ");
                stream << wxT("style:horizontal-rel=\"paragraph\" ");
            }
        }
        else if (box.GetRight().GetPosition() == wxTEXT_BOX_ATTR_POSITION_RELATIVE)
        {
            if (GetAllowRelativePositions())
                stream << wxT("style:horizontal-pos=\"from-right\" style:horizontal-rel=\"paragraph\" ");
            else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
            {
                stream << wxT("style:horizontal-pos=\"left\" ");
                stream << wxT("style:horizontal-rel=\"paragraph\" ");
            }
            else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            {
                stream << wxT("style:horizontal-pos=\"right\" ");
                stream << wxT("style:horizontal-rel=\"paragraph\" ");
            }
        }
        else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
        {
            stream << wxT("style:horizontal-pos=\"left\" ");
            stream << wxT("style:horizontal-rel=\"paragraph\" ");
        }
        else if (box.GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
        {
            stream << wxT("style:horizontal-pos=\"right\" ");
            stream << wxT("style:horizontal-rel=\"paragraph\" ");
        }
        else
        {
            stream << wxT("style:horizontal-pos=\"center\" ");
            stream << wxT("style:horizontal-rel=\"paragraph\" ");
        }

        // See http://www.schemacentral.com/sc/odf/a-style_vertical-rel.html
        // Valid values: page, page-content, frame, frame-content, paragraph, paragraph-content, char, line, baseline, text
#if 0
        stream << wxT("style:mirror=\"none\" ");
        stream << wxT("fo:clip=\"rect(0cm 0cm 0cm 0cm)\" draw:luminance=\"0%\" draw:contrast=\"0%\" draw:red=\"0%\" draw:green=\"0%\" draw:blue=\"0%\" draw:gamma=\"1\" draw:color-inversion=\"false\" draw:transparency=\"0%\" draw:color-mode=\"standard\"");
#endif
    }

    if (attr.HasPageBreak())
    {
        stream << wxT("fo:break-before=\"page\" ");
    }
    
#ifdef wxHAVE_RICHTEXT2
    if (attr.HasFlag(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER))
    {
        stream << wxT(" fo:keep-with-next=\"always\"");
    }
#endif

    stream << wxT("/>") << wxT("\n");
    stream << wxT("</style:style>") << wxT("\n");

    return true;
}

#endif

/// These are the flags that might cause images to get cropped if we set the attributes in
/// the default document paragraph style.
long wxRichTextODTHandler::GetParagraphFlagsUnsafeForDefault()
{
    const long dodgyFlags = (wxTEXT_ATTR_LEFT_INDENT|wxTEXT_ATTR_RIGHT_INDENT|wxTEXT_ATTR_PARA_SPACING_AFTER|wxTEXT_ATTR_PARA_SPACING_BEFORE|wxTEXT_ATTR_LINE_SPACING);
    return dodgyFlags;
}

// Generate OpenDocument style file
bool wxRichTextODTHandler::WriteStyles(const wxString& filename, wxRichTextStyleSheet* styleSheet,
                                       const wxRichTextDocumentProperties& properties, bool detectAutomaticStyles)
{
    wxFileOutputStream ostream(filename);

    // If pruning unused styles, ensure that base styles of styles that used are marked as used.
    if (PruningUnusedStyles())
    {
        // Register master page style headers and footers
#ifdef wxHAVE_RICHTEXT2
        size_t i;
        for (i = 0; i < (int) GetExtraStyles().GetMasterPageStyles().GetCount(); i++)
        {
            const wxRichTextMasterPageStyle& style = GetExtraStyles().GetMasterPageStyles()[i];
            RegisterStyles(style.GetHeader());
            RegisterStyles(style.GetHeaderFirstPage());
            RegisterStyles(style.GetHeaderLeftPage());

            RegisterStyles(style.GetFooter());
            RegisterStyles(style.GetFooterFirstPage());
            RegisterStyles(style.GetFooterLeftPage());
        }
#endif

        AddUsedBaseStyles(styleSheet);

    }

    {
        wxTextOutputStream stream(ostream, wxEOL_NATIVE
#if wxUSE_UNICODE
            , wxConvUTF8
#endif
            );
        
        stream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>") << wxT("\n");

        // 2020-05-23: attempt to bring the file headings up to date causes corruption error in LO.
        // So for now revert to older format.
#if 0
        stream << wxT("<office:document-styles xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" ");
        stream << wxT("xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" ");
        stream << wxT("xmlns:draw=\"urn:oasis:names:tc:opendocument:xmlns:drawing:1.0\" ");
        stream << wxT("xmlns:ooo=\"http://openoffice.org/2004/office\" ");
        stream << wxT("xmlns:fo=\"urn:oasis:names:tc:opendocument:xmlns:xsl-fo-compatible:1.0\" ");
        stream << wxT("xmlns:xlink=\"http://www.w3.org/1999/xlink\" ");
        stream << wxT("xmlns:dc=\"http://purl.org/dc/elements/1.1/\" ");
        stream << wxT("xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\" ");
        stream << wxT("xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\" ");
        stream << wxT("xmlns:dr3d=\"urn:oasis:names:tc:opendocument:xmlns:dr3d:1.0\" ");
        stream << wxT("xmlns:svg=\"urn:oasis:names:tc:opendocument:xmlns:svg-compatible:1.0\" ");
        stream << wxT("xmlns:chart=\"urn:oasis:names:tc:opendocument:xmlns:chart:1.0\" ");
        stream << wxT("xmlns:rpt=\"http://openoffice.org/2005/report\" ");
        stream << wxT("xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" ");
        stream << wxT("xmlns:number=\"urn:oasis:names:tc:opendocument:xmlns:datastyle:1.0\" ");
        stream << wxT("xmlns:ooow=\"http://openoffice.org/2004/writer\" ");
        stream << wxT("xmlns:oooc=\"http://openoffice.org/2004/calc\" ");
        stream << wxT("xmlns:of=\"urn:oasis:names:tc:opendocument:xmlns:of:1.2\" ");
        stream << wxT("xmlns:css3t=\"http://www.w3.org/TR/css3-text/\" ");
        stream << wxT("xmlns:tableooo=\"http://openoffice.org/2009/table\" ");
        stream << wxT("xmlns:calcext=\"urn:org:documentfoundation:names:experimental:calc:xmlns:calcext:1.0\" ");
        stream << wxT("xmlns:drawooo=\"http://openoffice.org/2010/draw\" ");
        stream << wxT("xmlns:loext=\"urn:org:documentfoundation:names:experimental:office:xmlns:loext:1.0\" ");
        stream << wxT("xmlns:grddl=\"http://www.w3.org/2003/g/data-view#\" ");
        stream << wxT("xmlns:field=\"urn:openoffice:names:experimental:ooo-ms-interop:xmlns:field:1.0\" ");
        stream << wxT("xmlns:math=\"http://www.w3.org/1998/Math/MathML\" ");
        stream << wxT("xmlns:form=\"urn:oasis:names:tc:opendocument:xmlns:form:1.0\" ");
        stream << wxT("xmlns:script=\"urn:oasis:names:tc:opendocument:xmlns:script:1.0\" ");
        stream << wxT("xmlns:dom=\"http://www.w3.org/2001/xml-events\" ");
        stream << wxT("xmlns:xhtml=\"http://www.w3.org/1999/xhtml\" ");
        stream << wxT("xmlns:officeooo=\"http://openoffice.org/2009/office\" office:version=\"1.2\">\n");

#else

        stream << wxT("<office:document-styles xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\" ");
        stream << wxT("xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\" xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" xmlns:draw=\"urn:oasis:names:tc:opendocument:xmlns:drawing:1.0\" ");
        stream << wxT("xmlns:fo=\"urn:oasis:names:tc:opendocument:xmlns:xsl-fo-compatible:1.0\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" ");
        stream << wxT("xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" xmlns:number=\"urn:oasis:names:tc:opendocument:xmlns:datastyle:1.0\" ");
        stream << wxT("xmlns:svg=\"urn:oasis:names:tc:opendocument:xmlns:svg-compatible:1.0\" xmlns:chart=\"urn:oasis:names:tc:opendocument:xmlns:chart:1.0\" ");
        stream << wxT("xmlns:dr3d=\"urn:oasis:names:tc:opendocument:xmlns:dr3d:1.0\" xmlns:math=\"http://www.w3.org/1998/Math/MathML\" xmlns:form=\"urn:oasis:names:tc:opendocument:xmlns:form:1.0\" ");
        stream << wxT("xmlns:script=\"urn:oasis:names:tc:opendocument:xmlns:script:1.0\" xmlns:ooo=\"http://openoffice.org/2004/office\" xmlns:ooow=\"http://openoffice.org/2004/writer\" xmlns:oooc=\"http://openoffice.org/2004/calc\" ");
        stream << wxT("xmlns:dom=\"http://www.w3.org/2001/xml-events\" office:version=\"1.0\">") << wxT("\n");
#endif

        WriteFontFaceDeclarations(stream, styleSheet);

        stream << wxT(" <office:styles>") << wxT("\n");

        // TODO: how to deal with the fact that we may have both a default style name
        // and default attributes in our style sheet. Should we add the default attributes to
        // the default style definition if they're not all found?
        // Also: having paragraph attributes in the default style can cause
        // problems with images. So perhaps should just be character attributes.
        // What about alignment? How do we specify that, in general?

        wxRichTextAttr defaultAttr;
        wxRichTextAttr defaultParaAttr;
#ifdef wxHAVE_RICHTEXT2
        wxRichTextStyleSheetDefaults styleDefaults(styleSheet);
        styleDefaults.ApplyDefaults(defaultAttr);
#endif

        if (!defaultAttr.IsDefault())
        {
            // Flags that can cause image cropping
            const long dodgyFlags = GetParagraphFlagsUnsafeForDefault();

            {
                // Ensure the default paragrah style only has paragraph-specific attributes,
                // because the others will be in the default document paragraph style.
                // We will apply defaultParaAttr when writing paragraph styles.
                wxRichTextAttr tmp(defaultAttr);
                tmp.SetFlags(tmp.GetFlags() & dodgyFlags);
                defaultParaAttr.Apply(tmp);
            }

            // Remove paragraph attributes that can cause image cropping.
            // We will need to apply other parts of the defaults explicitly to paragraph styles.
            wxRichTextAttr tmp(defaultAttr);
            tmp.SetFlags(tmp.GetFlags() & ~dodgyFlags);
            if (!tmp.IsDefault())
            {
                wxRichTextParagraphStyleDefinition tmpDef(wxT("Default"));
                tmpDef.SetStyle(tmp);
                WriteParagraphStyle(stream, & tmpDef, styleSheet, true);
            }
        }
        else
        {
            // Old behaviour
            wxRichTextParagraphStyleDefinition* defaultStyleTemplate = styleSheet->FindParagraphStyle(properties.m_defaultStyle);
            wxASSERT ( defaultStyleTemplate != NULL );
            if (defaultStyleTemplate)
            {
                // Remove paragraph attributes that can cause image cropping, so we're just left with
                // text attributes.
                wxRichTextParagraphStyleDefinition tmpDef(* defaultStyleTemplate);
                tmpDef.GetStyle().SetFlags(tmpDef.GetStyle().GetFlags() & ~wxTEXT_ATTR_PARAGRAPH);
                WriteParagraphStyle(stream, & tmpDef, styleSheet, true);
            }
            else
            {
                wxRichTextParagraphStyleDefinition defaultDef(wxT("Default"));
                WriteParagraphStyle(stream, & defaultDef, styleSheet, true);
            }
        }
        
        // Using this for headers and footers is necessary, for some reason
        // Also: before I added the master-styles stuff, next-style wouldn't be recognised
        // in paragraph styles
        if (!styleSheet->FindParagraphStyle(wxT("Standard")))
        {
            stream << wxT("<style:style style:name=\"Standard\" style:family=\"paragraph\" style:class=\"text\"/>") << wxT("\n");
        }
        
        int i;
        for (i = 0; i < (int) styleSheet->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = styleSheet->GetParagraphStyle(i);
            if (!detectAutomaticStyles || !IsAutomaticStyle(def->GetName()))
            {
                if (!PruningUnusedStyles() || GetStyleUsed(def->GetName()))
                    WriteParagraphStyle(stream, def, styleSheet, false, defaultParaAttr);
            }
        }
        
        for (i = 0; i < (int) styleSheet->GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);
            if (!detectAutomaticStyles || !IsAutomaticStyle(def->GetName()))
            {
                if (!PruningUnusedStyles() || GetStyleUsed(def->GetName()))
                    WriteCharacterStyle(stream, def, styleSheet);
            }
        }

#ifdef wxHAVE_RICHTEXT2
        for (i = 0; i < (int) styleSheet->GetBoxStyleCount(); i++)
        {
            wxRichTextBoxStyleDefinition* def = styleSheet->GetBoxStyle(i);
            if (!detectAutomaticStyles || !IsAutomaticStyle(def->GetName()))
            {
                if (!PruningUnusedStyles() || GetStyleUsed(def->GetName()))
                    WriteBoxStyle(stream, def, styleSheet);
            }
        }
#endif

        // Add character styles for reference by list definitions
        stream << wxT("<style:style style:name=\"Bullet_20_Symbols\" style:display-name=\"Bullet Symbols\" style:family=\"text\">\n");
	    stream << wxT("<style:text-properties style:font-name=\"") << m_bulletInfo.GetBulletFont() << wxT("\"/>\n");
        stream << wxT("</style:style>\n");

        stream << wxT("<style:style style:name=\"Numbering_20_Symbols\" style:display-name=\"Numbering Symbols\" style:family=\"text\"/>\n");
        stream << wxT("<style:style style:name=\"Graphics\" style:family=\"graphic\">\n");
        stream << wxT("  <style:graphic-properties text:anchor-type=\"as-char\" svg:x=\"0cm\" svg:y=\"0cm\" style:wrap=\"none\" style:vertical-pos=\"middle\" style:vertical-rel=\"paragraph\" style:horizontal-pos=\"center\" style:horizontal-rel=\"paragraph\"/>\n");
        stream << wxT("</style:style>\n");

#ifdef wxHAVE_RICHTEXT2
        // This defines properties for particular outline levels, but *doesn't* specify the
        // paragraph styles themselves. Instead, paragraph styles are written with style:outline-level,
        // which we can deduce from these outline style definitions (or it's already in the style itself).
        // TODO: need to add style:default-outline-level="1" to the individual paragraph style
        // if it matches a style in the outline.
        for (i = 0; i < (int) GetExtraStyles().GetOutlineStyles().GetCount(); i++)
        {
            const wxRichTextOutlineStyle& style = GetExtraStyles().GetOutlineStyles().GetStyles()[i];
            stream << wxT("<text:outline-style style:name=\"") << GetODTStyleName(style.m_name) << wxT("\">\n");
            size_t j;
            for (j = 0; j < style.GetItems().GetCount(); j++)
            {
                const wxRichTextOutlineStyleItem& item = style.GetItems()[j];
                wxString numFormat = GetNumberFormat(item.m_numberingStyle);

                stream << wxT("  <text:outline-level-style text:level=\"") << item.m_level << wxT("\"");
                if (!item.m_characterStyle.IsEmpty())
                    stream << wxT(" style:style-name=\"") << GetODTStyleName(item.m_characterStyle) << wxT("\"");
                stream << wxT(" style:num-prefix=\"") << item.m_separatorBefore << wxT("\"");
                stream << wxT(" style:num-suffix=\"") << item.m_separatorAfter << wxT("\"");
                stream << wxT(" style:num-format=\"") << numFormat << wxT("\"");
                if (item.m_startAt > 0)
                    stream << wxT(" text:start-value=\"") << item.m_startAt << wxT("\"");
                if (item.m_showSubLevels > 0)
                    stream << wxT(" text:display-levels=\"") << item.m_showSubLevels << wxT("\"");
                stream << wxT(">\n");

                stream << wxT("    <style:list-level-properties text:list-level-position-and-space-mode=\"label-alignment\"> ");
                //stream << wxT("<style:list-level-label-alignment text:label-followed-by=\"listtab\" text:list-tab-stop-position=\"0.762cm\" fo:text-indent=\"-0.762cm\" fo:margin-left=\"0.762cm\"/>\n");
                stream << wxT("<style:list-level-label-alignment text:label-followed-by=\"space\"/>\n");
				stream << wxT("    </style:list-level-properties>\n");

                stream << wxT("  </text:outline-level-style>\n");
            }
            stream << wxT("</text:outline-style>\n");
        }
#endif

        if (GetLineNumberingStyle().GetEnabled())
        {
            stream << wxT("<text:linenumbering-configuration");
            
            if (!GetLineNumberingStyle().GetCharacterStyle().IsEmpty() && GetLineNumberingStyle().GetCharacterStyle() != wxT("(none)"))
                stream << wxT(" text:style-name=\"") << GetODTStyleName(GetLineNumberingStyle().GetCharacterStyle()) << wxT("\"");

            wxString numFormat = GetNumberFormat(GetLineNumberingStyle().GetNumberingStyle());
            // Should be some number format
            if (numFormat.IsEmpty())
                numFormat = wxT("1");

            stream << wxT(" style:num-format=\"") << numFormat << wxT("\"");

            wxString strPos;
            if (GetLineNumberingStyle().GetPosition() == wxRichTextLineNumberingStyle::Position_Right)
                strPos = wxT("right");
            else if (GetLineNumberingStyle().GetPosition() == wxRichTextLineNumberingStyle::Position_Inner)
                strPos = wxT("inside");
            else if (GetLineNumberingStyle().GetPosition() == wxRichTextLineNumberingStyle::Position_Outer)
                strPos = wxT("outside");
            else
                strPos = wxT("left");

            wxString spacing(GetLineNumberingStyle().GetSpacing());
            // In case of continental decimal point
            spacing.Replace(wxT(","), wxT("."));

            stream << wxT(" text:offset=\"") << spacing << wxT("\"");
            stream << wxT(" text:number-position=\"") << strPos << wxT("\"");
            stream << wxT(" text:increment=\"") << GetLineNumberingStyle().GetInterval() << wxT("\"");
            stream << wxT(" text:count-in-boxes=\"") << (GetLineNumberingStyle().GetCountLinesInTextFrames() ? wxT("true") : wxT("false")) << wxT("\"");
            stream << wxT(" text:restart-on-page=\"") << (GetLineNumberingStyle().GetRestartEveryPage() ? wxT("true") : wxT("false")) << wxT("\"");

            stream << wxT(">");

            if (!GetLineNumberingStyle().GetSeparator().IsEmpty())
            {
                stream << wxT(" <text:linenumbering-separator");
                stream << wxT(" text:increment=\"") << GetLineNumberingStyle().GetSeparatorInterval() << wxT("\"");
                stream << wxT(">");
                stream << NormalizeText(GetLineNumberingStyle().GetSeparator());
                stream << wxT("</text:linenumbering-separator>");
            }

            stream << wxT("</text:linenumbering-configuration>\n");
        }

        // If not absent or the default, write the footnote configuration
        if (GetExtraStyles().GetFootnotesInfo().GetFootnotesNumberingFormat() != 0 &&
            GetExtraStyles().GetFootnotesInfo().GetFootnotesNumberingFormat() != wxTEXT_ATTR_BULLET_STYLE_ARABIC)
        {
            stream << wxT("<text:notes-configuration");

            wxString numFmt = GetNumberFormat(GetExtraStyles().GetFootnotesInfo().GetFootnotesNumberingFormat());

            stream << wxT(" text:note-class=\"footnote\" style:num-format=\"") << numFmt << wxT("\" text:footnotes-position=\"page\"");

            stream << wxT("/>\n");
        }

        // If not absent or the default, write the endnote configuration
        if (GetExtraStyles().GetFootnotesInfo().GetEndnotesNumberingFormat() != 0 &&
            GetExtraStyles().GetFootnotesInfo().GetEndnotesNumberingFormat() != wxTEXT_ATTR_BULLET_STYLE_ARABIC)
        {
            stream << wxT("<text:notes-configuration");

            wxString numFmt = GetNumberFormat(GetExtraStyles().GetFootnotesInfo().GetEndnotesNumberingFormat());

            stream << wxT(" text:note-class=\"endnote\" style:num-format=\"") << numFmt << wxT("\"");

            stream << wxT("/>\n");
        }

        stream << wxT(" </office:styles>") << wxT("\n");
        
        wxString headerText = ProcessContent(properties.m_headerText);
        wxString footerText = ProcessContent(properties.m_footerText);
        
        headerText.Replace(wxT("$PAGENUM$"), wxT("<text:page-number text:select-page=\"current\">?</text:page-number>"));
        footerText.Replace(wxT("$PAGENUM$"), wxT("<text:page-number text:select-page=\"current\">?</text:page-number>"));
        headerText.Replace(wxT("$PAGECOUNT$"), wxT("<text:page-count>?</text:page-count>"));
        footerText.Replace(wxT("$PAGECOUNT$"), wxT("<text:page-count>?</text:page-count>"));
        
        // Automatic styles
        stream << wxT(" <office:automatic-styles>") << wxT("\n");

#ifdef wxHAVE_RICHTEXT2
        // Most automatic styles have to go in content.xml, not styles.xml,
        // but ones referenced from headers and footers must be duplicated here.
        for (i = 0; i < (int) styleSheet->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = styleSheet->GetParagraphStyle(i);
            if (IsAutomaticStyle(def->GetName()) && def->GetProperties().HasProperty(wxT("BelongsToStylesXML")) &&
                def->GetProperties().GetPropertyBool(wxT("BelongsToStylesXML")))
            {
                WriteParagraphStyle(stream, def, styleSheet, false, defaultParaAttr);
            }
        }
        
        for (i = 0; i < (int) styleSheet->GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);
            if (IsAutomaticStyle(def->GetName()) && def->GetProperties().HasProperty(wxT("BelongsToStylesXML")) &&
                def->GetProperties().GetPropertyBool(wxT("BelongsToStylesXML")))
            {
                WriteCharacterStyle(stream, def, styleSheet);
            }
        }
#endif

        // Default page layout: only if we haven't defined a Standard master page style and associated
        // page layout style.
#ifdef wxHAVE_RICHTEXT2
        if (!GetExtraStyles().FindMasterPageStyle(wxT("Standard")))
#endif
        {
            stream << wxT("  <style:page-layout style:name=\"pm1\"");

            if (properties.m_mirrorMargins)
                stream << wxT(" style:page-usage=\"mirrored\"");

            stream << wxT(">") << wxT("\n");

            float pageWidth = 0.0;
            float pageHeight = 0.0;
            wxString orientation = wxT("portrait");

            properties.GetPaperSize(pageWidth, pageHeight);

            if (pageWidth > pageHeight)
                orientation = wxT("landscape");
            else
                orientation = wxT("portrait");

            wxString pageWidthStr = wxToCLocale(wxString::Format(wxT("%.2f"), pageWidth));
            wxString pageHeightStr = wxToCLocale(wxString::Format(wxT("%.2f"), pageHeight));

            stream << wxT("   <style:page-layout-properties fo:page-width=\"") << pageWidthStr << wxT("cm\" fo:page-height=\"") << pageHeightStr << wxT("cm\" style:num-format=\"1\" style:print-orientation=\"") << orientation << wxT("\" ");

            if (properties.m_hasPageMargins)
            {
                stream << wxT("fo:margin-top=\"") << (int) properties.m_pageMarginTop << wxT("mm\" fo:margin-bottom=\"") << (int) properties.m_pageMarginBottom << wxT("mm\" fo:margin-left=\"") << (int) properties.m_pageMarginLeft << wxT("mm\" fo:margin-right=\"") << (int) properties.m_pageMarginRight << wxT("mm\" ");
            }
            else
            {
                stream << wxT("fo:margin-top=\"2cm\" fo:margin-bottom=\"2cm\" fo:margin-left=\"2cm\" fo:margin-right=\"2cm\" ");
            }

            stream << wxT("style:footnote-max-height=\"0cm\">") << wxT("\n");
            stream << wxT("    <style:footnote-sep style:width=\"0.018cm\" style:distance-before-sep=\"0.101cm\" style:distance-after-sep=\"0.101cm\" style:adjustment=\"left\" style:rel-width=\"25%\" style:color=\"#000000\"/>") << wxT("\n");
            stream << wxT("   </style:page-layout-properties>") << wxT("\n");
            if (properties.m_hasHeader)
            {
                stream << wxT("   <style:header-style>") << wxT("\n");
                stream << wxT("    <style:properties fo:min-height=\"0cm\" fo:margin-bottom=\"0.499cm\"/>") << wxT("\n");
                stream << wxT("   </style:header-style>") << wxT("\n");
            }
            if (properties.m_hasFooter)
            {
                stream << wxT("   <style:footer-style>") << wxT("\n");
                stream << wxT("    <style:properties fo:min-height=\"0cm\" fo:margin-top=\"0.499cm\"/>") << wxT("\n");
                stream << wxT("   </style:footer-style>") << wxT("\n");
            }
            stream << wxT("  </style:page-layout>") << wxT("\n");
        }

#ifdef wxHAVE_RICHTEXT2
        // Now write custom page layout styles
        for (i = 0; i < (int) GetExtraStyles().GetPageLayoutStyles().GetCount(); i++)
        {
            const wxRichTextPageLayoutStyle& style = GetExtraStyles().GetPageLayoutStyles()[i];
            stream << wxT("  <style:page-layout style:name=\"") << GetODTStyleName(style.GetName()) << wxT("\"");

            if (style.GetLayoutMode() == wxRichTextPageLayoutStyle::LayoutMode_Mirrored)
                stream << wxT(" style:page-usage=\"mirrored\"");
            else if (style.GetLayoutMode() == wxRichTextPageLayoutStyle::LayoutMode_OnlyRight)
                stream << wxT(" style:page-usage=\"right\"");
            else if (style.GetLayoutMode() == wxRichTextPageLayoutStyle::LayoutMode_OnlyLeft)
                stream << wxT(" style:page-usage=\"left\"");

            stream << wxT(">") << wxT("\n");

            float pageWidth = 0.0;
            float pageHeight = 0.0;
            wxString orientation = wxT("portrait");

            style.GetPaperSize(pageWidth, pageHeight);

            if (pageWidth > pageHeight)
                orientation = wxT("landscape");
            else
                orientation = wxT("portrait");

            wxString pageWidthStr = wxToCLocale(wxString::Format(wxT("%.2f"), pageWidth));
            wxString pageHeightStr = wxToCLocale(wxString::Format(wxT("%.2f"), pageHeight));
            wxString numFormat = GetNumberFormat(style.GetNumberingStyle());
            // Should be some number format
            if (numFormat.IsEmpty())
                numFormat = wxT("1");

            stream << wxT("   <style:page-layout-properties fo:page-width=\"") << pageWidthStr << wxT("cm\" fo:page-height=\"") << pageHeightStr << wxT("cm\" style:num-format=\"") << numFormat << wxT("\" style:print-orientation=\"") << orientation << wxT("\" ");

            wxString marginTopStr = style.GetCm(style.GetPageSize().GetTextBoxAttr().GetMargins().GetTop());
            wxString marginBottomStr = style.GetCm(style.GetPageSize().GetTextBoxAttr().GetMargins().GetBottom());
            wxString marginLeftStr = style.GetCm(style.GetPageSize().GetTextBoxAttr().GetMargins().GetLeft());
            wxString marginRightStr = style.GetCm(style.GetPageSize().GetTextBoxAttr().GetMargins().GetRight());
                
            stream << wxT("fo:margin-top=\"") << marginTopStr << wxT("\" ");
            stream << wxT("fo:margin-bottom=\"") << marginBottomStr << wxT("\" ");
            stream << wxT("fo:margin-left=\"") << marginLeftStr << wxT("\" ");
            stream << wxT("fo:margin-right=\"") << marginRightStr << wxT("\" ");

            if (style.GetRegisterTrue() && !style.GetRegisterTrueParagraphStyle().IsEmpty())
                stream << wxT("style:register-truth-ref-style-name=\"") << GetODTStyleName(style.GetRegisterTrueParagraphStyle()) << wxT("\" ");

            stream << wxT("style:footnote-max-height=\"0cm\">\n");
            stream << wxT("    <style:footnote-sep style:width=\"0.018cm\" style:distance-before-sep=\"0.101cm\" style:distance-after-sep=\"0.101cm\" style:adjustment=\"left\" style:rel-width=\"25%\" style:color=\"#000000\"/>") << wxT("\n");
            stream << wxT("   </style:page-layout-properties>\n");
            if (style.GetHeaderStyle().GetEnabled())
            {
                WriteHeaderFooter(style.GetHeaderStyle(), stream, true);
            }
            if (style.GetFooterStyle().GetEnabled())
            {
                WriteHeaderFooter(style.GetFooterStyle(), stream, false);
            }
            stream << wxT("  </style:page-layout>\n");
        }
#endif

        stream << wxT(" </office:automatic-styles>") << wxT("\n");
        
        // Master styles
        stream << wxT(" <office:master-styles>") << wxT("\n");

#ifdef wxHAVE_RICHTEXT2
        if (!GetExtraStyles().FindMasterPageStyle(wxT("Standard")))
#endif
        {
            stream << wxT("  <style:master-page style:name=\"Standard\" style:page-layout-name=\"pm1\">") << wxT("\n");
            if (properties.m_hasHeader)
            {
                stream << wxT("   <style:header>") << wxT("\n");
                stream << wxT("    <text:p text:style-name=\"") << GetODTStyleName(properties.m_headerStyle) << wxT("\">") << headerText << wxT("</text:p>") << wxT("\n");
                stream << wxT("   </style:header>") << wxT("\n");
            }
            if (properties.m_hasFooter)
            {
                stream << wxT("   <style:footer>") << wxT("\n");
                stream << wxT("    <text:p text:style-name=\"") << GetODTStyleName(properties.m_footerStyle) << wxT("\">") << footerText << wxT("</text:p>") << wxT("\n");
                stream << wxT("   </style:footer>") << wxT("\n");
            }
            stream << wxT("  </style:master-page>\n");
        }

#ifdef wxHAVE_RICHTEXT2
        // Now write custom master styles
        for (i = 0; i < (int) GetExtraStyles().GetMasterPageStyles().GetCount(); i++)
        {
            const wxRichTextMasterPageStyle& style = GetExtraStyles().GetMasterPageStyles()[i];
            wxRichTextPageLayoutStyle* layoutStyle = GetExtraStyles().FindPageLayoutStyle(style.GetPageLayoutName());
            wxString displayName = NormalizeText(style.GetName(), false /* no line break */);

            stream << wxT("  <style:master-page style:name=\"") << GetODTStyleName(style.GetName()) << wxT("\" style:display-name=\"") << displayName << wxT("\" style:page-layout-name=\"") << GetODTStyleName(style.GetPageLayoutName()) << wxT("\"");
            if (!style.GetNextStyleName().IsEmpty())
                stream << wxT(" style:next-style-name=\"") << GetODTStyleName(style.GetNextStyleName()) << wxT("\"");
            stream << wxT(">\n");

            if (layoutStyle && layoutStyle->GetHeaderStyle().GetEnabled())
            {
                WriteHeaderFooterBuffer(style.GetHeader(), styleSheet, stream, wxT("header"));

                if (!layoutStyle->GetHeaderStyle().GetSameFirst())
                    WriteHeaderFooterBuffer(style.GetHeaderFirstPage(), styleSheet, stream, wxT("header-first"));

                if (!layoutStyle->GetHeaderStyle().GetSameLeftRight())
                    WriteHeaderFooterBuffer(style.GetHeaderLeftPage(), styleSheet, stream, wxT("header-left"));
            }

            if (layoutStyle && layoutStyle->GetFooterStyle().GetEnabled())
            {
                WriteHeaderFooterBuffer(style.GetFooter(), styleSheet, stream, wxT("footer"));

                if (!layoutStyle->GetFooterStyle().GetSameFirst())
                    WriteHeaderFooterBuffer(style.GetFooterFirstPage(), styleSheet, stream, wxT("footer-first"));

                if (!layoutStyle->GetFooterStyle().GetSameLeftRight())
                    WriteHeaderFooterBuffer(style.GetFooterLeftPage(), styleSheet, stream, wxT("footer-left"));
            }

            stream << wxT("  </style:master-page>\n");
        }
#endif

        stream << wxT(" </office:master-styles>") << wxT("\n");
        
        stream << wxT("</office:document-styles>") << wxT("\n");
    }
    
    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Writes a header or footer within a page layout style
bool wxRichTextODTHandler::WriteHeaderFooter(const wxRichTextHeaderFooterStyle& headerFooterStyle, wxTextOutputStream& stream, bool isHeader)
{
    wxString styleName;
    if (isHeader)
        styleName = wxT("header-style");
    else
        styleName = wxT("footer-style");
    wxString minHeight = wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetMinSize().GetHeight(), wxT("0cm"));
    wxString marginTop = wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetMargins().GetTop(), wxT("0.5cm"));
    wxString marginBottom = wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetMargins().GetBottom(), wxT("0.5cm"));
    wxString marginLeft = wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetMargins().GetLeft(), wxT("0cm"));
    wxString marginRight = wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetMargins().GetRight(), wxT("0cm"));

    stream << wxT("   <style:") << styleName << wxT(">\n");
    stream << wxT("    <style:header-footer-properties fo:min-height=\"") << minHeight << wxT("\"");
    if (isHeader)
        stream << wxT(" fo:margin-bottom=\"") << marginBottom << wxT("\"");
    else
        stream << wxT(" fo:margin-top=\"") << marginTop << wxT("\"");
    stream << wxT(" fo:margin-left=\"") << marginLeft << wxT("\"");
    stream << wxT(" fo:margin-right=\"") << marginRight << wxT("\"");

    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetLeft().IsValid())
        stream << wxT(" fo:padding-left=\"") << wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetLeft(), wxT("0cm")) << wxT("\"");
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetRight().IsValid())
        stream << wxT(" fo:padding-right=\"") << wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetRight(), wxT("0cm")) << wxT("\"");
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetLeft().IsValid())
        stream << wxT(" fo:padding-top=\"") << wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetTop(), wxT("0cm")) << wxT("\"");
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetBottom().IsValid())
        stream << wxT(" fo:padding-bottom=\"") << wxRichTextPageLayoutStyle::GetCm(headerFooterStyle.GetAttr().GetTextBoxAttr().GetPadding().GetBottom(), wxT("0cm")) << wxT("\"");

    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetLeftBorder().IsValid() && headerFooterStyle.GetAttr().GetTextBoxAttr().GetLeftBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, headerFooterStyle.GetAttr().GetTextBoxAttr().GetLeftBorder()));
        stream << wxT(" fo:border-left=\"") << s << wxT("\"");
    }
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetRightBorder().IsValid() && headerFooterStyle.GetAttr().GetTextBoxAttr().GetRightBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, headerFooterStyle.GetAttr().GetTextBoxAttr().GetRightBorder()));
        stream << wxT(" fo:border-right=\"") << s << wxT("\"");
    }
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetTopBorder().IsValid() && headerFooterStyle.GetAttr().GetTextBoxAttr().GetTopBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, headerFooterStyle.GetAttr().GetTextBoxAttr().GetTopBorder()));
        stream << wxT(" fo:border-top=\"") << s << wxT("\"");
    }
    if (headerFooterStyle.GetAttr().GetTextBoxAttr().GetBottomBorder().IsValid() && headerFooterStyle.GetAttr().GetTextBoxAttr().GetBottomBorder().GetWidth().GetValue() > 0)
    {
        wxString s(wxRichTextODTHandlerGetBorderSpec(*this, headerFooterStyle.GetAttr().GetTextBoxAttr().GetBottomBorder()));
        stream << wxT(" fo:border-bottom=\"") << s << wxT("\"");
    }
    if (headerFooterStyle.GetAttr().HasBackgroundColour() && (GetAllowedAttributes() & wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        wxString colour = headerFooterStyle.GetAttr().GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
        stream << wxT(" fo:background-color=\"") << colour << wxT("\"");
    }

    stream << wxT(" style:dynamic-spacing=\"false\"");

    stream << wxT("/>\n");
    stream << wxT("   </style:") << styleName << wxT(">\n");

    return true;
}

// Writes a header or footer within a page layout style
bool wxRichTextODTHandler::WriteHeaderFooterBuffer(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet, wxTextOutputStream& stream, const wxString& name, bool display)
{
    stream << wxT("   <style:") << name;
    if (!display)
        stream << wxT(" style:display=\"false\"");
    stream << wxT(">\n");

    // TODO: ascertain which styles are used by the header or footer
    // TODO: ensure that these buffers are updated when we process the section
    // buffer and potentially rename automatic styles. How will this work?
    // Look for MergeStyleSheetAndFixBuffer in richtextscrap.cpp, joRichTextScrap::GenerateODTBody.
    // We need a version of MergeStyleSheetAndFixBuffer that works for multiple buffers.
    // Pass the footer and header for this section.
    // Also, preprocess the buffers. Will need to add an extra context argument so we
    // can report header, buffer etc. Consider a joPreprocessContext class so we can ad multiple values.

    wxRichTextBuffer headerBuffer;
    headerBuffer.wxRichTextParagraphLayoutBox::Copy(buffer);
    headerBuffer.SetStyleSheet(styleSheet);

    // Needs at least one child or it won't display some of the other headers or footers
    if (headerBuffer.GetChildCount() == 0)
    {
        wxRichTextParagraph* para = new wxRichTextParagraph;
        headerBuffer.AppendChild(para);
    }

    wxRichTextODTContainerContext containerContext;
    wxRichTextDrawingContext context(& headerBuffer);
    context.EnableVirtualAttributes(false);
    headerBuffer.Defragment(context);
    headerBuffer.UpdateRanges();

    OutputContainer(& headerBuffer, & headerBuffer, stream, containerContext);

    headerBuffer.SetStyleSheet(NULL);

    stream << wxT("\n");

    stream << wxT("   </style:") << name << wxT(">\n");

    return true;
}
#endif

/// Write font face declarations
bool wxRichTextODTHandler::WriteFontFaceDeclarations(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet)
{
    stream << wxT(" <office:font-face-decls>") << wxT("\n");
    
    // Write font style declarations
    wxStringList faceNames;

    wxRichTextAttr defaultAttr;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextStyleSheetDefaults styleDefaults(styleSheet);
    styleDefaults.ApplyDefaults(defaultAttr);
#endif
    if (defaultAttr.HasFontFaceName() && !faceNames.Member(defaultAttr.GetFontFaceName()))
        faceNames.Add(defaultAttr.GetFontFaceName());

    int i;    
    for (i = 0; i < (int) styleSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = styleSheet->GetParagraphStyle(i);
        wxString fontFace;
        if (def->GetStyle().HasFontFaceName())
            fontFace = def->GetStyle().GetFontFaceName();
        
        if (!fontFace.IsEmpty() && !faceNames.Member(fontFace))
            faceNames.Add(fontFace);
    }
    for (i = 0; i < (int) styleSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = styleSheet->GetListStyle(i);
        int j;
        for (j = 0; j < def->GetLevelCount(); j++)
        {
            wxString fontFace;
            if (def->GetLevelAttributes(j)->HasFontFaceName())
                fontFace = def->GetLevelAttributes(j)->GetFontFaceName();
            
            if (!fontFace.IsEmpty() && !faceNames.Member(fontFace))
                faceNames.Add(fontFace);
        }
    }
    for (i = 0; i < (int) styleSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);
        wxString fontFace;
        if (def->GetStyle().HasFontFaceName())
            fontFace = def->GetStyle().GetFontFaceName();
        
        if (!fontFace.IsEmpty() && !faceNames.Member(fontFace))
            faceNames.Add(fontFace);
    }

    // Output symbol font name
    wxString symbolFontName = NormalizeText(GetBulletInfo().GetBulletFont());

    stream << wxT("  <style:font-face style:name=\"") << symbolFontName << wxT("\" svg:font-family=\"") << symbolFontName << wxT("\" style:font-charset=\"x-symbol\"/>\n");
    
    for (i = 0; i < (int) faceNames.GetCount(); i++)
    {
        wxString name(NormalizeText(faceNames[i]));
        if (name != symbolFontName)
        {
            stream << wxT("  <style:font-face style:name=\"") << name << wxT("\" fo:font-family=\"") << name << wxT("\"");
            stream << wxT(" svg:font-family=\"") << name << wxT("\"");
            stream << wxT("/>") << wxT("\n");
        }
    }
    
    stream << wxT(" </office:font-face-decls>") << wxT("\n");

    return true;
}

// Generate OpenDocument content.xml head, before content starts
bool wxRichTextODTHandler::WriteHead(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, const wxString& encoding)
{
    stream << wxT("<?xml version=\"1.0\" encoding=\"") << encoding << wxT("\"?>") << wxT("\n");

    // 2020-05-23: attempt to bring the file headings up to date causes corruption error in LO.
    // So for now revert to older format.
#if 0

    stream << wxT("<office:document-content xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" ");
    stream << wxT("xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" ");
    stream << wxT("xmlns:draw=\"urn:oasis:names:tc:opendocument:xmlns:drawing:1.0\" ");
    stream << wxT("xmlns:ooo=\"http://openoffice.org/2004/office\" ");
    stream << wxT("xmlns:fo=\"urn:oasis:names:tc:opendocument:xmlns:xsl-fo-compatible:1.0\" ");
    stream << wxT("xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" ");
    stream << wxT("xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\" ");
    stream << wxT("xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\" ");
    stream << wxT("xmlns:dr3d=\"urn:oasis:names:tc:opendocument:xmlns:dr3d:1.0\" ");
    stream << wxT("xmlns:svg=\"urn:oasis:names:tc:opendocument:xmlns:svg-compatible:1.0\" ");
    stream << wxT("xmlns:chart=\"urn:oasis:names:tc:opendocument:xmlns:chart:1.0\" xmlns:rpt=\"http://openoffice.org/2005/report\" ");
    stream << wxT("xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" ");
    stream << wxT("xmlns:number=\"urn:oasis:names:tc:opendocument:xmlns:datastyle:1.0\" ");
    stream << wxT("xmlns:ooow=\"http://openoffice.org/2004/writer\" ");
    stream << wxT("xmlns:oooc=\"http://openoffice.org/2004/calc\" xmlns:of=\"urn:oasis:names:tc:opendocument:xmlns:of:1.2\" ");
    stream << wxT("xmlns:css3t=\"http://www.w3.org/TR/css3-text/\" xmlns:tableooo=\"http://openoffice.org/2009/table\" ");
    stream << wxT("xmlns:calcext=\"urn:org:documentfoundation:names:experimental:calc:xmlns:calcext:1.0\" ");
    stream << wxT("xmlns:drawooo=\"http://openoffice.org/2010/draw\" ");
    stream << wxT("xmlns:loext=\"urn:org:documentfoundation:names:experimental:office:xmlns:loext:1.0\" ");
    stream << wxT("xmlns:grddl=\"http://www.w3.org/2003/g/data-view#\" ");
    stream << wxT("xmlns:field=\"urn:openoffice:names:experimental:ooo-ms-interop:xmlns:field:1.0\" ");
    stream << wxT("xmlns:math=\"http://www.w3.org/1998/Math/MathML\" ");
    stream << wxT("xmlns:form=\"urn:oasis:names:tc:opendocument:xmlns:form:1.0\" ");
    stream << wxT("xmlns:script=\"urn:oasis:names:tc:opendocument:xmlns:script:1.0\" ");
    stream << wxT("xmlns:dom=\"http://www.w3.org/2001/xml-events\" ");
    stream << wxT("xmlns:xforms=\"http://www.w3.org/2002/xforms\" ");
    stream << wxT("xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" ");
    stream << wxT("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" ");
    stream << wxT("xmlns:formx=\"urn:openoffice:names:experimental:ooxml-odf-interop:xmlns:form:1.0\" ");
    stream << wxT("xmlns:xhtml=\"http://www.w3.org/1999/xhtml\" ");
    stream << wxT("xmlns:officeooo=\"http://openoffice.org/2009/office\" office:version=\"1.2\">") << wxT("\n");

#else

    stream << wxT("<office:document-content xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" ");
    stream << wxT("xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\" ");
    stream << wxT("xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\" ");
    stream << wxT("xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" ");
    stream << wxT("xmlns:draw=\"urn:oasis:names:tc:opendocument:xmlns:drawing:1.0\" ");
    stream << wxT("xmlns:fo=\"urn:oasis:names:tc:opendocument:xmlns:xsl-fo-compatible:1.0\" ");
    stream << wxT("xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" ");
    stream << wxT("xmlns:meta=\"urn:oasis:names:tc:opendocument:xmlns:meta:1.0\" ");
    stream << wxT("xmlns:number=\"urn:oasis:names:tc:opendocument:xmlns:datastyle:1.0\" ");
    stream << wxT("xmlns:svg=\"urn:oasis:names:tc:opendocument:xmlns:svg-compatible:1.0\" ");
    stream << wxT("xmlns:chart=\"urn:oasis:names:tc:opendocument:xmlns:chart:1.0\" ");
    stream << wxT("xmlns:dr3d=\"urn:oasis:names:tc:opendocument:xmlns:dr3d:1.0\" ");
    stream << wxT("xmlns:math=\"http://www.w3.org/1998/Math/MathML\" ");
    stream << wxT("xmlns:form=\"urn:oasis:names:tc:opendocument:xmlns:form:1.0\" ");
    stream << wxT("xmlns:script=\"urn:oasis:names:tc:opendocument:xmlns:script:1.0\" ");
    stream << wxT("xmlns:ooo=\"http://openoffice.org/2004/office\" ");
    stream << wxT("xmlns:ooow=\"http://openoffice.org/2004/writer\" ");
    stream << wxT("xmlns:oooc=\"http://openoffice.org/2004/calc\" ");
    stream << wxT("xmlns:dom=\"http://www.w3.org/2001/xml-events\" ");
    stream << wxT("xmlns:xforms=\"http://www.w3.org/2002/xforms\" ");
    stream << wxT("xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" ");
    stream << wxT("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" office:version=\"1.0\">") << wxT("\n");
#endif

    stream << wxT(" <office:scripts/>") << wxT("\n");
    
    WriteFontFaceDeclarations(stream, styleSheet);
    // stream << wxT("<style:font-face style:name=\"StarBats\" svg:font-family=\"StarBats\" style:font-charset=\"x-symbol\"/>\n");
    
    // Automatic styles have to go in content.xml, not styles.xml
    
    wxRichTextAttr defaultAttr;
    wxRichTextAttr defaultParaAttr;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextStyleSheetDefaults styleDefaults(styleSheet);
    styleDefaults.ApplyDefaults(defaultAttr);
#endif
    if (!defaultAttr.IsDefault())
    {
        const long dodgyFlags = GetParagraphFlagsUnsafeForDefault();

        // Ensure the default paragrah style only has paragraph-specific attributes,
        // because the others will be in the default document paragraph style.
        // We will apply defaultParaAttr when writing paragraph styles.
        wxRichTextAttr tmp(defaultAttr);
        tmp.SetFlags(tmp.GetFlags() & dodgyFlags);
        defaultParaAttr.Apply(tmp);
    }

    stream << wxT(" <office:automatic-styles>") << wxT("\n");
    
    int i;
    for (i = 0; i < (int) styleSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = styleSheet->GetParagraphStyle(i);
        if (IsAutomaticStyle(def->GetName()))
            WriteParagraphStyle(stream, def, styleSheet, false, defaultParaAttr);
    }
    
    for (i = 0; i < (int) styleSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = styleSheet->GetCharacterStyle(i);
        if (IsAutomaticStyle(def->GetName()))
            WriteCharacterStyle(stream, def, styleSheet);
    }
    
    for (i = 0; i < (int) styleSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = styleSheet->GetListStyle(i);
        // All list styles must be written to the content.xml automatic styles section,
        // and not to styles.xml
        WriteListStyle(stream, def, styleSheet);
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < (int) styleSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = styleSheet->GetBoxStyle(i);
        if (IsAutomaticStyle(def->GetName()))
            WriteBoxStyle(stream, def, styleSheet);
    }

    for (i = 0; i < (int) GetExtraStyles().GetSectionStyles().GetCount(); i++)
    {
        const wxRichTextSectionStyle& style = GetExtraStyles().GetSectionStyles()[i];
        stream << wxT("<style:style style:name=\"") << GetODTStyleName(style.GetName()) << wxT("\" style:family=\"section\">\n");
        stream << wxT("  <style:section-properties style:editable=\"false\">\n");
        stream << wxT("      <style:columns fo:column-count=\"") << wxString::Format(wxT("%d"), style.m_columnCount);
        stream << wxT("\" fo:column-gap=\"") << wxString::Format(wxT("%d"), style.m_columnGap) << wxT("\"/>\n");
        stream << wxT("  </style:section-properties>\n");
        stream << wxT("</style:style>\n");
    }
#endif

    // Graphic style
    stream << wxT("<style:style style:name=\"fr1\" style:family=\"graphic\" style:parent-style-name=\"Graphics\">") << wxT("\n");
    // Changed vertical-rel from baseline to text, so images centre with respect to centre of character
    stream << wxT("<style:graphic-properties fo:margin-top=\"0cm\" fo:margin-bottom=\"0cm\" style:vertical-pos=\"middle\" style:vertical-rel=\"text\" style:horizontal-pos=\"center\" style:horizontal-rel=\"paragraph\" style:mirror=\"none\" fo:clip=\"rect(0cm 0cm 0cm 0cm)\" draw:luminance=\"0%\" draw:contrast=\"0%\" draw:red=\"0%\" draw:green=\"0%\" draw:blue=\"0%\" draw:gamma=\"1\" draw:color-inversion=\"false\" draw:transparency=\"0%\" draw:color-mode=\"standard\"/>") << wxT("\n");
    stream << wxT("</style:style>") << wxT("\n");

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < (int) GetExtraStyles().GetMiscStyles().GetCount(); i++)
    {
        const wxRichTextMiscStyle& style(GetExtraStyles().GetMiscStyles().GetDefinitions()[i]);
        if (style.GetType() == wxT("date-style") || style.GetType() == wxT("time-style"))
        {
            wxString xml = wxRichTextDateFormatter::CreateODTStyle(style.GetValue(), style.GetType(), style.GetName());
            stream << xml;
        }
    }
#endif

#if 0    
    stream << wxT("  <style:style style:name=\"AutoSuperscript\" style:family=\"text\">") << wxT("\n");
    stream << wxT("   <style:properties style:text-position=\"super 58%\"/>") << wxT("\n");
    stream << wxT("  </style:style>") << wxT("\n");
    // Character formatting styles
    stream << wxT("<style:style style:name=\"AutoBold\" style:family=\"text\">")
        << wxT("<style:properties fo:font-weight=\"bold\" style:font-weight-asian=\"bold\" style:font-weight-complex=\"bold\"/>")
        << wxT("</style:style>") << wxT("\n")
        << wxT("<style:style style:name=\"AutoItalic\" style:family=\"text\">")
        << wxT("<style:properties fo:font-style=\"italic\" style:font-style-asian=\"italic\" style:font-style-complex=\"italic\"/>")
        << wxT("</style:style>") << wxT("\n")
        << wxT("<style:style style:name=\"AutoUnderline\" style:family=\"text\">")
        << wxT("<style:text-properties style:text-underline-style=\"solid\" style:text-underline-width=\"auto\" style:text-underline-color=\"font-color\"/>")
        //<< wxT("<style:properties style:text-underline=\"single\" style:text-underline-color=\"font-color\"/>")
        << wxT("</style:style>") << wxT("\n");
#endif    
    stream << wxT(" </office:automatic-styles>") << wxT("\n");
    stream << wxT(" <office:body>") << wxT("\n");
    stream << wxT(" <office:text>") << wxT("\n");
    stream << wxT("  <text:sequence-decls>") << wxT("\n");

#ifdef wxHAVE_RICHTEXT2
    if (GetExtraStyles().GetSequenceDefinitions().GetCount() > 0)
    {
        size_t s;
        for (s = 0; s < GetExtraStyles().GetSequenceDefinitions().GetCount(); s++)
        {
            wxRichTextSequenceDefinition& def = GetExtraStyles().GetSequenceDefinitions().GetDefinitions()[s];
            stream << wxT("    <text:sequence-decl text:display-outline-level=\"") << (def.m_restartAtLevel+1) << wxT("\"");
            stream << wxT(" text:name=\"") << def.GetName() << wxT("\"");
            if (!def.m_chapterNumberSeparator.IsEmpty())
                stream << wxT(" text:separation-character=\"") << def.m_chapterNumberSeparator << wxT("\"");
            stream << wxT("/>\n");
        }
    }
	else
#endif
	{
        stream << wxT("   <text:sequence-decl text:display-outline-level=\"0\" text:name=\"Illustration\"/>") << wxT("\n");
        stream << wxT("   <text:sequence-decl text:display-outline-level=\"0\" text:name=\"Table\"/>") << wxT("\n");
        stream << wxT("   <text:sequence-decl text:display-outline-level=\"0\" text:name=\"Text\"/>") << wxT("\n");
        stream << wxT("   <text:sequence-decl text:display-outline-level=\"0\" text:name=\"Drawing\"/>") << wxT("\n");
    }

    stream << wxT("  </text:sequence-decls>") << wxT("\n");

    return true;
}

// Generate OpenDocument content.xml foot, after content ends
bool wxRichTextODTHandler::WriteFoot(wxTextOutputStream& stream)
{
    stream << wxT("</office:text>") << wxT("\n");
    stream << wxT("</office:body>") << wxT("\n");
    stream << wxT("</office:document-content>") << wxT("\n");

    return true;
}

#endif
// wxUSE_STREAMS

/// Delete the in-memory or temporary files generated by the last operation
bool wxRichTextODTHandler::DeleteTemporaryImages()
{
    return DeleteTemporaryImages(GetFlags(), m_imageLocations);
}

/// Delete the in-memory or temporary files generated by the last operation
bool wxRichTextODTHandler::DeleteTemporaryImages(int flags, const wxArrayString& imageLocations)
{
    size_t i;
    for (i = 0; i < imageLocations.GetCount(); i++)
    {
        wxString location = imageLocations[i];

        if (wxFileExists(location))
            wxRemoveFile(location);
    }

    return true;
}

/// Is this style an automatic style?
bool wxRichTextODTHandler::IsAutomaticStyle(const wxString& styleName)
{
    return (styleName.Find(wxT("+")) != wxNOT_FOUND) || (sm_automaticStyles.Index(styleName) != wxNOT_FOUND);
}

/// Clear automatic styles from the given sheet, returning the number deleted
int wxRichTextODTHandler::PurgeAutomaticStyles(wxRichTextStyleSheet* styleSheet)
{
    int count = 0;

    size_t i;
    for (i = 0; i < sm_automaticStyles.GetCount(); i++)
    {
        wxString autoStyle(sm_automaticStyles[i]);
        wxRichTextParagraphStyleDefinition* def = styleSheet->FindParagraphStyle(autoStyle);
        if (def)
        {
            styleSheet->RemoveParagraphStyle(def, true);
            count ++;
        }
        else
        {
            wxRichTextCharacterStyleDefinition* cDef = styleSheet->FindCharacterStyle(autoStyle);
            if (cDef)
            {
                styleSheet->RemoveCharacterStyle(cDef, true);
                count ++;
            }
            else
            {
                wxRichTextListStyleDefinition* lDef = styleSheet->FindListStyle(autoStyle);
                if (lDef)
                {
                    styleSheet->RemoveListStyle(lDef, true);
                    count ++;
                }
#ifdef wxHAVE_RICHTEXT2
                else
                {
                    wxRichTextBoxStyleDefinition* bDef = styleSheet->FindBoxStyle(autoStyle);
                    if (bDef)
                    {
                        styleSheet->RemoveBoxStyle(bDef, true);
                        count ++;
                    }
                }
#endif
            }
        }
    }

    sm_automaticStyles.Clear();
    return count;    
}

bool wxRichTextODTHandler::IsHyphenationSuppressing(const wxString& style) const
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

bool wxRichTextODTHandler::IsPageBreakAfterSuppressing(const wxString& style) const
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

bool wxRichTextODTHandler::IsPageBreakBeforeSuppressing(const wxString& style) const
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

/// Convert plain text, adding special spaces if necessary for hyphens and abbreviations
wxString wxRichTextODTHandler::ProcessContent(const wxString& text1, bool allowLineBreak)
{
    wxString text(text1);

    if (GetSoftHyphenationTable())
        wxRichTextBufferManipulation::DoSoftHyphenation(text, GetSoftHyphenationTable());

    if (GetAbbreviationTable())
        wxRichTextBufferManipulation::DoAbbreviations(text, GetAbbreviationTable());

    if (GetGuillemetMode() != GuillemetMode_None)
        wxRichTextBufferManipulation::ProcessGuillemets(GetGuillemetMode(), text);

    text = NormalizeText(text, allowLineBreak);
    return text;
}

/// Convert plain text to XML/ODT-friendly format
wxString wxRichTextODTHandler::NormalizeText(const wxString& text, bool allowLineBreak)
{
    wxString text2(text);
    text2.Replace(wxT("&"), wxT("&amp;"), TRUE);
    text2.Replace(wxT(">"), wxT("&gt;"), TRUE);
    text2.Replace(wxT("<"), wxT("&lt;"), TRUE);
    text2.Replace(wxT("\""), wxT("&quot;"), TRUE);

    // Characters that can be pasted from Word and can cause problems in OpenOffice
    
    wxString toReplace(wxT(" "));

#if 0    

#if wxUSE_UNICODE
    // Inverted comma
    toReplace[0] = (wxChar) 8220;
    text2.Replace(toReplace, wxT("'"));
    
    toReplace[0] = (wxChar) 8221;
    text2.Replace(toReplace, wxT("'"));
    
    // Double inverted comma
    toReplace[0] = (wxChar) 8216;
    text2.Replace(toReplace, wxT("\""));
    
    toReplace[0] = (wxChar) 8217;
    text2.Replace(toReplace, wxT("\""));
    
    // Hyphen
    toReplace[0] = (wxChar) 8211;
    text2.Replace(toReplace, wxT("-"));
#else
    // Inverted comma
    toReplace[0] = (wxChar) 0x92;
    text2.Replace(toReplace, wxT("'"));
    
    toReplace[0] = (wxChar) 0x91;
    text2.Replace(toReplace, wxT("'"));
    
    // Double inverted comma
    toReplace[0] = (wxChar) 0x93;
    text2.Replace(toReplace, wxT("\""));
    
    toReplace[0] = (wxChar) 0x94;
    text2.Replace(toReplace, wxT("\""));
    
    // Hyphen
    toReplace[0] = (wxChar) 0x96;
    text2.Replace(toReplace, wxT("-"));
#endif

#endif
    // 0

    toReplace[0] = (wxChar) 11;
    text2.Replace(toReplace, wxT(""));

    // Whitespace character reported to be inserted into text and then trips up OO.
    toReplace[0] = (wxChar) 19;
    text2.Replace(toReplace, wxT(" "));

    // ASCII 29 is not valid
    if (!allowLineBreak)
    {
        toReplace[0] = (wxChar) 29;
        text2.Replace(toReplace, wxT(" "));
    }

    return text2;
}

// Mark character and paragraph styles as needing to be replicated in styles.xml, for example
// if they are referenced by headers.
void wxRichTextODTHandler::MarkAutoStylesForStylesXML(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        if (wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
        {
            wxRichTextParagraphStyleDefinition* def = sheet->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
            if (def)
                def->GetProperties().SetProperty(wxT("BelongsToStylesXML"), true);
        }
        it.NextParagraph();
    }

    it.Reset();
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetAttributes().HasCharacterStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
        {
            wxRichTextCharacterStyleDefinition* def = sheet->FindCharacterStyle(obj->GetAttributes().GetCharacterStyleName());
            if (def)
                def->GetProperties().SetProperty(wxT("BelongsToStylesXML"), true);
        }
        it.NextObject();
    }
#endif
}

/// Convert style name to ODT-friendly name (replacing spaces)
wxString wxRichTextODTHandler::GetODTStyleName(const wxString& styleName)
{
    wxString s(styleName);
    s.Replace(wxT(" "), wxT("_20_"));
    s.Replace(wxT("("), wxT("_28_"));
    s.Replace(wxT(")"), wxT("_29_"));
    s = NormalizeText(s);

    if (PruningUnusedStyles() && !IsAutomaticStyle(styleName))
    {
        // Assume all automatic styles are used, otherwise they wouldn't be present.
        wxRichTextODTStringHashMap::iterator entry = sm_abbreviatedStyleHashMap->find(styleName);
        if (entry == sm_abbreviatedStyleHashMap->end())
        {
            (*sm_abbreviatedStyleHashMap)[styleName] = styleName;
        }
    }

    return s;
}

// Has this style been used?
bool wxRichTextODTHandler::GetStyleUsed(const wxString& name)
{
    if (!sm_abbreviatedStyleHashMap)
        return true;

    return (sm_abbreviatedStyleHashMap->find(name) != sm_abbreviatedStyleHashMap->end());
}

/// Convert pixels to cm
double wxRichTextODTHandler::PixelsToCm(int pixels)
{
#if 0
    // Fudge factor to reproduce roughly what OO does
    // DISABLED - adjustable dpi is better.
    return (((double) pixels) / 36.88) ;
#else
    // The default is 96 DPI, but can be customised.

    double cm = ((double) pixels) * 2.54 / (double) m_dpi;
    return cm;
#endif
}

#if 0
/// Convert points to cm
double wxRichTextODTHandler::PointsToCm(int points)
{
}
#endif

#ifdef wxHAVE_RICHTEXT2

// Gets the value + dimension
wxString wxRichTextODTHandler::GetDimension(const wxTextAttrDimension& dim)
{
    wxString s;
    if (dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
    {
        s << wxToCLocale(wxString::Format(wxT("%.2fcm"), dim.GetValue() / 100.0));
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
    {
        s << dim.GetValue() << wxT("px");
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        s << dim.GetValue() << wxT("%");
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_POINTS)
    {
        s << dim.GetValue() << wxT("pt");
    }
    else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
    {
        s << wxToCLocale(wxString::Format(wxT("%.2fpt"), float(dim.GetValue())/100.0));
    }
    return s;
}


// Add/subtract dim2 to/from dim1 if we can convert the unit. Use this to reduce width/height
// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
bool wxRichTextODTHandler::AddDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2, int sign)
{
    if (dim1.IsValid() && dim2.IsValid())
    {
        if (dim1.GetUnits() == dim2.GetUnits())
            dim1.SetValue(dim1.GetValue() + (sign * dim2.GetValue()), dim1.GetUnits());
        else if (dim1.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && dim2.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
        {
            wxTextAttrDimensionConverter converter(GetDPI());
            if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
                dim1.SetValue(dim1.GetValue() + (sign * converter.GetPixels(dim2)), wxTEXT_ATTR_UNITS_PIXELS);
            else if (dim1.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
                dim1.SetValue(dim1.GetValue() + (sign * converter.GetTenthsMM(dim2)), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }
    }

    return true;
}

bool wxRichTextODTHandler::SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2)
{
    return AddDimension(dim1, dim2, -1);
}
#endif

// Convert from Jutoh to ODT size.
// Images: Jutoh size is image size, ODT size includes padding
// Text boxes and tables: Jutoh size is everything including margins and padding,
//   ODT size includes padding only.
bool wxRichTextODTHandler::AdjustSize(wxRichTextAttr& attr, bool isImage)
{
#ifdef wxHAVE_RICHTEXT2
    if (isImage)
    {
        // Word doesn't like padding optimization, whether opened directly in Word
        // or via DOC/DOCX saving from LO/OO
        if (GetOptimizeImagesForWord())
        {
            attr.GetTextBoxAttr().GetPadding().Reset();
        }
        else
        {
            // Width
            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetLeft());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetPadding().GetRight());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetLeft().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetBorder().GetRight().GetWidth());

            // Height
            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());

            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());

            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetTop());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetPadding().GetBottom());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetTop().GetWidth());
            AddDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetBorder().GetBottom().GetWidth());
        }
    }
    else
    {
        // Width
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetLeft());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), attr.GetTextBoxAttr().GetMargins().GetRight());

        // Height
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());

        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetMinSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());

        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetTop());
        SubtractDimension(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), attr.GetTextBoxAttr().GetMargins().GetBottom());
    }
#endif
    return true;
}

#if 0
static double RoundTwoPlaces(double n)
{
    double n2 = n * 100.0;
    return int(n2 + 0.5) / 100.0;
}
#endif

bool wxRichTextODTHandler::AdjustSize(double& widthCm, double& heightCm, wxRichTextAttr& attr, bool isImage)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextAttr attr1(attr);
    if (attr1.GetTextBoxAttr().GetWidth().IsValid())
        attr1.GetTextBoxAttr().GetSize().SetWidth((int) (widthCm * 100), wxTEXT_ATTR_UNITS_TENTHS_MM);
    if (attr1.GetTextBoxAttr().GetHeight().IsValid())
        attr1.GetTextBoxAttr().GetSize().SetHeight((int) (heightCm * 100), wxTEXT_ATTR_UNITS_TENTHS_MM);

    AdjustSize(attr1, isImage);

    attr = attr1;

    if (attr1.GetTextBoxAttr().GetWidth().IsValid())
        widthCm = double(attr1.GetTextBoxAttr().GetSize().GetWidth().GetValue()) * double(0.01);
    if (attr1.GetTextBoxAttr().GetHeight().IsValid())
        heightCm = double(attr1.GetTextBoxAttr().GetSize().GetHeight().GetValue()) * double(0.01);
#endif
    return true;
}

// Reset any variables used for writing lists, etc.
void wxRichTextODTHandler::Reset()
{
    m_inTable = false;
    m_currentBookmarkName = wxEmptyString;
    m_bookmarks.Clear();

    if (!IsImageSharing())
        sm_imageInfo.Clear();
    
    ClearTemporaryImageLocations();

    m_embeddedObjectLocations.Clear();
    m_embeddedObjectNames.Clear();
}

// Use progress notifier to notify app about progress.
bool wxRichTextODTHandler::Notify(const wxString& msg)
{
    if (GetProgress())
        return GetProgress()->UpdateDetail(msg);
    else
        return true;
}

// Determines which max dimension should get priority, and returns new width and height
bool wxRichTextODTHandler::ScaleImageSize(int maxImageWidth, int maxImageHeight, int& imageWidth, int& imageHeight)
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

// Find the image info for this name
int wxRichTextODTHandler::FindImageInfo(const wxString& name)
{
    size_t i;
    for (i = 0; i < sm_imageInfo.GetCount(); i++)
    {
        if (GetRootImageName(sm_imageInfo[i].m_specifiedName) == GetRootImageName(name))
            return i;
    }
    return -1;
}

// Make a name we can use for comparison or making a filename
// that strips out text after a # (hash) character used for allow
// image names to be sort-off the same.
wxString wxRichTextODTHandler::GetRootImageName(const wxString& imageName)
{
    // Actually, we're now stripping off the suffix on ODT import.
#if 0
    if (imageName.Find(wxT("#")) != wxNOT_FOUND)
        return imageName.BeforeFirst(wxT('#'));
    else
#endif
        return imageName;
}

void wxRichTextODTHandler::BeginImageSharing()
{
    sm_imageSharing = true;
    sm_objectCounter = 1;

    sm_imageInfo.Clear();
}

void wxRichTextODTHandler::EndImageSharing()
{
    sm_imageSharing = false;
    sm_imageInfo.Clear();
}

// Start abbreviating style names
void wxRichTextODTHandler::StartStylesheetOptimization(int options)
{
    sm_styleSheetOptimizationOptions = options;
    if (!sm_abbreviatedStyleHashMap && options)
    {
        sm_abbreviatedStyleHashMap = new wxRichTextODTStringHashMap;
    }
}

// End abbreviating style names
void wxRichTextODTHandler::EndStylesheetOptimization()
{
    if (sm_abbreviatedStyleHashMap)
    {
        delete sm_abbreviatedStyleHashMap;
        sm_abbreviatedStyleHashMap = NULL;
    }
    sm_styleSheetOptimizationOptions = 0;
}

// Ensure we take into account base styles when pruning
void wxRichTextODTHandler::AddUsedBaseStyles(wxRichTextStyleSheet* sheet)
{
    wxRichTextODTStringHashMap::iterator it;
    for( it = sm_abbreviatedStyleHashMap->begin(); it != sm_abbreviatedStyleHashMap->end(); ++it )
    {
        wxString styleName = it->first;

        {
            wxRichTextParagraphStyleDefinition* def = sheet->FindParagraphStyle(styleName);
            if (def)
            {
                wxArrayString seen;
                wxString baseStyle = def->GetBaseStyle();
                while (!baseStyle.IsEmpty())
                {
                    seen.Add(baseStyle);

                    if (!GetStyleUsed(baseStyle))
                        (*sm_abbreviatedStyleHashMap)[baseStyle] = baseStyle;
                    def = sheet->FindParagraphStyle(baseStyle);
                    if (def)
                    {
                        baseStyle = def->GetBaseStyle();
                        // Loop detection
                        if (!baseStyle.IsEmpty() && seen.Index(baseStyle) != wxNOT_FOUND)
                            baseStyle = wxEmptyString;
                    }
                    else
                        baseStyle = wxEmptyString;
                }
            }
        }

        {
            wxRichTextCharacterStyleDefinition* def = sheet->FindCharacterStyle(styleName);
            if (def)
            {
                wxArrayString seen;
                wxString baseStyle = def->GetBaseStyle();
                while (!baseStyle.IsEmpty())
                {
                    seen.Add(baseStyle);

                    if (!GetStyleUsed(baseStyle))
                        (*sm_abbreviatedStyleHashMap)[baseStyle] = baseStyle;
                    def = sheet->FindCharacterStyle(baseStyle);
                    if (def)
                    {
                        baseStyle = def->GetBaseStyle();
                        // Loop detection
                        if (!baseStyle.IsEmpty() && seen.Index(baseStyle) != wxNOT_FOUND)
                            baseStyle = wxEmptyString;
                    }
                    else
                        baseStyle = wxEmptyString;
                }
            }
        }

        {
            wxRichTextListStyleDefinition* def = sheet->FindListStyle(styleName);
            if (def)
            {
                wxArrayString seen;
                wxString baseStyle = def->GetBaseStyle();
                while (!baseStyle.IsEmpty())
                {
                    seen.Add(baseStyle);

                    if (!GetStyleUsed(baseStyle))
                        (*sm_abbreviatedStyleHashMap)[baseStyle] = baseStyle;
                    def = sheet->FindListStyle(baseStyle);
                    if (def)
                    {
                        baseStyle = def->GetBaseStyle();
                        // Loop detection
                        if (!baseStyle.IsEmpty() && seen.Index(baseStyle) != wxNOT_FOUND)
                            baseStyle = wxEmptyString;
                    }
                    else
                        baseStyle = wxEmptyString;
                }
            }
        }

#ifdef wxUSE_RICHTEXT2
        {
            wxRichTextBoxStyleDefinition* def = sheet->FindBoxStyle(styleName);
            if (def)
            {
                wxArrayString seen;
                wxString baseStyle = def->GetBaseStyle();
                while (!baseStyle.IsEmpty())
                {
                    seen.Add(baseStyle);

                    if (!GetStyleUsed(baseStyle))
                        (*sm_abbreviatedStyleHashMap)[baseStyle] = baseStyle;
                    def = sheet->FindBoxStyle(baseStyle);
                    if (def)
                    {
                        baseStyle = def->GetBaseStyle();
                        // Loop detection
                        if (!baseStyle.IsEmpty() && seen.Index(baseStyle) != wxNOT_FOUND)
                            baseStyle = wxEmptyString;
                    }
                    else
                        baseStyle = wxEmptyString;
                }
            }
        }
#endif
    }
}

// Register all styles so we know which have been used
void wxRichTextODTHandler::RegisterStyles(const wxRichTextBuffer& buffer)
{
    {
        wxRichTextIterator it(& buffer);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            if (!para->GetAttributes().GetParagraphStyleName().IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
                (void) GetODTStyleName(para->GetAttributes().GetParagraphStyleName());
            if (!para->GetAttributes().GetListStyleName().IsEmpty())
                (void) GetODTStyleName(para->GetAttributes().GetListStyleName());
            it.NextParagraph();
        }
    }

    {
        wxRichTextIterator it(& buffer);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (!obj->GetAttributes().GetCharacterStyleName().IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
                (void) GetODTStyleName(obj->GetAttributes().GetCharacterStyleName());
#ifdef wxUSE_RICHTEXT2
            if (!obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName().IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName()))
                (void) GetODTStyleName(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
#endif
            it.NextObject();
        }
    }
}

void wxRichTextODTImageInfo::Copy(const wxRichTextODTImageInfo& info)
{
    m_widthCm = info.m_widthCm;
    m_heightCm = info.m_heightCm;
    m_relativeWidth = info.m_relativeWidth;
    m_relativeHeight = info.m_relativeHeight;
    m_styleName = info.m_styleName;
    m_graphicName = info.m_graphicName;
    m_specifiedName = info.m_specifiedName;
    m_filename = info.m_filename;
    m_url = info.m_url;
}

#endif
// wxUSE_RICHTEXT

