/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextbibliographytemplateeditor.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/12/2014 18:34:32
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextbibliographytemplateeditor.h"
#include "datautils/datautils.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextBibliographyTemplateEditor type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBibliographyTemplateEditor, wxDialog )


/*
 * wxRichTextBibliographyTemplateEditor event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBibliographyTemplateEditor, wxDialog )

////@begin wxRichTextBibliographyTemplateEditor event table entries
    EVT_LISTBOX( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldListSelected )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldListUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddFieldClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddFieldUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteFieldClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteFieldUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllFieldsClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllFieldsUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldUpClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldUpUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldDownClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldDownUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DEFAULT_VALUE, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_POSSIBLE_VALUES, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_PERSON_NAME, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DESCRIPTION, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate )
    EVT_LISTBOX( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES_CTRL, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypesCtrlSelected )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddTypeClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddTypeUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteTypeClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteTypeUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllTypesClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllTypesUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_NAME, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypeNameUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IMPORTANT_FIELDS, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorImportantFieldsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_OTHER_FIELDS, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorOtherFieldsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_DESCRIPTION, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypeDescriptionUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET, wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorResetUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextBibliographyTemplateEditor::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextBibliographyTemplateEditor::OnHelpUpdate )
////@end wxRichTextBibliographyTemplateEditor event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextBibliographyTemplateEditor::sm_uiCustomization = NULL;
long               wxRichTextBibliographyTemplateEditor::sm_helpId = -1;

/*
 * wxRichTextBibliographyTemplateEditor constructors
 */

wxRichTextBibliographyTemplateEditor::wxRichTextBibliographyTemplateEditor()
{
    Init();
}

wxRichTextBibliographyTemplateEditor::wxRichTextBibliographyTemplateEditor( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextBibliographyTemplateEditor creator
 */

bool wxRichTextBibliographyTemplateEditor::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBibliographyTemplateEditor creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBibliographyTemplateEditor creation
    return true;
}


/*
 * wxRichTextBibliographyTemplateEditor destructor
 */

wxRichTextBibliographyTemplateEditor::~wxRichTextBibliographyTemplateEditor()
{
////@begin wxRichTextBibliographyTemplateEditor destruction
////@end wxRichTextBibliographyTemplateEditor destruction
}


/*
 * Member initialisation
 */

void wxRichTextBibliographyTemplateEditor::Init()
{
    m_readOnly = false;
    m_currentField = -1;
    m_currentType = -1;
    m_isPerson = false;
    m_disableUpdates = false;

////@begin wxRichTextBibliographyTemplateEditor member initialisation
    m_fieldsPanel = NULL;
    m_fieldsCtrl = NULL;
    m_fieldNameCtrl = NULL;
    m_defaultFieldValueCtrl = NULL;
    m_possibleFieldValuesCtrl = NULL;
    m_personNameCtrl = NULL;
    m_fieldDescriptionCtrl = NULL;
    m_typesPanel = NULL;
    m_typesCtrl = NULL;
    m_typeNameCtrl = NULL;
    m_importantFieldsCtrl = NULL;
    m_otherFieldsCtrl = NULL;
    m_typeDescriptionCtrl = NULL;
////@end wxRichTextBibliographyTemplateEditor member initialisation
}

/*
 * Control creation for wxRichTextBibliographyTemplateEditor
 */

