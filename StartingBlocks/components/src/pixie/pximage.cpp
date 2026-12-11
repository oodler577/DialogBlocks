/////////////////////////////////////////////////////////////////////////////
// Name:        pximage.cpp
// Purpose:     Image document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pximage.cpp,v 1.12 2007/12/06 14:19:02 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/image.h>
#include <wx/file.h>
#include <wx/datstrm.h>
#include "wx/txtstrm.h"
#include <wx/textfile.h>
#include <wx/variant.h>
#include <wx/wfstream.h>
#include <wx/statline.h>
#include <wx/valgen.h>
#include <wx/quantize.h>
#include <wx/filename.h>
#include <wx/dnd.h>
#include <wx/dcbuffer.h>
#include "wx/filesys.h"
#include "datautils/datautils.h"

#include "fileutils/fileutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxframe.h"
#include "pixie/pxthumbnail.h"

#include "pixie/pximage.h"
#include "pixie/pxutils.h"
#include "pixie/pxxpmwriter.h"

#include "pixie/bitmaps/open.xpm"
#include "pixie/bitmaps/copy.xpm"
#include "pixie/bitmaps/paste.xpm"
#include "pixie/bitmaps/save.xpm"
#include "pixie/bitmaps/editimage.xpm"
#include "pixie/bitmaps/switch.xpm"

#include "uiutils/bitmaps/tagmenubutton.xpm"

#include "toolbarcust/toolbarcust.h"

static void pxDrawBorder(wxDC& dc, const wxRect& rect);

