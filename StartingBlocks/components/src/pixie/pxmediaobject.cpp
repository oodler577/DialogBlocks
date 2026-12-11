/////////////////////////////////////////////////////////////////////////////
// Name:        pxmediaobject.cpp
// Purpose:     Media object such as audio file, video file, PDF
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-08
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/dnd.h"
#include "wx/statline.h"
#include "wx/filename.h"

#include "fileutils/fileutils.h"
#include "imageutils/imageblock.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxmediaobject.h"

#include "variantutils/variantutils.h"

IMPLEMENT_CLASS(pxMediaObjectDocumentData, pxFileDocumentData)

/*
 * Drop target so we can drop files on the shortcut.
 */

class pxMediaObjectTarget: public wxFileDropTarget
{
public:
    pxMediaObjectTarget(pxMediaObjectPanel* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pxMediaObjectPanel *m_pOwner;
};

/*
 * pxMediaObjectDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxMediaObjectDocument, pxFileDocument)

pxMediaObjectDocument::pxMediaObjectDocument(const wxString& name, const wxString& descr):
	pxFileDocument(name, descr)
{
    SetIconName(wxT("mediaobject"));
    SetTypeName(wxT("mediaobject-document"));
}

pxMediaObjectDocument::~pxMediaObjectDocument()
{
}

// Clone the document
pxDocument* pxMediaObjectDocument::Clone(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxMediaObjectDocument* doc = new pxMediaObjectDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->GetProperties()->m_description = GetProperties()->m_description;
    doc->GetProperties()->m_dataFilename = GetProperties()->m_dataFilename;
    
    if (GetUsingMemoryStorage())
    {
        wxString tempFilename = wxFileName::CreateTempFileName(wxT("mediadata"));
        wxCopyFile(GetProperties()->GetObjectId(), tempFilename);
        doc->SetUsingMemoryStorage(true);
        doc->SetObjectId(tempFilename);
    }
    else
        doc->GetProperties()->m_objectId = doc->GenerateFileId();

    doc->GetProperties()->m_mimeType = GetProperties()->m_mimeType;
    doc->GetProperties()->m_dataSize = GetProperties()->m_dataSize;

    bool needsProject = (GetProject() == NULL);
    if (needsProject)
        SetProject(project);

    // Copy the file data to the new document
    if (!GetUsingMemoryStorage())
        CopyData(*doc);

    if (needsProject)
        SetProject(NULL);

    return doc;
}

// Clone the document to memory (optional). Must be implemented if the data is usually project-dependent.
pxDocument* pxMediaObjectDocument::CloneToMemory(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxMediaObjectDocument* doc = new pxMediaObjectDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);

    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->GetProperties()->m_description = GetProperties()->m_description;
    doc->GetProperties()->m_dataFilename = GetProperties()->m_dataFilename;
    //doc->m_objectId = doc->GenerateFileId();
    doc->GetProperties()->m_mimeType = GetProperties()->m_mimeType;
    doc->GetProperties()->m_dataSize = GetProperties()->m_dataSize;

    bool needsProject = (GetProject() == NULL);
    if (needsProject)
        SetProject(project);

    // Copy the file data to the new document
    CopyDataToMemory(*doc);

    if (needsProject)
        SetProject(NULL);

    return doc;
}

// Init the document
bool pxMediaObjectDocument::CreateNewDocument(int flags, pxDocumentData* data)
{
    pxMediaObjectDocumentData* mediaData = wxDynamicCast(data, pxMediaObjectDocumentData);
    if (mediaData)
    {
        if (mediaData->m_sourceFilename.IsEmpty() || !wxFileExists(mediaData->m_sourceFilename))
            return false;
        
        // Prompt for title and file
        if (!pxDocument::CreateNewDocument(flags, data))
            return false;

        // Prompt for title if necessary
        //if (!pxDocument::NewDocumentPrompt(wxTheApp->GetTopWindow(), flags, data))
        //    return false;

        Save(pxSAVE_QUIET);

        if (!CreateFromFile(mediaData->m_sourceFilename))
            return false;

        return true;
    }
    else
    {
        // Prompt for title and file
        if (!pxDocument::CreateNewDocument(flags, data))
            return false;
    }

    return true;
}

// Shows a new document prompt.
bool pxMediaObjectDocument::NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data)
{
    if (flags & pxNEW_DOCUMENT_QUIET)
        return true;

    // Can prompt for title _and_ document-specific information.
    if (flags & pxNEW_DOCUMENT_PROMPT_TITLE)
    {
        if (!pxDocument::NewDocumentPrompt(parent, flags, data))
            return false;
    }

    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    wxString filename = wxEmptyString;
    wxString path = GetProject()->GetProjectFolder();
    wxString wildcard = _T("All files (*)|*") ;
    
    wxFileDialog dialog(parent,
        _("Choose an existing file"),
        path, filename ,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString fullPath = dialog.GetPath();

        if (!CreateFromFile(fullPath))
            return false;
    }
    else
        return false;    
    
    return true;
}

/// Create silently from given filename
bool pxMediaObjectDocument::CreateFromFile(const wxString& filename)
{
    if (wxFileExists(filename))
    {
        GetProperties()->m_dataFilename = wxT("media/") + wxFileNameFromPath(filename);
        GetProperties()->m_objectId = GenerateFileId();
        GetProperties()->m_mimeType = GetMediaTypeForFile(filename);

        return LoadFromFile(filename, GetProject());
    }
    else
        return false;
}

// Save to stream
bool pxMediaObjectDocument::SaveStream(wxOutputStream& stream)
{
    return pxFileDocument::SaveStream(stream);
}

// Load from stream
bool pxMediaObjectDocument::LoadStream(wxInputStream& stream)
{
    return pxFileDocument::LoadStream(stream);
}

bool pxMediaObjectDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    return pxFileDocument::EnumerateAttributes(attributes);
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxMediaObjectDocument::RecogniseAttribute(const wxVariant& attribute)
{
    return pxFileDocument::RecogniseAttribute(attribute);
}

long pxMediaObjectDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    return pxFileDocument::SearchContent(str, searchFrom, flags);
}

bool pxMediaObjectDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    return pxFileDocument::GenerateHTMLBody(stream, styleSheet, localFile);
}


/*
 * pxMediaObjectView represents a shortcut file note view
 */

IMPLEMENT_DYNAMIC_CLASS(pxMediaObjectView, pxView)

BEGIN_EVENT_TABLE(pxMediaObjectView, pxView)
END_EVENT_TABLE()

pxMediaObjectView::pxMediaObjectView():
  pxView(wxT("Media Object"))
{
    m_mediaPanel = NULL;
}

pxMediaObjectView::~pxMediaObjectView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxMediaObjectView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pxMediaObjectDocument* doc = (pxMediaObjectDocument*) GetDocument();

