/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditor/codeeditorsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 16:34:04
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CODEEDITORSETTINGSPAGE_H_
#define _CODEEDITORSETTINGSPAGE_H_

/*!
 * Includes
 */

#include "codeeditor/codeeditor.h"

////@begin includes
#include "wx/statline.h"
#include "wx/notebook.h"
#include "wx/spinctrl.h"
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxFontSelectorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EDITOR_SETTINGS 4200
#define ID_EDITOR_SETTINGS_LANGUAGE 4201
#define ID_EDITOR_SETTINGS_NOTEBOOK 4202
#define ID_EDITOR_SETTINGS_PREFERENCES 4203
#define ID_EDITOR_SETTINGS_FONT 4204
#define ID_EDITOR_SETTINGS_HIGHLIGHTING 4205
#define ID_EDITOR_SETTINGS_AUTOINDENT 4206
#define ID_EDITOR_SETTINGS_WRAP 4207
#define ID_EDITOR_SETTINGS_LINE_ENDINGS 4208
#define ID_EDITOR_SETTINGS_WHITE_SPACE 4209
#define ID_EDITOR_SETTINGS_SHOW_LINE_NUMBERS 4210
#define ID_EDITOR_SETTINGS_USE_TABS 4211
#define ID_EDITOR_SETTINGS_TAB_SIZE 4212
#define ID_EDITOR_SETTINGS_INDENT_SIZE 4213
#define ID_EDITOR_SETTINGS_STYLES 4214
#define ID_STYLE_SETTINGS_STYLES 4215
#define ID_STATICTEXT 4216
#define ID_STYLE_SETTINGS_PREVIEW 4217
#define ID_STATICTEXT1 4218
#define ID_STYLE_SETTINGS_FOREGROUND 4219
#define ID_STYLE_SETTINGS_HEX_FOREGROUND 4220
#define ID_STATICTEXT2 4221
#define ID_STYLE_SETTINGS_BACKGROUND 4222
#define ID_STYLE_SETTINGS_HEX_BACKGROUND 4223
#define ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL 4224
#define ID_STYLE_SETTINGS_APPLY_DEFAULT_FONT_TO_ALL 4230
#define ID_STYLE_SETTINGS_RESTORE_DEFAULTS 4225
#define ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED 4226
#define ID_EDITOR_SETTINGS_MATCH_CASE 4227
#define ID_EDITOR_SETTINGS_MATCH_WHOLE_WORDS 4228
#define ID_EDITOR_SETTINGS_REGEX 4229
#define SYMBOL_WXCODEEDITORSETTINGSPANEL_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCODEEDITORSETTINGSPANEL_TITLE _("Editor Settings Page")
#define SYMBOL_WXCODEEDITORSETTINGSPANEL_IDNAME ID_EDITOR_SETTINGS
#define SYMBOL_WXCODEEDITORSETTINGSPANEL_SIZE wxDefaultSize
#define SYMBOL_WXCODEEDITORSETTINGSPANEL_POSITION wxDefaultPosition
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
 * wxCodeEditorSettingsPanel class declaration
 */

class wxCodeEditorSettingsPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxCodeEditorSettingsPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxCodeEditorSettingsPanel( );
    wxCodeEditorSettingsPanel( wxCodeEditorSettings* originalSettings, wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITORSETTINGSPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXCODEEDITORSETTINGSPANEL_POSITION, const wxSize& size = SYMBOL_WXCODEEDITORSETTINGSPANEL_SIZE, long style = SYMBOL_WXCODEEDITORSETTINGSPANEL_STYLE );
    ~wxCodeEditorSettingsPanel( );

    /// Initialisation
    void Init();

    /// Creation
    bool Create( wxCodeEditorSettings* originalSettings, wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITORSETTINGSPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXCODEEDITORSETTINGSPANEL_POSITION, const wxSize& size = SYMBOL_WXCODEEDITORSETTINGSPANEL_SIZE, long style = SYMBOL_WXCODEEDITORSETTINGSPANEL_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill Languages drop-down box
    void FillLanguages();

    /// Set validators for language settings
    void SetLanguage(const wxString& langName);

    /// Transfers data
    virtual bool TransferDataFromWindow();

   /// Fill out the styles and set the first one
    void FillStyles();

    /// ShowStyle
    void ShowStyle(wxCodeEditorStyle* style);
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

    /// Don't update via handlers
    void SetNoUpdate(bool dontUpdate) { m_dontUpdate = dontUpdate; }
    bool GetNoUpdate() const { return m_dontUpdate; }

////@begin wxCodeEditorSettingsPanel event handler declarations

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EDITOR_SETTINGS_LANGUAGE
    void OnEditorSettingsLanguageSelected( wxCommandEvent& event );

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

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL
    void OnStyleSettingsApplyDefaultToAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_FONT_TO_ALL
    void OnStyleSettingsApplyDefaultFontToAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS
    void OnStyleSettingsRestoreDefaultsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED
    void OnStyleSettingsRestoreDefaultsSelectedClick( wxCommandEvent& event );

////@end wxCodeEditorSettingsPanel event handler declarations

////@begin wxCodeEditorSettingsPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxCodeEditorSettingsPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxCodeEditorSettingsPanel member variables
    wxChoice* m_languageCtrl;
    wxFontSelectorCtrl* m_previewCtrl;
////@end wxCodeEditorSettingsPanel member variables

    wxFont                                  m_editorFont;
    wxFont                                  m_oldFont;
    wxCodeEditorGlobalEditorSettings        m_globalSettings;
    wxCodeEditorLanguageSettings            m_languages;
    wxCodeEditorSettings*                   m_originalSettings;
    int                                     m_family;
    
    //// STYLES
    
    /// A copy of the style settings to edit
    wxCodeEditorStyleSettings*              m_editorStyleSettings;

    /// Current font
    wxFont                                  m_styleFont;

    /// Current style
    wxCodeEditorStyle*                      m_currentStyle;

    /// Don't update via handlers
    bool                                    m_dontUpdate;
};

#endif
    // _CODEEDITORSETTINGSPAGE_H_
