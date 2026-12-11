/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextnotedialog.cpp
// Purpose:     The editor dialog for the note/comment tag
// Author:      Julian Smart
// Modified by: 
// Created:     04/04/2014 18:17:05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#if defined(wxHAVE_RICHTEXT2)

#include "richtextutils/richtextconditionaldialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

wxUICustomization* wxRichTextConditionalContentDialog::sm_uiCustomization = NULL;
long               wxRichTextConditionalContentDialog::sm_helpId = -1;
/*
 * wxRichTextConditionalContentDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextConditionalContentDialog, wxScrollingDialog )


/*
 * wxRichTextConditionalContentDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextConditionalContentDialog, wxScrollingDialog )

////@begin wxRichTextConditionalContentDialog event table entries
    EVT_BUTTON( ID_RICHTEXTDIALOG_DELETE, wxRichTextConditionalContentDialog::OnRichtextdialogDeleteClick )
    EVT_BUTTON( wxID_HELP, wxRichTextConditionalContentDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextConditionalContentDialog::OnHelpUpdate )
////@end wxRichTextConditionalContentDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextConditionalContentDialog constructors
 */

wxRichTextConditionalContentDialog::wxRichTextConditionalContentDialog()
{
    Init();
}

wxRichTextConditionalContentDialog::wxRichTextConditionalContentDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextNoteDialog creator
 */

bool wxRichTextConditionalContentDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextConditionalContentDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextConditionalContentDialog creation

    return true;
}


/*
 * wxRichTextConditionalContentDialog destructor
 */

wxRichTextConditionalContentDialog::~wxRichTextConditionalContentDialog()
{
////@begin wxRichTextConditionalContentDialog destruction
////@end wxRichTextConditionalContentDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextConditionalContentDialog::Init()
{
////@begin wxRichTextConditionalContentDialog member initialisation
    m_tagsCtrl = NULL;
    m_textCtrl = NULL;
////@end wxRichTextConditionalContentDialog member initialisation
}

/*
 * Control creation for wxRichTextNoteDialog
 */

void wxRichTextConditionalContentDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextConditionalContentDialog content construction
    wxRichTextConditionalContentDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Tags:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tagsCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIALOG_TAGS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_tagsCtrl->SetHelpText(_("Comma-separated tags."));
    if (wxRichTextConditionalContentDialog::ShowToolTips())
        m_tagsCtrl->SetToolTip(_("Comma-separated tags."));
    itemBoxSizer4->Add(m_tagsCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Notes:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_textCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIALOG_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(233, 111)), wxTE_MULTILINE|wxTE_RICH|wxTE_NOHIDESEL );
    itemBoxSizer3->Add(m_textCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_RICHTEXTDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Deletes the comment."));
    if (wxRichTextConditionalContentDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Deletes the comment."));
    itemBoxSizer9->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer9->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer12 = new wxStdDialogButtonSizer;

    itemBoxSizer9->Add(itemStdDialogButtonSizer12, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetDefault();
    itemButton13->SetHelpText(_("Confirms your choices."));
    if (wxRichTextConditionalContentDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Confirms your choices."));
    itemStdDialogButtonSizer12->AddButton(itemButton13);

    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Cancels this operation."));
    if (wxRichTextConditionalContentDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer12->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextConditionalContentDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer12->AddButton(itemButton15);

    itemStdDialogButtonSizer12->Realize();

    // Set validators
    m_tagsCtrl->SetValidator( wxGenericValidator(& m_data.m_tags) );
    m_textCtrl->SetValidator( wxGenericValidator(& m_data.m_notes) );
////@end wxRichTextConditionalContentDialog content construction
    
    m_tagsCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextConditionalContentDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextConditionalContentDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextConditionalContentDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextConditionalContentDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextConditionalContentDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextConditionalContentDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextConditionalContentDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextConditionalContentDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextConditionalContentDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTDIALOG_DELETE
 */

void wxRichTextConditionalContentDialog::OnRichtextdialogDeleteClick( wxCommandEvent& event )
{
    EndModal(wxID_NO);
}

#endif
    // wxHAVE_RICHTEXT2
