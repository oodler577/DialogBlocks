/////////////////////////////////////////////////////////////////////////////
// Name:        pximagefile.h
// Purpose:     Image document and view - working with files
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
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
#include <wx/effects.h>
#include <wx/filename.h>
#include <wx/dnd.h>
#include <wx/dcbuffer.h>
#include "wx/filesys.h"

#include "imageutils/imageblock.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxframe.h"

#include "pixie/pximagefile.h"
#include "pixie/pxutils.h"
#include "pixie/pxxpmwriter.h"

#include "pixie/bitmaps/open.xpm"
#include "pixie/bitmaps/copy.xpm"
#include "pixie/bitmaps/paste.xpm"
#include "pixie/bitmaps/save.xpm"
#include "pixie/bitmaps/editimage.xpm"
#include "pixie/bitmaps/switch.xpm"

static void pxDrawBorder(wxDC& dc, const wxRect& rect);

/*
 * pxImageFileDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxImageFileDocument, pxDocument)

int pxImageFileDocument::sm_defaultImageType = wxBITMAP_TYPE_PNG;

pxImageFileDocument::pxImageFileDocument(const wxString& name):
	pxDocument(name)
{
    m_scaleToFit = false;
    m_zoomLevel = 100;
    SetIconName(wxT("image"));
    SetTypeName(wxT("image-file-document"));
    SetDefaultExtension(wxT("png"));
}

pxImageFileDocument::~pxImageFileDocument()
{
}

/// Clone the document.
pxDocument* pxImageFileDocument::Clone(pxProject* project)
{
    pxImageFileDocument* doc = new pxImageFileDocument(GetName());
    doc->CopyObject(*this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    // If we're dragging we don't wish to change the filename.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
        doc->m_originalFilename = wxEmptyString;
    }
    return doc;
}

/// Helper for Clone
void pxImageFileDocument::CopyObject(const pxImageFileDocument& doc)
{
    pxDocument::CopyObject(doc);
    m_scaleToFit = doc.m_scaleToFit;
    m_bitmap = doc.m_bitmap;
    m_icon = doc.m_icon;
}

// Init the document
bool pxImageFileDocument::CreateNewDocument(int flags, pxDocumentData* data)
{
    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    wxString ext;

    // If we're pasting from an existing image file, make sure we have
    // the correct extension.
    if (!m_originalFilename.IsEmpty())
    {
        ext = pxDetermineImageExtension(pxDetermineImageType(m_originalFilename));
    }

    if (ext.IsEmpty())
        ext = pxDetermineImageExtension(sm_defaultImageType);
    if (ext.IsEmpty())
        ext = wxT("png");

    wxString filename = GetProject()->GenerateDocumentFilename(_T("image"), ext);
    SetFilename(filename);
    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetAllModified(true);
    GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());

    // TODO: probably replace preview with cached thumbnails
    GetProject()->RemoveFromDeleteList(GetPreviewFilename());

    if (GetUseFileNameAsTitle())
        SetName(filename);

    // Create the empty file to mark the fact we've allocated ourselves
    // this filename

    SetModified(true);

    // If we're pasting, this may copy the original image to
    // our file.
    CopyOriginalFile();

    return true;
}

// Remove the file from disk
bool pxImageFileDocument::RemoveFile()
{
    if (GetOwnsFile())
        GetProject()->AppendToDeleteList(GetFullPath());

    if (pxGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
        GetProject()->AppendToDeleteList(GetPreviewFilename());

    return true;
}

// Save to stream
bool pxImageFileDocument::SaveStream(wxOutputStream& stream)
{
    wxBusyCursor wait;

    int imageType = pxDetermineImageType(GetFilename());

    bool success = false;

    {
        wxImage image = GetBitmap().ConvertToImage();
        image.SetOption(wxT("quality"), 90);
        success = image.SaveFile(stream, (wxBitmapType) imageType);
    }

    return success;
}

// Unload the data from the document, to free up memory.
bool pxImageFileDocument::Unload()
{
    m_bitmap = wxNullBitmap;
    m_icon = wxNullIcon;

    SetLoaded(false);
    return true;
}

// Load from stream
bool pxImageFileDocument::LoadStream(wxInputStream& stream)
{
    int imageType = pxDetermineImageType(GetFilename());

    bool success = false;

    wxImage image;
    if (image.LoadFile(stream, wxBITMAP_TYPE_ANY))
    {
        if (imageType == wxBITMAP_TYPE_ICO)
        {
            wxBitmap bitmap(image);
            m_icon.CopyFromBitmap(bitmap);
        }
        else
            m_bitmap = wxBitmap(image);
    }

#if 0
    if (imageType == wxBITMAP_TYPE_ICO)
        success = m_icon.LoadFile(stream, (wxBitmapType) imageType);
    else
        success = m_bitmap.LoadFile(stream, (wxBitmapType) imageType);
        // success = m_bitmap.LoadFile(filename, (wxBitmapType) wxBITMAP_TYPE_ANY);
#endif

    if (success)
    {
        if (pxGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
            MakePreview();
    }

    return success;
}

int pxImageFileDocument::DetermineImageType(const wxString& filename) const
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

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pxImageFileDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant((long) m_zoomLevel, wxT("zoom-level")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxImageFileDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pxDocument::RecogniseAttribute(attribute))
        return true;

    wxString name(attribute.GetName());
    if (name == wxT("zoom-level"))
    {
        m_zoomLevel = attribute.GetLong();
        return true;
    }

    return false;
}

bool pxImageFileDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    if (m_filename.IsEmpty())
        return false;

    wxString fullPath(GetFullPath());

    int width = 0;
    int height = 0;

    if (IsLoaded() && m_bitmap.Ok())
    {
        width = m_bitmap.GetWidth();
        height = m_bitmap.GetHeight();
    }
    else
    {
        int type = DetermineImageType(fullPath);
        if (type == -1)
        {
            return false;
        }
        wxImage image;
        if (image.LoadFile(fullPath, (wxBitmapType) type))
        {
            width = image.GetWidth();
            height = image.GetHeight();
        }
        else
            return false;
    }

    stream << _T("<center>\n");
    stream << _T("<img src=\"") ;

    if (pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_EXTERNAL)
    {
        stream << wxT("data:");
        stream << pxGetImageMimeType(DetermineImageType(fullPath));
        stream << wxT(";base64,");

        wxChar* data = pxEncodeImageBase64(fullPath);
        if (data)
            stream << data;

        delete[] data;
    }
    else
    {
        if (localFile)
            stream << wxFileSystem::FileNameToURL(fullPath);
        else
            stream << m_filename ;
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
        stream << _T(" width=") << (int) w;
        stream << _T(" height=") << (int) h;
    }
    stream << _T(">\n");
    stream << _T("</center><P>\n");
    
    //        bool success = image->SaveFile(fullFilename, wxBITMAP_TYPE_JPEG);
    //        delete image;
    return true;
}

// Clipboard operations
bool pxImageFileDocument::ClipboardCopy()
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

bool pxImageFileDocument::ClipboardPaste()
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
#if 0
                wxImage image(m_bitmap);

                // TODO: configurable type for saving
                m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_BMP);
#endif

                pxImageFileView* view = (pxImageFileView*) GetView();
                if (view)
                {
                    view->TransferDataToView(this);
                    pxImageFileViewerWindow* imageViewerWindow = view->GetImageWindow();
                    if (imageViewerWindow)
                    {
                        imageViewerWindow->UpdateScrollbarSizes();
                        imageViewerWindow->Refresh(true);
                    }
                }

                if (pxGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
                    MakePreview(true);

                return true;
            }
        }
        else
            wxTheClipboard->Close();
    }
    return false;
}

/// Get the preview image filename
wxString pxImageFileDocument::GetPreviewFilename()
{
    wxString filename(GetFullPath());

    if (filename.IsEmpty())
        return wxEmptyString;

    pxStripExtension(filename);
    filename += wxT(".prv.jpg");

    return filename;
}

/// Make a preview image, only if it
/// doesn't exist unless force == true
bool pxImageFileDocument::MakePreview(bool force)
{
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

#if 0
    if (!IsLoaded())
        Load();
#endif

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

    return true;
}


/// Provide preview HTML code (to be inserted inside
/// e.g. a table)
wxString pxImageFileDocument::GetPreviewHTML(const wxString& anchor)
{
    wxString str;

    // No image?
    if (GetFilename().IsEmpty())
        return wxEmptyString;

    wxString previewFilename(GetPreviewFilename());

    // No preview filename?
    if (previewFilename.IsEmpty())
        return wxEmptyString;

    // In case it's not ready yet
    if (!MakePreview())
        return wxEmptyString;

    // No preview image:
    if (!wxFileExists(previewFilename))
        return wxEmptyString;

    //wxString url = previewFilename; // pxNativePathToURL(previewFilename);
    wxString url = pxNativePathToURL(previewFilename);

    str << wxT("<a href=\"") << anchor << wxT("\"><img border=0 src=\"") << url << wxT("\"></a>\n");

    return str;
}

/// Called by e.g. the title edit control when editing is done.
/// This function changes the title in the document, view, and tree control.
bool pxImageFileDocument::OnChangeTitle(const wxString& title)
{
    pxImageFileView* view = wxDynamicCast(GetView(), pxImageFileView);

    if (GetName() == title)
    {
        return true;
    }

    if (GetUseFileNameAsTitle())
    {
        wxString oldFilename = GetFullPath();
        wxString newFilename = GetProject()->GetFullPath(title);

        int oldType = pxDetermineImageType(oldFilename);
        int newType = pxDetermineImageType(newFilename);
        if (oldType != newType)
        {
            wxMessageBox(_("Please change the image type using the Properties dialog."), _("Image title change"), wxICON_EXCLAMATION|wxOK);
            return false;
        }

        if (oldFilename != newFilename)
        {
            if (wxFileExists(newFilename))
            {
                wxMessageBox(_("Sorry, this filename already exists."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                return false;
            }
            if (wxFileExists(oldFilename))
            {
                if (!wxRenameFile(oldFilename, newFilename))
                {
                    wxMessageBox(_("Sorry, could not rename file."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                    return false;
                }
            }
            SetFilename(title);
        }
    }

    SetName(title, true);
    GetProject()->SetAllModified(true);        

    UpdateDocumentLabels();

    if (view)
    {
        view->RefreshHeader();
        view->RefreshTitle();
    }
    else
    {
        // If there's no view, refresh the current selection instead so the frame title gets updated
        // if e.g. the project was modified.
        pxDocument* selDoc = pxGetProjectManager().GetSelectedDocument();
        if (selDoc && selDoc->GetView())
            selDoc->GetView()->RefreshTitle();
    }

    wxString previewFile = GetPreviewFilename();
    if (wxFileExists(previewFile))
        wxRemoveFile(previewFile);

    if (view)
        view->TransferDataToView(this);

    return true;
}


/*
 * Drop target so we can drop files on the shortcut.
 */

