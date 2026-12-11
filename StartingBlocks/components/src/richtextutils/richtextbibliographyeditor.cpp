/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographyeditor.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/12/2014 16:27:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextbibliographyeditor.h"
#include "richtextutils/richtextbibliographytemplateeditor.h"
#include "uiutils/uiutils.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextBibliographyEditor type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBibliographyEditor, wxScrollingDialog )


/*
 * wxRichTextBibliographyEditor event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBibliographyEditor, wxScrollingDialog )

////@begin wxRichTextBibliographyEditor event table entries
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_NAME, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorNameUpdate )
    EVT_LIST_ITEM_SELECTED( ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorListctrlSelected )
    EVT_LIST_COL_CLICK( ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorListctrlColLeftClick )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorAddClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorAddUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorDeleteUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorClearAllClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorClearAllUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorTemplateClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorTemplateUpdate )
    EVT_CHECKBOX( ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorShowAllPropertiesClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES, wxRichTextBibliographyEditor::OnRichtextbibliographyeditorShowAllPropertiesUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextBibliographyEditor::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextBibliographyEditor::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextBibliographyEditor::OnHelpUpdate )
////@end wxRichTextBibliographyEditor event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextBibliographyEditor::sm_uiCustomization = NULL;
long               wxRichTextBibliographyEditor::sm_helpId = -1;

/*
 * wxRichTextBibliographyEditor constructors
 */

wxRichTextBibliographyEditor::wxRichTextBibliographyEditor()
{
    Init();
}

wxRichTextBibliographyEditor::wxRichTextBibliographyEditor( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextBibliographyEditor creator
 */

bool wxRichTextBibliographyEditor::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBibliographyEditor creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBibliographyEditor creation
    return true;
}


/*
 * wxRichTextBibliographyEditor destructor
 */

wxRichTextBibliographyEditor::~wxRichTextBibliographyEditor()
{
////@begin wxRichTextBibliographyEditor destruction
////@end wxRichTextBibliographyEditor destruction
}

/*
 * Member initialisation
 */

void wxRichTextBibliographyEditor::Init()
{
    m_readOnly = false;
    m_currentItem = -1;
    m_edited = false;
    m_data.SetDialog(this);

////@begin wxRichTextBibliographyEditor member initialisation
    m_nameCtrl = NULL;
    m_listCtrl = NULL;
    m_propertyGrid = NULL;
    m_showAllPropertiesCtrl = NULL;
////@end wxRichTextBibliographyEditor member initialisation
}

/*
 * Control creation for wxRichTextBibliographyEditor
 */

