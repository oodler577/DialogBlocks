/////////////////////////////////////////////////////////////////////////////
// Name:        customcmddlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/05 17:48:08
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CUSTOMCMDDLG_H_
#define _CUSTOMCMDDLG_H_

/*!
 * Includes
 */

#include "wbcustomcommand.h"

////@begin includes
#include "wx/valgen.h"
#include "wx/html/htmlwin.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "wbutils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#if 0
_("Custom Command Definition")
#endif

////@begin control identifiers
#define ID_MYDIALOG 6100
#define ID_CUSTOM_COMMAND_NAME 6101
#define ID_CUSTOM_COMMAND_DESCRIPTION 6102
#define ID_CUSTOM_COMMAND_EVENTS 6103
#define ID_CUSTOM_COMMAND_EVENT_DESCRIPTION 6113
#define ID_CUSTOM_COMMAND_COMMAND 6104
#define ID_CUSTOM_COMMAND_MENU_COMMAND 6110
#define ID_CUSTOM_COMMAND_ARGUMENTS 6105
#define ID_CUSTOM_COMMAND_MENU_ARGUMENTS 6112
#define ID_CUSTOM_COMMAND_WORKING_DIR 6106
#define ID_CUSTOM_COMMAND_MENU_WORKINGDIR 6114
#define ID_CUSTOM_COMMAND_SYNCHRONOUS 6109
#define ID_CUSTOM_COMMAND_TIMEOUT 6111
#define ID_CUSTOM_COMMAND_IS_GUI 6107
#define ID_CUSTOM_COMMAND_SHOW_OUTPUT_WINDOW 6108
#define SYMBOL_WBCUSTOMCOMMANDDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCUSTOMCOMMANDDIALOG_TITLE _("Custom Command Definition")
#define SYMBOL_WBCUSTOMCOMMANDDIALOG_IDNAME ID_MYDIALOG
#define SYMBOL_WBCUSTOMCOMMANDDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBCUSTOMCOMMANDDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbCustomCommandDialog class declaration
 */

class wbCustomCommandDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbCustomCommandDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCustomCommandDialog( );
    wbCustomCommandDialog( wbCustomCommandDefinitions* definitions, wbCustomCommandDefinition* def, bool newDef, wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCOMMANDDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCUSTOMCOMMANDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCUSTOMCOMMANDDIALOG_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCOMMANDDIALOG_SIZE, long style = SYMBOL_WBCUSTOMCOMMANDDIALOG_STYLE );
    ~wbCustomCommandDialog( );

    /// Creation
    bool Create( wbCustomCommandDefinitions* definitions, wbCustomCommandDefinition* def, bool newDef, wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCOMMANDDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCUSTOMCOMMANDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCUSTOMCOMMANDDIALOG_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCOMMANDDIALOG_SIZE, long style = SYMBOL_WBCUSTOMCOMMANDDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fills the event checklistbox
    void FillEventList();

    /// Add keywords to popup menu
    void AddKeywordsToMenu(wxMenu* menu);

    /// Show the keyword menu for the given button
    void ShowKeywordMenu(wxButton* button);

    /// Process keyword menu command
    void OnKeywordMenuCommand(wxCommandEvent& event);

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wbCustomCommandDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_COMMAND_EVENTS
    void OnCustomCommandEventsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_COMMAND
    void OnCustomCommandMenuCommandClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_ARGUMENTS
    void OnCustomCommandMenuArgumentsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_WORKINGDIR
    void OnCustomCommandMenuWorkingdirClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbCustomCommandDialog event handler declarations

////@begin wbCustomCommandDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCustomCommandDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCustomCommandDialog member variables
////@end wbCustomCommandDialog member variables

    wbCustomCommandDefinitions* m_definitions;
    wbCustomCommandDefinition* m_definition;
    bool m_newDefinition;
    wxMenu* m_keywordMenu;
};

#define ID_CUSTOM_COMMAND_KEYWORD_MENU_FIRST    6150
#define ID_CUSTOM_COMMAND_KEYWORD_MENU_LAST     6199

#endif
    // _CUSTOMCMDDLG_H_
