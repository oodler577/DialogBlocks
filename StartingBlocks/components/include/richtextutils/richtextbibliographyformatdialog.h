/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographyformatdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     08/01/2015 22:09:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBIBLIOGRAPHYFORMATDIALOG_H_
#define _RICHTEXTBIBLIOGRAPHYFORMATDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/valgen.h"
#include "wx/richtext/richtextctrl.h"
////@end includes

#include "richtextutils/richtextbibref.h"
#include "uiutils/uicustomization.h"
#include "codeeditor/codeeditor.h"
#include "propertyeditor/propertyeditor.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxNotebook;
class wxRichTextBibCodeEditorCtrl;
class wxPropertyEditorCtrl;
class wxRichTextCtrl;
////@end forward declarations

class wxRichTextBibliographyFormattingTemplateDialog;

/*
    @class wxRichTextMultiPurposeFieldData
    The property data class for editing using wxPropertyEditorCtrl.
 */

class wxRichTextBibliographyTestData: public wxPropertyEditorData
{
public:
    wxRichTextBibliographyTestData(wxRichTextBibliographyFormattingTemplateDialog* dialog = NULL);
    wxRichTextBibliographyTestData(const wxRichTextBibliographyTestData& data) { Copy(data); }
    ~wxRichTextBibliographyTestData();

/// Overrideables

    void operator= (const wxRichTextBibliographyTestData& data) { Copy(data); }

    void Copy(const wxRichTextBibliographyTestData& data);

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// Can we edit this property with a detailed editor?
    virtual bool CanEditPropertyDetails(wbProperty* prop);

    /// Edit property details
    virtual bool EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue);

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    /// Get the background colour for the named property.
    // virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    void SetDialog(wxRichTextBibliographyFormattingTemplateDialog* dialog) { m_dialog = dialog; }

protected:
    wxRichTextBibliographyFormattingTemplateDialog* m_dialog;
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TITLE _("Formatting Template")
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_IDNAME ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextBibliographyFormattingTemplateDialog class declaration
 */

class wxRichTextBibliographyFormattingTemplateDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBibliographyFormattingTemplateDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBibliographyFormattingTemplateDialog();
    wxRichTextBibliographyFormattingTemplateDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextBibliographyFormattingTemplateDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    /// Show the test item
    void ShowItem();

    /// Runs the test
    void Test();
    
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    wxCodeEditorSettings* GetEditorSettings() const { return m_editorSettings; }
    void SetEditorSettings(wxCodeEditorSettings* settings) { m_editorSettings = settings; }
    
    const wxRichTextBibFormattingTemplate& GetTemplate() const { return m_template; }
    wxRichTextBibFormattingTemplate& GetTemplate() { return m_template; }
    void SetTemplate(const wxRichTextBibFormattingTemplate& templ) { m_template = templ; }
    
    void SetReadOnly(bool b) { m_readOnly = b; }
    bool IsReadOnly() const { return m_readOnly; }

    wxRichTextBibRef& GetTestItem() { return m_testItem; }
    const wxRichTextBibRef& GetTestItem() const { return m_testItem; }
    void SetTestItem(const wxRichTextBibRef& item) { m_testItem = item; }

    const wxRichTextBibDBTemplate& GetBibliographyTemplate() const { return m_bibliographyTemplate; }
    wxRichTextBibDBTemplate& GetBibliographyTemplate() { return m_bibliographyTemplate; }
    void SetBibliographyTemplate(const wxRichTextBibDBTemplate& templ) { m_bibliographyTemplate = templ; }

    const wxRichTextBibliographyFormatInterpreter& GetInterpreter() const { return m_interpreter; }
    wxRichTextBibliographyFormatInterpreter& GetInterpreter() { return m_interpreter; }

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    wxRichTextBibInfo* GetInfo() const { return m_info; }
    void SetInfo(wxRichTextBibInfo* info) { m_info = info; }
    
////@begin wxRichTextBibliographyFormattingTemplateDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NAMECTRL
    void OnRichtextbibliographyformattingtemplatedialogNamectrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_TEST
    void OnRichtextbibliographyformattingtemplatedialogEditorTestClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET
    void OnRichtextbibliographyformattingtemplatedialogEditorResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET
    void OnRichtextbibliographyformattingtemplatedialogEditorResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_GOTO_LINE
    void OnRichtextbibliographyformattingtemplatedialogGotoLineClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES
    void OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES
    void OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_BUTTON
    void OnRichtextbibliographyformattingtemplatedialogTestButtonClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextBibliographyFormattingTemplateDialog event handler declarations

////@begin wxRichTextBibliographyFormattingTemplateDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBibliographyFormattingTemplateDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBibliographyFormattingTemplateDialog member variables
    wxNotebook* m_notebookCtrl;
    wxPanel* m_editorPage;
    wxTextCtrl* m_nameCtrl;
    wxRichTextBibCodeEditorCtrl* m_xmlCtrl;
    wxPanel* m_testPage;
    wxPropertyEditorCtrl* m_propertyGrid;
    wxCheckBox* m_showAllPropertiesCtrl;
    wxButton* m_testButton;
    wxRichTextCtrl* m_textCtrl;
    wxTextCtrl* m_errorsCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG = 10000,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NOTEBOOK = 10001,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_PANEL = 10002,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NAMECTRL = 10003,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITORCTRL = 10004,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_TEST = 10005,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET = 10013,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_GOTO_LINE = 10006,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_PANEL = 10007,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_DATA = 10008,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES = 10009,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_BUTTON = 10010,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEXTCTRL = 10011,
        ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_ERRORSCTRL = 10012
    };
////@end wxRichTextBibliographyFormattingTemplateDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    bool                        m_disableUpdates;
    bool                        m_readOnly;
    wxCodeEditorSettings*       m_editorSettings;
    wxRichTextBibRef            m_testItem;
    
    wxRichTextBibFormattingTemplate m_template;
    wxRichTextBibDBTemplate         m_bibliographyTemplate;
    wxRichTextBibliographyTestData  m_data;
    wxRichTextBibInfo*              m_info;
    wxRichTextBibliographyFormatInterpreter m_interpreter;
    wxRichTextStyleSheet*           m_styleSheet;
};

class wxRichTextBibCodeEditorCtrl: public wxCodeEditorCtrl
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBibCodeEditorCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBibCodeEditorCtrl();
    wxRichTextBibCodeEditorCtrl(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    /// Destructor
    ~wxRichTextBibCodeEditorCtrl();

    /// Initialises member variables
    void Init();
    
    /// Editing notification
    virtual void OnModify();

    /// Override to provide storage for editor settings
    virtual wxCodeEditorSettings* GetEditorSettings();

    void SetEditorSettings(wxCodeEditorSettings* settings) { m_editorSettings = settings; }
    wxCodeEditorSettings*       m_editorSettings;
};

#endif
    // _RICHTEXTBIBLIOGRAPHYFORMATDIALOG_H_
