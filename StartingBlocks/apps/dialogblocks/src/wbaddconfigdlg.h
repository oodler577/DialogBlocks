/////////////////////////////////////////////////////////////////////////////
// Name:        wbaddconfigdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/18/04 13:39:51
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBADDCONFIGDLG_H_
#define _WBADDCONFIGDLG_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

class pmProject;
class wbConfigDataDocument;

/*!
 * Control identifiers
 */

#if 0 // For recognition by xgettext
_("Add Configuration")
#endif

////@begin control identifiers
#define ID_ADD_CONFIGURATION_DIALOG 4100
#define ID_ADD_CONFIGURATION_NAME 4101
#define ID_ADD_CONFIGURATION_BY_COMPILER 4102
#define ID_ADD_CONFIGURATION_COMPILERS 4103
#define ID_ADD_CONFIGURATION_DEBUG 4106
#define ID_ADD_CONFIGURATION_ABOUT_COMPILER 4107
#define ID_ADD_CONFIGURATION_BASED_ON 4104
#define ID_ADD_CONFIGURATION_CONFIGS 4105
#define SYMBOL_WBADDCONFIGURATIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBADDCONFIGURATIONDIALOG_TITLE _("Add Configuration")
#define SYMBOL_WBADDCONFIGURATIONDIALOG_IDNAME ID_ADD_CONFIGURATION_DIALOG
#define SYMBOL_WBADDCONFIGURATIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBADDCONFIGURATIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
#ifndef wxFIXED_MINSIZE
#define wxFIXED_MINSIZE 0
#endif

/*!
 * wbAddConfigurationDialog class declaration
 */

class wbAddConfigurationDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbAddConfigurationDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbAddConfigurationDialog( );
    wbAddConfigurationDialog( pmProject* project, wxWindow* parent, wxWindowID id = SYMBOL_WBADDCONFIGURATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBADDCONFIGURATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBADDCONFIGURATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBADDCONFIGURATIONDIALOG_SIZE, long style = SYMBOL_WBADDCONFIGURATIONDIALOG_STYLE );

    /// Creation
    bool Create( pmProject* project, wxWindow* parent, wxWindowID id = SYMBOL_WBADDCONFIGURATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBADDCONFIGURATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBADDCONFIGURATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBADDCONFIGURATIONDIALOG_SIZE, long style = SYMBOL_WBADDCONFIGURATIONDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill choice controls
    void FillControls();

    /// Set the name according to the current state of
    /// the controls (i.e. something changed)
    void SuggestName();

    /// Get the new configuration
    wbConfigDataDocument* GetConfig() { return m_config; }

////@begin wbAddConfigurationDialog event handler declarations

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_ADD_CONFIGURATION_COMPILERS
    void OnAddConfigurationCompilersSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_COMPILERS
    void OnAddConfigurationCompilersUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_ADD_CONFIGURATION_DEBUG
    void OnAddConfigurationDebugClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_DEBUG
    void OnAddConfigurationDebugUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ADD_CONFIGURATION_ABOUT_COMPILER
    void OnAddConfigurationAboutCompilerClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_ABOUT_COMPILER
    void OnAddConfigurationAboutCompilerUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_ADD_CONFIGURATION_CONFIGS
    void OnAddConfigurationConfigsSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_CONFIGS
    void OnAddConfigurationConfigsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbAddConfigurationDialog event handler declarations

////@begin wbAddConfigurationDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbAddConfigurationDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbAddConfigurationDialog member variables
////@end wbAddConfigurationDialog member variables

    pmProject* m_project;
    wbConfigDataDocument* m_config;
};

#endif
    // _WBADDCONFIGDLG_H_
