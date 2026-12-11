/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewappdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/07/04 10:56:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBNEWAPPDLG_H_
#define _WBNEWAPPDLG_H_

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
_("New Application")
#endif

////@begin control identifiers
#define ID_APP_SETTINGS_PAGE 3406
#define ID_NEW_APP_NAME 3407
#define ID_NEW_APP_HEADER_FILENAME 3408
#define ID_NEW_APP_IMPLEMENTATION_FILENAME 3409
#define SYMBOL_WBNEWAPPDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBNEWAPPDIALOG_TITLE _("New Application")
#define SYMBOL_WBNEWAPPDIALOG_IDNAME ID_APP_SETTINGS_PAGE
#define SYMBOL_WBNEWAPPDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBNEWAPPDIALOG_POSITION wxDefaultPosition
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
 * wbNewAppDialog class declaration
 */

class wbNewAppDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbNewAppDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewAppDialog( );
    wbNewAppDialog( wxWindow* parent, wxWindowID id = SYMBOL_WBNEWAPPDIALOG_IDNAME, const wxString& caption = SYMBOL_WBNEWAPPDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBNEWAPPDIALOG_POSITION, const wxSize& size = SYMBOL_WBNEWAPPDIALOG_SIZE, long style = SYMBOL_WBNEWAPPDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBNEWAPPDIALOG_IDNAME, const wxString& caption = SYMBOL_WBNEWAPPDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBNEWAPPDIALOG_POSITION, const wxSize& size = SYMBOL_WBNEWAPPDIALOG_SIZE, long style = SYMBOL_WBNEWAPPDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Set suggested names
    void SetSuggestedNames(const wxString& projectName);

////@begin wbNewAppDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for wxID_STATIC
    void OnStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEW_APP_NAME
    void OnNewAppNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEW_APP_HEADER_FILENAME
    void OnNewAppHeaderFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEW_APP_IMPLEMENTATION_FILENAME
    void OnNewAppImplementationFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbNewAppDialog event handler declarations

////@begin wbNewAppDialog member function declarations

    wxString GetAppClassHeader() const { return m_appClassHeader ; }
    void SetAppClassHeader(wxString value) { m_appClassHeader = value ; }

    wxString GetAppClassImplementation() const { return m_appClassImplementation ; }
    void SetAppClassImplementation(wxString value) { m_appClassImplementation = value ; }

    wxString GetAppClassName() const { return m_appClassName ; }
    void SetAppClassName(wxString value) { m_appClassName = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewAppDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewAppDialog member variables
    wxString m_appClassHeader;
    wxString m_appClassImplementation;
    wxString m_appClassName;
////@end wbNewAppDialog member variables
};

#endif
    // _WBNEWAPPDLG_H_
