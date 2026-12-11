/////////////////////////////////////////////////////////////////////////////
// Name:        epub_custommetadatadialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     20/07/2010 11:16:56
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "epubutils/epub_custommetadatadialog.h"
#include "epubutils/epub_elementeditordialog.h"
#include "uiutils/checklistbox.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * ebCustomMetaDataDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( ebCustomMetaDataDialog, wxDialog )

wxUICustomization* ebCustomMetaDataDialog::sm_uiCustomization = NULL;
long               ebCustomMetaDataDialog::sm_helpId = -1;

/*
 * ebCustomMetaDataDialog event table definition
 */

BEGIN_EVENT_TABLE( ebCustomMetaDataDialog, wxDialog )

////@begin ebCustomMetaDataDialog event table entries
    EVT_LISTBOX( ID_CUSTOMMETADATADIALOG_LISTBOX, ebCustomMetaDataDialog::OnCustommetadatadialogListboxSelected )
    EVT_CHECKLISTBOX( ID_CUSTOMMETADATADIALOG_LISTBOX, ebCustomMetaDataDialog::OnCustommetadatadialogListboxToggled )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_LISTBOX, ebCustomMetaDataDialog::OnCustommetadatadialogListboxUpdate )
    EVT_BUTTON( ID_CUSTOMMETADATADIALOG_ADD, ebCustomMetaDataDialog::OnCustommetadatadialogAddClick )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_ADD, ebCustomMetaDataDialog::OnCustommetadatadialogAddUpdate )
    EVT_BUTTON( ID_CUSTOMMETADATADIALOG_REMOVE, ebCustomMetaDataDialog::OnCustommetadatadialogRemoveClick )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_REMOVE, ebCustomMetaDataDialog::OnCustommetadatadialogRemoveUpdate )
    EVT_TEXT( ID_CUSTOMMETADATADIALOG_TAG_NAME, ebCustomMetaDataDialog::OnCustommetadatadialogTagNameTextUpdated )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_TAG_NAME, ebCustomMetaDataDialog::OnCustommetadatadialogTagNameUpdate )
    EVT_TEXT( ID_CUSTOMMETADATADIALOG_VALUE, ebCustomMetaDataDialog::OnCustommetadatadialogValueTextUpdated )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_VALUE, ebCustomMetaDataDialog::OnCustommetadatadialogValueUpdate )
    EVT_BUTTON( ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT, ebCustomMetaDataDialog::OnCustommetadatadialogEditElementClick )
    EVT_UPDATE_UI( ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT, ebCustomMetaDataDialog::OnCustommetadatadialogEditElementUpdate )
    EVT_BUTTON( wxID_HELP, ebCustomMetaDataDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, ebCustomMetaDataDialog::OnHelpUpdate )
////@end ebCustomMetaDataDialog event table entries

END_EVENT_TABLE()


/*
 * ebCustomMetaDataDialog constructors
 */

ebCustomMetaDataDialog::ebCustomMetaDataDialog()
{
    Init();
}

ebCustomMetaDataDialog::ebCustomMetaDataDialog( ebBasicInfo* info, const ebElementArray& metaData, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(info, metaData, parent, id, caption, pos, size, style);
}


/*
 * ebCustomMetaDataDialog creator
 */

bool ebCustomMetaDataDialog::Create( ebBasicInfo* info, const ebElementArray& metaData, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_metaData = metaData;
    m_info = info;
    
////@begin ebCustomMetaDataDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end ebCustomMetaDataDialog creation
    return true;
}


/*
 * ebCustomMetaDataDialog destructor
 */

ebCustomMetaDataDialog::~ebCustomMetaDataDialog()
{
////@begin ebCustomMetaDataDialog destruction
////@end ebCustomMetaDataDialog destruction
}


/*
 * Member initialisation
 */

void ebCustomMetaDataDialog::Init()
{
    m_disableUpdates = false;
    m_currentTag = -1;
    m_info = NULL;
    m_isReadOnly = false;

////@begin ebCustomMetaDataDialog member initialisation
    m_listBox = NULL;
    m_tagNameCtrl = NULL;
    m_valueCtrl = NULL;
////@end ebCustomMetaDataDialog member initialisation
}


/*
 * Control creation for ebCustomMetaDataDialog
 */

void ebCustomMetaDataDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin ebCustomMetaDataDialog content construction
    ebCustomMetaDataDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Custom &metadata:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer6, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_listBoxStrings;
    m_listBox = new wxCheckListBoxEx( itemDialog1, ID_CUSTOMMETADATADIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(147, 98)), m_listBoxStrings, wxLB_SINGLE );
    m_listBox->SetHelpText(_("The custom metadata items."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        m_listBox->SetToolTip(_("The custom metadata items."));
    itemBoxSizer6->Add(m_listBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_CUSTOMMETADATADIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Add a new metadata item."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Add a new metadata item."));
    itemBoxSizer8->Add(itemButton9, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_CUSTOMMETADATADIALOG_REMOVE, _("&Remove"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Remove the selected metadata item."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Remove the selected metadata item."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer11, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer11->Add(itemBoxSizer12, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Tag name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer12->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tagNameCtrl = new wxTextCtrl( itemDialog1, ID_CUSTOMMETADATADIALOG_TAG_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_tagNameCtrl->SetHelpText(_("The XML tag name."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        m_tagNameCtrl->SetToolTip(_("The XML tag name."));
    itemBoxSizer12->Add(m_tagNameCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("Val&ue:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_valueCtrl = new wxTextCtrl( itemDialog1, ID_CUSTOMMETADATADIALOG_VALUE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_valueCtrl->SetHelpText(_("The default item value."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        m_valueCtrl->SetToolTip(_("The default item value."));
    itemBoxSizer16->Add(m_valueCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton18 = new wxButton( itemDialog1, ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton18->SetHelpText(_("Edit the item properties."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Edit the item properties."));
    itemBoxSizer16->Add(itemButton18, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine19 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine19, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer20 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer20, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Confirms your edits."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Confirms your edits."));
    itemStdDialogButtonSizer20->AddButton(itemButton21);

    wxButton* itemButton22 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Cancels any edits."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Cancels any edits."));
    itemStdDialogButtonSizer20->AddButton(itemButton22);

    wxButton* itemButton23 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton23->SetHelpText(_("Shows help on this dialog."));
    if (ebCustomMetaDataDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer20->AddButton(itemButton23);

    itemStdDialogButtonSizer20->Realize();

////@end ebCustomMetaDataDialog content construction

    PopulateTagList(-1);
}


/*
 * Should we show tooltips?
 */

bool ebCustomMetaDataDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap ebCustomMetaDataDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin ebCustomMetaDataDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end ebCustomMetaDataDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon ebCustomMetaDataDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin ebCustomMetaDataDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end ebCustomMetaDataDialog icon retrieval
}

/// Shows the given tag
void ebCustomMetaDataDialog::ShowTag(int idx)
{
    m_disableUpdates = true;
    if (idx != -1)
    {
        m_tagNameCtrl->ChangeValue(m_metaData[idx].GetName());
        m_valueCtrl->ChangeValue(m_metaData[idx].GetDefaultValue());
        
        m_currentTag = idx;
    }
    else
    {
        m_tagNameCtrl->ChangeValue(wxEmptyString);
        m_valueCtrl->ChangeValue(wxEmptyString);

        m_currentTag = -1;
    }
    
    m_disableUpdates = false;
}
    
/// Populates the tag list
void ebCustomMetaDataDialog::PopulateTagList(int sel)
{
    m_disableUpdates = true;
    m_listBox->Clear();
    size_t i;
    for (i = 0; i < m_metaData.GetCount(); i++)
    {
        const ebElement& element = m_metaData[i];
        m_listBox->Append(element.GetDisplayName());
        m_listBox->Check(i, element.IsEnabled());
    }
    
    if (sel != -1)
    {
        m_listBox->SetSelection(sel);
        ShowTag(sel);
    }
    else if (m_metaData.GetCount() > 0)
    {
        m_listBox->SetSelection(0);
        ShowTag(0);
    }
    
    m_disableUpdates = false;
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void ebCustomMetaDataDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void ebCustomMetaDataDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogListboxSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    ShowTag(event.GetSelection());
}


/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogListboxToggled( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    if (m_currentTag != -1)
    {
        if (!IsReadOnly())
            m_metaData[m_currentTag].Enable(event.IsChecked());
        else
        {
            m_disableUpdates = true;
            
            m_listBox->Check(m_currentTag, m_metaData[m_currentTag].IsEnabled());

            m_disableUpdates = false;
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogListboxUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_ADD
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogAddClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString displayName = wxGetTextFromUser(_("Enter a new meta data name, such as Title"), _("New Meta Data"), wxEmptyString,
        this);
    if (!displayName.IsEmpty())
    {
        ebElement element;
        element.SetDisplayName(displayName);
        
        wxString name = /* wxString(wxT("dc:")) + */ displayName.Lower();
        name.Replace(wxT(" "), wxT("-"));
        
        element.SetName(name);
        
        m_metaData.Add(element);
        
        m_disableUpdates = true;
        m_listBox->Append(displayName);

        int metaDataCount = (int) m_metaData.GetCount();
        int idx = metaDataCount - 1;

        m_listBox->Check(idx, element.IsEnabled());

        ShowTag(idx);
        
        m_disableUpdates = false;
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_REMOVE
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogRemoveClick( wxCommandEvent& event )
{
    int idx = m_currentTag;
    ShowTag(-1);
    
    m_disableUpdates = true;
    
    m_metaData.RemoveAt(idx);
    m_listBox->Delete(idx);
    
    if (m_metaData.GetCount() > 0)
    {
        m_listBox->SetSelection(0);
        ShowTag(0);
    }
    
    m_disableUpdates = false;
}


/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_REMOVE
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogRemoveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentTag != -1);
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOMMETADATADIALOG_TAG_NAME
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogTagNameTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_disableUpdates)
        return;

    if (m_currentTag != -1)
    {
        m_metaData[m_currentTag].SetName(m_tagNameCtrl->GetValue());
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_TAG_NAME
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogTagNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentTag != -1);
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOMMETADATADIALOG_VALUE
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogValueTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_disableUpdates)
        return;
        
    if (m_currentTag != -1)
    {
        m_metaData[m_currentTag].SetDefaultValue(m_valueCtrl->GetValue());
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_VALUE
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogValueUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentTag != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogEditElementClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentTag != -1)
    {
        const ebElement& element = m_metaData[m_currentTag];
        
        ebElementEditorDialog dialog( m_info, element, this);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            m_metaData[m_currentTag] = dialog.GetElement();
            
            m_disableUpdates = true;
            m_valueCtrl->ChangeValue(m_metaData[m_currentTag].GetDefaultValue());
            m_disableUpdates = false;
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogEditElementUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentTag != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_ADD
 */

void ebCustomMetaDataDialog::OnCustommetadatadialogAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

