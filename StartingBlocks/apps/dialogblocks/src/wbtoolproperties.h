/////////////////////////////////////////////////////////////////////////////
// Name:        wbtoolproperties.h
// Purpose:
// Author:      Julian Smart
// Modified by: 
// Created:     12/01/03 08:02:49
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBTOOLPROPERTIES_H_
#define _WBTOOLPROPERTIES_H_

#ifdef __GNUG__
#pragma interface "wbtoolproperties.h"
#endif

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/cshelp.h"
////@end includes

#include "wbtools.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_TOOL_PROPERTIES_DIALOG 11000
#define SYMBOL_WBTOOLPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WBTOOLPROPERTIESDIALOG_TITLE _("Tool Properties")
#define SYMBOL_WBTOOLPROPERTIESDIALOG_IDNAME ID_TOOL_PROPERTIES_DIALOG
#define SYMBOL_WBTOOLPROPERTIESDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBTOOLPROPERTIESDIALOG_POSITION wxDefaultPosition
#define ID_TOOL_PROPERTIES_TITLE 11001
#define ID_TOOL_PROPERTIES_LOCATION 11002
#define ID_TOOL_PROPERTIES_LOCATION_BROWSE 11003
#define ID_TOOL_PROPERTIES_DESCRIPTION 11004
#define ID_TOOL_PROPERTIES_LARGE_ICON 11007
#define ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE 11008
#define ID_TOOL_PROPERTIES_SHOW_IN_MENU 11009
////@end control identifiers

/*!
 * wbToolPropertiesDialog class declaration
 */

class wbToolPropertiesDialog: public wxDialog
{
    DECLARE_CLASS( wbToolPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbToolPropertiesDialog( );
    wbToolPropertiesDialog( wbTool* tool, wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Tool Properties"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creation
    bool Create( wbTool* tool, wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Tool Properties"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbToolPropertiesDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LOCATION_BROWSE
    void OnToolPropertiesLocationBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE
    void OnToolPropertiesLargeIconBrowseClick( wxCommandEvent& event );

#if defined(__WXMSW__) || defined(__WXGTK__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
#if defined(__WXMSW__) || defined(__WXGTK__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
////@end wbToolPropertiesDialog event handler declarations

////@begin wbToolPropertiesDialog member function declarations


    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbToolPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbToolPropertiesDialog member variables
    wxTextCtrl* m_title;
    wxTextCtrl* m_location;
    wxTextCtrl* m_description;
    wxTextCtrl* m_largeIconLocation;
    wxCheckBox* m_showInCafe;
////@end wbToolPropertiesDialog member variables

    wbTool* m_tool;
};

#endif
    // _WBTOOLPROPERTIES_H_

