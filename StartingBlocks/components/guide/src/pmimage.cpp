/////////////////////////////////////////////////////////////////////////////
// Name:        pmimage.cpp
// Purpose:     Image document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmimage.cpp,v 1.12 2007/12/06 14:19:02 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/image.h"
#include "wx/file.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/wfstream.h"
#include "wx/statline.h"
#include "wx/valgen.h"
#include "wx/quantize.h"
#include "wx/effects.h"
#include "wx/filename.h"
#include "wx/dnd.h"
#include "wx/dcbuffer.h"
#include "wx/filesys.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmframe.h"

#include "guide/pmimage.h"
#include "guide/pmutils.h"
#include "guide/xpmwriter.h"

#include "guide/bitmaps/open.xpm"
#include "guide/bitmaps/copy.xpm"
#include "guide/bitmaps/paste.xpm"
#include "guide/bitmaps/save.xpm"
#include "guide/bitmaps/editimage.xpm"
#include "guide/bitmaps/switch.xpm"

static void pmDrawBorder(wxDC& dc, const wxRect& rect);

/*
 * pmImageNoteDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmImageNoteDocument, pmDocument)

int pmImageNoteDocument::sm_defaultImageType = wxBITMAP_TYPE_PNG;

pmImageNoteDocument::pmImageNoteDocument(const wxString& name):
	pmDocument(name)
{
    m_scaleToFit = FALSE;
    m_zoomLevel = 100;
    SetIconName(wxT("image"));
    SetTypeName(wxT("image-document"));
}

pmImageNoteDocument::~pmImageNoteDocument()
{
}

/// Clone the document.
pmDocument* pmImageNoteDocument::Clone()
{
    pmImageNoteDocument* doc = new pmImageNoteDocument(GetName());
    doc->CopyObject(*this);

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
        doc->m_originalFilename = wxEmptyString;
    }
    return doc;
}

/// Helper for Clone
void pmImageNoteDocument::CopyObject(const pmImageNoteDocument& doc)
{
    pmDocument::CopyObject(doc);
    m_scaleToFit = doc.m_scaleToFit;
    m_bitmap = doc.m_bitmap;
    m_icon = doc.m_icon;
}

// Init the document
bool pmImageNoteDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    // TODO
//    m_scaleToFit = wxGetApp().GetSettings().m_scaleImagesToFit;
    m_scaleToFit = FALSE;

    wxString ext;

    // If we're pasting from an existing image file, make sure we have
    // the correct extension.
    if (!m_originalFilename.IsEmpty())
    {
        ext = pmDetermineImageExtension(pmDetermineImageType(m_originalFilename));
    }

    if (ext.IsEmpty())
        ext = pmDetermineImageExtension(sm_defaultImageType);
    if (ext.IsEmpty())
        ext = wxT("png");

    wxString filename = GetProject()->GenerateDocumentFilename(_T("image"), ext);
    SetFilename(filename);
    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(TRUE);
    GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetPreviewFilename());

    if (GetUseFileNameAsTitle())
        SetName(filename);

    // Create the empty file to mark the fact we've allocated ourselves
    // this filename

    SetModified(TRUE);

    // If we're pasting, this may copy the original image to
    // our file.
    CopyOriginalFile();

    return TRUE;
}

// Remove the file from disk
bool pmImageNoteDocument::RemoveFile()
{
    if (GetOwnsFile())
        GetProject()->AppendToDeleteList(GetFullPath());

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
        GetProject()->AppendToDeleteList(GetPreviewFilename());

    return TRUE;
}

// Save document to file, if necessary.
bool pmImageNoteDocument::Save()
{
    if (m_filename.IsEmpty())
        return TRUE;

//    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Save"));

    if (!GetBitmap().Ok())
        return TRUE;

    wxString filename(GetFullPath());

    bool success = false;

    while (!success)
    {
        {
            success = DoSave(filename);
        }
        
        if (!success)
        {
            pmSaveFailureHandlingType handlingType = pmGetProjectManager().OnDocumentSaveFailure(this, filename);

            if (handlingType == pmSaveFailureContinue)
            {
                success = true;
            }
            else if (handlingType == pmSaveFailureRetry)
            {
                // Another time around the loop
            }
            else if (handlingType == pmSaveFailureCancel)
            {
                // fail
                return false;
            }
        }
    }

    SetModified(false);

    return success;
}

// Save document to file, if necessary.
bool pmImageNoteDocument::DoSave(const wxString& filename)
{
    wxBusyCursor wait;

    if (pmIsReadOnly(filename))
        pmNotifyReadOnly(GetProject(), filename);

    if (pmIsReadOnly(filename))
    {
        return false;
    }

    int imageType = pmDetermineImageType(filename);

    bool success = false;

    if (imageType == wxBITMAP_TYPE_XPM)
    {
        wxImage image = GetBitmap().ConvertToImage();
        wxXPMWriter xpmWriter;
        if (xpmWriter.WriteImage(image, filename))
            success = true;
    }
    else
    {
        wxImage image = GetBitmap().ConvertToImage();
        image.SetOption(wxT("quality"), 90);
        success = image.SaveFile(filename, (wxBitmapType) imageType);
    }

    return success;
}

// Load document from file, if necessary.
bool pmImageNoteDocument::Load()
{
    wxBusyCursor wait;

//    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Load"));
    if (m_filename.IsEmpty())
        return TRUE;

    wxString filename(GetFullPath());
    wxFileName fn(filename);
    fn.Normalize(wxPATH_NORM_TILDE|wxPATH_NORM_DOTS);
    filename = fn.GetFullPath();

    if (!wxFileExists(filename))
    {
        return TRUE;
    }

    int imageType = pmDetermineImageType(filename);

    bool success = false;

    if (imageType == wxBITMAP_TYPE_ICO)
        success = m_icon.LoadFile(filename, (wxBitmapType) imageType);
    else
        success = m_bitmap.LoadFile(filename, (wxBitmapType) imageType);
        // success = m_bitmap.LoadFile(filename, (wxBitmapType) wxBITMAP_TYPE_ANY);

    if (success)
    {
        SetModified(FALSE);
        SetLoaded(TRUE);
        if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
            MakePreview();
    }

    return success;
}

int pmImageNoteDocument::DetermineImageType(const wxString& filename) const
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
bool pmImageNoteDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant((long) m_zoomLevel, wxT("zoom-level")));

    return TRUE;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pmImageNoteDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pmDocument::RecogniseAttribute(attribute))
        return TRUE;

    wxString name(attribute.GetName());
    if (name == wxT("zoom-level"))
    {
        m_zoomLevel = attribute.GetLong();
        return TRUE;
    }

    return FALSE;
}

bool pmImageNoteDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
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
            return FALSE;
        }
        wxImage image;
        if (image.LoadFile(fullPath, (wxBitmapType) type))
        {
            width = image.GetWidth();
            height = image.GetHeight();
        }
        else
            return FALSE;
    }

    stream << _T("<center>\n");
    stream << _T("<img src=\"") ;

    if (pmGetProjectManager().GetExportFlags() & pmEXPORT_HTML_EXTERNAL)
    {
        stream << wxT("data:");
        stream << pmGetImageMimeType(DetermineImageType(fullPath));
        stream << wxT(";base64,");

        wxChar* data = pmEncodeImageBase64(fullPath);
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
    return TRUE;
}

// Clipboard operations
bool pmImageNoteDocument::ClipboardCopy()
{
    wxBusyCursor wait;
    if (m_bitmap.Ok() && !wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->SetData(new wxBitmapDataObject(m_bitmap)))
        {
            wxTheClipboard->Close();
            return TRUE;
        }
        else
            return FALSE;
    }
    return FALSE;
}

bool pmImageNoteDocument::ClipboardPaste()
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

                SetModified(TRUE);
#if 0
                wxImage image(m_bitmap);

                // TODO: configurable type for saving
                m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_BMP);
#endif

                pmImageNoteView* view = (pmImageNoteView*) GetView();
                if (view)
                {
                    view->TransferDataToView(this);
                    pmImageViewerWindow* imageViewerWindow = view->GetImageWindow();
                    if (imageViewerWindow)
                    {
                        imageViewerWindow->UpdateScrollbarSizes();
                        imageViewerWindow->Refresh(TRUE);
                    }
                }

                if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseImagePreviews")))
                    MakePreview(TRUE);

//                Save();

                return TRUE;
            }
        }
        else
            wxTheClipboard->Close();
    }
    return FALSE;
}

/// Get the preview image filename
wxString pmImageNoteDocument::GetPreviewFilename()
{
    wxString filename(GetFullPath());

    if (filename.IsEmpty())
        return wxEmptyString;

    pmStripExtension(filename);
    filename += wxT(".prv.jpg");

    return filename;
}

/// Make a preview image, only if it
/// doesn't exist unless force == TRUE
bool pmImageNoteDocument::MakePreview(bool force)
{
    if (GetFilename().IsEmpty())
        return FALSE;    

    wxString filename(GetFullPath());
    wxString previewFilename(GetPreviewFilename());
    if (wxFileExists(previewFilename) && !force)
    {
        wxLogNull nullLog;
        // Don't regenerate if the preview is up-to-date
        if (wxFileName(filename).GetModificationTime() <= wxFileName(previewFilename).GetModificationTime())
            return TRUE;
    }

#if 0
    if (!IsLoaded())
        Load();
#endif

    // Can't make a preview for an icon yet, only a bitmap
    if (!IsLoaded())
        Load();

    if (!IsLoaded() || !GetBitmap().Ok())
        return FALSE;

    wxImage image(GetBitmap().ConvertToImage());
    int width = image.GetWidth();
    int height = image.GetHeight();
    double scaleX = ((double)pmGetProjectManager().GetPreviewSize().x)/(double)width;
    double scaleY = ((double)pmGetProjectManager().GetPreviewSize().y)/(double)height;
    double scale = wxMin(scaleX, scaleY);
    if (scale > 1.0)
        scale = 1.0;

    image = image.Scale((int) (scale * image.GetWidth()), (int) (scale * image.GetHeight()));
    image.SetOption(wxT("quality"), 60);
    image.SaveFile(previewFilename, wxBITMAP_TYPE_JPEG);

    return TRUE;
}


/// Provide preview HTML code (to be inserted inside
/// e.g. a table)
wxString pmImageNoteDocument::GetPreviewHTML(const wxString& anchor)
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

    //wxString url = previewFilename; // pmNativePathToURL(previewFilename);
    wxString url = pmNativePathToURL(previewFilename);

    str << wxT("<a href=\"") << anchor << wxT("\"><img border=0 src=\"") << url << wxT("\"></a>\n");

    return str;
}

/*
 * Drop target so we can drop files on the shortcut.
 */

