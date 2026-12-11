/////////////////////////////////////////////////////////////////////////////
// Name:        wbstylespage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/22/04 17:23:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"
#include "wx/colordlg.h"

////@begin includes
////@end includes

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"

#include "dialogblocks.h"
#include "wbutils.h"
#include "wbstylespage.h"
#include "uiutils/fontctrl.h"

////@begin XPM images
////@end XPM images

/*!
 * wbEditorStylesSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbEditorStylesSettingsPage, pmSettingsPage )

/*!
 * wbEditorStylesSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbEditorStylesSettingsPage, pmSettingsPage )

////@begin wbEditorStylesSettingsPage event table entries
    EVT_LISTBOX( ID_STYLE_SETTINGS_STYLES, wbEditorStylesSettingsPage::OnStyleSettingsStylesSelected )

    EVT_COMBOBOX( ID_STYLE_SETTINGS_FOREGROUND, wbEditorStylesSettingsPage::OnStyleSettingsForegroundSelected )
    EVT_TEXT( ID_STYLE_SETTINGS_FOREGROUND, wbEditorStylesSettingsPage::OnStyleSettingsForegroundUpdated )

    EVT_BUTTON( ID_STYLE_SETTINGS_HEX_FOREGROUND, wbEditorStylesSettingsPage::OnStyleSettingsHexForegroundClick )

    EVT_COMBOBOX( ID_STYLE_SETTINGS_BACKGROUND, wbEditorStylesSettingsPage::OnStyleSettingsBackgroundSelected )
    EVT_TEXT( ID_STYLE_SETTINGS_BACKGROUND, wbEditorStylesSettingsPage::OnStyleSettingsBackgroundUpdated )

    EVT_BUTTON( ID_STYLE_SETTINGS_HEX_BACKGROUND, wbEditorStylesSettingsPage::OnStyleSettingsHexBackgroundClick )

    EVT_BUTTON( ID_STYLE_SETTINGS_RESTORE_DEFAULTS, wbEditorStylesSettingsPage::OnStyleSettingsRestoreDefaultsClick )

    EVT_BUTTON( ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED, wbEditorStylesSettingsPage::OnStyleSettingsRestoreDefaultsSelectedClick )

    EVT_BUTTON( ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL, wbEditorStylesSettingsPage::OnStyleSettingsApplyDefaultToAllClick )

////@end wbEditorStylesSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbEditorStylesSettingsPage constructors
 */

wbEditorStylesSettingsPage::wbEditorStylesSettingsPage( )
{
    m_editorStyleSettings = NULL;
    m_dontUpdate = false;
}

wbEditorStylesSettingsPage::~wbEditorStylesSettingsPage( )
{
    delete m_editorStyleSettings;
}

wbEditorStylesSettingsPage::wbEditorStylesSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbEditorStylesSettingsPage creator
 */

bool wbEditorStylesSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_editorStyleSettings = new wbEditorStyleSettings(wxGetApp().GetEditorSettings().GetStyleSettings());
    m_currentStyle = NULL;

////@begin wbEditorStylesSettingsPage member initialisation
////@end wbEditorStylesSettingsPage member initialisation

//// @begin wbEditorStylesSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbEditorStylesSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbEditorStylesSettingsPage
 */

