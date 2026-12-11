/////////////////////////////////////////////////////////////////////////////
// Name:        richtextlinkstyledialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/19/2016 4:21:11 PM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "richtextutils/richtextlinkstyledialog.h"
#include "richtextutils/richtextformatdlgex.h"
#include "richtextutils/richtextstyleselectiondialog.h"
#include "uiutils/colourswatch.h"
#include "uiutils/fontctrl.h"
#include "uiutils/uiutils.h"
#include "uiutils/checklistbox.h"
#include "codeeditor/codeeditingdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

wxUICustomization* wxRichTextLinkStyleDialog::sm_uiCustomization = NULL;
long               wxRichTextLinkStyleDialog::sm_helpId = -1;

/*
 * wxRichTextLinkStyleDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextLinkStyleDialog, wxDialog )


/*
 * wxRichTextLinkStyleDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextLinkStyleDialog, wxDialog )

////@begin wxRichTextLinkStyleDialog event table entries
    EVT_LISTBOX( ID_RICHTEXTLINKSTYLEDIALOG_STYLES, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStylesSelected )
    EVT_CHECKLISTBOX( ID_RICHTEXTLINKSTYLEDIALOG_STYLES, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStylesToggled )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_ADD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_ADD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddUpdate )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_DELETE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_DELETE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDeleteUpdate )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_RENAME, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogRenameClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_RENAME, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogRenameUpdate )
#if defined(__NONE__)
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogShowCssClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogShowCssUpdate )
#endif

    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_STANDARD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStandardClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_STANDARD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStandardUpdate )
    EVT_COMBOBOX( ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogSelectorSelected )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogSelectorUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_APPLYTOALL, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogApplytoallUpdate )
    EVT_COMBOBOX( ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogUnderliningSelected )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogUnderliningUpdate )
    EVT_COMBOBOX( ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourSelected )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourUpdate )
    EVT_TEXT( ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourHexTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourHexUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourSwatchUpdate )
    EVT_COMBOBOX( ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourSelected )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourUpdate )
    EVT_TEXT( ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourHexTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourHexUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourSwatchUpdate )
    EVT_CHECKBOX( ID_RICHTEXTLINKSTYLEDIALOG_BOLD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBoldClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_BOLD, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBoldUpdate )
    EVT_CHECKBOX( ID_RICHTEXTLINKSTYLEDIALOG_ITALIC, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogItalicClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_ITALIC, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogItalicUpdate )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_MORE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogMoreClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_MORE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogMoreUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_ADDITIONALPROPERTIES, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAdditionalpropertiesUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_CHARACTER_STYLES, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogCharacterStylesUpdate )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddCstyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddCstyleUpdate )
    EVT_BUTTON( ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddPstyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddPstyleUpdate )
    EVT_COMBOBOX( ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleSelected )
    EVT_TEXT( ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextLinkStyleDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextLinkStyleDialog::OnHelpUpdate )
////@end wxRichTextLinkStyleDialog event table entries

    EVT_COLOUR_SWATCH_CHANGED(ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH, wxRichTextLinkStyleDialog::OnTextColourSwatchChanged)
    EVT_COLOUR_SWATCH_CHANGED(ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH, wxRichTextLinkStyleDialog::OnBackgroundColourSwatchChanged)

    EVT_COMBOBOX(wxID_ANY, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleSelected)
    EVT_TEXT(wxID_ANY, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleUpdated)
    EVT_UPDATE_UI(wxID_ANY, wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleUpdate)

END_EVENT_TABLE()

/*
 * wxRichTextLinkStyleDialog constructors
 */

wxRichTextLinkStyleDialog::wxRichTextLinkStyleDialog()
{
    Init();
}

wxRichTextLinkStyleDialog::wxRichTextLinkStyleDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextLinkStyleDialog creator
 */

bool wxRichTextLinkStyleDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextLinkStyleDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextLinkStyleDialog creation
    return true;
}

/*
 * wxRichTextLinkStyleDialog destructor
 */