class pxImageFileTarget: public wxFileDropTarget
{
public:
    pxImageFileTarget(pxImageFileView* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pxImageFileView *m_pOwner;
};

/*
 * pxImageFileView represents an image note
 */

IMPLEMENT_DYNAMIC_CLASS(pxImageFileView, pxView)

BEGIN_EVENT_TABLE(pxImageFileView, pxView)
    EVT_MENU(wxID_CUT, pxImageFileView::OnCut)
    EVT_MENU(wxID_COPY, pxImageFileView::OnCopy)
    EVT_MENU(wxID_PASTE, pxImageFileView::OnPaste)
//    EVT_MENU(pxID_DOC_SCALE_TO_FIT, pxImageFileView::OnScaleToFit)

    EVT_MENU(pxID_IMAGE_SAVE_TO, pxImageFileView::OnSaveTo)
    EVT_MENU(pxID_IMAGE_EDIT, pxImageFileView::OnEditImage)
    EVT_MENU(pxID_IMAGE_FULLSCREEN, pxImageFileView::OnFullScreen)
    EVT_TEXT(pxID_IMAGE_ZOOM, pxImageFileView::OnZoom)
    EVT_COMBOBOX(pxID_IMAGE_ZOOM, pxImageFileView::OnZoom)

    EVT_UPDATE_UI(wxID_CUT, pxImageFileView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, pxImageFileView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, pxImageFileView::OnUpdatePaste)
//    EVT_UPDATE_UI(pxID_DOC_SCALE_TO_FIT, pxImageFileView::OnUpdateScaleToFit)

