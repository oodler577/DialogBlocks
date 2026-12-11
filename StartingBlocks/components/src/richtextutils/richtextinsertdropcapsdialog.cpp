/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextinsertdropcapsdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     1/27/2017 5:50:23 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "richtextutils/richtextinsertdropcapsdialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

////@begin XPM images
////@end XPM images

wxUICustomization*  wxRichTextInsertDropCapsDialog::sm_uiCustomization = NULL;
long                wxRichTextInsertDropCapsDialog::sm_helpId = -1;
wxArrayString       wxRichTextInsertDropCapsDialog::m_charStyles;

/*
 * wxRichTextInsertDropCapsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextInsertDropCapsDialog, wxScrollingDialog )

/*
 * wxRichTextInsertDropCapsDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextInsertDropCapsDialog, wxScrollingDialog )

////@begin wxRichTextInsertDropCapsDialog event table entries
    EVT_UPDATE_UI( ID_DROPCAPS_MODE, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_INSERT_DROPCAPS_LINE_COUNT, wxRichTextInsertDropCapsDialog::OnDropcapsLineCountUpdate )
    EVT_UPDATE_UI( ID_INSERT_DROPCAPS_CHAR_COUNT, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsCharCountUpdate )
    EVT_CHECKBOX( ID_DROPCAPS_WORDS, wxRichTextInsertDropCapsDialog::OnDropcapsWordsClick )
    EVT_UPDATE_UI( ID_DROPCAPS_WORDS, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_WORD_COUNT, wxRichTextInsertDropCapsDialog::OnDropcapsWordCountUpdate )
    EVT_UPDATE_UI( ID_INSERT_DROPCAPS_SPACE_TO_TEXT, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_INSERT_DROPCAPS_CHAR_STYLE, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_BUTTON( ID_DROPCAPS_INSERT_DEFAULTS, wxRichTextInsertDropCapsDialog::OnDropcapsInsertDefaultsClick )
    EVT_UPDATE_UI( ID_DROPCAPS_INSERT_DEFAULTS, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_CUSTOM_CSS, wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_BUTTON( ID_INSERT_DROPCAPS_REMOVE, wxRichTextInsertDropCapsDialog::OnInsertDropcapsRemoveClick )
    EVT_UPDATE_UI( ID_INSERT_DROPCAPS_REMOVE, wxRichTextInsertDropCapsDialog::OnInsertDropcapsRemoveUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextInsertDropCapsDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextInsertDropCapsDialog::OnHelpUpdate )
////@end wxRichTextInsertDropCapsDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextInsertDropCapsDialog constructors
 */

wxRichTextInsertDropCapsDialog::wxRichTextInsertDropCapsDialog()
{
    Init();
}

wxRichTextInsertDropCapsDialog::wxRichTextInsertDropCapsDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextInsertDropCapsDialog creator
 */

bool wxRichTextInsertDropCapsDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextInsertDropCapsDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextInsertDropCapsDialog creation
    return true;
}

/*
 * wxRichTextInsertDropCapsDialog destructor
 */

