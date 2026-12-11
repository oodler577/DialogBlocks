/////////////////////////////////////////////////////////////////////////////
// Name:        pxsavedocumentsdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     15/10/2009 09:02:23
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

////@begin includes
////@end includes

#include "pixie/pxsavedocumentsdialog.h"
#include "pixie/pxproject.h"
#include "pixie/pxdocview.h"
#include "fileutils/fileutils.h"
#include "uiutils/checklistbox.h"

////@begin XPM images
////@end XPM images

/*
 * pxSaveDocumentsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxSaveDocumentsDialog, wxDialog )


/*
 * pxSaveDocumentsDialog event table definition
 */

BEGIN_EVENT_TABLE( pxSaveDocumentsDialog, wxDialog )

////@begin pxSaveDocumentsDialog event table entries
    EVT_BUTTON( pxID_SAVEDOCS_CHECK_ALL, pxSaveDocumentsDialog::OnCheckAllClick )
    EVT_BUTTON( pxID_SAVEDOCS_CLEAR_ALL, pxSaveDocumentsDialog::OnClearAllClick )
    EVT_BUTTON( wxID_OK, pxSaveDocumentsDialog::OnOkClick )
    EVT_BUTTON( wxID_NO, pxSaveDocumentsDialog::OnNoClick )
    EVT_BUTTON( wxID_CANCEL, pxSaveDocumentsDialog::OnCancelClick )
////@end pxSaveDocumentsDialog event table entries

END_EVENT_TABLE()

/*
 * pxSaveDocumentsDialog constructors
 */

pxSaveDocumentsDialog::pxSaveDocumentsDialog()
{
    Init();
}

pxSaveDocumentsDialog::pxSaveDocumentsDialog( pxProject* project, const pxDocumentPtrArray& docs, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(project, docs, parent, id, caption, pos, size, style);
}

/*
 * pxSaveDocumentsDialog creator
 */

bool pxSaveDocumentsDialog::Create( pxProject* project, const pxDocumentPtrArray& docs, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_project = project;
    m_documents = docs;
    
////@begin pxSaveDocumentsDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxSaveDocumentsDialog creation
    return true;
}

/*
 * pxSaveDocumentsDialog destructor
 */

pxSaveDocumentsDialog::~pxSaveDocumentsDialog()
{
////@begin pxSaveDocumentsDialog destruction
////@end pxSaveDocumentsDialog destruction
}

/*
 * Member initialisation
 */

void pxSaveDocumentsDialog::Init()
{
    m_project = NULL;
    m_showAvoidPromptingControl = true;

////@begin pxSaveDocumentsDialog member initialisation
    m_topSizer = NULL;
    m_documentNameCtrl = NULL;
    m_alwaysSaveCtrl = NULL;
    m_changedDocumentsCtrl = NULL;
    m_saveChangesButton = NULL;
////@end pxSaveDocumentsDialog member initialisation
}

/*
 * Control creation for pxSaveDocumentsDialog
 */

void pxSaveDocumentsDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin pxSaveDocumentsDialog content construction
    pxSaveDocumentsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_topSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_topSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_documentNameCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_documentNameCtrl->SetFont(wxFont(int(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize()*1.2), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFaceName()));
    m_topSizer->Add(m_documentNameCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("These documents have been edited. Save changes?\nChanges to unchecked documents will not be saved."), wxDefaultPosition, wxDefaultSize, 0 );
    m_topSizer->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_alwaysSaveCtrl = new wxCheckBox( itemDialog1, wxID_ANY, _("&Always save these types of document without prompting"), wxDefaultPosition, wxDefaultSize, 0 );
    m_alwaysSaveCtrl->SetValue(false);
    m_topSizer->Add(m_alwaysSaveCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_changedDocumentsCtrlStrings;
    m_changedDocumentsCtrl = new wxCheckListBoxEx( itemDialog1, wxID_ANY, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(187, 92)), m_changedDocumentsCtrlStrings, wxLB_SINGLE );
    itemBoxSizer7->Add(m_changedDocumentsCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, pxID_SAVEDOCS_CHECK_ALL, _("Check &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton10, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, pxID_SAVEDOCS_CLEAR_ALL, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine12 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_topSizer->Add(itemStaticLine12, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer13, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_saveChangesButton = new wxButton( itemDialog1, wxID_OK, _("&Save Changes"), wxDefaultPosition, wxDefaultSize, 0 );
    m_saveChangesButton->SetDefault();
    itemBoxSizer13->Add(m_saveChangesButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_NO, _("&Discard Changes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemButton16, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

////@end pxSaveDocumentsDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    if (!m_showAvoidPromptingControl)
        m_topSizer->Show(m_alwaysSaveCtrl, false);
    
    m_saveChangesButton->SetFocus();
    
    wxString title = m_project->GetTitle();
    if (title.IsEmpty())
    {
        title = wxFileNameFromPath(m_project->GetFilename());
        FileUtilities::StripExtension(title);
    }

    m_documentNameCtrl->SetLabel(title);

    size_t i;
    for (i = 0; i < m_documents.GetCount(); i++)
    {
        pxDocument* doc = m_documents[i];
        wxString name(doc->GetName());
        if (doc == m_project->GetProjectRootNode())
            name = _("Project Properties");
        m_changedDocumentsCtrl->Append(name);
        m_changedDocumentsCtrl->Check(m_changedDocumentsCtrl->GetCount()-1, true);
    }
}

// Get the documents that are checked
bool pxSaveDocumentsDialog::GetDocumentsToSave(pxDocumentPtrArray& docs)
{
    size_t i;
    for (i = 0; i < m_documents.GetCount(); i++)
    {
        pxDocument* doc = m_documents[i];
        if (m_changedDocumentsCtrl->IsChecked(i))
            docs.Add(doc);
    }

    return true;
}

// Get the documents that are not checked
bool pxSaveDocumentsDialog::GetDocumentsToDiscard(pxDocumentPtrArray& docs)
{
    size_t i;
    for (i = 0; i < m_documents.GetCount(); i++)
    {
        pxDocument* doc = m_documents[i];
        if (!m_changedDocumentsCtrl->IsChecked(i))
            docs.Add(doc);
    }

    return true;
}

// Returns true if the user wanted to avoid prompting in future.
bool pxSaveDocumentsDialog::AvoidPromptingForTheseClasses() const
{
    return m_alwaysSaveCtrl->GetValue();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void pxSaveDocumentsDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(wxID_OK);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
 */

void pxSaveDocumentsDialog::OnNoClick( wxCommandEvent& WXUNUSED(event) )
{
    if (wxYES == wxMessageBox(_("Are you sure you wish to discard these changes?"),
        _("Save Documents"), wxICON_QUESTION|wxYES_NO, this))
        EndModal(wxID_NO);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void pxSaveDocumentsDialog::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(wxID_CANCEL);
}

/*
 * Should we show tooltips?
 */

bool pxSaveDocumentsDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap pxSaveDocumentsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxSaveDocumentsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxSaveDocumentsDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxSaveDocumentsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxSaveDocumentsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxSaveDocumentsDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for pxID_SAVEDOCS_CHECK_ALL
 */

void pxSaveDocumentsDialog::OnCheckAllClick( wxCommandEvent& WXUNUSED(event) )
{
    size_t i;
    for (i = 0; i < m_changedDocumentsCtrl->GetCount(); i++)
    {
        m_changedDocumentsCtrl->Check(i, true);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for pxID_SAVEDOCS_CLEAR_ALL
 */

void pxSaveDocumentsDialog::OnClearAllClick( wxCommandEvent& WXUNUSED(event) )
{
    size_t i;
    for (i = 0; i < m_changedDocumentsCtrl->GetCount(); i++)
    {
        m_changedDocumentsCtrl->Check(i, false);
    }
}
