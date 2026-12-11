/////////////////////////////////////////////////////////////////////////////
// Name:        driveselectiondlg.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     31/10/2007 10:25:23
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DRIVESELECTIONDLG_H_
#define _DRIVESELECTIONDLG_H_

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

////@begin control identifiers
#define SYMBOL_WXDRIVESELECTIONDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXDRIVESELECTIONDIALOG_TITLE _("Drive Selection")
#define SYMBOL_WXDRIVESELECTIONDIALOG_IDNAME ID_DRIVESELECTIONDIALOG
#define SYMBOL_WXDRIVESELECTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXDRIVESELECTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxDriveSelectionDialog class declaration
 */

class wxDriveSelectionDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxDriveSelectionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxDriveSelectionDialog();
    wxDriveSelectionDialog( const wxString& externalDrive, wxWindow* parent, wxWindowID id = SYMBOL_WXDRIVESELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXDRIVESELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXDRIVESELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXDRIVESELECTIONDIALOG_SIZE, long style = SYMBOL_WXDRIVESELECTIONDIALOG_STYLE );

    /// Creation
    bool Create( const wxString& externalDrive, wxWindow* parent, wxWindowID id = SYMBOL_WXDRIVESELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXDRIVESELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXDRIVESELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXDRIVESELECTIONDIALOG_SIZE, long style = SYMBOL_WXDRIVESELECTIONDIALOG_STYLE );

    /// Destructor
    ~wxDriveSelectionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

////@begin wxDriveSelectionDialog event handler declarations

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRIVESELECTIONDIALOG_BROWSE
    void OnDriveselectiondialogBrowseClick( wxCommandEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DRIVESELECTIONDIALOG_NOTREQUIRED
    void OnDriveselectiondialogNotrequiredClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_DRIVESELECTIONDIALOG_NOTREQUIRED
    void OnDriveselectiondialogNotrequiredUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxDriveSelectionDialog event handler declarations

////@begin wxDriveSelectionDialog member function declarations

    bool GetCanIgnoreDrive() const { return m_canIgnoreDrive ; }
    void SetCanIgnoreDrive(bool value) { m_canIgnoreDrive = value ; }

    wxString GetDrive() const { return m_drive ; }
    void SetDrive(wxString value) { m_drive = value ; }

   /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

   /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxDriveSelectionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxDriveSelectionDialog member variables
    wxComboBox* m_driveComboBox;
    bool m_canIgnoreDrive;
    wxString m_drive;
   /// Control identifiers
    enum {
        ID_DRIVESELECTIONDIALOG = 20500,
        ID_DRIVESELECTIONDIALOG_DRIVE = 20501,
        ID_DRIVESELECTIONDIALOG_BROWSE = 20502,
        ID_DRIVESELECTIONDIALOG_NOTREQUIRED = 20503
    };
////@end wxDriveSelectionDialog member variables
};

#endif
    // _DRIVESELECTIONDLG_H_
