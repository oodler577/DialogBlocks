/////////////////////////////////////////////////////////////////////////////
// Name:        wbremovefunction.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/21/03 15:53:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbremovefunction.h"

////@begin XPM images
////@end XPM images

/*!
 * wbRemoveFunctionDialog type definition
 */

IMPLEMENT_CLASS( wbRemoveFunctionDialog, wxDialog )

/*!
 * wbRemoveFunctionDialog event table definition
 */

BEGIN_EVENT_TABLE( wbRemoveFunctionDialog, wxDialog )

////@begin wbRemoveFunctionDialog event table entries
    EVT_BUTTON( wxID_OK, wbRemoveFunctionDialog::OnOkClick )

    EVT_BUTTON( wxID_CANCEL, wbRemoveFunctionDialog::OnCancelClick )

    EVT_BUTTON( wxID_HELP, wbRemoveFunctionDialog::OnHelpClick )

////@end wbRemoveFunctionDialog event table entries

END_EVENT_TABLE()

/*!
 * wbRemoveFunctionDialog constructors
 */

wbRemoveFunctionDialog::wbRemoveFunctionDialog( )
{
}

wbRemoveFunctionDialog::wbRemoveFunctionDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wbRemoveFunctionDialog creator
 */

bool wbRemoveFunctionDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbRemoveFunctionDialog member initialisation
    m_codeCtrl = NULL;
////@end wbRemoveFunctionDialog member initialisation

////@begin wbRemoveFunctionDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbRemoveFunctionDialog creation
    return TRUE;
}

/*!
 * Control creation for wbRemoveFunctionDialog
 */

void wbRemoveFunctionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbRemoveFunctionDialog content construction
    wbRemoveFunctionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("DialogBlocks would like to remove the following function that\nit thinks is now redundant. Please review the code below.\n\nThen choose 'Remove' to delete it from the source file, or 'Keep' to keep it."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_codeCtrl = new wxTextCtrl( itemDialog1, ID_REMOVE_FUNCTION_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxSize(-1, 180), wxTE_MULTILINE|wxTE_RICH|wxHSCROLL );
    itemBoxSizer3->Add(m_codeCtrl, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer7 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer7, 0, wxGROW|wxALL, 5);
    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_OK, _("&Remove"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer7->AddButton(itemButton8);

    wxButton* itemButton9 = new wxButton( itemDialog1, wxID_CANCEL, _("&Keep"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetDefault();
    itemStdDialogButtonSizer7->AddButton(itemButton9);

    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer7->AddButton(itemButton10);

    itemStdDialogButtonSizer7->Realize();

////@end wbRemoveFunctionDialog content construction

    FindWindow(wxID_CANCEL)->SetFocus();
}

/*!
 * Should we show tooltips?
 */

bool wbRemoveFunctionDialog::ShowToolTips()
{
  return TRUE;
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbRemoveFunctionDialog::OnOkClick( wxCommandEvent& event )
{
    // Insert custom code here
    event.Skip();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wbRemoveFunctionDialog::OnCancelClick( wxCommandEvent& event )
{
    // Insert custom code here
    event.Skip();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbRemoveFunctionDialog::OnHelpClick( wxCommandEvent& event )
{
    // Insert custom code here
    event.Skip();
}



/*!
 * Get bitmap resources
 */

wxBitmap wbRemoveFunctionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbRemoveFunctionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbRemoveFunctionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbRemoveFunctionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbRemoveFunctionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbRemoveFunctionDialog icon retrieval
}
