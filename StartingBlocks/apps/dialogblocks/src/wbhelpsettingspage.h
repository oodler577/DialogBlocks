/////////////////////////////////////////////////////////////////////////////
// Name:        wbhelpsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/17/04 08:23:40
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBHELPSETTINGSPAGE_H_
#define _WBHELPSETTINGSPAGE_H_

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

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_HELP_SETTINGS 3800
#define ID_HELP_SETTINGS_USE_TOOLTIPS 3806
#define ID_HELP_SETTINGS_LOAD_HELP_ON_DEMAND 3801
#define ID_HELP_SETTINGS_USE_WEB_BROWSER 3805
#define ID_HELP_SETTINGS_WXWIDGETS_HELP 3802
#define ID_HELP_SETTINGS_WXWIDGETS_HELP_BROWSE 3803
#define ID_HELP_SETTINGS_EXTRA_FILES 3804
#define SYMBOL_WBHELPSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBHELPSETTINGSPAGE_TITLE _("Help Settings Page")
#define SYMBOL_WBHELPSETTINGSPAGE_IDNAME ID_HELP_SETTINGS
#define SYMBOL_WBHELPSETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBHELPSETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbHelpSettingsPage class declaration
 */

class wbHelpSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbHelpSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbHelpSettingsPage( );
    wbHelpSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBHELPSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBHELPSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBHELPSETTINGSPAGE_SIZE, long style = SYMBOL_WBHELPSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBHELPSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBHELPSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBHELPSETTINGSPAGE_SIZE, long style = SYMBOL_WBHELPSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbHelpSettingsPage event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_HELP_SETTINGS_WXWIDGETS_HELP_BROWSE
    void OnHelpSettingsWxwidgetsHelpBrowseClick( wxCommandEvent& event );

////@end wbHelpSettingsPage event handler declarations

////@begin wbHelpSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbHelpSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbHelpSettingsPage member variables
////@end wbHelpSettingsPage member variables
};

#endif
    // _WBHELPSETTINGSPAGE_H_
