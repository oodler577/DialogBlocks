/////////////////////////////////////////////////////////////////////////////
// Name:        eventeditor.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _EVENTEDITOR_H_
#define _EVENTEDITOR_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/html/htmlwin.h"
////@end includes

#include "symbols.h"
#include "wbutils.h"

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
#define wbEVENT_EDITOR_CLASS_COMBO_BOX 1
#endif

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbHtmlWindow;
class wbEventHandlerFunctionNameEditorCtrl;
////@end forward declarations

class wbDialogDocument;
class wbEventHandlerInfos;
class wxStaticBox;
class wxCheckListBox;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EVENT_HANDLER_DIALOG 21000
#define ID_EVENT_HANDLER_STATIC 21100
#define ID_EVENT_HANDLER_CHECKLISTBOX 21001
#define ID_EVENT_HANDLER_DESCRIPTION 21002
#define ID_STATICTEXT 21008
#define ID_EVENT_HANDLER_CLASS_NAME 21009
#define ID_EVENT_HANDLER_FUNCTION_NAME 21003
#define ID_EVENT_HANDLER_EDIT_FUNCTION_NAME 21004
#define ID_EVENT_HANDLER_GOTO 21010
#define ID_EVENT_HANDLER_ACTION 21005
#define ID_EVENT_HANDLER_ACTION_PARAMETER 21006
#define SYMBOL_WBEVENTHANDLEREDITOR_STYLE wxCAPTION|wxTAB_TRAVERSAL
#define SYMBOL_WBEVENTHANDLEREDITOR_TITLE _("Event Handler Editor")
#define SYMBOL_WBEVENTHANDLEREDITOR_IDNAME ID_EVENT_HANDLER_DIALOG
#define SYMBOL_WBEVENTHANDLEREDITOR_SIZE wxSize(400, 300)
#define SYMBOL_WBEVENTHANDLEREDITOR_POSITION wxDefaultPosition
#define SYMBOL_WBEVENTHANDLERFUNCTIONNAMEEDITORCTRL_STYLE wxTE_READONLY
#define SYMBOL_WBEVENTHANDLERFUNCTIONNAMEEDITORCTRL_IDNAME ID_EVENT_HANDLER_FUNCTION_NAME
#define SYMBOL_WBEVENTHANDLERFUNCTIONNAMEEDITORCTRL_SIZE wxDefaultSize
#define SYMBOL_WBEVENTHANDLERFUNCTIONNAMEEDITORCTRL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbEventHandlerEditor class declaration
 */

