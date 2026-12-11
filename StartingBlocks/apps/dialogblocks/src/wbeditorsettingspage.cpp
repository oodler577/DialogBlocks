/////////////////////////////////////////////////////////////////////////////
// Name:        wbeditorsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 16:34:04
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"

#include "dialogblocks.h"
#include "wbutils.h"
#include "wbeditorsettingspage.h"
#include "uiutils/fontctrl.h"

////@begin XPM images
////@end XPM images

/*!
 * wbEditorSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbEditorSettingsPage, pmSettingsPage )

/*!
 * wbEditorSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbEditorSettingsPage, pmSettingsPage )

////@begin wbEditorSettingsPage event table entries
    EVT_CHOICE( ID_EDITOR_SETTINGS_LANGUAGE, wbEditorSettingsPage::OnEditorSettingsLanguageSelected )

////@end wbEditorSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbEditorSettingsPage constructors
 */

wbEditorSettingsPage::wbEditorSettingsPage( )
{
    m_family = wxTELETYPE;
}

wbEditorSettingsPage::wbEditorSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbConfigurationSettingsPage creator
 */

bool wbEditorSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    // We need to store a copy of the global editor settings,
    // and apply changes if required.
    m_globalSettings = wxGetApp().GetEditorSettings().GetGlobalSettings();
    m_languages = wxGetApp().GetEditorSettings().GetLanguageSettings();

    int fontFamily = wxMODERN;
    if (!wxGetApp().GetEditorSettings().GetGlobalSettings().m_faceName.IsEmpty())
        fontFamily = wxDEFAULT;

//    m_editorFont = wxFont(wxGetApp().GetEditorSettings().GetGlobalSettings().m_pointSize, fontFamily, wxNORMAL, wxNORMAL, false, wxGetApp().GetEditorSettings().GetGlobalSettings().m_faceName);

    // For reference
//    m_oldFont = wxFont(wxGetApp().GetEditorSettings().GetGlobalSettings().m_pointSize, fontFamily, wxNORMAL, wxNORMAL, false, wxGetApp().GetEditorSettings().GetGlobalSettings().m_faceName);

////@begin wbEditorSettingsPage member initialisation
    m_previewCtrl = NULL;
////@end wbEditorSettingsPage member initialisation

//// @begin wbEditorSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbEditorSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbConfigurationSettingsPage
 */

