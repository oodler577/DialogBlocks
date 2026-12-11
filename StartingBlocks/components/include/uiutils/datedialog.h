/////////////////////////////////////////////////////////////////////////////
// Name:        datedialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/08/03 20:27:56
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DATEDIALOG_H_
#define _DATEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/calctrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCalendarCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXDATECHOOSERDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXDATECHOOSERDIALOG_TITLE _("Date Chooser")
#define SYMBOL_WXDATECHOOSERDIALOG_IDNAME ID_DATE_DIALOG
#define SYMBOL_WXDATECHOOSERDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXDATECHOOSERDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxDateChooserDialog class declaration
 */

class wxDateChooserDialog: public wxDialog
{    
    DECLARE_CLASS( wxDateChooserDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxDateChooserDialog( );
    wxDateChooserDialog( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Date Chooser"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _("Date Chooser"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX );

    /// Creates the controls and sizers
    void CreateControls();

    /// Sets the selected date
    void SetDate(const wxDateTime& date);

    /// Gets the selected date
    wxDateTime GetDate();

////@begin wxDateChooserDialog event handler declarations

#if defined(__WXGTK__) || defined(__WXMSW__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
////@end wxDateChooserDialog event handler declarations

////@begin wxDateChooserDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxDateChooserDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxDateChooserDialog member variables
    wxCalendarCtrl* m_calCtrl;
    /// Control identifiers
    enum {
        ID_DATE_DIALOG = 2450,
        ID_DATE_PICKER_CALCTRL = 2451
    };
////@end wxDateChooserDialog member variables

    wxDateTime  m_currentDate;
};

#endif
    // _DATEDIALOG_H_
