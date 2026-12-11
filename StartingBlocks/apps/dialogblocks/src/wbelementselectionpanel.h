/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselectionpanel.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 14:24:47
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTSELECTIONPANEL_H_
#define _WBELEMENTSELECTIONPANEL_H_

/*!
 * Includes
 */

#include "wbelementctrl.h"
#include "propertyeditor/propertyeditor.h"
#include "wbutils.h"

/*!
 * The data for the paths property editor.
 */

class wbDefaultPropertiesData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wbDefaultPropertiesData)

    wbDefaultPropertiesData();
    ~wbDefaultPropertiesData();

/// Overrideables

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    /// Get the background colour for the named property.
    virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    // Set the properties
    void SetProperties(wbElementDescription* def);

#if 0
    /// Transfer properties from document to this data
    void TransferFromPaths(wbPaths& paths);

    /// Transfer properties from data to this document
    void TransferToPaths(wbPaths& paths);
#endif

protected:

    wbElementDescription* m_def;
};


////@begin includes
#include "wx/treectrl.h"
#include "wx/notebook.h"
#include "wx/html/htmlwin.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbElementCtrl;
class wbHtmlWindow;
class wxPropertyEditorCtrl;
////@end forward declarations

#define wbELEMENT_CREATE_AS_CHILD   1
#define wbELEMENT_CREATE_BEFORE     2
#define wbELEMENT_CREATE_AFTER      3

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ELEMENTSELECTIONPANEL 13600
#define ID_ELEMENT_PANEL_SELECTOR 13601
#define ID_ELEMENT_PANEL_NOTEBOOK 13609
#define ID_ELEMENT_SELECTOR_PANEL_PAGE1 13610
#define ID_ELEMENT_SELECTOR_PANEL_DESCRIPTION 13611
#define ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER 13612
#define ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE 13613
#define ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD 13614
#define ID_ELEMENT_SELECTOR_PANEL_PAGE2 13615
#define ID_ELEMENT_SELECTOR_PANEL_USE_DEFAULTS 13616
#define ID_ELEMENT_SELECTOR_PROPERTIES 13617
#define SYMBOL_WBELEMENTSELECTIONPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WBELEMENTSELECTIONPANEL_TITLE _("Element Selection Panel")
#define SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME ID_ELEMENTSELECTIONPANEL
#define SYMBOL_WBELEMENTSELECTIONPANEL_SIZE wxSize(300, 500)
#define SYMBOL_WBELEMENTSELECTIONPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wbElementSelectionPanel class declaration
 */

class wbElementSelectionPanel: public wxScrolledWindow
{    
    DECLARE_DYNAMIC_CLASS( wbElementSelectionPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementSelectionPanel();
    wbElementSelectionPanel( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBELEMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTIONPANEL_SIZE, long style = SYMBOL_WBELEMENTSELECTIONPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBELEMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTIONPANEL_SIZE, long style = SYMBOL_WBELEMENTSELECTIONPANEL_STYLE );

    /// Destructor
    ~wbElementSelectionPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Add element
    bool AddSelectedElement(int where);

    /// Refresh panel
    bool RefreshPanel(const wxString& forToolkitModule = wxEmptyString, bool force = true);

    /// Do what needs to be done when the selection changes
    void DoSelection(const wxString& name);

    /// Handle click on link
    void OnClickHtmlLink(wxHtmlCellEvent& event);

////@begin wbElementSelectionPanel event handler declarations

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENT_PANEL_SELECTOR
    void OnElementPanelSelectorSelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_ELEMENT_PANEL_SELECTOR
    void OnElementPanelSelectorItemActivated( wxTreeEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER
    void OnElementSelectorPanelInsertAfterClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER
    void OnElementSelectorPanelInsertAfterUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE
    void OnElementSelectorPanelInsertBeforeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE
    void OnElementSelectorPanelInsertBeforeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD
    void OnElementSelectorPanelInsertAsChildClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD
    void OnElementSelectorPanelInsertAsChildUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_USE_DEFAULTS
    void OnElementSelectorPanelUseDefaultsClick( wxCommandEvent& event );

////@end wbElementSelectionPanel event handler declarations

////@begin wbElementSelectionPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbElementSelectionPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbElementSelectionPanel member variables
    wbElementCtrl* m_elementCtrl;
    wbHtmlWindow* m_descriptionCtrl;
    wxCheckBox* m_useDefaultsCtrl;
    wxPropertyEditorCtrl* m_propertyEditorCtrl;
////@end wbElementSelectionPanel member variables

    wbDefaultPropertiesData m_defaultPropertiesData;
};

#endif
    // _WBELEMENTSELECTIONPANEL_H_
