/////////////////////////////////////////////////////////////////////////////
// Name:        snippetsdialog.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     27/08/2009 13:38:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _SNIPPETSDIALOG_H_
#define _SNIPPETSDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/splitter.h"
#include "wx/srchctrl.h"
#include "wx/treectrl.h"
#include "wx/html/htmlwin.h"
////@end includes

#include "snippets.h"
#include "propertyeditor/propertyeditor.h"
#include "codeeditor.h"

/*!
 * Forward declarations
 */

class wbSnippetCodeCtrl;

////@begin forward declarations
class wxSearchCtrl;
class wxTreeCtrl;
class wxHtmlWindow;
class wbSnippetCodeCtrl;
class wxPropertyEditorCtrl;
////@end forward declarations

class wbSnippetsDialog;

/*!
    @class wbSnippetProperties
 */

class wbSnippetProperties: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wbSnippetProperties)

    wbSnippetProperties();
    ~wbSnippetProperties();

/// Overrideables

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    wbSnippetsDialog* GetDialog() const { return m_dialog; }
    void SetDialog(wbSnippetsDialog* dialog) { m_dialog = dialog; }

/// New operations

protected:

    wbSnippetsDialog*   m_dialog;
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SNIPPETSDIALOG 14400
#define ID_SNIPPETSDIALOG_SPLITTERWINDOW 14401
#define ID_SNIPPETSDIALOG_LEFTPANEL 14402
#define ID_SNIPPETSDIALOG_SEARCH 14403
#define ID_SNIPPETSDIALOG_TREECTRL 14404
#define ID_SNIPPETSDIALOG_SNIPPETFILES 14412
#define ID_SNIPPETSDIALOG_RIGHTPANEL 14405
#define ID_SNIPPETSDIALOG_NAMECTRL 14406
#define ID_SNIPPETSDIALOG_PREVIOUS 14407
#define ID_SNIPPETSDIALOG_NEXT 14408
#define ID_SNIPPETSDIALOG_DESCRIPTIONCTRL 14409
#define ID_SNIPPETSDIALOG_CODECTRL 14410
#define ID_SNIPPETSDIALOG_PARAMETERSCTRL 14411
#define ID_SNIPPETSDIALOG_INSERTINCLUDE 14416
#define ID_SNIPPETSDIALOG_INCLUDE_FILE 14415
#define ID_SNIPPETSDIALOG_COPY_CODE 14413
#define ID_SNIPPETSDIALOG_RESET_PARAMETERS 14414
#define SYMBOL_WBSNIPPETSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxMAXIMIZE_BOX|wxMINIMIZE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBSNIPPETSDIALOG_TITLE _("Insert Snippet")
#define SYMBOL_WBSNIPPETSDIALOG_IDNAME ID_SNIPPETSDIALOG
#define SYMBOL_WBSNIPPETSDIALOG_SIZE wxSize(750, 520)
#define SYMBOL_WBSNIPPETSDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbSnippetsDialog class declaration
 */

class wbSnippetsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbSnippetsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbSnippetsDialog();
    wbSnippetsDialog( wxWindow* parent, wxWindowID id = SYMBOL_WBSNIPPETSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBSNIPPETSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBSNIPPETSDIALOG_POSITION, const wxSize& size = SYMBOL_WBSNIPPETSDIALOG_SIZE, long style = SYMBOL_WBSNIPPETSDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBSNIPPETSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBSNIPPETSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBSNIPPETSDIALOG_POSITION, const wxSize& size = SYMBOL_WBSNIPPETSDIALOG_SIZE, long style = SYMBOL_WBSNIPPETSDIALOG_STYLE );

    /// Destructor
    ~wbSnippetsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Populates tree control
    void PopulateTree();

    /// Show the given snippet
    void ShowSnippet(wbSnippet* snippet);

    /// Apply parameters
    void ApplyParameters();

    /// Get current snippet
    wbSnippet* GetCurrentSnippet() const { return m_currentSnippet; }

    wxTreeItemId FindNextSibling(wxTreeItemId& id) const;
    wxTreeItemId FindFirstChild(wxTreeItemId& id) const;
    wxTreeItemId FindNextItem(wxTreeItemId& id) const;
    wxTreeItemId FindNextSnippet(wxTreeItemId& id) const;

    /// Gets the code text
    wxString GetCodeText() const;

    /// Gets the include file
    wxString GetIncludeFile() const;

    /// Returns true if we should insert the include file
    bool ShouldInsertIncludeFile() const;

