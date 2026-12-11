/////////////////////////////////////////////////////////////////////////////
// Name:        inserturldialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/03/2008 15:39:19
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/filedlg.h"

////@begin includes
////@end includes

#include "richtextutils/inserturldialog.h"
#include "wx/richtext/richtextstyles.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"
#include "epubutils/epub_utils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxInsertURLDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxInsertURLDialog, wxScrollingDialog )


/*!
 * wxInsertURLDialog event table definition
 */

BEGIN_EVENT_TABLE( wxInsertURLDialog, wxScrollingDialog )

////@begin wxInsertURLDialog event table entries
    EVT_BUTTON( ID_INSERTURL_BROWSE, wxInsertURLDialog::OnInserturlBrowseClick )
    EVT_BUTTON( ID_INSERTURL_REMOVE, wxInsertURLDialog::OnInserturlRemoveClick )
    EVT_UPDATE_UI( ID_INSERTURL_REMOVE, wxInsertURLDialog::OnInserturlRemoveUpdate )
    EVT_BUTTON( ID_INSERTURL_OPEN, wxInsertURLDialog::OnInserturlOpenClick )
    EVT_UPDATE_UI( ID_INSERTURL_OPEN, wxInsertURLDialog::OnInserturlOpenUpdate )
    EVT_BUTTON( wxID_OK, wxInsertURLDialog::OnOkClick )
////@end wxInsertURLDialog event table entries

END_EVENT_TABLE()


/*!
 * wxInsertURLDialog constructors
 */

wxInsertURLDialog::wxInsertURLDialog()
{
    Init();
}

wxInsertURLDialog::wxInsertURLDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wcInsertURLDialog creator
 */

bool wxInsertURLDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

    SetExtraStyle(GetExtraStyle()|wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}


/*!
 * wxInsertURLDialog destructor
 */

wxInsertURLDialog::~wxInsertURLDialog()
{
////@begin wxInsertURLDialog destruction
////@end wxInsertURLDialog destruction
}


/*!
 * Member initialisation
 */

void wxInsertURLDialog::Init()
{
    m_sheet = NULL;
    m_characterStyle = wxT("URL");
    m_showLinkStyle = false;
    
////@begin wxInsertURLDialog member initialisation
    m_alwaysUseSelection = false;
    m_innerSizer = NULL;
    m_addressCtrl = NULL;
    m_ariaLabelLabel = NULL;
    m_labelCtrl = NULL;
    m_styleLabel = NULL;
    m_styleSizer = NULL;
    m_styleCtrl = NULL;
#if defined(__NONE__)
    m_roleLabel = NULL;
#endif
#if defined(__NONE)
    m_roleCtrl = NULL;
#endif
    m_buttonSizer = NULL;
    m_removeButton = NULL;
    m_openButton = NULL;
////@end wxInsertURLDialog member initialisation
}


/*!
 * Control creation for wcInsertURLDialog
 */

