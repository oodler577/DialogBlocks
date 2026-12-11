/////////////////////////////////////////////////////////////////////////////
// Name:        driveselectiondlg.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     31/10/2007 10:25:23
// RCS-ID:
// Copyright:   (c) Anthemion Software Ltd.
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "wx/dirdlg.h"
#include "portability/driveselectiondlg.h"
#include "fileutils/fileutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxDriveSelectionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxDriveSelectionDialog, wxDialog )


/*!
 * wxDriveSelectionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxDriveSelectionDialog, wxDialog )

////@begin wxDriveSelectionDialog event table entries
    EVT_BUTTON( ID_DRIVESELECTIONDIALOG_BROWSE, wxDriveSelectionDialog::OnDriveselectiondialogBrowseClick )
    EVT_BUTTON( ID_DRIVESELECTIONDIALOG_NOTREQUIRED, wxDriveSelectionDialog::OnDriveselectiondialogNotrequiredClick )
    EVT_UPDATE_UI( ID_DRIVESELECTIONDIALOG_NOTREQUIRED, wxDriveSelectionDialog::OnDriveselectiondialogNotrequiredUpdate )
    EVT_BUTTON( wxID_OK, wxDriveSelectionDialog::OnOkClick )
////@end wxDriveSelectionDialog event table entries

END_EVENT_TABLE()


/*!
 * wxDriveSelectionDialog constructors
 */

wxDriveSelectionDialog::wxDriveSelectionDialog()
{
    Init();
}

wxDriveSelectionDialog::wxDriveSelectionDialog( const wxString& externalDrive, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(externalDrive, parent, id, caption, pos, size, style);
}


/*!
 * wcDriveSelectionDialog creator
 */

bool wxDriveSelectionDialog::Create( const wxString& externalDrive, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_drive = externalDrive;

#ifdef __WXMAC__
    SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxDriveSelectionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxDriveSelectionDialog creation

#ifdef __WXMSW__
    SetIcon(wxIcon(wxT("writerscafe_icn")));
#endif
    return true;
}


/*!
 * wxDriveSelectionDialog destructor
 */

wxDriveSelectionDialog::~wxDriveSelectionDialog()
{
////@begin wxDriveSelectionDialog destruction
////@end wxDriveSelectionDialog destruction
}


/*!
 * Member initialisation
 */

void wxDriveSelectionDialog::Init()
{
////@begin wxDriveSelectionDialog member initialisation
    m_canIgnoreDrive = true;
    m_driveComboBox = NULL;
////@end wxDriveSelectionDialog member initialisation
}


/*!
 * Control creation for wcDriveSelectionDialog
 */

void wxDriveSelectionDialog::CreateControls()
{
////@begin wxDriveSelectionDialog content construction
    wxDriveSelectionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Drive Selection"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("This program needs to know what drive to use for your work and settings.\n\nIf you no longer wish to use an external drive for these, press Not Required and you won't be prompted again."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->Wrap(wxDLG_UNIT(itemDialog1, wxSize(267, -1)).x);
    itemBoxSizer3->Add(itemStaticText5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Drive:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText8, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_driveComboBoxStrings;
    m_driveComboBox = new wxComboBox( itemDialog1, ID_DRIVESELECTIONDIALOG_DRIVE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(93, -1)), m_driveComboBoxStrings, wxCB_DROPDOWN );
    m_driveComboBox->SetHelpText(_("The drive to use for settings and work."));
    if (wxDriveSelectionDialog::ShowToolTips())
        m_driveComboBox->SetToolTip(_("The drive to use for settings and work."));
    itemBoxSizer7->Add(m_driveComboBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_DRIVESELECTIONDIALOG_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to browse for a drive."));
    if (wxDriveSelectionDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Click to browse for a drive."));
    itemBoxSizer7->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer12, 0, wxALIGN_RIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_DRIVESELECTIONDIALOG_NOTREQUIRED, _("Not Required"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Click to restore normal working without an external drive."));
    if (wxDriveSelectionDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Click to restore normal working without an external drive."));
    itemBoxSizer12->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Click to quit the program."));
    if (wxDriveSelectionDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Click to quit the program."));
    itemBoxSizer12->Add(itemButton14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemButton15->SetHelpText(_("Click to confirm your selection."));
    if (wxDriveSelectionDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Click to confirm your selection."));
    itemBoxSizer12->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    // Set validators
    m_driveComboBox->SetValidator( wxGenericValidator(& m_drive) );
////@end wxDriveSelectionDialog content construction

    UIUtilities::FixBoldHeadings(this, true);
}

/// Transfer data
bool wxDriveSelectionDialog::TransferDataToWindow()
{
    //wxString oldValue = m_driveComboBox->GetValue();

    m_driveComboBox->Clear();

    wxArrayString paths, names;

    // Get available drives
    FileUtilities::GetAvailableDrives(paths, names, true /* removable only */);

    size_t i;
    for (i = 0; i < paths.GetCount(); i++)
    {
        m_driveComboBox->Append(paths[i]);
    }
    if (m_driveComboBox->GetCount() > 0)
        m_driveComboBox->SetSelection(0);

    wxDialog::TransferDataToWindow();

#if 0
    if (!oldValue.IsEmpty())
        m_driveComboBox->SetValue(oldValue);
    else if (!wxGetApp().m_externalDrive.IsEmpty())
        m_driveComboBox->SetValue(wxGetApp().m_externalDrive);
#endif
    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxDriveSelectionDialog::ShowToolTips()
{
    // This dialog can be shown before adequate initialisation
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxDriveSelectionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxDriveSelectionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxDriveSelectionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxDriveSelectionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxDriveSelectionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxDriveSelectionDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRIVESELECTIONDIALOG_BROWSE
 */

void wxDriveSelectionDialog::OnDriveselectiondialogBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString path = m_driveComboBox->GetValue();
    wxDirDialog dialog(wxGetTopLevelParent(this), _("Drive Path"), path, wxDD_DIR_MUST_EXIST);
    if (dialog.ShowModal())
    {
        path = dialog.GetPath();
        m_driveComboBox->SetValue(path);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxDriveSelectionDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    if (m_drive.IsEmpty() || !FileUtilities::DriveExists(m_drive))
    {
        wxMessageBox(_("Sorry, this drive does not exist. Perhaps you forgot to plug it in."), _("Drive Selection"), wxOK|wxICON_INFORMATION, this);

        // Refresh the drives in case we just plugged in
        TransferDataToWindow();
        return;
    }

    EndModal(wxID_OK);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRIVESELECTIONDIALOG_NOTREQUIRED
 */

void wxDriveSelectionDialog::OnDriveselectiondialogNotrequiredClick( wxCommandEvent& WXUNUSED(event) )
{
    EndModal(ID_DRIVESELECTIONDIALOG_NOTREQUIRED);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_DRIVESELECTIONDIALOG_NOTREQUIRED
 */

void wxDriveSelectionDialog::OnDriveselectiondialogNotrequiredUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_canIgnoreDrive);
}

