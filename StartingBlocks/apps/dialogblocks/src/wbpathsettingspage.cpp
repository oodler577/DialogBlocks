/////////////////////////////////////////////////////////////////////////////
// Name:        wbpathsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/09/04 23:26:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"

#include "dialogblocks.h"

#if wbUSE_CONFIGURATION

#include "wbutils.h"
#include "propertyeditor/propertyeditor.h"
#include "wbpathsettingspage.h"
#include "wbmodule.h"

////@begin XPM images
////@end XPM images

/*!
 * wbPathSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbPathSettingsPage, pmSettingsPage )

/*!
 * wbPathSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbPathSettingsPage, pmSettingsPage )

////@begin wbPathSettingsPage event table entries
    EVT_UPDATE_UI( wxID_STATIC, wbPathSettingsPage::OnStaticUpdate )

    EVT_UPDATE_UI( ID_PATH_SETTINGS_PATHS, wbPathSettingsPage::OnPathSettingsPathsUpdate )

    EVT_BUTTON( ID_PATH_SETTINGS_ADD, wbPathSettingsPage::OnPathSettingsAddClick )
    EVT_UPDATE_UI( ID_PATH_SETTINGS_ADD, wbPathSettingsPage::OnPathSettingsAddUpdate )

    EVT_BUTTON( ID_PATH_SETTINGS_DELETE, wbPathSettingsPage::OnPathSettingsDeleteClick )
    EVT_UPDATE_UI( ID_PATH_SETTINGS_DELETE, wbPathSettingsPage::OnPathSettingsDeleteUpdate )

    EVT_BUTTON( ID_PATH_SETTINGS_EDIT, wbPathSettingsPage::OnPathSettingsEditClick )
    EVT_UPDATE_UI( ID_PATH_SETTINGS_EDIT, wbPathSettingsPage::OnPathSettingsEditUpdate )

////@end wbPathSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbPathSettingsPage constructors
 */

wbPathSettingsPage::wbPathSettingsPage( )
{
}

wbPathSettingsPage::wbPathSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

wbPathSettingsPage::~wbPathSettingsPage( )
{
    delete m_data;
    delete m_paths;
}

/*!
 * wbPathSettingsPage creator
 */

bool wbPathSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = new wbPathsPropertyEditorData;
    m_paths = new wbPaths(wxGetApp().GetPaths());

////@begin wbPathSettingsPage member initialisation
////@end wbPathSettingsPage member initialisation

//// @begin wbPathSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbPathSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbPathSettingsPage
 */

void wbPathSettingsPage::CreateControls()
{    
////@begin wbPathSettingsPage content construction
    wbPathSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Paths"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Specify root paths for a variety of tools and compilers, and define your own paths\nto be used in configuration settings."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Paths:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxPropertyEditorCtrl* itemPanel8 = new wxPropertyEditorCtrl( itempmSettingsPage1, ID_PATH_SETTINGS_PATHS, wxDefaultPosition, wxSize(200, 150), wxNO_BORDER|wxPE_NO_MARGINS );
    itemStaticBoxSizer4->Add(itemPanel8, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer9, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itempmSettingsPage1, ID_PATH_SETTINGS_ADD, _("&Add..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton11 = new wxButton( itempmSettingsPage1, ID_PATH_SETTINGS_DELETE, _("&Delete..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton12 = new wxButton( itempmSettingsPage1, ID_PATH_SETTINGS_EDIT, _("&Edit..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

////@end wbPathSettingsPage content construction

}

/// Transfer data to window
bool wbPathSettingsPage::TransferDataToWindow()
{
    pmSettingsPage::TransferDataToWindow();

    m_data->TransferFromPaths(* m_paths);

    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
    editor->ShowData(m_data);

    return true;
}

/// Transfer data from window
bool wbPathSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

    m_data->TransferToPaths(* m_paths);

    if (!(*m_paths == wxGetApp().GetPaths()))
    {
        pmProject* project = pmGetProjectManager().GetSelectedProject();
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

        if (project && dialogModule)
        {
            // Make all configurations dirty, since a path in a makefile may have changed
            dialogModule->SetMakefileDirty(project, NULL, true, true);
        }

        wxGetApp().GetPaths() = *m_paths;
    }

    return true;
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_STATIC
 */

void wbPathSettingsPage::OnStaticUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for wxID_STATIC in wbPathSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for wxID_STATIC in wbPathSettingsPage. 
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_PATHS
 */

void wbPathSettingsPage::OnPathSettingsPathsUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_PATHS in wbPathSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_PATHS in wbPathSettingsPage. 
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_ADD
 */

void wbPathSettingsPage::OnPathSettingsAddClick( wxCommandEvent& event )
{
    wxString str = wxGetTextFromUser(_("Please enter a new path name:"), _("New path"),
        wxEmptyString, this);
    if (!str.IsEmpty())
    {
        if (m_paths->HasPath(str))
            wxMessageBox(_("Sorry, this name is already taken. Please choose another."), _("New path"), wxOK|wxICON_EXCLAMATION, this);
        else
        {
            m_data->TransferToPaths(*m_paths);

            m_paths->AddPath(str, wxEmptyString);

            m_data->TransferFromPaths(*m_paths);
            wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
            editor->ShowData(m_data);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_ADD
 */

void wbPathSettingsPage::OnPathSettingsAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_DELETE
 */

void wbPathSettingsPage::OnPathSettingsDeleteClick( wxCommandEvent& event )
{
    /// Find the selected property
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
    wbProperty* prop = editor->FindSelectedProperty();
    if (prop)
    {
        if (wxYES == wxMessageBox(_("Delete this path?"), _("Delete path"), wxYES_NO|wxICON_QUESTION, this))
        {
            m_data->TransferToPaths(*m_paths);
            m_paths->RemovePath(prop->GetName());
            m_data->TransferFromPaths(*m_paths);
            editor->ShowData(m_data);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_DELETE
 */

void wbPathSettingsPage::OnPathSettingsDeleteUpdate( wxUpdateUIEvent& event )
{
    /// Find the selected property
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
    wbProperty* prop = editor->FindSelectedProperty();
    event.Enable(prop != NULL);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_EDIT
 */

void wbPathSettingsPage::OnPathSettingsEditClick( wxCommandEvent& event )
{
    /// Find the selected property
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
    wbProperty* prop = editor->FindSelectedProperty();
    if (prop)
        editor->EditDetails(this);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_EDIT
 */

void wbPathSettingsPage::OnPathSettingsEditUpdate( wxUpdateUIEvent& event )
{
    /// Find the selected property
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_PATH_SETTINGS_PATHS );
    wbProperty* prop = editor->FindSelectedProperty();
    event.Enable(prop != NULL);
}

/*!
 * Should we show tooltips?
 */

bool wbPathSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbPathSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbPathSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbPathSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbPathSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbPathSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbPathSettingsPage icon retrieval
}


#endif
    // wbUSE_CONFIGURATION
