/////////////////////////////////////////////////////////////////////////////
// Name:        variableeditor.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _VARIABLEEDITOR_H_
#define _VARIABLEEDITOR_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

class wbDialogDocument;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_VARIABLE_EDITOR 20000
#define ID_VARIABLE_EDITOR_STATIC 20001
#define ID_VARIABLE_EDITOR_VARIABLES 20002
#define ID_VARIABLE_EDITOR_ADD 20003
#define ID_VARIABLE_EDITOR_RENAME 20004
#define ID_VARIABLE_EDITOR_DELETE 20005
#define ID_VARIABLE_EDITOR_NAME 20006
#define ID_VARIABLE_EDITOR_ROOT_NAME 20010
#define ID_VARIABLE_EDITOR_TYPE 20008
#define ID_VARIABLE_EDITOR_ACCESS 20011
#define ID_VARIABLE_EDITOR_DEFAULT_VALUE 20007
#define ID_VARIABLE_EDITOR_COMMENT 20012
#define ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS 20009
#define SYMBOL_WBVARIABLEEDITORPANEL_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WBVARIABLEEDITORPANEL_TITLE _("Variable Editor")
#define SYMBOL_WBVARIABLEEDITORPANEL_IDNAME ID_VARIABLE_EDITOR
#define SYMBOL_WBVARIABLEEDITORPANEL_SIZE wxSize(400, 500)
#define SYMBOL_WBVARIABLEEDITORPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbVariableEditorPanel class declaration
 */

class wbProxy;
class wbVariableEditorPanel: public wxScrolledWindow
{    
    DECLARE_CLASS( wbVariableEditorPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructor
    wbVariableEditorPanel( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    void SetDocument(wbDialogDocument* doc) { m_document = doc; }
    wbDialogDocument* GetDocument() const { return m_document ; }

    /// Finds a variable by name in the current document
    wxString FindVariable(const wxString& name, int* index = NULL);

    /// Shows the variables
    void UpdateView() ;

    /// Transfers data
    virtual bool TransferDataToWindow();

    /// Transfers data
    virtual bool TransferDataFromWindow();

    /// Rename variables in proxies as required
    void ReplaceDataVariableName(wbProxy* proxy, const wxString& oldVariableName, const wxString& newVariableName);

    /// Set the relevant document(s) to be modified
    void SetModified();

////@begin wbVariableEditorPanel event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_STATIC
    void OnUpdateVariableEditorStatic( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_VARIABLE_EDITOR_VARIABLES
    void OnVariableEditorVariables( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_VARIABLES
    void OnUpdateVariableEditorVariables( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_VARIABLE_EDITOR_ADD
    void OnVariableEditorAdd( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ADD
    void OnUpdateVariableEditorAdd( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_VARIABLE_EDITOR_RENAME
    void OnVariableEditorRename( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_RENAME
    void OnUpdateVariableEditorRename( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_VARIABLE_EDITOR_DELETE
    void OnVariableEditorDelete( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_DELETE
    void OnUpdateVariableEditorDelete( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_PASTE
    void OnPasteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_PASTE
    void OnPasteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_NAME
    void OnUpdateVariableEditorName( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_ROOT_NAME
    void OnVariableEditorRootNameTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ROOT_NAME
    void OnUpdateVariableEditorRootName( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_VARIABLE_EDITOR_TYPE
    void OnVariableEditorTypeSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_TYPE
    void OnVariableEditorTypeUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_TYPE
    void OnUpdateVariableEditorType( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_VARIABLE_EDITOR_ACCESS
    void OnVariableEditorAccessSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_ACCESS
    void OnVariableEditorAccessUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ACCESS
    void OnVariableEditorAccessUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_DEFAULT_VALUE
    void OnVariableEditorDefaultValueUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_DEFAULT_VALUE
    void OnUpdateVariableEditorDefaultValue( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_COMMENT
    void OnVariableEditorCommentUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_COMMENT
    void OnVariableEditorCommentUpdate( wxUpdateUIEvent& event );

#if defined(wbDATA_EXCHANGE)
    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS
    void OnVariableEditorAddToDataClassClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS
    void OnVariableEditorAddToDataClassUpdate( wxUpdateUIEvent& event );

#endif
////@end wbVariableEditorPanel event handler declarations

////@begin wbVariableEditorPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbVariableEditorPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbVariableEditorPanel member variables
    wxBoxSizer* m_variablesParentSizer;
    wxStaticText* m_variablesLabelCtrl;
#if defined(wbDATA_EXCHANGE)
    wxCheckBox* m_useDataClass;
#endif
////@end wbVariableEditorPanel member variables

    wbDialogDocument* m_document;
    int m_currentSelection;

    // Supppress update processing temporarily
    bool m_dontUpdate;
};

#endif
    // _VARIABLEEDITOR_H_
