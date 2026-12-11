/////////////////////////////////////////////////////////////////////////////
// Name:        wbstandardconfigsdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/14/04 23:47:59
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBSTANDARDCONFIGSDLG_H_
#define _WBSTANDARDCONFIGSDLG_H_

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

class wbConfigPermutations;
class pmProject;

/*!
 * Control identifiers
 */

#if 0
_("Standard Configurations")
#endif

////@begin control identifiers
#define ID_STANDARD_CONFIG_DIALOG 5102
#define ID_STANDARD_CONFIG_COMPILER 5103
#define ID_STANDARD_CONFIG_CONFIGS 5104
#define SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_TITLE _("Standard Configurations")
#define SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_IDNAME ID_STANDARD_CONFIG_DIALOG
#define SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_POSITION wxDefaultPosition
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
 * wbStandardConfigurationsDialog class declaration
 */

class wbStandardConfigurationsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbStandardConfigurationsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbStandardConfigurationsDialog( );
    ~wbStandardConfigurationsDialog( );
    wbStandardConfigurationsDialog( pmProject* project, wxList* configList, wxWindow* parent, wxWindowID id = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_SIZE, long style = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_STYLE );

    /// Creation
    bool Create( pmProject* project, wxList* configList, wxWindow* parent, wxWindowID id = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_SIZE, long style = SYMBOL_WBSTANDARDCONFIGURATIONSDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Adds all checked configurations
    void AddStandardConfigurations();

////@begin wbStandardConfigurationsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbStandardConfigurationsDialog event handler declarations

////@begin wbStandardConfigurationsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbStandardConfigurationsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbStandardConfigurationsDialog member variables
////@end wbStandardConfigurationsDialog member variables

    pmProject*              m_project;
    wbConfigPermutations*   m_permutations;
    wxList*                 m_configList;
};

#endif
    // _WBSTANDARDCONFIGSDLG_H_