class pmImageNoteTarget: public wxFileDropTarget
{
public:
    pmImageNoteTarget(pmImageNoteView* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pmImageNoteView *m_pOwner;
};

/*
 * pmImageNoteView represents an image note
 */

IMPLEMENT_DYNAMIC_CLASS(pmImageNoteView, pmView)

BEGIN_EVENT_TABLE(pmImageNoteView, pmView)
    EVT_MENU(wxID_CUT, pmImageNoteView::OnCut)
    EVT_MENU(wxID_COPY, pmImageNoteView::OnCopy)
    EVT_MENU(wxID_PASTE, pmImageNoteView::OnPaste)
//    EVT_MENU(pmID_DOC_SCALE_TO_FIT, pmImageNoteView::OnScaleToFit)

    EVT_MENU(pmID_IMAGE_SAVE_TO, pmImageNoteView::OnSaveTo)
    EVT_MENU(pmID_IMAGE_EDIT, pmImageNoteView::OnEditImage)
    EVT_MENU(pmID_IMAGE_FULLSCREEN, pmImageNoteView::OnFullScreen)
    EVT_TEXT(pmID_IMAGE_ZOOM, pmImageNoteView::OnZoom)
    EVT_COMBOBOX(pmID_IMAGE_ZOOM, pmImageNoteView::OnZoom)

