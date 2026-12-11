/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewproject.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBNEWPROJECT_H_
#define _WBNEWPROJECT_H_

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#if 0
_("New Project")
#endif

////@begin control identifiers
#define ID_NEW_PROJECT_DIALOG -1
#define ID_NEW_PROJECT_FILENAME 4200
#define ID_NEW_PROJECT_BROWSE 4202
#define ID_NEW_PROJECT_USER_NAME 4201
#define ID_NEW_PROJECT_COPYRIGHT 4203
#define SYMBOL_WBNEWPROJECTDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WBNEWPROJECTDIALOG_TITLE _("New Project")
#define SYMBOL_WBNEWPROJECTDIALOG_IDNAME ID_NEW_PROJECT_DIALOG
#define SYMBOL_WBNEWPROJECTDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBNEWPROJECTDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbNewProjectDialog class declaration
 */

class wbNewProjectDialog: public wxDialog
{    
public:
    /// Constructor
    wbNewProjectDialog( wxWindow* parent, wxWindowID id = -1, const wxString& caption = _T("New Project"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    wxBitmap GetBitmapResource( const wxString& name );
    wxIcon GetIconResource( const wxString& name );

////@begin wbNewProjectDialog event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_PROJECT_FILENAME
    void OnNewProjectFilenameUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEW_PROJECT_BROWSE
    void OnNewProjectBrowse( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEW_PROJECT_BROWSE
    void OnUpdateNewProjectBrowse( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_CANCEL
    void OnCancelUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbNewProjectDialog event handler declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    wxString GetFilename() const { return m_filename; }
    wxString GetUserName() const { return m_userName; }
    wxString GetCopyright() const { return m_userCopyright; }

protected:
    wxString    m_filename;
    wxString    m_userName;
    wxString    m_userCopyright;

    DECLARE_CLASS( wbNewProjectDialog )
    DECLARE_EVENT_TABLE()
};

#endif
    // _WBNEWPROJECT_H_
