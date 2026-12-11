/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographyeditor.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/12/2014 16:27:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBIBLIOGRAPHYEDITOR_H_
#define _RICHTEXTBIBLIOGRAPHYEDITOR_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/listctrl.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextbibref.h"
#include "propertyeditor/propertyeditor.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextBibliographyEditorCtrl;
class wxPropertyEditorCtrl;
////@end forward declarations

class wxRichTextBibliographyEditor;

/*
    @class wxRichTextMultiPurposeFieldData
    The property data class for editing using wxPropertyEditorCtrl.
 */

class wxRichTextBibliographyEditorData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wxRichTextBibliographyEditorData)

    wxRichTextBibliographyEditorData(wxRichTextBibliographyEditor* dialog = NULL);
    wxRichTextBibliographyEditorData(const wxRichTextBibliographyEditorData& data) { Copy(data); }
    ~wxRichTextBibliographyEditorData();

/// Overrideables

    void operator= (const wxRichTextBibliographyEditorData& data) { Copy(data); }

    void Copy(const wxRichTextBibliographyEditorData& data);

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

    void SetDialog(wxRichTextBibliographyEditor* dialog) { m_dialog = dialog; }

protected:
    wxRichTextBibliographyEditor* m_dialog;
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_TITLE _("Bibliography")
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_IDNAME ID_RICHTEXTBIBLIOGRAPHYEDITOR
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextBibliographyEditor class declaration
 */

class wxRichTextBibliographyEditor: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBibliographyEditor )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBibliographyEditor();
    wxRichTextBibliographyEditor( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYEDITOR_STYLE );

    /// Destructor
    ~wxRichTextBibliographyEditor();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    wxRichTextBibliographyEditorData& GetData() { return m_data; }
    const wxRichTextBibliographyEditorData& GetData() const { return m_data; }
    void SetData(const wxRichTextBibliographyEditorData& data) { m_data = data; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    const wxRichTextBibRefDB& GetDB() const { return m_db; }
    wxRichTextBibRefDB& GetDB() { return m_db; }
    void SetDB(const wxRichTextBibRefDB& db) { m_db = db; }

    int GetCurrentItem() const { return m_currentItem; }
    void SetCurrentItem(int item) { m_currentItem = item; }

    bool GetEdited() const { return m_edited; }
    void SetEdited(bool b) { m_edited = b; }

    void FillHeader();

    void RefreshData();

    /// Shows the data in the property editor for this item (position in the database)
    void ShowItem(int item);

////@begin wxRichTextBibliographyEditor event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_NAME
    void OnRichtextbibliographyeditorNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LIST_ITEM_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL
    void OnRichtextbibliographyeditorListctrlSelected( wxListEvent& event );

    /// wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL
    void OnRichtextbibliographyeditorListctrlColLeftClick( wxListEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD
    void OnRichtextbibliographyeditorAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD
    void OnRichtextbibliographyeditorAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE
    void OnRichtextbibliographyeditorDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE
    void OnRichtextbibliographyeditorDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL
    void OnRichtextbibliographyeditorClearAllClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL
    void OnRichtextbibliographyeditorClearAllUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE
    void OnRichtextbibliographyeditorTemplateClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE
    void OnRichtextbibliographyeditorTemplateUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES
    void OnRichtextbibliographyeditorShowAllPropertiesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES
    void OnRichtextbibliographyeditorShowAllPropertiesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextBibliographyEditor event handler declarations

////@begin wxRichTextBibliographyEditor member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBibliographyEditor member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBibliographyEditor member variables
    wxTextCtrl* m_nameCtrl;
    wxRichTextBibliographyEditorCtrl* m_listCtrl;
    wxPropertyEditorCtrl* m_propertyGrid;
    wxCheckBox* m_showAllPropertiesCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTBIBLIOGRAPHYEDITOR = 10000,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_NAME = 10007,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL = 10001,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD = 10002,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE = 10003,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL = 10006,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE = 10004,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_PROPGRID = 10005,
        ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES = 10006
    };
////@end wxRichTextBibliographyEditor member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;

    bool                        m_readOnly;
    bool                        m_edited;
    wxRichTextBibRefDB          m_db;
    wxRichTextBibliographyEditorData m_data;
    int                         m_currentItem;
    wxString                    m_oldName;
};

class wxRichTextBibliographyEditorCtrl: public wxListCtrl
{
public:
    wxRichTextBibliographyEditorCtrl(wxWindow* parent, const wxWindowID& id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_REPORT|wxLC_VIRTUAL, const wxValidator& validator = wxDefaultValidator, const wxString& name = wxListCtrlNameStr):
        wxListCtrl(parent, id, pos, size, style, validator, name)
    {
        m_db = NULL;
    }

    virtual wxString OnGetItemText(long item, long column) const;

    // TODO: needs to change what OnGetItemText returns
    void Sort(int column);
    
    void SetDB(wxRichTextBibRefDB* db) { m_db = db; }
    wxRichTextBibRefDB* GetDB() const { return m_db; }
    
    wxRichTextBibRefDB* m_db;
};
    
#endif
    // _RICHTEXTBIBLIOGRAPHYEDITOR_H_