/*
 * pxImageDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxImageDocument, pxDocument)

int pxImageDocument::sm_defaultImageType = wxBITMAP_TYPE_PNG;

pxImageDocument::pxImageDocument(const wxString& name):
	pxDocument(name)
{
    m_scaleToFit = false;
    m_zoomLevel = 100;

    m_enableImage = true;
	m_panelShown = true;

    SetIconName(wxT("image"));
    SetTypeName(wxT("image-document"));
    SetDefaultExtension(wxT("png"));
}

pxImageDocument::~pxImageDocument()
{
}

/// Clone the document.
pxDocument* pxImageDocument::Clone(pxProject* project)
{
    pxImageDocument* doc = new pxImageDocument(GetName());
    if (!IsLoaded())
        Load();

    doc->CopyObject(*this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());
    doc->SetModified(true);
    doc->SetLoaded(true);

    return doc;
}

/// Helper for Clone
void pxImageDocument::CopyObject(const pxImageDocument& doc)
{
    pxDocument::CopyObject(doc);

    m_scaleToFit = doc.m_scaleToFit;
    m_zoomLevel = doc.m_zoomLevel;
    m_bitmap = doc.m_bitmap;
    m_imageBlock = doc.m_imageBlock;

    m_imageFilename = doc.m_imageFilename;
	m_alignment = doc.m_alignment;
	m_leftPadding = doc.m_leftPadding;
    m_rightPadding = doc.m_rightPadding;
    m_topPadding = doc.m_topPadding;
    m_bottomPadding = doc.m_bottomPadding;
	m_finalWidth = doc.m_finalWidth;
    m_finalHeight = doc.m_finalHeight;
	m_alternativeText = doc.m_alternativeText;
	m_enableImage = doc.m_enableImage;
	m_panelShown = doc.m_panelShown;
}

// Save to stream
bool pxImageDocument::SaveStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    if (!dataStream.IsOk())
        return false;

    pxWriteAttributeValue(wxVariant(m_scaleToFit, wxT("scale-to-fit")), dataStream);
    pxWriteAttributeValue(wxVariant(m_zoomLevel, wxT("zoom-level")), dataStream);

    pxWriteAttributeValue(wxVariant(m_imageFilename, wxT("image-filename")), dataStream);
    pxWriteAttributeValue(wxVariant(m_alignment, wxT("alignment")), dataStream);
    pxWriteAttributeValue(wxVariant(m_leftPadding, wxT("left-padding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_rightPadding, wxT("right-padding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_topPadding, wxT("top-padding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_bottomPadding, wxT("bottom-padding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_finalWidth, wxT("final-width")), dataStream);
    pxWriteAttributeValue(wxVariant(m_finalHeight, wxT("final-height")), dataStream);
    pxWriteAttributeValue(wxVariant(m_alternativeText, wxT("alt-text")), dataStream);
    pxWriteAttributeValue(wxVariant(m_enableImage, wxT("enable-image")), dataStream);
    pxWriteAttributeValue(wxVariant(m_panelShown, wxT("show-panel")), dataStream);
    pxWriteAttributeValue(wxVariant(DataUtilities::ArrayToString(m_tags), wxT("document-tags")), dataStream);

    pxWriteAttributeValue(wxVariant(wxT(""), wxT("image-block")), dataStream);

    m_imageBlock.Write(stream, dataStream);

    pxWriteAttributeEnd(dataStream);

    return true;
}

// Unload the data from the document, to free up memory.
bool pxImageDocument::Unload()
{
    m_imageBlock.Clear();
    m_bitmap = wxNullBitmap;

    SetLoaded(false);
    return true;
}

// Load from stream
bool pxImageDocument::LoadStream(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);

    if (stream.IsOk())
    {
        wxVariant attr;

        // Get project properties
        while (pxReadAttributeValue(attr, dataStream))
        {
            wxString name(attr.GetName());
            if (name == wxT("scale-to-fit"))
                m_scaleToFit = attr.GetBool();
            else if (name == wxT("zoom-level"))
                m_zoomLevel = attr.GetLong();

            else if (name == wxT("image-filename"))
                 m_imageFilename = attr.GetString();
            else if (name == wxT("alignment"))
                 m_alignment = attr.GetString();            
            else if (name == wxT("left-padding"))
                 m_leftPadding = attr.GetString();
            else if (name == wxT("right-padding"))
                 m_rightPadding = attr.GetString();
            else if (name == wxT("top-padding"))
                 m_topPadding = attr.GetString();
            else if (name == wxT("bottom-padding"))
                 m_bottomPadding = attr.GetString();
            else if (name == wxT("final-width"))
                 m_finalWidth = attr.GetString();
            else if (name == wxT("final-height"))
                 m_finalHeight = attr.GetString();
            else if (name == wxT("alt-text"))
                 m_alternativeText = attr.GetString();
            else if (name == wxT("enable-image"))
                 m_enableImage = attr.GetBool();
            else if (name == wxT("show-panel"))
                 m_panelShown = attr.GetBool();            
            else if (name == wxT("document-tags"))
                 m_tags = DataUtilities::StringToArray(attr.GetString());
            
            else if (name == wxT("image-block"))
            {
                m_imageBlock.Read(stream, dataStream);

                // TODO: Might put the cached bitmap in the view rather
                // than the document. However this would slow down
                // flipping between image documents.
                wxImage image;
                if (m_imageBlock.Load(image))
                    m_bitmap = wxBitmap(image);
            }
        }

        return true;
    }
    else
        return false;
}

int pxImageDocument::DetermineImageType(const wxString& filename) const
{
    wxString path, name, ext;

    wxFileName::SplitPath(filename, & path, & name, & ext);

    ext.MakeLower();
    if (ext == _T("jpg") || ext == _T("jpeg"))
        return wxBITMAP_TYPE_JPEG;
    else if (ext == _T("gif"))
        return wxBITMAP_TYPE_GIF;
    else if ((ext == _T("tif")) || (ext == _T("tiff")))
        return wxBITMAP_TYPE_TIF;
    else if (ext == _T("bmp"))
        return wxBITMAP_TYPE_BMP;
    else if (ext == _T("png"))
        return wxBITMAP_TYPE_PNG;
    else if (ext == _T("pnm"))
        return wxBITMAP_TYPE_PNM;
    else if (ext == _T("pcx"))
        return wxBITMAP_TYPE_PCX;
    else if (ext == _T("ico"))
        return wxBITMAP_TYPE_ICO;
    else if (ext == _T("xpm"))
        return wxBITMAP_TYPE_XPM;
    else
        return -1;
}

bool pxImageDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    bool unloadDocument = false;

    int width = 0;
    int height = 0;

    if (!IsLoaded())
    {
        Load();
        unloadDocument = true;
    }

    wxString imagePath = wxT("image-unavailable.jpg");
    if (IsLoaded() && m_imageBlock.Ok())
    {
        imagePath = GetImageFilename(wxImageBlock::DetermineExtension(m_imageBlock.GetImageType()));
        pxGetProjectManager().AddTemporaryFile(imagePath);
        if (m_bitmap.IsOk())
        {
            width = m_bitmap.GetWidth();
            height = m_bitmap.GetHeight();
        }
        else
        {
            wxImage image;
            if (m_imageBlock.Load(image))
            {
                width = image.GetWidth();
                height = image.GetHeight();
            }
        }
        m_imageBlock.Write(imagePath);
    }

    stream << _T("<center>\n");
    stream << _T("<img src=\"") ;

    if (pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_EXTERNAL)
    {
        stream << wxT("data:");
        stream << pxGetImageMimeType(DetermineImageType(imagePath));
        stream << wxT(";base64,");

        wxChar* data = pxEncodeImageBase64(imagePath);
        if (data)
            stream << data;

        delete[] data;
    }
    else
    {
        if (localFile)
            stream << wxFileSystem::FileNameToURL(imagePath);
        else
            stream << wxFileNameFromPath(imagePath); // TODO
    }

    stream << _T("\"");
    
    // If width is too much, goes off the edge of the page.
    // If height is too much, wxHTML crashes.
    double scale = 1.0;
    if (width > 500 || height > 500)
    {
        if (width > height)
            scale = (500.0 / (double)width);
        else
            scale = (500.0 / (double)height);
        
        int w = (int) (scale * (double) width);
        int h = (int) (scale * (double) height);
        stream << _T(" width=\"") << (int) w << wxT("\"");
        stream << _T(" height=\"") << (int) h << wxT("\"");
    }
    stream << _T("/>\n");
    stream << _T("</center><P>\n");

    if (unloadDocument)
    {
        m_imageBlock.Clear();
        m_bitmap = wxNullBitmap;
        SetLoaded(false);
    }
    
    return true;
}

wxString pxImageDocument::GetImageFilename(const wxString& ext)
{
    if (m_tempFilename.IsEmpty() || FileUtilities::GetExtension(m_tempFilename) != ext)
    {
        wxString dir = FileUtilities::GetTempDirectory();

        static int count = 1;

        m_tempFilename = dir + wxFILE_SEP_PATH + wxString::Format(wxT("image-%d.%s"), count, ext.c_str());
        count ++;
    }
    return m_tempFilename;
}

// Clipboard operations
bool pxImageDocument::ClipboardCopy()
{
    wxBusyCursor wait;
    if (m_bitmap.Ok() && !wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->SetData(new wxBitmapDataObject(m_bitmap)))
        {
            wxTheClipboard->Close();
            return true;
        }
        else
            return false;
    }
    return false;
}

bool pxImageDocument::ClipboardPaste()
{
    wxBusyCursor wait;

    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            wxBitmapDataObject data;
            wxTheClipboard->GetData(data);

            wxBitmap bitmap = data.GetBitmap();
            wxTheClipboard->Close();

            if (bitmap.Ok())
            {
                m_bitmap = bitmap;

                SetModified(true);

                wxImage image = m_bitmap.ConvertToImage();

                // TODO: configurable type for saving
                m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);

                pxThumbnailBundle bundle;
                CreateAndSaveThumbnail(image, bundle);

                pxImageView* view = (pxImageView*) GetView();
                if (view)
                {
                    view->TransferDataToView(this);
                    pxImageViewerWindow* imageViewerWindow = view->GetImageWindow();
                    if (imageViewerWindow)
                    {
                        imageViewerWindow->UpdateScrollbarSizes();
                        imageViewerWindow->Refresh(true);
                    }
                }

                if (GetParent())
                    GetParent()->UpdateChildThumbnail(this);

#if 0
                if (pxGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
                    MakePreview(true);
#endif

                return true;
            }
        }
        else
            wxTheClipboard->Close();
    }
    return false;
}

/// Get the preview image filename
wxString pxImageDocument::GetPreviewFilename()
{
    return wxEmptyString;
#if 0
    wxString filename(GetFullPath());

    if (filename.IsEmpty())
        return wxEmptyString;

    pxStripExtension(filename);
    filename += wxT(".prv.jpg");

    return filename;
#endif
}

/// Make a preview image, only if it
/// doesn't exist unless force == true
bool pxImageDocument::MakePreview(bool force)
{
#if 0
    if (GetFilename().IsEmpty())
        return false;    

    wxString filename(GetFullPath());
    wxString previewFilename(GetPreviewFilename());
    if (wxFileExists(previewFilename) && !force)
    {
        wxLogNull nullLog;
        // Don't regenerate if the preview is up-to-date
        if (wxFileName(filename).GetModificationTime() <= wxFileName(previewFilename).GetModificationTime())
            return true;
    }

    // Can't make a preview for an icon yet, only a bitmap
    if (!IsLoaded())
        Load();

    if (!IsLoaded() || !GetBitmap().Ok())
        return false;

    wxImage image(GetBitmap().ConvertToImage());
    int width = image.GetWidth();
    int height = image.GetHeight();
    double scaleX = ((double)pxGetProjectManager().GetPreviewSize().x)/(double)width;
    double scaleY = ((double)pxGetProjectManager().GetPreviewSize().y)/(double)height;
    double scale = wxMin(scaleX, scaleY);
    if (scale > 1.0)
        scale = 1.0;

    image = image.Scale((int) (scale * image.GetWidth()), (int) (scale * image.GetHeight()));
    image.SetOption(wxT("quality"), 60);
    image.SaveFile(previewFilename, wxBITMAP_TYPE_JPEG);
#endif

    return true;
}

#if 0
// Creates a preview bitmap
wxBitmap pxImageDocument::CreateThumbnail(const wxSize& sz)
{
    if (m_imageBlock.Ok())
    {
        wxImage image;
        if (m_imageBlock.Load(image))
        {
            return wxBitmap(MakeThumbnail(image, sz));
        }
    }
    return wxNullBitmap;
}
#endif

// Creates and saves a thumbnail on request e.g. by a folder.
// The document doesn't have to respond to it, but it's helpful
// if it does. It should save the thumbnail as well as return it
// to the caller.
bool pxImageDocument::UpdateThumbnail(pxThumbnailBundle& bundle)
{
    bool mustLoad = !IsLoaded();

    if (mustLoad)
        Load();

    bool success = false;

    if (m_imageBlock.Ok())
    {
        wxImage image;
        if (m_imageBlock.Load(image))
        {
            success = (CreateAndSaveThumbnail(image, bundle) && bundle.GetCount() > 0);
        }
    }

    if (mustLoad)
        Unload();

    return success;
}

// Creates a thumbnail bitmap
wxImage pxImageDocument::MakeThumbnail(const wxImage& image, const wxSize& sz)
{
    int width = image.GetWidth();
    int height = image.GetHeight();
    double scaleX = ((double)sz.x)/(double)width;
    double scaleY = ((double)sz.y)/(double)height;
    double scale = wxMin(scaleX, scaleY);
    if (scale > 1.0)
        scale = 1.0;
    
    wxImage newImage = image.Scale((int) (scale * image.GetWidth()), (int) (scale * image.GetHeight()),
        wxIMAGE_QUALITY_HIGH);
    
    return newImage;
}

/// Create and save a thumbnail image
bool pxImageDocument::CreateAndSaveThumbnail(const wxImage& image, pxThumbnailBundle& bundle)
{
    wxSize sz = pxGetProjectManager().GetThumbnailSize();

    wxImage newImage = MakeThumbnail(image, sz);
    if (newImage.IsOk())
    {
        bundle.AddThumbnail(newImage, GetName());
        return SaveThumbnail(bundle);
    }
    return false;
}

/*
 * Drop target so we can drop files on the shortcut.
 */