    EVT_UPDATE_UI(pxID_IMAGE_SAVE_TO, pxImageFileView::OnUpdateSaveTo)
    EVT_UPDATE_UI(pxID_IMAGE_EDIT, pxImageFileView::OnUpdateEditImage)
    EVT_UPDATE_UI(pxID_IMAGE_FULLSCREEN, pxImageFileView::OnUpdateFullScreen)
    EVT_UPDATE_UI(pxID_IMAGE_ZOOM, pxImageFileView::OnUpdateZoom)

END_EVENT_TABLE()

pxImageFileView::pxImageFileView():
  pxView(_T("Image"))
{
    m_imageWindow = NULL;
}

pxImageFileView::~pxImageFileView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxImageFileView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();
    imageViewerWindow->SetView(this);

    wxASSERT_MSG( (imageViewerWindow != (pxImageFileViewerWindow*) NULL), _T("Content window not found in Activate"));

    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();

    doc->Load();
    doc->SetModified(false);

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->UpdateScrollbarSizes();

    TransferDataToView(doc);

    m_window->Show(true);
    m_window->SetFocus();

    imageViewerWindow->Refresh();

    return true ;
}

// Deactivate the view
bool pxImageFileView::Deactivate(int flags)
{
    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pxImageFileViewerWindow*) NULL), _T("Content window not found in Deactivate"));

    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();

    if (!pxView::Deactivate(flags))
        return false;

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->SetView((pxImageFileView*) NULL);
    doc->SetBitmap(wxNullBitmap); // Destroys the old bitmap, to save memory

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxImageFileView::TransferDataToDocument(pxDocument* doc)
{
#if 0
    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pxImageFileViewerWindow*) NULL), _T("Content window not found in TransferDataToDocument"));
#endif
    // pxImageFileDocument* imageDoc = (pxImageFileDocument*) doc;

    // Nothing needs to be done for this

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxImageFileView::TransferDataToView(pxDocument* doc)
{
#if 0
    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pxImageFileViewerWindow*) NULL), _T("Content window not found in TransferDataToView"));
#endif
    
    pxImageFileDocument* imageDoc = (pxImageFileDocument*) doc;

    pxImageFileViewContainerWindow* viewContainer = (pxImageFileViewContainerWindow*) GetWindow();
    if (viewContainer)
    {
        wxString f(doc->GetFilename());
        wxString text;
        if (imageDoc->GetIcon().Ok())
	{
            text.Printf(wxT("%s %dx%d"), f.c_str(), imageDoc->GetIcon().GetWidth(), imageDoc->GetIcon().GetHeight());
	}
        else
	{
            if (imageDoc->GetBitmap().Ok())
                text.Printf(wxT("%s %dx%d"), f.c_str(), imageDoc->GetBitmap().GetWidth(), imageDoc->GetBitmap().GetHeight());
            else
                text.Printf(wxT("%s"), f.c_str());
	}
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
bool pxImageFileView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxImageFileView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxImageFileView"));

    pxImageFileViewContainerWindow* viewContainer = new pxImageFileViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6), wxBORDER_NONE|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_window->Show(false);
    wxSize toolBarSize = wxDefaultSize;
#ifdef __WXMAC__
    toolBarSize = wxSize(100, 22);
#endif
    m_toolBar = new pxCONTAINERTOOLBARCLASS(viewContainer, pxID_NOTES_TOOLBAR, wxDefaultPosition, toolBarSize,
         pxTOOLBAR_DEFAULT_STYLE);
    InitToolBar(m_toolBar);
    viewContainer->SetView(this);

    m_imageWindow = new pxImageFileViewerWindow(viewContainer, -1, wxDefaultPosition,
        wxSize(100, 100), pxGetControlBorderStyle()|/*wxSUNKEN_BORDER|*/wxCLIP_CHILDREN);
    m_imageWindow->SetHelpText(_("Displays an image."));
    m_imageWindow->SetDropTarget(new pxImageFileTarget(this));

    // TODO
//    m_toolBar->Show(wxGetApp().GetSettings().m_showDocToolBar);

    viewContainer->SetContainerClientWindow(m_imageWindow);

    return true;
}

// Destroy the windows for this view
bool pxImageFileView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = NULL;
    m_toolBar = NULL;
    m_imageWindow = NULL;
    return true;
}

// Set the focus to the main content window
bool pxImageFileView::SetFocus()
{
    GetImageWindow()->SetFocus();
    return true;
}

// Add a tool
void pxImageFileView::AddTool(pxCONTAINERTOOLBARCLASS* toolBar, int tool_id,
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

// Initialize the content-specific toolbar
void pxImageFileView::InitToolBar(pxCONTAINERTOOLBARCLASS* toolBar)
{
    wxBitmap bitmaps[10];

    bitmaps[0] = wxBitmap( copy_xpm );
    bitmaps[1] = wxBitmap( paste_xpm );
    bitmaps[2] = wxBitmap( save_xpm );
    bitmaps[3] = wxBitmap( editimage_xpm );
    bitmaps[4] = wxBitmap( open_xpm );
    bitmaps[5] = wxBitmap( switch_xpm );

    AddTool(toolBar, pxID_IMPORT, wxEmptyString, bitmaps[4], wxNullBitmap, wxITEM_NORMAL, _("Import an image into this document."));
    AddTool(toolBar, pxID_IMAGE_SAVE_TO, wxEmptyString, bitmaps[2], wxNullBitmap, wxITEM_NORMAL, _("Save the image to a new location."));
    toolBar->AddSeparator();
    AddTool(toolBar, wxID_COPY, wxEmptyString, bitmaps[0], wxNullBitmap, wxITEM_NORMAL, _("Copy the image to the clipboard."));
    AddTool(toolBar, wxID_PASTE, wxEmptyString, bitmaps[1], wxNullBitmap, wxITEM_NORMAL, _("Paste an image from the clipboard."));
    toolBar->AddSeparator();
    AddTool(toolBar, pxID_DOCUMENT_PROPERTIES, wxEmptyString, bitmaps[5], wxNullBitmap, wxITEM_NORMAL, _("Show the image properties."));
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

void pxImageFileView::OnScaleToFit(wxCommandEvent& event)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    doc->SetScaleToFit(!doc->GetScaleToFit());

    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(true);
    }
}

