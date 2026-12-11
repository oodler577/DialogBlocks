/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditorpropdlg.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2014 12:09:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
////@end includes

#include "codeeditor/codeeditorpropdlg.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxCodeEditorPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxCodeEditorPropertiesDialog, wxDialog )


/*
 * wxCodeEditorPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxCodeEditorPropertiesDialog, wxDialog )

////@begin wxCodeEditorPropertiesDialog event table entries
    EVT_CHOICE( ID_CODE_EDITOR_LANGUAGE, wxCodeEditorPropertiesDialog::OnCodeEditorLanguageSelected )
////@end wxCodeEditorPropertiesDialog event table entries

END_EVENT_TABLE()


/*
 * wxCodeEditorPropertiesDialog constructors
 */

wxCodeEditorPropertiesDialog::wxCodeEditorPropertiesDialog()
{
    Init();
}

wxCodeEditorPropertiesDialog::wxCodeEditorPropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxCodeEditorPropertiesDialog creator
 */

bool wxCodeEditorPropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxCodeEditorPropertiesDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxCodeEditorPropertiesDialog creation
    return true;
}


/*
 * wxCodeEditorPropertiesDialog destructor
 */

wxCodeEditorPropertiesDialog::~wxCodeEditorPropertiesDialog()
{
////@begin wxCodeEditorPropertiesDialog destruction
////@end wxCodeEditorPropertiesDialog destruction
}


/*
 * Member initialisation
 */

void wxCodeEditorPropertiesDialog::Init()
{
////@begin wxCodeEditorPropertiesDialog member initialisation
////@end wxCodeEditorPropertiesDialog member initialisation
}


/*
 * Control creation for wxCodeEditorPropertiesDialog
 */

void wxCodeEditorPropertiesDialog::CreateControls()
{    
////@begin wxCodeEditorPropertiesDialog content construction
    wxCodeEditorPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl5 = new wxTextCtrl( itemDialog1, ID_CODE_EDITOR_FILENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, -1)), wxTE_READONLY );
    itemTextCtrl5->SetHelpText(_("The name of the file. This field is not editable."));
    if (wxCodeEditorPropertiesDialog::ShowToolTips())
        itemTextCtrl5->SetToolTip(_("The name of the file. This field is not editable."));
    itemBoxSizer3->Add(itemTextCtrl5, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer7 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer7->Add(itemBoxSizer8, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString itemChoice10Strings;
    wxChoice* itemChoice10 = new wxChoice( itemDialog1, ID_CODE_EDITOR_LANGUAGE, wxDefaultPosition, wxDefaultSize, itemChoice10Strings, 0 );
    itemChoice10->SetHelpText(_("Choose the programming language for this file."));
    if (wxCodeEditorPropertiesDialog::ShowToolTips())
        itemChoice10->SetToolTip(_("Choose the programming language for this file."));
    itemBoxSizer8->Add(itemChoice10, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer11 = new wxFlexGridSizer(2, 2, 0, 0);
    itemFlexGridSizer7->Add(itemFlexGridSizer11, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("Current line:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, ID_CODE_EDITOR_CURRENT_LINE, _("XXXX"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText13, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("Number of lines:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, ID_CODE_EDITOR_LINE_COUNT, _("XXXX"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText15, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer7->AddGrowableCol(0);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer17 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer17, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetDefault();
    itemButton18->SetHelpText(_("Click to confirm any edits and close the dialog."));
    if (wxCodeEditorPropertiesDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Click to confirm any edits and close the dialog."));
    itemStdDialogButtonSizer17->AddButton(itemButton18);

    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Click to cancel any edits and close the dialog."));
    if (wxCodeEditorPropertiesDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Click to cancel any edits and close the dialog."));
    itemStdDialogButtonSizer17->AddButton(itemButton19);

    itemStdDialogButtonSizer17->Realize();

    // Set validators
    itemTextCtrl5->SetValidator( wxGenericValidator(& m_data.m_filename) );
    itemChoice10->SetValidator( wxGenericValidator(& m_data.m_language) );
////@end wxCodeEditorPropertiesDialog content construction
}


/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE
 */

void wxCodeEditorPropertiesDialog::OnCodeEditorLanguageSelected( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE in wxCodeEditorPropertiesDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE in wxCodeEditorPropertiesDialog. 
}


/*
 * Should we show tooltips?
 */

bool wxCodeEditorPropertiesDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxCodeEditorPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxCodeEditorPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxCodeEditorPropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxCodeEditorPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxCodeEditorPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxCodeEditorPropertiesDialog icon retrieval
}