class pxImageNoteTarget: public wxFileDropTarget
{
public:
    pxImageNoteTarget(pxImageView* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pxImageView *m_pOwner;
};

/*
 * pxImageView represents an image note
 */

IMPLEMENT_DYNAMIC_CLASS(pxImageView, pxView)

BEGIN_EVENT_TABLE(pxImageView, pxView)
    EVT_MENU(wxID_CUT, pxImageView::OnCut)
    EVT_MENU(wxID_COPY, pxImageView::OnCopy)
    EVT_MENU(wxID_PASTE, pxImageView::OnPaste)
//    EVT_MENU(pxID_DOC_SCALE_TO_FIT, pxImageView::OnScaleToFit)

    EVT_MENU(pxID_IMAGE_SAVE_TO, pxImageView::OnSaveTo)
    EVT_MENU(pxID_IMAGE_FULLSCREEN, pxImageView::OnFullScreen)
    EVT_TEXT(pxID_IMAGE_ZOOM, pxImageView::OnZoom)
    EVT_COMBOBOX(pxID_IMAGE_ZOOM, pxImageView::OnZoom)

    EVT_UPDATE_UI(wxID_CUT, pxImageView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, pxImageView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, pxImageView::OnUpdatePaste)
//    EVT_UPDATE_UI(pxID_DOC_SCALE_TO_FIT, pxImageView::OnUpdateScaleToFit)

    EVT_UPDATE_UI(pxID_IMAGE_SAVE_TO, pxImageView::OnUpdateSaveTo)
    EVT_UPDATE_UI(pxID_IMAGE_EDIT, pxImageView::OnUpdateEditImage)
    EVT_UPDATE_UI(pxID_IMAGE_FULLSCREEN, pxImageView::OnUpdateFullScreen)
    EVT_UPDATE_UI(pxID_IMAGE_ZOOM, pxImageView::OnUpdateZoom)

END_EVENT_TABLE()

pxImageView::pxImageView():
  pxView(_T("Image"))
{
    m_imageWindow = NULL;
}

pxImageView::~pxImageView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxImageView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pxImageViewerWindow* imageViewerWindow = GetImageWindow();
    imageViewerWindow->SetView(this);

    wxASSERT_MSG( (imageViewerWindow != (pxImageViewerWindow*) NULL), _T("Content window not found in Activate"));

    pxImageDocument* doc = (pxImageDocument*) GetDocument();

    if (!doc->IsLoaded())
        doc->Load();

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->UpdateScrollbarSizes();

    TransferDataToView(doc);

    DisplayTags(false /* don't refresh yet */);

    if (doc->GetProject()->IsReadOnly())
    {
        if (m_toolBar)
            m_toolBar->Disable();
    }

    m_window->Show(true);

    // No, this interferes with traversal of project navigator
    //m_window->SetFocus();

    imageViewerWindow->Refresh();

    return true ;
}

// Deactivate the view
bool pxImageView::Deactivate(int flags)
{
    pxImageViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pxImageViewerWindow*) NULL), _T("Content window not found in Deactivate"));

    if (!pxView::Deactivate(flags))
        return false;

    pxImageDocument* doc = (pxImageDocument*) GetDocument();

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->SetView((pxImageView*) NULL);

    if ((flags & pxDEACTIVATE_KEEP_DATA) == 0)
    {
        doc->SetBitmap(wxNullBitmap); // Destroys the old bitmap, to save memory
        doc->GetImageBlock().Clear();
    }

    if (flags & pxDEACTIVATE_HIDE_WINDOWS)
    {
        m_window->Show(false);
    }

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxImageView::TransferDataToDocument(pxDocument* doc)
{
    // Nothing needs to be done for this

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxImageView::TransferDataToView(pxDocument* doc)
{
    pxImageDocument* imageDoc = (pxImageDocument*) doc;

    pxImageViewContainerWindow* viewContainer = (pxImageViewContainerWindow*) GetWindow();
    if (viewContainer)
    {
        wxString text;
        if (imageDoc->GetBitmap().Ok())
            text.Printf(wxT("%dx%d"), imageDoc->GetBitmap().GetWidth(), imageDoc->GetBitmap().GetHeight());
        viewContainer->GetStatusWindow()->SetStatusText(text);
    }
    
    if (m_toolBar)
    {
        wxComboBox* zoom = wxDynamicCast(m_toolBar->FindWindow(pxID_IMAGE_ZOOM), wxComboBox);
        if (zoom)
        {
            wxString str;
            if (imageDoc->GetZoomLevel() == -1)
                str = wxT("Fit window");
            else
                str.Printf(wxT("%ld%%"), imageDoc->GetZoomLevel());
            zoom->SetValue(str);
            if (zoom->FindString(str) != -1)
                zoom->SetStringSelection(str);
        }
    }

    return true;
}

// Create the necessary windows for this view
bool pxImageView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxImageView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxImageView"));

    pxImageViewContainerWindow* viewContainer = new pxImageViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6), wxBORDER_NONE|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_window->Show(false);

    viewContainer->CreateHeader();

    wxSize toolBarSize = wxDefaultSize;
#ifdef __WXMAC__
    toolBarSize = wxSize(100, 22);
#endif
    m_toolBar = new pxCUSTOMISABLETOOLBARCLASS(viewContainer->GetHeaderWindow(), pxID_NOTES_TOOLBAR, wxDefaultPosition, toolBarSize,
         pxTOOLBAR_DEFAULT_STYLE);
    InitToolBar(m_toolBar);

    viewContainer->GetHeaderWindow()->SetToolBar(m_toolBar);

    wxSize sz = ((pxCUSTOMISABLETOOLBARCLASS*) m_toolBar)->ComputeBestSize();
#ifdef __WXMSW__
        sz.y = 24;
#endif
    viewContainer->GetHeaderWindow()->SetToolBarSize(sz);
    viewContainer->SetView(this);

    m_imageWindow = new pxImageViewerWindow(viewContainer, -1, wxDefaultPosition,
        wxSize(100, 100), pxGetControlBorderStyle()|/*wxSUNKEN_BORDER|*/wxCLIP_CHILDREN);
    m_imageWindow->SetHelpText(_("Displays an image."));
    m_imageWindow->SetDropTarget(new pxImageNoteTarget(this));

    // TODO
//    m_toolBar->Show(wxGetApp().GetSettings().m_showDocToolBar);

    viewContainer->SetContainerClientWindow(m_imageWindow);

    return true;
}

// Destroy the windows for this view
bool pxImageView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = NULL;
    m_toolBar = NULL;
    m_imageWindow = NULL;
    return true;
}