    doc->Load();

    m_mediaPanel->Associate(doc);
    m_mediaPanel->TransferDataToView(this);

    doc->SetModified(false);

    m_window->Show(true);

    return true ;
}

// Deactivate the view
bool pxMediaObjectView::Deactivate(int flags)
{
    if (!pxView::Deactivate(flags))
        return false;

    m_mediaPanel->Associate(NULL);

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxMediaObjectView::TransferDataToDocument(pxDocument* doc)
{
    return m_mediaPanel->TransferDataToDocument(this);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxMediaObjectView::TransferDataToView(pxDocument* doc)
{
    return m_mediaPanel->TransferDataToView(this);
}

// Create the necessary windows for this view
bool pxMediaObjectView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pxMediaObjectView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_mediaPanel = new pxMediaObjectPanel(m_window, -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
    m_mediaPanel->SetDropTarget(new pxMediaObjectTarget(m_mediaPanel));

    if (pxGetProjectManager().SupportsTags(NULL))
    {
        // There's no toolbar, so make sure there's a simulated tag button
        viewContainer->CreateHeader(pxHEADER_OPTION_SHOW_TAG_BUTTON);
    }

    // TODO
#if 0
    m_mediaPanel->GetLocationCtrl()->SetDropTarget(new pxMediaObjectTarget(m_mediaPanel));
    m_mediaPanel->GetDescriptionCtrl()->SetDropTarget(new pxMediaObjectTarget(m_mediaPanel));
#endif

    viewContainer->SetContainerClientWindow(m_mediaPanel);
    viewContainer->SetView(this);

    m_mediaPanel->SetView(this);

    return true;
}

// Destroy the windows for this view
bool pxMediaObjectView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_mediaPanel = NULL;
    return true;
}

// Set the focus to the main content window
bool pxMediaObjectView::SetFocus()
{
    // TODO
    // m_urlTextCtrl->SetFocus();
    return true;
}

// Called when the view's appearance has been changed and needs refreshing
void pxMediaObjectView::RefreshAppearance()
{
    pxView::RefreshAppearance();

    // TODO
#if 0
    wxTextCtrl* textCtrl = m_mediaPanel->GetDescriptionCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
#endif
}

// Finish any editing so that it's safe to change the underlying data
bool pxMediaObjectView::FinishEditing()
{
    return true;
}

bool pxMediaObjectTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    size_t nFiles = filenames.GetCount();
    if (nFiles > 0)
    {
        wxString filename = filenames[0];
#ifdef __WXMSW__
        wxString path, file, ext;
        wxFileName::SplitPath(filename, & path, & file, & ext);
        if (ext.Lower() == wxT("lnk"))
        {
            wxString linkedFilename = pxGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif

        // TODO
        // m_pOwner->GetLocationCtrl()->SetValue(filename);
    }
    return true;
}



/*
 * pxMediaObjectPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxMediaObjectPanel, wxPanel )


/*
 * pxMediaObjectPanel event table definition
 */

BEGIN_EVENT_TABLE( pxMediaObjectPanel, wxPanel )

////@begin pxMediaObjectPanel event table entries
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_FILENAME, pxMediaObjectPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_MIMETYPE, pxMediaObjectPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_IMPORT, pxMediaObjectPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_DESCRIPTION, pxMediaObjectPanel::OnMediaObjectUpdateEnableIfWritable )
////@end pxMediaObjectPanel event table entries

