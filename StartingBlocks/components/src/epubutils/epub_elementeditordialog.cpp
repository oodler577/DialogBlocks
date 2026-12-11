/////////////////////////////////////////////////////////////////////////////
// Name:        elementeditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     03/02/2009 15:33:47
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "epubutils/epub_elementeditordialog.h"
#include "wx/propgrid/propgrid.h"
#include "wx/choicdlg.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*!
 * ebElementEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( ebElementEditorDialog, wxScrollingDialog )

wxUICustomization* ebElementEditorDialog::sm_uiCustomization = NULL;
long               ebElementEditorDialog::sm_helpId = -1;
ebElementTemplates* ebElementEditorDialog::sm_elementTemplates = NULL;


/*!
 * ebElementEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( ebElementEditorDialog, wxScrollingDialog )

    EVT_MENU_RANGE(ID_ELEMENT_EDITOR_FIRST_TEMPLATE_MENU_ITEM, ID_ELEMENT_EDITOR_LAST_TEMPLATE_MENU_ITEM, ebElementEditorDialog::OnAddElementInstanceCommand)
    EVT_MENU(ID_ELEMENT_EDITOR_COPY_INSTANCE, ebElementEditorDialog::OnAddElementCopy)

////@begin ebElementEditorDialog event table entries
    EVT_LISTBOX( ID_ELEMENT_EDITOR_ELEMENTS, ebElementEditorDialog::OnElementEditorElementsSelected )
    EVT_BUTTON( ID_ELEMENT_EDITOR_ADD_ELEMENT, ebElementEditorDialog::OnElementEditorAddElementClick )
    EVT_UPDATE_UI( ID_ELEMENT_EDITOR_ADD_ELEMENT, ebElementEditorDialog::OnElementEditorAddElementUpdate )
    EVT_BUTTON( ID_ELEMENT_EDITOR_DELETE_ELEMENT, ebElementEditorDialog::OnElementEditorDeleteElementClick )
    EVT_UPDATE_UI( ID_ELEMENT_EDITOR_DELETE_ELEMENT, ebElementEditorDialog::OnElementEditorDeleteElementUpdate )
    EVT_UPDATE_UI( ID_ELEMENT_EDITOR_ATTRIBUTES, ebElementEditorDialog::OnElementEditorAttributesUpdate )
    EVT_BUTTON( ID_ELEMENT_EDITOR_ADD_ATTRIBUTE, ebElementEditorDialog::OnElementEditorAddAttributeClick )
    EVT_UPDATE_UI( ID_ELEMENT_EDITOR_ADD_ATTRIBUTE, ebElementEditorDialog::OnElementEditorAddAttributeUpdate )
    EVT_BUTTON( ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE, ebElementEditorDialog::OnElementEditorDeleteAttributeClick )
    EVT_UPDATE_UI( ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE, ebElementEditorDialog::OnElementEditorDeleteAttributeUpdate )
    EVT_BUTTON( wxID_HELP, ebElementEditorDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, ebElementEditorDialog::OnHelpUpdate )
////@end ebElementEditorDialog event table entries

END_EVENT_TABLE()


/*!
 * ebElementEditorDialog constructors
 */

ebElementEditorDialog::ebElementEditorDialog()
{
    Init();
}

ebElementEditorDialog::ebElementEditorDialog( ebBasicInfo* info, const ebElement& element, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(info, element, parent, id, caption, pos, size, style);
}


/*!
 * ebElementEditorDialog creator
 */

bool ebElementEditorDialog::Create( ebBasicInfo* info, const ebElement& element, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_element = element;
    m_info = info;
    
////@begin ebElementEditorDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end ebElementEditorDialog creation
    return true;
}


/*!
 * ebElementEditorDialog destructor
 */

ebElementEditorDialog::~ebElementEditorDialog()
{
////@begin ebElementEditorDialog destruction
////@end ebElementEditorDialog destruction
}


/*!
 * Member initialisation
 */

