/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuts/shortcutsymboldialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/05/2020 11:22:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _SHORTCUTSYMBOLDIALOG_H_
#define _SHORTCUTSYMBOLDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/htmllbox.h"
////@end includes

#include "uiutils/uicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxShortcutFavouritesListBox;
////@end forward declarations

class wxShortcutManager;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SHORTCUTSYMBOLDIALOG 10000
#define ID_SHORTCUTSYMBOLDIALOG_SYMBOLS 10000
#define ID_SHORTCUTSYMBOLDIALOG_EDIT 10002
#define ID_SHORTCUTSYMBOLDIALOG_ADD 10003
#define ID_SHORTCUTSYMBOLDIALOG_MANAGE 10001
#define SYMBOL_WXSHORTCUTSYMBOLDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXSHORTCUTSYMBOLDIALOG_TITLE _("Insert Symbol")
#define SYMBOL_WXSHORTCUTSYMBOLDIALOG_IDNAME ID_SHORTCUTSYMBOLDIALOG
#define SYMBOL_WXSHORTCUTSYMBOLDIALOG_SIZE wxSize(300, 300)
#define SYMBOL_WXSHORTCUTSYMBOLDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxShortcutSymbolDialog class declaration
 */

class wxShortcutSymbolDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxShortcutSymbolDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxShortcutSymbolDialog();
    wxShortcutSymbolDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTSYMBOLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTSYMBOLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTSYMBOLDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTSYMBOLDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTSYMBOLDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTSYMBOLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTSYMBOLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTSYMBOLDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTSYMBOLDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTSYMBOLDIALOG_STYLE );

    /// Destructor
    ~wxShortcutSymbolDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Returns the command id of the selected symbol, or -1 if none
    long GetSelectedShortcutId() const;
    
    wxShortcutManager* GetShortcutManager() const { return m_shortcutManager; }
    void SetShortcutManager(wxShortcutManager* manager) { m_shortcutManager = manager; }

    /// Set help id
    static void SetHelpId(long id) { sm_helpId = id; }

    /// Set customization
    static void SetUICustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }
    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }

    void OnShortcutsymboldialogDoubleClick( wxCommandEvent& event );

////@begin wxShortcutSymbolDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_EDIT
    void OnShortcutsymboldialogEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTSYMBOLDIALOG_EDIT
    void OnShortcutsymboldialogEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_ADD
    void OnShortcutsymboldialogAddClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_MANAGE
    void OnShortcutsymboldialogManageClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wxShortcutSymbolDialog event handler declarations

////@begin wxShortcutSymbolDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxShortcutSymbolDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxShortcutSymbolDialog member variables
    wxShortcutFavouritesListBox* m_shortcutsCtrl;
////@end wxShortcutSymbolDialog member variables

    static wxUICustomization* sm_uiCustomization;
    static long sm_helpId;

    wxShortcutManager* m_shortcutManager;
};

#endif
    // _SHORTCUTSYMBOLDIALOG_H_
