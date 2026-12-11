/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewproject.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/statline.h>
#include <wx/valgen.h>
#include <wx/file.h>
#include <wx/cshelp.h>

#include "wbnewproject.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbNewProjectDialog type definition
 */

IMPLEMENT_CLASS( wbNewProjectDialog, wxDialog )

/*!
 * wbNewProjectDialog event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectDialog, wxDialog )
////@begin wbNewProjectDialog event table entries
    EVT_TEXT( ID_NEW_PROJECT_FILENAME, wbNewProjectDialog::OnNewProjectFilenameUpdated )

    EVT_BUTTON( ID_NEW_PROJECT_BROWSE, wbNewProjectDialog::OnNewProjectBrowse )
    EVT_UPDATE_UI( ID_NEW_PROJECT_BROWSE, wbNewProjectDialog::OnUpdateNewProjectBrowse )

    EVT_BUTTON( wxID_OK, wbNewProjectDialog::OnOkClick )
    EVT_UPDATE_UI( wxID_OK, wbNewProjectDialog::OnOkUpdate )

    EVT_BUTTON( wxID_CANCEL, wbNewProjectDialog::OnCancelClick )
    EVT_UPDATE_UI( wxID_CANCEL, wbNewProjectDialog::OnCancelUpdate )

    EVT_BUTTON( wxID_HELP, wbNewProjectDialog::OnHelpClick )

////@end wbNewProjectDialog event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectDialog constructor
 */

wbNewProjectDialog::wbNewProjectDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbNewProjectDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbNewProjectDialog creation
}

/*!
 * Control creation for c:\projects\blocks\StartingBlocks\components\dialogblocks\src\wbnewproject.cpp
 */

void wbNewProjectDialog::CreateControls()
{    
////@begin wbNewProjectDialog content construction
    wbNewProjectDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please enter some details for your new project."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticLine* itemStaticLine5 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine5, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("Select a filename for the project, with extension .pjd. You may\nwish to create a new folder for the project, since DialogBlocks\nwill generate a number of files."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl8 = new wxTextCtrl( itemDialog1, ID_NEW_PROJECT_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl8->SetHelpText(_("The full path for the new project."));
    if (wbNewProjectDialog::ShowToolTips())
        itemTextCtrl8->SetToolTip(_("The full path for the new project."));
    itemBoxSizer7->Add(itemTextCtrl8, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_NEW_PROJECT_BROWSE, _("Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to browse for a filename."));
    if (wbNewProjectDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Click to browse for a filename."));
    itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("Your name. This is optional."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl11 = new wxTextCtrl( itemDialog1, ID_NEW_PROJECT_USER_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl11->SetHelpText(_("Your name."));
    if (wbNewProjectDialog::ShowToolTips())
        itemTextCtrl11->SetToolTip(_("Your name."));
    itemBoxSizer3->Add(itemTextCtrl11, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("A copyright string for your generated code. This is optional."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl13 = new wxTextCtrl( itemDialog1, ID_NEW_PROJECT_COPYRIGHT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl13->SetHelpText(_("An optional copyright string."));
    if (wbNewProjectDialog::ShowToolTips())
        itemTextCtrl13->SetToolTip(_("An optional copyright string."));
    itemBoxSizer3->Add(itemTextCtrl13, 0, wxGROW|wxALL, 5);

    wxStaticLine* itemStaticLine14 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine14, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer15 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer15, 0, wxGROW|wxALL, 5);
    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetDefault();
    itemButton16->SetHelpText(_("Click to create the project."));
    if (wbNewProjectDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to create the project."));
    itemStdDialogButtonSizer15->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Click to cancel creation of the project."));
    if (wbNewProjectDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Click to cancel creation of the project."));
    itemStdDialogButtonSizer15->AddButton(itemButton17);

    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Click to get more help."));
    if (wbNewProjectDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Click to get more help."));
    itemStdDialogButtonSizer15->AddButton(itemButton18);

    itemStdDialogButtonSizer15->Realize();

////@end wbNewProjectDialog content construction

    FindWindow(ID_NEW_PROJECT_FILENAME)->SetValidator(wxGenericValidator(& m_filename));
    FindWindow(ID_NEW_PROJECT_USER_NAME)->SetValidator(wxGenericValidator(& m_userName));
    FindWindow(ID_NEW_PROJECT_COPYRIGHT)->SetValidator(wxGenericValidator(& m_userCopyright));

    Centre();
}



/*!
 * Should we show tooltips?
 */

bool wbNewProjectDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Event handler for wxID_OK
 */

void wbNewProjectDialog::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();

    if (m_filename.IsEmpty())
    {
        wxMessageBox(_("Please enter a filename for the project."), _("Create Project"), wxOK|wxICON_INFORMATION, this);
        return;
    }

    if (wxDirExists(m_filename))
    {
        wxMessageBox(_("Sorry, this is a directory name. Please enter a filename in an existing directory."), _("Create Project"), wxOK|wxICON_INFORMATION, this);
        return;
    }

    if (!wxIsAbsolutePath(m_filename))
    {
        wxMessageBox(_("Please enter an absolute filename."), _("Create Project"), wxOK|wxICON_INFORMATION, this);
        return;
    }

    if (wxFileExists(m_filename))
    {
        if (wxNO == wxMessageBox(_("This file exists. Overwrite?"), _("Create Project"), wxYES_NO|wxICON_QUESTION, this))
        {
            return;
        }
    }

    // Try to create the file
    {
        wxLogNull logNull;
        wxFile file(m_filename, wxFile::write);
        if (!file.IsOpened())
        {
            wxMessageBox(_("Sorry, this file could not be created. Please try another."), _("Create Project"), wxOK|wxICON_INFORMATION, this);
            return;
        }
        else
        {
            file.Close();
            wxRemoveFile(m_filename);
        }
    }

    // Replace with custom code
    event.Skip();
}

/*!
 * Update event handler for wxID_OK
 */

void wbNewProjectDialog::OnOkUpdate( wxUpdateUIEvent& event )
{
    // Replace with custom code
    event.Skip();
}

/*!
 * Event handler for wxID_CANCEL
 */

void wbNewProjectDialog::OnCancelClick( wxCommandEvent& event )
{
    // Replace with custom code
    event.Skip();
}

/*!
 * Update event handler for wxID_CANCEL
 */

void wbNewProjectDialog::OnCancelUpdate( wxUpdateUIEvent& event )
{
    // Replace with custom code
    event.Skip();
}

/*!
 * Event handler for wxID_HELP
 */

void wbNewProjectDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxT("New project dialog"), this);
}

/*!
 * Event handler for ID_NEW_PROJECT_BROWSE
 */

void wbNewProjectDialog::OnNewProjectBrowse( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_NEW_PROJECT_FILENAME );

    wxString filename = textCtrl->GetValue();

    wxString filter = wxT("PJD file (*.pjd)|*.pjd");

    wxFileDialog dialog(GetParent(),
                _("Choose a DialogBlocks project filename"),
                wxPathOnly(filename),
                wxFileNameFromPath(filename),
                filter,
                wxFD_SAVE);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        textCtrl->SetValue(filename);
    }
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_PROJECT_FILENAME
 */

void wbNewProjectDialog::OnNewProjectFilenameUpdated( wxCommandEvent& event )
{
    // Insert custom code here
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_NEW_PROJECT_BROWSE
 */

void wbNewProjectDialog::OnUpdateNewProjectBrowse( wxUpdateUIEvent& event )
{
    // Insert custom code here
    event.Skip();
}


