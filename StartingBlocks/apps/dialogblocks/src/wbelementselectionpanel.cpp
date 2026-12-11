/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselectionpanel.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 14:24:47
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "symbols.h"

#if wbUSE_ELEMENT_CHOOSER_PANEL

#include "wbelementselectionpanel.h"

#include "dialogblocks.h"
#include "wbproxy.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "wbdocview.h"

#if wbUSE_BUILT_IN_HELP
//#include "helpctrlex.h"
#endif

////@begin XPM images
////@end XPM images

/*!
 * wbElementSelectionPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementSelectionPanel, wxScrolledWindow )

/*!
 * wbElementSelectionPanel event table definition
 */

BEGIN_EVENT_TABLE( wbElementSelectionPanel, wxScrolledWindow )

    EVT_HTML_CELL_CLICKED(wxID_ANY, wbElementSelectionPanel::OnClickHtmlLink)

////@begin wbElementSelectionPanel event table entries
    EVT_TREE_SEL_CHANGED( ID_ELEMENT_PANEL_SELECTOR, wbElementSelectionPanel::OnElementPanelSelectorSelChanged )
    EVT_TREE_ITEM_ACTIVATED( ID_ELEMENT_PANEL_SELECTOR, wbElementSelectionPanel::OnElementPanelSelectorItemActivated )

    EVT_BUTTON( ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER, wbElementSelectionPanel::OnElementSelectorPanelInsertAfterClick )
    EVT_UPDATE_UI( ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER, wbElementSelectionPanel::OnElementSelectorPanelInsertAfterUpdate )

    EVT_BUTTON( ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE, wbElementSelectionPanel::OnElementSelectorPanelInsertBeforeClick )
    EVT_UPDATE_UI( ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE, wbElementSelectionPanel::OnElementSelectorPanelInsertBeforeUpdate )

    EVT_BUTTON( ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD, wbElementSelectionPanel::OnElementSelectorPanelInsertAsChildClick )
    EVT_UPDATE_UI( ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD, wbElementSelectionPanel::OnElementSelectorPanelInsertAsChildUpdate )

    EVT_CHECKBOX( ID_ELEMENT_SELECTOR_PANEL_USE_DEFAULTS, wbElementSelectionPanel::OnElementSelectorPanelUseDefaultsClick )

////@end wbElementSelectionPanel event table entries

END_EVENT_TABLE()

/*!
 * wbElementSelectionPanel constructors
 */

wbElementSelectionPanel::wbElementSelectionPanel()
{
    Init();
}

wbElementSelectionPanel::wbElementSelectionPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wbElementSelectionPanel creator
 */

bool wbElementSelectionPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbElementSelectionPanel creation
    wxScrolledWindow::Create( parent, id, pos, size, style );

    CreateControls();
    Centre();
////@end wbElementSelectionPanel creation
    return true;
}

/*!
 * wbElementSelectionPanel destructor
 */

wbElementSelectionPanel::~wbElementSelectionPanel()
{
////@begin wbElementSelectionPanel destruction
////@end wbElementSelectionPanel destruction
}

/*!
 * Member initialisation 
 */

void wbElementSelectionPanel::Init()
{
////@begin wbElementSelectionPanel member initialisation
    m_elementCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_useDefaultsCtrl = NULL;
    m_propertyEditorCtrl = NULL;
////@end wbElementSelectionPanel member initialisation
}

/*!
 * Control creation for wbElementSelectionPanel
 */