wxRichTextLinkStyleDialog::~wxRichTextLinkStyleDialog()
{
////@begin wxRichTextLinkStyleDialog destruction
////@end wxRichTextLinkStyleDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextLinkStyleDialog::Init()
{
    m_linkStyles = NULL;
    m_disableUpdates = false;
    m_currentStyle = -1;
    m_currentSelector = 0;
    m_canShowGlobalSelections = true;
    m_canShowDocumentSelections = true;
    m_isReadOnly = false;
    m_styleSheet = NULL;
    
////@begin wxRichTextLinkStyleDialog member initialisation
    m_stylesPage = NULL;
    m_stylesCtrl = NULL;
    m_previewCtrl = NULL;
    m_selectorCtrl = NULL;
    m_applyToAllCtrl = NULL;
    m_underliningModeCtrl = NULL;
    m_textColourModeCtrl = NULL;
    m_textColourHexCtrl = NULL;
    m_textColourSwatch = NULL;
    m_bgColourModeCtrl = NULL;
    m_bgColourHexCtrl = NULL;
    m_bgColourSwatch = NULL;
    m_boldCtrl = NULL;
    m_italicCtrl = NULL;
    m_additionalPropertiesCtrl = NULL;
    m_characterStylesCtrl = NULL;
    m_defaultsPage = NULL;
    m_defaultsGridSizer = NULL;
    m_defaultDocumentLinkStyleCtrl = NULL;
    m_documentNameCtrl = NULL;
////@end wxRichTextLinkStyleDialog member initialisation
}

/*
 * Control creation for wxRichTextLinkStyleDialog
 */

void wxRichTextLinkStyleDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextLinkStyleDialog content construction
    wxRichTextLinkStyleDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook4 = new wxNotebook( itemDialog1, ID_RICHTEXTLINKSTYLEDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_stylesPage = new wxPanel( itemNotebook4, ID_RICHTEXTLINKSTYLEDIALOG_STYLES_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_stylesPage->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_stylesPage->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText8 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&Link styles:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer9, 1, wxGROW, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxArrayString m_stylesCtrlStrings;
    m_stylesCtrl = new wxCheckListBoxEx( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_STYLES, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(233, 62)), m_stylesCtrlStrings, wxLB_SINGLE );
    itemBoxSizer9->Add(m_stylesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer11, 0, wxGROW, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxButton* itemButton12 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Adds a new item."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Adds a new item."));
    itemBoxSizer11->Add(itemButton12, 0, wxGROW|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer11->Add(itemButton13, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_RENAME, _("&Rename"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Renames the selected item."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Renames the selected item."));
    itemBoxSizer11->Add(itemButton14, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxButton* itemButton15 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS, _("Show C&SS"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Previews the CSS for the selected styles."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Previews the CSS for the selected styles."));
    itemBoxSizer11->Add(itemButton15, 0, wxGROW|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
#endif

    wxButton* itemButton16 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_STANDARD, _("&Standard"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Creates some standard link styles."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Creates some standard link styles."));
    itemBoxSizer11->Add(itemButton16, 0, wxGROW|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer18 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer7->Add(itemFlexGridSizer18, 0, wxGROW, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText19 = new wxStaticText( m_stylesPage, wxID_STATIC, _("Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_previewCtrl = new wxFontSelectorCtrl( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_PREVIEW, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(67, 17)), wxSIMPLE_BORDER );
    itemFlexGridSizer18->Add(m_previewCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemFlexGridSizer18->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxTOP, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemFlexGridSizer18->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxTOP, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText23 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&State:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText23, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer18->Add(itemBoxSizer24, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxArrayString m_selectorCtrlStrings;
    m_selectorCtrlStrings.Add(_("Normal"));
    m_selectorCtrlStrings.Add(_("Visited"));
    m_selectorCtrlStrings.Add(_("Hover"));
    m_selectorCtrlStrings.Add(_("Active"));
    m_selectorCtrl = new wxComboBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR, _("Normal"), wxDefaultPosition, wxDefaultSize, m_selectorCtrlStrings, wxCB_READONLY );
    m_selectorCtrl->SetStringSelection(_("Normal"));
    m_selectorCtrl->SetHelpText(_("Selects one of four visual states for the current link style."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_selectorCtrl->SetToolTip(_("Selects one of four visual states for the current link style."));
    itemBoxSizer24->Add(m_selectorCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemBoxSizer24->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_applyToAllCtrl = new wxCheckBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_APPLYTOALL, _("&Apply changes to all states"), wxDefaultPosition, wxDefaultSize, 0 );
    m_applyToAllCtrl->SetValue(true);
    m_applyToAllCtrl->SetHelpText(_("Check to edit all states simultaneously."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_applyToAllCtrl->SetToolTip(_("Check to edit all states simultaneously."));
    itemBoxSizer24->Add(m_applyToAllCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText28 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&Underlining:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText28, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer18->Add(itemBoxSizer29, 1, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxArrayString m_underliningModeCtrlStrings;
    m_underliningModeCtrlStrings.Add(_("Default"));
    m_underliningModeCtrlStrings.Add(_("None"));
    m_underliningModeCtrlStrings.Add(_("Underlined"));
    m_underliningModeCtrl = new wxComboBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING, _("Default"), wxDefaultPosition, wxDefaultSize, m_underliningModeCtrlStrings, wxCB_READONLY );
    m_underliningModeCtrl->SetStringSelection(_("Default"));
    m_underliningModeCtrl->SetHelpText(_("Underlining mode."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_underliningModeCtrl->SetToolTip(_("Underlining mode."));
    itemBoxSizer29->Add(m_underliningModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText31 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&Text colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText31, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer18->Add(itemBoxSizer32, 1, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxArrayString m_textColourModeCtrlStrings;
    m_textColourModeCtrlStrings.Add(_("Default"));
    m_textColourModeCtrlStrings.Add(_("None"));
    m_textColourModeCtrlStrings.Add(_("Specified"));
    m_textColourModeCtrl = new wxComboBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR, _("Default"), wxDefaultPosition, wxDefaultSize, m_textColourModeCtrlStrings, wxCB_READONLY );
    m_textColourModeCtrl->SetStringSelection(_("Default"));
    m_textColourModeCtrl->SetHelpText(_("Colour mode."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_textColourModeCtrl->SetToolTip(_("Colour mode."));
    itemBoxSizer32->Add(m_textColourModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_textColourHexCtrl = new wxTextCtrl( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(53, -1)), 0 );
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_textColourHexCtrl->SetToolTip(_("A 6-digit hex number prefixed by #, or colour name."));
    itemBoxSizer32->Add(m_textColourHexCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_textColourSwatch = new wxColourSwatch( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(53, 12)), wxSIMPLE_BORDER );
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_textColourSwatch->SetToolTip(_("Click to choose a colour."));
    itemBoxSizer32->Add(m_textColourSwatch, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText36 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&Background colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText36, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer37 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer18->Add(itemBoxSizer37, 1, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    wxArrayString m_bgColourModeCtrlStrings;
    m_bgColourModeCtrlStrings.Add(_("Default"));
    m_bgColourModeCtrlStrings.Add(_("None"));
    m_bgColourModeCtrlStrings.Add(_("Specified"));
    m_bgColourModeCtrl = new wxComboBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR, _("Default"), wxDefaultPosition, wxDefaultSize, m_bgColourModeCtrlStrings, wxCB_READONLY );
    m_bgColourModeCtrl->SetStringSelection(_("Default"));
    m_bgColourModeCtrl->SetHelpText(_("Colour mode."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_bgColourModeCtrl->SetToolTip(_("Colour mode."));
    itemBoxSizer37->Add(m_bgColourModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_bgColourHexCtrl = new wxTextCtrl( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(53, -1)), 0 );
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_bgColourHexCtrl->SetToolTip(_("A 6-digit hex number prefixed by #, or colour name."));
    itemBoxSizer37->Add(m_bgColourHexCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_bgColourSwatch = new wxColourSwatch( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH, wxDefaultPosition, wxDLG_UNIT(m_stylesPage, wxSize(53, 12)), wxSIMPLE_BORDER );
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_bgColourSwatch->SetToolTip(_("Click to choose a colour."));
    itemBoxSizer37->Add(m_bgColourSwatch, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemFlexGridSizer18->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer18->Add(itemBoxSizer42, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    m_boldCtrl = new wxCheckBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_BOLD, _("&Bold"), wxDefaultPosition, wxDefaultSize, 0 );
    m_boldCtrl->SetValue(false);
    m_boldCtrl->SetHelpText(_("Bold formatting."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_boldCtrl->SetToolTip(_("Bold formatting."));
    itemBoxSizer42->Add(m_boldCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_italicCtrl = new wxCheckBox( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_ITALIC, _("&Italic"), wxDefaultPosition, wxDefaultSize, 0 );
    m_italicCtrl->SetValue(false);
    m_italicCtrl->SetHelpText(_("Italic formatting."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_italicCtrl->SetToolTip(_("Italic formatting."));
    itemBoxSizer42->Add(m_italicCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemBoxSizer42->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxButton* itemButton46 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_MORE, _("&More"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton46->SetHelpText(_("Specifies additional formatting."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton46->SetToolTip(_("Specifies additional formatting."));
    itemBoxSizer42->Add(itemButton46, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText47 = new wxStaticText( m_stylesPage, wxID_STATIC, _("Additional CSS &properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer18->Add(itemStaticText47, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    m_additionalPropertiesCtrl = new wxTextCtrl( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_ADDITIONALPROPERTIES, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_additionalPropertiesCtrl->SetHelpText(_("Further properties for this style and selector."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_additionalPropertiesCtrl->SetToolTip(_("Further properties for this style and selector."));
    itemFlexGridSizer18->Add(m_additionalPropertiesCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemFlexGridSizer18->AddGrowableCol(1);

    itemBoxSizer7->Add(wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x, wxDLG_UNIT(m_stylesPage, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText50 = new wxStaticText( m_stylesPage, wxID_STATIC, _("&Associated character and paragraph styles:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText50->Wrap(wxDLG_UNIT(m_stylesPage, wxSize(280, -1)).x);
    itemBoxSizer7->Add(itemStaticText50, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer51 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer51, 0, wxGROW, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);
    m_characterStylesCtrl = new wxTextCtrl( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_CHARACTER_STYLES, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_characterStylesCtrl->SetHelpText(_("Style names this link style should be applied to."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_characterStylesCtrl->SetToolTip(_("Style names this link style should be applied to."));
    itemBoxSizer51->Add(m_characterStylesCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxButton* itemButton53 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE, _("+C"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton53->SetHelpText(_("Add a character style."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton53->SetToolTip(_("Add a character style."));
    itemBoxSizer51->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    wxButton* itemButton54 = new wxButton( m_stylesPage, ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE, _("+P"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton54->SetHelpText(_("Add a paragraph style."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton54->SetToolTip(_("Add a paragraph style."));
    itemBoxSizer51->Add(itemButton54, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_stylesPage, wxSize(3, -1)).x);

    itemNotebook4->AddPage(m_stylesPage, _("Styles"));

    m_defaultsPage = new wxPanel( itemNotebook4, ID_RICHTEXTLINKSTYLEDIALOG_DEFAULTS_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    m_defaultsPage->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer56 = new wxBoxSizer(wxVERTICAL);
    m_defaultsPage->SetSizer(itemBoxSizer56);

    wxBoxSizer* itemBoxSizer57 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer56->Add(itemBoxSizer57, 1, wxGROW|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText58 = new wxStaticText( m_defaultsPage, wxID_STATIC, _("Set the link styles for these categories. Categories that are unspecified will show formatting from more general categories."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText58->Wrap(wxDLG_UNIT(m_defaultsPage, wxSize(280, -1)).x);
    itemBoxSizer57->Add(itemStaticText58, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);

    m_defaultsGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer57->Add(m_defaultsGridSizer, 0, wxGROW|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText60 = new wxStaticText( m_defaultsPage, wxID_STATIC, _("The current document:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_defaultsGridSizer->Add(itemStaticText60, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);

    wxArrayString m_defaultDocumentLinkStyleCtrlStrings;
    m_defaultDocumentLinkStyleCtrl = new wxComboBox( m_defaultsPage, ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_defaultsPage, wxSize(107, -1)), m_defaultDocumentLinkStyleCtrlStrings, wxCB_DROPDOWN );
    m_defaultDocumentLinkStyleCtrl->SetHelpText(_("The default link style for the current document."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        m_defaultDocumentLinkStyleCtrl->SetToolTip(_("The default link style for the current document."));
    m_defaultsGridSizer->Add(m_defaultDocumentLinkStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);

    itemBoxSizer57->Add(wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x, wxDLG_UNIT(m_defaultsPage, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_HORIZONTAL|wxTOP, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);

    m_documentNameCtrl = new wxStaticText( m_defaultsPage, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_documentNameCtrl->Wrap(wxDLG_UNIT(m_defaultsPage, wxSize(173, -1)).x);
    itemBoxSizer57->Add(m_documentNameCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_defaultsPage, wxSize(3, -1)).x);

    itemNotebook4->AddPage(m_defaultsPage, _("Defaults"));

    itemBoxSizer3->Add(itemNotebook4, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer64 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer64, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton65 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton65->SetDefault();
    itemButton65->SetHelpText(_("Confirms your changes."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton65->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer64->AddButton(itemButton65);

    wxButton* itemButton66 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton66->SetHelpText(_("Cancels this operation."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton66->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer64->AddButton(itemButton66);

    wxButton* itemButton67 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton67->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextLinkStyleDialog::ShowToolTips())
        itemButton67->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer64->AddButton(itemButton67);

    itemStdDialogButtonSizer64->Realize();

////@end wxRichTextLinkStyleDialog content construction

    m_previewCtrl->Disable();
    
    if (m_canShowDocumentSelections && !m_documentName.IsEmpty())
    {
        wxString str(_("Document:"));
        str << wxT(" ") << m_documentName;
        str.Replace(wxT("&"), wxT("&&"));
        m_documentNameCtrl->SetLabel(str);
        m_documentNameCtrl->Wrap(HiDPI::Scale(420, this));
    }
    
    size_t i;
    for (i = 0; i < m_linkStyles->GetDefaultStyleNames().GetCount(); i++)
    {
        wxString defaultStyleName(m_linkStyles->GetDefaultStyleNames()[i]);
        
        wxStaticText* staticCtrl = new wxStaticText( m_defaultsPage, wxID_STATIC, wxString(wxGetTranslation(defaultStyleName)) + wxT(":"), wxDefaultPosition, wxDefaultSize, 0 );
        m_defaultsGridSizer->Add(staticCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(this, wxSize(3, -1)).x);

        wxArrayString strings;
        wxComboBox* comboBox = new wxComboBox( m_defaultsPage, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(this, wxSize(107, -1)), strings, wxCB_DROPDOWN );
        comboBox->SetName(defaultStyleName);
    
        m_defaultsGridSizer->Add(comboBox, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(this, wxSize(3, -1)).x);
    }

    m_previewCtrl->SetBackgroundColour(*wxWHITE);
    m_previewCtrl->SetTextBackgroundColour(*wxWHITE);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextLinkStyleDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Fills the style list control
void wxRichTextLinkStyleDialog::FillStyles()
{
    int sel = m_currentStyle;
    
    m_stylesCtrl->Freeze();
    m_stylesCtrl->Clear();
    
    if (m_linkStyles)
    {
        size_t i;
        for (i = 0; i < m_linkStyles->GetCount(); i++)
        {
            wxString name(m_linkStyles->GetStyles()[i].GetName());
            m_stylesCtrl->Append(name);
            m_stylesCtrl->Check(i, m_linkStyles->GetStyles()[i].IsEnabled());
        }
    }
    
    m_stylesCtrl->Thaw();
    
    if (sel != -1 && (sel < (int) m_stylesCtrl->GetCount()))
    {
        m_stylesCtrl->SetSelection(sel);
    }
    else
    {
        m_stylesCtrl->SetSelection(-1);
    }
}

// Show the preview
void wxRichTextLinkStyleDialog::ShowPreview()
{
    wxFontData fontData;
    wxFont font(*wxNORMAL_FONT);
    wxColour colour(wxColour(128,128,255));

    m_previewCtrl->SetTextBackgroundColour(wxColour());

    wxString text(_("Sample Link"));

    if (m_currentStyle == -1 || m_currentSelector == -1)
        text = wxEmptyString;
    else
    {
        const wxRichTextLinkStyleSelector& sel(m_linkStyles->GetStyles()[m_currentStyle].GetSelectors()[m_currentSelector]);
        if (sel.GetAttr().HasTextEffect(wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS) && 
            sel.GetAttr().GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
        {
            text.UpperCase();
        }

        if (m_underliningModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_None)
            font.SetUnderlined(true);

        if (m_textColourModeCtrl->GetSelection() == wxRichTextLinkStyleSelector::Mode_Specified)
        {
            colour.Set(m_textColourHexCtrl->GetValue());
        }
        else if (m_textColourModeCtrl->GetSelection() == wxRichTextLinkStyleSelector::Mode_None)
        {
            colour = *wxBLACK;
        }

        if (m_bgColourModeCtrl->GetSelection() == wxRichTextLinkStyleSelector::Mode_Specified)
        {
            wxColour col;
            col.Set(m_bgColourHexCtrl->GetValue());
            m_previewCtrl->SetTextBackgroundColour(col);
        }
    }

    if (m_boldCtrl->GetValue())
        font.SetWeight(wxFONTWEIGHT_BOLD);

    if (m_italicCtrl->GetValue())
        font.SetStyle(wxFONTSTYLE_ITALIC);

    fontData.SetChosenFont(font);
    fontData.SetColour(colour);

    m_previewCtrl->SetFontData(fontData);
    m_previewCtrl->SetSampleText(text);
    m_previewCtrl->Refresh();
}

// Update a default style control
void wxRichTextLinkStyleDialog::UpdateDefaultStyle(wxComboBox* ctrl, const wxString& defaultValue)
{
    ctrl->Freeze();
    ctrl->Clear();
    wxArrayString arr(m_linkStyles->GetStyleNames());
    arr.Insert(wxT("(none)"), 0);
    ctrl->Append(arr);
    ctrl->Thaw();

    if (defaultValue.IsEmpty() || defaultValue == wxT("(none)"))
        ctrl->SetSelection(0);
    else if (ctrl->FindString(defaultValue) != wxNOT_FOUND)
        ctrl->SetSelection(ctrl->FindString(defaultValue));
    else
        ctrl->SetValue(defaultValue);
}

// Update the default styles controls
void wxRichTextLinkStyleDialog::UpdateDefaultStyles(bool disableUpdates)
{
    if (disableUpdates)
        m_disableUpdates = true;

    if (m_canShowDocumentSelections)
    {
        UpdateDefaultStyle(m_defaultDocumentLinkStyleCtrl, m_defaultDocumentLinkStyle);
    }

    size_t i;
    for (i = 0; i < m_linkStyles->GetDefaultStyleNames().GetCount(); i++)
    {
        wxString defaultStyleName(m_linkStyles->GetDefaultStyleNames()[i]);
        wxString defaultValue = m_linkStyles->GetDefaultStyle(defaultStyleName);
        wxComboBox* comboBox = wxDynamicCast(m_defaultsPage->FindWindowByName(defaultStyleName), wxComboBox);
        
        if (comboBox)
        {
            UpdateDefaultStyle(comboBox, defaultValue);
        }
    }
#if 0
    if (m_canShowGlobalSelections)
    {
        UpdateDefaultStyle(m_defaultProjectLinkStyleCtrl, m_linkStyles->GetDefaultStyleName());
    }

    UpdateDefaultStyle(m_defaultXRefLinkStyleCtrl, m_linkStyles->GetDefaultCrossReferenceStyleName());
#endif

    if (disableUpdates)
        m_disableUpdates = false;
}

// Data transfer
bool wxRichTextLinkStyleDialog::TransferDataToWindow()
{
    if (m_linkStyles && m_linkStyles->GetCount() > 0)
        m_currentStyle = 0;
    else
        m_currentStyle = -1;

    m_disableUpdates = true;
    FillStyles();
    m_disableUpdates = false;

    TransferStyleDataToWindow();

    m_disableUpdates = true;

    m_applyToAllCtrl->SetValue(DetermineSyncSelectors(m_currentStyle));
    UpdateDefaultStyles(false);

    m_disableUpdates = false;

    return wxDialog::TransferDataToWindow();
}

bool wxRichTextLinkStyleDialog::TransferDataFromWindow()
{
    TransferStyleDataFromWindow();

    return wxDialog::TransferDataFromWindow();
}

// Data transfer for the style/selector data
bool wxRichTextLinkStyleDialog::TransferStyleDataToWindow()
{
    m_disableUpdates = true;

    // Set selector to Link
    int selectorIdx = m_currentSelector;

    int sel = m_currentStyle;

    if ((sel == wxNOT_FOUND) || (sel >= (int) m_linkStyles->GetCount()))
    {
        m_underliningModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Default);
        m_textColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Default);
        m_bgColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Default);

        m_textColourHexCtrl->SetValue(wxEmptyString);
        m_bgColourHexCtrl->SetValue(wxEmptyString);

        m_boldCtrl->SetValue(false);
        m_italicCtrl->SetValue(false);

        m_additionalPropertiesCtrl->SetValue(wxEmptyString);
        m_characterStylesCtrl->SetValue(wxEmptyString);

        m_textColourSwatch->SetColour(*wxWHITE);
        m_bgColourSwatch->SetColour(*wxWHITE);
    }
    else
    {
        wxRichTextLinkStyle& style = m_linkStyles->GetStyles()[sel];
        wxRichTextLinkStyleSelector& selector(style.GetSelectors()[selectorIdx]);

        m_underliningModeCtrl->SetSelection(selector.m_underliningMode);
        m_textColourModeCtrl->SetSelection(selector.m_textColourMode);
        m_bgColourModeCtrl->SetSelection(selector.m_bgColourMode);

        m_bgColourHexCtrl->SetValue(selector.m_bgColour);

        m_boldCtrl->SetValue(selector.m_bold);
        m_italicCtrl->SetValue(selector.m_italic);

        m_additionalPropertiesCtrl->SetValue(selector.m_additionalProperties);
        m_characterStylesCtrl->SetValue(style.m_applyToStyles);

        if (selector.m_textColourMode == wxRichTextLinkStyleSelector::Mode_Specified)
        {
            m_textColourHexCtrl->SetValue(selector.m_textColour);
            wxColour colour;
            colour.Set(selector.m_textColour);
            if (!colour.IsOk())
                colour = *wxWHITE;
            m_textColourSwatch->SetColour(colour);
        }
        else
        {
            m_textColourHexCtrl->SetValue(wxEmptyString);
            m_textColourSwatch->SetColour(*wxWHITE);
        }

        if (selector.m_bgColourMode == wxRichTextLinkStyleSelector::Mode_Specified)
        {
            m_bgColourHexCtrl->SetValue(selector.m_bgColour);
            wxColour colour;
            colour.Set(selector.m_bgColour);
            if (!colour.IsOk())
                colour = *wxWHITE;
            m_bgColourSwatch->SetColour(colour);
        }
        else
        {
            m_bgColourHexCtrl->SetValue(wxEmptyString);
            m_bgColourSwatch->SetColour(*wxWHITE);
        }
    }

    ShowPreview();
    
    m_disableUpdates = false;

    return true;
}

bool wxRichTextLinkStyleDialog::TransferStyleDataFromWindow()
{
    // Set selector to Link
    int selectorIdx = m_currentSelector;

    int sel = m_currentStyle;
    if ((sel == wxNOT_FOUND) || (sel >= (int) m_linkStyles->GetCount()))
        return true;

    wxRichTextLinkStyle& style = m_linkStyles->GetStyles()[sel];

    if ((selectorIdx == -1) || (selectorIdx >= ((int) style.GetSelectors().GetCount())))
        return true;

    wxRichTextLinkStyleSelector& selector(style.GetSelectors()[selectorIdx]);

    selector.m_underliningMode = m_underliningModeCtrl->GetSelection();
    selector.m_textColourMode = m_textColourModeCtrl->GetSelection();
    selector.m_bgColourMode = m_bgColourModeCtrl->GetSelection();

    selector.m_textColour = m_textColourHexCtrl->GetValue();
    selector.m_bgColour = m_bgColourHexCtrl->GetValue();

    selector.m_bold = m_boldCtrl->GetValue();
    selector.m_italic = m_italicCtrl->GetValue();

    selector.m_additionalProperties = m_additionalPropertiesCtrl->GetValue();
    style.m_applyToStyles = m_characterStylesCtrl->GetValue();

    // Copy basic attributes into wxRichTextAttr
    selector.ToAttr(selector.m_attr);

    if (SyncSelectors())
    {
        int i;
        for (i = 0; i < 4; i++)
        {
            if (i != selectorIdx)
            {
                style.GetSelectors()[i] = style.GetSelectors()[selectorIdx];
            }
        }
    }

    return true;
}

// Determine whether we can sync selectors based on whether all values are
// currently the same.
bool wxRichTextLinkStyleDialog::DetermineSyncSelectors(int style) const
{
    if (style == -1 || style >= (int) m_linkStyles->GetStyles().GetCount())
        return false;

    const wxRichTextLinkStyle& linkStyle(m_linkStyles->GetStyles()[style]);
    return (linkStyle.GetSelectors()[0] == linkStyle.GetSelectors()[1] &&
        linkStyle.GetSelectors()[0] == linkStyle.GetSelectors()[2] &&
        linkStyle.GetSelectors()[0] == linkStyle.GetSelectors()[3]);
}
    
/*
 * Get bitmap resources
 */

wxBitmap wxRichTextLinkStyleDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextLinkStyleDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextLinkStyleDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextLinkStyleDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextLinkStyleDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextLinkStyleDialog icon retrieval
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STYLES
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStylesSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    
    TransferStyleDataFromWindow();

    m_currentStyle = event.GetSelection();
    
    m_disableUpdates = true;
    TransferStyleDataToWindow();
    m_applyToAllCtrl->SetValue(DetermineSyncSelectors(m_currentStyle));
    m_disableUpdates = false;
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogSelectorSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    TransferStyleDataFromWindow();

    m_currentSelector = event.GetSelection();
    
    m_disableUpdates = true;
    TransferStyleDataToWindow();
    m_disableUpdates = false;
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddClick( wxCommandEvent& event )
{
    wxString name = wxGetTextFromUser(wxString(_("Style")) + wxT(":"), _("Style"), wxEmptyString, wxGetTopLevelParent(this));
    if (name.IsEmpty())
        return;

    int idx = m_linkStyles->FindStyle(name);
    if (idx != -1)
    {
        wxMessageBox(_("Sorry, that name is taken. Please choose another."), wxTheApp->GetAppName(),
            wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        return;
    }

    TransferStyleDataFromWindow();
    
    wxRichTextLinkStyle style;
    style.SetName(name);
    
    m_linkStyles->AddStyle(style);
    m_stylesCtrl->Append(name);
    m_disableUpdates = true;
    m_currentStyle = m_linkStyles->GetCount()-1;
    m_stylesCtrl->SetSelection(m_linkStyles->GetCount()-1);
    m_stylesCtrl->Check(m_currentStyle, true);

    TransferStyleDataToWindow();
    m_applyToAllCtrl->SetValue(DetermineSyncSelectors(m_currentStyle));
    m_disableUpdates = false;

    UpdateDefaultStyles(true);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DELETE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDeleteClick( wxCommandEvent& event )
{
    if (m_currentStyle == -1 || (m_currentStyle >= (int) m_linkStyles->GetStyles().GetCount()))
        return;

    wxString name = m_linkStyles->GetStyles()[m_currentStyle].GetName();
    int ans = wxMessageBox(wxString::Format(_("Delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL|wxICON_QUESTION, wxGetTopLevelParent(this));
    if (ans == wxYES)
    {
        m_disableUpdates = true;

        m_stylesCtrl->Delete(m_currentStyle);
        m_linkStyles->GetStyles().RemoveAt(m_currentStyle);

        if (m_linkStyles->GetCount() == 0)
        {
            m_currentStyle = -1;
        }
        else if (m_currentStyle < int(m_linkStyles->GetStyles().GetCount()-1))
        {
            // m_currentStyle remains the same as still valid
            m_stylesCtrl->SetSelection(m_currentStyle);
        }
        else if (m_currentStyle > 0)
        {
            m_currentStyle --;
            m_stylesCtrl->SetSelection(m_currentStyle);
        }
        else
        {
            m_currentStyle = -1;
        }
        
        TransferStyleDataToWindow();
        m_applyToAllCtrl->SetValue(DetermineSyncSelectors(m_currentStyle));

        m_disableUpdates = false;

        size_t i;
        for (i = 0; i < m_linkStyles->GetDefaultStyleNames().GetCount(); i++)
        {
            wxString n(m_linkStyles->GetDefaultStyleNames()[i]);
            if (m_linkStyles->GetDefaultStyle(n) == name)
                m_linkStyles->SetDefaultStyle(n, wxEmptyString);
        }

        if (m_defaultDocumentLinkStyle == name)
            m_defaultDocumentLinkStyle = wxEmptyString;

        UpdateDefaultStyles(true);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_DELETE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_RENAME
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogRenameClick( wxCommandEvent& event )
{
    if (m_currentStyle == -1 || (m_currentStyle >= (int) m_linkStyles->GetStyles().GetCount()))
        return;

    wxString name = m_linkStyles->GetStyles()[m_currentStyle].GetName();
    wxString newName = wxGetTextFromUser(wxString(_("Style")) + wxT(":"), _("Style"), name, wxGetTopLevelParent(this));

    if (!newName.IsEmpty() && newName != name)
    {
        int idx = m_linkStyles->FindStyle(newName);
        if (idx != -1)
        {
            wxMessageBox(_("Sorry, that name is taken. Please choose another."), wxTheApp->GetAppName(),
                wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }

        m_stylesCtrl->SetString(m_currentStyle, newName);
        m_linkStyles->GetStyles()[m_currentStyle].SetName(newName);

        if (m_defaultDocumentLinkStyle == name)
            m_defaultDocumentLinkStyle = newName;

        size_t i;
        for (i = 0; i < m_linkStyles->GetDefaultStyleNames().GetCount(); i++)
        {
            wxString n(m_linkStyles->GetDefaultStyleNames()[i]);
            if (m_linkStyles->GetDefaultStyle(n) == name)
                m_linkStyles->SetDefaultStyle(n, newName);
        }

#if 0
        if (m_linkStyles->GetDefaultStyleName() == name)
            m_linkStyles->SetDefaultStyleName(newName);

        if (m_linkStyles->GetDefaultCrossReferenceStyleName() == name)
            m_linkStyles->SetDefaultCrossReferenceStyleName(newName);
#endif

        UpdateDefaultStyles(true);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_RENAME
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogRenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS
 */
#if 0
void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogShowCssClick( wxCommandEvent& event )
{
    if (!m_linkStyles)
        return;

    TransferStyleDataFromWindow();
        
    // TODO: pass style sheet
    wxString css = m_linkStyles->WriteCSS(NULL, wxEmptyString);
    wxCodeEditingDialog dialog;
    dialog.SetLanguage(wxT("CSS"));
    dialog.SetCode(css);
    dialog.Create(this, SYMBOL_WXCODEEDITINGDIALOG_IDNAME, _("Styles"));
    dialog.ShowModal();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogShowCssUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}
#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextLinkStyleDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
    {
        GetCustomization()->ShowHelp(GetHelpId(), this);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextLinkStyleDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

void wxRichTextLinkStyleDialog::OnTextColourSwatchChanged(wxColourSwatchEvent& event)
{
    if (m_disableUpdates)
        return;

    if (m_textColourSwatch->GetColour().IsOk())
    {
        wxString str = m_textColourSwatch->GetColour().GetAsString(wxC2S_HTML_SYNTAX);
        m_disableUpdates = true;
        m_textColourHexCtrl->SetValue(str);

        if (m_textColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
            m_textColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Specified);
            
        ShowPreview();
        
        m_disableUpdates = false;
    }

    event.Skip();
}

void wxRichTextLinkStyleDialog::OnBackgroundColourSwatchChanged(wxColourSwatchEvent& event)
{
    if (m_disableUpdates)
        return;

    if (m_bgColourSwatch->GetColour().IsOk())
    {
        wxString str = m_bgColourSwatch->GetColour().GetAsString(wxC2S_HTML_SYNTAX);
        m_disableUpdates = true;
        m_bgColourHexCtrl->SetValue(str);

        if (m_bgColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
            m_bgColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Specified);
            
        ShowPreview();
        
        m_disableUpdates = false;
    }        
        
    event.Skip();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourHexTextUpdated( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    wxColour col(m_textColourHexCtrl->GetValue());
    if (col.IsOk())
    {
        m_disableUpdates = true;
        m_textColourSwatch->SetColour(col);
        m_textColourSwatch->Refresh();
        
        if (m_textColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
            m_textColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Specified);
            
        ShowPreview();
        
        m_disableUpdates = false;
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourHexTextUpdated( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
        
    wxColour col(m_bgColourHexCtrl->GetValue());
    if (col.IsOk())
    {
        m_disableUpdates = true;
        m_bgColourSwatch->SetColour(col);
        m_bgColourSwatch->Refresh();

        if (m_bgColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
            m_bgColourModeCtrl->SetSelection(wxRichTextLinkStyleSelector::Mode_Specified);
        
        ShowPreview();
        
        m_disableUpdates = false;
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogSelectorUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_APPLYTOALL
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogApplytoallUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogUnderliningUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourHexUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourSwatchUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourHexUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourSwatchUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADDITIONALPROPERTIES
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAdditionalpropertiesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_CHARACTER_STYLES
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogCharacterStylesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BOLD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBoldUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ITALIC
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogItalicUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogUnderliningSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
        ShowPreview();
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BOLD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBoldClick( wxCommandEvent& event )
{
    if (!m_disableUpdates)
        ShowPreview();
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ITALIC
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogItalicClick( wxCommandEvent& event )
{
    if (!m_disableUpdates)
        ShowPreview();
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogTextcolourSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        if (m_textColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
        {
            m_disableUpdates = true;
            m_textColourHexCtrl->SetValue(wxEmptyString);
            m_textColourSwatch->SetColour(*wxWHITE);
            m_disableUpdates = false;
        }
        ShowPreview();
    }
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogBgcolourSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        if (m_bgColourModeCtrl->GetSelection() != wxRichTextLinkStyleSelector::Mode_Specified)
        {
            m_disableUpdates = true;
            m_bgColourHexCtrl->SetValue(wxEmptyString);
            m_bgColourSwatch->SetColour(*wxWHITE);
            m_disableUpdates = false;
        }
        ShowPreview();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_canShowDocumentSelections);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        if (m_defaultDocumentLinkStyleCtrl->GetSelection() == 0)
            m_defaultDocumentLinkStyle = wxEmptyString;
        else if (m_defaultDocumentLinkStyleCtrl->GetValue() == wxT("(none)"))
            m_defaultDocumentLinkStyle = wxEmptyString;
        else
            m_defaultDocumentLinkStyle = m_defaultDocumentLinkStyleCtrl->GetStringSelection();
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultDocumentStyleUpdated( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        if (m_defaultDocumentLinkStyleCtrl->GetValue() == wxT("(none)"))
            m_defaultDocumentLinkStyle = wxEmptyString;
        else
            m_defaultDocumentLinkStyle = m_defaultDocumentLinkStyleCtrl->GetValue();
    }
}

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        wxComboBox* ctrl = wxDynamicCast(event.GetEventObject(), wxComboBox);
        if (ctrl)
        {
            wxString name = ctrl->GetName();
            if (m_linkStyles->GetDefaultStyles().HasProperty(name))
            {
                if (ctrl->GetSelection() == 0)
                    m_linkStyles->SetDefaultStyle(name, wxEmptyString);
                else if (ctrl->GetValue() == wxT("(none)"))
                    m_linkStyles->SetDefaultStyle(name, wxEmptyString);
                else
                    m_linkStyles->SetDefaultStyle(name, ctrl->GetValue());

                return;
            }
        }
        event.Skip();
    }
}

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleUpdated( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        wxComboBox* ctrl = wxDynamicCast(event.GetEventObject(), wxComboBox);
        if (ctrl)
        {
            wxString name = ctrl->GetName();
            if (m_linkStyles->GetDefaultStyles().HasProperty(name))
            {
                if (ctrl->GetValue() == wxT("(none)"))
                    m_linkStyles->SetDefaultStyle(name, wxEmptyString);
                else
                    m_linkStyles->SetDefaultStyle(name, ctrl->GetValue());

                return;
            }
        }
        event.Skip();
    }
}

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogDefaultStyleUpdate( wxUpdateUIEvent& event )
{
    wxComboBox* ctrl = wxDynamicCast(event.GetEventObject(), wxComboBox);
    if (ctrl)
    {
        wxString name = ctrl->GetName();
        if (m_linkStyles->GetDefaultStyles().HasProperty(name))
        {
            event.Enable(!IsReadOnly());
            return;
        }
    }
    event.Skip();
}

/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STYLES
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStylesToggled( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        int sel = event.GetSelection();
        if (sel != -1 && sel < (int) m_linkStyles->GetStyles().GetCount())
        {
            if (!IsReadOnly())
            {
                m_linkStyles->GetStyles()[sel].SetEnabled(m_stylesCtrl->IsChecked(sel));
            }
            else
            {
                // Set the checkbox back, since we can't disable the whole checklistbox
                // without disabling the scrollbar.
                m_disableUpdates = true;
                m_stylesCtrl->Check(sel, m_linkStyles->GetStyles()[sel].IsEnabled());
                m_disableUpdates = false;
            }
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_MORE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogMoreClick( wxCommandEvent& event )
{
    if (m_currentStyle == -1 || m_currentSelector == -1)
        return;

    TransferStyleDataFromWindow();

    wxRichTextLinkStyle& style = m_linkStyles->GetStyles()[m_currentStyle];
    wxRichTextLinkStyleSelector& selector = style.GetSelectors()[m_currentSelector];

    wxRichTextAttr attr = selector.GetAttr();

    int pages = wxRICHTEXT_FORMAT_FONT;
    wxRichTextFormattingDialog formatDlg(pages, this);
    wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
    //if (HasFormattingOption(RichTextFormatting_AllowPixelFontSize))
    //    formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

    formatDlg.SetStyle(attr);

    if (formatDlg.ShowModal() == wxID_OK)
    {
        wxRichTextAttr newAttr = formatDlg.GetAttributes();
        if (!(newAttr == attr))
        {
            selector.FromAttr(newAttr, true);
            selector.SetAttr(newAttr);
            TransferStyleDataToWindow();
        }
    }    
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_MORE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogMoreUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddCstyleClick( wxCommandEvent& event )
{
    if (m_styleSheet != NULL && m_currentStyle != -1 && !IsReadOnly())
    {
        wxString text = m_characterStylesCtrl->GetValue();
        wxArrayString characterStyles;
        RichTextUtilities::GetCharacterStyleNames(m_styleSheet, characterStyles);
        wxRichTextStyleSelectionDialog dialog;
        dialog.SetStyleNames(characterStyles);
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK && !dialog.GetStyleName().IsEmpty())
        {
            if (!text.IsEmpty())
                text << wxT(",");
            text << dialog.GetStyleName();
            m_characterStylesCtrl->SetValue(text);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddCstyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_styleSheet != NULL && m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddPstyleClick( wxCommandEvent& event )
{
    if (m_styleSheet != NULL && m_currentStyle != -1 && !IsReadOnly())
    {
        wxString text = m_characterStylesCtrl->GetValue();
        wxArrayString paragraphStyles;
        RichTextUtilities::GetParagraphStyleNames(m_styleSheet, paragraphStyles);
        wxRichTextStyleSelectionDialog dialog;
        dialog.SetStyleNames(paragraphStyles);
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK && !dialog.GetStyleName().IsEmpty())
        {
            if (!text.IsEmpty())
                text << wxT(",");
            text << dialog.GetStyleName();
            m_characterStylesCtrl->SetValue(text);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogAddPstyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_styleSheet != NULL && m_currentStyle != -1 && !IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STANDARD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStandardClick( wxCommandEvent& event )
{
    int ans = wxMessageBox(_("Would you like Jutoh to create standard link styles for you?"),
        wxTheApp->GetAppName(), wxICON_QUESTION|wxYES_NO, this);
    if (ans == wxYES)
    {
        TransferStyleDataFromWindow();
        m_linkStyles->InitStandardStyles();
        TransferDataToWindow();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_STANDARD
 */

void wxRichTextLinkStyleDialog::OnRichtextlinkstyledialogStandardUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}
