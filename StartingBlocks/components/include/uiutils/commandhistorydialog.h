/////////////////////////////////////////////////////////////////////////////
// Name:        commandhistorydialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/17/17 12:11:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _COMMANDHISTORYDIALOG_H_
#define _COMMANDHISTORYDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "wx/htmllbox.h"
#include "wx/cmdproc.h"
#include "uiutils/uicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCommandHistoryListBox;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_COMMANDHISTORYDIALOG 10000
#define ID_COMMANDHISTORYDIALOG_COMMANDS 10001
#define ID_COMMANDHISTORYDIALOG_UNDO 10002
#define ID_COMMANDHISTORYDIALOG_REDO 10003
#define SYMBOL_WXCOMMANDHISTORYDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCOMMANDHISTORYDIALOG_TITLE _("Command History")
#define SYMBOL_WXCOMMANDHISTORYDIALOG_IDNAME ID_COMMANDHISTORYDIALOG
#define SYMBOL_WXCOMMANDHISTORYDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXCOMMANDHISTORYDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxCommandHistoryDialog class declaration
 */

class wxCommandHistoryDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxCommandHistoryDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxCommandHistoryDialog();
    wxCommandHistoryDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCOMMANDHISTORYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCOMMANDHISTORYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCOMMANDHISTORYDIALOG_POSITION, const wxSize& size = SYMBOL_WXCOMMANDHISTORYDIALOG_SIZE, long style = SYMBOL_WXCOMMANDHISTORYDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCOMMANDHISTORYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCOMMANDHISTORYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCOMMANDHISTORYDIALOG_POSITION, const wxSize& size = SYMBOL_WXCOMMANDHISTORYDIALOG_SIZE, long style = SYMBOL_WXCOMMANDHISTORYDIALOG_STYLE );

    /// Destructor
    ~wxCommandHistoryDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataToWindow();

    /// Set/get the command processor
    wxCommandProcessor* GetCommandProcessor() const { return m_commandProcessor; }
    void SetCommandProcessor(wxCommandProcessor* processor) { m_commandProcessor = processor; }
    
    /// Override to return HTML for the given command
    virtual wxString GetCommandHTML(size_t i) const;

    /// Override to return a short text string for the given command
    // virtual wxString GetCommandText(int i) const;

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxCommandHistoryDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMMANDHISTORYDIALOG_UNDO
    void OnCommandhistorydialogUndoClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_COMMANDHISTORYDIALOG_UNDO
    void OnCommandhistorydialogUndoUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMMANDHISTORYDIALOG_REDO
    void OnCommandhistorydialogRedoClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_COMMANDHISTORYDIALOG_REDO
    void OnCommandhistorydialogRedoUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxCommandHistoryDialog event handler declarations

////@begin wxCommandHistoryDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxCommandHistoryDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxCommandHistoryDialog member variables
    wxCommandHistoryListBox* m_commandsCtrl;
////@end wxCommandHistoryDialog member variables

    wxCommandProcessor*         m_commandProcessor;
    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

/*!
    @class wxCommandHistoryListBox
    Shows the commands.
 */

class wxCommandHistoryListBox: public wxHtmlListBox
{
    DECLARE_CLASS(wxCommandHistoryListBox)
    DECLARE_EVENT_TABLE()

public:
    wxCommandHistoryListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxCommandHistoryListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    /// Associates the control with a list of icons
    void SetDialog(wxCommandHistoryDialog* dialog) { m_dialog = dialog; }
    wxCommandHistoryDialog* GetDialog() const { return m_dialog; }

    /// Updates the list, for example if the definition list changed
    void UpdateDefinitions();

    /// Detect checkbox clicks
    void OnLeftDown(wxMouseEvent& event);

private:

    wxCommandHistoryDialog*   m_dialog;
};

#endif
    // _COMMANDHISTORYDIALOG_H_
