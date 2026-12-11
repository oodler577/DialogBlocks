/////////////////////////////////////////////////////////////////////////////
// Name:        wbstylespage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 17:23:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBSTYLESPAGE_H_
#define _WBSTYLESPAGE_H_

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

class wbEditorStyleSettings;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EDITOR_STYLES_SETTINGS 4300
#define ID_STYLE_SETTINGS_STYLES 4301
#define ID_STYLE_SETTINGS_STATIC 4312
#define ID_STYLE_SETTINGS_PREVIEW 4311
#define ID_STYLE_SETTINGS_FOREGROUND 4306
#define ID_STYLE_SETTINGS_HEX_FOREGROUND 4307
#define ID_STYLE_SETTINGS_BACKGROUND 4304
#define ID_STYLE_SETTINGS_HEX_BACKGROUND 4305
#define ID_STYLE_SETTINGS_RESTORE_DEFAULTS 4313
#define ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED 4310
#define ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL 4302
#define SYMBOL_WBEDITORSTYLESSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBEDITORSTYLESSETTINGSPAGE_TITLE _("Editor Style Settings Page")
#define SYMBOL_WBEDITORSTYLESSETTINGSPAGE_IDNAME ID_EDITOR_STYLES_SETTINGS
#define SYMBOL_WBEDITORSTYLESSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBEDITORSTYLESSETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbEditorStylesSettingsPage class declaration
 */

class wbEditorStylesSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbEditorStylesSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbEditorStylesSettingsPage( );
    ~wbEditorStylesSettingsPage( );
    wbEditorStylesSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_SIZE, long style = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_SIZE, long style = SYMBOL_WBEDITORSTYLESSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill out the styles and set the first one
    void FillStyles();

    /// ShowStyle
    void ShowStyle(wbEditorStyle* style);
    void ShowStyle(const wxString& name);

    /// Transfer colour info to window
    bool TransferForegroundColourToWindow();
    bool TransferForegroundColourFromWindow();
    bool TransferBackgroundColourToWindow();
    bool TransferBackgroundColourFromWindow();

    /// Update the colours in the font window
    void UpdateColours(bool refresh = true);

    /// Add names to combobox
    void AddColourNames(wxComboBox* combobox);

    /// Transfer data
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    /// Don't update via handlers
    void SetNoUpdate(bool dontUpdate) { m_dontUpdate = dontUpdate; }
    bool GetNoUpdate() const { return m_dontUpdate; }

////@begin wbEditorStylesSettingsPage event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_STYLE_SETTINGS_STYLES
    void OnStyleSettingsStylesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_FOREGROUND
    void OnStyleSettingsForegroundSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_FOREGROUND
    void OnStyleSettingsForegroundUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_FOREGROUND
    void OnStyleSettingsHexForegroundClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_BACKGROUND
    void OnStyleSettingsBackgroundSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_BACKGROUND
    void OnStyleSettingsBackgroundUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_BACKGROUND
    void OnStyleSettingsHexBackgroundClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS
    void OnStyleSettingsRestoreDefaultsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED
    void OnStyleSettingsRestoreDefaultsSelectedClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL
    void OnStyleSettingsApplyDefaultToAllClick( wxCommandEvent& event );

////@end wbEditorStylesSettingsPage event handler declarations

////@begin wbEditorStylesSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbEditorStylesSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbEditorStylesSettingsPage member variables
////@end wbEditorStylesSettingsPage member variables

    /// A copy of the style settings to edit
    wbEditorStyleSettings* m_editorStyleSettings;

    /// Current font
    wxFont m_styleFont;

    /// Current style
    wbEditorStyle* m_currentStyle;

    /// Don't update via handlers
    bool m_dontUpdate;
};

#endif
    // _WBSTYLESPAGE_H_