void pxImageFileView::OnSaveTo(wxCommandEvent& event)
{
    Export(GetWindow());
}

/// Export an image. This should probably be made virtual and
/// put in base class.
bool pxImageFileView::Export(wxWindow* parent)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();

    wxString wildcard;

    wildcard = wxT("PNG Files (*.png)|*.png|GIF Files (*.gif)|*.gif|JPEG Files (*.jpg)|*.jp*|TIFF Files (*.tif)|*.tif|BMP Files (*.bmp)|*.bmp|XPM Files (*.xpm)|*.xpm|All Files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Export image file"), wxEmptyString, doc->GetFilename(),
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

        wxBusyCursor busy;

        if (doc->IsModified())
            if (!doc->Save())
                return false;

        // If same type, and old file exists, just copy.
        int oldType = doc->DetermineImageType(doc->GetFilename());
        if (oldType == type && wxFileExists(doc->GetFullPath()))
        {
            if (!wxCopyFile(doc->GetFullPath(), str))
            {
                wxMessageBox(_("Sorry, could not copy this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                return false;
            }
        }
        else
        {
            // Convert the file by opening and saving
            wxImage image;

            wxBusyCursor busy;

            if (image.LoadFile(doc->GetFullPath(), (wxBitmapType) oldType))
            {
                if (!image.SaveFile(str, (wxBitmapType) type))
                {
                    wxMessageBox(_("Sorry, could not save this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                    return false;
                }                
            }
            else
            {
                wxMessageBox(_("Sorry, could not open this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                return false;
            }
        }
    }
    return true;
}

/// Edit in an external editor.
bool pxImageFileView::EditExternally(wxWindow* parent)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    if (doc->IsModified() && !doc->Save())
        return false;

    if (!doc->GetFilename().IsEmpty() && wxFileExists(doc->GetFullPath()))
    {
        wxFileName fn(doc->GetFullPath());
        fn.Normalize(wxPATH_NORM_TILDE|wxPATH_NORM_DOTS);
        wxString filename = fn.GetFullPath();
        return pxInvokeAppForFile(filename);
    }
    else
    {
        wxMessageBox(_("Sorry, could not edit this image file."), _("Edit Image"), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }
    return true;
}


void pxImageFileView::OnEditImage(wxCommandEvent& event)
{
    EditExternally(GetWindow());
}

void pxImageFileView::OnFullScreen(wxCommandEvent& event)
{
}

void pxImageFileView::OnZoom(wxCommandEvent& event)
{
    if (!m_toolBar)
        return;
    if (!GetImageWindow())
        return;

    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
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

void pxImageFileView::OnUpdateSaveTo(wxUpdateUIEvent& event)
{
}

void pxImageFileView::OnUpdateEditImage(wxUpdateUIEvent& event)
{
}

void pxImageFileView::OnUpdateFullScreen(wxUpdateUIEvent& event)
{
}

void pxImageFileView::OnUpdateZoom(wxUpdateUIEvent& event)
{
}

void pxImageFileView::Copy()
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    doc->ClipboardCopy();
}

void pxImageFileView::Paste()
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    doc->ClipboardPaste();
}


void pxImageFileView::OnCut(wxCommandEvent& event)
{
    // No meaning for cut in this context
}

void pxImageFileView::OnCopy(wxCommandEvent& event)
{
    Copy();
}

void pxImageFileView::OnPaste(wxCommandEvent& event)
{
    Paste();
}

void pxImageFileView::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable( false ); // Bitmap window
}

void pxImageFileView::OnUpdateCopy(wxUpdateUIEvent& event)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    event.Enable( doc->GetBitmap().Ok() );
}

void pxImageFileView::OnUpdatePaste(wxUpdateUIEvent& event)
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

void pxImageFileView::OnUpdateScaleToFit(wxUpdateUIEvent& event)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    event.Enable( true );
    event.Check( doc->GetScaleToFit() );
}

// Import, prompting for a file to import.
bool pxImageFileView::Import(wxWindow* parent)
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
bool pxImageFileView::ImportImage(wxWindow* parent, const wxString& filename)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    wxBitmapType bitmapType = wxImageBlock::CheckTypeIsCorrect(filename);                            
    if (bitmapType == wxBITMAP_TYPE_INVALID)
    {
        wxMessageBox(_("Sorry, cannot open this type of image file."), _("Image Import"), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }
    bool copyImage = false;
    wxString msg;
    msg.Printf(_("Importing %s.\nTake a copy of this image (Yes), or link to it (No)?\nIf you link, the original file will be preserved\neven if you delete this document."), filename.c_str());
    int ans = wxMessageBox(msg, _("Image Import"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxYES)
        copyImage = true;
    else if (ans == wxNO)
        copyImage = false;
    else
        return false;
    
    // Delete the original filename
    if (wxFileExists(doc->GetFullPath()) && doc->GetOwnsFile())
    {
        wxString msg;
        wxString f(doc->GetFilename());
        msg.Printf(_("Remove existing file for this document, %s?"), f.c_str());
        if (wxYES == wxMessageBox(msg, _("Image Import"), wxYES|wxCANCEL|wxICON_QUESTION, parent))
            wxRemoveFile(doc->GetFullPath());
        else
            return false;
    }
    
    wxString path, name, ext;
    
    wxFileName::SplitPath(filename, & path, & name, & ext);
    
    wxString imageFilename;
    if (copyImage)
    {
        wxString fullPath = doc->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + name + wxT(".") + ext;
        imageFilename = name + wxT(".") + ext;
        if (wxFileExists(fullPath))
        {
            imageFilename = doc->GetProject()->GenerateDocumentFilename(wxT("image"), ext);
            fullPath = doc->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + imageFilename;
        }
        
        // Copy the original file, and load it.
        if (!wxCopyFile(filename, fullPath))
        {
            wxMessageBox(_("Sorry, could not copy this image file to the project folder."),
                _("Image Import"), wxOK|wxICON_EXCLAMATION, parent);
            return false;
        }
        doc->SetOwnsFile(true);
    }
    else
    {
        wxFileName fn(filename);
        
        // Try to make it relative
        if (fn.MakeRelativeTo(doc->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH))
            imageFilename = fn.GetFullPath();
        else
            // Didn't succeed, so make it absolute
            imageFilename = filename;
        
        doc->SetOwnsFile(false);
    }
    
    doc->SetFilename(imageFilename);
    
    doc->GetProject()->SetAllModified(true);
    
    // In case we're reimporting a deleted image
    doc->GetProject()->RemoveFromDeleteList(doc->GetFullPath());
    //        GetProject()->AppendToAddList(GetFullPath());
    
    doc->Load();

    if (doc->GetUseFileNameAsTitle() || doc->GetName() == wxT("Untitled"))
    {
        doc->SetName(wxFileNameFromPath(imageFilename));
        RefreshTitle();
        RefreshHeader();
    }
    
    TransferDataToView(doc);
    pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(true);
    }

    return true;        
}

