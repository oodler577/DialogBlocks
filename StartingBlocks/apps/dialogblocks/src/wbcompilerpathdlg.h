/////////////////////////////////////////////////////////////////////////////
// Name:        wbcompilerpathdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/04 20:03:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBCOMPILERPATHDLG_H_
#define _WBCOMPILERPATHDLG_H_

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

class wbConfigDataTemplate;

/*!
 * Control identifiers
 */

#if 0
_("Specify Compiler Path")
#endif

////@begin control identifiers
#define ID_COMPILER_PATH_DIALOG 4900
#define ID_COMPILERPATHDLG_MSG 4904
#define ID_COMPILER_PATH_DIALOG_NAME 4901
#define ID_COMPILER_DIALOG_PATH 4902
#define ID_COMPILER_PATH_BROWSE 4903
#define SYMBOL_WBCOMPILERPATHDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCOMPILERPATHDIALOG_TITLE _("Specify Compiler Path")
#define SYMBOL_WBCOMPILERPATHDIALOG_IDNAME ID_COMPILER_PATH_DIALOG
#define SYMBOL_WBCOMPILERPATHDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBCOMPILERPATHDIALOG_POSITION wxDefaultPosition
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
 * wbCompilerPathDialog class declaration
 */

class wbCompilerPathDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbCompilerPathDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCompilerPathDialog( );
    wbCompilerPathDialog( wbConfigDataTemplate* templ, const wxString& currentPath, const wxString& errMsg, wxWindow* parent, wxWindowID id = SYMBOL_WBCOMPILERPATHDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCOMPILERPATHDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCOMPILERPATHDIALOG_POSITION, const wxSize& size = SYMBOL_WBCOMPILERPATHDIALOG_SIZE, long style = SYMBOL_WBCOMPILERPATHDIALOG_STYLE );

    /// Creation
    bool Create( wbConfigDataTemplate* templ, const wxString& currentPath, const wxString& errMsg, wxWindow* parent, wxWindowID id = SYMBOL_WBCOMPILERPATHDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCOMPILERPATHDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCOMPILERPATHDIALOG_POSITION, const wxSize& size = SYMBOL_WBCOMPILERPATHDIALOG_SIZE, long style = SYMBOL_WBCOMPILERPATHDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbCompilerPathDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMPILER_PATH_BROWSE
    void OnCompilerPathBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbCompilerPathDialog event handler declarations

////@begin wbCompilerPathDialog member function declarations

    wxString GetCompilerName() const { return m_compilerName ; }
    void SetCompilerName(wxString value) { m_compilerName = value ; }

    wxString GetCompilerPath() const { return m_compilerPath ; }
    void SetCompilerPath(wxString value) { m_compilerPath = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCompilerPathDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCompilerPathDialog member variables
    wxStaticText* m_msgStatic;
    wxString m_compilerName;
    wxString m_compilerPath;
////@end wbCompilerPathDialog member variables

    wbConfigDataTemplate* m_template;
    wxString m_errMsg;
};

#endif
    // _WBCOMPILERPATHDLG_H_
