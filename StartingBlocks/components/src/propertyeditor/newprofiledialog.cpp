/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/newprofiledialog.cpp
// Purpose:     A dialog for creating a new or cloned profile.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-12
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "propertyeditor/newprofiledialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxNewProfileDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxNewProfileDialog, wxDialog )


/*
 * wxNewProfileDialog event table definition
 */

BEGIN_EVENT_TABLE( wxNewProfileDialog, wxDialog )

////@begin wxNewProfileDialog event table entries
    EVT_UPDATE_UI( ID_NEWPROFILEDIALOG_FORMAT_COMBO, wxNewProfileDialog::OnNewprofiledialogFormatComboUpdate )
    EVT_UPDATE_UI( ID_NEWPROFILEDIALOG_EXISTING_COMBO, wxNewProfileDialog::OnNewprofiledialogExistingComboUpdate )
    EVT_BUTTON( wxID_OK, wxNewProfileDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxNewProfileDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxNewProfileDialog::OnHelpUpdate )
////@end wxNewProfileDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxNewProfileDialog::sm_uiCustomization = NULL;
long               wxNewProfileDialog::sm_helpId = -1;

/*
 * wxNewProfileDialog constructors
 */

wxNewProfileDialog::wxNewProfileDialog()
{
    Init();
}

wxNewProfileDialog::wxNewProfileDialog( const wxNewProfileData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(data, parent, id, caption, pos, size, style);
}


/*
 * wxTextAndDescriptionDialog creator
 */

bool wxNewProfileDialog::Create( const wxNewProfileData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = data;

////@begin wxNewProfileDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxNewProfileDialog creation
    return true;
}

/*
 * wxNewProfileDialog destructor
 */

wxNewProfileDialog::~wxNewProfileDialog()
{
////@begin wxNewProfileDialog destruction
////@end wxNewProfileDialog destruction
}

/*
 * Member initialisation
 */

void wxNewProfileDialog::Init()
{
////@begin wxNewProfileDialog member initialisation
    m_innerSizer = NULL;
    m_nameLabelCtrl = NULL;
    m_nameTextCtrl = NULL;
    m_descriptionLabelCtrl = NULL;
    m_descriptionTextCtrl = NULL;
    m_useFormatCtrl = NULL;
    m_formatComboBox = NULL;
    m_useExistingCtrl = NULL;
    m_baseOnComboBox = NULL;
////@end wxNewProfileDialog member initialisation
}


/*
 * Control creation for wxTextAndDescriptionDialog
 */

void wxNewProfileDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxNewProfileDialog content construction
    wxNewProfileDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(itemFlexGridSizer4, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(m_nameLabelCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameTextCtrl = new wxTextCtrl( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(233, -1)), 0 );
    itemFlexGridSizer4->Add(m_nameTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(m_descriptionLabelCtrl, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionTextCtrl = new wxTextCtrl( itemDialog1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(233, 49)), wxTE_MULTILINE|wxTE_RICH );
    itemFlexGridSizer4->Add(m_descriptionTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer4->Add(itemBoxSizer12, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_useFormatCtrl = new wxRadioButton( itemDialog1, ID_NEWPROFILEDIALOG_DEFAULTS, _("&Initialise with defaults for this format:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_useFormatCtrl->SetValue(true);
    itemBoxSizer12->Add(m_useFormatCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer12->Add(itemBoxSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer14->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_formatComboBoxStrings;
    m_formatComboBox = new wxComboBox( itemDialog1, ID_NEWPROFILEDIALOG_FORMAT_COMBO, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), m_formatComboBoxStrings, wxCB_READONLY );
    itemBoxSizer14->Add(m_formatComboBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_useExistingCtrl = new wxRadioButton( itemDialog1, ID_NEWPROFILEDIALOG_EXISTING, _("&Base on existing profile:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useExistingCtrl->SetValue(false);
    itemBoxSizer12->Add(m_useExistingCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer12->Add(itemBoxSizer18, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer18->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_baseOnComboBoxStrings;
    m_baseOnComboBox = new wxComboBox( itemDialog1, ID_NEWPROFILEDIALOG_EXISTING_COMBO, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), m_baseOnComboBoxStrings, wxCB_READONLY );
    itemBoxSizer18->Add(m_baseOnComboBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    wxStaticLine* itemStaticLine21 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine21, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer22 = new wxStdDialogButtonSizer;

    m_innerSizer->Add(itemStdDialogButtonSizer22, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton23 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton23->SetDefault();
    itemButton23->SetHelpText(_("Confirms your choices."));
    if (wxNewProfileDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Confirms your choices."));
    itemStdDialogButtonSizer22->AddButton(itemButton23);

    wxButton* itemButton24 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton24->SetHelpText(_("Cancels this operation."));
    if (wxNewProfileDialog::ShowToolTips())
        itemButton24->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer22->AddButton(itemButton24);

    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Show help on this dialog."));
    if (wxNewProfileDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Show help on this dialog."));
    itemStdDialogButtonSizer22->AddButton(itemButton25);

    itemStdDialogButtonSizer22->Realize();

    // Set validators
    m_nameTextCtrl->SetValidator( wxGenericValidator(& m_data.m_nameText) );
    m_descriptionTextCtrl->SetValidator( wxGenericValidator(& m_data.m_descriptionText) );
    m_useFormatCtrl->SetValidator( wxGenericValidator(& m_data.m_useFormat) );
    m_formatComboBox->SetValidator( wxGenericValidator(& m_data.m_formatSelection) );
    m_useExistingCtrl->SetValidator( wxGenericValidator(& m_data.m_useExisting) );
    m_baseOnComboBox->SetValidator( wxGenericValidator(& m_data.m_baseOnSelection) );
////@end wxNewProfileDialog content construction

    if (m_data.m_baseOnChoices.GetCount() > 0)
    {
        m_baseOnComboBox->Append(m_data.m_baseOnChoices);
        if (m_data.m_baseOnSelection.IsEmpty())
            m_data.m_baseOnSelection = m_data.m_baseOnChoices[0];
    }
    
    if (m_data.m_formats.GetCount() > 0)
    {
        m_formatComboBox->Append(m_data.m_formats);
        if (m_data.m_formatSelection.IsEmpty())
            m_data.m_formatSelection = m_data.m_formats[0];
    }
    else
    {
        m_formatComboBox->Show(false);
        m_useFormatCtrl->SetLabel(_("&Use defaults"));
    }

    // Do now so when we do layout, the labels etc. will be in place
    TransferDataToWindow();
}

/*
 * Should we show tooltips?
 */

bool wxNewProfileDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxNewProfileDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxNewProfileDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxNewProfileDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxNewProfileDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxNewProfileDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxNewProfileDialog icon retrieval
}

void wxNewProfileData::Copy(const wxNewProfileData& data)
{
    m_nameText = data.m_nameText;
    m_descriptionText = data.m_descriptionText;
    m_baseOnChoices = data.m_baseOnChoices;
    m_formats = data.m_formats;
    m_baseOnSelection = data.m_baseOnSelection;
    m_formatSelection = data.m_formatSelection;
    m_useExisting = data.m_useExisting;
    m_useFormat = data.m_useFormat;
}

void wxNewProfileData::Init()
{
    m_nameText = wxEmptyString;
    m_descriptionText = wxEmptyString;
    m_useExisting = false;
    m_useFormat = true;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxNewProfileDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxNewProfileDialog::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    
    if (m_data.m_nameText.IsEmpty())
    {
        wxMessageBox(_("Please enter a name."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        return;
    }

    if (m_data.m_baseOnChoices.Index(m_data.m_nameText) != wxNOT_FOUND)
    {
        wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        return;
    }
    
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_NEWCONFIGURATIONDIALOG_FORMATCOMBO
 */

void wxNewProfileDialog::OnNewprofiledialogFormatComboUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_useFormatCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_NEWCONFIGURATION_EXISTING_COMBO
 */

void wxNewProfileDialog::OnNewprofiledialogExistingComboUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_useExistingCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxNewProfileDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