// Show the image properties.
bool pxImageFileView::ShowProperties(wxWindow* parent)
{
    pxImageFileDocument* doc = (pxImageFileDocument*) GetDocument();
    if (!doc->GetBitmap().Ok() && !doc->GetIcon().Ok())
    {
        wxMessageBox(_("The properties can only be shown when a valid image has been imported or pasted."), _("Image Properties"), wxICON_EXCLAMATION|wxOK, parent);
        return false;
    }

    pxImageFileData imageData;
    imageData.m_useFileNameAsTitle = doc->GetUseFileNameAsTitle();

    imageData.m_type = pxDetermineImageType(doc->GetFilename());
    if (doc->GetIcon().Ok())
    {
        imageData.m_width = doc->GetIcon().GetWidth();
        imageData.m_height = doc->GetIcon().GetHeight();
        imageData.m_filename = doc->GetFilename();
        imageData.m_title = doc->GetName();
        imageData.m_depth = 24;
        if (imageData.m_type == wxBITMAP_TYPE_GIF)
            imageData.m_depth = 8;
    } else if (doc->GetBitmap().Ok())
    {
        imageData.m_width = doc->GetBitmap().GetWidth();
        imageData.m_height = doc->GetBitmap().GetHeight();
        imageData.m_filename = doc->GetFilename();
        imageData.m_title = doc->GetName();
        imageData.m_depth = 24;
        if (imageData.m_type == wxBITMAP_TYPE_GIF)
            imageData.m_depth = 8;
    }

    pxImageFilePropertiesDialog dialog(imageData, parent,
        -1, _("Image properties"), wxDefaultPosition,
        wxDefaultSize);

    if (dialog.ShowModal() == wxID_OK)
    {
        // See what's changed
        pxImageFileData newImageData = dialog.GetImageData();

        // If the name and type contradict, then the filename extension
        // overrides the selected type. Otherwise we can end up
        // with a crash.
        int fileType = pxDetermineImageType(newImageData.m_filename);
        if (fileType == -1)
        {
            wxMessageBox(_("Sorry, could not determine the file type for this filename."), _("Image Properties"),
                wxOK|wxICON_INFORMATION, parent);
            return false;
        }
        if (fileType != newImageData.m_type)
            newImageData.m_type = fileType;

        if (newImageData.m_filename != imageData.m_filename)
        {
            if ((newImageData.m_type == imageData.m_type) &&
                wxFileExists(doc->GetProject()->GetFullPath(imageData.m_filename)))
            {
                bool renameFile = true;
                wxString newFile(doc->GetProject()->GetFullPath(newImageData.m_filename));

                // Check for an existing file of this name, and maybe delete it
                if (wxFileExists(newFile))
                {
                    wxString msg;
                    msg.Printf(_("Overwrite existing file %s?"), (const wxChar*) newFile);
                    if (wxNO == wxMessageBox(msg, _("File rename"),
                        wxYES_NO|wxICON_QUESTION, parent))
                        renameFile = false;

                    if (renameFile)
                    {
                        wxRemoveFile(newFile);
                        wxString previewFile = doc->GetPreviewFilename();
                        if (wxFileExists(previewFile))
                            wxRemoveFile(previewFile);
                    }
                }

                if (renameFile)
                {
                    if (doc->GetUseFileNameAsTitle())
                    {
                        // It's OK: the type is the same so OnChangeTitle should
                        // not complain.
                        doc->OnChangeTitle(newImageData.m_filename);
                    }
                    else
                    {
                        wxString previewFile = doc->GetPreviewFilename();
                        if (wxFileExists(previewFile))
                            wxRemoveFile(previewFile);

                        if (!wxRenameFile(
                            doc->GetProject()->GetFullPath(imageData.m_filename),
                            doc->GetProject()->GetFullPath(newImageData.m_filename)))
                        {
                            wxMessageBox(_("Sorry, could not rename the file."), _("Image Properties"),
                                wxOK|wxICON_INFORMATION, parent);
                            return false;
                        }
                        else
                            doc->SetFilename(newImageData.m_filename);
                    }
                    doc->GetProject()->SetAllModified(true);
                }
            }
        }
        if (imageData.m_type != wxBITMAP_TYPE_ICO && (newImageData.m_width != imageData.m_width || newImageData.m_height != imageData.m_height))
        {
            // Resize the image
            wxImage image(doc->GetBitmap().ConvertToImage());
            image.Rescale(newImageData.m_width, newImageData.m_height, wxIMAGE_QUALITY_HIGH);

            doc->GetBitmap() = wxBitmap(image);
            pxImageFileViewerWindow* imageViewerWindow = GetImageWindow();
            if (imageViewerWindow)
            {
                imageViewerWindow->UpdateScrollbarSizes();
                imageViewerWindow->Refresh(true);
            }
            doc->SetModified(true);
        }
        if (imageData.m_type != wxBITMAP_TYPE_ICO && newImageData.m_type != imageData.m_type)
        {
            wxImageHandler* handler = wxImage::FindHandler((wxBitmapType) newImageData.m_type);

            if (!handler && newImageData.m_type != wxBITMAP_TYPE_XPM)
            {
                wxMessageBox(_("Sorry, could not save the file to this format."), _("Image Properties"),
                    wxOK|wxICON_INFORMATION, parent);
            }
            else
            {

                wxString ext;
                if (handler)
                    ext = handler->GetExtension();
                else
                    ext = wxT("xpm");

                bool success = false;
                wxString currentFilename = newImageData.m_filename;
                pxStripExtension(currentFilename);
                currentFilename << wxT(".") << ext;
                wxString fullPath = doc->GetProject()->GetFullPath(currentFilename);

                if (newImageData.m_type == wxBITMAP_TYPE_XPM)
                {
                    wxImage image = doc->GetBitmap().ConvertToImage();
                    wxXPMWriter xpmWriter;
                    if (xpmWriter.WriteImage(image, fullPath))
                        success = true;
                }
                else if (handler)
                {
                    wxImage image = doc->GetBitmap().ConvertToImage();
                    image.SetOption(wxT("quality"), 90);
                    success = image.SaveFile(fullPath, (wxBitmapType) newImageData.m_type);
                }

                if (success)
                {
                    doc->SetFilename(currentFilename);
                    doc->SetModified(false);
                    doc->GetProject()->SetAllModified(true);

                    wxString oldFilename(doc->GetProject()->GetFullPath(imageData.m_filename));
                    if (wxFileExists(oldFilename))
                        wxRemoveFile(oldFilename);
                }
                else
                {
                    wxMessageBox(_("Sorry, could not save the file to this format."), _("Image Properties"),
                        wxOK|wxICON_INFORMATION, parent);
                    return false;
                }
            }
        }
        if (newImageData.m_title != imageData.m_title)
        {
#if 0
            // Must set this before SetName, or it will be set wrong
            // since it takes the current filename
            if (doc->GetUseFileNameAsTitle())
            {
                doc->SetFilename(newImageData.m_filename);
            }
#endif
            doc->SetName(newImageData.m_title);
            doc->GetProject()->SetAllModified(true);
            this->RefreshHeader();
            this->RefreshTitle();
        }
        TransferDataToView(doc);

        return true;
    }
    else
        return false;
}

