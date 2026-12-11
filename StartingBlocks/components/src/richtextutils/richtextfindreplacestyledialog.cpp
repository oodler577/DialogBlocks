/////////////////////////////////////////////////////////////////////////////
// Name:        richtextfindreplacestyledialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     25/11/2010 16:42:59
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtextfindreplacestyledialog.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextFindReplaceStyleDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextFindReplaceStyleDialog, wxDialog )


/*
 * wxRichTextFindReplaceStyleDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextFindReplaceStyleDialog, wxDialog )

////@begin wxRichTextFindReplaceStyleDialog event table entries
    EVT_RADIOBUTTON( ID_RICHTEXTFINDREPLACESTYLE_PARA_STYLES, wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleParaStylesSelected )
    EVT_RADIOBUTTON( ID_RICHTEXTFINDREPLACESTYLE_CHAR_STYLES, wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleCharStylesSelected )
    EVT_CHECKBOX( ID_RICHTEXTFINDREPLACESTYLE_ONLY_USED_STYLES_CHECKBOX, wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleOnlyUsedStylesCheckboxClick )
    EVT_BUTTON( wxID_FIND, wxRichTextFindReplaceStyleDialog::OnFindClick )
    EVT_UPDATE_UI( wxID_FIND, wxRichTextFindReplaceStyleDialog::OnFindUpdate )
    EVT_BUTTON( wxID_REPLACE, wxRichTextFindReplaceStyleDialog::OnReplaceClick )
    EVT_UPDATE_UI( wxID_REPLACE, wxRichTextFindReplaceStyleDialog::OnReplaceUpdate )
    EVT_BUTTON( wxID_REPLACE_ALL, wxRichTextFindReplaceStyleDialog::OnReplaceAllClick )
    EVT_UPDATE_UI( wxID_REPLACE_ALL, wxRichTextFindReplaceStyleDialog::OnReplaceAllUpdate )
    EVT_BUTTON( wxID_CANCEL, wxRichTextFindReplaceStyleDialog::OnCancelClick )
    EVT_BUTTON( wxID_HELP, wxRichTextFindReplaceStyleDialog::OnHelpClick )
////@end wxRichTextFindReplaceStyleDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextFindReplaceStyleDialog::sm_uiCustomization = NULL;
long               wxRichTextFindReplaceStyleDialog::sm_helpId = -1;
wxRichTextFindReplaceStyleDialog::wxRichTextFindReplaceStyleType  wxRichTextFindReplaceStyleDialog::sm_persistentStyleType = wxRichTextFindReplaceStyleDialog::wxRichTextFindReplace_ParagraphStyles;

/*
 * wxRichTextFindReplaceStyleDialog constructors
 */

wxRichTextFindReplaceStyleDialog::wxRichTextFindReplaceStyleDialog()
{
    Init();
}

wxRichTextFindReplaceStyleDialog::wxRichTextFindReplaceStyleDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextFindReplaceStyle creator
 */

bool wxRichTextFindReplaceStyleDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextFindReplaceStyleDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextFindReplaceStyleDialog creation
    return true;
}


/*
 * wxRichTextFindReplaceStyleDialog destructor
 */

