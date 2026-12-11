/////////////////////////////////////////////////////////////////////////////
// Name:        mimetypedbeditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     30/11/2010 12:34:50
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "commandeditor/mimetypedbeditordialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxMimeTypeDbEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMimeTypeDbEditorDialog, wxScrollingDialog )


/*!
 * wxMimeTypeDbEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxMimeTypeDbEditorDialog, wxScrollingDialog )

////@begin wxMimeTypeDbEditorDialog event table entries
    EVT_LISTBOX( ID_MIMETYPEDBEDITORDIALOG_EXTENSIONS, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogExtensionsSelected )
    EVT_BUTTON( ID_MIMETYPEDBEDITORDIALOG_ADD, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogAddClick )
    EVT_BUTTON( ID_MIMETYPEDBEDITORDIALOG_DELETE, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogDeleteClick )
    EVT_UPDATE_UI( ID_MIMETYPEDBEDITORDIALOG_DELETE, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogDeleteUpdate )
    EVT_UPDATE_UI( ID_MIMETYPEDBEDITORDIALOG_MIME_TYPE, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogMimeTypeUpdate )
    EVT_UPDATE_UI( ID_MIMETYPEDBEDITORDIALOG_MEDIA_TYPE, wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogMediaTypeUpdate )
    EVT_BUTTON( wxID_CANCEL, wxMimeTypeDbEditorDialog::OnCancelClick )
////@end wxMimeTypeDbEditorDialog event table entries

END_EVENT_TABLE()


/*!
 * wxMimeTypeDbEditorDialog constructors
 */

wxMimeTypeDbEditorDialog::wxMimeTypeDbEditorDialog()
{
    Init();
}

wxMimeTypeDbEditorDialog::wxMimeTypeDbEditorDialog( wxMimeTypeDB* db, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(db, parent, id, caption, pos, size, style);
}


/*!
 * wxMimeTypeDbEditorDialog creator
 */

bool wxMimeTypeDbEditorDialog::Create( wxMimeTypeDB* db, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_db = db;

////@begin wxMimeTypeDbEditorDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxMimeTypeDbEditorDialog creation
    return true;
}


/*!
 * wxMimeTypeDbEditorDialog destructor
 */

wxMimeTypeDbEditorDialog::~wxMimeTypeDbEditorDialog()
{
////@begin wxMimeTypeDbEditorDialog destruction
////@end wxMimeTypeDbEditorDialog destruction
}


/*!
 * Member initialisation
 */

void wxMimeTypeDbEditorDialog::Init()
{
    m_db = NULL;
    m_ignoreUpdate = false;
    m_currentItem = -1;
    
////@begin wxMimeTypeDbEditorDialog member initialisation
    m_extensionsCtrl = NULL;
    m_mimeTypeCtrl = NULL;
    m_mediaTypeCtrl = NULL;
////@end wxMimeTypeDbEditorDialog member initialisation
}


/*!
 * Control creation for wxMimeTypeDbEditorDialog
 */

void wxMimeTypeDbEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxMimeTypeDbEditorDialog content construction
    wxMimeTypeDbEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Extensions:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer6, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_extensionsCtrlStrings;
    m_extensionsCtrl = new wxListBox( itemDialog1, ID_MIMETYPEDBEDITORDIALOG_EXTENSIONS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, 74)), m_extensionsCtrlStrings, wxLB_SINGLE );
    m_extensionsCtrl->SetHelpText(_("The list of extensions."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        m_extensionsCtrl->SetToolTip(_("The list of extensions."));
    itemBoxSizer6->Add(m_extensionsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer8, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_MIMETYPEDBEDITORDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Adds a new media type."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Adds a new media type."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton1 = new wxButton( itemDialog1, ID_MIMETYPEDBEDITORDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton1->SetHelpText(_("Deletes a media type."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        itemButton1->SetToolTip(_("Deletes a media type."));
    itemBoxSizer8->Add(itemButton1, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer11 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer11, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Media type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_mimeTypeCtrl = new wxTextCtrl( itemDialog1, ID_MIMETYPEDBEDITORDIALOG_MIME_TYPE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_mimeTypeCtrl->SetHelpText(_("The media (MIME) type."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        m_mimeTypeCtrl->SetToolTip(_("The media (MIME) type."));
    itemFlexGridSizer11->Add(m_mimeTypeCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&ategory:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText14, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_mediaTypeCtrlStrings;
    m_mediaTypeCtrlStrings.Add(_("Image"));
    m_mediaTypeCtrlStrings.Add(_("Video"));
    m_mediaTypeCtrlStrings.Add(_("Book"));
    m_mediaTypeCtrlStrings.Add(_("Font"));
    m_mediaTypeCtrlStrings.Add(_("Other"));
    m_mediaTypeCtrl = new wxComboBox( itemDialog1, ID_MIMETYPEDBEDITORDIALOG_MEDIA_TYPE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_mediaTypeCtrlStrings, wxCB_DROPDOWN );
    m_mediaTypeCtrl->SetHelpText(_("The media type."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        m_mediaTypeCtrl->SetToolTip(_("The media type."));
    itemFlexGridSizer11->Add(m_mediaTypeCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer11->AddGrowableCol(1);

    wxStaticLine* itemStaticLine16 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine16, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer17 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer17, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetDefault();
    itemButton18->SetHelpText(_("Closes the dialog."));
    if (wxMimeTypeDbEditorDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Closes the dialog."));
    itemStdDialogButtonSizer17->AddButton(itemButton18);

    itemStdDialogButtonSizer17->Realize();

////@end wxMimeTypeDbEditorDialog content construction

    FillExtensions();

    if (m_db && m_db->GetMimeTypes().GetCount() > 0)
    {
        m_extensionsCtrl->SetSelection(0);
        ShowItem(0);
    }
}


/*!
 * Should we show tooltips?
 */

bool wxMimeTypeDbEditorDialog::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxMimeTypeDbEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxMimeTypeDbEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxMimeTypeDbEditorDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxMimeTypeDbEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxMimeTypeDbEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxMimeTypeDbEditorDialog icon retrieval
}

bool wxMimeTypeDbEditorDialog::TransferDataFromWindow()
{
    int sel = m_currentItem;
    if (sel != wxNOT_FOUND)
    {
        wxMimeTypeItem* item = & m_db->GetMimeTypes()[sel];
        if (item)
        {
            item->SetMimeType(m_mimeTypeCtrl->GetValue());
            item->SetCategory(m_mediaTypeCtrl->GetValue());
        }
    }
    
    return true;
}

bool wxMimeTypeDbEditorDialog::TransferDataToWindow()
{
    return true;
}
    
void wxMimeTypeDbEditorDialog::FillExtensions()
{
    m_ignoreUpdate = true;

    m_extensionsCtrl->Freeze();
    size_t i;
    for (i = 0; i < m_db->GetMimeTypes().GetCount(); i++)
    {
        m_extensionsCtrl->Append(m_db->GetMimeTypes()[i].GetExtension());
    }
    m_extensionsCtrl->Thaw();

    m_ignoreUpdate = false;
}

void wxMimeTypeDbEditorDialog::ShowItem(int idx)
{
    TransferDataFromWindow();

    m_ignoreUpdate = true;
    if (idx == -1)
    {
        m_mimeTypeCtrl->SetValue(wxEmptyString);
        m_mediaTypeCtrl->SetValue(wxEmptyString);
        m_currentItem = -1;
    }
    else
    {
        wxMimeTypeItem* item = & m_db->GetMimeTypes()[idx];
        if (item)
        {
            m_mimeTypeCtrl->SetValue(item->GetMimeType());
            m_mediaTypeCtrl->SetValue(item->GetCategory());
        }

        m_currentItem = idx;
    }
    m_ignoreUpdate = false;
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_MIMETYPEDBEDITORDIALOG_EXTENSIONS
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogExtensionsSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    ShowItem(event.GetSelection());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MIMETYPEDBEDITORDIALOG_ADD
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogAddClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString str = wxGetTextFromUser(_("Extension:"), _("New Extension"), wxEmptyString, this);
    if (!str.IsEmpty())
    {
        wxMimeTypeItem item;
        item.SetExtension(str);
        m_db->AddMimeType(item);
        m_extensionsCtrl->Append(str);

        m_ignoreUpdate = true;
        m_extensionsCtrl->SetSelection(int(m_db->GetMimeTypes().GetCount())-1);
        m_ignoreUpdate = false;

        ShowItem(int(m_db->GetMimeTypes().GetCount())-1);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_MEDIA_TYPE
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogMediaTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != wxNOT_FOUND);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_MIME_TYPE
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogMimeTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != wxNOT_FOUND);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_DELETE
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != wxNOT_FOUND);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxMimeTypeDbEditorDialog::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    
    if (m_db && !m_db->GetFilename().IsEmpty())
        m_db->Save(m_db->GetFilename());
    
    EndModal(wxID_CANCEL);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MIMETYPEDBEDITORDIALOG_DELETE
 */

void wxMimeTypeDbEditorDialog::OnMimetypedbeditordialogDeleteClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentItem != -1)
    {
        wxMimeTypeItem* item = & m_db->GetMimeTypes()[m_currentItem];
        wxString ext = item->GetExtension();
        int ans = wxMessageBox(wxString::Format(_("Delete extension %s?"), ext.c_str()), _("Delete Extension"), wxICON_QUESTION|wxYES_NO, this);
        if (ans == wxYES)
        {
            int oldItem = m_currentItem;
            ShowItem(-1);
            m_db->GetMimeTypes().RemoveAt(oldItem);
            if (m_db->GetMimeTypes().GetCount() > 0)
            {
                m_extensionsCtrl->SetSelection(0);
                ShowItem(0);
            }
        }
    }
}
