/////////////////////////////////////////////////////////////////////////////
// Name:        wbremovefunction.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/21/03 15:53:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBREMOVEFUNCTION_H_
#define _WBREMOVEFUNCTION_H_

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

/*!
 * Control identifiers
 */

#if 0
_("Remove function")
#endif

////@begin control identifiers
#define ID_REMOVE_FUNCTION_DIALOG 10000
#define ID_REMOVE_FUNCTION_TEXTCTRL 10001
#define SYMBOL_WBREMOVEFUNCTIONDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBREMOVEFUNCTIONDIALOG_TITLE _("Remove function")
#define SYMBOL_WBREMOVEFUNCTIONDIALOG_IDNAME ID_REMOVE_FUNCTION_DIALOG
#define SYMBOL_WBREMOVEFUNCTIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBREMOVEFUNCTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbRemoveFunctionDialog class declaration
 */

class wbRemoveFunctionDialog: public wxDialog
{    
    DECLARE_CLASS( wbRemoveFunctionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbRemoveFunctionDialog( );
    wbRemoveFunctionDialog( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Remove function"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Remove function"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbRemoveFunctionDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbRemoveFunctionDialog event handler declarations

////@begin wbRemoveFunctionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbRemoveFunctionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    /// Set the code text
    void SetCode(const wxString& text) { m_codeCtrl->SetValue(text); m_codeCtrl->SetSelection(0, 0); }

////@begin wbRemoveFunctionDialog member variables
    wxTextCtrl* m_codeCtrl;
////@end wbRemoveFunctionDialog member variables
};

#endif
    // _WBREMOVEFUNCTION_H_