// Set the focus to the main content window
bool pxImageView::SetFocus()
{
    GetImageWindow()->SetFocus();
    return true;
}

// Initialize the content-specific toolbar

/// Add a tool
void pxImageView::AddTool(pxCONTAINERTOOLBARCLASS* toolBar, int tool_id,
                 const wxString& label,
                 const wxBitmap& bitmap,
                 const wxBitmap& disabled_bitmap,
                 wxItemKind kind,
                 const wxString& short_help_string)
{
#if pxUSE_AUI_TOOLBAR_FOR_CONTAINER
    toolBar->AddTool(tool_id, label, bitmap, disabled_bitmap, kind, short_help_string, wxEmptyString, NULL);
#else
    toolBar->AddTool(tool_id, label, bitmap, disabled_bitmap, kind, short_help_string);
#endif
}

void pxImageView::InitToolBar(pxCONTAINERTOOLBARCLASS* toolBar)
{
    wxBitmap bitmaps[10];

    bitmaps[0] = wxBitmap( copy_xpm );
    bitmaps[1] = wxBitmap( paste_xpm );
    bitmaps[2] = wxBitmap( save_xpm );
    bitmaps[3] = wxBitmap( editimage_xpm );
    bitmaps[4] = wxBitmap( open_xpm );
    bitmaps[5] = wxBitmap( switch_xpm );
    bitmaps[6] = wxBitmap( tagmenubutton_xpm );

    if (pxGetProjectManager().SupportsTags(NULL))
    {
        AddTool(toolBar, pxID_TAG_MENU, wxEmptyString, bitmaps[6], wxNullBitmap, wxITEM_NORMAL, _("Show the tag menu"));
        toolBar->AddSeparator();
    }
    AddTool(toolBar, pxID_IMPORT, wxEmptyString, bitmaps[4], wxNullBitmap, wxITEM_NORMAL, _("Import an image into this document"));
    AddTool(toolBar, pxID_IMAGE_SAVE_TO, wxEmptyString, bitmaps[2], wxNullBitmap, wxITEM_NORMAL, _("Save the image to a new location"));
    toolBar->AddSeparator();
    AddTool(toolBar, wxID_COPY, wxEmptyString, bitmaps[0], wxNullBitmap, wxITEM_NORMAL, _("Copy the image to the clipboard"));
    AddTool(toolBar, wxID_PASTE, wxEmptyString, bitmaps[1], wxNullBitmap, wxITEM_NORMAL, _("Paste an image from the clipboard"));
    toolBar->AddSeparator();
    AddTool(toolBar, pxID_DOCUMENT_PROPERTIES, wxEmptyString, bitmaps[5], wxNullBitmap, wxITEM_NORMAL, _("Show the image properties"));
    toolBar->AddSeparator();

    wxString zoomStrings[] = {
        _("Fit window"),
        wxT("10%"),
        wxT("20%"),
        wxT("30%"),
        wxT("40%"),
        wxT("50%"),
        wxT("60%"),
        wxT("70%"),
        wxT("80%"),
        wxT("90%"),
        wxT("100%"),
        wxT("150%"),
        wxT("200%"),
        wxT("300%")};

    int nCount = 14;

    wxComboBox* zoom = new wxComboBox(toolBar, pxID_IMAGE_ZOOM, wxEmptyString, wxDefaultPosition,
        wxSize(80, -1), nCount, zoomStrings, wxCB_DROPDOWN);
    zoom->SetSelection(0);

    toolBar->AddControl(zoom);

    toolBar->Realize();
}

void pxImageView::OnScaleToFit(wxCommandEvent& event)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    doc->SetScaleToFit(!doc->GetScaleToFit());

    pxImageViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(true);
    }
}

void pxImageView::OnSaveTo(wxCommandEvent& event)
{
    Export(GetWindow());
}

/// Export an image. This should probably be made virtual and
/// put in base class.
bool pxImageView::Export(wxWindow* parent)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();

    wxString wildcard;

    wildcard = wxT("PNG Files (*.png)|*.png|GIF Files (*.gif)|*.gif|JPEG Files (*.jpg)|*.jp*|TIFF Files (*.tif)|*.tif|BMP Files (*.bmp)|*.bmp|XPM Files (*.xpm)|*.xpm|All Files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Export image file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString str(dialog.GetPath());

        int type = doc->DetermineImageType(str);
        if (type == -1)
        {
            wxMessageBox(_("Sorry, cannot save this type of image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
            return false;
        }

        if (type == doc->GetImageBlock().GetImageType())
            doc->GetImageBlock().Write(str);
        else
        {
            // Convert the file
            wxBusyCursor busy;
            wxImage image;
            if (!doc->GetImageBlock().Load(image) || !image.SaveFile(str, (wxBitmapType) type))
            {
                wxMessageBox(_("Sorry, could not save this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                return false;
            }
        }
    }
    return true;
}

void pxImageView::OnFullScreen(wxCommandEvent& event)
{
}

void pxImageView::OnZoom(wxCommandEvent& event)
{
    if (!m_toolBar)
        return;
    if (!GetImageWindow())
        return;

    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    wxComboBox* zoom = wxDynamicCast(m_toolBar->FindWindow(pxID_IMAGE_ZOOM), wxComboBox);
    if (zoom)
    {
        long oldZoom = doc->GetZoomLevel();

        wxString value = zoom->GetValue();
        if (value == _("Fit window"))
        {
            doc->SetZoomLevel(-1);
        }
        else
        {
            value.Replace(wxT("%"), wxT(""));
            long zoomLevel = wxAtol(value);
            if (zoomLevel > 0)
            {
                doc->SetZoomLevel(zoomLevel);
            }            
        }
        if (oldZoom != doc->GetZoomLevel())
        {
            GetImageWindow()->UpdateScrollbarSizes();
            GetImageWindow()->Refresh();
        }
    }
}

void pxImageView::OnUpdateSaveTo(wxUpdateUIEvent& event)
{
}

void pxImageView::OnUpdateEditImage(wxUpdateUIEvent& event)
{
}

void pxImageView::OnUpdateFullScreen(wxUpdateUIEvent& event)
{
}

void pxImageView::OnUpdateZoom(wxUpdateUIEvent& event)
{
}

void pxImageView::Copy()
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    doc->ClipboardCopy();
}

void pxImageView::Paste()
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    doc->ClipboardPaste();
}


void pxImageView::OnCut(wxCommandEvent& event)
{
    // No meaning for cut in this context
}

void pxImageView::OnCopy(wxCommandEvent& event)
{
    Copy();
}

void pxImageView::OnPaste(wxCommandEvent& event)
{
    Paste();
}

void pxImageView::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable( false ); // Bitmap window
}

void pxImageView::OnUpdateCopy(wxUpdateUIEvent& event)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    event.Enable( doc->GetBitmap().Ok() );
}

void pxImageView::OnUpdatePaste(wxUpdateUIEvent& event)
{
#ifdef __WXGTK__
    // wxGTK doesn't like frequent clipboard access
    event.Enable(true);
#else
    bool enable = false;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            enable = true ;
        }
        wxTheClipboard->Close();
    }

    event.Enable( enable );
#endif
}

void pxImageView::OnUpdateScaleToFit(wxUpdateUIEvent& event)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    event.Enable( true );
    event.Check( doc->GetScaleToFit() );
}

