/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmultipurposefielddialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     29/04/2014 10:32:51
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTMULTIPURPOSEFIELDDIALOG_H_
#define _RICHTEXTMULTIPURPOSEFIELDDIALOG_H_

#include "uiutils/uicustomization.h"
#include "propertyeditor/propertyeditor.h"

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxPropertyEditorCtrl;
////@end forward declarations

class wxRichTextMultiPurposeFieldTemplate;
class wxRichTextMultiPurposeFieldDialog;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_TITLE _("Field Properties")
#define SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_IDNAME ID_RICHTEXTMULTIPURPOSEFIELDDIALOG
#define SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*
    @class wxRichTextMultiPurposeFieldData
    The property data class for editing using wxPropertyEditorCtrl.
 */

class wxRichTextMultiPurposeFieldData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wxRichTextMultiPurposeFieldData)

    wxRichTextMultiPurposeFieldData(wxRichTextMultiPurposeFieldDialog* dialog = NULL);
    wxRichTextMultiPurposeFieldData(const wxRichTextMultiPurposeFieldData& data) { Copy(data); }
    ~wxRichTextMultiPurposeFieldData();

/// Overrideables

    void operator= (const wxRichTextMultiPurposeFieldData& data) { Copy(data); }

    void Copy(const wxRichTextMultiPurposeFieldData& data);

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

    void SetDialog(wxRichTextMultiPurposeFieldDialog* dialog) { m_dialog = dialog; }

protected:
    wxRichTextMultiPurposeFieldDialog* m_dialog;
};

/*!
 * wxRichTextMultiPurposeFieldDialog class declaration
 */

class wxRichTextMultiPurposeFieldDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextMultiPurposeFieldDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextMultiPurposeFieldDialog();
    wxRichTextMultiPurposeFieldDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTMULTIPURPOSEFIELDDIALOG_STYLE );

    /// Destructor
    ~wxRichTextMultiPurposeFieldDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    wxArrayString& GetFieldTypes() { return m_fieldTypes; }
    const wxArrayString& GetFieldTypes() const { return m_fieldTypes; }
    void SetFieldTypes(const wxArrayString& types) { m_fieldTypes = types; }

    wxRichTextMultiPurposeFieldTemplate* GetTemplate() const { return m_template; }
    void SetTemplate(wxRichTextMultiPurposeFieldTemplate* templ) { m_template = templ; }

    wxRichTextMultiPurposeFieldData& GetData() { return m_data; }
    const wxRichTextMultiPurposeFieldData& GetData() const { return m_data; }
    void SetData(const wxRichTextMultiPurposeFieldData& data) { m_data = data; }

    const wxString& GetSelectedFieldType() const { return m_selectedFieldType; }
    void SetSelectedFieldType(const wxString& fieldType) { m_selectedFieldType = fieldType; }

    /// Set the mode for editing a single field type versus selecting between all available ones.
    bool GetShowSelectedFieldTypeOnly() const { return m_showSelectedFieldTypeOnly; }
    void SetShowSelectedFieldTypeOnly(bool b) { m_showSelectedFieldTypeOnly = b; }

    /// Show or hide the "Show all properties" control
    bool GetShowShowAllProperties() const { return m_showShowAllPropertiesControl; }
    void SetShowShowAllProperties(bool b) { m_showShowAllPropertiesControl = b; }
    
    /// Whether we're showing all properties
    bool GetShowAllProperties() const { return m_showAllProperties; }
    void SetShowAllProperties(bool b) { m_showAllProperties = b; }
    
    /// Shows the properties for this type
    void ShowFieldType(const wxString& fieldType);

    /// The current object properties, if any
    const wxRichTextProperties& GetObjectProperties() const { return m_objectProperties; }
    wxRichTextProperties& GetObjectProperties() { return m_objectProperties; }
    void SetObjectProperties(const wxRichTextProperties& prop) { m_objectProperties = prop; }
    
    /// Transfer data
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    void OnSelectProperty(wxPropertyGridEvent& event);

    void OnIdle(wxIdleEvent& event);

////@begin wxRichTextMultiPurposeFieldDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_FIELD_TYPES
    void OnRichtextmultipurposefielddialogFieldTypesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES
    void OnRichtextmultipurposefielddialogShowAllPropertiesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES
    void OnRichtextmultipurposefielddialogShowAllPropertiesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_UPDATE
    void OnRichtextmultipurposefielddialogUpdateClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextMultiPurposeFieldDialog event handler declarations

////@begin wxRichTextMultiPurposeFieldDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextMultiPurposeFieldDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextMultiPurposeFieldDialog member variables
    wxBoxSizer* m_innerSizer;
    wxBoxSizer* m_typesSizer;
    wxListBox* m_fieldTypesCtrl;
    wxTextCtrl* m_typeDescriptionCtrl;
    wxStaticText* m_valuesLabelCtrl;
    wxPropertyEditorCtrl* m_propertyEditorCtrl;
    wxTextCtrl* m_descriptionCtrl;
    wxBoxSizer* m_extraControlSizer;
    wxCheckBox* m_showAllPropertiesCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG = 10000,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_FIELD_TYPES = 10001,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_TYPE_DESCR = 10004,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_VALUES = 10002,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_DESCRIPTION = 10003,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES = 10006,
        ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_UPDATE = 10005
    };
////@end wxRichTextMultiPurposeFieldDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    
    wxArrayString               m_fieldTypes;
    wxRichTextMultiPurposeFieldTemplate* m_template;
    
    wxRichTextMultiPurposeFieldData m_data;
    wxString                    m_selectedFieldType;
    bool                        m_showSelectedFieldTypeOnly;
    bool                        m_showShowAllPropertiesControl;
    bool                        m_showAllProperties;
    bool                        m_disableUpdates;
    wxRichTextProperties        m_objectProperties;

    bool                        m_requestRefresh;
};

#endif
    // _RICHTEXTMULTIPURPOSEFIELDDIALOG_H_
