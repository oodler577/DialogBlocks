/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthtmlpropertiesdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/09/2012 11:06:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTHTMLPROPERTIESDIALOG_H_
#define _RICHTEXTHTMLPROPERTIESDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "richtextutils/richtexthtmlobject.h"
#include "uiutils/uicustomization.h"
#include "codeeditor/codeeditor.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxHTMLPropertiesEditorCodeEditorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

////@begin control identifiers
#define SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_TITLE _("HTML Object Properties")
#define SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_IDNAME ID_RICHTEXTHTMLPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextHTMLPropertiesDialog class declaration
 */

class wxRichTextHTMLPropertiesDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextHTMLPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextHTMLPropertiesDialog();
    wxRichTextHTMLPropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTHTMLPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxRichTextHTMLPropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    /// Set/get info
    wxRichTextHTMLInfo& GetInfo() { return m_info; }
    const wxRichTextHTMLInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextHTMLInfo& info) { m_info = info; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    static wxRichTextSpecialObjectTemplates* GetTemplates() { return sm_templates; }
    static void SetTemplates(wxRichTextSpecialObjectTemplates* templates) { sm_templates = templates; }
    
    static wxCodeEditorSettings* GetCodeEditorSettings() { return sm_codeEditorSettings; }
    static void SetCodeEditorSettings(wxCodeEditorSettings* settings) { sm_codeEditorSettings = settings; }

    // For tailoring the message above the code window
    static wxString GetCustomMessage() { return sm_customMessage; }
    static void SetCustomMessage(const wxString& msg) { sm_customMessage = msg; }

    static wxRect GetDialogRect() { return sm_dialogRect; }
    static void SetDialogRect(const wxRect& rect) { sm_dialogRect = rect; }

    virtual void EndModal(int retCode);

////@begin wxRichTextHTMLPropertiesDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTHTMLPROPERTIES_CONFIGURATIONS
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextHTMLPropertiesDialog event handler declarations

////@begin wxRichTextHTMLPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextHTMLPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextHTMLPropertiesDialog member variables
    wxBoxSizer* m_codeParentSizer;
    wxTextCtrl* m_configurationsCtrl;
    wxStaticText* m_msgCtrl;
    wxHTMLPropertiesEditorCodeEditorCtrl* m_codeCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTHTMLPROPERTIESDIALOG = 10004,
        ID_RICHTEXTHTMLPROPERTIES_CONFIGURATIONS = 10032,
        ID_RICHTEXTHTMLPROPERTIES_PARA_ALWAYS = 10030,
        ID_RICHTEXTHTMLPROPERTIES_CODE = 10047
    };
////@end wxRichTextHTMLPropertiesDialog member variables

    wxRichTextHTMLInfo m_info;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
    static wxRichTextSpecialObjectTemplates* sm_templates;
    static wxCodeEditorSettings* sm_codeEditorSettings;
    static wxString sm_customMessage;
    static wxRect sm_dialogRect;
    bool m_readOnly;
};

/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl class declaration
 */

class wxHTMLPropertiesEditorCodeEditorCtrl: public wxCodeEditorCtrl
{    
    DECLARE_DYNAMIC_CLASS( wxHTMLPropertiesEditorCodeEditorCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxHTMLPropertiesEditorCodeEditorCtrl();
    wxHTMLPropertiesEditorCodeEditorCtrl(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Destructor
    ~wxHTMLPropertiesEditorCodeEditorCtrl();

    /// Initialises member variables
    void Init();
    
    /// Editing notification
    virtual void OnModify();

    /// Override to provide storage for editor settings
    virtual wxCodeEditorSettings* GetEditorSettings();
};


#endif
    // _RICHTEXTHTMLPROPERTIESDIALOG_H_
