/////////////////////////////////////////////////////////////////////////////
// Name:        wbappsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/06/04 09:57:19
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#if defined(__GNUG__) && !defined(__APPLE__)
#pragma implementation "wbappsettingspage.h"
#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
////@end includes

#include "wx/valgen.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "wbmodule.h"
#include "wbutils.h"

#include "wbappsettingspage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbAppSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbAppSettingsPage, pmSettingsPage )

/*!
 * wbAppSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbAppSettingsPage, pmSettingsPage )

////@begin wbAppSettingsPage event table entries
    EVT_UPDATE_UI( ID_APP_SETTINGS_GENERATE, wbAppSettingsPage::OnAppSettingsGenerateUpdate )

    EVT_UPDATE_UI( ID_APP_SETTINGS_STATIC, wbAppSettingsPage::OnAppSettingsStaticUpdate )

    EVT_UPDATE_UI( ID_APP_SETTINGS_CLASS_NAME, wbAppSettingsPage::OnAppSettingsClassNameUpdate )

    EVT_UPDATE_UI( ID_APP_SETTINGS_HEADER_FILENAME, wbAppSettingsPage::OnAppSettingsHeaderFilenameUpdate )

    EVT_UPDATE_UI( ID_APP_SETTINGS_IMPLEMENTATION_FILENAME, wbAppSettingsPage::OnAppSettingsImplementationFilenameUpdate )

////@end wbAppSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbAppSettingsPage constructors
 */

wbAppSettingsPage::wbAppSettingsPage( )
{
}

wbAppSettingsPage::wbAppSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbAppSettingsPage creator
 */

bool wbAppSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbAppSettingsPage member initialisation
////@end wbAppSettingsPage member initialisation

////@begin wbAppSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbAppSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbAppSettingsPage
 */

void wbAppSettingsPage::CreateControls()
{    
////@begin wbAppSettingsPage content construction
    wbAppSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxStaticBox* itemStaticBoxSizer3Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Application class"));
    wxStaticBoxSizer* itemStaticBoxSizer3 = new wxStaticBoxSizer(itemStaticBoxSizer3Static, wxVERTICAL);
    itemBoxSizer2->Add(itemStaticBoxSizer3, 1, wxGROW|wxALL, 5);

    wxCheckBox* itemCheckBox4 = new wxCheckBox( itempmSettingsPage1, ID_APP_SETTINGS_GENERATE, _("&Generate application class"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox4->SetValue(false);
    itemCheckBox4->SetHelpText(_("Check to generate an application class."));
    if (wbAppSettingsPage::ShowToolTips())
        itemCheckBox4->SetToolTip(_("Check to generate an application class."));
    itemStaticBoxSizer3->Add(itemCheckBox4, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itempmSettingsPage1, ID_APP_SETTINGS_STATIC, _("&Application class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl7 = new wxTextCtrl( itempmSettingsPage1, ID_APP_SETTINGS_CLASS_NAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl7->SetHelpText(_("The application class name."));
    if (wbAppSettingsPage::ShowToolTips())
        itemTextCtrl7->SetToolTip(_("The application class name."));
    itemStaticBoxSizer3->Add(itemTextCtrl7, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itempmSettingsPage1, ID_APP_SETTINGS_STATIC, _("Application class &header filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl9 = new wxTextCtrl( itempmSettingsPage1, ID_APP_SETTINGS_HEADER_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl9->SetHelpText(_("The application class header filename."));
    if (wbAppSettingsPage::ShowToolTips())
        itemTextCtrl9->SetToolTip(_("The application class header filename."));
    itemStaticBoxSizer3->Add(itemTextCtrl9, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itempmSettingsPage1, ID_APP_SETTINGS_STATIC, _("Application class &implementation filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer3->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl11 = new wxTextCtrl( itempmSettingsPage1, ID_APP_SETTINGS_IMPLEMENTATION_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl11->SetHelpText(_("The application class implementation filename."));
    if (wbAppSettingsPage::ShowToolTips())
        itemTextCtrl11->SetToolTip(_("The application class implementation filename."));
    itemStaticBoxSizer3->Add(itemTextCtrl11, 0, wxGROW|wxALL, 5);

////@end wbAppSettingsPage content construction

    wbDialogModuleClientData* clientData = NULL;
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);

    if (clientData)
    {
        wxTextCtrl* classCtrl = (wxTextCtrl*) FindWindow(ID_APP_SETTINGS_CLASS_NAME);
        wxTextCtrl* headerCtrl = (wxTextCtrl*) FindWindow(ID_APP_SETTINGS_HEADER_FILENAME);
        wxTextCtrl* implCtrl = (wxTextCtrl*) FindWindow(ID_APP_SETTINGS_IMPLEMENTATION_FILENAME);
        wxCheckBox* generateCtrl = (wxCheckBox*) FindWindow(ID_APP_SETTINGS_GENERATE);

        classCtrl->SetValidator(wxGenericValidator(& clientData->m_appClassName));
        headerCtrl->SetValidator(wxGenericValidator(& clientData->m_appClassHeader));
        implCtrl->SetValidator(wxGenericValidator(& clientData->m_appClassImplementation));
        generateCtrl->SetValidator(wxGenericValidator(& clientData->m_generateAppClass));
    }
}

/*!
 * Should we show tooltips?
 */

bool wbAppSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbAppSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbAppSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbAppSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbAppSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbAppSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbAppSettingsPage icon retrieval
}
/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_STATIC
 */

void wbAppSettingsPage::OnAppSettingsStaticUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* generateCtrl = (wxCheckBox*) FindWindow(ID_APP_SETTINGS_GENERATE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_CLASS_NAME
 */

void wbAppSettingsPage::OnAppSettingsClassNameUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* generateCtrl = (wxCheckBox*) FindWindow(ID_APP_SETTINGS_GENERATE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_HEADER_FILENAME
 */

void wbAppSettingsPage::OnAppSettingsHeaderFilenameUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* generateCtrl = (wxCheckBox*) FindWindow(ID_APP_SETTINGS_GENERATE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_IMPLEMENTATION_FILENAME
 */

void wbAppSettingsPage::OnAppSettingsImplementationFilenameUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* generateCtrl = (wxCheckBox*) FindWindow(ID_APP_SETTINGS_GENERATE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCtrl->GetValue());
}
/*!
 * wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_GENERATE
 */

void wbAppSettingsPage::OnAppSettingsGenerateUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}


