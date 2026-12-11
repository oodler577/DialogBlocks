/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmultipurposefielddialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     29/04/2014 10:32:51
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextmultipurposefield.h"
#include "richtextutils/richtextmultipurposefielddialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextMultiPurposeFieldDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextMultiPurposeFieldDialog, wxScrollingDialog )

/*
 * wxRichTextMultiPurposeFieldDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextMultiPurposeFieldDialog, wxScrollingDialog )
    EVT_PG_SELECTED( wxID_ANY, wxRichTextMultiPurposeFieldDialog::OnSelectProperty )
    EVT_IDLE(wxRichTextMultiPurposeFieldDialog::OnIdle)

////@begin wxRichTextMultiPurposeFieldDialog event table entries
    EVT_LISTBOX( ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_FIELD_TYPES, wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogFieldTypesSelected )
    EVT_CHECKBOX( ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES, wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogShowAllPropertiesClick )
    EVT_UPDATE_UI( ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES, wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogShowAllPropertiesUpdate )
    EVT_BUTTON( ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_UPDATE, wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogUpdateClick )
    EVT_BUTTON( wxID_HELP, wxRichTextMultiPurposeFieldDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextMultiPurposeFieldDialog::OnHelpUpdate )
////@end wxRichTextMultiPurposeFieldDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextMultiPurposeFieldDialog::sm_uiCustomization = NULL;
long               wxRichTextMultiPurposeFieldDialog::sm_helpId = -1;

/*
 * wxRichTextMultiPurposeFieldDialog constructors
 */

wxRichTextMultiPurposeFieldDialog::wxRichTextMultiPurposeFieldDialog()
{
    Init();
}

wxRichTextMultiPurposeFieldDialog::wxRichTextMultiPurposeFieldDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextMultiPurposeFieldDialog creator
 */

bool wxRichTextMultiPurposeFieldDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextMultiPurposeFieldDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextMultiPurposeFieldDialog creation
    return true;
}

/*
 * wxRichTextMultiPurposeFieldDialog destructor
 */

