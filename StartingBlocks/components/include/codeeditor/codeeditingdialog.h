/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditingdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/25/2016 12:25:02 PM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CODEEDITINGDIALOG_H_
#define _CODEEDITINGDIALOG_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

#include "codeeditor/codeeditor.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCodeEditorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_CODEEDITINGDIALOG 10000
#define ID_CODEEDITINGDIALOG_EDITOR 10001
#define SYMBOL_WXCODEEDITINGDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCODEEDITINGDIALOG_TITLE _("Code Preview")
#define SYMBOL_WXCODEEDITINGDIALOG_IDNAME ID_CODEEDITINGDIALOG
#define SYMBOL_WXCODEEDITINGDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXCODEEDITINGDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxCodeEditingDialog class declaration
 */

class wxCodeEditingDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxCodeEditingDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxCodeEditingDialog();
    wxCodeEditingDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITINGDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCODEEDITINGDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCODEEDITINGDIALOG_POSITION, const wxSize& size = SYMBOL_WXCODEEDITINGDIALOG_SIZE, long style = SYMBOL_WXCODEEDITINGDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITINGDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCODEEDITINGDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCODEEDITINGDIALOG_POSITION, const wxSize& size = SYMBOL_WXCODEEDITINGDIALOG_SIZE, long style = SYMBOL_WXCODEEDITINGDIALOG_STYLE );

    /// Destructor
    ~wxCodeEditingDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Returns the code editor control
    wxCodeEditorCtrl* GetEditorCtrl() const { return m_editorCtrl; }

    static void SetCodeEditorSettings(wxCodeEditorSettings* settings) { sm_codeEditorSettings = settings; }
    static wxCodeEditorSettings* GetCodeEditorSettings() { return sm_codeEditorSettings; }

    /// Set the code
    void SetCode(const wxString& code) { m_code = code;  }
    const wxString& GetCode() const { return m_code; }
    
    /// Set the language
    void SetLanguage(const wxString& lang) { m_language = lang;  }
    const wxString& GetLanguage() const { return m_language; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wxCodeEditingDialog event handler declarations

////@end wxCodeEditingDialog event handler declarations

////@begin wxCodeEditingDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxCodeEditingDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxCodeEditingDialog member variables
    wxCodeEditorCtrl* m_editorCtrl;
////@end wxCodeEditingDialog member variables

    static wxCodeEditorSettings* sm_codeEditorSettings;
    wxString    m_language;
    wxString    m_code;
};

/*!
 * wxCodeEditingCtrl class declaration
 */

class wxCodeEditingCtrl: public wxCodeEditorCtrl
{    
    DECLARE_DYNAMIC_CLASS( wxCodeEditingCtrl )

public:
    /// Constructors
    wxCodeEditingCtrl();
    wxCodeEditingCtrl(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Destructor
    ~wxCodeEditingCtrl();

    /// Initialises member variables
    void Init();
    
    /// Editing notification
    virtual void OnModify();

    /// Override to provide storage for editor settings
    virtual wxCodeEditorSettings* GetEditorSettings();
};

#endif
    // _CODEEDITINGDIALOG_H_
