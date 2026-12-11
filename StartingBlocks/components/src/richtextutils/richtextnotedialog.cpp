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

#include "richtextutils/richtextnotedialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

wxUICustomization* wxRichTextNoteDialog::sm_uiCustomization = NULL;
long               wxRichTextNoteDialog::sm_helpId = -1;
/*
 * wxRichTextNoteDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextNoteDialog, wxScrollingDialog )


/*
 * wxRichTextNoteDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextNoteDialog, wxScrollingDialog )

////@begin wxRichTextNoteDialog event table entries
    EVT_BUTTON( ID_RICHTEXTDIALOG_DELETE, wxRichTextNoteDialog::OnRichtextdialogDeleteClick )
    EVT_BUTTON( wxID_HELP, wxRichTextNoteDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextNoteDialog::OnHelpUpdate )
////@end wxRichTextNoteDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextNoteDialog constructors
 */

wxRichTextNoteDialog::wxRichTextNoteDialog()
{
    Init();
}

wxRichTextNoteDialog::wxRichTextNoteDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextNoteDialog creator
 */

bool wxRichTextNoteDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextNoteDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextNoteDialog creation

    return true;
}


/*
 * wxRichTextNoteDialog destructor
 */

wxRichTextNoteDialog::~wxRichTextNoteDialog()
{
////@begin wxRichTextNoteDialog destruction
////@end wxRichTextNoteDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextNoteDialog::Init()
{
////@begin wxRichTextNoteDialog member initialisation
    m_authorCtrl = NULL;
    m_tagsCtrl = NULL;
    m_textCtrl = NULL;
////@end wxRichTextNoteDialog member initialisation
}

/*
 * Control creation for wxRichTextNoteDialog
 */

void wxRichTextNoteDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextNoteDialog content construction
    wxRichTextNoteDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Initials:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_authorCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIALOG_AUTHOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_authorCtrl->SetHelpText(_("The author of this comment."));
    if (wxRichTextNoteDialog::ShowToolTips())
        m_authorCtrl->SetToolTip(_("The author of this comment."));
    itemBoxSizer4->Add(m_authorCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Tags:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tagsCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIALOG_TAGS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_tagsCtrl->SetHelpText(_("Comma-separated tags."));
    if (wxRichTextNoteDialog::ShowToolTips())
        m_tagsCtrl->SetToolTip(_("Comma-separated tags."));
    itemBoxSizer4->Add(m_tagsCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_textCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIALOG_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(233, 111)), wxTE_MULTILINE|wxTE_RICH|wxTE_NOHIDESEL );
    itemBoxSizer3->Add(m_textCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer10, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_RICHTEXTDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Deletes the comment."));
    if (wxRichTextNoteDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Deletes the comment."));
    itemBoxSizer10->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer10->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer13 = new wxStdDialogButtonSizer;

    itemBoxSizer10->Add(itemStdDialogButtonSizer13, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemButton14->SetHelpText(_("Confirms your choices."));
    if (wxRichTextNoteDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Confirms your choices."));
    itemStdDialogButtonSizer13->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Cancels this operation."));
    if (wxRichTextNoteDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer13->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextNoteDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer13->AddButton(itemButton16);

    itemStdDialogButtonSizer13->Realize();

    // Set validators
    m_authorCtrl->SetValidator( wxGenericValidator(& m_data.m_initials) );
    m_tagsCtrl->SetValidator( wxGenericValidator(& m_data.m_tags) );
    m_textCtrl->SetValidator( wxGenericValidator(& m_data.m_text) );
////@end wxRichTextNoteDialog content construction

    m_textCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextNoteDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextNoteDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextNoteDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextNoteDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextNoteDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextNoteDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextNoteDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextNoteDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextNoteDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTDIALOG_DELETE
 */

void wxRichTextNoteDialog::OnRichtextdialogDeleteClick( wxCommandEvent& event )
{
    EndModal(wxID_NO);
}

#endif
    // wxHAVE_RICHTEXT2