wxRichTextMultiPurposeFieldDialog::~wxRichTextMultiPurposeFieldDialog()
{
////@begin wxRichTextMultiPurposeFieldDialog destruction
////@end wxRichTextMultiPurposeFieldDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextMultiPurposeFieldDialog::Init()
{
    m_template = NULL;
    m_showSelectedFieldTypeOnly = false;
    m_showShowAllPropertiesControl = false;
    m_showAllProperties = true;
    m_disableUpdates = false;
    m_requestRefresh = false;
    m_data.SetDialog(this);
    
////@begin wxRichTextMultiPurposeFieldDialog member initialisation
    m_innerSizer = NULL;
    m_typesSizer = NULL;
    m_fieldTypesCtrl = NULL;
    m_typeDescriptionCtrl = NULL;
    m_valuesLabelCtrl = NULL;
    m_propertyEditorCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_extraControlSizer = NULL;
    m_showAllPropertiesCtrl = NULL;
////@end wxRichTextMultiPurposeFieldDialog member initialisation
}

/*
 * Control creation for wxRichTextMultiPurposeFieldDialog
 */

void wxRichTextMultiPurposeFieldDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextMultiPurposeFieldDialog content construction
    wxRichTextMultiPurposeFieldDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_typesSizer = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(m_typesSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Field types:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_typesSizer->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_fieldTypesCtrlStrings;
    m_fieldTypesCtrl = new wxListBox( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_FIELD_TYPES, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(280, 68)), m_fieldTypesCtrlStrings, wxLB_SINGLE );
    m_typesSizer->Add(m_fieldTypesCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_typeDescriptionCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_TYPE_DESCR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 25)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    m_typeDescriptionCtrl->SetHelpText(_("Describes the field."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        m_typeDescriptionCtrl->SetToolTip(_("Describes the field."));
    m_typesSizer->Add(m_typeDescriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_valuesLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("V&alues:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_valuesLabelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_propertyEditorCtrl = new wxPropertyEditorCtrl( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_VALUES, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(280, 105)), wxNO_BORDER|wxPE_NO_MARGINS );
    m_innerSizer->Add(m_propertyEditorCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(100, 35)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    m_descriptionCtrl->SetHelpText(_("Describes the property."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("Describes the property."));
    m_innerSizer->Add(m_descriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_extraControlSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_extraControlSizer, 0, wxALIGN_RIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_showAllPropertiesCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES, _("&Show all properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showAllPropertiesCtrl->SetValue(false);
    m_showAllPropertiesCtrl->SetHelpText(_("Check to show all available properties, clear to show only the important properties."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        m_showAllPropertiesCtrl->SetToolTip(_("Check to show all available properties, clear to show only the important properties."));
    m_extraControlSizer->Add(m_showAllPropertiesCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_UPDATE, _("&Update Value"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Updates the Value property from other properties, if appropriate."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Updates the Value property from other properties, if appropriate."));
    m_extraControlSizer->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer14 = new wxStdDialogButtonSizer;

    m_innerSizer->Add(itemStdDialogButtonSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemButton15->SetHelpText(_("Confirms your changes."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer14->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Cancels this operation."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer14->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextMultiPurposeFieldDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer14->AddButton(itemButton17);

    itemStdDialogButtonSizer14->Realize();

////@end wxRichTextMultiPurposeFieldDialog content construction

    m_disableUpdates = true;
    
    m_propertyEditorCtrl->SetFocus();

    if (!m_showShowAllPropertiesControl)
    {
        m_extraControlSizer->Show(m_showAllPropertiesCtrl, false);
    }
    else
        m_showAllPropertiesCtrl->SetValue(m_showAllProperties);
    
    if (m_showSelectedFieldTypeOnly)
    {
        m_innerSizer->Show(m_typesSizer, false);

        wxString fieldType = m_selectedFieldType;        
        wxString displayName, descr;
        
        if (m_template)
        {
            m_template->GetFieldTypeInfo(fieldType, displayName, descr);
            
            wxString text = displayName;
            text << wxT(":");
            m_valuesLabelCtrl->SetLabel(text);
        }
        
        ShowFieldType(fieldType);
    }    
    else
    {
        wxRichTextMultiPurposeFieldTemplate::GetFieldTypes(m_fieldTypes);
        
        m_fieldTypesCtrl->Freeze();
        size_t i;
        for (i = 0; i < m_fieldTypes.GetCount(); i++)
        {
            wxString fieldType = m_fieldTypes[i];
            
            wxRichTextMultiPurposeFieldTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(fieldType), wxRichTextMultiPurposeFieldTemplate);

            if (templ)
            {
                wxString displayName, descr;
                templ->GetFieldTypeInfo(fieldType, displayName, descr);
                
                wxString text = displayName;
                
                m_fieldTypesCtrl->Append(text);
            }
        }
        m_fieldTypesCtrl->Thaw();
        
        if (m_selectedFieldType.IsEmpty() && m_fieldTypes.GetCount() > 0)
            m_selectedFieldType = m_fieldTypes[0];

        if (!m_selectedFieldType.IsEmpty())
        {
            int idx = m_fieldTypes.Index(m_selectedFieldType);
            if (idx != -1)
            {
                m_fieldTypesCtrl->SetSelection(idx);
            }
            ShowFieldType(m_selectedFieldType);
        }
    }
    m_fieldTypesCtrl->SetFocus();
    m_disableUpdates = false;
}

// Shows the properties for this type
void wxRichTextMultiPurposeFieldDialog::ShowFieldType(const wxString& fieldType)
{
    m_template = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(fieldType), wxRichTextMultiPurposeFieldTemplate);
    if (m_template)
    {
        wbProperties properties;
        int flags = wxRichTextMultiPurposeFieldTemplate::SHOW_ALL_PROPERTIES;
        if (!m_showAllProperties)
            flags = wxRichTextMultiPurposeFieldTemplate::SHOW_IMPORTANT_PROPERTIES;

        // First get the 'template' properties, without values
        m_template->GetFieldProperties(NULL, fieldType, properties, m_objectProperties, flags);

        // Transfer the defaults from the editor properties to the object properties
        if (m_objectProperties.GetCount() == 0)
            m_template->ApplyFieldProperties(m_objectProperties, properties);

        // Update the object properties if specified by the template
        m_template->UpdateFieldValues(fieldType, m_objectProperties);
        
        // Now apply the current object properties, if there are any
        size_t i;
        for (i = 0; i < properties.GetCount(); i++)
        {
            wbProperty* prop = properties.GetProperty(i);
            // Add prefix to provide some protection against clashes
            wxString fieldName = wxString(wxT("Field-")) + prop->GetName();
            if (m_objectProperties.HasProperty(fieldName))
            {
                wxVariant var(m_objectProperties.GetProperty(fieldName));
                var.SetName(prop->GetName());
                prop->GetVariant() = var;
            }
        }
        
        m_data.GetProperties() = properties;
        m_propertyEditorCtrl->ShowData(& m_data);

        wxString displayName, descr;
        m_template->GetFieldTypeInfo(fieldType, displayName, descr);
        m_typeDescriptionCtrl->SetValue(descr);
        m_descriptionCtrl->SetValue(_("Click on a property to see a description."));
        
        m_selectedFieldType = fieldType;
    }
}

void wxRichTextMultiPurposeFieldDialog::OnSelectProperty(wxPropertyGridEvent& event)
{
    wxPGProperty* id = event.GetProperty();
    if (id)
    {
        wxString name = m_propertyEditorCtrl->GetAttributeEditorGrid()->GetPropertyName(id);
        wbProperty* prop = m_data.GetProperties().FindPropertyByDisplayName(name);
        if (prop && !prop->GetDescription().IsEmpty())
            m_descriptionCtrl->SetValue(wxGetTranslation(prop->GetDescription()));
        else
            m_descriptionCtrl->SetValue(wxEmptyString);
    }
}

// Transfer data
bool wxRichTextMultiPurposeFieldDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    wxString defaultPropertyName;
    if (GetTemplate())
        defaultPropertyName = GetTemplate()->GetDefaultPropertyName();
    if (!defaultPropertyName.IsEmpty())
    {
        m_propertyEditorCtrl->SetSelection(defaultPropertyName, true);
    }
    
    return true;
}

bool wxRichTextMultiPurposeFieldDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    m_propertyEditorCtrl->SaveCurrentValue();

    // In case we've edited values for properties not relevant to the final selection.
    // NO, we may have values in there which won't originally shown, so don't clear the
    // values. TODO: However, we may need to add logic to remove items which don't belong
    // in a field because we edited one kind of field, then switched to another.
    // Bib fields are probably the only ones that will be affected, so this should
    // cater for both cases.
    if (!GetShowSelectedFieldTypeOnly())
        m_objectProperties.Clear();

    size_t i;
    for (i = 0; i < m_data.GetProperties().GetCount(); i++)
    {
        wbProperty* prop = m_data.GetProperties().GetProperty(i);
        // Add prefix to provide some protection against clashes
        wxString fieldName = wxString(wxT("Field-")) + prop->GetName();
        wxVariant var(prop->GetVariant());
        var.SetName(fieldName);
        m_objectProperties.SetProperty(var);
    }

    return true;
}

/*
 * Should we show tooltips?
 */

bool wxRichTextMultiPurposeFieldDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextMultiPurposeFieldDialog::OnIdle(wxIdleEvent& event)
{
    if (m_requestRefresh)
    {
        m_requestRefresh = false;

        wbProperty* prop = m_propertyEditorCtrl->FindSelectedProperty();
        wxString name;
        if (prop)
            name = prop->GetName();

        TransferDataFromWindow();
        if (!GetSelectedFieldType().IsEmpty())
            ShowFieldType(GetSelectedFieldType());

        if (!name.IsEmpty())
            m_propertyEditorCtrl->SetSelection(name, true);

    }
    event.Skip();
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextMultiPurposeFieldDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextMultiPurposeFieldDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextMultiPurposeFieldDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextMultiPurposeFieldDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextMultiPurposeFieldDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextMultiPurposeFieldDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextMultiPurposeFieldDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextMultiPurposeFieldDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_FIELD_TYPES
 */

void wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogFieldTypesSelected( wxCommandEvent& event )
{
    int idx = event.GetSelection();
    if (idx != -1)
    {
        if (!m_showSelectedFieldTypeOnly)
            m_objectProperties.Clear(); // Don't show property values from other field types

        wxString fieldType = m_fieldTypes[idx];
        ShowFieldType(fieldType);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_UPDATE
 */

void wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogUpdateClick( wxCommandEvent& event )
{
    TransferDataFromWindow();

    ShowFieldType(m_selectedFieldType);
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES
 */

void wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogShowAllPropertiesClick( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    m_showAllProperties = m_showAllPropertiesCtrl->GetValue();
    TransferDataFromWindow();
    if (!m_selectedFieldType.IsEmpty())
        ShowFieldType(m_selectedFieldType);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMULTIPURPOSEFIELDDIALOG_SHOW_ALL_PROPERTIES
 */

void wxRichTextMultiPurposeFieldDialog::OnRichtextmultipurposefielddialogShowAllPropertiesUpdate( wxUpdateUIEvent& event )
{
}

IMPLEMENT_CLASS(wxRichTextMultiPurposeFieldData, wxPropertyEditorData)

wxRichTextMultiPurposeFieldData::wxRichTextMultiPurposeFieldData(wxRichTextMultiPurposeFieldDialog* dialog)
{
    m_dialog = dialog;
}

wxRichTextMultiPurposeFieldData::~wxRichTextMultiPurposeFieldData()
{
}

void wxRichTextMultiPurposeFieldData::Copy(const wxRichTextMultiPurposeFieldData& data)
{
    m_properties = data.m_properties;
    m_dialog = data.m_dialog;
}

/// Apply the property.
bool wxRichTextMultiPurposeFieldData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    if (m_dialog && m_dialog->m_template)
    {
        int flags = m_dialog->m_template->PropertyValueChanged(this, property, oldValue);
        if (flags & wxRichTextMultiPurposeFieldTemplate::ACTION_REFRESH_ALL)
        {
            // No, this may be called from within a selection which means we can't clear the
            // current selection, which means we can't refresh the whole grid now.
            // Refresh it in idle time.
#if 0
            // Avoid a crash with a dangling selection
            m_dialog->m_propertyEditorCtrl->GetAttributeEditorGrid()->ClearSelection();
            m_dialog->TransferDataFromWindow();
            if (!m_dialog->GetSelectedFieldType().IsEmpty())
                m_dialog->ShowFieldType(m_dialog->GetSelectedFieldType());
#endif
            m_dialog->m_requestRefresh = true;
        }
    }

    return true;
}

/// Can we edit this property?
bool wxRichTextMultiPurposeFieldData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// Can we edit this property with a detailed editor?
bool wxRichTextMultiPurposeFieldData::CanEditPropertyDetails(wbProperty* prop)
{
    if (m_dialog && m_dialog->m_template->CanEditPropertyDetails(prop))
        return true;
    return wxPropertyEditorData::CanEditPropertyDetails(prop);
}

/// Edit property details
bool wxRichTextMultiPurposeFieldData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    if (m_dialog && m_dialog->m_template->EditPropertyDetails(parentWindow, m_properties, prop, oldValue, newValue))
        return true;
    return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
}

/// The default property
wxString wxRichTextMultiPurposeFieldData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wxRichTextMultiPurposeFieldData::Modify()
{
}

#endif
    // wxHAVE_RICHTEXT2
