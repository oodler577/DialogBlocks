/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextinsertdropcapsdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     1/27/2017 5:50:23 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTINSERTDROPCAPSDIALOG_H_
#define _RICHTEXTINSERTDROPCAPSDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextdropcapspage.h"
#include "uiutils/scrollingdialog.h"

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxSpinCtrl;
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_TITLE _("Drop Caps")
#define SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_IDNAME ID_INSERTDROPCAPSDIALOG
#define SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextInsertDropCapsDialog class declaration
 */

class wxRichTextInsertDropCapsDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextInsertDropCapsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextInsertDropCapsDialog();
    wxRichTextInsertDropCapsDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTDROPCAPSDIALOG_STYLE );

    /// Destructor
    ~wxRichTextInsertDropCapsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxRichTextDropCapsInfo& GetInfo() { return m_info; }
    const wxRichTextDropCapsInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextDropCapsInfo& info) { m_info = info; }

    static wxArrayString GetCharStyles() { return m_charStyles; }
    static void SetCharStyles(const wxArrayString& charStyles) { m_charStyles = charStyles; }

    const wxString& GetNamedStyle() const { return m_namedStyle; }
    void SetNamedStyle(const wxString& s) { m_namedStyle = s; }

    bool GetShowRemoveButton() const { return m_showRemoveButton; }
    void SetShowRemoveButton(bool b) { m_showRemoveButton = b; }
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextInsertDropCapsDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_MODE
    void OnDropcapsDropCapsIsEnabledUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_LINE_COUNT
    void OnDropcapsLineCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_CHAR_COUNT
    void OnDropcapsDropCapsCharCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DROPCAPS_WORDS
    void OnDropcapsWordsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_WORD_COUNT
    void OnDropcapsWordCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DROPCAPS_INSERT_DEFAULTS
    void OnDropcapsInsertDefaultsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERT_DROPCAPS_REMOVE
    void OnInsertDropcapsRemoveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_REMOVE
    void OnInsertDropcapsRemoveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextInsertDropCapsDialog event handler declarations

////@begin wxRichTextInsertDropCapsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextInsertDropCapsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextInsertDropCapsDialog member variables
    wxChoice* m_dropCapsModeCtrl;
    wxSpinCtrl* m_lineCountCtrl;
    wxCheckBox* m_wholeWordCtrl;
    wxSpinCtrl* m_wordCountCtrl;
    wxTextCtrl* m_spaceToTextCtrl;
    wxComboBox* m_charStylesCtrl;
    wxTextCtrl* m_customCSSCtrl;
    wxBoxSizer* m_buttonSizer;
    wxButton* m_removeDropCapsCtrl;
    /// Control identifiers
    enum {
        ID_INSERTDROPCAPSDIALOG = 10000,
        ID_DROPCAPS_MODE = 11008,
        ID_INSERT_DROPCAPS_LINE_COUNT = 11003,
        ID_INSERT_DROPCAPS_CHAR_COUNT = 11004,
        ID_DROPCAPS_WORDS = 11002,
        ID_DROPCAPS_WORD_COUNT = 11007,
        ID_INSERT_DROPCAPS_SPACE_TO_TEXT = 11009,
        ID_INSERT_DROPCAPS_CHAR_STYLE = 11010,
        ID_DROPCAPS_INSERT_DEFAULTS = 11006,
        ID_DROPCAPS_CUSTOM_CSS = 11005,
        ID_INSERT_DROPCAPS_REMOVE = 10001
    };
////@end wxRichTextInsertDropCapsDialog member variables

    wxRichTextDropCapsInfo  m_info;
    wxString                m_namedStyle;
    bool                    m_showRemoveButton;
    bool                    m_readOnly;

    static wxArrayString    m_charStyles;
    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

#endif
    // wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

#endif
    // _RICHTEXTINSERTDROPCAPSDIALOG_H_