// Import, prompting for a file to import.
bool pxImageView::Import(wxWindow* parent)
{
    wxString wildcard;

    wildcard = wxT("PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|JPEG files (*.jpg)|*.jp*|TIFF files (*.tif)|*.tif|BMP files (*.bmp)|*.bmp|XPM files (*.xpm)|*.xpm");
    // ICO files tend to crash wxWidgets on Unix
#if 1 // def __WXMSW__
    wildcard += wxT("|ICO Files (*.ico)|*.ico");
#endif
    wildcard += wxT("|All Files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import image file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        return ImportImage(parent, dialog.GetPath());
    }

    return false;
}

/// Import the specified file
bool pxImageView::ImportImage(wxWindow* parent, const wxString& filename)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    wxBitmapType bitmapType = wxImageBlock::CheckTypeIsCorrect(filename);                            
    if (bitmapType == wxBITMAP_TYPE_INVALID)
    {
        wxMessageBox(_("Sorry, cannot open this type of image file."), _("Image Import"), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }
    
    wxImage image;
    if (doc->GetImageBlock().MakeImageBlock(filename, bitmapType, image, false))
    {
        if (!image.IsOk())
            doc->GetImageBlock().Load(image);
        doc->SetBitmap(wxBitmap(image));
        pxThumbnailBundle bundle;
        doc->CreateAndSaveThumbnail(image, bundle);
    }

    doc->SetModified(true);
    doc->GetProject()->SetContentModified(true);

    if (doc->GetName().IsEmpty() || doc->GetName() == wxT("Untitled"))
    {
        wxString name(wxFileNameFromPath(filename));
        FileUtilities::StripExtension(name);
        doc->SetName(name);
        RefreshTitle();
        RefreshHeader();
        doc->GetProject()->SetIndexModified(true);
    }

    if (doc->GetParent())
        doc->GetParent()->UpdateChildThumbnail(doc);
    
    TransferDataToView(doc);
    pxImageViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(true);
    }

    return true;        
}

// Show the image properties.
bool pxImageView::ShowProperties(wxWindow* parent)
{
    pxImageDocument* doc = (pxImageDocument*) GetDocument();
    if (!doc->GetBitmap().Ok())
    {
        wxMessageBox(_("The properties can only be shown when a valid image has been imported or pasted."), _("Image Properties"), wxICON_EXCLAMATION|wxOK, parent);
        return false;
    }

    pxImageData imageData;

    imageData.m_type = doc->GetImageBlock().GetImageType();
    if (doc->GetBitmap().Ok())
    {
        imageData.m_width = doc->GetBitmap().GetWidth();
        imageData.m_height = doc->GetBitmap().GetHeight();
        imageData.m_title = doc->GetName();
        imageData.m_depth = 24;
        if (imageData.m_type == wxBITMAP_TYPE_GIF)
            imageData.m_depth = 8;
    }

    pxImagePropertiesDialog dialog(imageData, parent,
        -1, _("Image properties"), wxDefaultPosition,
        wxDefaultSize);

    if (dialog.ShowModal() == wxID_OK && !doc->GetProject()->IsReadOnly())
    {
        // See what's changed
        pxImageData newImageData = dialog.GetImageData();

        if (newImageData.m_width != imageData.m_width || newImageData.m_height != imageData.m_height)
        {
            // Resize the image
            wxImage image(doc->GetBitmap().ConvertToImage());
            image.Rescale(newImageData.m_width, newImageData.m_height, wxIMAGE_QUALITY_HIGH);

            // Also converts to new type if necessary
            doc->GetBitmap() = wxBitmap(image);
            doc->GetImageBlock().MakeImageBlock(image, imageData.m_type);

            pxThumbnailBundle bundle;
            doc->CreateAndSaveThumbnail(image, bundle);

            pxImageViewerWindow* imageViewerWindow = GetImageWindow();
            if (imageViewerWindow)
            {
                imageViewerWindow->UpdateScrollbarSizes();
                imageViewerWindow->Refresh(true);
            }
            doc->SetModified(true);
        }
        else if (newImageData.m_type != imageData.m_type)
        {
            wxImage image(doc->GetBitmap().ConvertToImage());
            doc->GetImageBlock().MakeImageBlock(image, imageData.m_type);
            doc->SetModified(true);
            doc->GetProject()->SetContentModified(true);
        }

        if (newImageData.m_title != imageData.m_title)
        {
            doc->SetName(newImageData.m_title);
            doc->GetProject()->SetAllModified(true);
            this->RefreshHeader();
            this->RefreshTitle();
        }

        if (doc->IsModified() && doc->GetParent())
            doc->GetParent()->UpdateChildThumbnail(doc);

        TransferDataToView(doc);

        return true;
    }
    else
        return false;
}

/*
 * pxImageViewerWindow
 */

IMPLEMENT_CLASS(pxImageViewerWindow, wxScrolledWindow)

BEGIN_EVENT_TABLE(pxImageViewerWindow, wxScrolledWindow)
    EVT_CHAR            (pxImageViewerWindow::OnChar)
    EVT_PAINT           (pxImageViewerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pxImageViewerWindow::OnEraseBackground)
    //EVT_SIZE            (pxImageViewerWindow::OnSize)
    EVT_LEFT_DOWN       (pxImageViewerWindow::OnLeftClick)
END_EVENT_TABLE()

pxImageViewerWindow::pxImageViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxScrolledWindow(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL|wxFULL_REPAINT_ON_RESIZE)
{
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    m_view = NULL;
}

void pxImageViewerWindow::OnChar(wxKeyEvent& event)
{
    wxASSERT_MSG( (m_view != NULL), wxT("View cannot be NULL in OnChar" ));

    if (event.GetKeyCode() == wxT('c') && event.ControlDown())
    {
        m_view->Copy();
    }
    else if (event.GetKeyCode() == wxT('v') && event.ControlDown())
    {
        m_view->Paste();
    }
    else if (event.GetKeyCode() == WXK_INSERT && event.ShiftDown())
    {
        m_view->Paste();
    }
}

void pxImageViewerWindow::OnLeftClick(wxMouseEvent& event)
{
    SetFocus();
}

#if 0
void pxImageViewerWindow::OnSize(wxSizeEvent& event)
{
    wxScrolledWindow::OnSize(event);
}
#endif

void pxImageViewerWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this);

    wxRect rect;
    GetPictureRect(rect);
    EraseBackground(rect, dc);

    PrepareDC(dc);

    if (!m_view)
        return;

    pxImageDocument* doc = (pxImageDocument*) m_view->GetDocument();
    if (doc && doc->GetBitmap().Ok())
    {
        int borderSize = 1;
        // The picture rect actually includes the border size,
        // so subtract it for the actual image size.
        wxRect bitmapRect = rect;
        bitmapRect.width = wxMax(0, bitmapRect.width - 2*borderSize);
        bitmapRect.height = wxMax(0, bitmapRect.height - 2*borderSize);
        bitmapRect.x += borderSize;
        bitmapRect.y += borderSize;

        if ((!m_cachedBitmap.Ok() ||
            (bitmapRect.GetWidth() != m_cachedBitmap.GetWidth()) ||
            (bitmapRect.GetHeight() != m_cachedBitmap.GetHeight()))
            && bitmapRect.GetWidth() > 0 && bitmapRect.GetHeight() > 0)
        {
            // Don't do the scaling unnecesarily
            if (bitmapRect.GetWidth() == doc->GetBitmap().GetWidth() &&
                bitmapRect.GetHeight() == doc->GetBitmap().GetHeight())
            {
                m_cachedBitmap = doc->GetBitmap();
            }
            else
            {
                m_cachedBitmap = wxBitmap(doc->GetBitmap().ConvertToImage().Scale(bitmapRect.GetWidth(), bitmapRect.GetHeight()));
            }
        }
        
        if (m_cachedBitmap.Ok())
        {
            wxRect borderRect = rect; // (x, y, rect.GetWidth(), rect.GetHeight());
#if 1
            pxDrawBorder(dc, borderRect);
#else
            wxEffects effects;
            effects.DrawSunkenEdge(dc, borderRect);            
#endif            
            dc.DrawBitmap(m_cachedBitmap, bitmapRect.x, bitmapRect.y, true);
        }
    }
}