void wxInsertURLDialog::CreateControls()
{    
////@begin wxInsertURLDialog content construction
    wxInsertURLDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("Type a web address or browse for a file on a local disk."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer1 = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(itemFlexGridSizer1, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText2 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Address:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer1->Add(itemStaticText2, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_addressCtrl = new wxTextCtrl( itemDialog1, ID_INSERTURL_TEXTCTRL, _("http://"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(230, -1)), 0 );
    m_addressCtrl->SetHelpText(_("The web address or file name."));
    if (wxInsertURLDialog::ShowToolTips())
        m_addressCtrl->SetToolTip(_("The web address or file name."));
    itemFlexGridSizer1->Add(m_addressCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_ariaLabelLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("&Label:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer1->Add(m_ariaLabelLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxTextCtrl( itemDialog1, ID_INSERTURL_LABEL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_labelCtrl->SetHelpText(_("An optional ARIA label that replaces the link text for blind users."));
    if (wxInsertURLDialog::ShowToolTips())
        m_labelCtrl->SetToolTip(_("An optional ARIA label that replaces the link text for blind users."));
    itemFlexGridSizer1->Add(m_labelCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_styleLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("&Style to apply:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer1->Add(m_styleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_styleSizer = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer1->Add(m_styleSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_styleCtrlStrings;
    m_styleCtrl = new wxComboBox( itemDialog1, ID_INSERTURL_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(147, -1)), m_styleCtrlStrings, wxCB_READONLY );
    m_styleCtrl->SetHelpText(_("The style to apply to the link."));
    if (wxInsertURLDialog::ShowToolTips())
        m_styleCtrl->SetToolTip(_("The style to apply to the link."));
    m_styleSizer->Add(m_styleCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox7 = new wxCheckBox( itemDialog1, ID_INSERTURL_ALWAYS_USE_STYLE, _("Always &use"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox7->SetValue(false);
    itemCheckBox7->SetHelpText(_("Check to always use this style."));
    if (wxInsertURLDialog::ShowToolTips())
        itemCheckBox7->SetToolTip(_("Check to always use this style."));
    m_styleSizer->Add(itemCheckBox7, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__NONE__)
    m_roleLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("&Role:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer1->Add(m_roleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

#if defined(__NONE)
    wxArrayString m_roleCtrlStrings;
    m_roleCtrl = new wxComboBox( itemDialog1, ID_INSERTURL_ROLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_roleCtrlStrings, wxCB_DROPDOWN );
    m_roleCtrl->SetHelpText(_("An optional ARIA role."));
    if (wxInsertURLDialog::ShowToolTips())
        m_roleCtrl->SetToolTip(_("An optional ARIA role."));
    m_roleCtrl->Enable(false);
    itemFlexGridSizer1->Add(m_roleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    m_innerSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine17 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine17, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton19 = new wxButton( itemDialog1, ID_INSERTURL_BROWSE, _("&Browse for File..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Click to browse for a local file."));
    if (wxInsertURLDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Click to browse for a local file."));
    m_buttonSizer->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_removeButton = new wxButton( itemDialog1, ID_INSERTURL_REMOVE, _("&Remove"), wxDefaultPosition, wxDefaultSize, 0 );
    m_removeButton->SetHelpText(_("Removes the URL."));
    if (wxInsertURLDialog::ShowToolTips())
        m_removeButton->SetToolTip(_("Removes the URL."));
    m_buttonSizer->Add(m_removeButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_openButton = new wxButton( itemDialog1, ID_INSERTURL_OPEN, _("&Open"), wxDefaultPosition, wxDefaultSize, 0 );
    m_openButton->SetHelpText(_("Opens the URL."));
    if (wxInsertURLDialog::ShowToolTips())
        m_openButton->SetToolTip(_("Opens the URL."));
    m_buttonSizer->Add(m_openButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_buttonSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer23 = new wxStdDialogButtonSizer;

    m_buttonSizer->Add(itemStdDialogButtonSizer23, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton24 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton24->SetDefault();
    itemButton24->SetHelpText(_("Confirms your changes."));
    if (wxInsertURLDialog::ShowToolTips())
        itemButton24->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer23->AddButton(itemButton24);

    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Cancels your changes."));
    if (wxInsertURLDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer23->AddButton(itemButton25);

    itemStdDialogButtonSizer23->Realize();

    // Set validators
    m_labelCtrl->SetValidator( wxGenericValidator(& m_ariaLabel) );
    m_styleCtrl->SetValidator( wxGenericValidator(& m_characterStyle) );
    itemCheckBox7->SetValidator( wxGenericValidator(& m_alwaysUseSelection) );
////@end wxInsertURLDialog content construction

    UIUtilities::FixBoldHeadings(this, true);
    
#if USE_LINK_ROLE
    m_roleCtrl->Append(ebEpubGenerator::GetARIARoles());
#endif

    if (!m_initialURL.IsEmpty())
        m_addressCtrl->SetValue(m_initialURL);
        
    if ((GetExtraStyle() & wxEX_INSERT_URL_DIALOG_REMOVE) == 0)
    {
        m_buttonSizer->Show(m_removeButton, false);
    }
    if ((GetExtraStyle() & wxEX_INSERT_URL_DIALOG_OPEN) == 0)
    {
        m_buttonSizer->Show(m_openButton, false);
    }
    if ((GetExtraStyle() & wxEX_INSERT_URL_DIALOG_STYLE) == 0)
    {
        m_innerSizer->Show(m_styleSizer, false);
        m_innerSizer->Show(m_styleLabel, false);
    }
    else
    {
        if (GetStyleSheet())
        {
            wxArrayString characterStyles;
            characterStyles.Add(wxT("(none)"));
            characterStyles.Add(wxT("(existing)"));
            size_t i;
            for (i = 0; i < GetStyleSheet()->GetCharacterStyleCount(); i++)
            {
                wxString style = GetStyleSheet()->GetCharacterStyle(i)->GetName();
                characterStyles.Add(style);
            }
            
            m_styleCtrl->Freeze();
            m_styleCtrl->Append(characterStyles);
            m_styleCtrl->Thaw();
        }
    }
    
    m_addressCtrl->SetFocus();
}

/// Sets the initial URL
void wxInsertURLDialog::SetURL(const wxString& url)
{
    m_initialURL = url;
    if (m_addressCtrl)
        m_addressCtrl->SetValue(url);
}

void wxInsertURLDialog::SetCharacterStyle(const wxString& style)
{
    m_characterStyle = style;
    if (m_characterStyle.IsEmpty())
        m_characterStyle= wxT("(none)");
}

/*!
 * Should we show tooltips?
 */

bool wxInsertURLDialog::ShowToolTips()
{
    return false;
//    return wxGetApp().GetSettings().m_useToolTips;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxInsertURLDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxInsertURLDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxInsertURLDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxInsertURLDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxInsertURLDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxInsertURLDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_BROWSE
 */

void wxInsertURLDialog::OnInserturlBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString filename = m_addressCtrl->GetValue();
    if (!filename.IsEmpty() && (filename.Left(4) == wxT("http") || filename.Left(3) == wxT("www")))
        filename = wxEmptyString;

    // Since we've already established the format, we just have
    // one filter this time.
    wxString filter = wxT("All Files (*.*)|*.*");

    wxFileDialog dialog(this,
                _("Choose File"),
                wxPathOnly(filename),
                wxFileNameFromPath(filename),
                filter,
                wxFD_OPEN|wxFD_FILE_MUST_EXIST);

    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        m_addressCtrl->SetValue(filename);
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_REMOVE
 */

void wxInsertURLDialog::OnInserturlRemoveClick( wxCommandEvent& event )
{
    EndModal(ID_INSERTURL_REMOVE);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_INSERTURL_REMOVE
 */

void wxInsertURLDialog::OnInserturlRemoveUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_INSERTURL_REMOVE in wxInsertURLDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_INSERTURL_REMOVE in wxInsertURLDialog. 
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_OPEN
 */

void wxInsertURLDialog::OnInserturlOpenClick( wxCommandEvent& event )
{
    EndModal(ID_INSERTURL_OPEN);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_INSERTURL_OPEN
 */

void wxInsertURLDialog::OnInserturlOpenUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_INSERTURL_OPEN in wxInsertURLDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_INSERTURL_OPEN in wxInsertURLDialog. 
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxInsertURLDialog::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    if (m_ariaLabel.Find(wxT(';')) != wxNOT_FOUND || m_ariaLabel.Find(wxT(':')) != wxNOT_FOUND)
    {
        wxMessageBox(_("The label cannot contain ':' or ';' characters."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    event.Skip();
}