void ebElementEditorDialog::Init()
{
    m_info = NULL;
    m_currentElement = -1;
    m_disableUpdates = false;
    m_isReadOnly = false;

    m_attributeData.SetDialog(this);
    
////@begin ebElementEditorDialog member initialisation
    m_elementListBox = NULL;
    m_propertyGrid = NULL;
    m_previewCtrl = NULL;
////@end ebElementEditorDialog member initialisation
}


/*!
 * Control creation for ebElementEditorDialog
 */

void ebElementEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin ebElementEditorDialog content construction
    ebElementEditorDialog* itemScrollingDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrollingDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Elements:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxArrayString m_elementListBoxStrings;
    m_elementListBox = new wxListBox( itemScrollingDialog1, ID_ELEMENT_EDITOR_ELEMENTS, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(200, 55)), m_elementListBoxStrings, wxLB_SINGLE );
    m_elementListBox->SetHelpText(_("Lists items comprising this element."));
    if (ebElementEditorDialog::ShowToolTips())
        m_elementListBox->SetToolTip(_("Lists items comprising this element."));
    itemBoxSizer5->Add(m_elementListBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxALIGN_TOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemScrollingDialog1, ID_ELEMENT_EDITOR_ADD_ELEMENT, _("Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Click to add a new item for this element."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Click to add a new item for this element."));
    itemBoxSizer7->Add(itemButton8, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemScrollingDialog1, ID_ELEMENT_EDITOR_DELETE_ELEMENT, _("Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to delete the selected item."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Click to delete the selected item."));
    itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Attributes:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer12, 1, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_propertyGrid = new wxPropertyEditorCtrl( itemScrollingDialog1, ID_ELEMENT_EDITOR_ATTRIBUTES, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(133, 62)), wxTAB_TRAVERSAL|wxPE_NO_MARGINS );
    if (ebElementEditorDialog::ShowToolTips())
        m_propertyGrid->SetToolTip(_("Lists the attributes for the selected element."));
    itemBoxSizer12->Add(m_propertyGrid, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer12->Add(itemBoxSizer14, 0, wxALIGN_TOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemScrollingDialog1, ID_ELEMENT_EDITOR_ADD_ATTRIBUTE, _("Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Click to add an attribute."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Click to add an attribute."));
    itemBoxSizer14->Add(itemButton15, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton16 = new wxButton( itemScrollingDialog1, ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE, _("Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Click to delete an attribute."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to delete an attribute."));
    itemBoxSizer14->Add(itemButton16, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_previewCtrl = new wxTextCtrl( itemScrollingDialog1, ID_ELEMENT_EDITOR_PREVIEW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 49)), wxTE_MULTILINE );
    m_previewCtrl->SetHelpText(_("Shows a preview of the element XML."));
    if (ebElementEditorDialog::ShowToolTips())
        m_previewCtrl->SetToolTip(_("Shows a preview of the element XML."));
    itemBoxSizer3->Add(m_previewCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine20 = new wxStaticLine( itemScrollingDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine20, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer21 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer21, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);
    wxButton* itemButton22 = new wxButton( itemScrollingDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetDefault();
    itemButton22->SetHelpText(_("Closes the dialog saving changes."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Closes the dialog saving changes."));
    itemStdDialogButtonSizer21->AddButton(itemButton22);

    wxButton* itemButton23 = new wxButton( itemScrollingDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton23->SetHelpText(_("Closes the dialog discarding changes."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Closes the dialog discarding changes."));
    itemStdDialogButtonSizer21->AddButton(itemButton23);

    wxButton* itemButton24 = new wxButton( itemScrollingDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton24->SetHelpText(_("Shows help."));
    if (ebElementEditorDialog::ShowToolTips())
        itemButton24->SetToolTip(_("Shows help."));
    itemStdDialogButtonSizer21->AddButton(itemButton24);

    itemStdDialogButtonSizer21->Realize();

////@end ebElementEditorDialog content construction

    SetTitle(wxString(_("Editing ")) + wxGetTranslation(m_element.GetDisplayName()));

    PopulateElementList();
}


/*!
 * Should we show tooltips?
 */

bool ebElementEditorDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap ebElementEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin ebElementEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end ebElementEditorDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon ebElementEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin ebElementEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end ebElementEditorDialog icon retrieval
}

/// Populate element list
void ebElementEditorDialog::PopulateElementList()
{
    m_disableUpdates = true;
    
    m_elementListBox->Clear();
    size_t i;
    for (i = 0; i < m_element.GetCount(); i++)
    {
        //const ebElementInstance& inst = m_element.GetInstance(i);
        wxString s(wxGetTranslation(m_element.GetDisplayName()));
        wxString label(wxString::Format(wxT("%s %d"), s.c_str(), (int) (i+1)));
        m_elementListBox->Append(label);
    }
    if (m_elementListBox->GetCount() > 0)
    {
        m_elementListBox->SetSelection(0);
        ShowElement(0);
    }

    m_disableUpdates = false;
}

/// Show element
void ebElementEditorDialog::ShowElement(int element)
{
    m_disableUpdates = true;
    TransferAttributesFromGrid();
    
    if (element != -1)
    {
        m_currentElement = element;
        TransferAttributesToGrid();
        
        if (m_elementListBox->GetSelection() != element)
            m_elementListBox->SetSelection(element);

        m_previewCtrl->ChangeValue(GetPreview());
    }
    else
    {
        m_currentElement = -1;
        m_previewCtrl->ChangeValue(wxEmptyString);
    }
    m_disableUpdates = false;
}

/// Transfers data to window
bool ebElementEditorDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();
    
    return true;
}

/// Transfers data from window
bool ebElementEditorDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    if (m_currentElement != -1)
    {
        m_propertyGrid->SaveCurrentValue();
        TransferAttributesFromGrid();
    }
    
    return true;
}

/// Transfers attributes to grid
bool ebElementEditorDialog::TransferAttributesToGrid()
{
    m_propertyGrid->SetReadOnly(IsReadOnly());

    if (m_currentElement != -1)
    {
        ebElementInstance& inst = m_element.GetInstance(m_currentElement);
        ebElementTemplate* templ = NULL;

        if (GetElementTemplates())
        {
            int idx = GetElementTemplates()->Index(m_element.GetName());
            if (idx != -1)
                templ = & GetElementTemplates()->GetTemplates()[idx];
        }

        m_attributeData.GetProperties().Clear();

        // First add any missing properties that are defined in the template
        if (templ && !templ->GetDefaultSet().IsEmpty())
        {
            int idx = templ->Index(templ->GetDefaultSet());
            if (idx != -1)
            {
                const ebAttributeSet& defaultSet = templ->GetSets()[idx];
                size_t i;
                for (i = 0; i < defaultSet.GetAttributes().GetCount(); i++)
                {
                    const ebAttributeTemplate& attr = defaultSet.GetAttributes()[i];
                    if (!inst.FindAttribute(attr.GetName()))
                    {
                        inst.SetAttributeValue(attr.GetName(), attr.GetDefaultValue());
                    }
                }
            }
        }

        size_t i;
        for (i = 0; i < inst.GetCount(); i++)
        {
            EpProperty* prop = inst.GetProperties().GetProperty(i);
            wbProperty* newProp = new wbProperty(wxEmptyString, prop->GetVariant());

            if (templ)
            {
                wxArrayString choices, descriptions;
                templ->FindAllAttributeChoices(prop->GetName(), choices, descriptions);

                if (choices.GetCount() > 0)
                {
                    newProp->SetEditorType(wxT("editablechoice"));
                    choices.Sort();
                    newProp->SetChoices(choices);
                }
            }

            m_attributeData.GetProperties().AddProperty(newProp);


#if 0
            if (prop->GetChoices().GetCount() > 0)
                prop->SetEditorType(wxT("editablechoice"));
            else
                prop->SetEditorType(wxT("string"));
#endif
        }
#if 0
        for (i = 0; i < inst.GetCount(); i++)
        {
            wxVariant var(inst.GetAttribute(i));
            m_attributeData.GetProperties().SetProperty(var.GetName(), var.GetString());
        }
#endif

        m_propertyGrid->ShowData(& m_attributeData);
    }
    else
        m_propertyGrid->ShowData(NULL);

    return true;
}

/// Transfers attributes from grid
bool ebElementEditorDialog::TransferAttributesFromGrid()
{
    if (m_currentElement != -1)
    {
        ebElementInstance& inst = m_element.GetInstance(m_currentElement);
        inst.Clear();
        size_t i;
        for (i = 0; i < (size_t) m_attributeData.GetCount(); i++)
        {
            wbProperty* prop = m_attributeData.GetProperty(i);
            inst.SetAttributeValue(prop->GetName(), prop->GetValue());
        }
    }
    
    return true;
}


/*!
 * The data for the element attributes
 */

IMPLEMENT_CLASS(ebAttributeData, wxPropertyEditorData)

ebAttributeData::ebAttributeData()
{
    m_dialog = NULL;
}

ebAttributeData::~ebAttributeData()
{
}

/// Apply the property.
bool ebAttributeData::ApplyProperty(wbProperty* WXUNUSED(property), const wxVariant& WXUNUSED(oldValue), bool WXUNUSED(refresh))
{
    if (m_dialog)
        m_dialog->ShowPreview();

    return true;
}

/// Can we edit this property?
bool ebAttributeData::CanEditProperty(wbProperty* WXUNUSED(prop))
{
    return true;
}

/// Can we edit this property with a detailed editor?
bool ebAttributeData::CanEditPropertyDetails(wbProperty* prop)
{
    if (m_dialog)
    {
        if (m_dialog->GetElementTemplates())
        {
            int idx = m_dialog->GetElementTemplates()->Index(m_dialog->GetElement().GetName());
            if (idx != -1)
            {
                ebElementTemplate* templ = & m_dialog->GetElementTemplates()->GetTemplates()[idx];
                if (templ->HasAttributeChoices(prop->GetName()))
                    return true;
                else
                    return wxPropertyEditorData::CanEditPropertyDetails(prop);
            }
            else
                return wxPropertyEditorData::CanEditPropertyDetails(prop);
        }
        else
            return wxPropertyEditorData::CanEditPropertyDetails(prop);
    }
    return false;
}

/// Edit property details
bool ebAttributeData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    if (m_dialog)
    {
        if (m_dialog->GetElementTemplates())
        {
            int idx = m_dialog->GetElementTemplates()->Index(m_dialog->GetElement().GetName());
            if (idx != -1)
            {
                ebElementTemplate* templ = & m_dialog->GetElementTemplates()->GetTemplates()[idx];
                wxArrayString values, descriptions;
                templ->FindAllAttributeChoices(prop->GetName(), values, descriptions);

                if (values.GetCount() > 0)
                {
                    wxArrayString choices, reference;
                    size_t i;
                    for (i = 0; i < values.GetCount(); i++)
                    {
                        if (descriptions[i].IsEmpty())
                            choices.Add(values[i] + wxT(" -$$- "));
                        else
                            choices.Add(values[i] + wxT(" -$$- ") + descriptions[i]);
                    }

                    choices.Sort();
                    reference = choices;

                    // A way to keep the sorted ordering while also identifying the actual
                    // values minus the description
                    for (i = 0; i < choices.GetCount(); i++)
                    {
                        choices[i].Replace(wxT(" -$$- "), wxT(" - "));
                        int pos = reference[i].Find(wxT(" -$$- "));

                        // This should now be back to the original value, but sorted.
                        if (pos != wxNOT_FOUND)
                            reference[i] = reference[i].Mid(0, pos);
                    }

                    wxString name = prop->GetName();
                    wxString msg = wxString::Format(_("Choose a value for %s."), name.c_str());
                    wxString caption = wxString::Format(_("Editing %s"), name.c_str());
                    wxSingleChoiceDialog dialog(wxGetTopLevelParent(parentWindow), msg, caption, choices);
                    if (dialog.ShowModal() == wxID_OK)
                    {
                        int sel = dialog.GetSelection();
                        if (sel != -1)
                        {
                            wxString value = reference[sel];
                            newValue = wxVariant(value, oldValue.GetName());

                            return true;
                        }
                    }
                }
                else
                    return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
            }
            else
                return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
        }
        else
            return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
    }
    return false;
}

/// The default property
wxString ebAttributeData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void ebAttributeData::Modify()
{
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_ELEMENT_EDITOR_ELEMENTS
 */

void ebElementEditorDialog::OnElementEditorElementsSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
        
    ShowElement(event.GetSelection());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_ADD_ELEMENT
 */

void ebElementEditorDialog::OnElementEditorAddElementClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferAttributesFromGrid();
    
    if (GetElementTemplates())
    {
        int idx = GetElementTemplates()->Index(m_element.GetName());
        if (idx != -1)
        {
            const ebElementTemplate& templ = GetElementTemplates()->GetTemplates()[idx];
            wxArrayString names;
            templ.GetSetNames(names);

            if (names.GetCount() > 0)
            {
                wxMenu* menu = new wxMenu;
                menu->Append(ID_ELEMENT_EDITOR_COPY_INSTANCE, _("Copy This"));
                menu->AppendSeparator();
                size_t i;
                for (i = 0; i < names.GetCount(); i++)
                {
                    wxString label(wxString(_("Add")) + wxT(" ") + names[i]);
                    menu->Append(ID_ELEMENT_EDITOR_FIRST_TEMPLATE_MENU_ITEM + i, label);
                }

                PopupMenu(menu);
                delete menu;
                return;
            }

        }
    }
    
    ebElementInstance inst;

    if (m_currentElement != -1)
    {
        const ebElementInstance& toCopy = m_element.GetInstance(m_currentElement);
        inst = toCopy;
    }
    else
    {
        inst.SetAttributeValue(wxT("Value"), wxEmptyString);
    }

    m_element.AddInstance(inst);

    PopulateElementList();
    
    ShowElement(m_element.GetCount()-1);
    ShowPreview();
}

void ebElementEditorDialog::OnAddElementCopy(wxCommandEvent& WXUNUSED(event))
{
    ebElementInstance inst;

    if (m_currentElement != -1)
    {
        const ebElementInstance& toCopy = m_element.GetInstance(m_currentElement);
        inst = toCopy;
    }
    else
    {
        inst.SetAttributeValue(wxT("Value"), wxEmptyString);
    }

    m_element.AddInstance(inst);

    PopulateElementList();
    
    ShowElement(m_element.GetCount()-1);
    ShowPreview();
}

// Create a specific element instance that the user selected.
void ebElementEditorDialog::OnAddElementInstanceCommand(wxCommandEvent& event)
{
    int idx = GetElementTemplates()->Index(m_element.GetName());
    if (idx != -1)
    {
        const ebElementTemplate& templ = GetElementTemplates()->GetTemplates()[idx];
        wxArrayString names;
        templ.GetSetNames(names);
        
        if (names.GetCount() > 0)
        {
            int nameIdx = event.GetId() - ID_ELEMENT_EDITOR_FIRST_TEMPLATE_MENU_ITEM;
            wxString name = names[nameIdx];

            int setIdx = templ.Index(name);
            if (setIdx != -1)
            {
                const ebAttributeSet& set = templ.GetSets()[setIdx];


                ebElementInstance newInstance;
                newInstance.SetAttributeValue(wxT("Value"), wxEmptyString);

                size_t i;
                for (i = 0; i < set.GetAttributes().GetCount(); i++)
                {
                    const ebAttributeTemplate& attrTempl = set.GetAttributes()[i];
                    newInstance.SetAttributeValue(attrTempl.GetName(), attrTempl.GetDefaultValue());
                }

                m_element.AddInstance(newInstance);

                PopulateElementList();
                ShowElement(m_element.GetCount()-1);
                ShowPreview();
            }
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_DELETE_ELEMENT
 */

void ebElementEditorDialog::OnElementEditorDeleteElementClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentElement != -1 && m_element.GetCount() > 1)
    {
        wxString label = m_elementListBox->GetString(m_currentElement);

        int ans = wxMessageBox(wxString::Format(wxT("Delete %s?"), label.c_str()), _("Delete Item"), wxICON_QUESTION|wxYES_NO, wxGetTopLevelParent(this));
        if (ans == wxNO)
            return;

        TransferAttributesFromGrid();
    
        m_element.RemoveInstance(m_currentElement);

        m_currentElement = -1;

        PopulateElementList();
        
        if (m_element.GetCount() > 0)
            ShowElement(0);
        else        
            ShowElement(-1);
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_DELETE_ELEMENT
 */

void ebElementEditorDialog::OnElementEditorDeleteElementUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentElement != -1 && m_element.GetCount() > 1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_ADD_ATTRIBUTE
 */

void ebElementEditorDialog::OnElementEditorAddAttributeClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentElement != -1)
    {
        m_propertyGrid->SaveCurrentValue();
        wxString s = wxGetTextFromUser(_("Please enter an attribute name."), _("New Attribute"), wxEmptyString, wxGetTopLevelParent(this));
        if (s.IsEmpty())
            return;

        if (m_attributeData.GetProperties().FindProperty(s))
        {
            wxMessageBox(_("Sorry, this attribute name has already been used."), _("New Attribute"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
            return;
        }
            
        m_attributeData.GetProperties().AddProperty(new wbProperty(s, wxString()));
        m_propertyGrid->ShowData(& m_attributeData);
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ADD_ATTRIBUTE
 */

void ebElementEditorDialog::OnElementEditorAddAttributeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentElement != -1);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE
 */

void ebElementEditorDialog::OnElementEditorDeleteAttributeClick( wxCommandEvent& WXUNUSED(event) )
{
    wxPGProperty* propId;
    wbProperty* prop = m_propertyGrid->FindSelectedProperty(& propId);
    if (prop)
    {
        wxString label(prop->GetName());
        int ans = wxMessageBox(wxString::Format(wxT("Delete attribute %s?"), label.c_str()), _("Delete Attribute"), wxICON_QUESTION|wxYES_NO, wxGetTopLevelParent(this));
        if (ans == wxNO)
            return;

        m_attributeData.GetProperties().DeleteProperty(prop);
        m_propertyGrid->ShowData(& m_attributeData);
        TransferAttributesFromGrid();
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_DELETE_ATTRIBUTE
 */

void ebElementEditorDialog::OnElementEditorDeleteAttributeUpdate( wxUpdateUIEvent& event )
{
    wxPGProperty* prop;
    event.Enable(!IsReadOnly() && m_currentElement != -1 && m_propertyGrid->FindSelectedProperty(& prop) && m_propertyGrid->FindSelectedProperty(& prop)->GetName() != wxT("Value"));
}

/// Creates a string for the preview
wxString ebElementEditorDialog::GetPreview()
{
    TransferAttributesFromGrid();
    
    wxString s = m_element.GenerateXML(wxEmptyString, wxEmptyString, m_info);

    return s;
}

/// Show preview
void ebElementEditorDialog::ShowPreview()
{
    m_previewCtrl->ChangeValue(GetPreview());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void ebElementEditorDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void ebElementEditorDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ADD_ELEMENT
 */

void ebElementEditorDialog::OnElementEditorAddElementUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_EDITOR_ATTRIBUTES
 */

void ebElementEditorDialog::OnElementEditorAttributesUpdate( wxUpdateUIEvent& event )
{
}

