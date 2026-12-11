/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewdialog.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      $Id: wbnewdialog.h,v 1.4 2007/08/17 23:23:39 anthemion Exp $
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBNEWDIALOG_H_
#define _WBNEWDIALOG_H_

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_NEW_DIALOG_DIALOG 10000
#define ID_NEW_DIALOG_TITLE 10001
#define ID_NEW_DIALOG_CLASS_NAME 10002
#define ID_NEW_DIALOG_CLASS_FILENAME 10003
#define ID_NEW_DIALOG_HEADER_FILENAME 10004
#define ID_NEW_DIALOG_XRC_FILENAME 10007
#define wbID_BASE_CLASS_STATIC 10005
#define ID_NEW_DIALOG_BASE_CLASS 10006
#define SYMBOL_WBNEWDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBNEWDIALOG_TITLE _("New Dialog")
#define SYMBOL_WBNEWDIALOG_IDNAME ID_NEW_DIALOG_DIALOG
#define SYMBOL_WBNEWDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBNEWDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbNewDialog class declaration
 */

class wbNewDialog: public wxDialog
{    
public:
    /// Constructor
    wbNewDialog( const wxString& appKind, int windowType, wbWorkingModeType workingMode, wxWindow* parent, wxWindowID id = -1, const wxString& caption = _T("New Dialog"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxCLOSE_BOX|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    wxBitmap GetBitmapResource( const wxString& name );
    wxIcon GetIconResource( const wxString& name );

    // Construct a filename given a class name    
    wxString GetFilenameForClassName(const wxString& className, const wxString& extension);

////@begin wbNewDialog event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_DIALOG_TITLE
    void OnNewDialogTitleUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_DIALOG_CLASS_NAME
    void OnNewDialogClassNameUpdated( wxCommandEvent& event );

#if defined(__WXMSW__) || defined(__WXGTK__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
#if defined(__WXMSW__) || defined(__WXGTK__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

#endif
////@end wbNewDialog event handler declarations

    void OnCPPFocus( wxCommandEvent& event );
    void OnHFocus( wxCommandEvent& event );

    wxString GetTitle() const { return m_title; }
    wxString GetClassName() const { return m_className; }
    wxString GetFilename() const { return m_filename; }
    wxString GetHeaderFilename() const { return m_headerFilename; }
    wxString GetXRCFilename() const { return m_xrcFilename; }
    wxString GetBaseClass() const { return m_baseClass; }

    static bool ShowToolTips() ;

////@begin wbNewDialog member variables
    wxBoxSizer* m_topSizer;
    wxTextCtrl* m_windowTitleCtrl;
    wxBoxSizer* m_cppSizer;
    wxTextCtrl* m_classNameCtrl;
    wxTextCtrl* m_implementationFilenameCtrl;
    wxTextCtrl* m_headerFilenameCtrl;
    wxBoxSizer* m_xrcSizer;
    wxTextCtrl* m_xrcFilenameCtrl;
    wxChoice* m_baseClassCtrl;
////@end wbNewDialog member variables

protected:
    wxString    m_title;
    wxString    m_className;
    wxString    m_filename;
    wxString    m_headerFilename;
    wxString    m_baseClass;
    wxString    m_xrcFilename;
    int         m_windowType;
    wbWorkingModeType m_workingMode;
    wxString    m_appKind;

    DECLARE_CLASS( wbNewDialog )
    DECLARE_EVENT_TABLE()

};

#endif
    // _WBNEWDIALOG_H_