/*
 * pxImageFileViewerWindow
 */

IMPLEMENT_CLASS(pxImageFileViewerWindow, wxScrolledWindow)

BEGIN_EVENT_TABLE(pxImageFileViewerWindow, wxScrolledWindow)
    EVT_CHAR            (pxImageFileViewerWindow::OnChar)
    EVT_PAINT           (pxImageFileViewerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pxImageFileViewerWindow::OnEraseBackground)
    //EVT_SIZE            (pxImageFileViewerWindow::OnSize)
    EVT_LEFT_DOWN       (pxImageFileViewerWindow::OnLeftClick)
END_EVENT_TABLE()

pxImageFileViewerWindow::pxImageFileViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxScrolledWindow(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL|wxFULL_REPAINT_ON_RESIZE)
{
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    m_view = NULL;
}

void pxImageFileViewerWindow::OnChar(wxKeyEvent& event)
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

void pxImageFileViewerWindow::OnLeftClick(wxMouseEvent& event)
{
    SetFocus();
}

#if 0
void pxImageFileViewerWindow::OnSize(wxSizeEvent& event)
{
    wxScrolledWindow::OnSize(event);
}
#endif

void pxImageFileViewerWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this);

    wxRect rect;
    GetPictureRect(rect);
    EraseBackground(rect, dc);

    PrepareDC(dc);

    if (!m_view)
        return;

    pxImageFileDocument* doc = (pxImageFileDocument*) m_view->GetDocument();
    if (doc && doc->GetIcon().Ok())
    {
        int borderSize = 1;
        // The picture rect actually includes the border size,
        // so subtract it for the actual image size.
        wxRect bitmapRect = rect;
        bitmapRect.width = wxMax(0, bitmapRect.width - 2*borderSize);
        bitmapRect.height = wxMax(0, bitmapRect.height - 2*borderSize);
        bitmapRect.x += borderSize;
        bitmapRect.y += borderSize;

        wxRect borderRect = rect; // (x, y, rect.GetWidth(), rect.GetHeight());

#if 1
        pxDrawBorder(dc, borderRect);
#else
        wxEffects effects;
        effects.DrawSunkenEdge(dc, borderRect);
#endif
        dc.DrawIcon(doc->GetIcon(), bitmapRect.x, bitmapRect.y);
    }
    else if (doc && doc->GetBitmap().Ok())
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

void pxImageFileViewerWindow::ClearImageCache()
{
    m_cachedBitmap = wxNullBitmap;
}

bool pxImageFileViewerWindow::GetPictureRect(wxRect& rect) const
{
    if (!m_view)
        return false;

    pxImageFileDocument* doc = (pxImageFileDocument*) m_view->GetDocument();

    if (doc && doc->GetIcon().Ok())
    {
        wxSize sz = GetClientSize();

        int w = doc->GetIcon().GetWidth();
        int h = doc->GetIcon().GetHeight();
        int x, y;
        int borderSize = 1;
            
        w += 2*borderSize;
        h += 2*borderSize;

        x = wxMax(0, (sz.x - w)/2);
        y = wxMax(0, (sz.y - h)/2);
        rect.x = x;
        rect.y = y;
        rect.width = w;
        rect.height = h;
        return true;        
    }
    else if (doc && doc->GetBitmap().Ok())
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

void pxImageFileViewerWindow::UpdateScrollbarSizes()
{
    if (!m_view)
        return ;

    pxImageFileDocument* doc = (pxImageFileDocument*) m_view->GetDocument();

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

void pxImageFileViewerWindow::OnEraseBackground(wxEraseEvent& event)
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

void pxImageFileViewerWindow::EraseBackground(const wxRect& exceptRect, wxDC& dc)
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
 * pxImageFileTemplate class
 *
 */

IMPLEMENT_CLASS(pxImageFileTemplate, pxDocumentTemplate)

pxImageFileTemplate::pxImageFileTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pxImageFileTemplate::CanPasteNewFromClipboard(pxDocument* parent)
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

pxDocument* pxImageFileTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    pxDocument* doc = (pxDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            wxTheClipboard->Close();

            doc = CreateDocument();
            doc->SetName(_("Untitled"));
            pxImageFileDocument* imageDoc = (pxImageFileDocument*) doc;

            imageDoc->ClipboardPaste();
        }
        else
            wxTheClipboard->Close();
    }
    return doc;
}