    EVT_UPDATE_UI(wxID_CUT, pmImageNoteView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, pmImageNoteView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, pmImageNoteView::OnUpdatePaste)
//    EVT_UPDATE_UI(pmID_DOC_SCALE_TO_FIT, pmImageNoteView::OnUpdateScaleToFit)

    EVT_UPDATE_UI(pmID_IMAGE_SAVE_TO, pmImageNoteView::OnUpdateSaveTo)
    EVT_UPDATE_UI(pmID_IMAGE_EDIT, pmImageNoteView::OnUpdateEditImage)
    EVT_UPDATE_UI(pmID_IMAGE_FULLSCREEN, pmImageNoteView::OnUpdateFullScreen)
    EVT_UPDATE_UI(pmID_IMAGE_ZOOM, pmImageNoteView::OnUpdateZoom)

END_EVENT_TABLE()

pmImageNoteView::pmImageNoteView():
  pmView(_T("Image"))
{
    m_imageWindow = NULL;
}

pmImageNoteView::~pmImageNoteView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmImageNoteView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pmImageViewerWindow* imageViewerWindow = GetImageWindow();
    imageViewerWindow->SetView(this);

    wxASSERT_MSG( (imageViewerWindow != (pmImageViewerWindow*) NULL), _T("Content window not found in Activate"));

    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();

    doc->Load();
    doc->SetModified(FALSE);

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->UpdateScrollbarSizes();

    TransferDataToView(doc);

    m_window->Show(TRUE);
    m_window->SetFocus();

    imageViewerWindow->Refresh();

    return TRUE ;
}

// Deactivate the view
bool pmImageNoteView::Deactivate(bool hideWindows)
{
    pmImageViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pmImageViewerWindow*) NULL), _T("Content window not found in Deactivate"));

    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();

    if (doc->IsModified())
    {
        doc->Save();
        doc->SetModified(FALSE);
    }
    doc->SetLoaded(FALSE);

    imageViewerWindow->ClearImageCache();
    imageViewerWindow->SetView((pmImageNoteView*) NULL);
    doc->SetBitmap(wxNullBitmap); // Destroys the old bitmap, to save memory

    if (hideWindows)
    {
        m_window->Show(FALSE);
    }

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmImageNoteView::TransferDataToDocument(pmDocument* doc)
{
#if 0
    pmImageViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pmImageViewerWindow*) NULL), _T("Content window not found in TransferDataToDocument"));
#endif
    // pmImageNoteDocument* imageDoc = (pmImageNoteDocument*) doc;

    // Nothing needs to be done for this

    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmImageNoteView::TransferDataToView(pmDocument* doc)
{
#if 0
    pmImageViewerWindow* imageViewerWindow = GetImageWindow();

    wxASSERT_MSG( (imageViewerWindow != (pmImageViewerWindow*) NULL), _T("Content window not found in TransferDataToView"));
#endif
    
    pmImageNoteDocument* imageDoc = (pmImageNoteDocument*) doc;

    pmImageViewContainerWindow* viewContainer = (pmImageViewContainerWindow*) GetWindow();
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
        wxComboBox* zoom = wxDynamicCast(m_toolBar->FindWindow(pmID_IMAGE_ZOOM), wxComboBox);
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

    return TRUE;
}

// Create the necessary windows for this view
bool pmImageNoteView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmImageNoteView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pmImageNoteView"));

    pmImageViewContainerWindow* viewContainer = new pmImageViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6), wxBORDER_NONE|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_window->Show(FALSE);
    wxSize toolBarSize = wxDefaultSize;
#ifdef __WXMAC__
    toolBarSize = wxSize(100, 22);
#endif
    m_toolBar = new wxBestToolBar(viewContainer, pmID_NOTES_TOOLBAR, wxDefaultPosition, toolBarSize,
         wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL /* wxTB_NODIVIDER */);
    InitToolBar(m_toolBar);
    viewContainer->SetView(this);

    m_imageWindow = new pmImageViewerWindow(viewContainer, -1, wxDefaultPosition,
        wxSize(100, 100), pmGetControlBorderStyle()|/*wxSUNKEN_BORDER|*/wxCLIP_CHILDREN);
    m_imageWindow->SetHelpText(_("Displays an image."));
    m_imageWindow->SetDropTarget(new pmImageNoteTarget(this));

    // TODO
//    m_toolBar->Show(wxGetApp().GetSettings().m_showDocToolBar);

    viewContainer->SetContainerClientWindow(m_imageWindow);

    return TRUE;
}

// Destroy the windows for this view
bool pmImageNoteView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = NULL;
    m_toolBar = NULL;
    m_imageWindow = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmImageNoteView::SetFocus()
{
    GetImageWindow()->SetFocus();
    return TRUE;
}

