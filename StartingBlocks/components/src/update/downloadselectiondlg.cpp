/////////////////////////////////////////////////////////////////////////////
// Name:        downloadselectiondlg.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     04/11/2007 10:50:02
// RCS-ID:
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/mimetype.h"
#include "wx/filesys.h"

////@begin includes
////@end includes

#include "update/downloadselectiondlg.h"
#include "update/installation.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxDownloadSelectionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxDownloadSelectionDialog, wxDialog )


/*!
 * wxDownloadSelectionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxDownloadSelectionDialog, wxDialog )

////@begin wxDownloadSelectionDialog event table entries
    EVT_BUTTON( ID_VIEW_RELEASE_NOTES, wxDownloadSelectionDialog::OnViewReleaseNotesClick )
    EVT_UPDATE_UI( ID_VIEW_RELEASE_NOTES, wxDownloadSelectionDialog::OnViewReleaseNotesUpdate )
    EVT_UPDATE_UI( wxID_OK, wxDownloadSelectionDialog::OnOkUpdate )
////@end wxDownloadSelectionDialog event table entries

END_EVENT_TABLE()


/*!
 * wxDownloadSelectionDialog constructors
 */

wxDownloadSelectionDialog::wxDownloadSelectionDialog()
{
    Init();
}

wxDownloadSelectionDialog::wxDownloadSelectionDialog( wxDistributionArray* distributions, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(distributions, parent, id, caption, pos, size, style);
}


/*!
 * wxDownloadSelectionDialog creator
 */

bool wxDownloadSelectionDialog::Create( wxDistributionArray* distributions, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_distributions = distributions;

////@begin wxDownloadSelectionDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxDownloadSelectionDialog creation
    return true;
}


/*!
 * wxDownloadSelectionDialog destructor
 */

wxDownloadSelectionDialog::~wxDownloadSelectionDialog()
{
////@begin wxDownloadSelectionDialog destruction
////@end wxDownloadSelectionDialog destruction
}


/*!
 * Member initialisation
 */

void wxDownloadSelectionDialog::Init()
{
////@begin wxDownloadSelectionDialog member initialisation
    m_distributionListBox = NULL;
////@end wxDownloadSelectionDialog member initialisation
}


/*!
 * Control creation for wxDownloadSelectionDialog
 */

void wxDownloadSelectionDialog::CreateControls()
{
////@begin wxDownloadSelectionDialog content construction
    wxDownloadSelectionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("The following updates were found. Please select one and press Download,\nand then follow the instructions for updating your software."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("Available &updates:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_distributionListBoxStrings;
    m_distributionListBox = new wxListBox( itemDialog1, ID_DOWNLOADS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 86)), m_distributionListBoxStrings, wxLB_SINGLE );
    itemBoxSizer3->Add(m_distributionListBox, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_VIEW_RELEASE_NOTES, _("&View Release Notes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to view the release notes in your default browser."));
    if (wxDownloadSelectionDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Click to view the release notes in your default browser."));
    itemBoxSizer8->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer8->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Cancel without downloading."));
    if (wxDownloadSelectionDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Cancel without downloading."));
    itemBoxSizer8->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_OK, _("Download"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetDefault();
    itemButton12->SetHelpText(_("Click to download and install the selection."));
    if (wxDownloadSelectionDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Click to download and install the selection."));
    itemBoxSizer8->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

////@end wxDownloadSelectionDialog content construction

    size_t i;
    for (i = 0; i < m_distributions->GetCount(); i++)
    {
        wxString name = (*m_distributions)[i].MakeName(wxDIST_DEFAULT|wxDIST_PACKAGE|wxDIST_PLATFORM|wxDIST_VARIANT);
        m_distributionListBox->Append(name);
    }
    if (m_distributions->GetCount() > 0)
        m_distributionListBox->SetSelection(0);
}


/*!
 * Should we show tooltips?
 */

bool wxDownloadSelectionDialog::ShowToolTips()
{
    return true;
}

/// GetSelection
int wxDownloadSelectionDialog::GetSelection() const
{
    return m_distributionListBox->GetSelection();
}

/*!
 * Get bitmap resources
 */

wxBitmap wxDownloadSelectionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxDownloadSelectionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxDownloadSelectionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxDownloadSelectionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxDownloadSelectionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxDownloadSelectionDialog icon retrieval
}


/*!
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wxDownloadSelectionDialog::OnOkUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetSelection() != wxNOT_FOUND);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_VIEW_RELEASE_NOTES
 */

void wxDownloadSelectionDialog::OnViewReleaseNotesClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_distributionListBox->GetSelection() != wxNOT_FOUND)
    {
        wxString releaseNotesUrl = (*m_distributions)[m_distributionListBox->GetSelection()].m_releaseNotesUrl;
        if (!releaseNotesUrl.IsEmpty())
        {
            ViewHTMLFile(releaseNotesUrl);
        }
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_VIEW_RELEASE_NOTES
 */

void wxDownloadSelectionDialog::OnViewReleaseNotesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_distributionListBox->GetSelection() != wxNOT_FOUND && !(*m_distributions)[m_distributionListBox->GetSelection()].m_releaseNotesUrl.IsEmpty());
}

/*
 * View an HTML file
 */

bool wxDownloadSelectionDialog::ViewHTMLFile(const wxString& url)
{
    return UIUtilities::ViewHTMLFile(url);
}
