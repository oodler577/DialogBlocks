/////////////////////////////////////////////////////////////////////////////
// Name:        wbreassigndialog.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/21/04 12:59:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbreassigndialog.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbReassignDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbReassignDialog, wxDialog )

/*!
 * wbReassignDialog event table definition
 */

BEGIN_EVENT_TABLE( wbReassignDialog, wxDialog )

////@begin wbReassignDialog event table entries
    EVT_BUTTON( wxID_HELP, wbReassignDialog::OnHelpClick )
////@end wbReassignDialog event table entries

END_EVENT_TABLE()

/*!
 * wbReassignDialog constructors
 */

wbReassignDialog::wbReassignDialog( )
{
}

wbReassignDialog::wbReassignDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wbReassignDialog creator
 */

bool wbReassignDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbReassignDialog member initialisation
    m_globallyUniqueCtrl = NULL;
////@end wbReassignDialog member initialisation

////@begin wbReassignDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbReassignDialog creation
    return TRUE;
}

/*!
 * Control creation for wbReassignDialog
 */

void wbReassignDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbReassignDialog content construction
    wbReassignDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxStaticBox* itemStaticBoxSizer3Static = new wxStaticBox(itemDialog1, wxID_ANY, _("Select a reassignment mode"));
    wxStaticBoxSizer* itemStaticBoxSizer3 = new wxStaticBoxSizer(itemStaticBoxSizer3Static, wxVERTICAL);
    itemBoxSizer2->Add(itemStaticBoxSizer3, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("DialogBlocks can generate unique identifier values, or unique identifier\nnames and values."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(2, 2, 0, 0);
    itemStaticBoxSizer3->Add(itemFlexGridSizer6, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxRadioButton* itemRadioButton7 = new wxRadioButton( itemDialog1, ID_REASSIGN_VALUES, _("&Values"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    itemRadioButton7->SetValue(true);
    itemRadioButton7->SetHelpText(_("Choose this to reassign only identifier values."));
    if (wbReassignDialog::ShowToolTips())
        itemRadioButton7->SetToolTip(_("Choose this to reassign only identifier values."));
    itemFlexGridSizer6->Add(itemRadioButton7, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Regenerates only the identifier values."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText8, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxRadioButton* itemRadioButton9 = new wxRadioButton( itemDialog1, ID_REASSIGN_NAMES_AND_VALUES, _("&Names and Values"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton9->SetValue(false);
    itemRadioButton9->SetHelpText(_("Choose this option to generate unique identifier names and values."));
    if (wbReassignDialog::ShowToolTips())
        itemRadioButton9->SetToolTip(_("Choose this option to generate unique identifier names and values."));
    itemFlexGridSizer6->Add(itemRadioButton9, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("Generates unique identifiers and values."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText10, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemStaticBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_globallyUniqueCtrl = new wxCheckBox( itemDialog1, ID_REASSIGN_GLOBALLY, _("&Globally unique identifiers"), wxDefaultPosition, wxDefaultSize, 0 );
    m_globallyUniqueCtrl->SetValue(false);
    m_globallyUniqueCtrl->SetHelpText(_("Check if identifiers should be unique project-wide."));
    if (wbReassignDialog::ShowToolTips())
        m_globallyUniqueCtrl->SetToolTip(_("Check if identifiers should be unique project-wide."));
    itemStaticBoxSizer3->Add(m_globallyUniqueCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer13 = new wxStdDialogButtonSizer;

    itemBoxSizer2->Add(itemStdDialogButtonSizer13, 0, wxGROW|wxALL, 5);
    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemButton14->SetHelpText(_("Click to confirm your selection."));
    if (wbReassignDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Click to confirm your selection."));
    itemStdDialogButtonSizer13->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Click to cancel your selection."));
    if (wbReassignDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Click to cancel your selection."));
    itemStdDialogButtonSizer13->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Click to get further help."));
    if (wbReassignDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to get further help."));
    itemStdDialogButtonSizer13->AddButton(itemButton16);

    itemStdDialogButtonSizer13->Realize();

////@end wbReassignDialog content construction
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbReassignDialog::OnHelpClick( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Reassign identifiers dialog"));

    wxGetApp().ShowHelp(topic, this);
}

/*!
 * Should we show tooltips?
 */

bool wbReassignDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/// Return true if we should reassign names _and_ values.
bool wbReassignDialog::NamesAndValues()
{
    wxRadioButton* radioButton = (wxRadioButton*) FindWindow(ID_REASSIGN_NAMES_AND_VALUES);
    return radioButton->GetValue();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbReassignDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbReassignDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbReassignDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbReassignDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbReassignDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbReassignDialog icon retrieval
}