// See if ext applies to this kind of document, and if so, create
// a new document of the appropriate type.
pxDocument* pxImageFileTemplate::CreateDocumentForExtension(const wxString& ext)
{
    if ((ext.CmpNoCase(wxT("BMP")) == 0) ||
        (ext.CmpNoCase(wxT("JPG")) == 0) ||
        (ext.CmpNoCase(wxT("PNG")) == 0) ||
        (ext.CmpNoCase(wxT("GIF")) == 0) ||
        (ext.CmpNoCase(wxT("ICO")) == 0) ||
        (ext.CmpNoCase(wxT("TIF"))))
    {
        return new pxImageFileDocument;
    }
    else
        return (pxDocument*) NULL;
}

/*
 * Image view container window.
 */

IMPLEMENT_CLASS(pxImageFileViewContainerWindow, pxViewContainerWindow)

BEGIN_EVENT_TABLE(pxImageFileViewContainerWindow, pxViewContainerWindow)
    EVT_SIZE(pxImageFileViewContainerWindow::OnSize)
END_EVENT_TABLE()

pxImageFileViewContainerWindow::pxImageFileViewContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  pxViewContainerWindow(parent, id, pos, size, style)
{
    m_statusWindow = new wxStatusBarGeneric(this, -1);
    m_statusWindow->SetFieldsCount(1);
}

pxImageFileViewContainerWindow::~pxImageFileViewContainerWindow()
{
    delete m_statusWindow;
}

void pxImageFileViewContainerWindow::OnSize(wxSizeEvent& event)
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

    if (GetView() && GetView()->GetToolbar() && GetView()->GetToolbar()->IsShown())
    {
        wxSize tbSz = GetView()->GetToolbar()->GetSize();
        GetView()->GetToolbar()->SetSize(clientRect.x, clientRect.y, sz.x, tbSz.y);

        clientRect.height -= tbSz.y;
        clientRect.y += tbSz.y;
    }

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
 * pxImageFileData
 *
 */
 
// Default constructor.
pxImageFileData::pxImageFileData()
{
    m_title = wxEmptyString;
    m_filename = wxEmptyString;
    m_type = 0;
    m_depth = 0;
    m_width = 0;
    m_height = 0;
    m_keepAspectRatio = true;
    m_useFileNameAsTitle = false;
}

/// Equality operator.
bool pxImageFileData::operator== (const pxImageFileData& data)
{
    return (m_title == data.m_title &&
        m_filename == data.m_filename &&
        m_type == data.m_type &&
        m_depth == data.m_depth &&
        m_width == data.m_width &&
        m_height == data.m_height &&
        m_keepAspectRatio == data.m_keepAspectRatio);
}

/// Copy operation.
void pxImageFileData::Copy(const pxImageFileData& data)
{
    m_title = data.m_title;
    m_filename = data.m_filename;
    m_type = data.m_type;
    m_depth = data.m_depth;
    m_width = data.m_width;
    m_height = data.m_height;
    m_keepAspectRatio = data.m_keepAspectRatio;
    m_useFileNameAsTitle = data.m_useFileNameAsTitle;
}

/*
 * pxImageFilePropertiesDialog
 *
 */

IMPLEMENT_CLASS(pxImageFilePropertiesDialog, wxDialog)

BEGIN_EVENT_TABLE(pxImageFilePropertiesDialog, wxDialog)
    EVT_TEXT(pxID_IMAGE_FILE_PROPERTIES_WIDTH, pxImageFilePropertiesDialog::OnChangeWidth)
    EVT_TEXT(pxID_IMAGE_FILE_PROPERTIES_HEIGHT, pxImageFilePropertiesDialog::OnChangeHeight)
    EVT_TEXT(pxID_IMAGE_FILE_PROPERTIES_FILENAME, pxImageFilePropertiesDialog::OnChangeFilename)
    EVT_BUTTON(wxID_HELP, pxImageFilePropertiesDialog::OnHelp)
    EVT_CHOICE(pxID_IMAGE_FILE_PROPERTIES_TYPE, pxImageFilePropertiesDialog::OnSelType)
    EVT_BUTTON(pxID_IMAGE_FILE_PROPERTIES_CHOOSE_FILENAME, pxImageFilePropertiesDialog::OnChooseImage)
    EVT_BUTTON(wxID_OK, pxImageFilePropertiesDialog::OnOK)
END_EVENT_TABLE()
 
