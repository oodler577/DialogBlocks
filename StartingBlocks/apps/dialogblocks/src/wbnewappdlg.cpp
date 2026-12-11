/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewappdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/07/04 10:56:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbnewappdlg.h"
#include "wbutils.h"
#include "wbmodule.h"
#include "dialogblocks.h"

////@begin XPM images
////@end XPM images

/*!
 * wbNewAppDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewAppDialog, wxDialog )

/*!
 * wbNewAppDialog event table definition
 */

BEGIN_EVENT_TABLE( wbNewAppDialog, wxDialog )

////@begin wbNewAppDialog event table entries
    EVT_UPDATE_UI( wxID_STATIC, wbNewAppDialog::OnStaticUpdate )

    EVT_UPDATE_UI( ID_NEW_APP_NAME, wbNewAppDialog::OnNewAppNameUpdate )

    EVT_UPDATE_UI( ID_NEW_APP_HEADER_FILENAME, wbNewAppDialog::OnNewAppHeaderFilenameUpdate )

    EVT_UPDATE_UI( ID_NEW_APP_IMPLEMENTATION_FILENAME, wbNewAppDialog::OnNewAppImplementationFilenameUpdate )

    EVT_BUTTON( wxID_OK, wbNewAppDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbNewAppDialog::OnHelpClick )

////@end wbNewAppDialog event table entries

END_EVENT_TABLE()

/*!
 * wbNewAppDialog constructors
 */

wbNewAppDialog::wbNewAppDialog( )
{
}

wbNewAppDialog::wbNewAppDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wbNewAppDialog creator
 */

bool wbNewAppDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbNewAppDialog member initialisation
    m_appClassHeader = wxT("app.h");
    m_appClassImplementation = wxT("app.cpp");
    m_appClassName = wxT("Application");
////@end wbNewAppDialog member initialisation

////@begin wbNewAppDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbNewAppDialog creation
    return TRUE;
}

/// Set suggested names
void wbNewAppDialog::SetSuggestedNames(const wxString& projectName)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    dialogModule->GetSuggestedAppObjectNames(projectName, m_appClassName, m_appClassImplementation, m_appClassHeader);
}

/*!
 * Control creation for wbNewAppDialog
 */

void wbNewAppDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbNewAppDialog content construction
    wbNewAppDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itemDialog1, wxID_ANY, _("Application class"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please enter some details for your new application class."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Application class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl8 = new wxTextCtrl( itemDialog1, ID_NEW_APP_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl8->SetHelpText(_("The application class name."));
    if (wbNewAppDialog::ShowToolTips())
        itemTextCtrl8->SetToolTip(_("The application class name."));
    itemStaticBoxSizer4->Add(itemTextCtrl8, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("Application class &header filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl10 = new wxTextCtrl( itemDialog1, ID_NEW_APP_HEADER_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl10->SetHelpText(_("The application class header filename."));
    if (wbNewAppDialog::ShowToolTips())
        itemTextCtrl10->SetToolTip(_("The application class header filename."));
    itemStaticBoxSizer4->Add(itemTextCtrl10, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("Application class &implementation filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl12 = new wxTextCtrl( itemDialog1, ID_NEW_APP_IMPLEMENTATION_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl12->SetHelpText(_("The application class implementation filename."));
    if (wbNewAppDialog::ShowToolTips())
        itemTextCtrl12->SetToolTip(_("The application class implementation filename."));
    itemStaticBoxSizer4->Add(itemTextCtrl12, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer13 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer13, 0, wxGROW|wxALL, 5);
    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemButton14->SetHelpText(_("Click to create the application class."));
    if (wbNewAppDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Click to create the application class."));
    itemStdDialogButtonSizer13->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Click to cancel creation of the application class."));
    if (wbNewAppDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Click to cancel creation of the application class."));
    itemStdDialogButtonSizer13->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Click to get help on this dialog."));
    if (wbNewAppDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to get help on this dialog."));
    itemStdDialogButtonSizer13->AddButton(itemButton16);

    itemStdDialogButtonSizer13->Realize();

    // Set validators
    itemTextCtrl8->SetValidator( wxGenericValidator(& m_appClassName) );
    itemTextCtrl10->SetValidator( wxGenericValidator(& m_appClassHeader) );
    itemTextCtrl12->SetValidator( wxGenericValidator(& m_appClassImplementation) );
////@end wbNewAppDialog content construction
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_STATIC
 */

void wbNewAppDialog::OnStaticUpdate( wxUpdateUIEvent& event )
{
    // Insert custom code here
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_CLASS_NAME
 */

void wbNewAppDialog::OnNewAppNameUpdate( wxUpdateUIEvent& event )
{
    // Insert custom code here
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_HEADER_FILENAME
 */

void wbNewAppDialog::OnNewAppHeaderFilenameUpdate( wxUpdateUIEvent& event )
{
    // Insert custom code here
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_IMPLEMENTATION_FILENAME
 */

void wbNewAppDialog::OnNewAppImplementationFilenameUpdate( wxUpdateUIEvent& event )
{
    // Insert custom code here
    event.Skip();
}

/*!
 * Should we show tooltips?
 */

bool wbNewAppDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewAppDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewAppDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewAppDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewAppDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewAppDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewAppDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbNewAppDialog::OnHelpClick( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("New application class dialog"));

    wxGetApp().ShowHelp(topic, this);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbNewAppDialog::OnOkClick( wxCommandEvent& event )
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (dialogModule && project)
    {
        wxTextCtrl* cppFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_APP_IMPLEMENTATION_FILENAME);
        wxTextCtrl* hFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_APP_HEADER_FILENAME);

        wxArrayString filenames;
        wxString cppStr = cppFilenameCtrl->GetValue();
        wxString hStr = hFilenameCtrl->GetValue();

        if (!cppStr.IsEmpty())
            filenames.Add(cppStr);
        if (!hStr.IsEmpty())
            filenames.Add(hStr);

        size_t i;
        for (i =0; i < filenames.GetCount(); i++)
        {
            wxString msg;
            if (dialogModule->FilenameWasUsed(project, filenames[i], NULL, msg))
            {
                wxMessageBox(msg, _("New Application Class"), wxICON_EXCLAMATION|wxOK, this);
                return;
            }
        }        
    }
    TransferDataFromWindow();
    EndModal(wxID_OK);

}