END_EVENT_TABLE()


/*
 * pxMediaObjectPanel constructors
 */

pxMediaObjectPanel::pxMediaObjectPanel()
{
    Init();
}

pxMediaObjectPanel::pxMediaObjectPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * pxMediaObjectPanel creator
 */

bool pxMediaObjectPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    return true;
}


/*
 * pxMediaObjectPanel destructor
 */

pxMediaObjectPanel::~pxMediaObjectPanel()
{
////@begin pxMediaObjectPanel destruction
////@end pxMediaObjectPanel destruction
}


/*
 * Member initialisation
 */

void pxMediaObjectPanel::Init()
{
    m_document = NULL;
    m_view = NULL;

////@begin pxMediaObjectPanel member initialisation
    m_filenameCtrl = NULL;
    m_mimeTypeCtrl = NULL;
    m_descriptionCtrl = NULL;
////@end pxMediaObjectPanel member initialisation
}


/*
 * Control creation for pxMediaObjectPanel
 */

void pxMediaObjectPanel::CreateControls()
{    
////@begin pxMediaObjectPanel content construction
    pxMediaObjectPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer5 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer4->Add(itemFlexGridSizer5, 1, wxALIGN_TOP|wxRIGHT, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel1, wxID_STATIC, _("File name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_filenameCtrl = new pxFileDocumentTextCtrl( itemPanel1, ID_MEDIAOBJECTPANEL_FILENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(100, -1)), 0 );
    itemFlexGridSizer5->Add(m_filenameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemPanel1, wxID_STATIC, _("Media type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_mimeTypeCtrlStrings;
    m_mimeTypeCtrl = new wxComboBox( itemPanel1, ID_MEDIAOBJECTPANEL_MIMETYPE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(100, -1)), m_mimeTypeCtrlStrings, wxCB_DROPDOWN );
    itemFlexGridSizer5->Add(m_mimeTypeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemFlexGridSizer5->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer10, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_IMPORT, _("Import File"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemBoxSizer10->Add(itemButton11, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_EXPORT, _("Export File"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer10->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_OPEN, _("Open"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton14, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemPanel1, wxID_STATIC, _("Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_descriptionCtrl = new pxFileDocumentDescriptionTextCtrl( itemPanel1, ID_MEDIAOBJECTPANEL_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(-1, 31)), wxTE_MULTILINE );
    itemBoxSizer3->Add(m_descriptionCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end pxMediaObjectPanel content construction
}


/*
 * Should we show tooltips?
 */

bool pxMediaObjectPanel::ShowToolTips()
{
    return true;
}

/// Associates with the document, or resets validators
/// if NULL
void pxMediaObjectPanel::Associate(pxMediaObjectDocument* doc)
{
    m_document = doc;

    if (doc)
    {
        m_filenameCtrl->SetValidator(wxGenericValidator(doc->GetDataFilenamePtr()));
        m_descriptionCtrl->SetValidator(wxGenericValidator(doc->GetDescriptionPtr()));
        m_mimeTypeCtrl->SetValidator(wxGenericValidator(doc->GetMIMETypePtr()));

        wxArrayString strings;
        doc->GetMediaTypeStrings(strings);
        m_mimeTypeCtrl->Append(strings);
    }
    else
    {
        m_filenameCtrl->SetValidator(wxDefaultValidator);
        m_descriptionCtrl->SetValidator(wxDefaultValidator);
        m_mimeTypeCtrl->SetValidator(wxDefaultValidator);
    }
}

/// Save any data from the view to the document. This may only be needed
/// if the view contains data not yet in the document, e.g. a text control.
bool pxMediaObjectPanel::TransferDataToDocument(pxMediaObjectView* WXUNUSED(view))
{
    TransferDataFromWindow();
    return true;
}

/// Load any data from the document to the view. This may only be needed
/// if the document contains data not yet in the view, e.g. a text control.
bool pxMediaObjectPanel::TransferDataToView(pxMediaObjectView* WXUNUSED(view))
{
    TransferDataToWindow();
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap pxMediaObjectPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxMediaObjectPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxMediaObjectPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxMediaObjectPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxMediaObjectPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxMediaObjectPanel icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for ID_MEDIAOBJECTPANEL_FILENAME
 */

void pxMediaObjectPanel::OnMediaObjectUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_document || !m_document->GetProject()->IsReadOnly());
}

IMPLEMENT_CLASS(pxMediaObjectImage, pxCustomObject)

pxMediaObjectImage::pxMediaObjectImage(pxMediaObjectDocument* doc, const wxString& id,
                                               wxImage* image):
    pxCustomObject(doc)
{
    Init();

    m_doc = doc;
    m_pageId = id;
    m_image = image;
}

void pxMediaObjectImage::Init()
{
    m_doc = NULL;
    m_image = NULL;
}

/// Called as a side-effect of Save
bool pxMediaObjectImage::SaveStream(wxOutputStream& stream)
{
    // TODO: save from image
    return false;
}

/// Called as a side-effect of Load
bool pxMediaObjectImage::LoadStream(wxInputStream& stream)
{
    wxASSERT(m_image != NULL);

    if (m_image)
    {
        return m_image->LoadFile(stream, (wxBitmapType) wxImageBlock::DetermineImageType(m_doc->GetDataFilename()));
    }
    else
        return false;
}

/// Get the Id value
wxString pxMediaObjectImage::GetId() const
{
    return m_pageId;
}

/// Get the DataType value
wxString pxMediaObjectImage::GetDataType() const
{
    return wxT("File object");
}

/// Get the Title value
wxString pxMediaObjectImage::GetTitle() const
{
    return m_doc->GetName();
}

/// Set modified
void pxMediaObjectImage::SetModified(bool WXUNUSED(mod))
{
}

/// Get modified
bool pxMediaObjectImage::GetModified() const
{
    return true;
}

/// Set loaded
void pxMediaObjectImage::SetLoaded(bool WXUNUSED(loaded))
{
}

/// Get modified
bool pxMediaObjectImage::GetLoaded() const
{
    return true;
}
