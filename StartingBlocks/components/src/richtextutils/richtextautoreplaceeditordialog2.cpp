/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautoreplaceeditordialog2.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/04/2020 12:19:26
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtextautoreplaceeditordialog2.h"
#include "richtextutils/richtextautoreplaceeditorpanel.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextAutoReplaceEditorDialog2 type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAutoReplaceEditorDialog2, wxDialog )


/*
 * wxRichTextAutoReplaceEditorDialog2 event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAutoReplaceEditorDialog2, wxDialog )

////@begin wxRichTextAutoReplaceEditorDialog2 event table entries
    EVT_BUTTON( wxID_HELP, wxRichTextAutoReplaceEditorDialog2::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAutoReplaceEditorDialog2::OnHelpUpdate )
////@end wxRichTextAutoReplaceEditorDialog2 event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAutoReplaceEditorDialog2::sm_uiCustomization = NULL;
long wxRichTextAutoReplaceEditorDialog2::sm_helpId = -1;

/*
 * wxRichTextAutoReplaceEditorDialog2 constructors
 */

wxRichTextAutoReplaceEditorDialog2::wxRichTextAutoReplaceEditorDialog2()
{
    Init();
}

wxRichTextAutoReplaceEditorDialog2::wxRichTextAutoReplaceEditorDialog2( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(autoReplaceDB, parent, id, caption, pos, size, style);
}


/*
 * wxRichTextAutoReplaceEditorDialog2 creator
 */

bool wxRichTextAutoReplaceEditorDialog2::Create( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_autoReplaceDB = autoReplaceDB;
    
////@begin wxRichTextAutoReplaceEditorDialog2 creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAutoReplaceEditorDialog2 creation
    return true;
}

/*
 * wxRichTextAutoReplaceEditorDialog2 destructor
 */

wxRichTextAutoReplaceEditorDialog2::~wxRichTextAutoReplaceEditorDialog2()
{
////@begin wxRichTextAutoReplaceEditorDialog2 destruction
////@end wxRichTextAutoReplaceEditorDialog2 destruction
}

/*
 * Member initialisation
 */

void wxRichTextAutoReplaceEditorDialog2::Init()
{
    m_autoReplaceDB = NULL;

////@begin wxRichTextAutoReplaceEditorDialog2 member initialisation
    m_panel = NULL;
////@end wxRichTextAutoReplaceEditorDialog2 member initialisation
}

/*
 * Control creation for wxRichTextAutoReplaceEditorDialog2
 */

void wxRichTextAutoReplaceEditorDialog2::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAutoReplaceEditorDialog2 content construction
    wxRichTextAutoReplaceEditorDialog2* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer1, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_panel = new wxRichTextAutoReplaceEditorPanel( m_autoReplaceDB, itemDialog1 );
    itemBoxSizer1->Add(m_panel, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer2 = new wxStdDialogButtonSizer;

    itemBoxSizer1->Add(itemStdDialogButtonSizer2, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton3 = new wxButton( itemDialog1, wxID_OK, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton3->SetHelpText(_("Closes this dialog."));
    if (wxRichTextAutoReplaceEditorDialog2::ShowToolTips())
        itemButton3->SetToolTip(_("Closes this dialog."));
    itemStdDialogButtonSizer2->AddButton(itemButton3);

    wxButton* itemButton5 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAutoReplaceEditorDialog2::ShowToolTips())
        itemButton5->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer2->AddButton(itemButton5);

    itemStdDialogButtonSizer2->Realize();

////@end wxRichTextAutoReplaceEditorDialog2 content construction

    m_panel->SetCustomization(GetCustomization());
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAutoReplaceEditorDialog2::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAutoReplaceEditorDialog2::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAutoReplaceEditorDialog2 bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAutoReplaceEditorDialog2 bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAutoReplaceEditorDialog2::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAutoReplaceEditorDialog2 icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAutoReplaceEditorDialog2 icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAutoReplaceEditorDialog2::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAutoReplaceEditorDialog2::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && GetHelpId() != -1);
}