// Initialize the content-specific toolbar
void pmImageNoteView::InitToolBar(wxBestToolBar* toolBar)
{
    wxBitmap bitmaps[10];

    bitmaps[0] = wxBitmap( copy_xpm );
    bitmaps[1] = wxBitmap( paste_xpm );
    bitmaps[2] = wxBitmap( save_xpm );
    bitmaps[3] = wxBitmap( editimage_xpm );
    bitmaps[4] = wxBitmap( open_xpm );
    bitmaps[5] = wxBitmap( switch_xpm );

    toolBar->AddTool(pmID_IMPORT, wxEmptyString, bitmaps[4], wxNullBitmap, wxITEM_NORMAL, _("Import an image into this document."));
    toolBar->AddTool(pmID_IMAGE_SAVE_TO, wxEmptyString, bitmaps[2], wxNullBitmap, wxITEM_NORMAL, _("Save the image to a new location."));
    toolBar->AddSeparator();
    toolBar->AddTool(wxID_COPY, wxEmptyString, bitmaps[0], wxNullBitmap, wxITEM_NORMAL, _("Copy the image to the clipboard."));
    toolBar->AddTool(wxID_PASTE, wxEmptyString, bitmaps[1], wxNullBitmap, wxITEM_NORMAL, _("Paste an image from the clipboard."));
    toolBar->AddSeparator();
    toolBar->AddTool(pmID_DOCUMENT_PROPERTIES, wxEmptyString, bitmaps[5], wxNullBitmap, wxITEM_NORMAL, _("Show the image properties."));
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

    wxComboBox* zoom = new wxComboBox(toolBar, pmID_IMAGE_ZOOM, wxEmptyString, wxDefaultPosition,
        wxSize(80, -1), nCount, zoomStrings, wxCB_DROPDOWN);
    zoom->SetSelection(0);

    toolBar->AddControl(zoom);

    toolBar->Realize();
}

void pmImageNoteView::OnScaleToFit(wxCommandEvent& event)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    doc->SetScaleToFit(!doc->GetScaleToFit());

    pmImageViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(TRUE);
    }
}

void pmImageNoteView::OnSaveTo(wxCommandEvent& event)
{
    Export(GetWindow());
}

/// Export an image. This should probably be made virtual and
/// put in base class.
bool pmImageNoteView::Export(wxWindow* parent)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();

    wxString wildcard;

    wildcard = wxT("PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|JPEG files (*.jpg)|*.jp*|TIFF files (*.tif)|*.tif|BMP files (*.bmp)|*.bmp|XPM files (*.xpm)|*.xpm|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Export image file"), wxEmptyString, doc->GetFilename(),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString str(dialog.GetPath());

        int type = doc->DetermineImageType(str);
        if (type == -1)
        {
            wxMessageBox(_("Sorry, cannot save this type of image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
            return FALSE;
        }

        wxBusyCursor busy;

        if (doc->IsModified())
            doc->Save();

        // If same type, and old file exists, just copy.
        int oldType = doc->DetermineImageType(doc->GetFilename());
        if (oldType == type && wxFileExists(doc->GetFullPath()))
        {
            if (!wxCopyFile(doc->GetFullPath(), str))
            {
                wxMessageBox(_("Sorry, could not copy this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                return FALSE;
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
                    return FALSE;
                }                
            }
            else
            {
                wxMessageBox(_("Sorry, could not open this image file."), _("Image Export"), wxOK|wxICON_EXCLAMATION, parent);
                return FALSE;
            }
        }
    }
    return TRUE;
}

/// Edit in an external editor.
bool pmImageNoteView::EditExternally(wxWindow* parent)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    if (doc->IsModified())
        doc->Save();

    if (!doc->GetFilename().IsEmpty() && wxFileExists(doc->GetFullPath()))
    {
        wxFileName fn(doc->GetFullPath());
        fn.Normalize(wxPATH_NORM_TILDE|wxPATH_NORM_DOTS);
        wxString filename = fn.GetFullPath();
        return pmInvokeAppForFile(filename);
    }
    else
    {
        wxMessageBox(_("Sorry, could not edit this image file."), _("Edit Image"), wxOK|wxICON_EXCLAMATION, parent);
        return FALSE;
    }
    return TRUE;
}


void pmImageNoteView::OnEditImage(wxCommandEvent& event)
{
    EditExternally(GetWindow());
}

void pmImageNoteView::OnFullScreen(wxCommandEvent& event)
{
}

void pmImageNoteView::OnZoom(wxCommandEvent& event)
{
    if (!m_toolBar)
        return;
    if (!GetImageWindow())
        return;

    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    wxComboBox* zoom = wxDynamicCast(m_toolBar->FindWindow(pmID_IMAGE_ZOOM), wxComboBox);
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

void pmImageNoteView::OnUpdateSaveTo(wxUpdateUIEvent& event)
{
}

void pmImageNoteView::OnUpdateEditImage(wxUpdateUIEvent& event)
{
}

void pmImageNoteView::OnUpdateFullScreen(wxUpdateUIEvent& event)
{
}

void pmImageNoteView::OnUpdateZoom(wxUpdateUIEvent& event)
{
}

void pmImageNoteView::Copy()
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    doc->ClipboardCopy();
}

void pmImageNoteView::Paste()
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    doc->ClipboardPaste();
}


void pmImageNoteView::OnCut(wxCommandEvent& event)
{
    // No meaning for cut in this context
}

void pmImageNoteView::OnCopy(wxCommandEvent& event)
{
    Copy();
}

void pmImageNoteView::OnPaste(wxCommandEvent& event)
{
    Paste();
}

void pmImageNoteView::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable( FALSE ); // Bitmap window
}

void pmImageNoteView::OnUpdateCopy(wxUpdateUIEvent& event)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    event.Enable( doc->GetBitmap().Ok() );
}

void pmImageNoteView::OnUpdatePaste(wxUpdateUIEvent& event)
{
#ifdef __WXGTK__
    // wxGTK doesn't like frequent clipboard access
    event.Enable(true);
#else
    bool enable = FALSE;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            enable = TRUE ;
        }
        wxTheClipboard->Close();
    }

    event.Enable( enable );
#endif
}