void pxImageViewerWindow::ClearImageCache()
{
    m_cachedBitmap = wxNullBitmap;
}

bool pxImageViewerWindow::GetPictureRect(wxRect& rect) const
{
    if (!m_view)
        return false;

    pxImageDocument* doc = (pxImageDocument*) m_view->GetDocument();

    if (doc && doc->GetBitmap().Ok())
    {
        wxSize sz = GetClientSize();

        int w = doc->GetBitmap().GetWidth();
        int h = doc->GetBitmap().GetHeight();
        int scaledWindowW;
        int scaledWindowH;
        int x, y;
        int borderSize = 1;
            
        if (doc->GetZoomLevel() == -1)
        {
            double scale = 0;
            double scaleX = 1.0;
            double scaleY = 1.0;
            if (w > sz.x)
                scaleX = ((double) sz.x - 2*borderSize)/(double) w;
            if (h > sz.y)
                scaleY = ((double) sz.y - 2*borderSize)/(double) h;
            scale = wxMin(scaleX, scaleY);

            scaledWindowW = int((doc->GetBitmap().GetWidth()) * scale);
            scaledWindowH = int((doc->GetBitmap().GetHeight()) * scale);
        }
        else
        {
            long zoomLevel = doc->GetZoomLevel();
            if (zoomLevel <= 0)
                zoomLevel = 100;
            if (zoomLevel > 500)
                zoomLevel = 100;

            double scale = ((double) zoomLevel) / 100.0 ;

            scaledWindowW = int((doc->GetBitmap().GetWidth() * scale));
            scaledWindowH = int((doc->GetBitmap().GetHeight() * scale));
        }
        scaledWindowW += 2*borderSize;
        scaledWindowH += 2*borderSize;

        x = wxMax(0, (sz.x - scaledWindowW)/2);
        y = wxMax(0, (sz.y - scaledWindowH)/2);

#if 0
        // Allow for scrolling
        int sx, sy;
        GetViewStart(& sx, & sy);
        
        // Assume scroll unit size == no. pixels
        rect.x += sx ;
        rect.y += sy ;
#endif
        rect.x = x;
        rect.y = y;
        rect.width = scaledWindowW;
        rect.height = scaledWindowH;
        
        return true;
    }
    return false;
}

void pxImageViewerWindow::UpdateScrollbarSizes()
{
    if (!m_view)
        return ;

    pxImageDocument* doc = (pxImageDocument*) m_view->GetDocument();

    if (doc && doc->GetBitmap().Ok())
    {
        wxRect pictureRect; 
        if (doc->GetZoomLevel() == -1 || !GetPictureRect(pictureRect))
        {
            SetScrollbars(0, 0, 0, 0);
            return;
        }
        wxSize sz = GetClientSize();

        // int borderSize = 2;

        int horzScrollLength, vertScrollLength;
        int ppuX = 1, ppuY = 1;

        if (pictureRect.GetWidth() > sz.x)
        {
            horzScrollLength = (pictureRect.GetWidth() / ppuX) ;
            if (horzScrollLength * ppuX < pictureRect.GetWidth())
                horzScrollLength ++;
        }
        else
            horzScrollLength = pictureRect.GetWidth();

        if (pictureRect.GetHeight() > sz.y)
        {
            vertScrollLength = (pictureRect.GetHeight() / ppuY);
            if (vertScrollLength * ppuY < pictureRect.GetHeight())
                vertScrollLength ++;
        }
        else
            vertScrollLength = pictureRect.GetHeight();

        SetScrollbars(ppuX, ppuY, horzScrollLength, vertScrollLength);
    }
    else
        SetScrollbars(0, 0, 0, 0);

}

void pxImageViewerWindow::OnEraseBackground(wxEraseEvent& event)
{
    // Do nothing
#if 0
    wxRect rect;
    if (GetPictureRect(rect))
    {
        if (event.GetDC())
        {
            EraseBackground(rect, * event.GetDC());
        }
        else
        {
            wxClientDC dc(this);
            EraseBackground(rect, dc);
        }
    }
    else
        event.Skip();
#endif
}

void pxImageViewerWindow::EraseBackground(const wxRect& exceptRect, wxDC& dc)
{
    wxSize sz = GetClientSize();
    // dc.SetClippingRegion(exceptRect);

    wxColour colour(128,128,128);
    // wxColour colour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxBrush brush(colour, wxBRUSHSTYLE_SOLID);
    wxPen pen(colour, 1, wxPENSTYLE_SOLID);
    dc.SetBrush(brush);
    dc.SetPen(pen);

    dc.DrawRectangle(wxPoint(0, 0), sz);
}

/*
 * pxImageTemplate class
 *
 */

IMPLEMENT_CLASS(pxImageTemplate, pxDocumentTemplate)

pxImageTemplate::pxImageTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
    // The default (can be user-edited)
    SetUniqueTab(false);
}

bool pxImageTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    bool canPaste = false;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
    return canPaste;
}

pxDocument* pxImageTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    pxDocument* doc = (pxDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            wxTheClipboard->Close();

            doc = CreateDocument();
            doc->SetName(_("Untitled"));
            pxImageDocument* imageDoc = (pxImageDocument*) doc;

            imageDoc->ClipboardPaste();
        }
        else
            wxTheClipboard->Close();
    }
    return doc;
}

// See if ext applies to this kind of document, and if so, create
// a new document of the appropriate type.
pxDocument* pxImageTemplate::CreateDocumentForExtension(const wxString& ext)
{
    if ((ext.CmpNoCase(wxT("BMP")) == 0) ||
        (ext.CmpNoCase(wxT("JPG")) == 0) ||
        (ext.CmpNoCase(wxT("PNG")) == 0) ||
        (ext.CmpNoCase(wxT("GIF")) == 0) ||
        (ext.CmpNoCase(wxT("ICO")) == 0) ||
        (ext.CmpNoCase(wxT("TIF"))))
    {
        return new pxImageDocument;
    }
    else
        return (pxDocument*) NULL;
}

/*
 * Image view container window.
 */

IMPLEMENT_CLASS(pxImageViewContainerWindow, pxViewContainerWindow)

BEGIN_EVENT_TABLE(pxImageViewContainerWindow, pxViewContainerWindow)
    EVT_SIZE(pxImageViewContainerWindow::OnSize)
END_EVENT_TABLE()

pxImageViewContainerWindow::pxImageViewContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  pxViewContainerWindow(parent, id, pos, size, style)
{
    m_statusWindow = new wxStatusBarGeneric(this, -1);
    m_statusWindow->SetFieldsCount(1);
}

pxImageViewContainerWindow::~pxImageViewContainerWindow()
{
    delete m_statusWindow;
}

void pxImageViewContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    wxRect clientRect(0, 0, sz.x, sz.y);

    if (m_headerWindow && m_headerWindow->IsShown())
    {
        // Calculate a suitable height for the header control, based on the
        // system font.
        wxClientDC dc(this);

        wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        dc.SetFont(font);

        wxString text(m_headerWindow->GetText());

        wxCoord w, h;
        dc.GetTextExtent(text, & w, & h);

        int headerHeight = h * 2;
        int headerWidth = sz.x;

        m_headerWindow->SetSize(clientRect.x, clientRect.y, headerWidth, headerHeight);
        clientRect.height -= headerHeight;
        clientRect.y += headerHeight;
    }

#if 0
    if (GetView() && GetView()->GetToolbar() && GetView()->GetToolbar()->IsShown())
    {
        wxSize tbSz = GetView()->GetToolbar()->GetSize();
        GetView()->GetToolbar()->SetSize(clientRect.x, clientRect.y, sz.x, tbSz.y);

        clientRect.height -= tbSz.y;
        clientRect.y += tbSz.y;
    }
#endif

    // Calculate status window size
    if (m_statusWindow)
    {
        wxSize statusSize = m_statusWindow->GetSize();
        clientRect.height -= statusSize.y;
    }

    if (m_containerClientWindow && m_containerClientWindow->IsShown())
    {
        // Take remaining space
        m_containerClientWindow->SetSize(clientRect.x, clientRect.y, clientRect.width, clientRect.height);
        clientRect.y += clientRect.height;
    }

    // Move status window to bottom of parent window
    if (m_statusWindow)
    {
        wxSize statusSize = m_statusWindow->GetSize();
        m_statusWindow->SetSize(0, clientRect.y, sz.x, statusSize.y);
    }
}

/*
 * pxImageData
 *
 */
 
// Default constructor.
pxImageData::pxImageData()
{
    m_title = wxEmptyString;
    m_type = 0;
    m_depth = 0;
    m_width = 0;
    m_height = 0;
    m_keepAspectRatio = true;
}

/// Equality operator.
bool pxImageData::operator== (const pxImageData& data)
{
    return (m_title == data.m_title &&
        m_type == data.m_type &&
        m_depth == data.m_depth &&
        m_width == data.m_width &&
        m_height == data.m_height &&
        m_keepAspectRatio == data.m_keepAspectRatio);
}

/// Copy operation.
void pxImageData::Copy(const pxImageData& data)
{
    m_title = data.m_title;
    m_type = data.m_type;
    m_depth = data.m_depth;
    m_width = data.m_width;
    m_height = data.m_height;
    m_keepAspectRatio = data.m_keepAspectRatio;
}

/*
 * pxImagePropertiesDialog
 *
 */

IMPLEMENT_CLASS(pxImagePropertiesDialog, wxDialog)

BEGIN_EVENT_TABLE(pxImagePropertiesDialog, wxDialog)
    EVT_TEXT(pxID_IMAGE_PROPERTIES_WIDTH, pxImagePropertiesDialog::OnChangeWidth)
    EVT_TEXT(pxID_IMAGE_PROPERTIES_HEIGHT, pxImagePropertiesDialog::OnChangeHeight)
    EVT_BUTTON(wxID_HELP, pxImagePropertiesDialog::OnHelp)
    EVT_CHOICE(pxID_IMAGE_PROPERTIES_TYPE, pxImagePropertiesDialog::OnSelType)
    EVT_BUTTON(pxID_IMAGE_PROPERTIES_CHOOSE_FILENAME, pxImagePropertiesDialog::OnChooseImage)
    EVT_BUTTON(wxID_OK, pxImagePropertiesDialog::OnOK)
END_EVENT_TABLE()
 
/// Constructor.
pxImagePropertiesDialog::pxImagePropertiesDialog(const pxImageData& imageData, wxWindow *parent,
                                                 wxWindowID id, const wxString& title,
                                                 const wxPoint& pos, const wxSize& size, long style)
{
    m_imageData = imageData;
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);

    wxDialog::Create(parent, id, title, pos, size, style);

    if (wxImage::FindHandler(wxBITMAP_TYPE_JPEG))
        AddImageType(wxT("JPG"), wxBITMAP_TYPE_JPEG);

    if (wxImage::FindHandler(wxBITMAP_TYPE_PNG))
        AddImageType(wxT("PNG"), wxBITMAP_TYPE_PNG);

    if (wxImage::FindHandler(wxBITMAP_TYPE_BMP))
        AddImageType(wxT("BMP"), wxBITMAP_TYPE_BMP);

    if (wxImage::FindHandler(wxBITMAP_TYPE_XPM))
        AddImageType(wxT("XPM"), wxBITMAP_TYPE_XPM);

    if (wxImage::FindHandler(wxBITMAP_TYPE_PNM))
        AddImageType(wxT("PNM"), wxBITMAP_TYPE_PNM);

    if (wxImage::FindHandler(wxBITMAP_TYPE_TIF))
        AddImageType(wxT("TIFF"), wxBITMAP_TYPE_TIF);

    if (wxImage::FindHandler(wxBITMAP_TYPE_GIF))
        AddImageType(wxT("GIF"), wxBITMAP_TYPE_GIF);

    if (wxImage::FindHandler(wxBITMAP_TYPE_PCX))
        AddImageType(wxT("PCX"), wxBITMAP_TYPE_PCX);

    if (wxImage::FindHandler(wxBITMAP_TYPE_XBM))
        AddImageType(wxT("XBM"), wxBITMAP_TYPE_XBM);

#ifdef __WXMSW__
    AddImageType(wxT("ICO"), wxBITMAP_TYPE_ICO);
    AddImageType(wxT("CUR"), wxBITMAP_TYPE_CUR);
#endif

    CreateControls();
    Centre(wxBOTH);
}


/// Destructor.
pxImagePropertiesDialog::~pxImagePropertiesDialog()
{
}

/// Creates the controls.
void pxImagePropertiesDialog::CreateControls()
{
    wxWindow* parent = this;

    wxString documentName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);
    wxString label(wxString::Format(_("Image %s properties"), (const wxChar*) documentName));

