/////////////////////////////////////////////////////////////////////////////
// Name:        tageditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2011 10:47:31
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/tageditordialog.h"
#include "uiutils/tagtypeeditordialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxTagEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTagEditorDialog, wxDialog )


/*
 * wxTagEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTagEditorDialog, wxDialog )

////@begin wxTagEditorDialog event table entries
    EVT_LISTBOX_DCLICK( ID_TAGEDITOR_AVAILABLE_TAGS, wxTagEditorDialog::OnTageditorAvailableTagsDoubleClicked )
    EVT_BUTTON( ID_TAGEDITOR_EDIT_TYPE, wxTagEditorDialog::OnTageditorEditTypeClick )
    EVT_UPDATE_UI( ID_TAGEDITOR_EDIT_TYPE, wxTagEditorDialog::OnTageditorEditTypeUpdate )
    EVT_BUTTON( ID_TAGEDITOR_NEW_TYPE, wxTagEditorDialog::OnTageditorNewTypeClick )
    EVT_BUTTON( ID_TAGEDITOR_DELETE_TAG, wxTagEditorDialog::OnTageditorDeleteTagClick )
    EVT_UPDATE_UI( ID_TAGEDITOR_DELETE_TAG, wxTagEditorDialog::OnTageditorDeleteTagUpdate )
    EVT_BUTTON( ID_TAGEDITOR_ADD_TO_DOCUMENT, wxTagEditorDialog::OnTageditorAddToDocumentClick )
    EVT_UPDATE_UI( ID_TAGEDITOR_ADD_TO_DOCUMENT, wxTagEditorDialog::OnTageditorAddToDocumentUpdate )
    EVT_BUTTON( ID_TAGEDITOR_REMOVE_FROM_DOCUMENT, wxTagEditorDialog::OnTageditorRemoveFromDocumentClick )
    EVT_UPDATE_UI( ID_TAGEDITOR_REMOVE_FROM_DOCUMENT, wxTagEditorDialog::OnTageditorRemoveFromDocumentUpdate )
    EVT_LISTBOX_DCLICK( ID_TAGEDITOR_DOCUMENT_TAG_LISTBOX, wxTagEditorDialog::OnTageditorDocumentTagListboxDoubleClicked )
////@end wxTagEditorDialog event table entries

END_EVENT_TABLE()


/*
 * wxTagEditorDialog constructors
 */

wxTagEditorDialog::wxTagEditorDialog()
{
    Init();
}

wxTagEditorDialog::wxTagEditorDialog( const wxArrayString& tags, wxTagManager* manager, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(tags, manager, parent, id, caption, pos, size, style);
}


/*
 * wxTagEditorDialog creator
 */

bool wxTagEditorDialog::Create( const wxArrayString& tags, wxTagManager* manager, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_tagManager = manager;
    m_tags = tags;
    
////@begin wxTagEditorDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTagEditorDialog creation
    return true;
}


/*
 * wxTagEditorDialog destructor
 */

wxTagEditorDialog::~wxTagEditorDialog()
{
////@begin wxTagEditorDialog destruction
////@end wxTagEditorDialog destruction
}


/*
 * Member initialisation
 */

void wxTagEditorDialog::Init()
{
    m_tagManager = NULL;
    m_tagTypesModified = false;

////@begin wxTagEditorDialog member initialisation
    m_tagTypesListBox = NULL;
    m_documentTagListBox = NULL;
////@end wxTagEditorDialog member initialisation
}


/*
 * Control creation for wxTagEditorDialog
 */

void wxTagEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxTagEditorDialog content construction
    wxTagEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Available tags:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer5->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_tagTypesListBoxStrings;
    m_tagTypesListBox = new wxListBox( itemDialog1, ID_TAGEDITOR_AVAILABLE_TAGS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, 92)), m_tagTypesListBoxStrings, wxLB_SINGLE );
    m_tagTypesListBox->SetHelpText(_("The available tags."));
    if (wxTagEditorDialog::ShowToolTips())
        m_tagTypesListBox->SetToolTip(_("The available tags."));
    itemBoxSizer5->Add(m_tagTypesListBox, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer8, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_TAGEDITOR_EDIT_TYPE, _("&Edit"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton9->SetHelpText(_("Edits the selected tag's properties."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Edits the selected tag's properties."));
    itemBoxSizer8->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_TAGEDITOR_NEW_TYPE, _("&New"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton10->SetHelpText(_("Creates a new tag."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Creates a new tag."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_TAGEDITOR_DELETE_TAG, _("&Delete"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton11->SetHelpText(_("Deletes the selected tag."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Deletes the selected tag."));
    itemBoxSizer8->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer12, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_TAGEDITOR_ADD_TO_DOCUMENT, _(">>"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton13->SetHelpText(_("Adds the selected tag to the document."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Adds the selected tag to the document."));
    itemBoxSizer12->Add(itemButton13, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemDialog1, ID_TAGEDITOR_REMOVE_FROM_DOCUMENT, _("<<"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton14->SetHelpText(_("Removes the selected tag from the document tags."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Removes the selected tag from the document tags."));
    itemBoxSizer12->Add(itemButton14, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer15, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemDialog1, wxID_STATIC, _("Current document &tags:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer15->Add(itemStaticText16, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_documentTagListBoxStrings;
    m_documentTagListBox = new wxListBox( itemDialog1, ID_TAGEDITOR_DOCUMENT_TAG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, 92)), m_documentTagListBoxStrings, wxLB_SINGLE );
    itemBoxSizer15->Add(m_documentTagListBox, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine18 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine18, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer19 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer19, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetDefault();
    itemButton20->SetHelpText(_("Confirms your document tag edits."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Confirms your document tag edits."));
    itemStdDialogButtonSizer19->AddButton(itemButton20);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Cancels your document tag edits."));
    if (wxTagEditorDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Cancels your document tag edits."));
    itemStdDialogButtonSizer19->AddButton(itemButton21);

    itemStdDialogButtonSizer19->Realize();

////@end wxTagEditorDialog content construction
}


/*
 * Should we show tooltips?
 */

bool wxTagEditorDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxTagEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTagEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTagEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxTagEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTagEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTagEditorDialog icon retrieval
}

bool wxTagEditorDialog::TransferDataToWindow()
{
    FillTagTypes();
    FillDocumentTags();
    
    wxDialog::TransferDataToWindow();
    
    return true;
}

bool wxTagEditorDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    return true;
}

void wxTagEditorDialog::FillTagTypes()
{
    wxASSERT(m_tagManager != NULL);
    if (!m_tagManager)
        return;
        
    m_tagManager->Sort();
    m_tagTypesListBox->Clear();
    size_t i;
    for (i = 0; i < m_tagManager->GetTagTypes().GetCount(); i++)
    {
        m_tagTypesListBox->Append(m_tagManager->GetTagTypes()[i].GetName());
    }
}

void wxTagEditorDialog::FillDocumentTags()
{
    m_documentTagListBox->Clear();
    m_tags.Sort();
    m_documentTagListBox->Append(m_tags);
}


/*
 * wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_TAGEDITOR_AVAILABLE_TAGS
 */

void wxTagEditorDialog::OnTageditorAvailableTagsDoubleClicked( wxCommandEvent& event )
{
    OnTageditorAddToDocumentClick(event);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_EDIT_TYPE
 */

void wxTagEditorDialog::OnTageditorEditTypeClick( wxCommandEvent& event )
{
    wxString name = m_tagTypesListBox->GetStringSelection();
    int selIdx = m_tagTypesListBox->GetSelection();
    if (!name.IsEmpty())
    {
        int idx = m_tagManager->FindTagType(name);
        if (idx != -1)
        {
            wxTagType& tagType = m_tagManager->GetTagTypes()[idx];
            
            wxTagTypeEditorDialog dialog(this);
            dialog.SetColour(tagType.GetColour());
            dialog.SetName(name);
            dialog.SetDescription(tagType.GetDescription());
            
            if (dialog.ShowModal() == wxID_OK)
            {
                wxString newName = dialog.GetName();
                wxString newDescr = dialog.GetDescription();
                wxColour newColour = dialog.GetColour();
                
                if (name != newName)
                {
                    if (m_tagManager->FindTagType(newName) != wxNOT_FOUND)
                    {
                        wxMessageBox(_("Sorry, this name was already taken."), _("Edit Tag"), wxOK|wxICON_EXCLAMATION, this);
                        return;
                    }
                    else
                    {
                        m_tagTypesListBox->SetString(selIdx, newName);
                        tagType.SetName(newName);

                        m_tagTypesModified = true;
                    }
                }

                if (tagType.GetDescription() != newDescr)
                {
                    tagType.SetDescription(newDescr);
                    m_tagTypesModified = true;
                }

                if (tagType.GetColour() != newColour)
                {
                    tagType.SetColour(newColour);
                    m_tagTypesModified = true;
                }
            }
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_EDIT_TYPE
 */

void wxTagEditorDialog::OnTageditorEditTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_tagTypesListBox->GetSelection() != wxNOT_FOUND);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_NEW_TYPE
 */

void wxTagEditorDialog::OnTageditorNewTypeClick( wxCommandEvent& WXUNUSED(event) )
{
    wxTagTypeEditorDialog dialog(this);
    wxColour colour(*wxWHITE);
    dialog.SetColour(colour);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString name = dialog.GetName();
        wxString descr = dialog.GetDescription();
        colour = dialog.GetColour();

        if (m_tagManager->FindTagType(name) != wxNOT_FOUND)
        {
            wxMessageBox(_("Sorry, this name was already taken."), _("New Tag"), wxOK|wxICON_EXCLAMATION, this);
            return;
        }

        wxTagType tag(name, colour, descr);
        m_tagManager->AddTagType(tag);
        m_tagTypesListBox->Append(name);
        m_tagTypesListBox->SetSelection(m_tagTypesListBox->GetCount()-1);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_DELETE_TAG
 */

void wxTagEditorDialog::OnTageditorDeleteTagClick( wxCommandEvent& event )
{
    wxString sel = m_tagTypesListBox->GetStringSelection();
    if (!sel.IsEmpty())
    {
        int ans = wxMessageBox(wxString::Format(_("Delete tag %s?"), sel.c_str()), _("Delete Tag"), wxYES_NO|wxICON_QUESTION, this);
        if (ans == wxYES)
        {
            int idx = m_tagTypesListBox->GetSelection();
            m_tagTypesListBox->Delete(idx);
            m_tagManager->RemoveTagType(sel);
            m_tagTypesModified = true;
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_DELETE_TAG
 */

void wxTagEditorDialog::OnTageditorDeleteTagUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_tagTypesListBox->GetSelection() != wxNOT_FOUND);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_ADD_TO_DOCUMENT
 */

void wxTagEditorDialog::OnTageditorAddToDocumentClick( wxCommandEvent& event )
{
    wxString sel = m_tagTypesListBox->GetStringSelection();
    if (!sel.IsEmpty() && m_tags.Index(sel) == wxNOT_FOUND)
    {
        m_tags.Add(sel);
        m_documentTagListBox->Append(sel);
        m_documentTagListBox->SetSelection(m_documentTagListBox->GetCount()-1);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_ADD_TO_DOCUMENT
 */

void wxTagEditorDialog::OnTageditorAddToDocumentUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_tagTypesListBox->GetSelection() != wxNOT_FOUND);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_REMOVE_FROM_DOCUMENT
 */

void wxTagEditorDialog::OnTageditorRemoveFromDocumentClick( wxCommandEvent& event )
{
    wxString sel = m_documentTagListBox->GetStringSelection();
    if (!sel.IsEmpty())
    {
        m_tags.Remove(sel);
        int idx = m_documentTagListBox->GetSelection();
        m_documentTagListBox->Delete(idx);
        
        int typesIdx = m_tagTypesListBox->FindString(sel);
        if (typesIdx != wxNOT_FOUND)
            m_tagTypesListBox->SetSelection(typesIdx);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_REMOVE_FROM_DOCUMENT
 */

void wxTagEditorDialog::OnTageditorRemoveFromDocumentUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_documentTagListBox->GetSelection() != wxNOT_FOUND);
}

/*
 * wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_TAGEDITOR_DOCUMENT_TAG_LISTBOX
 */

void wxTagEditorDialog::OnTageditorDocumentTagListboxDoubleClicked( wxCommandEvent& event )
{
    OnTageditorRemoveFromDocumentClick(event);
}

