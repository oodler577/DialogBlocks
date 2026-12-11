/////////////////////////////////////////////////////////////////////////////
// Name:        pxsavedocumentdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     14/10/2009 15:43:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

////@begin includes
////@end includes

#include "pixie/pxsavedocumentdialog.h"

////@begin XPM images
////@end XPM images


/*
 * pxSaveDocumentDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxSaveDocumentDialog, wxDialog )


/*
 * pxSaveDocumentDialog event table definition
 */

BEGIN_EVENT_TABLE( pxSaveDocumentDialog, wxDialog )

////@begin pxSaveDocumentDialog event table entries
    EVT_BUTTON( wxID_OK, pxSaveDocumentDialog::OnOkClick )
    EVT_BUTTON( wxID_NO, pxSaveDocumentDialog::OnNoClick )
#if defined(__NONE__)
    EVT_BUTTON( wxID_SAVEAS, pxSaveDocumentDialog::OnSaveasClick )
#endif

    EVT_BUTTON( wxID_CANCEL, pxSaveDocumentDialog::OnCancelClick )
////@end pxSaveDocumentDialog event table entries

END_EVENT_TABLE()


/*
 * pxSaveDocumentDialog constructors
 */

pxSaveDocumentDialog::pxSaveDocumentDialog()
{
    Init();
}

pxSaveDocumentDialog::pxSaveDocumentDialog( const wxString& docTitle, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(docTitle, parent, id, caption, pos, size, style);
}


/*
 * pxSaveDocumentDialog creator
 */

bool pxSaveDocumentDialog::Create( const wxString& docTitle, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_documentTitle = docTitle;
    
////@begin pxSaveDocumentDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxSaveDocumentDialog creation
    return true;
}


/*
 * pxSaveDocumentDialog destructor
 */

pxSaveDocumentDialog::~pxSaveDocumentDialog()
{
////@begin pxSaveDocumentDialog destruction
////@end pxSaveDocumentDialog destruction
}


/*
 * Member initialisation
 */

void pxSaveDocumentDialog::Init()
{
////@begin pxSaveDocumentDialog member initialisation
    m_documentNameCtrl = NULL;
    m_alwaysSaveCtrl = NULL;
    m_saveChangesButton = NULL;
////@end pxSaveDocumentDialog member initialisation
}


/*
 * Control creation for pxSaveDocumentDialog
 */

void pxSaveDocumentDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin pxSaveDocumentDialog content construction
    pxSaveDocumentDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_documentNameCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_documentNameCtrl->SetFont(wxFont(int(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize()*1.2), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFaceName()));
    itemBoxSizer3->Add(m_documentNameCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("This document has been edited."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("Save changes to the document?"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_alwaysSaveCtrl = new wxCheckBox( itemDialog1, wxID_ANY, _("&Always save this type of document without prompting"), wxDefaultPosition, wxDefaultSize, 0 );
    m_alwaysSaveCtrl->SetValue(false);
    itemBoxSizer3->Add(m_alwaysSaveCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine8 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine8, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_saveChangesButton = new wxButton( itemDialog1, wxID_OK, _("&Save Changes"), wxDefaultPosition, wxDefaultSize, 0 );
    m_saveChangesButton->SetDefault();
    itemBoxSizer9->Add(m_saveChangesButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_NO, _("&Discard Changes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_SAVEAS, _("Save &Later"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

////@end pxSaveDocumentDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    m_documentNameCtrl->SetLabel(m_documentTitle);
    m_saveChangesButton->SetFocus();
}

// Returns true if the user wanted to avoid prompting in future.
bool pxSaveDocumentDialog::AvoidPromptingForThisClass() const
{
    return m_alwaysSaveCtrl->GetValue();
}


/*
 * Should we show tooltips?
 */

bool pxSaveDocumentDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap pxSaveDocumentDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxSaveDocumentDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxSaveDocumentDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxSaveDocumentDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxSaveDocumentDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxSaveDocumentDialog icon retrieval
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void pxSaveDocumentDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(wxID_OK);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
 */

void pxSaveDocumentDialog::OnNoClick( wxCommandEvent& WXUNUSED(event) )
{
    if (wxYES == wxMessageBox(_("Do you really want to lose the changes to this document?"), _("Discard Changes"), wxYES_NO, this))
        EndModal(wxID_NO);
}

#if 0
/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_SAVEAS
 */

void pxSaveDocumentDialog::OnSaveasClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(wxID_SAVEAS);
}
#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void pxSaveDocumentDialog::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(wxID_CANCEL);
}

