/////////////////////////////////////////////////////////////////////////////
// Name:        bookmarkdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/06/2010 17:59:06
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "richtextutils/richtextbookmarkdialog.h"
#include "richtextutils/richtextcontents.h"
#include "richtextutils/richtextutils.h"
#include "datautils/datautils.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"
#include "uiutils/messageboxex.h"

////@begin XPM images
////@end XPM images

/*!
 * wxRichTextBookmarkDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBookmarkDialog, wxDialog )

wxOptionalDialogSettings* wxRichTextBookmarkDialog::sm_optionalDialogSettings = NULL;

/*!
 * wxRichTextBookmarkDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBookmarkDialog, wxDialog )

////@begin wxRichTextBookmarkDialog event table entries
    EVT_BUTTON( ID_EDITBOOKMARK_REMOVE, wxRichTextBookmarkDialog::OnEditbookmarkRemoveClick )
    EVT_BUTTON( wxID_OK, wxRichTextBookmarkDialog::OnOkClick )
////@end wxRichTextBookmarkDialog event table entries

END_EVENT_TABLE()

bool wxRichTextBookmarkDialog::sm_suggestBookmarks = true;

/*!
 * wxRichTextBookmarkDialog constructors
 */

wxRichTextBookmarkDialog::wxRichTextBookmarkDialog()
{
    Init();
}

wxRichTextBookmarkDialog::wxRichTextBookmarkDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * joBookmarkDialog creator
 */

bool wxRichTextBookmarkDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBookmarkDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBookmarkDialog creation
    return true;
}


/*!
 * wxRichTextBookmarkDialog destructor
 */

wxRichTextBookmarkDialog::~wxRichTextBookmarkDialog()
{
////@begin wxRichTextBookmarkDialog destruction
////@end wxRichTextBookmarkDialog destruction
}


/*!
 * Member initialisation
 */

void wxRichTextBookmarkDialog::Init()
{
////@begin wxRichTextBookmarkDialog member initialisation
    m_bookmarkNameCtrl = NULL;
    m_extraButtonSizer = NULL;
    m_removeBookmarkButton = NULL;
////@end wxRichTextBookmarkDialog member initialisation
}


/*!
 * Control creation for joBookmarkDialog
 */

void wxRichTextBookmarkDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextBookmarkDialog content construction
    wxRichTextBookmarkDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Bookmark:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_bookmarkNameCtrl = new wxTextCtrl( itemDialog1, ID_EDITBOOKMARK_BOOKMARK, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, -1)), 0 );
    m_bookmarkNameCtrl->SetHelpText(_("The bookmark name."));
    if (wxRichTextBookmarkDialog::ShowToolTips())
        m_bookmarkNameCtrl->SetToolTip(_("The bookmark name."));
    itemBoxSizer3->Add(m_bookmarkNameCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_extraButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_extraButtonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_removeBookmarkButton = new wxButton( itemDialog1, ID_EDITBOOKMARK_REMOVE, _("&Remove Bookmark"), wxDefaultPosition, wxDefaultSize, 0 );
    m_removeBookmarkButton->SetHelpText(_("Removes the bookmark."));
    if (wxRichTextBookmarkDialog::ShowToolTips())
        m_removeBookmarkButton->SetToolTip(_("Removes the bookmark."));
    m_extraButtonSizer->Add(m_removeBookmarkButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_extraButtonSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxLEFT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer9 = new wxStdDialogButtonSizer;

    m_extraButtonSizer->Add(itemStdDialogButtonSizer9, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetDefault();
    itemButton10->SetHelpText(_("Confirms your changes."));
    if (wxRichTextBookmarkDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer9->AddButton(itemButton10);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Cancels your changes."));
    if (wxRichTextBookmarkDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer9->AddButton(itemButton11);

    itemStdDialogButtonSizer9->Realize();

////@end wxRichTextBookmarkDialog content construction

    m_bookmarkNameCtrl->SetFocus();
}

// Set/get bookmark
void wxRichTextBookmarkDialog::SetBookmark(const wxString& bookmark)
{
    m_bookmarkNameCtrl->SetValue(bookmark);
}

wxString wxRichTextBookmarkDialog::GetBookmark() const
{
    return m_bookmarkNameCtrl->GetValue();
}

// Show/hide Remove Link button
void wxRichTextBookmarkDialog::ShowRemoveLinkButton(bool show)
{
    if (m_extraButtonSizer && m_removeBookmarkButton)
        m_extraButtonSizer->Show(m_removeBookmarkButton, show);
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextBookmarkDialog::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextBookmarkDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBookmarkDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBookmarkDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextBookmarkDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBookmarkDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBookmarkDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EDITBOOKMARK_REMOVE
 */

void wxRichTextBookmarkDialog::OnEditbookmarkRemoveClick( wxCommandEvent& event )
{
    EndModal(ID_EDITBOOKMARK_REMOVE);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextBookmarkDialog::OnOkClick( wxCommandEvent& event )
{
    wxString msg;
    if (m_bookmarkNameCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Sorry, the bookmark cannot be empty."), _("Invalid Bookmark"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    else if (!wxRichTextBookmarkIsValid(m_bookmarkNameCtrl->GetValue(), msg))
    {
        if (!GetOptionalDialogSettings())
            wxMessageBox(msg, _("Invalid Bookmark"), wxOK|wxICON_EXCLAMATION, this);
        else if (GetOptionalDialogSettings()->GetOption(GetShowInvalidCharacterWarningString()))
        {
            msg = msg + _("\n\nOnly alphanumeric characters, plus - and _ are allowed.");
            
            wxMessageDialogEx dialog(this, msg, _("Invalid Bookmark"), wxOK|wxDISPLAY_NEXT_TIME);
            dialog.SetDisplayNextTime(true);
            int ans = dialog.ShowModal();
            GetOptionalDialogSettings()->SetOption(GetShowInvalidCharacterWarningString(), dialog.GetDisplayNextTime());
        }

        wxString bookmark = m_bookmarkNameCtrl->GetValue();
        wxMakeBookmarkValid(bookmark);
        m_bookmarkNameCtrl->SetValue(bookmark);
        return;
    }
    else
        event.Skip();
}
