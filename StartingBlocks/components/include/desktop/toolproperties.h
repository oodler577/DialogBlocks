/////////////////////////////////////////////////////////////////////////////
// Name:        toolproperties.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/01/03 08:02:49
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TOOLPROPERTIES_H_
#define _TOOLPROPERTIES_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "desktop/toolsdb.h"

#include "uiutils/uicustomization.h"

class wxImageBrowserSettings;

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
#define ID_TOOL_PROPERTIES_TITLE 11001
#define ID_TOOL_PROPERTIES_LOCATION 11002
#define ID_TOOL_PROPERTIES_LOCATION_BROWSE 11003
#define ID_TOOL_PROPERTIES_DESCRIPTION 11004
#define ID_TOOL_PROPERTIES_LARGE_ICON 11007
#define ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE 11008
#define ID_TOOL_PROPERTIES_SHOW_IN_MENU 11009
#define SYMBOL_WXTOOLPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTOOLPROPERTIESDIALOG_TITLE wxEmptyString
#define SYMBOL_WXTOOLPROPERTIESDIALOG_IDNAME ID_TOOL_PROPERTIES_DIALOG
#define SYMBOL_WXTOOLPROPERTIESDIALOG_SIZE wxDefaultSize
#define SYMBOL_WXTOOLPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxToolPropertiesDialog class declaration
 */

class wxToolPropertiesDialog: public wxDialog
{    
    DECLARE_CLASS( wxToolPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxToolPropertiesDialog( );
    wxToolPropertiesDialog( wxTool* tool, wxImageBrowserSettings* imageBrowserSettings, wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Tool Properties"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = SYMBOL_WXTOOLPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxTool* tool, wxImageBrowserSettings* imageBrowserSettings, wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Tool Properties"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = SYMBOL_WXTOOLPROPERTIESDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Set help id
    static void SetHelpId(long id) { sm_helpId = id; }

    /// Set customization
    static void SetUICustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

////@begin wxToolPropertiesDialog event handler declarations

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
////@end wxToolPropertiesDialog event handler declarations

////@begin wxToolPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxToolPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxToolPropertiesDialog member variables
    wxTextCtrl* m_title;
    wxTextCtrl* m_location;
    wxTextCtrl* m_description;
    wxTextCtrl* m_largeIconLocation;
    wxCheckBox* m_showInCafe;
////@end wxToolPropertiesDialog member variables

    wxTool*                 m_tool;
    wxImageBrowserSettings* m_imageBrowserSettings;
    static wxUICustomization* sm_uiCustomization;
    static long sm_helpId;
};

#endif
    // _TOOLPROPERTIES_H_