void pmImageNoteView::OnUpdateScaleToFit(wxUpdateUIEvent& event)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    event.Enable( TRUE );
    event.Check( doc->GetScaleToFit() );
}

// Import, prompting for a file to import.
bool pmImageNoteView::Import(wxWindow* parent)
{
    wxString wildcard;

    wildcard = wxT("PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|JPEG files (*.jpg)|*.jp*|TIFF files (*.tif)|*.tif|BMP files (*.bmp)|*.bmp|XPM files (*.xpm)|*.xpm");
    // ICO files tend to crash wxWidgets on Unix
#if 1 // def __WXMSW__
    wildcard += wxT("|ICO files (*.ico)|*.ico");
#endif
    wildcard += wxT("|All files (*.*)|*.*");
    wxString projectPath = wxPathOnly(GetDocument()->GetProject()->GetFilename());

    wxFileDialog dialog(parent, _("Import image file"), projectPath, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        return ImportImage(parent, dialog.GetPath());
    }

    return FALSE;
}

/// Import the specified file
bool pmImageNoteView::ImportImage(wxWindow* parent, const wxString& filename)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    int type = doc->DetermineImageType(filename);
    if (type == -1)
    {
        wxMessageBox(_("Sorry, cannot open this type of image file."), _("Image Import"), wxOK|wxICON_EXCLAMATION, parent);
        return FALSE;
    }
    bool copyImage = FALSE;
    wxString msg;
    msg.Printf(_("Importing %s.\nTake a copy of this image (Yes), or link to it (No)?\nIf you link, the original file will be preserved\neven if you delete this document."), filename.c_str());
    int ans = wxMessageBox(msg, _("Image Import"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxYES)
        copyImage = TRUE;
    else if (ans == wxNO)
        copyImage = FALSE;
    else
        return FALSE;
    
    // Delete the original filename
    if (wxFileExists(doc->GetFullPath()) && doc->GetOwnsFile())
    {
        wxString msg;
        wxString f(doc->GetFilename());
        msg.Printf(_("Remove existing file for this document, %s?"), f.c_str());
        if (wxYES == wxMessageBox(msg, _("Image Import"), wxYES|wxCANCEL|wxICON_QUESTION, parent))
            wxRemoveFile(doc->GetFullPath());
        else
            return FALSE;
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
            return FALSE;
        }
        doc->SetOwnsFile(TRUE);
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
        
        doc->SetOwnsFile(FALSE);
    }
    
    doc->SetFilename(imageFilename);
    
    doc->GetProject()->SetModified(TRUE);
    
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
    pmImageViewerWindow* imageViewerWindow = GetImageWindow();
    if (imageViewerWindow)
    {
        imageViewerWindow->UpdateScrollbarSizes();
        imageViewerWindow->Refresh(TRUE);
    }

    return TRUE;        
}

// Show the image properties.
bool pmImageNoteView::ShowProperties(wxWindow* parent)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();
    if (!doc->GetBitmap().Ok() && !doc->GetIcon().Ok())
    {
        wxMessageBox(_("The properties can only be shown when a valid image has been imported or pasted."), _("Image Properties"), wxICON_EXCLAMATION|wxOK, parent);
        return FALSE;
    }

    pmImageData imageData;
    imageData.m_useFileNameAsTitle = doc->GetUseFileNameAsTitle();

    imageData.m_type = pmDetermineImageType(doc->GetFilename());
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

    pmImagePropertiesDialog dialog(imageData, parent,
        -1, _("Image properties"), wxDefaultPosition,
        wxDefaultSize);

    if (dialog.ShowModal() == wxID_OK)
    {
        // See what's changed
        pmImageData newImageData = dialog.GetImageData();

        // If the name and type contradict, then the filename extension
        // overrides the selected type. Otherwise we can end up
        // with a crash.
        int fileType = pmDetermineImageType(newImageData.m_filename);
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
                bool renameFile = TRUE;
                wxString newFile(doc->GetProject()->GetFullPath(newImageData.m_filename));

                // Check for an existing file of this name, and maybe delete it
                if (wxFileExists(newFile))
                {
                    wxString msg;
                    msg.Printf(_("Overwrite existing file %s?"), (const wxChar*) newFile);
                    if (wxNO == wxMessageBox(msg, _("File rename"),
                        wxYES_NO|wxICON_QUESTION, parent))
                        renameFile = FALSE;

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
                        doc->GetView()->OnChangeTitle(newImageData.m_filename);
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
                    doc->GetProject()->SetModified(TRUE);
                }
            }
        }
        if (imageData.m_type != wxBITMAP_TYPE_ICO && (newImageData.m_width != imageData.m_width || newImageData.m_height != imageData.m_height))
        {
            // Resize the image
            wxImage image(doc->GetBitmap().ConvertToImage());
            image.Rescale(newImageData.m_width, newImageData.m_height, wxIMAGE_QUALITY_HIGH);

            doc->GetBitmap() = wxBitmap(image);
            pmImageViewerWindow* imageViewerWindow = GetImageWindow();
            if (imageViewerWindow)
            {
                imageViewerWindow->UpdateScrollbarSizes();
                imageViewerWindow->Refresh(TRUE);
            }
            doc->SetModified(TRUE);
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

                bool success = FALSE;
                wxString currentFilename = newImageData.m_filename;
                pmStripExtension(currentFilename);
                currentFilename << wxT(".") << ext;
                wxString fullPath = doc->GetProject()->GetFullPath(currentFilename);

                if (newImageData.m_type == wxBITMAP_TYPE_XPM)
                {
                    wxImage image = doc->GetBitmap().ConvertToImage();
                    wxXPMWriter xpmWriter;
                    if (xpmWriter.WriteImage(image, fullPath))
                        success = TRUE;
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
                    doc->SetModified(FALSE);
                    doc->GetProject()->SetModified(TRUE);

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
            doc->GetProject()->SetModified(TRUE);
            this->RefreshHeader();
            this->RefreshTitle();
        }
        TransferDataToView(doc);

        return TRUE;
    }
    else
        return FALSE;
}