void wxRichTextBibliographyTemplateEditor::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextBibliographyTemplateEditor content construction
    wxRichTextBibliographyTemplateEditor* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook4 = new wxNotebook( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_fieldsPanel = new wxPanel( itemNotebook4, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELDS, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_fieldsPanel->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    wxStaticText* itemStaticText8 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("Edit the permissible fields for items in the bibliography."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText8->Wrap(wxDLG_UNIT(m_fieldsPanel, wxSize(300, -1)).x);
    itemBoxSizer7->Add(itemStaticText8, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("&Fields:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer10, 1, wxGROW, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    wxArrayString m_fieldsCtrlStrings;
    m_fieldsCtrl = new wxListBox( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST, wxDefaultPosition, wxDLG_UNIT(m_fieldsPanel, wxSize(167, 111)), m_fieldsCtrlStrings, wxLB_SINGLE );
    m_fieldsCtrl->SetHelpText(_("The valid fields for this bibliography."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_fieldsCtrl->SetToolTip(_("The valid fields for this bibliography."));
    itemBoxSizer10->Add(m_fieldsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer10->Add(itemBoxSizer12, 0, wxALIGN_TOP, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    wxButton* itemButton13 = new wxButton( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Adds a new item."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton13->SetToolTip(_("Adds a new item."));
    itemBoxSizer12->Add(itemButton13, 0, wxGROW|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton14->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer12->Add(itemButton14, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Deletes all items."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton15->SetToolTip(_("Deletes all items."));
    itemBoxSizer12->Add(itemButton15, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    itemBoxSizer12->Add(wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_fieldsPanel, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxButton* itemButton17 = new wxButton( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP, _("Move &Up"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Moves the selected item up."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton17->SetToolTip(_("Moves the selected item up."));
    itemBoxSizer12->Add(itemButton17, 0, wxGROW|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxButton* itemButton18 = new wxButton( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN, _("Move D&own"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Moves the selected item down."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton18->SetToolTip(_("Moves the selected item down."));
    itemBoxSizer12->Add(itemButton18, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer19 = new wxFlexGridSizer(0, 2, -2, 0);
    itemBoxSizer7->Add(itemFlexGridSizer19, 0, wxGROW, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    wxStaticText* itemStaticText20 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer19->Add(itemStaticText20, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer19->Add(itemBoxSizer21, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    m_fieldNameCtrl = new wxTextCtrl( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_fieldsPanel, wxSize(100, -1)), wxTE_READONLY );
    m_fieldNameCtrl->SetHelpText(_("The field name."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_fieldNameCtrl->SetToolTip(_("The field name."));
    itemBoxSizer21->Add(m_fieldNameCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    itemBoxSizer21->Add(wxDLG_UNIT(m_fieldsPanel, wxSize(1, -1)).x, wxDLG_UNIT(m_fieldsPanel, wxSize(-1, 1)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText24 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("&Default value:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText24, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    m_defaultFieldValueCtrl = new wxTextCtrl( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DEFAULT_VALUE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_fieldsPanel, wxSize(100, -1)), 0 );
    m_defaultFieldValueCtrl->SetHelpText(_("The default field value."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_defaultFieldValueCtrl->SetToolTip(_("The default field value."));
    itemBoxSizer21->Add(m_defaultFieldValueCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText26 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("&Possible values:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer19->Add(itemStaticText26, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer19->Add(itemBoxSizer27, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);
    m_possibleFieldValuesCtrl = new wxTextCtrl( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_POSSIBLE_VALUES, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_fieldsPanel, wxSize(67, -1)), 0 );
    m_possibleFieldValuesCtrl->SetHelpText(_("Pipe-separated alternative values."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_possibleFieldValuesCtrl->SetToolTip(_("Pipe-separated alternative values."));
    itemBoxSizer27->Add(m_possibleFieldValuesCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    m_personNameCtrl = new wxCheckBox( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_PERSON_NAME, _("P&erson name"), wxDefaultPosition, wxDefaultSize, 0 );
    m_personNameCtrl->SetValue(false);
    m_personNameCtrl->SetHelpText(_("Check if this field should be treated as a person or several people."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_personNameCtrl->SetToolTip(_("Check if this field should be treated as a person or several people."));
    itemBoxSizer27->Add(m_personNameCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText30 = new wxStaticText( m_fieldsPanel, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer19->Add(itemStaticText30, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    m_fieldDescriptionCtrl = new wxTextCtrl( m_fieldsPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_fieldDescriptionCtrl->SetHelpText(_("A description to be shown in the editor."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_fieldDescriptionCtrl->SetToolTip(_("A description to be shown in the editor."));
    itemFlexGridSizer19->Add(m_fieldDescriptionCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_fieldsPanel, wxSize(3, -1)).x);

    itemFlexGridSizer19->AddGrowableCol(1);

    itemNotebook4->AddPage(m_fieldsPanel, _("Fields"));

    m_typesPanel = new wxPanel( itemNotebook4, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxVERTICAL);
    m_typesPanel->SetSizer(itemBoxSizer33);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer33->Add(itemBoxSizer34, 1, wxGROW|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);
    wxStaticText* itemStaticText35 = new wxStaticText( m_typesPanel, wxID_STATIC, _("Edit the permissible citation types."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText35->Wrap(wxDLG_UNIT(m_typesPanel, wxSize(300, -1)).x);
    itemBoxSizer34->Add(itemStaticText35, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText36 = new wxStaticText( m_typesPanel, wxID_STATIC, _("&Types:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText36, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer37 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer34->Add(itemBoxSizer37, 1, wxGROW, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);
    wxArrayString m_typesCtrlStrings;
    m_typesCtrl = new wxListBox( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES_CTRL, wxDefaultPosition, wxDLG_UNIT(m_typesPanel, wxSize(167, 111)), m_typesCtrlStrings, wxLB_SINGLE );
    m_typesCtrl->SetHelpText(_("A list of citation types."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_typesCtrl->SetToolTip(_("A list of citation types."));
    itemBoxSizer37->Add(m_typesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer39 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer37->Add(itemBoxSizer39, 0, wxALIGN_TOP, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);
    wxButton* itemButton40 = new wxButton( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton40->SetHelpText(_("Adds a new item."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton40->SetToolTip(_("Adds a new item."));
    itemBoxSizer39->Add(itemButton40, 0, wxGROW|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxButton* itemButton41 = new wxButton( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton41->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton41->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer39->Add(itemButton41, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxButton* itemButton42 = new wxButton( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton42->SetHelpText(_("Deletes all items."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton42->SetToolTip(_("Deletes all items."));
    itemBoxSizer39->Add(itemButton42, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer43 = new wxFlexGridSizer(0, 2, -2, 0);
    itemBoxSizer34->Add(itemFlexGridSizer43, 0, wxGROW, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);
    wxStaticText* itemStaticText44 = new wxStaticText( m_typesPanel, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer43->Add(itemStaticText44, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    m_typeNameCtrl = new wxTextCtrl( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_typesPanel, wxSize(133, -1)), wxTE_READONLY );
    m_typeNameCtrl->SetHelpText(_("The citation type name."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_typeNameCtrl->SetToolTip(_("The citation type name."));
    itemFlexGridSizer43->Add(m_typeNameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText46 = new wxStaticText( m_typesPanel, wxID_STATIC, _("&Important fields:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer43->Add(itemStaticText46, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    m_importantFieldsCtrl = new wxTextCtrl( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IMPORTANT_FIELDS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_importantFieldsCtrl->SetHelpText(_("A comma-separated minimum list of fields to show in the editor."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_importantFieldsCtrl->SetToolTip(_("A comma-separated minimum list of fields to show in the editor."));
    itemFlexGridSizer43->Add(m_importantFieldsCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText48 = new wxStaticText( m_typesPanel, wxID_STATIC, _("Other &fields:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer43->Add(itemStaticText48, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    m_otherFieldsCtrl = new wxTextCtrl( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_OTHER_FIELDS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_otherFieldsCtrl->SetHelpText(_("Other fields that can be edited when checking 'Show all properties' in the editor."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_otherFieldsCtrl->SetToolTip(_("Other fields that can be edited when checking 'Show all properties' in the editor."));
    itemFlexGridSizer43->Add(m_otherFieldsCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText50 = new wxStaticText( m_typesPanel, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer43->Add(itemStaticText50, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    m_typeDescriptionCtrl = new wxTextCtrl( m_typesPanel, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_typeDescriptionCtrl->SetHelpText(_("A description for the type."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        m_typeDescriptionCtrl->SetToolTip(_("A description for the type."));
    itemFlexGridSizer43->Add(m_typeDescriptionCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_typesPanel, wxSize(3, -1)).x);

    itemFlexGridSizer43->AddGrowableCol(1);

    itemNotebook4->AddPage(m_typesPanel, _("Citation Types"));

    itemBoxSizer3->Add(itemNotebook4, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer52 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer52, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton53 = new wxButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET, _("&Reset"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton53->SetHelpText(_("Resets the fields and types to those of the standard template."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton53->SetToolTip(_("Resets the fields and types to those of the standard template."));
    itemBoxSizer52->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer54 = new wxStdDialogButtonSizer;

    itemBoxSizer52->Add(itemStdDialogButtonSizer54, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton55 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetDefault();
    itemButton55->SetHelpText(_("Confirms your changes."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton55->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer54->AddButton(itemButton55);

    wxButton* itemButton56 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton56->SetHelpText(_("Cancels this operation."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton56->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer54->AddButton(itemButton56);

    wxButton* itemButton57 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton57->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextBibliographyTemplateEditor::ShowToolTips())
        itemButton57->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer54->AddButton(itemButton57);

    itemStdDialogButtonSizer54->Realize();

    // Set validators
    m_fieldNameCtrl->SetValidator( wxGenericValidator(& m_fieldName) );
    m_defaultFieldValueCtrl->SetValidator( wxGenericValidator(& m_fieldValue) );
    m_possibleFieldValuesCtrl->SetValidator( wxGenericValidator(& m_fieldPossibleValues) );
    m_personNameCtrl->SetValidator( wxGenericValidator(& m_isPerson) );
    m_fieldDescriptionCtrl->SetValidator( wxGenericValidator(& m_fieldDescription) );
    m_typeNameCtrl->SetValidator( wxGenericValidator(& m_typeName) );
    m_importantFieldsCtrl->SetValidator( wxGenericValidator(& m_typeImportantFields) );
    m_otherFieldsCtrl->SetValidator( wxGenericValidator(& m_typeOtherFields) );
    m_typeDescriptionCtrl->SetValidator( wxGenericValidator(& m_typeDescription) );
////@end wxRichTextBibliographyTemplateEditor content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextBibliographyTemplateEditor::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextBibliographyTemplateEditor::FillFields()
{
    int sel = m_fieldsCtrl->GetSelection();
    m_fieldsCtrl->Freeze();
    m_fieldsCtrl->Clear();
    size_t i;
    for (i = 0; i < m_data.GetFieldTemplates().GetCount(); i++)
    {
        m_fieldsCtrl->Append(m_data.GetFieldTemplates()[i].GetName());
    }
    m_fieldsCtrl->Thaw();
    if (sel != -1 && sel >= (int) m_fieldsCtrl->GetCount())
        sel = m_fieldsCtrl->GetCount()-1;
    if (sel == -1 && m_fieldsCtrl->GetCount() > 0)
        sel = 0;

    if (sel != -1)
    {
        ShowField(sel);
    }
    else
        m_currentField = -1;
}

void wxRichTextBibliographyTemplateEditor::ShowField(int item)
{
    m_disableUpdates = true;

    m_fieldsPanel->TransferDataFromWindow();
    
    if (m_currentField != -1 && m_currentField < (int) m_data.GetFieldTemplates().GetCount())
    {
        m_data.GetFieldTemplates()[m_currentField].SetName(m_fieldName);
        //m_data.GetFieldTemplates()[m_currentField].SetWordName(m_wordName);
        //m_data.GetFieldTemplates()[m_currentField].SetOpenDocumentName(m_odtName);
        m_data.GetFieldTemplates()[m_currentField].SetValue(m_fieldValue);
        m_data.GetFieldTemplates()[m_currentField].SetDescription(m_fieldDescription);
        m_data.GetFieldTemplates()[m_currentField].SetPossibleValues(m_fieldPossibleValues);
        m_data.GetFieldTemplates()[m_currentField].SetIsPerson(m_isPerson);
    }
    
    m_currentField = item;
    if (m_currentField != -1)
    {
        m_fieldName = m_data.GetFieldTemplates()[m_currentField].GetName();
        //m_wordName = m_data.GetFieldTemplates()[m_currentField].GetWordName();
        //m_odtName = m_data.GetFieldTemplates()[m_currentField].GetOpenDocumentName();
        m_fieldValue = m_data.GetFieldTemplates()[m_currentField].GetValue();
        m_fieldDescription = m_data.GetFieldTemplates()[m_currentField].GetDescription();
        m_fieldPossibleValues = m_data.GetFieldTemplates()[m_currentField].GetPossibleValues();
        m_isPerson = m_data.GetFieldTemplates()[m_currentField].GetIsPerson();
        
        m_fieldsCtrl->SetSelection(m_currentField);
    }
    else
    {
        m_fieldName = wxEmptyString;
        //m_wordName = wxEmptyString;
        //m_odtName = wxEmptyString;
        m_fieldValue = wxEmptyString;
        m_fieldDescription = wxEmptyString;
        m_fieldPossibleValues = wxEmptyString;
        m_isPerson = false;
    }
    
    m_fieldsPanel->TransferDataToWindow();

    m_disableUpdates = false;
}

void wxRichTextBibliographyTemplateEditor::FillTypes()
{
    int sel = m_typesCtrl->GetSelection();
    m_typesCtrl->Freeze();
    m_typesCtrl->Clear();
    size_t i;
    for (i = 0; i < m_data.GetTypeDescriptions().GetTypeDescriptions().GetCount(); i++)
    {
        m_typesCtrl->Append(m_data.GetTypeDescriptions().GetTypeDescriptions()[i].GetTypeName());
    }
    m_typesCtrl->Thaw();
    if (sel != -1 && sel >= (int) m_typesCtrl->GetCount())
        sel = m_typesCtrl->GetCount()-1;
    if (sel == -1 && m_typesCtrl->GetCount() > 0)
        sel = 0;

    if (sel != -1)
    {
        ShowType(sel);
    }
    else
        m_currentType = -1;
}

void wxRichTextBibliographyTemplateEditor::ShowType(int item)
{
    m_disableUpdates = true;

    m_typesPanel->TransferDataFromWindow();
    
    if (m_currentType != -1 && m_currentType < (int) m_data.GetTypeDescriptions().GetTypeDescriptions().GetCount())
    {
        m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].SetTypeName(m_typeName);
        //m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].SetODTName(m_typeODTName);
        m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].SetDescription(m_typeDescription);
        m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].SetImportantFields(DataUtilities::StringToArray(m_typeImportantFields, wxT(",")));
        m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].SetOtherFields(DataUtilities::StringToArray(m_typeOtherFields, wxT(",")));
    }
    
    m_currentType = item;
    if (m_currentType != -1)
    {
        m_typeName = m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].GetTypeName();
        //m_typeODTName = m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].GetODTName();
        m_typeDescription = m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].GetDescription();
        m_typeImportantFields = DataUtilities::ArrayToString(m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].GetImportantFields(), wxT(","));
        m_typeOtherFields = DataUtilities::ArrayToString(m_data.GetTypeDescriptions().GetTypeDescriptions()[m_currentType].GetOtherFields(), wxT(","));
        
        m_typesCtrl->SetSelection(m_currentType);
    }
    else
    {
        m_typeName = wxEmptyString;
        //m_typeODTName = wxEmptyString;
        m_typeDescription = wxEmptyString;
        m_typeImportantFields = wxEmptyString;
        m_typeOtherFields = wxEmptyString;
    }
    
    m_typesPanel->TransferDataToWindow();

    m_disableUpdates = false;
}

bool wxRichTextBibliographyTemplateEditor::TransferDataToWindow()
{
    m_disableUpdates = true;
    
    wxDialog::TransferDataToWindow();
    
    FillFields();
    FillTypes();
    
    m_disableUpdates = false;

    return true;
}

bool wxRichTextBibliographyTemplateEditor::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    ShowField(-1);
    ShowType(-1);
    
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextBibliographyTemplateEditor::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBibliographyTemplateEditor bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBibliographyTemplateEditor bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextBibliographyTemplateEditor::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBibliographyTemplateEditor icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBibliographyTemplateEditor icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextBibliographyTemplateEditor::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextBibliographyTemplateEditor::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldListSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    ShowField(event.GetSelection());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_LIST
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldListUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddFieldClick( wxCommandEvent& event )
{
    wxString text = wxGetTextFromUser(_("New field name:"), wxTheApp->GetAppName(), wxEmptyString, wxGetTopLevelParent(this));
    if (!text.IsEmpty())
    {
        if (m_data.FindByName(text) != wxNOT_FOUND)
        {
            wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }

        wxRichTextBibFieldTemplate templ;
        templ.SetName(text);
        m_data.GetFieldTemplates().Add(templ);
        ShowField(-1);
        FillFields();
        ShowField(m_data.GetFieldTemplates().GetCount()-1);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_FIELD
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddFieldUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteFieldClick( wxCommandEvent& event )
{
    if (m_currentField != -1)
    {
        int thisField = m_currentField;
        wxString name = m_data.GetFieldTemplates()[thisField].GetName();
        if (wxYES == wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
        {
            ShowField(-1);
            m_data.GetFieldTemplates().RemoveAt(thisField);
            FillFields();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_FIELD
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteFieldUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentField != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllFieldsClick( wxCommandEvent& event )
{
    wxString name(_("all fields"));
    if (wxYES == wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
    {
        m_data.GetFieldTemplates().Clear();
        FillFields();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_FIELDS
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllFieldsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorFieldControlsUpdate( wxUpdateUIEvent& event )
{
    if (event.GetId() == ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_FIELD_NAME)
    {
        //event.Enable(false);
        event.Enable(m_currentField != -1 && !IsReadOnly());
    }
    else
        event.Enable(m_currentField != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldUpClick( wxCommandEvent& event )
{
    if (m_currentField > 0)
    {
        int thisField = m_currentField;
        ShowField(-1);
        int newField = thisField-1;

        wxRichTextBibFieldTemplate temp = m_data.GetFieldTemplates()[thisField];
        m_data.GetFieldTemplates()[thisField] = m_data.GetFieldTemplates()[newField];
        m_data.GetFieldTemplates()[newField] = temp;

        FillFields();
        ShowField(newField);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_UP
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldUpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentField > 0);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldDownClick( wxCommandEvent& event )
{
    if (m_currentField >= 0 && m_currentField < (int) (m_data.GetFieldTemplates().GetCount()-1))
    {
        int thisField = m_currentField;
        ShowField(-1);
        int newField = thisField+1;

        wxRichTextBibFieldTemplate temp = m_data.GetFieldTemplates()[thisField];
        m_data.GetFieldTemplates()[thisField] = m_data.GetFieldTemplates()[newField];
        m_data.GetFieldTemplates()[newField] = temp;

        FillFields();
        ShowField(newField);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_MOVE_FIELD_DOWN
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorMoveFieldDownUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentField >= 0 && m_currentField < (int) (m_data.GetFieldTemplates().GetCount()-1));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddTypeClick( wxCommandEvent& event )
{
    wxString text = wxGetTextFromUser(_("New type name:"), wxTheApp->GetAppName(), wxEmptyString, wxGetTopLevelParent(this));
    if (!text.IsEmpty())
    {
        if (m_data.GetTypeDescriptions().FindByName(text) != wxNOT_FOUND)
        {
            wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }

        wxRichTextBibTypeDescription descr;
        descr.SetTypeName(text);
        m_data.GetTypeDescriptions().GetTypeDescriptions().Add(descr);
        ShowType(-1);
        FillTypes();
        ShowType(m_data.GetTypeDescriptions().GetTypeDescriptions().GetCount()-1);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ADD_TYPE
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorAddTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteTypeClick( wxCommandEvent& event )
{
    if (m_currentType != -1)
    {
        int thisType = m_currentType;
        wxString name = m_data.GetTypeDescriptions().GetTypeDescriptions()[thisType].GetTypeName();
        if (wxYES == wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
        {
            ShowType(-1);
            m_data.GetTypeDescriptions().GetTypeDescriptions().RemoveAt(thisType);
            FillTypes();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_DELETE_TYPE
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorDeleteTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_IMPORTANT_FIELDS
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorImportantFieldsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_DESCRIPTION
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypeDescriptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPES_CTRL
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypesCtrlSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    ShowType(event.GetSelection());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllTypesClick( wxCommandEvent& event )
{
    wxString name(_("all types"));
    if (wxYES == wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
    {
        m_data.GetTypeDescriptions().GetTypeDescriptions().Clear();
        FillTypes();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_CLEAR_ALL_TYPES
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorClearAllTypesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorResetClick( wxCommandEvent& event )
{
    if (wxYES == wxMessageBox(_("Are you sure you want to reset this template to Jutoh defaults?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
    {
        ShowField(-1);
        ShowType(-1);
        
        m_data.InitStandardTemplate();
        TransferDataToWindow();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_RESET
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorResetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#if 0
/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_ODT_NAME
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorOdtNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}
#endif

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_TYPE_NAME
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorTypeNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYTEMPLATEEDITOR_OTHER_FIELDS
 */

void wxRichTextBibliographyTemplateEditor::OnRichtextbibliographytemplateeditorOtherFieldsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentType != -1);
}

#endif
    // wxHAVE_RICHTEXT2