void wxRichTextBibliographyEditor::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextBibliographyEditor content construction
    wxRichTextBibliographyEditor* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(167, -1)), 0 );
    m_nameCtrl->SetHelpText(_("The bibliographic database name."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        m_nameCtrl->SetToolTip(_("The bibliographic database name."));
    itemBoxSizer3->Add(m_nameCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Bibliographic entries:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_listCtrl = new wxRichTextBibliographyEditorCtrl( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(300, 123)), wxLC_REPORT|wxLC_VIRTUAL );
    m_listCtrl->SetHelpText(_("The entries in this database."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        m_listCtrl->SetToolTip(_("The entries in this database."));
    itemBoxSizer7->Add(m_listCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer9, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Adds a new item."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton10->SetToolTip(_("Adds a new item."));
    itemBoxSizer9->Add(itemButton10, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton11->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer9->Add(itemButton11, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL, _("Clear &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Clears all items."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton12->SetToolTip(_("Clears all items."));
    itemBoxSizer9->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE, _("&Template"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Edits the template specifying fields and types for this bibliography."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton13->SetToolTip(_("Edits the template specifying fields and types for this bibliography."));
    itemBoxSizer9->Add(itemButton13, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText14, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_propertyGrid = new wxPropertyEditorCtrl( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_PROPGRID, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, 123)), wxNO_BORDER|wxPE_NO_MARGINS );
    itemBoxSizer3->Add(m_propertyGrid, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_showAllPropertiesCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES, _("&Show all properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showAllPropertiesCtrl->SetValue(false);
    m_showAllPropertiesCtrl->SetHelpText(_("Check to show all available properties, clear to show only the important properties."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        m_showAllPropertiesCtrl->SetToolTip(_("Check to show all available properties, clear to show only the important properties."));
    itemBoxSizer16->Add(m_showAllPropertiesCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer18 = new wxStdDialogButtonSizer;

    itemBoxSizer16->Add(itemStdDialogButtonSizer18, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetDefault();
    itemButton19->SetHelpText(_("Confirms your changes."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton19->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer18->AddButton(itemButton19);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Cancels this operation."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton20->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer18->AddButton(itemButton20);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextBibliographyEditor::ShowToolTips())
        itemButton21->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer18->AddButton(itemButton21);

    itemStdDialogButtonSizer18->Realize();

    // Set validators
    m_nameCtrl->SetValidator( wxGenericValidator(& m_db.m_name) );
////@end wxRichTextBibliographyEditor content construction

    m_listCtrl->SetDB(& m_db);

    m_oldName = m_db.GetName();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextBibliographyEditor::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

bool wxRichTextBibliographyEditor::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    FillHeader();
    RefreshData();

    if (m_db.GetBibRefs().GetCount() > 0)
    {
        ListCtrlUtilities::SelectItem(*m_listCtrl, 0);
        ShowItem(0);
    }
    
    return true;
}

bool wxRichTextBibliographyEditor::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    ShowItem(-1);
    
    return true;
}    

void wxRichTextBibliographyEditor::FillHeader()
{
    m_listCtrl->DeleteAllItems();
    while (m_listCtrl->GetColumnCount() > 0)
        m_listCtrl->DeleteColumn(0);

    int width = HiDPI::Scale(100, this);

    size_t i;
    for (i = 0; i < m_db.GetTemplate().GetFieldTemplates().GetCount(); i++)
    {
        wxString name = m_db.GetTemplate().GetFieldTemplates()[i].GetName();
        m_listCtrl->InsertColumn(i, name, wxLIST_FORMAT_LEFT, width);
    }
}

void wxRichTextBibliographyEditor::RefreshData()
{
    m_listCtrl->SetItemCount(m_db.GetBibRefs().GetCount());
    m_listCtrl->RefreshItems(0, m_db.GetBibRefs().GetCount()-1);
}

// Shows the data in the property editor for this item (position in the database)
void wxRichTextBibliographyEditor::ShowItem(int item)
{
    m_propertyGrid->SetReadOnly(IsReadOnly());
    m_propertyGrid->SaveCurrentValue();

    m_currentItem = item;

    if (item > -1 && item < (int) m_db.GetBibRefs().GetCount())
    {
        wxRichTextBibRef& ref = m_db.GetBibRefs()[item];
        wbProperties properties;
        
        bool showAll = m_showAllPropertiesCtrl->GetValue();
        
        wxRichTextBibRefFieldTemplate::GetFieldProperties(ref.GetProperties(), properties, & m_db.GetTemplate(), showAll, wxEmptyString);

        size_t i;
        for (i = 0; i < ref.GetProperties().GetCount(); i++)
        {
            wxString name = ref.GetProperties().GetProperties()[i].GetName();            
            wxString value = ref.GetProperties().GetProperties()[i].GetString();
            if (!value.IsEmpty())
                properties.SetProperty(name, value);
        }

        m_data.GetProperties() = properties;
        m_propertyGrid->ShowData(& m_data);
    }
    else if (item == -1)
    {
        m_data.GetProperties().Clear();
        m_propertyGrid->ClearEditor();
    }
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextBibliographyEditor::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBibliographyEditor bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBibliographyEditor bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextBibliographyEditor::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBibliographyEditor icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBibliographyEditor icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorAddClick( wxCommandEvent& event )
{
    wxString ans = wxGetTextFromUser(_("Unique short name:"), _("New Bibliographical Entry"), wxEmptyString, wxGetTopLevelParent(this));
    if (!ans.IsEmpty())
    {
        wxRichTextBibRef ref;
        ref.SetProperty(wxT("Short name"), ans);
        m_db.GetBibRefs().Add(ref);

        RefreshData();
        
        ListCtrlUtilities::SelectItem(*m_listCtrl, m_db.GetBibRefs().GetCount()-1);
        ShowItem(m_db.GetBibRefs().GetCount()-1);
        SetEdited(true);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_ADD
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorDeleteClick( wxCommandEvent& event )
{
    if (GetCurrentItem() != -1 && !IsReadOnly())
    {
        int ans = wxMessageBox(_("Delete this item?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            int oldItem = m_currentItem;
            ShowItem(-1);
            m_db.GetBibRefs().RemoveAt(oldItem);
            if (GetCurrentItem() >= (int) m_db.GetBibRefs().GetCount())
                m_currentItem = m_db.GetBibRefs().GetCount()-1;
            if (m_currentItem > -1)
                ShowItem(m_currentItem);
            SetEdited(true);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_DELETE
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentItem() != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorClearAllClick( wxCommandEvent& event )
{
    if (!IsReadOnly())
    {
        wxString name(_("all items"));
        if (wxYES == wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
        {
            ShowItem(-1);
            m_db.GetBibRefs().Clear();
            RefreshData();
            SetEdited(true);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_CLEAR_ALL
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorClearAllUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorTemplateClick( wxCommandEvent& event )
{
    wxRichTextBibliographyTemplateEditor dialog;
    dialog.SetData(m_db.GetTemplate());
    dialog.SetReadOnly(IsReadOnly());
    dialog.Create(wxGetTopLevelParent(this));
    if (dialog.ShowModal() == wxID_OK)
    {
        m_db.GetTemplate() = dialog.GetData();
        SetEdited(true);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_TEMPLATE
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorTemplateUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_LIST_ITEM_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorListctrlSelected( wxListEvent& event )
{
    int sel = ListCtrlUtilities::GetSelection(* m_listCtrl);
    if (sel >= -1)
        ShowItem(sel);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextBibliographyEditor::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    if (m_oldName != m_db.m_name)
        m_edited = true;

    // Just in case somehow the name is being set by the validator after closing
    m_nameCtrl->SetValidator(wxDefaultValidator);
    event.Skip();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextBibliographyEditor::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextBibliographyEditor::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorShowAllPropertiesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_SHOW_ALL_PROPERTIES
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorShowAllPropertiesClick( wxCommandEvent& event )
{
    if (GetCurrentItem() != -1)
        ShowItem(GetCurrentItem());
}

wxString wxRichTextBibliographyEditorCtrl::OnGetItemText(long item, long column) const
{
    if (!m_db)
        return wxEmptyString;
        
    if (item < (long) m_db->GetBibRefs().GetCount())
    {
        wxRichTextBibRef& ref = m_db->GetBibRefs()[item];

        if (column < (long) m_db->GetTemplate().GetFieldTemplates().GetCount())
        {
            wxString name = m_db->GetTemplate().GetFieldTemplates()[column].GetName();
            wxString value = ref.GetProperty(name);
            return value;
        }
    }
    
    return wxEmptyString;
}

// TODO: needs to change what OnGetItemText returns
void wxRichTextBibliographyEditorCtrl::Sort(int column)
{
}    

IMPLEMENT_CLASS(wxRichTextBibliographyEditorData, wxPropertyEditorData)

wxRichTextBibliographyEditorData::wxRichTextBibliographyEditorData(wxRichTextBibliographyEditor* dialog)
{
    m_dialog = dialog;
}

wxRichTextBibliographyEditorData::~wxRichTextBibliographyEditorData()
{
}

void wxRichTextBibliographyEditorData::Copy(const wxRichTextBibliographyEditorData& data)
{
    m_properties = data.m_properties;
    m_dialog = data.m_dialog;
}

/// Apply the property.
bool wxRichTextBibliographyEditorData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    if (m_dialog && m_dialog->GetCurrentItem() > -1 && !m_dialog->IsReadOnly())
    {
        wxRichTextBibRef& ref = m_dialog->m_db.GetBibRefs()[m_dialog->GetCurrentItem()];
        ref.GetProperties().SetProperty(property->GetName(), property->GetValue());
        m_dialog->m_listCtrl->RefreshItem(m_dialog->GetCurrentItem());
        m_dialog->SetEdited(true);

        if (property->GetName() == wxT("Type"))
        {
            m_dialog->ShowItem(m_dialog->GetCurrentItem());
        }
    }

    return true;
}

/// Can we edit this property?
bool wxRichTextBibliographyEditorData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// Can we edit this property with a detailed editor?
bool wxRichTextBibliographyEditorData::CanEditPropertyDetails(wbProperty* prop)
{
#if 0
    if (m_dialog && m_dialog->m_template->CanEditPropertyDetails(prop))
        return true;
#endif
    return wxPropertyEditorData::CanEditPropertyDetails(prop);
}

/// Edit property details
bool wxRichTextBibliographyEditorData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
#if 0
    if (m_dialog && m_dialog->m_template->EditPropertyDetails(parentWindow, m_properties, prop, oldValue, newValue))
        return true;
#endif
    return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
}

/// The default property
wxString wxRichTextBibliographyEditorData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wxRichTextBibliographyEditorData::Modify()
{
}

/*
 * wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_LISTCTRL
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorListctrlColLeftClick( wxListEvent& event )
{
    int col = event.GetColumn();
    if (col >= 0 && col < (int) m_db.GetTemplate().GetFieldTemplates().GetCount())
    {
        wxRichTextBibFieldTemplate& fieldTempl = m_db.GetTemplate().GetFieldTemplates()[col];
        m_db.SortDatabase(fieldTempl.GetName());            
        RefreshData();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYEDITOR_NAME
 */

void wxRichTextBibliographyEditor::OnRichtextbibliographyeditorNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#endif
    // wxHAVE_RICHTEXT2