wxRichTextInsertDropCapsDialog::~wxRichTextInsertDropCapsDialog()
{
////@begin wxRichTextInsertDropCapsDialog destruction
////@end wxRichTextInsertDropCapsDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextInsertDropCapsDialog::Init()
{
    m_showRemoveButton = false;
    m_readOnly = false;
    
////@begin wxRichTextInsertDropCapsDialog member initialisation
    m_dropCapsModeCtrl = NULL;
    m_lineCountCtrl = NULL;
    m_wholeWordCtrl = NULL;
    m_wordCountCtrl = NULL;
    m_spaceToTextCtrl = NULL;
    m_charStylesCtrl = NULL;
    m_customCSSCtrl = NULL;
    m_buttonSizer = NULL;
    m_removeDropCapsCtrl = NULL;
////@end wxRichTextInsertDropCapsDialog member initialisation
}

/*
 * Control creation for wxRichTextInsertDropCapsDialog
 */

void wxRichTextInsertDropCapsDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextInsertDropCapsDialog content construction
    wxRichTextInsertDropCapsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer4, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("Display &mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_dropCapsModeCtrlStrings;
    m_dropCapsModeCtrlStrings.Add(_("Drop Caps"));
    m_dropCapsModeCtrlStrings.Add(_("Small Caps"));
    m_dropCapsModeCtrl = new wxChoice( itemDialog1, ID_DROPCAPS_MODE, wxDefaultPosition, wxDefaultSize, m_dropCapsModeCtrlStrings, 0 );
    m_dropCapsModeCtrl->SetStringSelection(_("Drop Caps"));
    m_dropCapsModeCtrl->SetHelpText(_("Specify Drop Caps to show drop caps, or Small Caps to show the first letters or words in small caps and bold."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_dropCapsModeCtrl->SetToolTip(_("Specify Drop Caps to show drop caps, or Small Caps to show the first letters or words in small caps and bold."));
    itemFlexGridSizer4->Add(m_dropCapsModeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Number of &lines:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_lineCountCtrl = new wxSpinCtrl( itemDialog1, ID_INSERT_DROPCAPS_LINE_COUNT, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 2, 10, 2 );
    m_lineCountCtrl->SetHelpText(_("The number of lines the letter should take up vertically."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_lineCountCtrl->SetToolTip(_("The number of lines the letter should take up vertically."));
    itemFlexGridSizer4->Add(m_lineCountCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Number of characters:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer4->Add(itemBoxSizer10, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl11 = new wxSpinCtrl( itemDialog1, ID_INSERT_DROPCAPS_CHAR_COUNT, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl11->SetHelpText(_("The number of characters that should be dropped."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        itemSpinCtrl11->SetToolTip(_("The number of characters that should be dropped."));
    itemBoxSizer10->Add(itemSpinCtrl11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_wholeWordCtrl = new wxCheckBox( itemDialog1, ID_DROPCAPS_WORDS, _("Number of &words:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wholeWordCtrl->SetValue(false);
    m_wholeWordCtrl->SetHelpText(_("Check to make the whole word drop caps."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_wholeWordCtrl->SetToolTip(_("Check to make the whole word drop caps."));
    itemFlexGridSizer4->Add(m_wholeWordCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_wordCountCtrl = new wxSpinCtrl( itemDialog1, ID_DROPCAPS_WORD_COUNT, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    m_wordCountCtrl->SetHelpText(_("The number of words that should be formatted."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_wordCountCtrl->SetToolTip(_("The number of words that should be formatted."));
    itemFlexGridSizer4->Add(m_wordCountCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Space to text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_spaceToTextCtrl = new wxTextCtrl( itemDialog1, ID_INSERT_DROPCAPS_SPACE_TO_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), 0 );
    m_spaceToTextCtrl->SetHelpText(_("The distance from the drop caps to the following text. Examples: 1em, 0.5cm, 6pt"));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_spaceToTextCtrl->SetToolTip(_("The distance from the drop caps to the following text. Examples: 1em, 0.5cm, 6pt"));
    itemFlexGridSizer4->Add(m_spaceToTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&haracter style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText16, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_charStylesCtrlStrings;
    m_charStylesCtrl = new wxComboBox( itemDialog1, ID_INSERT_DROPCAPS_CHAR_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(167, -1)), m_charStylesCtrlStrings, wxCB_DROPDOWN );
    m_charStylesCtrl->SetHelpText(_("An optional character style. The style may have custom CSS."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_charStylesCtrl->SetToolTip(_("An optional character style. The style may have custom CSS."));
    itemFlexGridSizer4->Add(m_charStylesCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer4->Add(itemBoxSizer18, 0, wxALIGN_RIGHT|wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText19 = new wxStaticText( itemDialog1, wxID_STATIC, _("Custom CSS &properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText19, 1, wxALIGN_RIGHT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer18->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton21 = new wxButton( itemDialog1, ID_DROPCAPS_INSERT_DEFAULTS, _("Insert Defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Sets the custom CSS to relevant properties."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Sets the custom CSS to relevant properties."));
    itemBoxSizer18->Add(itemButton21, 0, wxALIGN_RIGHT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_customCSSCtrl = new wxTextCtrl( itemDialog1, ID_DROPCAPS_CUSTOM_CSS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(167, 43)), wxTE_MULTILINE|wxTE_RICH );
    m_customCSSCtrl->SetHelpText(_("Optional CSS properties to use instead of the defaults."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_customCSSCtrl->SetToolTip(_("Optional CSS properties to use instead of the defaults."));
    itemFlexGridSizer4->Add(m_customCSSCtrl, 0, wxALIGN_LEFT|wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableRow(6);
    itemFlexGridSizer4->AddGrowableCol(1);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText24 = new wxStaticText( itemDialog1, wxID_STATIC, _("Note that drop caps will be shown in the generated document, not in the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText24->Wrap(wxDLG_UNIT(itemDialog1, wxSize(307, -1)).x);
    itemBoxSizer3->Add(itemStaticText24, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine26 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine26, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_removeDropCapsCtrl = new wxButton( itemDialog1, ID_INSERT_DROPCAPS_REMOVE, _("&Remove Drop Caps"), wxDefaultPosition, wxDefaultSize, 0 );
    m_removeDropCapsCtrl->SetHelpText(_("Click to remove the drop caps formatting."));
    if (wxRichTextInsertDropCapsDialog::ShowToolTips())
        m_removeDropCapsCtrl->SetToolTip(_("Click to remove the drop caps formatting."));
    m_buttonSizer->Add(m_removeDropCapsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer30 = new wxStdDialogButtonSizer;

    m_buttonSizer->Add(itemStdDialogButtonSizer30, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetDefault();
    itemStdDialogButtonSizer30->AddButton(itemButton31);

    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer30->AddButton(itemButton32);

    wxButton* itemButton33 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer30->AddButton(itemButton33);

    itemStdDialogButtonSizer30->Realize();

    // Set validators
    m_dropCapsModeCtrl->SetValidator( wxGenericValidator(& m_info.m_mode) );
    m_lineCountCtrl->SetValidator( wxGenericValidator(& m_info.m_lineCount) );
    itemSpinCtrl11->SetValidator( wxGenericValidator(& m_info.m_charCount) );
    m_wordCountCtrl->SetValidator( wxGenericValidator(& m_info.m_wordCount) );
    m_spaceToTextCtrl->SetValidator( wxGenericValidator(& m_info.m_spaceToText) );
    m_charStylesCtrl->SetValidator( wxGenericValidator(& m_info.m_charStyle) );
    m_customCSSCtrl->SetValidator( wxGenericValidator(& m_info.m_customCSS) );
////@end wxRichTextInsertDropCapsDialog content construction

    FindWindow(wxID_OK)->SetFocus();
    
    if (!m_showRemoveButton)
        m_buttonSizer->Show(m_removeDropCapsCtrl, false);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextInsertDropCapsDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextInsertDropCapsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextInsertDropCapsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextInsertDropCapsDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextInsertDropCapsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextInsertDropCapsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextInsertDropCapsDialog icon retrieval
}

bool wxRichTextInsertDropCapsDialog::TransferDataToWindow()
{
    m_charStylesCtrl->Freeze();
    m_charStylesCtrl->Clear();
    wxArrayString charStyles = m_charStyles;
    charStyles.Sort();
    charStyles.Insert(wxT("(none)"), 0);
    m_charStylesCtrl->Append(charStyles);
    m_charStylesCtrl->Thaw();

    wxScrollingDialog::TransferDataToWindow();
    
    m_wholeWordCtrl->SetValue(m_info.m_wordCount > 0);

    return true;
}

bool wxRichTextInsertDropCapsDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    if (m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() > 0)
        m_info.m_wordCount = wxMax(1, m_info.m_wordCount);
    else
        m_info.m_wordCount = 0;

    return true;
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextInsertDropCapsDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextInsertDropCapsDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_CHAR_COUNT
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsCharCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !m_wholeWordCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_LINE_COUNT
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsLineCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_dropCapsModeCtrl->GetSelection() == 0);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERT_DROPCAPS_REMOVE
 */

void wxRichTextInsertDropCapsDialog::OnInsertDropcapsRemoveClick( wxCommandEvent& event )
{
    if (!GetNamedStyle().IsEmpty())
    {
        wxMessageBox(wxString::Format(_("Sorry, you need to edit the style '%s' to remove drop caps formatting from this paragraph."), m_namedStyle.c_str()),
            wxTheApp->GetAppName(), wxICON_EXCLAMATION|wxOK, this);
        return;
    }
    
    TransferDataFromWindow();
    EndModal(ID_INSERT_DROPCAPS_REMOVE);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_INSERT_DROPCAPS_REMOVE
 */

void wxRichTextInsertDropCapsDialog::OnInsertDropcapsRemoveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DROPCAPS_INSERT_DEFAULTS
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsInsertDefaultsClick( wxCommandEvent& event )
{
    m_customCSSCtrl->SetValue(wxRICHTEXT_DROP_CAPS_TEMPLATE);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_MODE
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsDropCapsIsEnabledUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_WORD_COUNT
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsWordCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_wholeWordCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DROPCAPS_WORDS
 */

void wxRichTextInsertDropCapsDialog::OnDropcapsWordsClick( wxCommandEvent& event )
{
    if (!IsReadOnly())
    {
        if (m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() == 0)
            m_wordCountCtrl->SetValue(1);
        else if (!m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() > 0)
            m_wordCountCtrl->SetValue(0);
    }
}

#endif
    //wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
