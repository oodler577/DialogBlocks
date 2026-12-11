/////////////////////////////////////////////////////////////////////////////
// Name:        wbeditorsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 16:34:04
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBEDITORSETTINGSPAGE_H_
#define _WBEDITORSETTINGSPAGE_H_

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
class wxFontSelectorCtrl;
////@end forward declarations

class pmSettingsPage;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EDITOR_SETTINGS 4204
#define ID_EDITOR_SETTINGS_LANGUAGE 4201
#define ID_EDITOR_SETTINGS_FONT 4214
#define ID_EDITOR_SETTINGS_HIGHLIGHTING 4206
#define ID_EDITOR_SETTINGS_AUTOINDENT 4208
#define ID_EDITOR_SETTINGS_WRAP 4211
#define ID_EDITOR_SETTINGS_LINE_ENDINGS 4212
#define ID_EDITOR_SETTINGS_WHITE_SPACE 4205
#define ID_EDITOR_SETTINGS_SHOW_LINE_NUMBERS 4209
#define ID_EDITOR_SETTINGS_USE_TABS 4203
#define ID_EDITOR_SETTINGS_TAB_SIZE 4200
#define ID_EDITOR_SETTINGS_INDENT_SIZE 4202
#define ID_EDITOR_SETTINGS_MATCH_CASE 4215
#define ID_EDITOR_SETTINGS_MATCH_WHOLE_WORDS 4216
#define ID_EDITOR_SETTINGS_REGEX 4218
#define SYMBOL_WBEDITORSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBEDITORSETTINGSPAGE_TITLE _("Editor Settings Page")
#define SYMBOL_WBEDITORSETTINGSPAGE_IDNAME ID_EDITOR_SETTINGS
#define SYMBOL_WBEDITORSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBEDITORSETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbEditorSettingsPage class declaration
 */

class wbEditorSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbEditorSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbEditorSettingsPage( );
    wbEditorSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBEDITORSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBEDITORSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBEDITORSETTINGSPAGE_SIZE, long style = SYMBOL_WBEDITORSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBEDITORSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBEDITORSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBEDITORSETTINGSPAGE_SIZE, long style = SYMBOL_WBEDITORSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill Languages drop-down box
    void FillLanguages();

    /// Set validators for language settings
    void SetLanguage(const wxString& langName);

    /// Transfers data
    virtual bool TransferDataFromWindow();

////@begin wbEditorSettingsPage event handler declarations

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EDITOR_SETTINGS_LANGUAGE
    void OnEditorSettingsLanguageSelected( wxCommandEvent& event );

////@end wbEditorSettingsPage event handler declarations

////@begin wbEditorSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbEditorSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbEditorSettingsPage member variables
    wxFontSelectorCtrl* m_previewCtrl;
////@end wbEditorSettingsPage member variables

    wxFont  m_editorFont;
    wxFont  m_oldFont;
    wbGlobalEditorSettings m_globalSettings;
    wbEditorLanguageSettings    m_languages;
    int                         m_family;
};

#endif
    // _WBEDITORSETTINGSPAGE_H_
