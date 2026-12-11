/////////////////////////////////////////////////////////////////////////////
// Name:        wbexpandvariablesdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/04 12:03:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBEXPANDVARIABLESDLG_H_
#define _WBEXPANDVARIABLESDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#if 0
_("Expand Variables")
#endif

////@begin control identifiers
#define ID_DIALOG 4800
#define ID_EXPAND_VARIABLES_NAME 4801
#define ID_EXPAND_SETTING_CURRENT_SETTING 4802
#define ID_EXPAND_SETTING_EXPANDED_SETTING 4803
#define SYMBOL_WBEXPANDVARIABLESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBEXPANDVARIABLESDIALOG_TITLE _("Expand Variables")
#define SYMBOL_WBEXPANDVARIABLESDIALOG_IDNAME ID_DIALOG
#define SYMBOL_WBEXPANDVARIABLESDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBEXPANDVARIABLESDIALOG_POSITION wxDefaultPosition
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
 * wbExpandVariablesDialog class declaration
 */

class wbExpandVariablesDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbExpandVariablesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbExpandVariablesDialog( );
    wbExpandVariablesDialog( const wxString& settingName, const wxString& originalSetting, const wxString& expandedSetting, wxWindow* parent, wxWindowID id = SYMBOL_WBEXPANDVARIABLESDIALOG_IDNAME, const wxString& caption = SYMBOL_WBEXPANDVARIABLESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBEXPANDVARIABLESDIALOG_POSITION, const wxSize& size = SYMBOL_WBEXPANDVARIABLESDIALOG_SIZE, long style = SYMBOL_WBEXPANDVARIABLESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBEXPANDVARIABLESDIALOG_IDNAME, const wxString& caption = SYMBOL_WBEXPANDVARIABLESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBEXPANDVARIABLESDIALOG_POSITION, const wxSize& size = SYMBOL_WBEXPANDVARIABLESDIALOG_SIZE, long style = SYMBOL_WBEXPANDVARIABLESDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();
    
////@begin wbExpandVariablesDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbExpandVariablesDialog event handler declarations

////@begin wbExpandVariablesDialog member function declarations

    wxString GetExpandedSetting() const { return m_expandedSetting ; }
    void SetExpandedSetting(wxString value) { m_expandedSetting = value ; }

    wxString GetOriginalSetting() const { return m_originalSetting ; }
    void SetOriginalSetting(wxString value) { m_originalSetting = value ; }

    wxString GetSettingName() const { return m_settingName ; }
    void SetSettingName(wxString value) { m_settingName = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbExpandVariablesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbExpandVariablesDialog member variables
    wxString m_expandedSetting;
    wxString m_originalSetting;
    wxString m_settingName;
////@end wbExpandVariablesDialog member variables
};

#endif
    // _WBEXPANDVARIABLESDLG_H_