/// Called by e.g. the title edit control when editing is done.
/// This function changes the title in the document, view, and tree control.
bool pmImageNoteView::OnChangeTitle(const wxString& title)
{
    pmImageNoteDocument* doc = (pmImageNoteDocument*) GetDocument();

    if (doc)
    {
        if (doc->GetName() == title)
        {
            return TRUE;
        }
        
        if(doc->GetUseFileNameAsTitle())
        {
            wxString oldFilename = doc->GetFullPath();
            wxString newFilename = doc->GetProject()->GetFullPath(title);

            int oldType = pmDetermineImageType(oldFilename);
            int newType = pmDetermineImageType(newFilename);
            if (oldType != newType)
            {
                wxMessageBox(_("Please change the image type using the Properties dialog."), _("Image title change"), wxICON_EXCLAMATION|wxOK);
                return FALSE;
            }

            if (oldFilename != newFilename)
            {
                if (wxFileExists(newFilename))
                {
                    wxMessageBox(_("Sorry, this filename already exists."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                    return FALSE;
                }
                if (wxFileExists(oldFilename))
                {
                    if (!wxRenameFile(oldFilename, newFilename))
                    {
                        wxMessageBox(_("Sorry, could not rename file."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                        return FALSE;
                    }
                }
                doc->SetFilename(title);
            }
        }
        
        doc->SetName(title, TRUE);
        doc->GetProject()->SetModified(TRUE);        
        
        RefreshHeader();
        RefreshTitle();    
        
        wxString previewFile = doc->GetPreviewFilename();
        if (wxFileExists(previewFile))
            wxRemoveFile(previewFile);
        if (doc)
            TransferDataToView(doc);
        return TRUE;
    }
    else
        return FALSE;
}

/*
 * pmImageViewerWindow
 */

IMPLEMENT_CLASS(pmImageViewerWindow, wxScrolledWindow)

BEGIN_EVENT_TABLE(pmImageViewerWindow, wxScrolledWindow)
    EVT_CHAR            (pmImageViewerWindow::OnChar)
    EVT_PAINT           (pmImageViewerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pmImageViewerWindow::OnEraseBackground)
    EVT_SIZE            (pmImageViewerWindow::OnSize)
    EVT_LEFT_DOWN       (pmImageViewerWindow::OnLeftClick)
END_EVENT_TABLE()

pmImageViewerWindow::pmImageViewerWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxScrolledWindow(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL|wxFULL_REPAINT_ON_RESIZE)
{
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    m_view = NULL;
}

void pmImageViewerWindow::OnChar(wxKeyEvent& event)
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

void pmImageViewerWindow::OnLeftClick(wxMouseEvent& event)
{
    SetFocus();
}

void pmImageViewerWindow::OnSize(wxSizeEvent& event)
{
    // wxScrolledWindow::OnSize(event);
    event.Skip();
}

void pmImageViewerWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this);

    wxRect rect;
    GetPictureRect(rect);
    EraseBackground(rect, dc);

    PrepareDC(dc);

    if (!m_view)
        return;

    pmImageNoteDocument* doc = (pmImageNoteDocument*) m_view->GetDocument();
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
        pmDrawBorder(dc, borderRect);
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
            pmDrawBorder(dc, borderRect);
#else
            wxEffects effects;
            effects.DrawSunkenEdge(dc, borderRect);            
#endif            
            dc.DrawBitmap(m_cachedBitmap, bitmapRect.x, bitmapRect.y, true);
        }
    }
}

void pmImageViewerWindow::ClearImageCache()
{
    m_cachedBitmap = wxNullBitmap;
}

bool pmImageViewerWindow::GetPictureRect(wxRect& rect) const
{
    if (!m_view)
        return FALSE;

    pmImageNoteDocument* doc = (pmImageNoteDocument*) m_view->GetDocument();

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

void pmImageViewerWindow::UpdateScrollbarSizes()
{
    if (!m_view)
        return ;

    pmImageNoteDocument* doc = (pmImageNoteDocument*) m_view->GetDocument();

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

void pmImageViewerWindow::OnEraseBackground(wxEraseEvent& event)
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

void pmImageViewerWindow::EraseBackground(const wxRect& exceptRect, wxDC& dc)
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
 * pmImageNoteTemplate class
 *
 */

IMPLEMENT_CLASS(pmImageNoteTemplate, pmDocumentTemplate)

pmImageNoteTemplate::pmImageNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, TRUE)
{
}

bool pmImageNoteTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            canPaste = TRUE;
        }
        wxTheClipboard->Close();
    }
    return canPaste;
}

pmDocument* pmImageNoteTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP))
        {
            wxTheClipboard->Close();

            doc = CreateDocument();
            doc->SetName(_("Untitled"));
            pmImageNoteDocument* imageDoc = (pmImageNoteDocument*) doc;

            imageDoc->ClipboardPaste();
        }
        else
            wxTheClipboard->Close();
    }
    return doc;
}

// See if ext applies to this kind of document, and if so, create
// a new document of the appropriate type.
pmDocument* pmImageNoteTemplate::CreateDocumentForExtension(const wxString& ext)
{
    if ((ext.CmpNoCase(wxT("BMP")) == 0) ||
        (ext.CmpNoCase(wxT("JPG")) == 0) ||
        (ext.CmpNoCase(wxT("PNG")) == 0) ||
        (ext.CmpNoCase(wxT("GIF")) == 0) ||
        (ext.CmpNoCase(wxT("ICO")) == 0) ||
        (ext.CmpNoCase(wxT("TIF"))))
    {
        return new pmImageNoteDocument;
    }
    else
        return (pmDocument*) NULL;
}

