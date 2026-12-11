/////////////////////////////////////////////////////////////////////////////
// Name:        elementeditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     03/02/2009 15:33:47
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ELEMENTEDITORDIALOG_H_
#define _ELEMENTEDITORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"
#include "uiutils/uicustomization.h"
#include "epubutils/epub_utils.h"
#include "propertyeditor/propertyeditor.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxPropertyEditorCtrl;
////@end forward declarations

class ebElementEditorDialog;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ELEMENTEDITORDIALOG 22600
#define ID_ELEMENT_EDITOR_ELEMENTS 22601
#define ID_ELEMENT_EDITOR_ADD_ELEMENT 22602
#define ID_ELEMENT_EDITOR_DELETE_ELEMENT 22603
#define ID_ELEMENT_EDITOR_ATTRIBUTES 22604
#define ID_ELEMENT_EDITOR_ADD_ATTRIBUTE 22605
#define ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE 22606
#define ID_ELEMENT_EDITOR_PREVIEW 22607
#define SYMBOL_EBELEMENTEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_EBELEMENTEDITORDIALOG_TITLE _("Element")
#define SYMBOL_EBELEMENTEDITORDIALOG_IDNAME ID_ELEMENTEDITORDIALOG
#define SYMBOL_EBELEMENTEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_EBELEMENTEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * The data for the element style
 */

class ebAttributeData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(ebAttributeData)

    ebAttributeData();
    ~ebAttributeData();

    void SetDialog(ebElementEditorDialog* dialog) { m_dialog = dialog; }

/// Overrideables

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

protected:

    ebElementEditorDialog* m_dialog;
};

/*!
 * ebElementEditorDialog class declaration
 */

class ebElementEditorDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( ebElementEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    ebElementEditorDialog();
    ebElementEditorDialog( ebBasicInfo* info, const ebElement& element, wxWindow* parent, wxWindowID id = SYMBOL_EBELEMENTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_EBELEMENTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_EBELEMENTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_EBELEMENTEDITORDIALOG_SIZE, long style = SYMBOL_EBELEMENTEDITORDIALOG_STYLE );

    /// Creation
    bool Create( ebBasicInfo* info, const ebElement& element, wxWindow* parent, wxWindowID id = SYMBOL_EBELEMENTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_EBELEMENTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_EBELEMENTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_EBELEMENTEDITORDIALOG_SIZE, long style = SYMBOL_EBELEMENTEDITORDIALOG_STYLE );

    /// Destructor
    ~ebElementEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Populate element list
    void PopulateElementList();
    
    /// Show element
    void ShowElement(int element);

    /// Transfers data to window
    virtual bool TransferDataToWindow();

    /// Transfers data from window
    virtual bool TransferDataFromWindow();
    
    /// Transfers attributes to grid
    bool TransferAttributesToGrid();

    /// Transfers attributes from grid
    bool TransferAttributesFromGrid();

    /// Returns the edited element
    ebElement& GetElement() { return m_element; }
    const ebElement& GetElement() const { return m_element; }
    
    /// Creates a string for the preview
    wxString GetPreview();

    /// Show preview
    void ShowPreview();

    static ebElementTemplates* GetElementTemplates() { return sm_elementTemplates; }
    static void SetElementTemplates(ebElementTemplates* templates) { sm_elementTemplates = templates; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void SetReadOnly(bool b) { m_isReadOnly = b; }
    bool IsReadOnly() const { return m_isReadOnly; }
    
    void OnAddElementCopy(wxCommandEvent& event);
    void OnAddElementInstanceCommand(wxCommandEvent& event);

////@begin ebElementEditorDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_ELEMENT_EDITOR_ELEMENTS
    void OnElementEditorElementsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_ADD_ELEMENT
    void OnElementEditorAddElementClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ADD_ELEMENT
    void OnElementEditorAddElementUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_DELETE_ELEMENT
    void OnElementEditorDeleteElementClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_DELETE_ELEMENT
    void OnElementEditorDeleteElementUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ATTRIBUTES
    void OnElementEditorAttributesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_ADD_ATTRIBUTE
    void OnElementEditorAddAttributeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ADD_ATTRIBUTE
    void OnElementEditorAddAttributeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE
    void OnElementEditorDeleteAttributeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE
    void OnElementEditorDeleteAttributeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end ebElementEditorDialog event handler declarations

////@begin ebElementEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end ebElementEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin ebElementEditorDialog member variables
    wxListBox* m_elementListBox;
    wxPropertyEditorCtrl* m_propertyGrid;
    wxTextCtrl* m_previewCtrl;
////@end ebElementEditorDialog member variables

    ebElement       m_element;
    ebBasicInfo*    m_info;
    ebAttributeData m_attributeData;
    int             m_currentElement;
    bool            m_disableUpdates;
    bool            m_isReadOnly;
    static ebElementTemplates* sm_elementTemplates;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

// For the Add  (instance) menu
#define ID_ELEMENT_EDITOR_COPY_INSTANCE            22700
#define ID_ELEMENT_EDITOR_FIRST_TEMPLATE_MENU_ITEM 22701
#define ID_ELEMENT_EDITOR_LAST_TEMPLATE_MENU_ITEM  22760

#endif
    // _ELEMENTEDITORDIALOG_H_
