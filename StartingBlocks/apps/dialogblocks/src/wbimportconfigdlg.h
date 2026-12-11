/////////////////////////////////////////////////////////////////////////////
// Name:        wbimportconfigdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     05/29/06 14:58:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBIMPORTCONFIGDLG_H_
#define _WBIMPORTCONFIGDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_IMPORT_CONFIGURATIONS 12000
#define ID_IMPORT_CONFIGURATIONS_LISTBOX 12001
#define ID_IMPORT_CONFIGURATIONS_CHECK_ALL 12002
#define ID_IMPORT_CONFIGURATIONS_CLEAR_ALL 12003
#define ID_IMPORT_CONFIGURATIONS_REPLACE_EXISTING 12004
#define SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_TITLE _("Import Configurations")
#define SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_IDNAME ID_IMPORT_CONFIGURATIONS
#define SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbImportConfigurationsDialog class declaration
 */

class wbImportConfigurationsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbImportConfigurationsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbImportConfigurationsDialog( );
    wbImportConfigurationsDialog( wxList* configs, wxWindow* parent, wxWindowID id = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_SIZE, long style = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_STYLE );

    /// Creation
    bool Create( wxList* configs, wxWindow* parent, wxWindowID id = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_SIZE, long style = SYMBOL_WBIMPORTCONFIGURATIONSDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Fills the list of configurations
    void FillConfigs();

    /// Should we silently replace any existing configuration?
    bool ReplaceExisting();

////@begin wbImportConfigurationsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_IMPORT_CONFIGURATIONS_CHECK_ALL
    void OnImportConfigurationsCheckAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_IMPORT_CONFIGURATIONS_CLEAR_ALL
    void OnImportConfigurationsClearAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbImportConfigurationsDialog event handler declarations

////@begin wbImportConfigurationsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbImportConfigurationsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbImportConfigurationsDialog member variables
    wxCheckListBox* m_configurationsCtrl;
    wxCheckBox* m_replaceExistingCtrl;
////@end wbImportConfigurationsDialog member variables

    wxList*  m_configs;
};

#endif
    // _WBIMPORTCONFIGDLG_H_