void wbElementSelectionPanel::CreateControls()
{
#ifdef __WXGTK__
    SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif
    
////@begin wbElementSelectionPanel content construction
    wbElementSelectionPanel* itemScrolledWindow1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrolledWindow1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 0);

    m_elementCtrl = new wbElementCtrl( itemScrolledWindow1, ID_ELEMENT_PANEL_SELECTOR, wbELEMENT_SELECTOR_DEFAULT, wxDefaultPosition, wxSize(100, 100), wxTR_SINGLE );
    itemBoxSizer3->Add(m_elementCtrl, 1, wxGROW|wxALL, 5);

    wxNotebook* itemNotebook5 = new wxNotebook( itemScrolledWindow1, ID_ELEMENT_PANEL_NOTEBOOK, wxDefaultPosition, wxSize(40, 180), wxBK_DEFAULT );

    wxPanel* itemPanel6 = new wxPanel( itemNotebook5, ID_ELEMENT_SELECTOR_PANEL_PAGE1, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemPanel6->SetSizer(itemBoxSizer7);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer8, 0, wxGROW|wxALL, 0);
    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer8->Add(itemBoxSizer9, 0, wxGROW|wxALL, 5);
    m_descriptionCtrl = new wbHtmlWindow( itemPanel6, ID_ELEMENT_SELECTOR_PANEL_DESCRIPTION, wxDefaultPosition, wxSize(50, 140), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    itemBoxSizer9->Add(m_descriptionCtrl, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer11, 0, wxALIGN_CENTER_VERTICAL, 5);
    wxButton* itemButton12 = new wxButton( itemPanel6, ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER, _("Insert After"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemButton12, 0, wxGROW|wxALL, 5);

    wxButton* itemButton13 = new wxButton( itemPanel6, ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE, _("Insert Before"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemButton13, 0, wxGROW|wxALL, 5);

    wxButton* itemButton14 = new wxButton( itemPanel6, ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD, _("Insert As Child"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemButton14, 0, wxGROW|wxALL, 5);

    itemNotebook5->AddPage(itemPanel6, _("Element"));

    wxPanel* itemPanel15 = new wxPanel( itemNotebook5, ID_ELEMENT_SELECTOR_PANEL_PAGE2, wxDefaultPosition, wxSize(10, 10), wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxVERTICAL);
    itemPanel15->SetSizer(itemBoxSizer16);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer16->Add(itemBoxSizer17, 1, wxGROW|wxALL, 5);
    m_useDefaultsCtrl = new wxCheckBox( itemPanel15, ID_ELEMENT_SELECTOR_PANEL_USE_DEFAULTS, _("Use these defaults for the selected element"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useDefaultsCtrl->SetValue(false);
    itemBoxSizer17->Add(m_useDefaultsCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_propertyEditorCtrl = new wxPropertyEditorCtrl( itemPanel15, ID_ELEMENT_SELECTOR_PROPERTIES, wxDefaultPosition, wxSize(100, 50), wxNO_BORDER|wxPE_NO_MARGINS );
    itemBoxSizer17->Add(m_propertyEditorCtrl, 1, wxGROW|wxALL, 5);

    itemNotebook5->AddPage(itemPanel15, _("Defaults"));

    itemBoxSizer3->Add(itemNotebook5, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

////@end wbElementSelectionPanel content construction

    SetHelpText(_("Browse and insert elements from this window."));
    m_descriptionCtrl->SetHelpText(_("Describes the currently selected element in the catalogue."));
    m_propertyEditorCtrl->SetHelpText(_("Lists available defaults for the selected element in the catalogue."));

    SetScrollRate(10, 10);

    m_elementCtrl->AddContent();
}

/*!
 * Should we show tooltips?
 */

bool wbElementSelectionPanel::ShowToolTips()
{
    return wbUseToolTips();
}

/// Refresh panel
bool wbElementSelectionPanel::RefreshPanel(const wxString& forToolkitModule, bool force)
{
    wxString oldSel;
    if (m_elementCtrl->HasValidSelection())
        oldSel = m_elementCtrl->GetSelectedElementName();

    DoSelection(wxEmptyString);
    m_elementCtrl->AddContent(forToolkitModule, force);

    if (!oldSel.IsEmpty())
    {
        m_elementCtrl->SetSelection(oldSel);
    }

    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbElementSelectionPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbElementSelectionPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbElementSelectionPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbElementSelectionPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbElementSelectionPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbElementSelectionPanel icon retrieval
}

void wbElementSelectionPanel::OnClickHtmlLink(wxHtmlCellEvent& event)
{
    wxHtmlLinkInfo* info = event.GetCell()->GetLink();
    if (info)
    {
        wxString href = info->GetHref();
        wxString refType = wxT("topic:");
        if (href.Mid(0, refType.Length()) == refType)
        {
            wxString topic = href.Mid(refType.Length());

            wxGetApp().ShowHelp(topic);

#if 0

            wxHtmlHelpControllerEx* helpController = wxGetApp().GetReferenceHelpController() ;
            if (helpController)
            {
                ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(1);
            }
            
            if (helpController)
                helpController->Display(topic);
#endif
            
            return;
        }
    }
    event.Skip();
}

/// Add element
bool wbElementSelectionPanel::AddSelectedElement(int where)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    int id = m_elementCtrl->GetSelectedElementId();
    wxString name = m_elementCtrl->GetSelectedElementName();

    if (id == -1)
        return false;

    wbElementCreationMode creationMode = wbElementCreateAuto;

    if (where == wbELEMENT_CREATE_AS_CHILD)
    {
        creationMode = wbElementCreateAsChild;
    }
    else if (where == wbELEMENT_CREATE_AFTER)
    {
        creationMode = wbElementCreateAfter;
    }
    else if (where == wbELEMENT_CREATE_BEFORE)
    {
        creationMode = wbElementCreateBefore;
    }

    m_propertyEditorCtrl->SaveCurrentValue();

    wbProxy* proxy = dialogModule->CreateProxy(id, creationMode);

    return (proxy != NULL);
}

/*!
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENT_PANEL_SELECTOR
 */

void wbElementSelectionPanel::OnElementPanelSelectorSelChanged( wxTreeEvent& event )
{
    if (!m_elementCtrl || !m_descriptionCtrl)
        return;

    wxString name;
    if (m_elementCtrl->HasValidSelection())
    {
        wxString name = m_elementCtrl->GetSelectedElementName();
        DoSelection(name);
    }
    else
        DoSelection(wxEmptyString);
}

void wbElementSelectionPanel::DoSelection(const wxString& name)
{
    if (!name.IsEmpty())
    {
        wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescription(name);

        if (!def)
            return;

        wxString html = def->GetHTMLDescription(-1);

        m_descriptionCtrl->SetPage(html);

        // This should commit any edited property via ClearSelection
        m_propertyEditorCtrl->ClearEditor();

        m_defaultPropertiesData.GetProperties().Clear();

        wxString category = m_elementCtrl->GetSelectedElementCategory();

        if (!def || (def->GetProperties().GetCount() == 0))
        {
            bool addDescr = !def;
            if (!def)
                def = new wbElementDescription(category, name, wxID_ANY);
            def->SetDefaultProperties();

            if (addDescr)
                wxGetApp().GetElementDescriptions().AddDescription(def);
        }

        m_useDefaultsCtrl->SetValue(def->GetUseDefaults());

        m_defaultPropertiesData.SetProperties(def);

        m_propertyEditorCtrl->ShowData(& m_defaultPropertiesData);
    }
    else
    {
        m_descriptionCtrl->SetPage(wxEmptyString);
        m_propertyEditorCtrl->ClearEditor();
        m_defaultPropertiesData.GetProperties().Clear();
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertAfterClick( wxCommandEvent& event )
{
    AddSelectedElement(wbELEMENT_CREATE_AFTER);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AFTER
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertAfterUpdate( wxUpdateUIEvent& event )
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(), wbDialogDocument);
    event.Enable(m_elementCtrl->HasValidSelection() && doc);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertBeforeClick( wxCommandEvent& event )
{
    AddSelectedElement(wbELEMENT_CREATE_BEFORE);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_BEFORE
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertBeforeUpdate( wxUpdateUIEvent& event )
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(), wbDialogDocument);
    event.Enable(m_elementCtrl->HasValidSelection() && doc);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertAsChildClick( wxCommandEvent& event )
{
    AddSelectedElement(wbELEMENT_CREATE_AS_CHILD);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_SELECTOR_PANEL_INSERT_AS_CHILD
 */

void wbElementSelectionPanel::OnElementSelectorPanelInsertAsChildUpdate( wxUpdateUIEvent& event )
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(), wbDialogDocument);
    event.Enable(m_elementCtrl->HasValidSelection() && doc);
}

/*!
 * wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_ELEMENT_PANEL_SELECTOR
 */

void wbElementSelectionPanel::OnElementPanelSelectorItemActivated( wxTreeEvent& event )
{
    if (m_elementCtrl->HasValidSelection())
    {
        m_propertyEditorCtrl->SaveCurrentValue();

        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString name = m_elementCtrl->GetSelectedElementName();
        wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescription(name);
        if (!def)
            return;

        dialogModule->CreateProxy(def->m_id);
    }
}

/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_ELEMENT_SELECTOR_PANEL_USE_DEFAULTS
 */

void wbElementSelectionPanel::OnElementSelectorPanelUseDefaultsClick( wxCommandEvent& event )
{
    if (m_elementCtrl->HasValidSelection())
    {
        wxString name = m_elementCtrl->GetSelectedElementName();
        wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescription(name);
        if (def)
        {
            def->m_useDefaults = event.IsChecked();
        }
    }
}

/*!
 * The data for the paths property editor.
 */

IMPLEMENT_CLASS(wbDefaultPropertiesData, wxPropertyEditorData)

wbDefaultPropertiesData::wbDefaultPropertiesData()
{
    m_def = NULL;
}

wbDefaultPropertiesData::~wbDefaultPropertiesData()
{
}

/// Apply the property.
bool wbDefaultPropertiesData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    if (m_def)
    {
        m_def->m_properties.SetProperty(property->GetName(), property->GetVariant());
    }

    return true;
}

/// Can we edit this property?
bool wbDefaultPropertiesData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// The default property
wxString wbDefaultPropertiesData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wbDefaultPropertiesData::Modify()
{
}

void wbDefaultPropertiesData::SetProperties(wbElementDescription* def)
{
    m_properties = def->m_properties;
    m_def = def;
}

/// Get the background colour for the named property.
wxColour wbDefaultPropertiesData::GetPropertyColour(const wxString& name)
{
    wxColour colour;

    wxColour darkColour;

    const wxColour& lightColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties")))
        darkColour = wxColour(240, 240, 240);
    else
        darkColour = lightColour;

    wbProperty* prop = FindProperty(name);
    if (prop)
    {
        int index = GetIndexOfProperty(prop);
        if (index != -1)
        {
            bool oddNumber = (index & 0x01) != 0;
            
            if (oddNumber)
                colour = lightColour;
            else
                colour = darkColour;
            return colour;
        }
    }

    colour = lightColour;
    return colour;
}

#endif
    // wbUSE_ELEMENT_CHOOSER_PANEL

