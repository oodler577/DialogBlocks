/////////////////////////////////////////////////////////////////////////////
// Name:        wbconfigpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/16/04 22:32:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBCONFIGPAGE_H_
#define _WBCONFIGPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "symbols.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

class wbConfigPropertyEditorData;
class wbConfigDataDocument;

#if wbUSE_PROPERTYGRID
class wxPropertyGridEvent;
#endif

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_CONFIGURATION_SETTINGS 4000
#define ID_CONFIG_SETTINGS_STATIC 4001
#define ID_CONFIGURATION_SETTINGS_CONFIGS 4002
#define ID_CONFIGURATION_SETTINGS_ADD 4003
#define ID_CONFIGURATION_SETTINGS_ADD_STANDARD 4004
#define ID_CONFIGURATION_SETTINGS_DELETE 4005
#define ID_CONFIGURATION_SETTINGS_RENAME 4006
#define ID_CONFIGURATION_SETTINGS_IMPORT 4007
#define ID_CONFIGURATION_SETTINGS_ABOUT 4008
#define ID_CONFIGURATION_SETTINGS_PROPERTIES 4010
#define ID_CONFIGURATION_SETTINGS_STATUSMSG 4011
#define ID_CONFIGURATION_SETTINGS_EXPANDMSG 4012
#define ID_CONFIGURATION_SETTINGS_EXPAND_SETTING 4013
#define SYMBOL_WBCONFIGURATIONSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCONFIGURATIONSETTINGSPAGE_TITLE _("Configuration Settings Page")
#define SYMBOL_WBCONFIGURATIONSETTINGSPAGE_IDNAME ID_CONFIGURATION_SETTINGS
#define SYMBOL_WBCONFIGURATIONSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBCONFIGURATIONSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
#ifndef wxFIXED_MINSIZE
#define wxFIXED_MINSIZE 0
#endif

#define wbCONFIG_PAGE_STYLE_FULL    1
#define wbCONFIG_PAGE_STYLE_MINIMAL 2

/*!
 * wbConfigurationSettingsPage class declaration
 */

class wbConfigurationSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbConfigurationSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbConfigurationSettingsPage( );
    wbConfigurationSettingsPage( int pageStyle, pmProject* project, wxWindow* parent, wxWindowID id = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_SIZE, long style = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_STYLE );
    ~wbConfigurationSettingsPage( );

    /// Creation
    bool Create( int pageStyle, pmProject* project, wxWindow* parent, wxWindowID id = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_SIZE, long style = SYMBOL_WBCONFIGURATIONSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill configurations
    void FillConfigs();

    /// Show config
    void ShowConfig(wbConfigDataDocument* doc);

    /// Transfer data
    bool TransferDataFromWindow();
    
    /// Set the configs to modify as well as the current one
    void ApplyCheckedConfigs();

////@begin wbConfigurationSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_CONFIG_SETTINGS_STATIC
    void OnConfigSettingsStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
    void OnConfigurationSettingsConfigsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
    void OnConfigurationSettingsConfigsToggled( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
    void OnConfigurationSettingsConfigsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ADD
    void OnConfigurationSettingsAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ADD
    void OnConfigurationSettingsAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ADD_STANDARD
    void OnConfigurationSettingsAddStandardClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ADD_STANDARD
    void OnConfigurationSettingsAddStandardUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_DELETE
    void OnConfigurationSettingsDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_DELETE
    void OnConfigurationSettingsDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_RENAME
    void OnConfigurationSettingsRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_RENAME
    void OnConfigurationSettingsRenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_IMPORT
    void OnConfigurationSettingsImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_IMPORT
    void OnConfigurationSettingsImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ABOUT
    void OnConfigurationSettingsAboutClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ABOUT
    void OnConfigurationSettingsAboutUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_PROPERTIES
    void OnConfigurationSettingsPropertiesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_EXPAND_SETTING
    void OnConfigurationSettingsExpandSettingClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_EXPAND_SETTING
    void OnConfigurationSettingsExpandSettingUpdate( wxUpdateUIEvent& event );

////@end wbConfigurationSettingsPage event handler declarations

#if wbUSE_PROPERTYGRID
    /// Intercept selection event.
    void OnSelectProperty(wxPropertyGridEvent& event);
#else
    /// Intercept selection event.
    void OnSelectCell(wxGridEvent& event);
#endif

////@begin wbConfigurationSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbConfigurationSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbConfigurationSettingsPage member variables
    wxStaticBoxSizer* m_parentSizer;
    wxBoxSizer* m_listBoxParentSizer;
    wxBoxSizer* m_buttonGroupSizer;
    wxButton* m_importButton;
    wxBoxSizer* m_detailsSizer;
    wxStaticText* m_statusMsg;
    wxStaticText* m_expandMsg;
////@end wbConfigurationSettingsPage member variables

    wbConfigPropertyEditorData*     m_propertyEditorData;
    wbConfigDataDocument*           m_currentConfigDoc;
    wbConfigDataDocument*           m_originalDoc;
    bool                            m_changed;
    pmProject*                      m_project;
    int                             m_pageStyle;
    
    wxListBox*                      m_configsCtrl;
};

#endif
    // _WBCONFIGPAGE_H_
