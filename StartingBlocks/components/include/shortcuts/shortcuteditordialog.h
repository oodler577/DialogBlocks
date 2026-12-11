/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuteditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     02/02/2011 13:00:56
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _SHORTCUTEDITORDIALOG_H_
#define _SHORTCUTEDITORDIALOG_H_

/*!
 * Includes
 */

#include "shortcuts/shortcuteditorpanel.h"
#include "uiutils/uicustomization.h"

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxShortcutEditorPanel;
class wxStdDialogButtonSizer;
////@end forward declarations

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SHORTCUTEDITORDIALOG 11000
#define ID_SHORTCUTEDITORDIALOG_PANEL 11001
#define SYMBOL_WXSHORTCUTEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXSHORTCUTEDITORDIALOG_TITLE _("Shortcuts")
#define SYMBOL_WXSHORTCUTEDITORDIALOG_IDNAME ID_SHORTCUTEDITORDIALOG
#define SYMBOL_WXSHORTCUTEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXSHORTCUTEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxShortcutEditorDialog class declaration
 */

class wxShortcutEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxShortcutEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxShortcutEditorDialog();
    wxShortcutEditorDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTEDITORDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXSHORTCUTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXSHORTCUTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTEDITORDIALOG_SIZE, long style = SYMBOL_WXSHORTCUTEDITORDIALOG_STYLE );

    /// Destructor
    ~wxShortcutEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Sets the shortcut manager
    static void SetShortcutManager(wxShortcutManager* manager);

    /// Set help id
    static void SetHelpId(long id) { sm_helpId = id; }

    int GetInitialFavouriteId() const { return m_initialFavouriteId; }
    void SetInitialFavouriteId(int id) { m_initialFavouriteId = id; }

    bool GetReadOnlyStyles() const { return m_readOnlyStyles; }
    void SetReadOnlyStyles(bool b) { m_readOnlyStyles = b; }

    /// Set customization
    static void SetUICustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }
    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }

////@begin wxShortcutEditorDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wxShortcutEditorDialog event handler declarations

////@begin wxShortcutEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxShortcutEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxShortcutEditorDialog member variables
    wxShortcutEditorPanel* m_shortcutPanel;
    wxStdDialogButtonSizer* m_buttonSizer;
    wxButton* m_helpButton;
////@end wxShortcutEditorDialog member variables

    static wxUICustomization* sm_uiCustomization;
    static long             sm_helpId;
    int                     m_initialFavouriteId;
    bool                    m_readOnlyStyles;
};

#undef wxStdDialogButtonSizer

#endif
    // _SHORTCUTEDITORDIALOG_H_
