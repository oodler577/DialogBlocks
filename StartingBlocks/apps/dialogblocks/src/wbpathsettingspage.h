/////////////////////////////////////////////////////////////////////////////
// Name:        wbpathsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/09/04 23:26:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBPATHSETTINGSPAGE_H_
#define _WBPATHSETTINGSPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

class wbPathsPropertyEditorData;
class wbPaths;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PATH_SETTINGS 4700
#define ID_PATH_SETTINGS_PATHS 4707
#define ID_PATH_SETTINGS_ADD 4708
#define ID_PATH_SETTINGS_DELETE 4709
#define ID_PATH_SETTINGS_EDIT 4710
#define SYMBOL_WBPATHSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL|wxPE_NO_MARGINS
#define SYMBOL_WBPATHSETTINGSPAGE_TITLE _("Path Settings Page")
#define SYMBOL_WBPATHSETTINGSPAGE_IDNAME ID_PATH_SETTINGS
#define SYMBOL_WBPATHSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBPATHSETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbPathSettingsPage class declaration
 */

class wbPathSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbPathSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbPathSettingsPage( );
    wbPathSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBPATHSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBPATHSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBPATHSETTINGSPAGE_SIZE, long style = SYMBOL_WBPATHSETTINGSPAGE_STYLE );
    ~wbPathSettingsPage( );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBPATHSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBPATHSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBPATHSETTINGSPAGE_SIZE, long style = SYMBOL_WBPATHSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data to window
    virtual bool TransferDataToWindow();

    /// Transfer data from window
    virtual bool TransferDataFromWindow();

////@begin wbPathSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for wxID_STATIC
    void OnStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_PATHS
    void OnPathSettingsPathsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_ADD
    void OnPathSettingsAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_ADD
    void OnPathSettingsAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_DELETE
    void OnPathSettingsDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_DELETE
    void OnPathSettingsDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PATH_SETTINGS_EDIT
    void OnPathSettingsEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PATH_SETTINGS_EDIT
    void OnPathSettingsEditUpdate( wxUpdateUIEvent& event );

////@end wbPathSettingsPage event handler declarations

////@begin wbPathSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbPathSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbPathSettingsPage member variables
////@end wbPathSettingsPage member variables

    wbPathsPropertyEditorData*  m_data;
    wbPaths*                    m_paths;
};

#endif
    // _WBPATHSETTINGSPAGE_H_
