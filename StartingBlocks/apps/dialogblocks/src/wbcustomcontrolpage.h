/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcontrolpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/28/04 12:46:23
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBCUSTOMCONTROLPAGE_H_
#define _WBCUSTOMCONTROLPAGE_H_

/*!
 * Includes
 */

#include "wbcustomcontrol.h"
#include "wbutils.h"

////@begin includes
#include "wx/html/htmlwin.h"
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_CUSTOM_CONTROL_SETTINGS_PAGE 4505
#define ID_CUSTOM_CONTROL_SETTINGS_DEFINITIONS 4506
#define ID_CUSTOM_CONTROL_SETTINGS_ADD 4507
#define ID_CUSTOM_CONTROL_SETTINGS_EDIT 4501
#define ID_CUSTOM_CONTROL_SETTINGS_DELETE 4508
#define ID_CUSTOM_CONTROL_SETTINGS_RENAME 4509
#define ID_CUSTOM_CONTROL_SETTINGS_DESCRIPTION 4510
#define ID_CUSTOM_CONTROL_SETTINGS_FILENAME 4500
#define ID_CUSTOM_CONTROL_SETTINGS_LOAD 4502
#define ID_CUSTOM_CONTROL_SETTINGS_MERGE 4503
#define ID_CUSTOM_CONTROL_SETTINGS_SAVEAS 4504
#define SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_TITLE _("Custom Control Settings Page")
#define SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_IDNAME ID_CUSTOM_CONTROL_SETTINGS_PAGE
#define SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_POSITION wxDefaultPosition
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

/*!
 * wbCustomControlSettingsPage class declaration
 */

class wbCustomControlSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbCustomControlSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCustomControlSettingsPage( );
    wbCustomControlSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_SIZE, long style = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_SIZE, long style = SYMBOL_WBCUSTOMCONTROLSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Make a suitable HTML page out of the string
    wxString MakeHtml(const wxString str);

    /// Fills the listbox
    void FillControlList();

    /// Get the selected definition
    wbCustomControlDefinition* GetSelection() ;

    /// Transfer the data (and save the config settings if need be)
    bool TransferDataFromWindow();

////@begin wbCustomControlSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for wxID_STATIC
    void OnStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_CONTROL_SETTINGS_DEFINITIONS
    void OnCustomControlSettingsDefinitionsSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTINGS_DEFINITIONS
    void OnCustomControlSettingsDefinitionsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_ADD
    void OnCustomControlSettingsAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTINGS_ADD
    void OnCustomControlSettingsAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_EDIT
    void OnCustomControlSettingsEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTINGS_EDIT
    void OnCustomControlSettingsEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_DELETE
    void OnCustomControlSettingsDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTINGS_DELETE
    void OnCustomControlSettingsDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_RENAME
    void OnCustomControlSettingsRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTINGS_RENAME
    void OnCustomControlSettingsRenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_LOAD
    void OnCustomControlSettingsLoadClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_MERGE
    void OnCustomControlSettingsMergeClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SETTINGS_SAVEAS
    void OnCustomControlSettingsSaveasClick( wxCommandEvent& event );

////@end wbCustomControlSettingsPage event handler declarations

////@begin wbCustomControlSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCustomControlSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCustomControlSettingsPage member variables
////@end wbCustomControlSettingsPage member variables

    /// Definitions to work on
    wbCustomControlDefinitions  m_definitions;
};

#endif
    // _WBCUSTOMCONTROLPAGE_H_
