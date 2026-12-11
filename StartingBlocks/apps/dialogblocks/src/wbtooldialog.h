/////////////////////////////////////////////////////////////////////////////
// Name:        wbtooldialog.h
// Purpose:
// Author:      Julian Smart
// Modified by: 
// Created:     12/01/03 07:59:43
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBTOOLDIALOG_H_
#define _WBTOOLDIALOG_H_

#ifdef __GNUG__
#pragma interface "wbtooldialog.h"
#endif

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"

/*!
 * Includes
 */

////@begin includes
#include "wx/html/htmlwin.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxHtmlWindow;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_DIALOG 10000
#define SYMBOL_WBTOOLSETTINGS_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WBTOOLSETTINGS_TITLE _("Tools")
#define SYMBOL_WBTOOLSETTINGS_IDNAME ID_DIALOG
#define SYMBOL_WBTOOLSETTINGS_SIZE wxSize(400, 300)
#define SYMBOL_WBTOOLSETTINGS_POSITION wxDefaultPosition
#define ID_TOOL_EDITOR_TOOLS 10001
#define ID_TOOL_EDITOR_ADD 10002
#define ID_TOOL_EDITOR_DELETE 10003
#define ID_TOOL_EDITOR_EDIT 10004
#define ID_TOOL_EDITOR_DESCRIPTION 10005
////@end control identifiers

/*!
 * wbToolSettings class declaration
 */

class wbToolSettings: public pmSettingsPage
{
    DECLARE_CLASS( wbToolSettings )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbToolSettings( );
    wbToolSettings( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    /// Initialises the listbox from the tools
    void InitialiseListBox();

    /// Shows the description for the current or specified selection
    void ShowDescription(int sel = -1);

    /// Blanks the description
    void BlankDescription();

    // Regenerates the Cafe HTML
    void RegenerateHTML();

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

////@begin wbToolSettings event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_TOOL_EDITOR_TOOLS
    void OnToolEditorToolsSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TOOL_EDITOR_TOOLS
    void OnToolEditorToolsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_EDITOR_ADD
    void OnToolEditorAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TOOL_EDITOR_ADD
    void OnToolEditorAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_EDITOR_DELETE
    void OnToolEditorDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TOOL_EDITOR_DELETE
    void OnToolEditorDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_EDITOR_EDIT
    void OnToolEditorEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TOOL_EDITOR_EDIT
    void OnToolEditorEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TOOL_EDITOR_DESCRIPTION
    void OnToolEditorDescriptionUpdate( wxUpdateUIEvent& event );

////@end wbToolSettings event handler declarations

////@begin wbToolSettings member function declarations


    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbToolSettings member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    // Is the project present?
    bool IsProjectPresent();

////@begin wbToolSettings member variables
    wxListBox* m_toolListBox;
    wxHtmlWindow* m_descriptionWindow;
////@end wbToolSettings member variables
};

#endif
    // _WBTOOLDIALOG_H_
