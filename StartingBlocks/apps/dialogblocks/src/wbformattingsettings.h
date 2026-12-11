/////////////////////////////////////////////////////////////////////////////
// Name:        wbformattingsettings.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     8/13/2006 10:09:05 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBFORMATTINGSETTINGS_H_
#define _WBFORMATTINGSETTINGS_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/spinctrl.h"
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
#define ID_FORMATTING_SETTINGS 13500
#define ID_FORMATTING_SETTINGS_STATIC 13504
#define ID_FORMATTING_SETTINGS_INDENT_SIZE 13501
#define ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS 13502
#define ID_FORMATTING_SETTINGS_FUNCTION_TYPE_WHITESPACE 13503
#define SYMBOL_WBFORMATTINGSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBFORMATTINGSETTINGSPAGE_TITLE _("Formatting Settings Page")
#define SYMBOL_WBFORMATTINGSETTINGSPAGE_IDNAME ID_FORMATTING_SETTINGS
#define SYMBOL_WBFORMATTINGSETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBFORMATTINGSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbFormattingSettingsPage class declaration
 */

class wbFormattingSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbFormattingSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbFormattingSettingsPage( );
    wbFormattingSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBFORMATTINGSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBFORMATTINGSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBFORMATTINGSETTINGSPAGE_SIZE, long style = SYMBOL_WBFORMATTINGSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBFORMATTINGSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBFORMATTINGSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBFORMATTINGSETTINGSPAGE_SIZE, long style = SYMBOL_WBFORMATTINGSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    void OnUpdateIfProjectPresent(wxUpdateUIEvent& event);

    wbDialogModuleClientData* GetProjectClientData();

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

////@begin wbFormattingSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_FORMATTING_SETTINGS_INDENT_SIZE
    void OnFormattingSettingsIndentSizeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS
    void OnFormattingSettingsUseTabForIndentsUpdate( wxUpdateUIEvent& event );

////@end wbFormattingSettingsPage event handler declarations

////@begin wbFormattingSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbFormattingSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbFormattingSettingsPage member variables
////@end wbFormattingSettingsPage member variables
};

#endif
    // _WBFORMATTINGSETTINGS_H_
