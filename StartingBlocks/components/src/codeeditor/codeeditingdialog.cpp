/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditingdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/25/2016 12:24:01 PM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "codeeditor/codeeditingdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxCodeEditingDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxCodeEditingDialog, wxDialog )

/*
 * wxCodeEditingDialog event table definition
 */

BEGIN_EVENT_TABLE( wxCodeEditingDialog, wxDialog )

////@begin wxCodeEditingDialog event table entries
////@end wxCodeEditingDialog event table entries

END_EVENT_TABLE()

wxCodeEditorSettings* wxCodeEditingDialog::sm_codeEditorSettings = NULL;

/*
 * wxCodeEditingDialog constructors
 */

wxCodeEditingDialog::wxCodeEditingDialog()
{
    Init();
}

wxCodeEditingDialog::wxCodeEditingDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxCodeEditingDialog creator
 */

bool wxCodeEditingDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxCodeEditingDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxCodeEditingDialog creation
    return true;
}


/*
 * wxCodeEditingDialog destructor
 */

wxCodeEditingDialog::~wxCodeEditingDialog()
{
////@begin wxCodeEditingDialog destruction
////@end wxCodeEditingDialog destruction
}

/*
 * Member initialisation
 */

void wxCodeEditingDialog::Init()
{
    m_language = wxT("HTML");
    
////@begin wxCodeEditingDialog member initialisation
    m_editorCtrl = NULL;
////@end wxCodeEditingDialog member initialisation
}

/*
 * Control creation for wxCodeEditingDialog
 */

void wxCodeEditingDialog::CreateControls()
{    
////@begin wxCodeEditingDialog content construction
    wxCodeEditingDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_editorCtrl = new wxCodeEditorCtrl( itemDialog1, ID_CODEEDITINGDIALOG_EDITOR, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(333, 246)), wxSIMPLE_BORDER );
    itemBoxSizer3->Add(m_editorCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer5 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton6 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton6->SetDefault();
    itemStdDialogButtonSizer5->AddButton(itemButton6);

    wxButton* itemButton7 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer5->AddButton(itemButton7);

    itemStdDialogButtonSizer5->Realize();

////@end wxCodeEditingDialog content construction

    m_editorCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxCodeEditingDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxCodeEditingDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxCodeEditingDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxCodeEditingDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxCodeEditingDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxCodeEditingDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxCodeEditingDialog icon retrieval
}

bool wxCodeEditingDialog::TransferDataToWindow()
{
    wxCodeEditorIgnoreUpdates ignoreUpdates(m_editorCtrl);

    m_editorCtrl->SetLanguage(m_language, true);
    m_editorCtrl->SetValue(m_code);
    m_editorCtrl->AdjustHorizontalScrolling();

    return wxDialog::TransferDataToWindow();
}

bool wxCodeEditingDialog::TransferDataFromWindow()
{
    m_code = m_editorCtrl->GetValue();
    
    return wxDialog::TransferDataFromWindow();
}

IMPLEMENT_DYNAMIC_CLASS( wxCodeEditingCtrl, wxCodeEditorCtrl )

wxCodeEditingCtrl::wxCodeEditingCtrl()
{
    Init();
}

/*!
 * joCodeEditorCtrl creator
 */

bool wxCodeEditingCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();

    wxCodeEditorCtrl::Create(parent, id, pos, size, style);

    SetLanguage(wxT("Default"), true);

    return true;
}

/*!
 * joCodeEditorCtrl destructor
 */

wxCodeEditingCtrl::~wxCodeEditingCtrl()
{
}

/*!
 * Member initialisation
 */

void wxCodeEditingCtrl::Init()
{
}

// Override to provide storage for editor settings
wxCodeEditorSettings* wxCodeEditingCtrl::GetEditorSettings()
{
    return wxCodeEditingDialog::GetCodeEditorSettings();
}

// Editing notification
void wxCodeEditingCtrl::OnModify()
{
}