////@begin wbSnippetsDialog event handler declarations

    /// wxEVT_IDLE event handler for ID_SNIPPETSDIALOG
    void OnIdle( wxIdleEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_SNIPPETSDIALOG_SEARCH
    void OnSnippetsdialogSearchTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_SNIPPETSDIALOG_SEARCH
    void OnSnippetsdialogSearchEnter( wxCommandEvent& event );

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_SNIPPETSDIALOG_TREECTRL
    void OnSnippetsdialogTreectrlSelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_SNIPPETSDIALOG_SNIPPETFILES
    void OnSnippetsdialogSnippetfilesSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NAMECTRL
    void OnSnippetsdialogNamectrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_PREVIOUS
    void OnSnippetsdialogPreviousClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PREVIOUS
    void OnSnippetsdialogPreviousUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_NEXT
    void OnSnippetsdialogNextClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NEXT
    void OnSnippetsdialogNextUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_DESCRIPTIONCTRL
    void OnSnippetsdialogDescriptionctrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_CODECTRL
    void OnSnippetsdialogCodectrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PARAMETERSCTRL
    void OnSnippetsdialogParametersctrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_INSERTINCLUDE
    void OnSnippetsdialogInsertincludeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_INCLUDE_FILE
    void OnSnippetsdialogIncludeFileUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_COPY_CODE
    void OnSnippetsdialogCopyCodeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_COPY_CODE
    void OnSnippetsdialogCopyCodeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_RESET_PARAMETERS
    void OnSnippetsdialogResetParametersClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_RESET_PARAMETERS
    void OnSnippetsdialogResetParametersUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbSnippetsDialog event handler declarations

////@begin wbSnippetsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbSnippetsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbSnippetsDialog member variables
    wxSearchCtrl* m_searchCtrl;
    wxTreeCtrl* m_treeCtrl;
    wxComboBox* m_snippetFilesCtrl;
    wxTextCtrl* m_nameCtrl;
    wxButton* m_previousCtrl;
    wxButton* m_nextCtrl;
    wxHtmlWindow* m_descriptionCtrl;
    wbSnippetCodeCtrl* m_codeCtrl;
    wxPropertyEditorCtrl* m_parametersCtrl;
    wxCheckBox* m_insertIncludeCtrl;
    wxTextCtrl* m_includeFileCtrl;
////@end wbSnippetsDialog member variables

    bool        m_ignoreUpdates;
    bool        m_searchModified;
    long        m_lastModifiedSearch;
    wbSnippet*  m_currentSnippet;
    wbSnippetProperties m_snippetProperties;
};

/*
 * This wraps up each pointer to the snippet
 */

class wbSnippetTreeData: public wxTreeItemData
{
public:
    wbSnippetTreeData(wbSnippet* snippet, const wxString& category);

    wbSnippet* GetSnippet() const { return m_snippet; }
    void SetSnippet(wbSnippet* snippet) { m_snippet = snippet; }

    const wxString& GetCategory() const { return m_category; }
    void SetCategory(const wxString& category) { m_category = category; }

protected:
    wbSnippet*  m_snippet;
    wxString    m_category;
};

/*
  @class wbSnippetCodeCtrl
 */

class wbSnippetCodeCtrl: public wbCodeEditorCtrl
{
public:
    wbSnippetCodeCtrl(
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

protected:

};

#endif
    // _SNIPPETSDIALOG_H_
