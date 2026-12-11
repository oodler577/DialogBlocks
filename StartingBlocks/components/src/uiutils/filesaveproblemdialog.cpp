/////////////////////////////////////////////////////////////////////////////
// Name:        filesaveproblemdialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     09/07/2008 08:46:39
// RCS-ID:
// Copyright:   (c) Anthemion Software Ltd.
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/filesaveproblemdialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxFileSaveProblemDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxFileSaveProblemDialog, wxScrollingDialog )


/*!
 * wxFileSaveProblemDialog event table definition
 */

BEGIN_EVENT_TABLE( wxFileSaveProblemDialog, wxScrollingDialog )

////@begin wxFileSaveProblemDialog event table entries
    EVT_UPDATE_UI( ID_SAVEPROBLEM_NEWFILENAME, wxFileSaveProblemDialog::OnSaveproblemNewfilenameUpdate )
    EVT_BUTTON( ID_SAVEPROBLEM_BROWSE, wxFileSaveProblemDialog::OnSaveproblemBrowseClick )
    EVT_UPDATE_UI( ID_SAVEPROBLEM_BROWSE, wxFileSaveProblemDialog::OnSaveproblemBrowseUpdate )
    EVT_BUTTON( wxID_OK, wxFileSaveProblemDialog::OnOkClick )
////@end wxFileSaveProblemDialog event table entries

END_EVENT_TABLE()


/*!
 * wxFileSaveProblemDialog constructors
 */

wxFileSaveProblemDialog::wxFileSaveProblemDialog()
{
    Init();
}

wxFileSaveProblemDialog::wxFileSaveProblemDialog( const wxString& toolTitle, const wxString& wildCard, const wxString& originalPath, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(toolTitle, wildCard, originalPath, parent, id, caption, pos, size, style);
}


/*!
 * wcFileSaveProblemDialog creator
 */

bool wxFileSaveProblemDialog::Create( const wxString& toolTitle, const wxString& wildCard, const wxString& originalPath, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_toolTitle = toolTitle;
    m_wildcard = wildCard;
    m_originalPath = originalPath;

////@begin wxFileSaveProblemDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxFileSaveProblemDialog creation
    return true;
}

/*!
 * wxFileSaveProblemDialog destructor
 */

wxFileSaveProblemDialog::~wxFileSaveProblemDialog()
{
////@begin wxFileSaveProblemDialog destruction
////@end wxFileSaveProblemDialog destruction
}


/*!
 * Member initialisation
 */

void wxFileSaveProblemDialog::Init()
{
////@begin wxFileSaveProblemDialog member initialisation
    m_dialogTitleCtrl = NULL;
    m_originalFilenameCtrl = NULL;
    m_tryAgainCtrl = NULL;
    m_continueCtrl = NULL;
    m_cancelCtrl = NULL;
    m_differentLocationCtrl = NULL;
    m_alternateLocationFilenameCtrl = NULL;
////@end wxFileSaveProblemDialog member initialisation
}

/*!
 * Control creation for wcFileSaveProblemDialog
 */

void wxFileSaveProblemDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxFileSaveProblemDialog content construction
    wxFileSaveProblemDialog* itemScrollingDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrollingDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_dialogTitleCtrl = new wxStaticText( itemScrollingDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_dialogTitleCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer3->Add(m_dialogTitleCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Sorry, there was a problem writing to this file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_originalFilenameCtrl = new wxTextCtrl( itemScrollingDialog1, ID_SAVEPROBLEM_ORIGINALFILE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(233, -1)), wxTE_READONLY );
    itemBoxSizer3->Add(m_originalFilenameCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("This might be because the file is read-only, the disk is full, or the disk has been removed. Please select an option from the choices below, and then press OK."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText8->Wrap(wxDLG_UNIT(itemScrollingDialog1, wxSize(233, -1)).x);
    itemBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer10 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer10, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_tryAgainCtrl = new wxRadioButton( itemScrollingDialog1, ID_SAVEPROBLEM_TRYAGAIN, _("Try again"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_tryAgainCtrl->SetValue(true);
    itemFlexGridSizer10->Add(m_tryAgainCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Try to write to this location again."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer10->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_continueCtrl = new wxRadioButton( itemScrollingDialog1, ID_SAVEPROBLEM_CONTINUE, _("Continue anyway"), wxDefaultPosition, wxDefaultSize, 0 );
    m_continueCtrl->SetValue(false);
    itemFlexGridSizer10->Add(m_continueCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Continue as if the file had been saved."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer10->Add(itemStaticText14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_cancelCtrl = new wxRadioButton( itemScrollingDialog1, ID_SAVEPROBLEM_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    m_cancelCtrl->SetValue(false);
    itemFlexGridSizer10->Add(m_cancelCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Cancel the operation (this may prevent a close operation)."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText16->Wrap(wxDLG_UNIT(itemScrollingDialog1, wxSize(133, -1)).x);
    itemFlexGridSizer10->Add(itemStaticText16, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_differentLocationCtrl = new wxRadioButton( itemScrollingDialog1, ID_SAVEPROBLEM_NEWLOCATION, _("Save to a different location"), wxDefaultPosition, wxDefaultSize, 0 );
    m_differentLocationCtrl->SetValue(false);
    itemFlexGridSizer10->Add(m_differentLocationCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Choose a new location by clicking '...' below."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer10->Add(itemStaticText18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer19, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer19->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_alternateLocationFilenameCtrl = new wxTextCtrl( itemScrollingDialog1, ID_SAVEPROBLEM_NEWFILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(m_alternateLocationFilenameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton22 = new wxButton( itemScrollingDialog1, ID_SAVEPROBLEM_BROWSE, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemBoxSizer19->Add(itemButton22, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer24 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer24, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);
    wxButton* itemButton25 = new wxButton( itemScrollingDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer24->AddButton(itemButton25);

    itemStdDialogButtonSizer24->Realize();

    // Set validators
    m_alternateLocationFilenameCtrl->SetValidator( wxGenericValidator(& m_alternatePath) );
////@end wxFileSaveProblemDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    m_dialogTitleCtrl->SetLabel(m_toolTitle);
    m_originalFilenameCtrl->SetValue(m_originalPath);
}


/*!
 * Should we show tooltips?
 */

bool wxFileSaveProblemDialog::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxFileSaveProblemDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxFileSaveProblemDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxFileSaveProblemDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxFileSaveProblemDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxFileSaveProblemDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxFileSaveProblemDialog icon retrieval
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SAVEPROBLEM_NEWFILENAME
 */

void wxFileSaveProblemDialog::OnSaveproblemNewfilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_differentLocationCtrl->GetValue());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SAVEPROBLEM_BROWSE
 */

void wxFileSaveProblemDialog::OnSaveproblemBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString alternatePath = m_alternateLocationFilenameCtrl->GetValue();
    if (alternatePath.IsEmpty())
        alternatePath = m_originalPath;

    wxString alternateFilename = wxFileNameFromPath(alternatePath);
    wxString alternateDir = wxPathOnly(alternatePath);

    wxFileDialog dialog(this, _("New Location"), alternateDir, alternateFilename, m_wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_alternateLocationFilenameCtrl->SetValue(dialog.GetPath());
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SAVEPROBLEM_BROWSE
 */

void wxFileSaveProblemDialog::OnSaveproblemBrowseUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_differentLocationCtrl->GetValue());
}

/// Get selected option
int wxFileSaveProblemDialog::GetOption() const
{
    if (m_tryAgainCtrl->GetValue())
        return ID_SAVEPROBLEM_TRYAGAIN;
    else if (m_continueCtrl->GetValue())
        return ID_SAVEPROBLEM_CONTINUE;
    else if (m_cancelCtrl->GetValue())
        return ID_SAVEPROBLEM_CANCEL;
    else if (m_differentLocationCtrl->GetValue())
        return ID_SAVEPROBLEM_NEWLOCATION;
    else
        return 0;
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxFileSaveProblemDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    if (GetOption() == ID_SAVEPROBLEM_NEWLOCATION && m_alternatePath.IsEmpty())
    {
        wxMessageBox(_("Please specify an alternative location."), SYMBOL_WXFILESAVEPROBLEMDIALOG_TITLE, wxICON_EXCLAMATION|wxOK, this);
        return;
    }

    EndModal(wxID_OK);
}

/// Disable the alternate location option
void wxFileSaveProblemDialog::DisableAlternateLocation()
{
    if (m_differentLocationCtrl)
        m_differentLocationCtrl->Enable(false);
}

