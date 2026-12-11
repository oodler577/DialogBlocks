/////////////////////////////////////////////////////////////////////////////
// Name:        autoreplaceeditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/03/2010 12:54:41
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _AUTOREPLACEEDITORDIALOG_H_
#define _AUTOREPLACEEDITORDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextcontainer.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCheckListBoxEx;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_TITLE _("Auto-Replace Preferences")
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_IDNAME ID_AUTOREPLACEEDITORDIALOG
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAutoReplaceEditorDialog class declaration
 */

class wxRichTextAutoReplaceEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAutoReplaceEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAutoReplaceEditorDialog();
    wxRichTextAutoReplaceEditorDialog( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG_STYLE );

    /// Destructor
    ~wxRichTextAutoReplaceEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Populate replace list
    void PopulateReplaceList();
    
    /// Show replace item
    void ShowReplaceItem(int i);
    
    /// Format an item
    wxString FormatItem(wxRichTextAutoReplaceItem* item);
    
    /// Data transfer
    virtual bool TransferDataFromWindow();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextAutoReplaceEditorDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
    void OnAutoreplaceeditordialogListboxSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
    void OnAutoreplaceeditordialogListboxToggled( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_ADD
    void OnAutoreplaceeditordialogAddClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_DELETE
    void OnAutoreplaceeditordialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_DELETE
    void OnAutoreplaceeditordialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
    void OnAutoreplaceeditordialogTargetTextTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
    void OnAutoreplaceeditordialogTargetTextUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT
    void OnAutoreplaceeditordialogReplacementTextTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT
    void OnAutoreplaceeditordialogReplacementTextUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
    void OnAutoreplaceeditordialogReplacementInsertSymbolClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
    void OnAutoreplaceeditordialogReplacementInsertSymbolUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_START_SINGLE
    void OnAutoreplaceeditordialogStartSingleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_END_SINGLE
    void OnAutoreplaceeditordialogEndSingleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE
    void OnAutoreplaceeditordialogResetSingleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE
    void OnAutoreplaceeditordialogStartDoubleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE
    void OnAutoreplaceeditordialogEndDoubleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE
    void OnAutoreplaceeditordialogResetDoubleClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAutoReplaceEditorDialog event handler declarations

////@begin wxRichTextAutoReplaceEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAutoReplaceEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAutoReplaceEditorDialog member variables
    wxCheckBox* m_enableCtrl;
    wxCheckListBoxEx* m_itemsCtrl;
    wxTextCtrl* m_targetTextCtrl;
    wxTextCtrl* m_replacementTextCtrl;
    wxTextCtrl* m_singleQuoteStartTextCtrl;
    wxButton* m_startSingleQuoteButton;
    wxTextCtrl* m_singleQuoteEndTextCtrl;
    wxButton* m_endSingleQuoteButton;
    wxTextCtrl* m_doubleQuoteStartTextCtrl;
    wxButton* m_startDoubleQuoteButton;
    wxTextCtrl* m_doubleQuoteEndTextCtrl;
    wxButton* m_endDoubleQuoteButton;
    /// Control identifiers
    enum {
        ID_AUTOREPLACEEDITORDIALOG = 10000,
        ID_AUTOREPLACEEDITORDIALOG_NOTEBOOK = 10005,
        ID_AUTOREPLACEEDITORDIALOG_REPLACE_PAGE = 10006,
        ID_AUTOREPLACEEDITORDIALOG_ENABLE = 10002,
        ID_AUTOREPLACEEDITORDIALOG_LISTBOX = 10001,
        ID_AUTOREPLACEEDITORDIALOG_ADD = 10003,
        ID_AUTOREPLACEEDITORDIALOG_DELETE = 10004,
        ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT = 10007,
        ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT = 10008,
        ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL = 10018,
        ID_AUTOREPLACEEDITORDIALOG_QUOTES_PAGE = 10010,
        ID_AUTOREPLACEEDITORDIALOG_REPLACE_SINGLE = 10013,
        ID_AUTOREPLACEEDITORDIALOG_START_SINGLE_TEXT = 10019,
        ID_AUTOREPLACEEDITORDIALOG_START_SINGLE = 10009,
        ID_AUTOREPLACEEDITORDIALOG_END_SINGLE_TEXT = 10020,
        ID_AUTOREPLACEEDITORDIALOG_END_SINGLE = 10011,
        ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE = 10012,
        ID_AUTOREPLACEEDITORDIALOG_REPLACE_DOUBLE = 10014,
        ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE_TEXT = 10021,
        ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE = 10015,
        ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE_TEXT = 10022,
        ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE = 10016,
        ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE = 10017
    };
////@end wxRichTextAutoReplaceEditorDialog member variables

    wxRichTextAutoReplaceDatabase*  m_autoReplaceDB;
    bool                    m_ignoreUpdates;
    static wxUICustomization*      sm_uiCustomization;
    static long                    sm_helpId;
};

#endif
    // _AUTOREPLACEEDITORDIALOG_H_