/// BEGIN GENERATED CODE
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, label, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALL, 5 );

    item1->Add( 5, 5, 0, wxALIGN_CENTRE, 5 );

    wxStaticText *item3 = new wxStaticText( parent, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item3, 0, wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item4 = new wxTextCtrl( parent, pxID_IMAGE_PROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxSize(310,-1), wxTE_READONLY );
    item1->Add( item4, 0, wxGROW|wxALL, 5 );

/*
    wxStaticLine *item9 = new wxStaticLine( parent, wxID_STATIC, wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL );
    item1->Add( item9, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
*/
    wxBoxSizer *item10 = new wxBoxSizer( wxHORIZONTAL );

    wxBoxSizer *item11 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item12 = new wxStaticText( parent, wxID_STATIC, _("&Image type:"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item12, 0, wxLEFT|wxRIGHT|wxTOP, 5 );

    wxString *strs13 = (wxString*) NULL;
    wxChoice *item13 = new wxChoice( parent, pxID_IMAGE_PROPERTIES_TYPE, wxDefaultPosition, wxSize(70,-1), 0, strs13, 0 );
    item11->Add( item13, 0, wxALL, 5 );

    item10->Add( item11, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item14 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item15 = new wxStaticText( parent, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    item14->Add( item15, 0, wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item16 = new wxTextCtrl( parent, pxID_IMAGE_PROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item14->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item14, 0, wxGROW, 5 );

    wxStaticText *item17 = new wxStaticText( parent, wxID_STATIC, _("X"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->Add( item17, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item18 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item19 = new wxStaticText( parent, wxID_STATIC, _("Heigh&t:"), wxDefaultPosition, wxDefaultSize, 0 );
    item18->Add( item19, 0, wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item20 = new wxTextCtrl( parent, pxID_IMAGE_PROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item18->Add( item20, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item18, 0, wxALIGN_CENTRE, 5 );

    wxCheckBox *item21 = new wxCheckBox( parent, pxID_IMAGE_PROPERTIES_ASPECT_RATIO, _("&Keep aspect ratio"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->Add( item21, 0, wxALIGN_CENTRE|wxALL, 5 );

    item1->Add( item10, 0, wxGROW, 5 );
/*
    wxStaticLine *item22 = new wxStaticLine( parent, wxID_STATIC, wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL );
    item1->Add( item22, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
*/
    wxBoxSizer *item23 = new wxBoxSizer( wxHORIZONTAL );

#ifdef __WXMAC__
    wxButton *item26 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item23->Add( item26, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    item23->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton *item25 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item23->Add( item25, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item24 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item24->SetDefault();
    item23->Add( item24, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );
#else
    item23->Add( 5, 5, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item24 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item24->SetDefault();
    item23->Add( item24, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item25 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item23->Add( item25, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item26 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item23->Add( item26, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );
#endif

    item1->Add( item23, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5 );

    item0->Add( item1, 1, wxGROW|wxALL, 5 );
/// END GENERATED CODE

    parent->SetAutoLayout( true );
    parent->SetSizer( item0 );
    item0->Fit( parent );
    item0->SetSizeHints( parent );

    // Set validators
    FindWindow(pxID_IMAGE_PROPERTIES_TITLE)->SetValidator(wxGenericValidator(& m_imageData.m_title));
    FindWindow(pxID_IMAGE_PROPERTIES_WIDTH)->SetValidator(wxGenericValidator(& m_imageData.m_width));
    FindWindow(pxID_IMAGE_PROPERTIES_HEIGHT)->SetValidator(wxGenericValidator(& m_imageData.m_height));
    FindWindow(pxID_IMAGE_PROPERTIES_ASPECT_RATIO)->SetValidator(wxGenericValidator(& m_imageData.m_keepAspectRatio));
    
    // Initialise controls
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_TYPE), wxChoice);
    size_t i;
    for (i = 0; i < m_imageTypesStr.GetCount(); i++)
        typeCtrl->Append(m_imageTypesStr[i]);

    // Set help text
    FindWindow(pxID_IMAGE_PROPERTIES_TITLE)->SetHelpText(_("Edit the image title here."));
    FindWindow(pxID_IMAGE_PROPERTIES_WIDTH)->SetHelpText(_("Edit the image width here."));
    FindWindow(pxID_IMAGE_PROPERTIES_HEIGHT)->SetHelpText(_("Edit the image height here."));
    FindWindow(pxID_IMAGE_PROPERTIES_ASPECT_RATIO)->SetHelpText(_("Check to keep the original aspect ratio."));
    FindWindow(pxID_IMAGE_PROPERTIES_TYPE)->SetHelpText(_("Use this to change the image type. Use with caution!"));
}
    
/// Transfer data to the window.
bool pxImagePropertiesDialog::TransferDataToWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = GetImageName(m_imageData.m_type);
    if (!typeStr.IsEmpty() && typeCtrl->FindString(typeStr) > -1)
        typeCtrl->SetStringSelection(typeStr);

    return wxDialog::TransferDataToWindow();
}

/// Transfer data from the window.
bool pxImagePropertiesDialog::TransferDataFromWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = typeCtrl->GetStringSelection();
    m_imageData.m_type = GetImageType(typeStr);

    return wxDialog::TransferDataFromWindow();
}

static bool g_inFunction = false;

/// Handles width text change.
void pxImagePropertiesDialog::OnChangeWidth(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = true;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

    bool keepAspectRatio = aspectCtrl->GetValue();

    int width = wxAtoi(widthCtrl->GetValue());
    int height = wxAtoi(heightCtrl->GetValue());

    if (keepAspectRatio)
    {
        double factor = 1.0;
        if (m_imageData.m_width != 0)
        {
            factor = (double) m_imageData.m_height/(double) m_imageData.m_width;
        }
        height = (int) (factor * (double) width);
        wxString heightStr;
        heightStr.Printf(wxT("%d"), height);
        heightCtrl->SetValue(heightStr);
    }

    g_inFunction = false;
}

/// Handles height text change.
void pxImagePropertiesDialog::OnChangeHeight(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = true;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

    bool keepAspectRatio = aspectCtrl->GetValue();

    int width = wxAtoi(widthCtrl->GetValue());
    int height = wxAtoi(heightCtrl->GetValue());

    if (keepAspectRatio)
    {
        double factor = 1.0;
        if (m_imageData.m_height != 0)
        {
            factor = (double)m_imageData.m_width/(double)m_imageData.m_height;
        }
        width = (int) (factor * (double) height);
        wxString widthStr;
        widthStr.Printf(wxT("%d"), width);
        widthCtrl->SetValue(widthStr);
    }

    g_inFunction = false;
}

/// Handles OK command.
void pxImagePropertiesDialog::OnOK(wxCommandEvent& event)
{
    event.Skip();
}

/// Handles file type command.
void pxImagePropertiesDialog::OnSelType(wxCommandEvent& event)
{
#if 0
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(pxID_IMAGE_PROPERTIES_FILENAME);

    wxString value = textCtrl->GetValue();
    wxString ext = m_imageTypesStr[event.GetSelection()];
    ext.MakeLower();

    if (!value.IsEmpty())
    {
        pxStripExtension(value);
        value += wxT(".");
        value += ext;

        textCtrl->SetValue(value);
    }
#endif
}

/// Handles Choose command.
void pxImagePropertiesDialog::OnChooseImage(wxCommandEvent& event)
{
#if 0
    // This not active yet. The problem is that we don't know
    // the document or project in order to put back a relative
    // filename.
#endif
}

/// String/image type conversion.
wxString pxImagePropertiesDialog::GetImageName(int imageType)
{
    int index = m_imageTypesInt.Index(imageType);
    if (index != wxNOT_FOUND)
        return m_imageTypesStr[index];
    else
        return wxEmptyString;
}

/// String/image type conversion.
int pxImagePropertiesDialog::GetImageType(const wxString& name)
{
    int index = m_imageTypesStr.Index(name);
    if (index != wxNOT_FOUND)
        return m_imageTypesInt[index];
    else
        return -1;
}

/// String/image type conversion.
void pxImagePropertiesDialog::AddImageType(const wxString& name, int imageType)
{
    m_imageTypesStr.Add(name);
    m_imageTypesInt.Add(imageType);
}

/// Handles Help command.
void pxImagePropertiesDialog::OnHelp(wxCommandEvent& event)
{
    wxString documentName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);

    pxGetProjectManager().OnHelp(wxString::Format(_("Image %s properties dialog"), (const wxChar*) documentName), this);
}

/// Drop a file on the image window
bool pxImageNoteTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    size_t nFiles = filenames.GetCount();
    if (nFiles > 0)
    {
        wxString filename = filenames[0];
        // Don't deal with shortcuts at present
#if 0 // def __WXMSW__
        wxString path, file, ext;
        wxSplitPath(filename, & path, & file, & ext);
        if (ext.Lower() == wxT("lnk"))
        {
            wxString linkedFilename = stGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif
        m_pOwner->GetFrame()->Raise();
        m_pOwner->ImportImage(m_pOwner->GetFrame(), filename);
    }
    return true;
}

void pxDrawBorder(wxDC& dc, const wxRect& rect)
{
    //dc.SetPen(*wxWHITE_PEN);
    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(rect);
}