/// Constructor.
pxImageFilePropertiesDialog::pxImageFilePropertiesDialog(const pxImageFileData& imageData, wxWindow *parent,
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
pxImageFilePropertiesDialog::~pxImageFilePropertiesDialog()
{
}

/// Creates the controls.
void pxImageFilePropertiesDialog::CreateControls()
{
    wxWindow* parent = this;

    wxString documentName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);
    wxString label(wxString::Format(_("Image %s properties"), (const wxChar*) documentName));

/// BEGIN GENERATED CODE
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, label, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( 5, 5, 0, wxALIGN_CENTRE, 5 );

    wxStaticText *item3 = new wxStaticText( parent, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item3, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item4 = new wxTextCtrl( parent, pxID_IMAGE_FILE_PROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxSize(310,-1), wxTE_READONLY );
    item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item5 = new wxStaticText( parent, wxID_STATIC, _("&Filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item5, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxBoxSizer *item6 = new wxBoxSizer( wxHORIZONTAL );

    wxTextCtrl *item7 = new wxTextCtrl( parent, pxID_IMAGE_FILE_PROPERTIES_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(80,-1), 0 );
    item6->Add( item7, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );
/*
    wxStaticLine *item9 = new wxStaticLine( parent, wxID_STATIC, wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL );
    item1->Add( item9, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
*/
    wxBoxSizer *item10 = new wxBoxSizer( wxHORIZONTAL );

    wxBoxSizer *item11 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item12 = new wxStaticText( parent, wxID_STATIC, _("&Image type:"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item12, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxString *strs13 = (wxString*) NULL;
    wxChoice *item13 = new wxChoice( parent, pxID_IMAGE_FILE_PROPERTIES_TYPE, wxDefaultPosition, wxSize(70,-1), 0, strs13, 0 );
    item11->Add( item13, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item10->Add( item11, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item14 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item15 = new wxStaticText( parent, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    item14->Add( item15, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item16 = new wxTextCtrl( parent, pxID_IMAGE_FILE_PROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item14->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item14, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL, 5 );

    wxStaticText *item17 = new wxStaticText( parent, wxID_STATIC, _("X"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->Add( item17, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item18 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item19 = new wxStaticText( parent, wxID_STATIC, _("Heigh&t:"), wxDefaultPosition, wxDefaultSize, 0 );
    item18->Add( item19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item20 = new wxTextCtrl( parent, pxID_IMAGE_FILE_PROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item18->Add( item20, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item18, 0, wxALIGN_CENTRE, 5 );

    wxCheckBox *item21 = new wxCheckBox( parent, pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO, _("&Keep aspect ratio"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->Add( item21, 0, wxALIGN_CENTRE|wxALL, 5 );

    item1->Add( item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );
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

    item1->Add( item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
/// END GENERATED CODE

    parent->SetAutoLayout( true );
    parent->SetSizer( item0 );
    item0->Fit( parent );
    item0->SetSizeHints( parent );

    // Set validators
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_TITLE)->SetValidator(wxGenericValidator(& m_imageData.m_title));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME)->SetValidator(wxGenericValidator(& m_imageData.m_filename));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_WIDTH)->SetValidator(wxGenericValidator(& m_imageData.m_width));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_HEIGHT)->SetValidator(wxGenericValidator(& m_imageData.m_height));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO)->SetValidator(wxGenericValidator(& m_imageData.m_keepAspectRatio));
    
    // Initialise controls
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_TYPE), wxChoice);
    size_t i;
    for (i = 0; i < m_imageTypesStr.GetCount(); i++)
        typeCtrl->Append(m_imageTypesStr[i]);

    // Set help text
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_TITLE)->SetHelpText(_("Edit the image title here."));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME)->SetHelpText(_("Shows the image filename."));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_WIDTH)->SetHelpText(_("Edit the image width here."));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_HEIGHT)->SetHelpText(_("Edit the image height here."));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO)->SetHelpText(_("Check to keep the original aspect ratio."));
    FindWindow(pxID_IMAGE_FILE_PROPERTIES_TYPE)->SetHelpText(_("Use this to change the image type. Use with caution!"));
//    FindWindow(pxID_IMAGE_FILE_PROPERTIES_CHOOSE_FILENAME)->SetHelpText(_("Click to browse for a new filename."));
}
    
/// Transfer data to the window.
bool pxImageFilePropertiesDialog::TransferDataToWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = GetImageName(m_imageData.m_type);
    if (!typeStr.IsEmpty() && typeCtrl->FindString(typeStr) > -1)
        typeCtrl->SetStringSelection(typeStr);

    return wxDialog::TransferDataToWindow();
}

/// Transfer data from the window.
bool pxImageFilePropertiesDialog::TransferDataFromWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = typeCtrl->GetStringSelection();
    m_imageData.m_type = GetImageType(typeStr);

    return wxDialog::TransferDataFromWindow();
}

static bool g_inFunction = false;

/// Handles width text change.
void pxImageFilePropertiesDialog::OnChangeWidth(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = true;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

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
void pxImageFilePropertiesDialog::OnChangeHeight(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = true;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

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

/// Handles filename text change
void pxImageFilePropertiesDialog::OnChangeFilename(wxCommandEvent& event)
{
    wxTextCtrl* titleCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_TITLE), wxTextCtrl);
    wxTextCtrl* filenameCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME), wxTextCtrl);

    if (m_imageData.m_useFileNameAsTitle && titleCtrl && filenameCtrl)
    {
        titleCtrl->SetValue(filenameCtrl->GetValue());
    }
}


/// Handles OK command.
void pxImageFilePropertiesDialog::OnOK(wxCommandEvent& event)
{
    wxTextCtrl* filenameCtrl = wxDynamicCast(FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME), wxTextCtrl);
    wxString filename = filenameCtrl->GetValue();
    if (filename.IsEmpty() || pxDetermineImageType(filename) == -1)
    {
        wxMessageBox(_("Please choose a valid image filename."), _("Image properties"),
            wxOK|wxICON_EXCLAMATION);
        return;
    }
    event.Skip();
}

/// Handles file type command.
void pxImageFilePropertiesDialog::OnSelType(wxCommandEvent& event)
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME);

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
}

/// Handles Choose command.
void pxImageFilePropertiesDialog::OnChooseImage(wxCommandEvent& event)
{
    // This not active yet. The problem is that we don't know
    // the document or project in order to put back a relative
    // filename.
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(pxID_IMAGE_FILE_PROPERTIES_FILENAME);
    wxString value = textCtrl->GetValue();
    wxString wildcard;

    wildcard = _("All Files (*.*)|*.*");

    wxFileDialog dialog(this, _("Choose image filename"), wxPathOnly(value), wxFileNameFromPath(value),
        wildcard, wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString str(dialog.GetPath());
        textCtrl->SetValue(str);
    }
}

/// String/image type conversion.
wxString pxImageFilePropertiesDialog::GetImageName(int imageType)
{
    int index = m_imageTypesInt.Index(imageType);
    if (index != wxNOT_FOUND)
        return m_imageTypesStr[index];
    else
        return wxEmptyString;
}

/// String/image type conversion.
int pxImageFilePropertiesDialog::GetImageType(const wxString& name)
{
    int index = m_imageTypesStr.Index(name);
    if (index != wxNOT_FOUND)
        return m_imageTypesInt[index];
    else
        return -1;
}

/// String/image type conversion.
void pxImageFilePropertiesDialog::AddImageType(const wxString& name, int imageType)
{
    m_imageTypesStr.Add(name);
    m_imageTypesInt.Add(imageType);
}

/// Handles Help command.
void pxImageFilePropertiesDialog::OnHelp(wxCommandEvent& event)
{
    wxString documentName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);

    pxGetProjectManager().OnHelp(wxString::Format(_("Image %s properties dialog"), (const wxChar*) documentName), this);
}

/// Drop a file on the image window
bool pxImageFileTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    size_t nFiles = filenames.GetCount();
    if (nFiles > 0)
    {
        wxString filename = filenames[0];
        // Don't deal with shortcuts at present
#if 0 // def __WXMSW__
        wxString path, file, ext;
        wxFileName::SplitPath(filename, & path, & file, & ext);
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