void wbEditorStylesSettingsPage::CreateControls()
{    
////@begin wbEditorStylesSettingsPage content construction
    wbEditorStylesSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Editor style settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Set the visual properties for a particular style."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemListBox8Strings;
    wxListBox* itemListBox8 = new wxListBox( itempmSettingsPage1, ID_STYLE_SETTINGS_STYLES, wxDefaultPosition, wxSize(-1, 60), itemListBox8Strings, wxLB_SINGLE );
    itemListBox8->SetHelpText(_("Select a style to preview or edit."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemListBox8->SetToolTip(_("Select a style to preview or edit."));
    itemStaticBoxSizer4->Add(itemListBox8, 1, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itempmSettingsPage1, ID_STYLE_SETTINGS_STATIC, _("&Preview (click to change size, face and style):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxFontSelectorCtrl* itemWindow11 = new wxFontSelectorCtrl( itempmSettingsPage1, ID_STYLE_SETTINGS_PREVIEW, wxDefaultPosition, wxSize(100, 35), 0 );
    itemWindow11->SetHelpText(_("Click to change the font face and size."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemWindow11->SetToolTip(_("Click to change the font face and size."));
    itemStaticBoxSizer4->Add(itemWindow11, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer13, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer14, 1, wxGROW, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itempmSettingsPage1, ID_STYLE_SETTINGS_STATIC, _("&Foreground colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer14->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer14->Add(itemBoxSizer16, 0, wxGROW, 5);

    wxArrayString itemComboBox17Strings;
    wxComboBox* itemComboBox17 = new wxComboBox( itempmSettingsPage1, ID_STYLE_SETTINGS_FOREGROUND, wxEmptyString, wxDefaultPosition, wxSize(130, -1), itemComboBox17Strings, wxCB_DROPDOWN );
    itemComboBox17->SetHelpText(_("Choose or type a text foreground colour."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemComboBox17->SetToolTip(_("Choose or type a text foreground colour."));
    itemBoxSizer16->Add(itemComboBox17, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton18 = new wxButton( itempmSettingsPage1, ID_STYLE_SETTINGS_HEX_FOREGROUND, _("More..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton18->SetHelpText(_("Click to choose an arbitrary colour."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemButton18->SetToolTip(_("Click to choose an arbitrary colour."));
    itemBoxSizer16->Add(itemButton18, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer19, 1, wxGROW, 5);

    wxStaticText* itemStaticText20 = new wxStaticText( itempmSettingsPage1, ID_STYLE_SETTINGS_STATIC, _("&Background colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer19->Add(itemBoxSizer21, 0, wxGROW, 5);

    wxArrayString itemComboBox22Strings;
    wxComboBox* itemComboBox22 = new wxComboBox( itempmSettingsPage1, ID_STYLE_SETTINGS_BACKGROUND, wxEmptyString, wxDefaultPosition, wxSize(130, -1), itemComboBox22Strings, wxCB_DROPDOWN );
    itemComboBox22->SetHelpText(_("Choose or type a background colour."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemComboBox22->SetToolTip(_("Choose or type a background colour."));
    itemBoxSizer21->Add(itemComboBox22, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton23 = new wxButton( itempmSettingsPage1, ID_STYLE_SETTINGS_HEX_BACKGROUND, _("More..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton23->SetHelpText(_("Click to choose an arbitrary colour."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemButton23->SetToolTip(_("Click to choose an arbitrary colour."));
    itemBoxSizer21->Add(itemButton23, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer25, 0, wxGROW, 5);

    wxButton* itemButton26 = new wxButton( itempmSettingsPage1, ID_STYLE_SETTINGS_RESTORE_DEFAULTS, _("Restore style &defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Click to restore all styles to their defaults."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemButton26->SetToolTip(_("Click to restore all styles to their defaults."));
    itemBoxSizer25->Add(itemButton26, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer25->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton28 = new wxButton( itempmSettingsPage1, ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED, _("Restore &selected style defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton28->SetHelpText(_("Click to restore just the selected style to its defaults."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemButton28->SetToolTip(_("Click to restore just the selected style to its defaults."));
    itemBoxSizer25->Add(itemButton28, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton29 = new wxButton( itempmSettingsPage1, ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL, _("Apply Default background to &all"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton29->SetHelpText(_("Click to use Default's background for all styles."));
    if (wbEditorStylesSettingsPage::ShowToolTips())
        itemButton29->SetToolTip(_("Click to use Default's background for all styles."));
    itemStaticBoxSizer4->Add(itemButton29, 0, wxALIGN_CENTER_HORIZONTAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    // Set validators
    itemWindow11->SetValidator( wxFontSelectorValidator(& m_styleFont) );
////@end wbEditorStylesSettingsPage content construction

    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);

    AddColourNames(foregroundCombo);
    AddColourNames(backgroundCombo);

    FillStyles();
}

/// Fill out the styles and set the first one
void wbEditorStylesSettingsPage::FillStyles()
{
    wxListBox* styleListBox = (wxListBox*) FindWindow(ID_STYLE_SETTINGS_STYLES);
    styleListBox->Clear();

    size_t i;
    for (i = 0; i < m_editorStyleSettings->GetCount(); i++)
    {
        wbEditorStyle* style = m_editorStyleSettings->GetStyle(i);
        styleListBox->Append(style->m_name);
    }
    if (styleListBox->GetCount() > 0)
    {
        styleListBox->SetSelection(0);
        ShowStyle(styleListBox->GetString(0));
    }
}

/// ShowStyle
void wbEditorStylesSettingsPage::ShowStyle(wbEditorStyle* style)
{
    if (style != m_currentStyle)
    {
        pmSettingsPage::TransferDataFromWindow();
        TransferBackgroundColourFromWindow();
        TransferForegroundColourFromWindow();
        
        if (m_currentStyle)
            m_currentStyle->ApplyFont(m_styleFont, wxGetApp().GetEditorSettings().GetGlobalSettings());
        
        m_currentStyle = style;
    }
    
    if (style)
    {
        m_styleFont = style->GetFont(wxGetApp().GetEditorSettings().GetGlobalSettings());
//        backgroundCombo->SetValidator(wxGenericValidator(& style->m_backgroundColour));
//        foregroundCombo->SetValidator(wxGenericValidator(& style->m_foregroundColour));

        TransferBackgroundColourToWindow();
        TransferForegroundColourToWindow();

        pmSettingsPage::TransferDataToWindow();

        UpdateColours();

    }
    else
    {
//        backgroundCombo->SetValidator(wxDefaultValidator);
//        foregroundCombo->SetValidator(wxDefaultValidator);
    }
}

void wbEditorStylesSettingsPage::ShowStyle(const wxString& name)
{
    wbEditorStyle* style = m_editorStyleSettings->FindStyle(name);
    if (style)
        ShowStyle(style);
}

/// Update the colours in the font window
void wbEditorStylesSettingsPage::UpdateColours(bool refresh)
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

bool wbEditorStylesSettingsPage::TransferForegroundColourToWindow()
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

bool wbEditorStylesSettingsPage::TransferForegroundColourFromWindow()
{
    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    if (m_currentStyle)
    {
        m_currentStyle->m_foregroundColour = foregroundCombo->GetValue();
    }
    return true;
}

bool wbEditorStylesSettingsPage::TransferBackgroundColourToWindow()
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

bool wbEditorStylesSettingsPage::TransferBackgroundColourFromWindow()
{
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);
    if (m_currentStyle)
    {
        m_currentStyle->m_backgroundColour = backgroundCombo->GetValue();
    }
    return true;
}

/// Transfer data
bool wbEditorStylesSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

    ShowStyle(NULL);

    if (!(*m_editorStyleSettings == wxGetApp().GetEditorSettings().GetStyleSettings()))
    {
        wxGetApp().GetEditorSettings().GetStyleSettings() = *m_editorStyleSettings;

        // Apply styles to all editors
        wbCodeEditorCtrl::ApplySettingsGlobally(wxGetApp().GetEditorSettings());
    }

    return true;
}

bool wbEditorStylesSettingsPage::TransferDataToWindow()
{
    pmSettingsPage::TransferDataToWindow();
    return true;
}

/// Add names to combobox
void wbEditorStylesSettingsPage::AddColourNames(wxComboBox* combobox)
{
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
}

/*!
 * Should we show tooltips?
 */

bool wbEditorStylesSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbEditorStylesSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbEditorStylesSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbEditorStylesSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbEditorStylesSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbEditorStylesSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbEditorStylesSettingsPage icon retrieval
}
/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_STYLE_SETTINGS_STYLES
 */

void wbEditorStylesSettingsPage::OnStyleSettingsStylesSelected( wxCommandEvent& event )
{
    wxString sel = event.GetString();
    ShowStyle(sel);
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_FOREGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsForegroundSelected( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;
    
    TransferForegroundColourFromWindow();
    UpdateColours();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_FOREGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsForegroundUpdated( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;

    TransferForegroundColourFromWindow();
    UpdateColours();
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_STYLE_SETTINGS_BACKGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsBackgroundSelected( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;

    TransferBackgroundColourFromWindow();
    UpdateColours();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_STYLE_SETTINGS_BACKGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsBackgroundUpdated( wxCommandEvent& event )
{
    if (GetNoUpdate())
        return;

    TransferBackgroundColourFromWindow();
    UpdateColours();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_FOREGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsHexForegroundClick( wxCommandEvent& event )
{
    wxComboBox* foregroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_FOREGROUND);
    if (m_currentStyle)
    {
        wxString caption = _("Please choose a foreground colour");
        wxColour oldColour = m_currentStyle->GetColour(m_currentStyle->m_foregroundColour);
        wxColour colour = wxGetColourFromUserEx(this, oldColour, caption) ;
        if (colour.Ok())
        {
            m_currentStyle->m_foregroundColour = m_currentStyle->GetColourHex(colour);
            foregroundCombo->SetValue(m_currentStyle->m_foregroundColour);
            TransferForegroundColourFromWindow();
            UpdateColours();
        }
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_HEX_BACKGROUND
 */

void wbEditorStylesSettingsPage::OnStyleSettingsHexBackgroundClick( wxCommandEvent& event )
{
    wxComboBox* backgroundCombo = (wxComboBox*) FindWindow(ID_STYLE_SETTINGS_BACKGROUND);
    if (m_currentStyle)
    {
        wxString caption = _("Please choose a background colour");
        wxColour oldColour = m_currentStyle->GetColour(m_currentStyle->m_backgroundColour);
        wxColour colour = wxGetColourFromUserEx(this, oldColour, caption) ;
        if (colour.Ok())
        {
            m_currentStyle->m_backgroundColour = m_currentStyle->GetColourHex(colour);
            backgroundCombo->SetValue(m_currentStyle->m_backgroundColour);
            TransferBackgroundColourFromWindow();
            UpdateColours();
        }
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS
 */

void wbEditorStylesSettingsPage::OnStyleSettingsRestoreDefaultsClick( wxCommandEvent& event )
{
    if (wxYES == wxMessageBox(_("Restore all styles to default settings?"), _("Restore default styles"), wxYES_NO|wxICON_QUESTION, this))
    {
        ShowStyle(NULL);

        delete m_editorStyleSettings;
        m_editorStyleSettings = new wbEditorStyleSettings;
        m_editorStyleSettings->InitialiseStyles();
        FillStyles();
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_RESTORE_DEFAULTS_SELECTED
 */

void wbEditorStylesSettingsPage::OnStyleSettingsRestoreDefaultsSelectedClick( wxCommandEvent& event )
{
    if (m_currentStyle)
    {
        wxString name = m_currentStyle->m_name;

        wbEditorStyleSettings* defaultSettings = new wbEditorStyleSettings;
        defaultSettings->InitialiseStyles();

        wbEditorStyle* style = defaultSettings->FindStyle(name);
        if (style)
        {
            *m_currentStyle = *style;
            ShowStyle(m_currentStyle);
        }

        delete defaultSettings;
    }
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_STYLE_SETTINGS_APPLY_DEFAULT_TO_ALL
 */

void wbEditorStylesSettingsPage::OnStyleSettingsApplyDefaultToAllClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentStyle)
    {
        wbEditorStyle* style = m_editorStyleSettings->FindStyle(wxT("Default"));
        if (style)
        {
            wxString backgroundColour = style->m_backgroundColour;
            for (size_t i = 0; i < m_editorStyleSettings->GetCount(); i++)
            {
                wbEditorStyle* s = m_editorStyleSettings->GetStyle(i);
                if (s != style)
                {
                    s->m_backgroundColour = backgroundColour;
                }
            }
            ShowStyle(m_currentStyle);
        }
    }
}
