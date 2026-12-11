/////////////////////////////////////////////////////////////////////////////
// Name:        wbgeneralsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     23/07/2011 10:29:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGENERALSETTINGSPAGE_H_
#define _WBGENERALSETTINGSPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/spinctrl.h"
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxSpinCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GENERALSETTINGSPAGE 2200
#define ID_SCROLLEDWINDOW 2201
#define ID_GENERAL_SETTINGS_LOAD_LAST_PROJECTS 2202
#define ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS 2203
#define ID_GENERAL_SETTINGS_LEAVE_PROJECT_BACKUPS 2204
#define ID_GENERAL_SETTINGS_CREATE_IMAGE_PREVIEWS 2205
#define ID_GENERAL_SETTINGS_RELOAD_MODIFIED_SOURCES 2206
#define ID_GENERAL_SETTINGS_SUPPRESS_FILE_RECOVERY 2207
#define ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIRECTORY 2208
#define ID_GENERAL_SETTINGS_AUTO_SAVE 2227
#define ID_GENERAL_SETTINGS_AUTO_SAVE_MINS 2209
#define ID_GENERAL_SETTINGS_RESTORE_FILE_ASSOCIATIONS 2210
#define ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE 2211
#define ID_GENERAL_SETTINGS_EXPAND_ELEMENTS_WHEN_SELECTED 2212
#define ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD 2213
#define ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD 2214
#define ID_GENERAL_SETTINGS_USE_CLASSIC_ELEMENT_TOOLBARS 2215
#define ID_GENERAL_SETTINGS_USE_COMPACT_PALETTE 2216
#define ID_GENERAL_SETTINGS_PALETTE_TOOL_COUNT 2228
#define ID_GENERAL_SETTINGS_USE_TABBED_PROPERTY_EDITOR 2217
#define ID_GENERAL_SETTINGS_USE_PROPERTY_COLOURING 2218
#define ID_GENERAL_SETTINGS_SHOW_PROPERTY_EDITOR_ON_LEFT 2219
#define ID_GENERAL_SETTINGS_DISPLAY_SCALE 2229
#define ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG 2220
#define ID_GENERAL_SETTINGS_PROMPT_TO_BUILD_FRAMEWORK 2221
#define ID_GENERAL_SETTINGS_PROMPT_TO_RELOAD_MODIFIED_SOURCES 2222
#define ID_GENERAL_SETTINGS_WARN_PROJECT_PROBLEMS 2223
#define ID_GENERAL_SETTINGS_USE_DIALOG_UNITS 2224
#define ID_GENERAL_SETTINGS_PRESERVE_GENERATE_FILENAME_CASE 2225
#define ID_GENERAL_SETTINGS_LANGUAGE 2226
#define SYMBOL_WBGENERALSETTINGSPAGE_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WBGENERALSETTINGSPAGE_TITLE wxEmptyString
#define SYMBOL_WBGENERALSETTINGSPAGE_IDNAME ID_GENERALSETTINGSPAGE
#define SYMBOL_WBGENERALSETTINGSPAGE_SIZE wxSize(500, 600)
#define SYMBOL_WBGENERALSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbGeneralSettingsPage class declaration
 */

class wbGeneralSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbGeneralSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGeneralSettingsPage();
    wbGeneralSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBGENERALSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBGENERALSETTINGSPAGE_POSITION, const wxSize& size = wxDefaultSize, long style = SYMBOL_WBGENERALSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBGENERALSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBGENERALSETTINGSPAGE_POSITION, const wxSize& size = wxDefaultSize, long style = SYMBOL_WBGENERALSETTINGSPAGE_STYLE );

    /// Destructor
    ~wbGeneralSettingsPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wbGeneralSettingsPage event handler declarations

#if defined(__WXMSW__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GENERAL_SETTINGS_RESTORE_FILE_ASSOCIATIONS
    void OnGeneralSettingsRestoreFileAssociationsClick( wxCommandEvent& event );

#endif
////@end wbGeneralSettingsPage event handler declarations

////@begin wbGeneralSettingsPage member function declarations

    bool GetShowEditorOnRight() const { return m_showEditorOnRight ; }
    void SetShowEditorOnRight(bool value) { m_showEditorOnRight = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGeneralSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGeneralSettingsPage member variables
    wxScrolledWindow* m_scrolledWindow;
    wxSpinCtrl* m_autoSaveIntervalCtrl;
#if defined(__WXMSW__)
    wxTextCtrl* m_fontScaleCtrl;
#endif
    wxComboBox* m_languageCtrl;
    bool m_showEditorOnRight;
////@end wbGeneralSettingsPage member variables
};

#endif
    // _WBGENERALSETTINGSPAGE_H_