wxRichTextFindReplaceStyleDialog::~wxRichTextFindReplaceStyleDialog()
{
    sm_persistentStyleType = m_styleType;

////@begin wxRichTextFindReplaceStyleDialog destruction
////@end wxRichTextFindReplaceStyleDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextFindReplaceStyleDialog::Init()
{
    m_styleType = sm_persistentStyleType;
    m_ignoreUpdates = false;
    m_readOnly = false;
    
////@begin wxRichTextFindReplaceStyleDialog member initialisation
    m_parentSizer = NULL;
    m_findComboBox = NULL;
    m_replaceComboBox = NULL;
    m_paraStyleCtrl = NULL;
    m_charStyleCtrl = NULL;
    m_onlyShowUsedStyles = NULL;
    m_currentStyleMsg = NULL;
    m_foundMsg = NULL;
    m_buttonParentSizer = NULL;
    m_helpButton = NULL;
////@end wxRichTextFindReplaceStyleDialog member initialisation
}


/*
 * Control creation for wxRichTextFindReplaceStyle
 */

void wxRichTextFindReplaceStyleDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextFindReplaceStyleDialog content construction
    wxRichTextFindReplaceStyleDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(m_parentSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(0, 2, 0, 0);
    m_parentSizer->Add(itemFlexGridSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Find &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_findComboBoxStrings;
    m_findComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTFINDREPLACESTYLE_FIND_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, -1)), m_findComboBoxStrings, wxCB_DROPDOWN );
    m_findComboBox->SetHelpText(_("The style to find. Use * to match arbitrary text."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_findComboBox->SetToolTip(_("The style to find. Use * to match arbitrary text."));
    itemFlexGridSizer6->Add(m_findComboBox, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("Replace &with:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_replaceComboBoxStrings;
    m_replaceComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTFINDREPLACESTYLE_REPLACE_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(187, -1)), m_replaceComboBoxStrings, wxCB_DROPDOWN );
    m_replaceComboBox->SetHelpText(_("The replacement style."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_replaceComboBox->SetToolTip(_("The replacement style."));
    itemFlexGridSizer6->Add(m_replaceComboBox, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer6->AddGrowableCol(1);

    m_parentSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer12, 0, wxALIGN_LEFT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_paraStyleCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTFINDREPLACESTYLE_PARA_STYLES, _("&Paragraph styles"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_paraStyleCtrl->SetValue(false);
    m_paraStyleCtrl->SetHelpText(_("Search for paragraph styles."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_paraStyleCtrl->SetToolTip(_("Search for paragraph styles."));
    itemBoxSizer12->Add(m_paraStyleCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_charStyleCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTFINDREPLACESTYLE_CHAR_STYLES, _("&Character styles"), wxDefaultPosition, wxDefaultSize, 0 );
    m_charStyleCtrl->SetValue(false);
    m_charStyleCtrl->SetHelpText(_("Search for character styles."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_charStyleCtrl->SetToolTip(_("Search for character styles."));
    itemBoxSizer12->Add(m_charStyleCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_onlyShowUsedStyles = new wxCheckBox( itemDialog1, ID_RICHTEXTFINDREPLACESTYLE_ONLY_USED_STYLES_CHECKBOX, _("&Only show used styles"), wxDefaultPosition, wxDefaultSize, 0 );
    m_onlyShowUsedStyles->SetValue(false);
    m_onlyShowUsedStyles->SetHelpText(_("Lists only styles used in the document."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_onlyShowUsedStyles->SetToolTip(_("Lists only styles used in the document."));
    m_onlyShowUsedStyles->Show(false);
    m_parentSizer->Add(m_onlyShowUsedStyles, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_currentStyleMsg = new wxStaticText( itemDialog1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(m_currentStyleMsg, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_foundMsg = new wxStaticText( itemDialog1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    m_parentSizer->Add(m_foundMsg, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonParentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(m_buttonParentSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_FIND, _("&Find"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetDefault();
    itemButton19->SetHelpText(_("Searches for the style."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Searches for the style."));
    m_buttonParentSizer->Add(itemButton19, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_REPLACE, _("Rep&lace"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Replaces the current style."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Replaces the current style."));
    m_buttonParentSizer->Add(itemButton20, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_REPLACE_ALL, _("Replace &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Replaces all styles until the end of the document."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Replaces all styles until the end of the document."));
    m_buttonParentSizer->Add(itemButton21, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton22 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Closes the dialog."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Closes the dialog."));
    m_buttonParentSizer->Add(itemButton22, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    m_helpButton->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextFindReplaceStyleDialog::ShowToolTips())
        m_helpButton->SetToolTip(_("Shows help on this dialog."));
    m_buttonParentSizer->Add(m_helpButton, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

////@end wxRichTextFindReplaceStyleDialog content construction

    if (!GetCustomization() || sm_helpId == -1)
    {
        m_buttonParentSizer->Show(m_helpButton, false);
    }
    
    PopulateStyles();
}

// Update style strings
void wxRichTextFindReplaceStyleDialog::PopulateStyles()
{
    m_ignoreUpdates = true;

    wxString findStr = m_findComboBox->GetValue();
    wxString replaceStr = m_replaceComboBox->GetValue();

    wxArrayString styleStrings = GetStyleStrings(false);
    m_findComboBox->Clear();
    m_findComboBox->Freeze();
    m_findComboBox->Append(styleStrings);
    m_findComboBox->Thaw();

    m_replaceComboBox->Clear();
    m_replaceComboBox->Freeze();
    m_replaceComboBox->Append(styleStrings);
    m_replaceComboBox->Thaw();
    
    if (!findStr.IsEmpty())
        m_findComboBox->SetValue(findStr);
    if (!replaceStr.IsEmpty())
        m_replaceComboBox->SetValue(replaceStr);
    
    m_ignoreUpdates = false;
}

bool wxRichTextFindReplaceStyleDialog::TransferDataFromWindow()
{
    if (m_paraStyleCtrl->GetValue())
        SetStyleType(wxRichTextFindReplace_ParagraphStyles);
    else
        SetStyleType(wxRichTextFindReplace_CharacterStyles);

    return wxDialog::TransferDataFromWindow();
}

bool wxRichTextFindReplaceStyleDialog::TransferDataToWindow()
{
    m_ignoreUpdates = true;
    
    if (GetStyleType() == wxRichTextFindReplace_ParagraphStyles)
    {
        m_paraStyleCtrl->SetValue(true);
        m_charStyleCtrl->SetValue(false);
    }
    else
    {
        m_paraStyleCtrl->SetValue(false);
        m_charStyleCtrl->SetValue(true);
    }
    wxDialog::TransferDataToWindow();

    m_ignoreUpdates = false;
    return true;
}

void wxRichTextFindReplaceStyleDialog::HideUsedStylesOnlyControl()
{
    m_parentSizer->Show(m_onlyShowUsedStyles, false);
    Layout();
}

void wxRichTextFindReplaceStyleDialog::SetFindText(const wxString& findText)
{
    m_findComboBox->SetValue(findText);
}

wxString wxRichTextFindReplaceStyleDialog::GetFindText() const
{
    return m_findComboBox->GetValue();
}

void wxRichTextFindReplaceStyleDialog::SetReplaceText(const wxString& replaceText)
{
    m_replaceComboBox->SetValue(replaceText);
}

wxString wxRichTextFindReplaceStyleDialog::GetReplaceText() const
{
    return m_replaceComboBox->GetValue();
}

void wxRichTextFindReplaceStyleDialog::SetStatusText(const wxString& statusText)
{
    if (statusText != m_foundMsg->GetLabel())
        m_foundMsg->SetLabel(statusText);
}

void wxRichTextFindReplaceStyleDialog::SetCurrentStyleText(const wxString& statusText)
{
    if (statusText != m_currentStyleMsg->GetLabel())
        m_currentStyleMsg->SetLabel(statusText);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextFindReplaceStyleDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextFindReplaceStyleDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextFindReplaceStyleDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextFindReplaceStyleDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextFindReplaceStyleDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextFindReplaceStyleDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextFindReplaceStyleDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_FIND
 */

void wxRichTextFindReplaceStyleDialog::OnFindClick( wxCommandEvent& event )
{
    wxString str = m_findComboBox->GetValue();
    OnFind(str);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_FIND
 */

void wxRichTextFindReplaceStyleDialog::OnFindUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_findComboBox->GetValue().IsEmpty());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE
 */

void wxRichTextFindReplaceStyleDialog::OnReplaceClick( wxCommandEvent& event )
{
    wxString str = m_findComboBox->GetValue();
    wxString strReplace = m_replaceComboBox->GetValue();
    OnReplace(str, strReplace);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_REPLACE
 */

void wxRichTextFindReplaceStyleDialog::OnReplaceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_findComboBox->GetValue().IsEmpty() && !m_replaceComboBox->GetValue().IsEmpty());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE_ALL
 */

void wxRichTextFindReplaceStyleDialog::OnReplaceAllClick( wxCommandEvent& event )
{
    wxString str = m_findComboBox->GetValue();
    wxString strReplace = m_replaceComboBox->GetValue();
    OnReplaceAll(str, strReplace);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_REPLACE_ALL
 */

void wxRichTextFindReplaceStyleDialog::OnReplaceAllUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_findComboBox->GetValue().IsEmpty() && !m_replaceComboBox->GetValue().IsEmpty());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxRichTextFindReplaceStyleDialog::OnCancelClick( wxCommandEvent& event )
{
    Close(true);
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTFINDREPLACESTYLE_ONLY_USED_STYLES_CHECKBOX
 */

void wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleOnlyUsedStylesCheckboxClick( wxCommandEvent& event )
{
    wxArrayString styleStrings = GetStyleStrings(m_onlyShowUsedStyles->GetValue());
    m_findComboBox->Freeze();
    m_findComboBox->Append(styleStrings);
    m_findComboBox->Thaw();

    m_replaceComboBox->Freeze();
    m_replaceComboBox->Append(styleStrings);
    m_replaceComboBox->Thaw();
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextFindReplaceStyleDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}


/*
 * wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTFINDREPLACESTYLE_PARA_STYLES
 */

void wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleParaStylesSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
    if (event.GetInt())
    {
        SetStyleType(wxRichTextFindReplace_ParagraphStyles);
        OnSwitchStyleType(wxRichTextFindReplace_ParagraphStyles);
        PopulateStyles();
    }
}


/*
 * wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTFINDREPLACESTYLE_CHAR_STYLES
 */

void wxRichTextFindReplaceStyleDialog::OnRichtextfindreplacestyleCharStylesSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
    if (event.GetInt())
    {
        SetStyleType(wxRichTextFindReplace_CharacterStyles);
        OnSwitchStyleType(wxRichTextFindReplace_CharacterStyles);
        PopulateStyles();
    }
}