void wbEditorSettingsPage::CreateControls()
{    
////@begin wbEditorSettingsPage content construction
    wbEditorSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Language settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice7Strings;
    wxChoice* itemChoice7 = new wxChoice( itempmSettingsPage1, ID_EDITOR_SETTINGS_LANGUAGE, wxDefaultPosition, wxDefaultSize, itemChoice7Strings, 0 );
    itemChoice7->SetHelpText(_("Select a language."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemChoice7->SetToolTip(_("Select a language."));
    itemStaticBoxSizer4->Add(itemChoice7, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Font (click to change):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_previewCtrl = new wxFontSelectorCtrl( itempmSettingsPage1, ID_EDITOR_SETTINGS_FONT, wxDefaultPosition, wxSize(100, 40), 0 );
    m_previewCtrl->SetHelpText(_("Click to change the language font face and size."));
    if (wbEditorSettingsPage::ShowToolTips())
        m_previewCtrl->SetToolTip(_("Click to change the language font face and size."));
    itemStaticBoxSizer4->Add(m_previewCtrl, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxFlexGridSizer* itemFlexGridSizer12 = new wxFlexGridSizer(0, 2, 0, 0);
    itemFlexGridSizer12->AddGrowableCol(0);
    itemStaticBoxSizer4->Add(itemFlexGridSizer12, 1, wxGROW, 5);

    wxCheckBox* itemCheckBox13 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_HIGHLIGHTING, _("Enable &syntax highlighting"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox13->SetValue(false);
    itemCheckBox13->SetHelpText(_("Check to enable highlighting."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox13->SetToolTip(_("Check to enable highlighting."));
    itemFlexGridSizer12->Add(itemCheckBox13, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox14 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_AUTOINDENT, _("Enable auto-&indent"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox14->SetValue(false);
    itemCheckBox14->SetHelpText(_("Check to indent automatically."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox14->SetToolTip(_("Check to indent automatically."));
    itemFlexGridSizer12->Add(itemCheckBox14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox15 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_WRAP, _("&Word wrap"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox15->SetValue(false);
    itemCheckBox15->SetHelpText(_("Check to switch on word wrapping."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox15->SetToolTip(_("Check to switch on word wrapping."));
    itemFlexGridSizer12->Add(itemCheckBox15, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox16 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_LINE_ENDINGS, _("Show &line endings"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox16->SetValue(false);
    itemCheckBox16->SetHelpText(_("Check to show line endings using special symbols."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox16->SetToolTip(_("Check to show line endings using special symbols."));
    itemFlexGridSizer12->Add(itemCheckBox16, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox17 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_WHITE_SPACE, _("Show &white space"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox17->SetValue(false);
    itemCheckBox17->SetHelpText(_("Check to show white space using special symbols."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox17->SetToolTip(_("Check to show white space using special symbols."));
    itemFlexGridSizer12->Add(itemCheckBox17, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox18 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_SHOW_LINE_NUMBERS, _("Show line &numbers"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox18->SetValue(false);
    itemCheckBox18->SetHelpText(_("Check to show line numbers in the margin."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox18->SetToolTip(_("Check to show line numbers in the margin."));
    itemFlexGridSizer12->Add(itemCheckBox18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox19 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_USE_TABS, _("Use &tabs"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox19->SetValue(false);
    itemCheckBox19->SetHelpText(_("Check to insert real tabs instead of spaces."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox19->SetToolTip(_("Check to insert real tabs instead of spaces."));
    itemFlexGridSizer12->Add(itemCheckBox19, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer20 = new wxFlexGridSizer(0, 2, 0, 0);
    itemFlexGridSizer20->AddGrowableCol(0);
    itemStaticBoxSizer4->Add(itemFlexGridSizer20, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer20->Add(itemBoxSizer21, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText22 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Tab size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText22, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxSpinCtrl* itemSpinCtrl23 = new wxSpinCtrl( itempmSettingsPage1, ID_EDITOR_SETTINGS_TAB_SIZE, _T("1"), wxDefaultPosition, wxSize(60, -1), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl23->SetHelpText(_("Choose the number of spaces inserted when tab is pressed."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemSpinCtrl23->SetToolTip(_("Choose the number of spaces inserted when tab is pressed."));
    itemBoxSizer21->Add(itemSpinCtrl23, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer20->Add(itemBoxSizer24, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText25 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Indent size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer24->Add(itemStaticText25, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxSpinCtrl* itemSpinCtrl26 = new wxSpinCtrl( itempmSettingsPage1, ID_EDITOR_SETTINGS_INDENT_SIZE, _T("1"), wxDefaultPosition, wxSize(60, -1), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl26->SetHelpText(_("Choose the number of spaces for an indent."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemSpinCtrl26->SetToolTip(_("Choose the number of spaces for an indent."));
    itemBoxSizer24->Add(itemSpinCtrl26, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer27Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Find settings"));
    wxStaticBoxSizer* itemStaticBoxSizer27 = new wxStaticBoxSizer(itemStaticBoxSizer27Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer27, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer27->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxFlexGridSizer* itemFlexGridSizer29 = new wxFlexGridSizer(0, 2, 0, 0);
    itemFlexGridSizer29->AddGrowableCol(0);
    itemStaticBoxSizer27->Add(itemFlexGridSizer29, 1, wxGROW, 5);

    wxCheckBox* itemCheckBox30 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_MATCH_CASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox30->SetValue(false);
    itemCheckBox30->SetHelpText(_("Check to do case-sensitive searching."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox30->SetToolTip(_("Check to do case-sensitive searching."));
    itemFlexGridSizer29->Add(itemCheckBox30, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox31 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_MATCH_WHOLE_WORDS, _("Match &whole words"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox31->SetValue(false);
    itemCheckBox31->SetHelpText(_("Check to match only whole words."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox31->SetToolTip(_("Check to match only whole words."));
    itemFlexGridSizer29->Add(itemCheckBox31, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox32 = new wxCheckBox( itempmSettingsPage1, ID_EDITOR_SETTINGS_REGEX, _("&Regular expressions"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox32->SetValue(false);
    itemCheckBox32->SetHelpText(_("Check to allow regular expressions in the search pattern."));
    if (wbEditorSettingsPage::ShowToolTips())
        itemCheckBox32->SetToolTip(_("Check to allow regular expressions in the search pattern."));
    itemFlexGridSizer29->Add(itemCheckBox32, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    itemCheckBox30->SetValidator( wxGenericValidator(& m_globalSettings.m_findMatchCase) );
    itemCheckBox31->SetValidator( wxGenericValidator(& m_globalSettings.m_findWholeWords) );
    itemCheckBox32->SetValidator( wxGenericValidator(& m_globalSettings.m_findRegularExpression) );
////@end wbEditorSettingsPage content construction

    FillLanguages();
}

/// Fill Languages drop-down box
void wbEditorSettingsPage::FillLanguages()
{
    wxChoice* languageChoice = (wxChoice*) FindWindow(ID_EDITOR_SETTINGS_LANGUAGE);
    size_t i;
    for (i = 0; i < wxGetApp().GetEditorSettings().GetLanguageCount(); i++)
    {
        wbEditorLanguage* lang = wxGetApp().GetEditorSettings().GetLanguage(i);
        languageChoice->Append(lang->m_name);
    }
    if (languageChoice->GetCount() > 0)
    {
        languageChoice->SetSelection(0);
        SetLanguage(languageChoice->GetString(0));
    }
}

/// Set validators for language settings
void wbEditorSettingsPage::SetLanguage(const wxString& langName)
{
    wbEditorLanguage* lang = wxGetApp().GetEditorSettings().FindLanguage(langName);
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
}

/// Transfers data
bool wbEditorSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

#if 0
    bool changed = false;

    if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_pointSize != m_editorFont.GetPointSize())
    {
        m_globalSettings.m_pointSize = m_editorFont.GetPointSize();
        changed = true;
    }

    if (m_oldFont.GetFaceName() != m_editorFont.GetFaceName())
    {
        wxString newFaceName = m_editorFont.GetFaceName();
        m_globalSettings.m_faceName = newFaceName;
        changed = true;
    }

    if (!(m_globalSettings == wxGetApp().GetEditorSettings().GetGlobalSettings()))
        changed = true;

    // Reset all editor windows.
    if (changed)
    {
        wxGetApp().GetEditorSettings().GetGlobalSettings() = m_globalSettings;

        // Apply styles to all editors
        wbCodeEditorCtrl::ApplySettingsGlobally(wxGetApp().GetEditorSettings());
    }
#endif

    if (!(m_globalSettings == wxGetApp().GetEditorSettings().GetGlobalSettings()))
        wxGetApp().GetEditorSettings().GetGlobalSettings() = m_globalSettings;

    if (!(wxGetApp().GetEditorSettings().GetLanguageSettings() == m_languages))
    {
        // Apply language settings to all editors
        wbCodeEditorCtrl::ApplySettingsGlobally(wxGetApp().GetEditorSettings());
    }

    return true;
}

/*!
 * Should we show tooltips?
 */

bool wbEditorSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbEditorSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbEditorSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbEditorSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbEditorSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbEditorSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbEditorSettingsPage icon retrieval
}
/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EDITOR_SETTINGS_LANGUAGE
 */

void wbEditorSettingsPage::OnEditorSettingsLanguageSelected( wxCommandEvent& event )
{
    SetLanguage(event.GetString());
}


