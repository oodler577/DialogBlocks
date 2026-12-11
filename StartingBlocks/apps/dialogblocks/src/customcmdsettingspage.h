/////////////////////////////////////////////////////////////////////////////
// Name:        customcmdsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/05 14:14:33
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CUSTOMCMDSETTINGSPAGE_H_
#define _CUSTOMCMDSETTINGSPAGE_H_

/*!
 * Includes
 */

#include "wbcustomcommand.h"

////@begin includes
#include "wx/html/htmlwin.h"
#include "wx/valgen.h"
////@end includes

#include "wbutils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#if 0
_("Custom Control Settings Page")
#endif

////@begin control identifiers
#define ID_CUSTOM_COMMAND_SETTINGS_PAGE 6000
#define ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS 6001
#define ID_CUSTOM_COMMAND_SETTINGS_ADD 6002
#define ID_CUSTOM_COMMAND_SETTINGS_EDIT 6003
#define ID_CUSTOM_COMMAND_SETTINGS_DELETE 6004
#define ID_CUSTOM_COMMAND_SETTINGS_RENAME 6005
#define ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION 6006
#define ID_CUSTOM_COMMAND_SETTINGS_FILENAME 6007
#define ID_CUSTOM_COMMAND_SETTINGS_LOAD 6008
#define ID_CUSTOM_COMMAND_SETTINGS_MERGE 6009
#define ID_CUSTOM_COMMAND_SETTINGS_SAVEAS 6010
#define SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_TITLE _("Custom Control Settings Page")
#define SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_IDNAME ID_CUSTOM_COMMAND_SETTINGS_PAGE
#define SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbCustomCommandSettingsPage class declaration
 */

class wbCustomCommandSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbCustomCommandSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCustomCommandSettingsPage( );
    wbCustomCommandSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_SIZE, long style = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_SIZE, long style = SYMBOL_WBCUSTOMCOMMANDSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fills the listbox
    void FillCommandList();

    /// Get the selected definition
    wbCustomCommandDefinition* GetSelection() ;

    /// Transfer the data (and save the config settings if need be)
    bool TransferDataFromWindow();

    /// Make a suitable HTML page out of the string
    wxString MakeHtml(const wxString str);

////@begin wbCustomCommandSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for wxID_STATIC
    void OnStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS
    void OnCustomCommandSettingsDefinitionsSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS
    void OnCustomCommandSettingsDefinitionsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_ADD
    void OnCustomCommandSettingsAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_ADD
    void OnCustomCommandSettingsAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_EDIT
    void OnCustomCommandSettingsEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_EDIT
    void OnCustomCommandSettingsEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_DELETE
    void OnCustomCommandSettingsDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_DELETE
    void OnCustomCommandSettingsDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_RENAME
    void OnCustomCommandSettingsRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_RENAME
    void OnCustomCommandSettingsRenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_LOAD
    void OnCustomCommandSettingsLoadClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_MERGE
    void OnCustomCommandSettingsMergeClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_SAVEAS
    void OnCustomCommandSettingsSaveasClick( wxCommandEvent& event );

////@end wbCustomCommandSettingsPage event handler declarations

////@begin wbCustomCommandSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCustomCommandSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCustomCommandSettingsPage member variables
////@end wbCustomCommandSettingsPage member variables

    /// Definitions to work on
    wbCustomCommandDefinitions  m_definitions;
};

#endif
    // _CUSTOMCMDSETTINGSPAGE_H_
