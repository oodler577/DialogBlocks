/////////////////////////////////////////////////////////////////////////////
// Name:        multilinetextinputdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/01/2025 17:00:25
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/multilinetextinputdialog.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * wxMultilineTextInputDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMultilineTextInputDialog, wxDialog )


/*
 * wxMultilineTextInputDialog event table definition
 */

BEGIN_EVENT_TABLE( wxMultilineTextInputDialog, wxDialog )

////@begin wxMultilineTextInputDialog event table entries
////@end wxMultilineTextInputDialog event table entries

END_EVENT_TABLE()


/*
 * wxMultilineTextInputDialog constructors
 */

wxMultilineTextInputDialog::wxMultilineTextInputDialog()
{
    Init();
}

wxMultilineTextInputDialog::wxMultilineTextInputDialog( const wxMultilineTextInputData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(data, parent, id, caption, pos, size, style);
}

/*
 * wxMultilineTextInputDialog creator
 */

bool wxMultilineTextInputDialog::Create( const wxMultilineTextInputData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = data;

////@begin wxMultilineTextInputDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxMultilineTextInputDialog creation
    return true;
}

/*
 * wxMultilineTextInputDialog destructor
 */

wxMultilineTextInputDialog::~wxMultilineTextInputDialog()
{
////@begin wxMultilineTextInputDialog destruction
////@end wxMultilineTextInputDialog destruction
}


/*
 * Member initialisation
 */

void wxMultilineTextInputDialog::Init()
{
////@begin wxMultilineTextInputDialog member initialisation
    m_innerSizer = NULL;
    m_labelCtrl = NULL;
    m_textCtrl = NULL;
////@end wxMultilineTextInputDialog member initialisation
}


/*
 * Control creation for wxMultilineTextInputDialog
 */

void wxMultilineTextInputDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxMultilineTextInputDialog content construction
    wxMultilineTextInputDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer1);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer1->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_labelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_textCtrl = new wxTextCtrl( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(280, 110)), wxTE_MULTILINE|wxTE_RICH|wxTE_NOHIDESEL );
    m_innerSizer->Add(m_textCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine3 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine3, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer4 = new wxStdDialogButtonSizer;

    m_innerSizer->Add(itemStdDialogButtonSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton5 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetDefault();
    itemStdDialogButtonSizer4->AddButton(itemButton5);

    wxButton* itemButton6 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer4->AddButton(itemButton6);

    itemStdDialogButtonSizer4->Realize();

    // Set validators
    m_labelCtrl->SetValidator( wxGenericValidator(& m_data.m_textLabel) );
    m_textCtrl->SetValidator( wxGenericValidator(& m_data.m_text) );
////@end wxMultilineTextInputDialog content construction
}

/*
 * Should we show tooltips?
 */

bool wxMultilineTextInputDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxMultilineTextInputDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxMultilineTextInputDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxMultilineTextInputDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxMultilineTextInputDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxMultilineTextInputDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxMultilineTextInputDialog icon retrieval
}

void wxMultilineTextInputData::Copy(const wxMultilineTextInputData& data)
{
    m_text = data.m_text;
    m_textLabel = data.m_textLabel;
}