class wbEventHandlerEditor: public wxScrolledWindow
{    
    DECLARE_CLASS( wbEventHandlerEditor )
    DECLARE_EVENT_TABLE()

public:
    /// Constructor
    wbEventHandlerEditor( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    /// Make a suitable HTML page out of the string
    wxString MakeHtml(const wxString str);

    void SetDocument(wbDialogDocument* doc) { m_document = doc; }
    wbDialogDocument* GetDocument() const { return m_document ; }

    /// Shows the event handlers
    void UpdateView();

    /// Transfers data
    virtual bool TransferDataToWindow();

    /// Transfers data
    virtual bool TransferDataFromWindow();

    /// Does the proxy contain this event?
    virtual bool HasEvent(const wxString& eventName, wxString& functionName,
        wxString& actionName, wxString& actionParameter, wxString& className);

    /// Fix any pending code changes
    void AddNameChange(const wxString& className, const wxString& oldName, const wxString& newName);

    /// Fix any pending code changes for function deletion
    void AddFunctionDeletion(const wxString& className, const wxString& functionName);

    /// Remove any pending function deletion for this function
    void RemoveFunctionDeletion(const wxString& className, const wxString& functionName);

    /// The user has changed the Id name, so change the generated
    /// function names (and ultimately the code), if the user
    /// didn't edit the function name by hand.
    void ChangeIdName(const wxString& oldIdName, const wxString& newIdName);

    /// Get the class::functionname for the given function
    wxString GetQualifiedFunctionName(const wxString& className, const wxString& functionName);

    /// Update the parameter drop-down list according to the current value
    /// of the action drop-down
    void UpdateParameterDropDown();

    /// Notify project that something has changed
    void Modify();

    /// View current selection in editor
    void ViewInEditor();

    /// Update the window for the given selection
    void DoSetSelection(int sel);

    /// Edit the current function name
    bool EditFunctionName();

////@begin wbEventHandlerEditor event handler declarations

    /// wxEVT_IDLE event handler for ID_EVENT_HANDLER_DIALOG
    void OnIdle( wxIdleEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_STATIC
    void OnUpdateEventHandlerStatic( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_EVENT_HANDLER_CHECKLISTBOX
    void OnEventHandlerChecklistbox( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_CHECKLISTBOX
    void OnUpdateEventHandlerChecklistbox( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_DESCRIPTION
    void OnUpdateEventHandlerDescription( wxUpdateUIEvent& event );

#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_EVENT_HANDLER_CLASS_NAME
    void OnEventHandlerClassNameSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_CLASS_NAME
    void OnEventHandlerClassNameUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_EVENT_HANDLER_FUNCTION_NAME
    void OnEventHandlerFunctionName( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_FUNCTION_NAME
    void OnUpdateEventHandlerFunctionName( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EVENT_HANDLER_EDIT_FUNCTION_NAME
    void OnEventHandlerEditFunctionNameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_EDIT_FUNCTION_NAME
    void OnEventHandlerEditFunctionNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EVENT_HANDLER_GOTO
    void OnEventHandlerGotoClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_GOTO
    void OnEventHandlerGotoUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EVENT_HANDLER_ACTION
    void OnEventHandlerActionSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_ACTION
    void OnEventHandlerActionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
    void OnEventHandlerActionParameterSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
    void OnEventHandlerActionParameterUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
    void OnEventHandlerActionParameterUpdate( wxUpdateUIEvent& event );

////@end wbEventHandlerEditor event handler declarations

    void OnEventHandlerChecklistboxSelect(wxCommandEvent& event);
    void OnEventHandlerChecklistboxDoubleClick(wxCommandEvent& event);

////@begin wbEventHandlerEditor member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbEventHandlerEditor member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbEventHandlerEditor member variables
    wxStaticText* m_eventHandlersLabelCtrl;
    wxCheckListBox* m_eventHandlerListBox;
    wxStaticText* m_descriptionLabelCtrl;
    wbHtmlWindow* m_descriptionWindow;
#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
    wxComboBox* m_classNameComboCtrl;
#endif
    wbEventHandlerFunctionNameEditorCtrl* m_functionNameTextCtrl;
    wxChoice* m_actionNameTextCtrl;
    wxComboBox* m_actionParameterTextCtrl;
////@end wbEventHandlerEditor member variables

    wbDialogDocument*       m_document;
    int                     m_currentSelection;
    wbEventHandlerInfos*    m_eventHandlers;

    // Holds the function names, temporarily
    wxArrayString           m_functionNames;
    // Holds the action names, temporarily
    wxArrayString           m_actionNames;
    // Holds the action parameters, temporarily
    wxArrayString           m_actionParameters;

    // Holds the class names (1 per event handler), temporarily
    wxArrayString           m_classNames;
};

/*!
 * wbEventHandlerFunctionNameEditorCtrl class declaration
 */

class wbEventHandlerFunctionNameEditorCtrl: public wxTextCtrl
{    
    DECLARE_DYNAMIC_CLASS( wbEventHandlerFunctionNameEditorCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbEventHandlerFunctionNameEditorCtrl();
    wbEventHandlerFunctionNameEditorCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator);

    /// Destructor
    ~wbEventHandlerFunctionNameEditorCtrl();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbEventHandlerFunctionNameEditorCtrl event handler declarations

    /// wxEVT_LEFT_DCLICK event handler for ID_EVENT_HANDLER_FUNCTION_NAME
    void OnLeftDClick( wxMouseEvent& event );

////@end wbEventHandlerFunctionNameEditorCtrl event handler declarations

////@begin wbEventHandlerFunctionNameEditorCtrl member function declarations

////@end wbEventHandlerFunctionNameEditorCtrl member function declarations

////@begin wbEventHandlerFunctionNameEditorCtrl member variables
////@end wbEventHandlerFunctionNameEditorCtrl member variables
};

/// Does the proxy contain this event?
bool wbDocumentHasEvent(wbDialogDocument* document, const wxString& eventName, wxString& functionName,
                        wxString& actionName, wxString& actionParameter, wxString& className);

#endif
    // _EVENTEDITOR_H_
