/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditor/codeeditorsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 16:34:04
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "codeeditor/codeeditorsettingspanel.h"
#include "uiutils/fontctrl.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxCodeEditorSettingsPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxCodeEditorSettingsPanel, wxPanel )

/*!
 * wxCodeEditorSettingsPanel event table definition
 */

BEGIN_EVENT_TABLE( wxCodeEditorSettingsPanel, wxPanel )

////@begin wxCodeEditorSettingsPanel event table entries
    EVT_CHOICE( ID_EDITOR_SETTINGS_LANGUAGE, wxCodeEditorSettingsPanel::OnEditorSettingsLanguageSelected )
    EVT_LISTBOX( ID_STYLE_SETTINGS_STYLES, wxCodeEditorSettingsPanel::OnStyleSettingsStylesSelected )
    EVT_COMBOBOX( ID_STYLE_SETTINGS_FOREGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsForegroundSelected )
    EVT_TEXT( ID_STYLE_SETTINGS_FOREGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsForegroundUpdated )
    EVT_BUTTON( ID_STYLE_SETTINGS_HEX_FOREGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsHexForegroundClick )
    EVT_COMBOBOX( ID_STYLE_SETTINGS_BACKGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsBackgroundSelected )
    EVT_TEXT( ID_STYLE_SETTINGS_BACKGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsBackgroundUpdated )
    EVT_BUTTON( ID_STYLE_SETTINGS_HEX_BACKGROUND, wxCodeEditorSettingsPanel::OnStyleSettingsHexBackgroundClick )
    EVT_BUTTON( ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL, wxCodeEditorSettingsPanel::OnStyleSettingsApplyDefaultToAllClick )
    EVT_BUTTON( ID_STYLE_SETTINGS_APPLY_DEFAULT_FONT_TO_ALL, wxCodeEditorSettingsPanel::OnStyleSettingsApplyDefaultFontToAllClick )
    EVT_BUTTON( ID_STYLE_SETTINGS_RESTORE_DEFAULTS, wxCodeEditorSettingsPanel::OnStyleSettingsRestoreDefaultsClick )
    EVT_BUTTON( ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED, wxCodeEditorSettingsPanel::OnStyleSettingsRestoreDefaultsSelectedClick )
////@end wxCodeEditorSettingsPanel event table entries

END_EVENT_TABLE()

/*!
 * wxCodeEditorSettingsPanel constructors
 */

wxCodeEditorSettingsPanel::wxCodeEditorSettingsPanel( )
{
    Init();
}

wxCodeEditorSettingsPanel::~wxCodeEditorSettingsPanel( )
{
    delete m_editorStyleSettings;
}

wxCodeEditorSettingsPanel::wxCodeEditorSettingsPanel( wxCodeEditorSettings* originalSettings, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();

    Create(originalSettings, parent, id, pos, size, style);
}

// Initialisation
void wxCodeEditorSettingsPanel::Init()
{
    m_family = wxTELETYPE;
    m_originalSettings = NULL;

    m_editorStyleSettings = NULL;
    m_currentStyle = NULL;
    m_dontUpdate = false;
}

/*!
 * wbConfigurationSettingsPage creator
 */

