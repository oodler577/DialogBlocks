/////////////////////////////////////////////////////////////////////////////
// Name:        wbreassigndialog.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/21/04 12:59:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBREASSIGNDIALOG_H_
#define _WBREASSIGNDIALOG_H_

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
_("Regenerate Code")
#endif

////@begin control identifiers
#define ID_REASSIGN_DIALOG 3900
#define ID_REASSIGN_VALUES 3901
#define ID_REASSIGN_NAMES_AND_VALUES 3902
#define ID_REASSIGN_GLOBALLY 3903
#define SYMBOL_WBREASSIGNDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBREASSIGNDIALOG_TITLE _("Regenerate Code")
#define SYMBOL_WBREASSIGNDIALOG_IDNAME ID_REASSIGN_DIALOG
#define SYMBOL_WBREASSIGNDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBREASSIGNDIALOG_POSITION wxDefaultPosition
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
 * wbReassignDialog class declaration
 */

class wbReassignDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbReassignDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbReassignDialog( );
    wbReassignDialog( wxWindow* parent, wxWindowID id = SYMBOL_WBREASSIGNDIALOG_IDNAME, const wxString& caption = SYMBOL_WBREASSIGNDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBREASSIGNDIALOG_POSITION, const wxSize& size = SYMBOL_WBREASSIGNDIALOG_SIZE, long style = SYMBOL_WBREASSIGNDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBREASSIGNDIALOG_IDNAME, const wxString& caption = SYMBOL_WBREASSIGNDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBREASSIGNDIALOG_POSITION, const wxSize& size = SYMBOL_WBREASSIGNDIALOG_SIZE, long style = SYMBOL_WBREASSIGNDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();
    
    bool GetGloballyUnique() const { return m_globallyUniqueCtrl->GetValue(); }

////@begin wbReassignDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbReassignDialog event handler declarations

////@begin wbReassignDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbReassignDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    /// Return true if we should reassign names _and_ values.
    bool NamesAndValues();

////@begin wbReassignDialog member variables
    wxCheckBox* m_globallyUniqueCtrl;
////@end wbReassignDialog member variables
};

#endif
    // _WBREASSIGNDIALOG_H_
