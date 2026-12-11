/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextbibliographytemplateeditor.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/12/2014 18:34:32
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_H_
#define _RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/valgen.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextbibref.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TITLE _("Bibliography Database Template")
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IDNAME ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextBibliographyTemplateEditor class declaration
 */

class wxRichTextBibliographyTemplateEditor: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBibliographyTemplateEditor )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBibliographyTemplateEditor();
    wxRichTextBibliographyTemplateEditor( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_STYLE );

    /// Destructor
    ~wxRichTextBibliographyTemplateEditor();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    wxRichTextBibDBTemplate& GetData() { return m_data; }
    const wxRichTextBibDBTemplate& GetData() const { return m_data; }
    void SetData(const wxRichTextBibDBTemplate& data) { m_data = data; }

    int GetCurrentField() const { return m_currentField; }
    void SetCurrentField(int field) { m_currentField = field; }

    int GetCurrentType() const { return m_currentType; }
    void SetCurrentType(int t) { m_currentType = t; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void FillFields();
    void ShowField(int item);
    
    void FillTypes();
    void ShowType(int item);

////@begin wxRichTextBibliographyTemplateEditor event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST
    void OnRichtextbibliographytemplateeditorFieldListSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST
    void OnRichtextbibliographytemplateeditorFieldListUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD
    void OnRichtextbibliographytemplateeditorAddFieldClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD
    void OnRichtextbibliographytemplateeditorAddFieldUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD
    void OnRichtextbibliographytemplateeditorDeleteFieldClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD
    void OnRichtextbibliographytemplateeditorDeleteFieldUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS
    void OnRichtextbibliographytemplateeditorClearAllFieldsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS
    void OnRichtextbibliographytemplateeditorClearAllFieldsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP
    void OnRichtextbibliographytemplateeditorMoveFieldUpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP
    void OnRichtextbibliographytemplateeditorMoveFieldUpUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN
    void OnRichtextbibliographytemplateeditorMoveFieldDownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN
    void OnRichtextbibliographytemplateeditorMoveFieldDownUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME
    void OnRichtextbibliographytemplateeditorFieldControlsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES_CTRL
    void OnRichtextbibliographytemplateeditorTypesCtrlSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE
    void OnRichtextbibliographytemplateeditorAddTypeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE
    void OnRichtextbibliographytemplateeditorAddTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE
    void OnRichtextbibliographytemplateeditorDeleteTypeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE
    void OnRichtextbibliographytemplateeditorDeleteTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES
    void OnRichtextbibliographytemplateeditorClearAllTypesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES
    void OnRichtextbibliographytemplateeditorClearAllTypesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_NAME
    void OnRichtextbibliographytemplateeditorTypeNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IMPORTANT_FIELDS
    void OnRichtextbibliographytemplateeditorImportantFieldsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_OTHER_FIELDS
    void OnRichtextbibliographytemplateeditorOtherFieldsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_DESCRIPTION
    void OnRichtextbibliographytemplateeditorTypeDescriptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET
    void OnRichtextbibliographytemplateeditorResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET
    void OnRichtextbibliographytemplateeditorResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextBibliographyTemplateEditor event handler declarations

////@begin wxRichTextBibliographyTemplateEditor member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBibliographyTemplateEditor member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBibliographyTemplateEditor member variables
    wxPanel* m_fieldsPanel;
    wxListBox* m_fieldsCtrl;
    wxTextCtrl* m_fieldNameCtrl;
    wxTextCtrl* m_defaultFieldValueCtrl;
    wxTextCtrl* m_possibleFieldValuesCtrl;
    wxCheckBox* m_personNameCtrl;
    wxTextCtrl* m_fieldDescriptionCtrl;
    wxPanel* m_typesPanel;
    wxListBox* m_typesCtrl;
    wxTextCtrl* m_typeNameCtrl;
    wxTextCtrl* m_importantFieldsCtrl;
    wxTextCtrl* m_otherFieldsCtrl;
    wxTextCtrl* m_typeDescriptionCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR = 10000,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_NOTEBOOK = 10001,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELDS = 10002,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST = 10004,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD = 10005,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD = 10006,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS = 10007,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP = 10012,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN = 10017,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME = 10008,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DEFAULT_VALUE = 10009,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_POSSIBLE_VALUES = 10011,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_PERSON_NAME = 10024,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DESCRIPTION = 10010,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES = 10003,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES_CTRL = 10002,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE = 10013,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE = 10014,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES = 10015,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_NAME = 10016,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IMPORTANT_FIELDS = 10018,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_OTHER_FIELDS = 10022,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_DESCRIPTION = 10019,
        ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET = 10023
    };
////@end wxRichTextBibliographyTemplateEditor member variables

    wxRichTextBibDBTemplate     m_data;
    bool                        m_readOnly;
    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    int                         m_currentField;
    int                         m_currentType;
    bool                        m_disableUpdates;
    
    wxString                    m_fieldName;
    //wxString                    m_wordName;
    //wxString                    m_odtName;
    wxString                    m_fieldValue;
    wxString                    m_fieldDescription;
    wxString                    m_fieldPossibleValues;
    bool                        m_isPerson;

    wxString                    m_typeName;
    //wxString                    m_typeODTName;
    wxString                    m_typeImportantFields;
    wxString                    m_typeOtherFields;
    wxString                    m_typeDescription;
};

#endif
    // _RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_H_
