/////////////////////////////////////////////////////////////////////////////
// Name:        regeneratedialog.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _REGENERATEDIALOG_H_
#define _REGENERATEDIALOG_H_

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

////@begin control identifiers
#define ID_DIALOG 10000
#define ID_REGENERATE_MERGE 10001
#define ID_REGENERATE_OVERWRITE 10003
#define SYMBOL_WBREGENERATEDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBREGENERATEDIALOG_TITLE _("Regenerate Code")
#define SYMBOL_WBREGENERATEDIALOG_IDNAME ID_DIALOG
#define SYMBOL_WBREGENERATEDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBREGENERATEDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbRegenerateDialog class declaration
 */

class wbRegenerateDialog: public wxDialog
{    
    DECLARE_CLASS( wbRegenerateDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructor
    wbRegenerateDialog( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Regenerate Code"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbRegenerateDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

////@end wbRegenerateDialog event handler declarations

////@begin wbRegenerateDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbRegenerateDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    /// Return true if we should merge rather than completely regenerate. 
    bool Merge();

////@begin wbRegenerateDialog member variables
////@end wbRegenerateDialog member variables
};

#endif
    // _REGENERATEDIALOG_H_
