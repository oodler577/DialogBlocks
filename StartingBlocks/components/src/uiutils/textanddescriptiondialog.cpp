/////////////////////////////////////////////////////////////////////////////
// Name:        textanddescriptiondialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/03/2010 09:47:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/textanddescriptiondialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxTextAndDescriptionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTextAndDescriptionDialog, wxScrollingDialog )


/*
 * wxTextAndDescriptionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTextAndDescriptionDialog, wxScrollingDialog )

////@begin wxTextAndDescriptionDialog event table entries
////@end wxTextAndDescriptionDialog event table entries

END_EVENT_TABLE()


/*
 * wxTextAndDescriptionDialog constructors
 */

wxTextAndDescriptionDialog::wxTextAndDescriptionDialog()
{
    Init();
}

wxTextAndDescriptionDialog::wxTextAndDescriptionDialog( const wxTextAndDescriptionData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(data, parent, id, caption, pos, size, style);
}


/*
 * wxTextAndDescriptionDialog creator
 */

bool wxTextAndDescriptionDialog::Create( const wxTextAndDescriptionData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = data;

////@begin wxTextAndDescriptionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTextAndDescriptionDialog creation
    return true;
}


/*
 * wxTextAndDescriptionDialog destructor
 */

wxTextAndDescriptionDialog::~wxTextAndDescriptionDialog()
{
////@begin wxTextAndDescriptionDialog destruction
////@end wxTextAndDescriptionDialog destruction
}


/*
 * Member initialisation
 */

void wxTextAndDescriptionDialog::Init()
{
////@begin wxTextAndDescriptionDialog member initialisation
    m_innerSizer = NULL;
    m_nameLabelCtrl = NULL;
    m_nameTextCtrl = NULL;
    m_descriptionLabelCtrl = NULL;
    m_descriptionTextCtrl = NULL;
    m_baseOnSizer = NULL;
    m_baseOnLabelCtrl = NULL;
    m_baseOnComboBox = NULL;
////@end wxTextAndDescriptionDialog member initialisation
}


/*
 * Control creation for wxTextAndDescriptionDialog
 */

void wxTextAndDescriptionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxTextAndDescriptionDialog content construction
    wxTextAndDescriptionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(itemFlexGridSizer4, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(m_nameLabelCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameTextCtrl = new wxTextCtrl( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, -1)), 0 );
    itemFlexGridSizer4->Add(m_nameTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(m_descriptionLabelCtrl, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionTextCtrl = new wxTextCtrl( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, 49)), wxTE_MULTILINE|wxTE_RICH|wxTE_NOHIDESEL );
    itemFlexGridSizer4->Add(m_descriptionTextCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    m_baseOnSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_baseOnSizer, 0, wxALIGN_RIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_baseOnLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Base on:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_baseOnSizer->Add(m_baseOnLabelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_baseOnComboBoxStrings;
    m_baseOnComboBox = new wxComboBox( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, -1)), m_baseOnComboBoxStrings, wxCB_READONLY );
    m_baseOnSizer->Add(m_baseOnComboBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine12 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine12, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer13 = new wxStdDialogButtonSizer;

    m_innerSizer->Add(itemStdDialogButtonSizer13, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemStdDialogButtonSizer13->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer13->AddButton(itemButton15);

    itemStdDialogButtonSizer13->Realize();

    // Set validators
    m_nameLabelCtrl->SetValidator( wxGenericValidator(& m_data.m_nameLabel) );
    m_nameTextCtrl->SetValidator( wxGenericValidator(& m_data.m_nameText) );
    m_descriptionLabelCtrl->SetValidator( wxGenericValidator(& m_data.m_descriptionLabel) );
    m_descriptionTextCtrl->SetValidator( wxGenericValidator(& m_data.m_descriptionText) );
    m_baseOnLabelCtrl->SetValidator( wxGenericValidator(& m_data.m_baseOnLabel) );
    m_baseOnComboBox->SetValidator( wxGenericValidator(& m_data.m_baseOnSelection) );
////@end wxTextAndDescriptionDialog content construction

    if (m_data.m_baseOnChoices.GetCount() > 0)
    {
        m_baseOnComboBox->Append(m_data.m_baseOnChoices);
        if (m_data.m_baseOnSelection.IsEmpty())
            m_data.m_baseOnSelection = m_data.m_baseOnChoices[0];
    }
    else
    {
        m_baseOnComboBox->SetValidator(wxDefaultValidator);
        m_innerSizer->Show(m_baseOnSizer, false);
    }

#if 0
    // BUG as wxTDD_NO_NAME conflicts with other styles
    if (GetWindowStyle() & wxTDD_NO_NAME)
    {
        itemFlexGridSizer4->Show(m_nameLabelCtrl, false);
        itemFlexGridSizer4->Show(m_nameTextCtrl, false);
    }
#endif

    if (GetWindowStyle() & wxTDD_NO_DESCRIPTION)
    {
        itemFlexGridSizer4->Show(m_descriptionLabelCtrl, false);
        itemFlexGridSizer4->Show(m_descriptionTextCtrl, false);
    }

    // Do now so when we do layout, the labels etc. will be in place
    TransferDataToWindow();
}


/*
 * Should we show tooltips?
 */

bool wxTextAndDescriptionDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxTextAndDescriptionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTextAndDescriptionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTextAndDescriptionDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxTextAndDescriptionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTextAndDescriptionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTextAndDescriptionDialog icon retrieval
}

void wxTextAndDescriptionData::Copy(const wxTextAndDescriptionData& data)
{
    m_nameLabel = data.m_nameLabel;
    m_nameText = data.m_nameText;
    m_descriptionLabel = data.m_descriptionLabel;
    m_descriptionText = data.m_descriptionText;
    m_baseOnLabel = data.m_baseOnLabel;
    m_baseOnChoices = data.m_baseOnChoices;
}

void wxTextAndDescriptionData::Init()
{
    m_nameLabel = _("&Name:");
    m_nameText = wxEmptyString;
    m_descriptionLabel = _("&Description:");
    m_descriptionText = wxEmptyString;
    m_baseOnLabel = _("&Base on:");
}

wxString wxGetTextFromUserEnh(const wxString& message, const wxString& caption,
    const wxString& defaultValue, wxWindow* parent, int x, int y, bool centre)
{
    wxTextAndDescriptionData data;
    data.m_nameLabel = message;
    data.m_nameText = defaultValue;

    wxTextAndDescriptionDialog dialog(data, NULL, -1, caption, wxPoint(x, y), wxDefaultSize,
        wxTDD_NO_DESCRIPTION|wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL);
    if (dialog.ShowModal() == wxID_OK)
        return data.m_nameText;
    else
        return wxEmptyString;    
}
