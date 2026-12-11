/////////////////////////////////////////////////////////////////////////////
// Name:        wbdefaultspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/07/2007 12:39:10
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbdefaultspage.h"
#include "dialogblocks.h"
#include "wbutils.h"
#include "propertyeditor/propertyeditor.h"
#include "wbpathsettingspage.h"
#include "wbmodule.h"

////@begin XPM images
////@end XPM images


/*!
 * wbGlobalDefaultsSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGlobalDefaultsSettingsPage, pmSettingsPage )


/*!
 * wbGlobalDefaultsSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbGlobalDefaultsSettingsPage, pmSettingsPage )

////@begin wbGlobalDefaultsSettingsPage event table entries
    EVT_UPDATE_UI( wxID_STATIC, wbGlobalDefaultsSettingsPage::OnStaticUpdate )

    EVT_UPDATE_UI( ID_DEFAULT_SETTINGS_EDITOR, wbGlobalDefaultsSettingsPage::OnDefaultSettingsEditorUpdate )

////@end wbGlobalDefaultsSettingsPage event table entries

END_EVENT_TABLE()


/*!
 * wbGlobalDefaultsSettingsPage constructors
 */

wbGlobalDefaultsSettingsPage::wbGlobalDefaultsSettingsPage()
{
    Init();
}

wbGlobalDefaultsSettingsPage::wbGlobalDefaultsSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * wbGlobalDefaultsSettingsPage creator
 */

bool wbGlobalDefaultsSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = new wbPropertyStoreData;
    m_properties = wxGetApp().GetDefaultProperties();

#ifdef __WXMSW__
    // Do some choices initialisation
    {
        wxArrayString folders;
        wxString path = wbToolDetector::GetVCVersionedFolder(wxGetApp().GetPaths().GetPath(wxT("MSVCDIR")), & folders);
        wxUnusedVar(path);
        wbProperty* prop = wxGetApp().GetDefaultProperties().GetProperties().FindProperty(wxT("VC++ tools version"));
        if (prop)
        {
            wxString value = prop->GetValue();
            if (!value.IsEmpty() && folders.Index(value) == wxNOT_FOUND)
                folders.Insert(value, 0);
            prop->SetChoices(folders);
        }
    }

    {
        wxArrayString folders;
        wxString path = wbToolDetector::GetPlatformVersionedFolder(wxGetApp().GetPaths().GetPath(wxT("PLATFORMSDK")), & folders);
        wxUnusedVar(path);
        wbProperty* prop = wxGetApp().GetDefaultProperties().GetProperties().FindProperty(wxT("Full Windows SDK version"));
        if (prop)
        {
            wxString value = prop->GetValue();
            if (!value.IsEmpty() && folders.Index(value) == wxNOT_FOUND)
                folders.Insert(value, 0);
            prop->SetChoices(folders);
        }
    }
#endif

//// @begin wbGlobalDefaultsSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbGlobalDefaultsSettingsPage creation
    return true;
}


/*!
 * wbGlobalDefaultsSettingsPage destructor
 */

wbGlobalDefaultsSettingsPage::~wbGlobalDefaultsSettingsPage()
{
    delete m_data;

////@begin wbGlobalDefaultsSettingsPage destruction
////@end wbGlobalDefaultsSettingsPage destruction
}


/*!
 * Member initialisation
 */

void wbGlobalDefaultsSettingsPage::Init()
{
    m_data = NULL;

////@begin wbGlobalDefaultsSettingsPage member initialisation
    m_editorCtrl = NULL;
////@end wbGlobalDefaultsSettingsPage member initialisation
}


/*!
 * Control creation for wbGlobalDefaultsSettingsPage
 */

void wbGlobalDefaultsSettingsPage::CreateControls()
{    
////@begin wbGlobalDefaultsSettingsPage content construction
    wbGlobalDefaultsSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Global Defaults"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Specify the global defaults (stored independently of projects) for various settings. They are used to initialize the values on different settings pages.\n\nFor those settings that are project-wide, such as \"Convert images to XPM\", the global default will affect new projects only.\n\nFor those settings that are per-element, such as \"Use enums for identifiers\", the global default will affect all new elements."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->Wrap(440);
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Settings:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_editorCtrl = new wxPropertyEditorCtrl( itempmSettingsPage1, ID_DEFAULT_SETTINGS_EDITOR, wxDefaultPosition, wxSize(200, 180), wxNO_BORDER|wxPE_NO_MARGINS );
    itemStaticBoxSizer4->Add(m_editorCtrl, 1, wxGROW|wxALL, 5);

////@end wbGlobalDefaultsSettingsPage content construction
}

/// Transfer data to window
bool wbGlobalDefaultsSettingsPage::TransferDataToWindow()
{
    pmSettingsPage::TransferDataToWindow();

    m_data->TransferFromStore(m_properties);

    m_editorCtrl->ShowData(m_data);

    return true;
}

/// Transfer data from window
bool wbGlobalDefaultsSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

    m_data->TransferToStore(m_properties);

    wxGetApp().GetDefaultProperties() = m_properties;

    return true;
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_STATIC
 */

void wbGlobalDefaultsSettingsPage::OnStaticUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for wxID_STATIC in wbGlobalDefaultsSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for wxID_STATIC in wbGlobalDefaultsSettingsPage. 
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_DEFAULT_SETTINGS_EDITOR
 */

void wbGlobalDefaultsSettingsPage::OnDefaultSettingsEditorUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_DEFAULT_SETTINGS_EDITOR in wbGlobalDefaultsSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_DEFAULT_SETTINGS_EDITOR in wbGlobalDefaultsSettingsPage. 
}


/*!
 * Should we show tooltips?
 */

bool wbGlobalDefaultsSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGlobalDefaultsSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGlobalDefaultsSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGlobalDefaultsSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGlobalDefaultsSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGlobalDefaultsSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGlobalDefaultsSettingsPage icon retrieval
}
