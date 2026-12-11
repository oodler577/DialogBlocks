/////////////////////////////////////////////////////////////////////////////
// Name:        shortcutitemeditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     02/02/2011 14:54:01
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _SHORTCUTITEMEDITORDIALOG_H_
#define _SHORTCUTITEMEDITORDIALOG_H_

/*!
 * Includes
 */

#include "shortcuts/shortcuts.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxStdDialogButtonSizer;
////@end forward declarations

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SHORTCUTITEMEDITORDIALOG 11100
#define ID_SHORTCUTEDITOR_PRIMARY 11101
#define ID_SHORTCUTEDITOR_PRIMARY_SHIFT 11102
#define ID_SHORTCUTEDITOR_PRIMARY_CTRL 11103
#define ID_SHORTCUTEDITOR_PRIMARY_ALT 11104
#define ID_SHORTCUTEDITOR_PRIMARY_RAW_CTRL 11111
#define ID_SHORTCUTEDITOR_PRIMARY_KEY 11105
#define ID_SHORTCUTEDITOR_SECONDARY 11106
#define ID_SHORTCUTEDITOR_SECONDARY_SHIFT 11107
#define ID_SHORTCUTEDITOR_SECONDARY_CTRL 11108
#define ID_SHORTCUTEDITOR_SECONDARY_ALT 11109
#define ID_SHORTCUTEDITOR_SECONDARY_RAW_CTRL 11112
#define ID_SHORTCUTEDITOR_SECONDARY_KEY 11110
#define ID_SHORTCUTEDITOR_NAME 11113
#define ID_SHORTCUTEDITOR_SYMBOL 11114
#define ID_SHORTCUTEDITOR_INSERT_SYMBOL 11115
#define ID_SHORTCUTEDITOR_FAVOURITE 11116
#define SYMBOL_WXSHORTCUTITEMEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXSHORTCUTITEMEDITORDIALOG_TITLE _("Edit Shortcut")
#define SYMBOL_WXSHORTCUTITEMEDITORDIALOG_IDNAME ID_SHORTCUTITEMEDITORDIALOG
#define SYMBOL_WXSHORTCUTITEMEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXSHORTCUTITEMEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxShortcutItemEditorDialog class declaration
 */

class wxShortcutItemEditorDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxShortcutItemEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxShortcutItemEditorDialog();
    wxShortcutItemEditorDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTITEMEDITORDIALOG_STYLE );

    /// Destructor
    ~wxShortcutItemEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    const wxShortcut& GetShortcut() const { return m_shortcut; }
    void SetShortcut(const wxShortcut& shortcut) { m_shortcut = shortcut; }

    wxShortcutManager* GetShortcutManager() const { return m_shortcutManager; }
    void SetShortcutManager(wxShortcutManager* manager) { m_shortcutManager = manager; }

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    /// Set help id
    static void SetHelpId(long id) { sm_helpId = id; }

    /// Set customization
    static void SetUICustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }
    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }

    /// Set editing mode
    bool GetSymbolMode() const { return m_symbolMode; }
    void SetSymbolMode(bool symbolMode) { m_symbolMode = symbolMode; }    

    bool GetNewShortcut() const { return m_newShortcut; }
    void SetNewShortcut(bool b) { m_newShortcut = b; }

////@begin wxShortcutItemEditorDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_PRIMARY_SHIFT
    void OnShortcuteditorPrimaryUpdate( wxUpdateUIEvent& event );

#if defined(__WXMAC__)
    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_PRIMARY_RAW_CTRL
    void OnShortcuteditorPrimaryRawCtrlUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_SECONDARY_SHIFT
    void OnShortcuteditorSecondaryUpdate( wxUpdateUIEvent& event );

#if defined(__WXMAC__)
    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_SECONDARY_RAW_CTRL
    void OnShortcuteditorSecondaryRawCtrlUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_NAME
    void OnShortcuteditorNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITOR_INSERT_SYMBOL
    void OnShortcuteditorInsertSymbolClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wxShortcutItemEditorDialog event handler declarations

////@begin wxShortcutItemEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxShortcutItemEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxShortcutItemEditorDialog member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_titleCtrl;
    wxCheckBox* m_primaryShortcutCheckbox;
    wxCheckBox* m_primaryShiftCtrl;
    wxCheckBox* m_primaryCtrlCtrl;
    wxCheckBox* m_primaryAltCtrl;
#if defined(__WXMAC__)
    wxCheckBox* m_primaryRawCtrlCtrl;
#endif
    wxComboBox* m_primaryKeyCtrl;
    wxCheckBox* m_secondaryShortcutCheckbox;
    wxCheckBox* m_secondaryShiftCtrl;
    wxCheckBox* m_secondaryCtrlCtrl;
    wxCheckBox* m_secondaryAltCtrl;
#if defined(__WXMAC__)
    wxCheckBox* m_secondaryRawCtrlCtrl;
#endif
    wxComboBox* m_secondaryKeyCtrl;
    wxBoxSizer* m_symbolSizer;
    wxTextCtrl* m_shortcutName;
    wxTextCtrl* m_symbolCtrl;
    wxStdDialogButtonSizer* m_buttonSizer;
    wxButton* m_okButton;
    wxButton* m_helpButton;
////@end wxShortcutItemEditorDialog member variables

    wxShortcut  m_shortcut;
    wxShortcutManager*  m_shortcutManager;

    wxShortcutUtils m_utils;

    static wxUICustomization* sm_uiCustomization;
    static long sm_helpId;
    
    bool        m_symbolMode;
    bool        m_newShortcut;
    wxString    m_originalName;
    wxFont      m_originalEditingFont;
};

#undef wxStdDialogButtonSizer

#endif
    // _SHORTCUTITEMEDITORDIALOG_H_
