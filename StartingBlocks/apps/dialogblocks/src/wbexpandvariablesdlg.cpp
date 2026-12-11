/////////////////////////////////////////////////////////////////////////////
// Name:        wbexpandvariablesdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/04 12:03:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbexpandvariablesdlg.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbExpandVariablesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbExpandVariablesDialog, wxDialog )

/*!
 * wbExpandVariablesDialog event table definition
 */

BEGIN_EVENT_TABLE( wbExpandVariablesDialog, wxDialog )

////@begin wbExpandVariablesDialog event table entries
    EVT_BUTTON( wxID_OK, wbExpandVariablesDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbExpandVariablesDialog::OnHelpClick )

////@end wbExpandVariablesDialog event table entries

END_EVENT_TABLE()

/*!
 * wbExpandVariablesDialog constructors
 */

wbExpandVariablesDialog::wbExpandVariablesDialog( )
{
}

wbExpandVariablesDialog::wbExpandVariablesDialog( const wxString& settingName, const wxString& originalSetting, const wxString& expandedSetting, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_originalSetting = originalSetting;
    m_expandedSetting = expandedSetting;
    m_settingName = settingName;

    Create(parent, id, caption, pos, size, style);
}

/*!
 * wbExpandVariablesDialog creator
 */

bool wbExpandVariablesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbExpandVariablesDialog member initialisation
////@end wbExpandVariablesDialog member initialisation

////@begin wbExpandVariablesDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbExpandVariablesDialog creation
    return TRUE;
}

/*!
 * Control creation for wbExpandVariablesDialog
 */

void wbExpandVariablesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbExpandVariablesDialog content construction
    wbExpandVariablesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("This shows the expanded setting, in particular with %AUTO% replaced by a dynamically\ncomputed value. Click on OK to set this current value, instead of computing\nit dynamically. Note that if you do this, changing high-level settings such as 'Debug mode'\nmay not be reflected in the settings.\n\nNote that you can use %AUTO% together with your own settings, for example:\n-DMYNAME=1 %AUTO%"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxGROW, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Setting name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, ID_EXPAND_VARIABLES_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Current setting:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl10 = new wxTextCtrl( itemDialog1, ID_EXPAND_SETTING_CURRENT_SETTING, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    itemBoxSizer3->Add(itemTextCtrl10, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Expanded setting:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl12 = new wxTextCtrl( itemDialog1, ID_EXPAND_SETTING_EXPANDED_SETTING, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemTextCtrl12, 0, wxGROW|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer14 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer14, 0, wxGROW|wxALL, 5);
    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemStdDialogButtonSizer14->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer14->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer14->AddButton(itemButton17);

    itemStdDialogButtonSizer14->Realize();

    // Set validators
    itemStaticText8->SetValidator( wxGenericValidator(& m_settingName) );
    itemTextCtrl10->SetValidator( wxGenericValidator(& m_originalSetting) );
    itemTextCtrl12->SetValidator( wxGenericValidator(& m_expandedSetting) );
////@end wbExpandVariablesDialog content construction
}

/*!
 * Should we show tooltips?
 */

bool wbExpandVariablesDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbExpandVariablesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbExpandVariablesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbExpandVariablesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbExpandVariablesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbExpandVariablesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbExpandVariablesDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbExpandVariablesDialog::OnOkClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbExpandVariablesDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbExpandVariablesDialog. 
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbExpandVariablesDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Expand variables dialog"), this);
}