/*
 * Image view container window.
 */

IMPLEMENT_CLASS(pmImageViewContainerWindow, pmViewContainerWindow)

BEGIN_EVENT_TABLE(pmImageViewContainerWindow, pmViewContainerWindow)
    EVT_SIZE(pmImageViewContainerWindow::OnSize)
END_EVENT_TABLE()

pmImageViewContainerWindow::pmImageViewContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  pmViewContainerWindow(parent, id, pos, size, style)
{
    m_statusWindow = new wxStatusBarGeneric(this, -1);
    m_statusWindow->SetFieldsCount(1);
}

pmImageViewContainerWindow::~pmImageViewContainerWindow()
{
    delete m_statusWindow;
}

void pmImageViewContainerWindow::OnSize(wxSizeEvent& event)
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
 * pmImageData
 *
 */
 
// Default constructor.
pmImageData::pmImageData()
{
    m_title = wxEmptyString;
    m_filename = wxEmptyString;
    m_type = 0;
    m_depth = 0;
    m_width = 0;
    m_height = 0;
    m_keepAspectRatio = TRUE;
    m_useFileNameAsTitle = false;
}

/// Equality operator.
bool pmImageData::operator== (const pmImageData& data)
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
void pmImageData::Copy(const pmImageData& data)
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
 * pmImagePropertiesDialog
 *
 */

IMPLEMENT_CLASS(pmImagePropertiesDialog, wxDialog)

BEGIN_EVENT_TABLE(pmImagePropertiesDialog, wxDialog)
    EVT_TEXT(pmIMAGE_PROPERTIES_WIDTH, pmImagePropertiesDialog::OnChangeWidth)
    EVT_TEXT(pmIMAGE_PROPERTIES_HEIGHT, pmImagePropertiesDialog::OnChangeHeight)
    EVT_TEXT(pmIMAGE_PROPERTIES_FILENAME, pmImagePropertiesDialog::OnChangeFilename)
    EVT_BUTTON(wxID_HELP, pmImagePropertiesDialog::OnHelp)
    EVT_CHOICE(pmIMAGE_PROPERTIES_TYPE, pmImagePropertiesDialog::OnSelType)
    EVT_BUTTON(pmIMAGE_PROPERTIES_CHOOSE_FILENAME, pmImagePropertiesDialog::OnChooseImage)
    EVT_BUTTON(wxID_OK, pmImagePropertiesDialog::OnOK)
END_EVENT_TABLE()
 
/// Constructor.
pmImagePropertiesDialog::pmImagePropertiesDialog(const pmImageData& imageData, wxWindow *parent,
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
pmImagePropertiesDialog::~pmImagePropertiesDialog()
{
}

/// Creates the controls.
void pmImagePropertiesDialog::CreateControls()
{
    wxWindow* parent = this;

    wxString documentName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);
    wxString label(wxString::Format(_("Image %s properties"), (const wxChar*) documentName));

/// BEGIN GENERATED CODE
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, label, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( 5, 5, 0, wxALIGN_CENTRE, 5 );

    wxStaticText *item3 = new wxStaticText( parent, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item3, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item4 = new wxTextCtrl( parent, pmIMAGE_PROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxSize(310,-1), wxTE_READONLY );
    item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item5 = new wxStaticText( parent, wxID_STATIC, _("&Filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item5, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxBoxSizer *item6 = new wxBoxSizer( wxHORIZONTAL );

    wxTextCtrl *item7 = new wxTextCtrl( parent, pmIMAGE_PROPERTIES_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(80,-1), 0 );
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
    wxChoice *item13 = new wxChoice( parent, pmIMAGE_PROPERTIES_TYPE, wxDefaultPosition, wxSize(70,-1), 0, strs13, 0 );
    item11->Add( item13, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item10->Add( item11, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item14 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item15 = new wxStaticText( parent, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    item14->Add( item15, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item16 = new wxTextCtrl( parent, pmIMAGE_PROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item14->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item14, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL, 5 );

    wxStaticText *item17 = new wxStaticText( parent, wxID_STATIC, _("X"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->Add( item17, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item18 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item19 = new wxStaticText( parent, wxID_STATIC, _("Heigh&t:"), wxDefaultPosition, wxDefaultSize, 0 );
    item18->Add( item19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item20 = new wxTextCtrl( parent, pmIMAGE_PROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxSize(50,-1), 0 );
    item18->Add( item20, 0, wxALIGN_CENTRE|wxALL, 5 );

    item10->Add( item18, 0, wxALIGN_CENTRE, 5 );

    wxCheckBox *item21 = new wxCheckBox( parent, pmIMAGE_PROPERTIES_ASPECT_RATIO, _("&Keep aspect ratio"), wxDefaultPosition, wxDefaultSize, 0 );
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

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( item0 );
    item0->Fit( parent );
    item0->SetSizeHints( parent );

    // Set validators
    FindWindow(pmIMAGE_PROPERTIES_TITLE)->SetValidator(wxGenericValidator(& m_imageData.m_title));
    FindWindow(pmIMAGE_PROPERTIES_FILENAME)->SetValidator(wxGenericValidator(& m_imageData.m_filename));
    FindWindow(pmIMAGE_PROPERTIES_WIDTH)->SetValidator(wxGenericValidator(& m_imageData.m_width));
    FindWindow(pmIMAGE_PROPERTIES_HEIGHT)->SetValidator(wxGenericValidator(& m_imageData.m_height));
    FindWindow(pmIMAGE_PROPERTIES_ASPECT_RATIO)->SetValidator(wxGenericValidator(& m_imageData.m_keepAspectRatio));
    
    // Initialise controls
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_TYPE), wxChoice);
    size_t i;
    for (i = 0; i < m_imageTypesStr.GetCount(); i++)
        typeCtrl->Append(m_imageTypesStr[i]);

    // Set help text
    FindWindow(pmIMAGE_PROPERTIES_TITLE)->SetHelpText(_("Edit the image title here."));
    FindWindow(pmIMAGE_PROPERTIES_FILENAME)->SetHelpText(_("Shows the image filename."));
    FindWindow(pmIMAGE_PROPERTIES_WIDTH)->SetHelpText(_("Edit the image width here."));
    FindWindow(pmIMAGE_PROPERTIES_HEIGHT)->SetHelpText(_("Edit the image height here."));
    FindWindow(pmIMAGE_PROPERTIES_ASPECT_RATIO)->SetHelpText(_("Check to keep the original aspect ratio."));
    FindWindow(pmIMAGE_PROPERTIES_TYPE)->SetHelpText(_("Use this to change the image type. Use with caution!"));
//    FindWindow(pmIMAGE_PROPERTIES_CHOOSE_FILENAME)->SetHelpText(_("Click to browse for a new filename."));
}
    
/// Transfer data to the window.
bool pmImagePropertiesDialog::TransferDataToWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = GetImageName(m_imageData.m_type);
    if (!typeStr.IsEmpty() && typeCtrl->FindString(typeStr) > -1)
        typeCtrl->SetStringSelection(typeStr);

    return wxDialog::TransferDataToWindow();
}

/// Transfer data from the window.
bool pmImagePropertiesDialog::TransferDataFromWindow()
{
    wxChoice* typeCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_TYPE), wxChoice);

    wxString typeStr = typeCtrl->GetStringSelection();
    m_imageData.m_type = GetImageType(typeStr);

    return wxDialog::TransferDataFromWindow();
}

static bool g_inFunction = FALSE;

/// Handles width text change.
void pmImagePropertiesDialog::OnChangeWidth(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = TRUE;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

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

    g_inFunction = FALSE;
}

/// Handles height text change.
void pmImagePropertiesDialog::OnChangeHeight(wxCommandEvent& event)
{
    if (g_inFunction)
        return;

    g_inFunction = TRUE;

    wxTextCtrl* widthCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_WIDTH), wxTextCtrl);
    wxTextCtrl* heightCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_HEIGHT), wxTextCtrl);
    wxCheckBox* aspectCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_ASPECT_RATIO), wxCheckBox);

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

    g_inFunction = FALSE;
}

