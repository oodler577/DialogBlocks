/////////////////////////////////////////////////////////////////////////////
// Name:        wbversionconflictdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/03/2007 11:30:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBVERSIONCONFLICTDLG_H_
#define _WBVERSIONCONFLICTDLG_H_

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
#define ID_VERSIONCONFLICTDIALOG 13700
#define ID_VERSIONCONFLICT_MESSAGE 13703
#define ID_VERSIONCONFLICT_CHANGE_GLOBAL 13701
#define ID_VERSIONCONFLICT_CHANGE_CONFIG 13702
#define SYMBOL_WBVERSIONCONFLICTDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBVERSIONCONFLICTDIALOG_TITLE _("wxWidgets Version Conflict")
#define SYMBOL_WBVERSIONCONFLICTDIALOG_IDNAME ID_VERSIONCONFLICTDIALOG
#define SYMBOL_WBVERSIONCONFLICTDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBVERSIONCONFLICTDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbVersionConflictDialog class declaration
 */

class wbVersionConflictDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbVersionConflictDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbVersionConflictDialog();
    wbVersionConflictDialog( const wxString& msg, wxWindow* parent, wxWindowID id = SYMBOL_WBVERSIONCONFLICTDIALOG_IDNAME, const wxString& caption = SYMBOL_WBVERSIONCONFLICTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBVERSIONCONFLICTDIALOG_POSITION, const wxSize& size = SYMBOL_WBVERSIONCONFLICTDIALOG_SIZE, long style = SYMBOL_WBVERSIONCONFLICTDIALOG_STYLE );

    /// Creation
    bool Create( const wxString& msg, wxWindow* parent, wxWindowID id = SYMBOL_WBVERSIONCONFLICTDIALOG_IDNAME, const wxString& caption = SYMBOL_WBVERSIONCONFLICTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBVERSIONCONFLICTDIALOG_POSITION, const wxSize& size = SYMBOL_WBVERSIONCONFLICTDIALOG_SIZE, long style = SYMBOL_WBVERSIONCONFLICTDIALOG_STYLE );

    /// Destructor
    ~wbVersionConflictDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    bool ChangeGlobalVersion() const;
    bool ChangeConfigVersion() const;

////@begin wbVersionConflictDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wbVersionConflictDialog event handler declarations

////@begin wbVersionConflictDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbVersionConflictDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbVersionConflictDialog member variables
    wxStaticText* m_msgCtrl;
    wxRadioButton* m_changeGlobalCtrl;
    wxRadioButton* m_changeConfigCtrl;
////@end wbVersionConflictDialog member variables

    wxString m_msg;
};

#endif
    // _WBVERSIONCONFLICTDLG_H_
