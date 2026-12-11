/////////////////////////////////////////////////////////////////////////////
// Name:        wbappsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/06/04 09:57:19
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBAPPSETTINGSPAGE_H_
#define _WBAPPSETTINGSPAGE_H_

#if defined(__GNUG__) && !defined(__APPLE__)
#pragma interface "wbappsettingspage.cpp"
#endif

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

class wbDialogModuleClientData;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_APP_SETTINGS_PAGE 3400
#define ID_APP_SETTINGS_GENERATE 3401
#define ID_APP_SETTINGS_STATIC 3405
#define ID_APP_SETTINGS_CLASS_NAME 3402
#define ID_APP_SETTINGS_HEADER_FILENAME 3403
#define ID_APP_SETTINGS_IMPLEMENTATION_FILENAME 3404
#define SYMBOL_WBAPPSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBAPPSETTINGSPAGE_TITLE _("App Settings Page")
#define SYMBOL_WBAPPSETTINGSPAGE_IDNAME ID_APP_SETTINGS_PAGE
#define SYMBOL_WBAPPSETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBAPPSETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbAppSettingsPage class declaration
 */

class wbAppSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbAppSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbAppSettingsPage( );
    wbAppSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBAPPSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBAPPSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBAPPSETTINGSPAGE_SIZE, long style = SYMBOL_WBAPPSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBAPPSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBAPPSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBAPPSETTINGSPAGE_SIZE, long style = SYMBOL_WBAPPSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbAppSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_GENERATE
    void OnAppSettingsGenerateUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_STATIC
    void OnAppSettingsStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_CLASS_NAME
    void OnAppSettingsClassNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_HEADER_FILENAME
    void OnAppSettingsHeaderFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APP_SETTINGS_IMPLEMENTATION_FILENAME
    void OnAppSettingsImplementationFilenameUpdate( wxUpdateUIEvent& event );

////@end wbAppSettingsPage event handler declarations

////@begin wbAppSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbAppSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbAppSettingsPage member variables
////@end wbAppSettingsPage member variables
};

#endif
    // _WBAPPSETTINGSPAGE_H_