/// Handles filename text change
void pmImagePropertiesDialog::OnChangeFilename(wxCommandEvent& event)
{
    wxTextCtrl* titleCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_TITLE), wxTextCtrl);
    wxTextCtrl* filenameCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_FILENAME), wxTextCtrl);

    if (m_imageData.m_useFileNameAsTitle && titleCtrl && filenameCtrl)
    {
        titleCtrl->SetValue(filenameCtrl->GetValue());
    }
}


/// Handles OK command.
void pmImagePropertiesDialog::OnOK(wxCommandEvent& event)
{
    wxTextCtrl* filenameCtrl = wxDynamicCast(FindWindow(pmIMAGE_PROPERTIES_FILENAME), wxTextCtrl);
    wxString filename = filenameCtrl->GetValue();
    if (filename.IsEmpty() || pmDetermineImageType(filename) == -1)
    {
        wxMessageBox(_("Please choose a valid image filename."), _("Image properties"),
            wxOK|wxICON_EXCLAMATION);
        return;
    }
    event.Skip();
}

/// Handles file type command.
void pmImagePropertiesDialog::OnSelType(wxCommandEvent& event)
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(pmIMAGE_PROPERTIES_FILENAME);

    wxString value = textCtrl->GetValue();
    wxString ext = m_imageTypesStr[event.GetSelection()];
    ext.MakeLower();

    if (!value.IsEmpty())
    {
        pmStripExtension(value);
        value += wxT(".");
        value += ext;

        textCtrl->SetValue(value);
    }
}

/// Handles Choose command.
void pmImagePropertiesDialog::OnChooseImage(wxCommandEvent& event)
{
    // This not active yet. The problem is that we don't know
    // the document or project in order to put back a relative
    // filename.
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(pmIMAGE_PROPERTIES_FILENAME);
    wxString value = textCtrl->GetValue();
    wxString wildcard;

    wildcard = _("All files (*.*)|*.*");

    wxFileDialog dialog(this, _("Choose image filename"), wxPathOnly(value), wxFileNameFromPath(value),
        wildcard, wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString str(dialog.GetPath());
        textCtrl->SetValue(str);
    }
}

/// String/image type conversion.
wxString pmImagePropertiesDialog::GetImageName(int imageType)
{
    int index = m_imageTypesInt.Index(imageType);
    if (index != wxNOT_FOUND)
        return m_imageTypesStr[index];
    else
        return wxEmptyString;
}

/// String/image type conversion.
int pmImagePropertiesDialog::GetImageType(const wxString& name)
{
    int index = m_imageTypesStr.Index(name);
    if (index != wxNOT_FOUND)
        return m_imageTypesInt[index];
    else
        return -1;
}

/// String/image type conversion.
void pmImagePropertiesDialog::AddImageType(const wxString& name, int imageType)
{
    m_imageTypesStr.Add(name);
    m_imageTypesInt.Add(imageType);
}

/// Handles Help command.
void pmImagePropertiesDialog::OnHelp(wxCommandEvent& event)
{
    wxString documentName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);

    pmGetProjectManager().OnHelp(wxString::Format(_("Image %s properties dialog"), (const wxChar*) documentName), this);
}

/// Drop a file on the image window
bool pmImageNoteTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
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
    return TRUE;
}

void pmDrawBorder(wxDC& dc, const wxRect& rect)
{
    //dc.SetPen(*wxWHITE_PEN);
    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(rect);
}