bool wxCodeEditorSettingsPanel::Create( wxCodeEditorSettings* originalSettings, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_originalSettings = originalSettings;
    m_editorStyleSettings = new wxCodeEditorStyleSettings(originalSettings->GetStyleSettings());

    // We need to store a copy of the global editor settings,
    // and apply changes if required.
    if (m_originalSettings)
    {
        m_globalSettings = m_originalSettings->GetGlobalSettings();
        m_languages = m_originalSettings->GetLanguageSettings();
    }

#if 0
    // Not used!
    int fontFamily = wxMODERN;
    if (!m_globalSettings.m_faceName.IsEmpty())
        fontFamily = wxDEFAULT;
#endif

////@begin wxCodeEditorSettingsPanel member initialisation
    m_languageCtrl = NULL;
    m_previewCtrl = NULL;
////@end wxCodeEditorSettingsPanel member initialisation

//// @begin wbEditorSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbEditorSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbConfigurationSettingsPage
 */

void wxCodeEditorSettingsPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxCodeEditorSettingsPanel content construction
    wxCodeEditorSettingsPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemPanel1, wxID_STATIC, _("Code editor language"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemPanel1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer4->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_languageCtrlStrings;
    m_languageCtrl = new wxChoice( itemPanel1, ID_EDITOR_SETTINGS_LANGUAGE, wxDefaultPosition, wxDefaultSize, m_languageCtrlStrings, 0 );
    m_languageCtrl->SetHelpText(_("Select a language."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        m_languageCtrl->SetToolTip(_("Select a language."));
    itemBoxSizer3->Add(m_languageCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook9 = new wxNotebook( itemPanel1, ID_EDITOR_SETTINGS_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel10 = new wxPanel( itemNotebook9, ID_EDITOR_SETTINGS_PREFERENCES, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemPanel10->SetSizer(itemBoxSizer11);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer11->Add(itemBoxSizer12, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);
    wxStaticText* itemStaticText13 = new wxStaticText( itemPanel10, wxID_STATIC, _("&Font (click to change):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer12->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    m_previewCtrl = new wxFontSelectorCtrl( itemPanel10, ID_EDITOR_SETTINGS_FONT, wxDefaultPosition, wxDLG_UNIT(itemPanel10, wxSize(67, 25)), 0 );
    m_previewCtrl->SetHelpText(_("Click to change the language font face and size."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        m_previewCtrl->SetToolTip(_("Click to change the language font face and size."));
    itemBoxSizer12->Add(m_previewCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer15 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer12->Add(itemFlexGridSizer15, 0, wxGROW, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);
    wxCheckBox* itemCheckBox16 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_HIGHLIGHTING, _("Enable &syntax highlighting"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox16->SetValue(false);
    itemCheckBox16->SetHelpText(_("Check to enable highlighting."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox16->SetToolTip(_("Check to enable highlighting."));
    itemFlexGridSizer15->Add(itemCheckBox16, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox17 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_AUTOINDENT, _("Enable auto-&indent"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox17->SetValue(false);
    itemCheckBox17->SetHelpText(_("Check to indent automatically."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox17->SetToolTip(_("Check to indent automatically."));
    itemFlexGridSizer15->Add(itemCheckBox17, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox18 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_WRAP, _("&Word wrap"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox18->SetValue(false);
    itemCheckBox18->SetHelpText(_("Check to switch on word wrapping."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox18->SetToolTip(_("Check to switch on word wrapping."));
    itemFlexGridSizer15->Add(itemCheckBox18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox19 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_LINE_ENDINGS, _("Show &line endings"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox19->SetValue(false);
    itemCheckBox19->SetHelpText(_("Check to show line endings using special symbols."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox19->SetToolTip(_("Check to show line endings using special symbols."));
    itemFlexGridSizer15->Add(itemCheckBox19, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox20 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_WHITE_SPACE, _("Show &white space"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox20->SetValue(false);
    itemCheckBox20->SetHelpText(_("Check to show white space using special symbols."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox20->SetToolTip(_("Check to show white space using special symbols."));
    itemFlexGridSizer15->Add(itemCheckBox20, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox21 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_SHOW_LINE_NUMBERS, _("Show line &numbers"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox21->SetValue(false);
    itemCheckBox21->SetHelpText(_("Check to show line numbers in the margin."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox21->SetToolTip(_("Check to show line numbers in the margin."));
    itemFlexGridSizer15->Add(itemCheckBox21, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox22 = new wxCheckBox( itemPanel10, ID_EDITOR_SETTINGS_USE_TABS, _("Use &tabs"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox22->SetValue(false);
    itemCheckBox22->SetHelpText(_("Check to insert real tabs instead of spaces."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox22->SetToolTip(_("Check to insert real tabs instead of spaces."));
    itemFlexGridSizer15->Add(itemCheckBox22, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    itemFlexGridSizer15->AddGrowableCol(0);

    wxFlexGridSizer* itemFlexGridSizer23 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer12->Add(itemFlexGridSizer23, 0, wxGROW, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer23->Add(itemBoxSizer24, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);
    wxStaticText* itemStaticText25 = new wxStaticText( itemPanel10, wxID_STATIC, _("&Tab size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer24->Add(itemStaticText25, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl26 = new wxSpinCtrl( itemPanel10, ID_EDITOR_SETTINGS_TAB_SIZE, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemPanel10, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl26->SetHelpText(_("Choose the number of spaces inserted when tab is pressed."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemSpinCtrl26->SetToolTip(_("Choose the number of spaces inserted when tab is pressed."));
    itemBoxSizer24->Add(itemSpinCtrl26, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer23->Add(itemBoxSizer27, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);
    wxStaticText* itemStaticText28 = new wxStaticText( itemPanel10, wxID_STATIC, _("&Indent size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer27->Add(itemStaticText28, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl29 = new wxSpinCtrl( itemPanel10, ID_EDITOR_SETTINGS_INDENT_SIZE, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemPanel10, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl29->SetHelpText(_("Choose the number of spaces for an indent."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemSpinCtrl29->SetToolTip(_("Choose the number of spaces for an indent."));
    itemBoxSizer27->Add(itemSpinCtrl29, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel10, wxSize(3, -1)).x);

    itemFlexGridSizer23->AddGrowableCol(0);

    itemNotebook9->AddPage(itemPanel10, _("Preferences"));

    wxPanel* itemPanel30 = new wxPanel( itemNotebook9, ID_EDITOR_SETTINGS_STYLES, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxVERTICAL);
    itemPanel30->SetSizer(itemBoxSizer31);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer31->Add(itemBoxSizer32, 1, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxArrayString itemListBox33Strings;
    wxListBox* itemListBox33 = new wxListBox( itemPanel30, ID_STYLE_SETTINGS_STYLES, wxDefaultPosition, wxDLG_UNIT(itemPanel30, wxSize(-1, 31)), itemListBox33Strings, wxLB_SINGLE );
    itemListBox33->SetHelpText(_("Select a style to preview or edit."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemListBox33->SetToolTip(_("Select a style to preview or edit."));
    itemBoxSizer32->Add(itemListBox33, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxStaticText* itemStaticText34 = new wxStaticText( itemPanel30, ID_STATICTEXT, _("&Preview (click to change size, face and style):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer32->Add(itemStaticText34, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxFontSelectorCtrl* itemWindow35 = new wxFontSelectorCtrl( itemPanel30, ID_STYLE_SETTINGS_PREVIEW, wxDefaultPosition, wxDLG_UNIT(itemPanel30, wxSize(67, 17)), 0 );
    itemWindow35->SetHelpText(_("Click to change the font face and size."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemWindow35->SetToolTip(_("Click to change the font face and size."));
    itemBoxSizer32->Add(itemWindow35, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer36 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer32->Add(itemBoxSizer36, 0, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer37 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer36->Add(itemBoxSizer37, 1, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxStaticText* itemStaticText38 = new wxStaticText( itemPanel30, ID_STATICTEXT1, _("&Foreground colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer37->Add(itemStaticText38, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer39 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer37->Add(itemBoxSizer39, 0, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxArrayString itemComboBox40Strings;
    wxComboBox* itemComboBox40 = new wxComboBox( itemPanel30, ID_STYLE_SETTINGS_FOREGROUND, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel30, wxSize(87, -1)), itemComboBox40Strings, wxCB_DROPDOWN );
    itemComboBox40->SetHelpText(_("Choose or type a text foreground colour."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemComboBox40->SetToolTip(_("Choose or type a text foreground colour."));
    itemBoxSizer39->Add(itemComboBox40, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxButton* itemButton41 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_HEX_FOREGROUND, _("More..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton41->SetHelpText(_("Click to choose an arbitrary colour."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton41->SetToolTip(_("Click to choose an arbitrary colour."));
    itemBoxSizer39->Add(itemButton41, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer36->Add(itemBoxSizer42, 1, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxStaticText* itemStaticText43 = new wxStaticText( itemPanel30, ID_STATICTEXT2, _("&Background colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer42->Add(itemStaticText43, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer42->Add(itemBoxSizer44, 0, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxArrayString itemComboBox45Strings;
    wxComboBox* itemComboBox45 = new wxComboBox( itemPanel30, ID_STYLE_SETTINGS_BACKGROUND, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel30, wxSize(87, -1)), itemComboBox45Strings, wxCB_DROPDOWN );
    itemComboBox45->SetHelpText(_("Choose or type a background colour."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemComboBox45->SetToolTip(_("Choose or type a background colour."));
    itemBoxSizer44->Add(itemComboBox45, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxButton* itemButton46 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_HEX_BACKGROUND, _("More..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton46->SetHelpText(_("Click to choose an arbitrary colour."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton46->SetToolTip(_("Click to choose an arbitrary colour."));
    itemBoxSizer44->Add(itemButton46, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer32->Add(itemBoxSizer47, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer48 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer47->Add(itemBoxSizer48, 0, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxStaticText* itemStaticText49 = new wxStaticText( itemPanel30, wxID_STATIC, _("Apply Default style to all:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer48->Add(itemStaticText49, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxButton* itemButton50 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL, _("Background"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton50->SetHelpText(_("Click to use Default's background for all styles."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton50->SetToolTip(_("Click to use Default's background for all styles."));
    itemBoxSizer48->Add(itemButton50, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxButton* itemButton51 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_APPLY_DEFAULT_FONT_TO_ALL, _("Font"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton51->SetHelpText(_("Click to use Default's font for all styles."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton51->SetToolTip(_("Click to use Default's font for all styles."));
    itemBoxSizer48->Add(itemButton51, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer52 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer47->Add(itemBoxSizer52, 0, wxGROW, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);
    wxButton* itemButton53 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_RESTORE_DEFAULTS, _("Restore &Defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton53->SetHelpText(_("Click to restore all styles to their defaults."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton53->SetToolTip(_("Click to restore all styles to their defaults."));
    itemBoxSizer52->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    itemBoxSizer52->Add(wxDLG_UNIT(itemPanel30, wxSize(0, -1)).x, wxDLG_UNIT(itemPanel30, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    wxButton* itemButton55 = new wxButton( itemPanel30, ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED, _("Restore &Style Defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetHelpText(_("Click to restore just the selected style to its defaults."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemButton55->SetToolTip(_("Click to restore just the selected style to its defaults."));
    itemBoxSizer52->Add(itemButton55, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel30, wxSize(3, -1)).x);

    itemNotebook9->AddPage(itemPanel30, _("Styles"));

    itemBoxSizer3->Add(itemNotebook9, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer56 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer56, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText57 = new wxStaticText( itemPanel1, wxID_STATIC, _("Code editor search"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText57->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer56->Add(itemStaticText57, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine58 = new wxStaticLine( itemPanel1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer56->Add(itemStaticLine58, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer59 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer59, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox60 = new wxCheckBox( itemPanel1, ID_EDITOR_SETTINGS_MATCH_CASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox60->SetValue(false);
    itemCheckBox60->SetHelpText(_("Check to do case-sensitive searching."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox60->SetToolTip(_("Check to do case-sensitive searching."));
    itemBoxSizer59->Add(itemCheckBox60, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox61 = new wxCheckBox( itemPanel1, ID_EDITOR_SETTINGS_MATCH_WHOLE_WORDS, _("Match &whole words"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox61->SetValue(false);
    itemCheckBox61->SetHelpText(_("Check to match only whole words."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox61->SetToolTip(_("Check to match only whole words."));
    itemBoxSizer59->Add(itemCheckBox61, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox62 = new wxCheckBox( itemPanel1, ID_EDITOR_SETTINGS_REGEX, _("&Regular expressions"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox62->SetValue(false);
    itemCheckBox62->SetHelpText(_("Check to allow regular expressions in the search pattern."));
    if (wxCodeEditorSettingsPanel::ShowToolTips())
        itemCheckBox62->SetToolTip(_("Check to allow regular expressions in the search pattern."));
    itemBoxSizer59->Add(itemCheckBox62, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    // Set validators
    itemWindow35->SetValidator( wxFontSelectorValidator(& m_styleFont) );
    itemCheckBox60->SetValidator( wxGenericValidator(& m_globalSettings.m_findMatchCase) );
    itemCheckBox61->SetValidator( wxGenericValidator(& m_globalSettings.m_findWholeWords) );
    itemCheckBox62->SetValidator( wxGenericValidator(& m_globalSettings.m_findRegularExpression) );
////@end wxCodeEditorSettingsPanel content construction

    FillLanguages();

    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);

    m_dontUpdate = true;

    AddColourNames(foregroundCombo);
    AddColourNames(backgroundCombo);

    m_dontUpdate = false;

    if (m_editorStyleSettings)
        FillStyles();

}

/// Fill Languages drop-down box
void wxCodeEditorSettingsPanel::FillLanguages()
{
    m_dontUpdate = true;

    wxChoice* languageChoice = (wxChoice*) FindWindow(ID_EDITOR_SETTINGS_LANGUAGE);
    if (m_originalSettings)
    {
        size_t i;
        for (i = 0; i < m_originalSettings->GetLanguageCount(); i++)
        {
            wxCodeEditorLanguage* lang = m_originalSettings->GetLanguage(i);
            languageChoice->Append(lang->m_name);
        }
        if (languageChoice->GetCount() > 0)
        {
            languageChoice->SetSelection(0);
            SetLanguage(languageChoice->GetString(0));
        }
    }

    m_dontUpdate = false;
}

/// Add names to combobox
void wxCodeEditorSettingsPanel::AddColourNames(wxComboBox* combobox)
{
    combobox->Freeze();
    combobox->Append(_T("AQUAMARINE"));
    combobox->Append(_T("BLACK"));
    combobox->Append(_T("BLUE"));
    combobox->Append(_T("BLUE VIOLET"));
    combobox->Append(_T("BROWN"));
    combobox->Append(_T("CADET BLUE"));
    combobox->Append(_T("CORAL"));
    combobox->Append(_T("CORNFLOWER BLUE"));
    combobox->Append(_T("CYAN"));
    combobox->Append(_T("DARK GREY"));
    combobox->Append(_T("DARK GREEN"));
    combobox->Append(_T("DARK OLIVE GREEN"));
    combobox->Append(_T("DARK ORCHID"));
    combobox->Append(_T("DARK SLATE BLUE"));
    combobox->Append(_T("DARK SLATE GREY"));
    combobox->Append(_T("DARK TURQUOISE"));
    combobox->Append(_T("DIM GREY"));
    combobox->Append(_T("FIREBRICK"));
    combobox->Append(_T("FOREST GREEN"));
    combobox->Append(_T("GOLD"));
    combobox->Append(_T("GOLDENROD"));
    combobox->Append(_T("GREY"));
    combobox->Append(_T("GREEN"));
    combobox->Append(_T("GREEN YELLOW"));
    combobox->Append(_T("INDIAN RED"));
    combobox->Append(_T("KHAKI"));
    combobox->Append(_T("LIGHT BLUE"));
    combobox->Append(_T("LIGHT GREY"));
    combobox->Append(_T("LIGHT STEEL BLUE"));
    combobox->Append(_T("LIME GREEN"));
    combobox->Append(_T("LIGHT MAGENTA"));
    combobox->Append(_T("MAGENTA"));
    combobox->Append(_T("MAROON"));
    combobox->Append(_T("MEDIUM AQUAMARINE"));
    combobox->Append(_T("MEDIUM GREY"));
    combobox->Append(_T("MEDIUM BLUE"));
    combobox->Append(_T("MEDIUM FOREST GREEN"));
    combobox->Append(_T("MEDIUM GOLDENROD"));
    combobox->Append(_T("MEDIUM ORCHID"));
    combobox->Append(_T("MEDIUM SEA GREEN"));
    combobox->Append(_T("MEDIUM SLATE BLUE"));
    combobox->Append(_T("MEDIUM SPRING GREEN"));
    combobox->Append(_T("MEDIUM TURQUOISE"));
    combobox->Append(_T("MEDIUM VIOLET RED"));
    combobox->Append(_T("MIDNIGHT BLUE"));
    combobox->Append(_T("NAVY"));
    combobox->Append(_T("ORANGE"));
    combobox->Append(_T("ORANGE RED"));
    combobox->Append(_T("ORCHID"));
    combobox->Append(_T("PALE GREEN"));
    combobox->Append(_T("PINK"));
    combobox->Append(_T("PLUM"));
    combobox->Append(_T("PURPLE"));
    combobox->Append(_T("RED"));
    combobox->Append(_T("SALMON"));
    combobox->Append(_T("SEA GREEN"));
    combobox->Append(_T("SIENNA"));
    combobox->Append(_T("SKY BLUE"));
    combobox->Append(_T("SLATE BLUE"));
    combobox->Append(_T("SPRING GREEN"));
    combobox->Append(_T("STEEL BLUE"));
    combobox->Append(_T("TAN"));
    combobox->Append(_T("THISTLE"));
    combobox->Append(_T("TURQUOISE"));
    combobox->Append(_T("VIOLET"));
    combobox->Append(_T("VIOLET RED"));
    combobox->Append(_T("WHEAT"));
    combobox->Append(_T("WHITE"));
    combobox->Append(_T("YELLOW"));
    combobox->Append(_T("YELLOW GREEN"));
    combobox->Append(_T("MEDIUM GOLDENROD"));
    combobox->Append(_T("MEDIUM FOREST GREEN"));
    combobox->Append(_T("LIGHT MAGENTA"));
    combobox->Append(_T("MEDIUM GREY"));
    combobox->Thaw();
}

/// Set validators for language settings
void wxCodeEditorSettingsPanel::SetLanguage(const wxString& langName)
{
    if (!m_originalSettings)
        return;

    m_dontUpdate = true;

    wxCodeEditorLanguage* lang = m_originalSettings->FindLanguage(langName);
    m_family = wxTELETYPE;

    if (lang)
    {
        wxSpinCtrl* spinTab = (wxSpinCtrl*) FindWindow(ID_EDITOR_SETTINGS_TAB_SIZE);
        if (spinTab->GetValidator())
            spinTab->GetValidator()->TransferFromWindow();

        spinTab->SetValidator(wxGenericValidator(& lang->m_tabWidth));
        spinTab->GetValidator()->TransferToWindow();

        wxSpinCtrl* spinIndent = (wxSpinCtrl*) FindWindow(ID_EDITOR_SETTINGS_INDENT_SIZE);
        if (spinIndent->GetValidator())
            spinIndent->GetValidator()->TransferFromWindow();

        spinIndent->SetValidator(wxGenericValidator(& lang->m_indentSize));
        spinIndent->GetValidator()->TransferToWindow();

        // New items

        m_previewCtrl->SetValidator(wxFontSelectorValidator(& lang->m_pointSize, & m_family, NULL, NULL, NULL, & lang->m_faceName));
        m_previewCtrl->GetValidator()->TransferToWindow();

        wxWindow* highlightCheckBox = FindWindow(ID_EDITOR_SETTINGS_HIGHLIGHTING);
        if (highlightCheckBox->GetValidator())
            highlightCheckBox->GetValidator()->TransferFromWindow();
        highlightCheckBox->SetValidator(wxGenericValidator(& lang->m_enableSyntaxHighlighting));
        highlightCheckBox->GetValidator()->TransferToWindow();

        wxWindow* autoIndentCheckBox = FindWindow(ID_EDITOR_SETTINGS_AUTOINDENT);
        if (autoIndentCheckBox->GetValidator())
            autoIndentCheckBox->GetValidator()->TransferFromWindow();
        autoIndentCheckBox->SetValidator(wxGenericValidator(& lang->m_autoIndent));
        autoIndentCheckBox->GetValidator()->TransferToWindow();

        wxWindow* wordWrapCheckBox = FindWindow(ID_EDITOR_SETTINGS_WRAP);
        if (wordWrapCheckBox->GetValidator())
            wordWrapCheckBox->GetValidator()->TransferFromWindow();
        wordWrapCheckBox->SetValidator(wxGenericValidator(& lang->m_wordWrap));
        wordWrapCheckBox->GetValidator()->TransferToWindow();

        wxWindow* lineEndingsCheckBox = FindWindow(ID_EDITOR_SETTINGS_LINE_ENDINGS);
        if (lineEndingsCheckBox->GetValidator())
            lineEndingsCheckBox->GetValidator()->TransferFromWindow();
        lineEndingsCheckBox->SetValidator(wxGenericValidator(& lang->m_showLineEndings));
        lineEndingsCheckBox->GetValidator()->TransferToWindow();

        wxWindow* whiteSpaceCheckBox = FindWindow(ID_EDITOR_SETTINGS_WHITE_SPACE);
        if (whiteSpaceCheckBox->GetValidator())
            whiteSpaceCheckBox->GetValidator()->TransferFromWindow();
        whiteSpaceCheckBox->SetValidator(wxGenericValidator(& lang->m_showWhiteSpace));
        whiteSpaceCheckBox->GetValidator()->TransferToWindow();

        wxWindow* lineNumbersCheckBox = FindWindow(ID_EDITOR_SETTINGS_SHOW_LINE_NUMBERS);
        if (lineNumbersCheckBox->GetValidator())
            lineNumbersCheckBox->GetValidator()->TransferFromWindow();
        lineNumbersCheckBox->SetValidator(wxGenericValidator(& lang->m_showLineNumbers));
        lineNumbersCheckBox->GetValidator()->TransferToWindow();

        wxWindow* useTabsCheckBox = FindWindow(ID_EDITOR_SETTINGS_USE_TABS);
        if (useTabsCheckBox->GetValidator())
            useTabsCheckBox->GetValidator()->TransferFromWindow();
        useTabsCheckBox->SetValidator(wxGenericValidator(& lang->m_useTabs));
        useTabsCheckBox->GetValidator()->TransferToWindow();
    }

    m_dontUpdate = false;
}

/// Fill out the styles and set the first one
void wxCodeEditorSettingsPanel::FillStyles()
{
    m_dontUpdate = true;

    wxListBox* styleListBox = (wxListBox*) FindWindow(ID_STYLE_SETTINGS_STYLES);
    styleListBox->Clear();
    if (m_languageCtrl->GetSelection() != -1)
    {
        wxString langName = m_languageCtrl->GetStringSelection();
        wxCodeEditorLanguage* lang = m_originalSettings->FindLanguage(langName);
        if (lang)
        {
            size_t i;
            for (i = 0; i < lang->GetCount(); i++)
            {
                wxCodeEditorStyleInfo* styleInfo = lang->GetStyle(i);
                if (styleInfo)
                {
                    wxCodeEditorStyle* style = m_editorStyleSettings->FindStyle(styleInfo->m_name);
                    if (style && styleListBox->FindString(style->m_name) == wxNOT_FOUND)
                        styleListBox->Append(style->m_name);
                }
            }
            if (styleListBox->GetCount() > 0)
            {
                styleListBox->SetSelection(0);
                ShowStyle(styleListBox->GetString(0));
            }
        }
    }

    m_dontUpdate = false;
}

/// ShowStyle
void wxCodeEditorSettingsPanel::ShowStyle(wxCodeEditorStyle* style)
{
    if (m_currentStyle)
    {
        wxPanel::TransferDataFromWindow();
        TransferBackgroundColourFromWindow();
        TransferForegroundColourFromWindow();
        
        m_currentStyle->ApplyFont(m_styleFont, m_originalSettings->GetGlobalSettings());        
    }

    m_currentStyle = style;
    
    if (style)
    {
        m_styleFont = style->GetFont(m_originalSettings->GetGlobalSettings());
//        backgroundCombo->SetValidator(wxGenericValidator(& style->m_backgroundColour));
//        foregroundCombo->SetValidator(wxGenericValidator(& style->m_foregroundColour));

        TransferBackgroundColourToWindow();
        TransferForegroundColourToWindow();

        wxPanel::TransferDataToWindow();

        UpdateColours();
    }
    else
    {
//        backgroundCombo->SetValidator(wxDefaultValidator);
//        foregroundCombo->SetValidator(wxDefaultValidator);
    }
}

void wxCodeEditorSettingsPanel::ShowStyle(const wxString& name)
{
    wxCodeEditorStyle* style = m_editorStyleSettings->FindStyle(name);
    if (style)
        ShowStyle(style);
}

/// Update the colours in the font window
void wxCodeEditorSettingsPanel::UpdateColours(bool refresh)
{
    if (m_currentStyle)
    {
        wxColour backgroundColour = m_currentStyle->GetColour(m_currentStyle->m_backgroundColour);
        if (!backgroundColour.Ok())
            backgroundColour = *wxWHITE;
        wxColour foregroundColour = m_currentStyle->GetColour(m_currentStyle->m_foregroundColour);
        if (!foregroundColour.Ok())
            foregroundColour = *wxBLACK;

        wxFontSelectorCtrl* fontPreview = (wxFontSelectorCtrl*) FindWindow(ID_STYLE_SETTINGS_PREVIEW);
        fontPreview->SetBackgroundColour(backgroundColour);
        fontPreview->GetFontData().SetColour(foregroundColour);
        wxFontSelectorValidator* fontValidator = wxDynamicCast(fontPreview->GetValidator(), wxFontSelectorValidator);
        if (fontValidator && fontValidator->GetFontData())
            fontValidator->GetFontData()->SetColour(foregroundColour);
        if (refresh)
            fontPreview->Refresh();
    }
}

bool wxCodeEditorSettingsPanel::TransferForegroundColourToWindow()
{
    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);

    SetNoUpdate(true);
    if (m_currentStyle)
    {
        foregroundCombo->SetValue(m_currentStyle->m_foregroundColour);
        foregroundCombo->SetStringSelection(m_currentStyle->m_foregroundColour);
    }
    SetNoUpdate(false);
    return true;
}

bool wxCodeEditorSettingsPanel::TransferForegroundColourFromWindow()
{
    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    if (m_currentStyle)
    {
        m_currentStyle->m_foregroundColour = foregroundCombo->GetValue();
    }
    return true;
}

bool wxCodeEditorSettingsPanel::TransferBackgroundColourToWindow()
{
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);
    SetNoUpdate(true);
    if (m_currentStyle)
    {
        backgroundCombo->SetValue(m_currentStyle->m_backgroundColour);
        backgroundCombo->SetStringSelection(m_currentStyle->m_backgroundColour);
    }
    SetNoUpdate(false);
    return true;
}

bool wxCodeEditorSettingsPanel::TransferBackgroundColourFromWindow()
{
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);
    if (m_currentStyle)
    {
        m_currentStyle->m_backgroundColour = backgroundCombo->GetValue();
    }
    return true;
}

/// Transfers data
bool wxCodeEditorSettingsPanel::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    ShowStyle(NULL);

    if (!(m_globalSettings == m_originalSettings->GetGlobalSettings()))
        m_originalSettings->GetGlobalSettings() = m_globalSettings;

    bool styleSettingsChanged = (!(*m_editorStyleSettings == m_originalSettings->GetStyleSettings()));
    bool languageSettingsChanged = (!(m_originalSettings->GetLanguageSettings() == m_languages));

    if (styleSettingsChanged)
        m_originalSettings->GetStyleSettings() = *m_editorStyleSettings;

    if (languageSettingsChanged || styleSettingsChanged)
    {
        // Apply settings to all editors
        wxCodeEditorCtrl::ApplySettingsGlobally(*(m_originalSettings));
    }

    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxCodeEditorSettingsPanel::ShowToolTips()
{
    // TODO
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxCodeEditorSettingsPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxCodeEditorSettingsPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxCodeEditorSettingsPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxCodeEditorSettingsPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxCodeEditorSettingsPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxCodeEditorSettingsPanel icon retrieval
}
/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EDITOR_SETTINGS_LANGUAGE
 */

void wxCodeEditorSettingsPanel::OnEditorSettingsLanguageSelected( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;

    SetLanguage(event.GetString());
    ShowStyle(NULL);
    FillStyles();
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_STYLE_SETTINGS_STYLES
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsStylesSelected( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;

    wxString sel = event.GetString();
    ShowStyle(sel);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_FOREGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsForegroundSelected( wxCommandEvent& WXUNUSED(event) )
{
    if (GetNoUpdate())
        return;
    
    TransferForegroundColourFromWindow();
    UpdateColours();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_FOREGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsForegroundUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (GetNoUpdate())
        return;

    TransferForegroundColourFromWindow();
    UpdateColours();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_FOREGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsHexForegroundClick( wxCommandEvent& WXUNUSED(event) )
{
    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    if (m_currentStyle)
    {
        wxString caption = _("Please choose a foreground colour");
        wxColour oldColour = m_currentStyle->GetColour(m_currentStyle->m_foregroundColour);
        wxColour colour = UIUtilities::GetColourFromUserEx(wxGetTopLevelParent(this), oldColour, caption) ;
        if (colour.Ok())
        {
            m_currentStyle->m_foregroundColour = m_currentStyle->GetColourHex(colour);
            foregroundCombo->SetValue(m_currentStyle->m_foregroundColour);
            TransferForegroundColourFromWindow();
            UpdateColours();
        }
    }
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_BACKGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsBackgroundSelected( wxCommandEvent& WXUNUSED(event) )
{
    if (GetNoUpdate())
        return;

    TransferBackgroundColourFromWindow();
    UpdateColours();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_BACKGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsBackgroundUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (GetNoUpdate())
        return;

    TransferBackgroundColourFromWindow();
    UpdateColours();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_BACKGROUND
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsHexBackgroundClick( wxCommandEvent& WXUNUSED(event) )
{
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);
    if (m_currentStyle)
    {
        wxString caption = _("Please choose a background colour");
        wxColour oldColour = m_currentStyle->GetColour(m_currentStyle->m_backgroundColour);
        wxColour colour = UIUtilities::GetColourFromUserEx(wxGetTopLevelParent(this), oldColour, caption) ;
        if (colour.Ok())
        {
            m_currentStyle->m_backgroundColour = m_currentStyle->GetColourHex(colour);
            backgroundCombo->SetValue(m_currentStyle->m_backgroundColour);
            TransferBackgroundColourFromWindow();
            UpdateColours();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsApplyDefaultToAllClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentStyle)
    {
        wxCodeEditorStyle* style = m_editorStyleSettings->FindStyle(wxT("Default"));
        if (style)
        {
            wxString backgroundColour = style->m_backgroundColour;
            for (size_t i = 0; i < m_editorStyleSettings->GetCount(); i++)
            {
                wxCodeEditorStyle* s = m_editorStyleSettings->GetStyle(i);
                if (s != style)
                {
                    s->m_backgroundColour = backgroundColour;
                }
            }
            ShowStyle(m_currentStyle);
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsRestoreDefaultsClick( wxCommandEvent& WXUNUSED(event) )
{
    if (wxYES == wxMessageBox(_("Restore all styles to default settings?"), _("Restore default styles"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
    {
        ShowStyle(NULL);

        delete m_editorStyleSettings;
        m_editorStyleSettings = new wxCodeEditorStyleSettings;
        m_editorStyleSettings->InitialiseStyles();
        FillStyles();
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsRestoreDefaultsSelectedClick( wxCommandEvent& event )
{
    if (m_currentStyle)
    {
        wxString name = m_currentStyle->m_name;

        wxCodeEditorStyleSettings* defaultSettings = new wxCodeEditorStyleSettings;
        defaultSettings->InitialiseStyles();

        wxCodeEditorStyle* style = defaultSettings->FindStyle(name);
        if (style)
        {
            *m_currentStyle = *style;
            ShowStyle(m_currentStyle);
        }

        delete defaultSettings;
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_FONT_TO_ALL
 */

void wxCodeEditorSettingsPanel::OnStyleSettingsApplyDefaultFontToAllClick( wxCommandEvent& event )
{
    if (m_currentStyle)
    {
        wxCodeEditorStyle* style = m_editorStyleSettings->FindStyle(wxT("Default"));
        if (style)
        {
            wxCodeEditorStyle* oldStyle = m_currentStyle;
            ShowStyle(NULL);
            wxString facename = style->m_faceName;
            int pointSize = style->m_fontSize;
            wxFont font = style->GetFont(m_globalSettings);
            //int newPointSize = font.GetPointSize();
            for (size_t i = 0; i < m_editorStyleSettings->GetCount(); i++)
            {
                wxCodeEditorStyle* s = m_editorStyleSettings->GetStyle(i);
                if (s != style)
                {
                    s->m_faceName = facename;
                    s->m_fontSize = pointSize;
                }
            }
            m_styleFont = font;

            ShowStyle(oldStyle);
        }
    }
}

