/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetdialog.cpp
// Purpose:     Edits a preset for the Find dialog
// Author:      Julian Smart
// Modified by: 
// Created:     12/17/17 14:39:03
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#if wxHAVE_RICHTEXT2

#include "datautils/datautils.h"
#include "richtextutils/richtextadvancedfindpresetdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*!
 * wxRichTextAdvancedFindDialogHelper implements the helper for this particular
 * find dialog.
 */

IMPLEMENT_CLASS(wxRichTextAdvancedFindPresetDialogHelper, wxRichTextAdvancedFindDialogHelperBase)

void wxRichTextAdvancedFindPresetDialogHelper::SetFindDialog(wxRichTextAdvancedFindPresetDialog* dialog)
{
    m_findDialog = dialog; m_dialog = dialog;
}

// Get the find data
wxRichTextAdvancedFindData* wxRichTextAdvancedFindPresetDialogHelper::GetData()
{
    return & m_findDialog->GetPreset().GetFindData();
}
    
// Get custom find data such as extra symbols
wxRichTextAdvancedFindCustomData* wxRichTextAdvancedFindPresetDialogHelper::GetCustomData()
{
    return & wxRichTextAdvancedFindDialog::GetCustomData();
}

// Gets the search control
wxComboBox* wxRichTextAdvancedFindPresetDialogHelper::GetSearchCtrl()
{
    return m_findDialog->m_findComboBox;
}

// Gets the replace control
wxComboBox* wxRichTextAdvancedFindPresetDialogHelper::GetReplaceCtrl()
{
    return m_findDialog->m_replaceComboBox;
}

// Gets the advanced search control
wxTextCtrl* wxRichTextAdvancedFindPresetDialogHelper::GetAdvancedSearchCtrl()
{
    return m_findDialog->m_findExtraCtrl;
}

// Gets the advanced replace control
wxTextCtrl* wxRichTextAdvancedFindPresetDialogHelper::GetAdvancedReplaceCtrl()
{
    return m_findDialog->m_replaceExtraCtrl;
}

/*
 * wxRichTextAdvancedFindPresetDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetDialog, wxScrollingDialog )

/*
 * wxRichTextAdvancedFindPresetDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindPresetDialog, wxScrollingDialog )

////@begin wxRichTextAdvancedFindPresetDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_CTRL, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindCtrlUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceCtrlUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindWholeWordsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_FIND_STYLE, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindStyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_STYLE, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindStyleUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_FIND_RESET, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_RESET, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindResetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceStyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceStyleUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceResetUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindPresetDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAdvancedFindPresetDialog::OnHelpUpdate )
////@end wxRichTextAdvancedFindPresetDialog event table entries

END_EVENT_TABLE()

wxUICustomization*  wxRichTextAdvancedFindPresetDialog::sm_uiCustomization = NULL;
long                wxRichTextAdvancedFindPresetDialog::sm_helpId = -1;

/*
 * wxRichTextAdvancedFindPresetDialog constructors
 */

wxRichTextAdvancedFindPresetDialog::wxRichTextAdvancedFindPresetDialog()
{
    Init();
}

wxRichTextAdvancedFindPresetDialog::wxRichTextAdvancedFindPresetDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAdvancedFindPresetDialog creator
 */

bool wxRichTextAdvancedFindPresetDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedFindPresetDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindPresetDialog creation
    return true;
}

/*
 * wxRichTextAdvancedFindPresetDialog destructor
 */

wxRichTextAdvancedFindPresetDialog::~wxRichTextAdvancedFindPresetDialog()
{
    if (GetEventHandler() == & m_dialogHelper)
        PopEventHandler();
////@begin wxRichTextAdvancedFindPresetDialog destruction
////@end wxRichTextAdvancedFindPresetDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindPresetDialog::Init()
{
    m_dialogHelper.SetFindDialog(this);
    PushEventHandler(& m_dialogHelper);
    
    m_showAdvancedProperties = true;
    m_findOnly = false;
    
////@begin wxRichTextAdvancedFindPresetDialog member initialisation
    m_topSizer = NULL;
    m_findAndReplaceTextLabel = NULL;
    m_findReplaceSizer = NULL;
    m_findComboBox = NULL;
    m_replaceWithLabel = NULL;
    m_replaceComboBox = NULL;
    m_moreOptionsSizer = NULL;
    m_matchCaseCtrl = NULL;
    m_matchWholeWordsCtrl = NULL;
    m_matchAccentsCtrl = NULL;
    m_matchRegExCtrl = NULL;
    m_additionalCriteriaSizer = NULL;
    m_findFormatLabel = NULL;
    m_findExtraCtrl = NULL;
    m_replaceFormatLabel = NULL;
    m_replaceWithAdditionalCriteriaSizer = NULL;
    m_replaceExtraCtrl = NULL;
    m_parentSizer = NULL;
    m_nameCtrl = NULL;
    m_messageCtrl = NULL;
    m_detailsCtrl = NULL;
    m_levelCtrl = NULL;
    m_enabledCtrl = NULL;
////@end wxRichTextAdvancedFindPresetDialog member initialisation
}

/*
 * Control creation for wxRichTextAdvancedFindPresetDialog
 */

void wxRichTextAdvancedFindPresetDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAdvancedFindPresetDialog content construction
    wxRichTextAdvancedFindPresetDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_topSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_topSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_findAndReplaceTextLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("Find and replace text"), wxDefaultPosition, wxDefaultSize, 0 );
    m_findAndReplaceTextLabel->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer4->Add(m_findAndReplaceTextLabel, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer4->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_findReplaceSizer = new wxFlexGridSizer(0, 2, -2, 0);
    m_topSizer->Add(m_findReplaceSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Fi&nd:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_findReplaceSizer->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_findComboBoxStrings;
    m_findComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), m_findComboBoxStrings, wxCB_DROPDOWN );
    m_findComboBox->SetHelpText(_("The text to find."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_findComboBox->SetToolTip(_("The text to find."));
    m_findReplaceSizer->Add(m_findComboBox, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceWithLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("Replace &with:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_findReplaceSizer->Add(m_replaceWithLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_replaceComboBoxStrings;
    m_replaceComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(125, -1)), m_replaceComboBoxStrings, wxCB_DROPDOWN );
    m_replaceComboBox->SetHelpText(_("The replacement text."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_replaceComboBox->SetToolTip(_("The replacement text."));
    m_findReplaceSizer->Add(m_replaceComboBox, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_findReplaceSizer->AddGrowableCol(1);

    m_topSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_moreOptionsSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_moreOptionsSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer14->Add(itemBoxSizer15, 1, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer15->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("Options"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText17->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer16->Add(itemStaticText17, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine18 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer16->Add(itemStaticLine18, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    itemBoxSizer15->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer15->Add(itemBoxSizer20, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    itemBoxSizer20->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer22 = new wxFlexGridSizer(0, 5, 0, 0);
    itemBoxSizer20->Add(itemFlexGridSizer22, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText1 = new wxStaticText( itemDialog1, wxID_STATIC, _("Match:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer22->Add(itemStaticText1, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchCaseCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_MATCH_CASE, _("&Case"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchCaseCtrl->SetValue(false);
    m_matchCaseCtrl->SetHelpText(_("Check to match case."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_matchCaseCtrl->SetToolTip(_("Check to match case."));
    itemFlexGridSizer22->Add(m_matchCaseCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchWholeWordsCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS, _("&Whole words only"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchWholeWordsCtrl->SetValue(false);
    m_matchWholeWordsCtrl->SetHelpText(_("Check to match whole words only."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_matchWholeWordsCtrl->SetToolTip(_("Check to match whole words only."));
    itemFlexGridSizer22->Add(m_matchWholeWordsCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchAccentsCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_MATCH_ACCENTS, _("&Accents"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchAccentsCtrl->SetValue(false);
    m_matchAccentsCtrl->SetHelpText(_("Clear to ignore accents when searching."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_matchAccentsCtrl->SetToolTip(_("Clear to ignore accents when searching."));
    itemFlexGridSizer22->Add(m_matchAccentsCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchRegExCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_REGULAR_EXPRESSIONS, _("&Regular expressions"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchRegExCtrl->SetValue(false);
    m_matchRegExCtrl->SetHelpText(_("Match using regular expressions."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_matchRegExCtrl->SetToolTip(_("Match using regular expressions."));
    itemFlexGridSizer22->Add(m_matchRegExCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_moreOptionsSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer28, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( itemDialog1, wxID_STATIC, _("Additional criteria"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText29->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer28->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine30 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer28->Add(itemStaticLine30, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_moreOptionsSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer32, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_additionalCriteriaSizer = new wxFlexGridSizer(0, 2, -2, 0);
    itemBoxSizer32->Add(m_additionalCriteriaSizer, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_findFormatLabel = new wxStaticText( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_FORMAT_LABEL, _("Fin&d:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_additionalCriteriaSizer->Add(m_findFormatLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer35 = new wxBoxSizer(wxHORIZONTAL);
    m_additionalCriteriaSizer->Add(itemBoxSizer35, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_findExtraCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_EXTRA, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_findExtraCtrl->SetHelpText(_("Shows any additional search criteria that you have set."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_findExtraCtrl->SetToolTip(_("Shows any additional search criteria that you have set."));
    itemBoxSizer35->Add(m_findExtraCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton37 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_STYLE, _("&Add"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton37->SetHelpText(_("Adds additional search criteria."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton37->SetToolTip(_("Adds additional search criteria."));
    itemBoxSizer35->Add(itemButton37, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton38 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_RESET, _("C&lear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton38->SetHelpText(_("Clears additional search criteria."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton38->SetToolTip(_("Clears additional search criteria."));
    itemBoxSizer35->Add(itemButton38, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceFormatLabel = new wxStaticText( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_FORMAT_LABEL, _("Replace wi&th:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_additionalCriteriaSizer->Add(m_replaceFormatLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceWithAdditionalCriteriaSizer = new wxBoxSizer(wxHORIZONTAL);
    m_additionalCriteriaSizer->Add(m_replaceWithAdditionalCriteriaSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_replaceExtraCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_EXTRA, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_replaceExtraCtrl->SetHelpText(_("Shows any additional replacement options that you have set."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_replaceExtraCtrl->SetToolTip(_("Shows any additional replacement options that you have set."));
    m_replaceWithAdditionalCriteriaSizer->Add(m_replaceExtraCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton42 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, _("A&dd"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton42->SetHelpText(_("Adds additional replacement options."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton42->SetToolTip(_("Adds additional replacement options."));
    m_replaceWithAdditionalCriteriaSizer->Add(itemButton42, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton43 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, _("Cl&ear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton43->SetHelpText(_("Clears additional replacement options."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton43->SetToolTip(_("Clears additional replacement options."));
    m_replaceWithAdditionalCriteriaSizer->Add(itemButton43, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_additionalCriteriaSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxHORIZONTAL);
    m_additionalCriteriaSizer->Add(itemBoxSizer45, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_additionalCriteriaSizer->AddGrowableCol(1);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_parentSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_parentSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer48 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer48, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText49 = new wxStaticText( itemDialog1, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText49->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer48->Add(itemStaticText49, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine50 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer48->Add(itemStaticLine50, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_parentSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer52 = new wxFlexGridSizer(0, 2, 0, 0);
    m_parentSizer->Add(itemFlexGridSizer52, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText53 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer52->Add(itemStaticText53, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESET_NAME_CTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_nameCtrl->SetHelpText(_("An optional name."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_nameCtrl->SetToolTip(_("An optional name."));
    itemFlexGridSizer52->Add(m_nameCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText55 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Message:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer52->Add(itemStaticText55, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_messageCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESET_MESSAGE_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 25)), wxTE_MULTILINE|wxTE_RICH );
    m_messageCtrl->SetHelpText(_("An optional message to show."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_messageCtrl->SetToolTip(_("An optional message to show."));
    itemFlexGridSizer52->Add(m_messageCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText57 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Details:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer52->Add(itemStaticText57, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_detailsCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESET_DETAILS_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 25)), wxTE_MULTILINE|wxTE_RICH );
    m_detailsCtrl->SetHelpText(_("Optional details to present."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_detailsCtrl->SetToolTip(_("Optional details to present."));
    itemFlexGridSizer52->Add(m_detailsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText59 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Level:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer52->Add(itemStaticText59, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer60 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer52->Add(itemBoxSizer60, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_levelCtrlStrings;
    m_levelCtrlStrings.Add(_("Error"));
    m_levelCtrlStrings.Add(_("Warning"));
    m_levelCtrlStrings.Add(_("Tip"));
    m_levelCtrlStrings.Add(_("Notice"));
    m_levelCtrl = new wxChoice( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESET_LEVEL_CTRL, wxDefaultPosition, wxDefaultSize, m_levelCtrlStrings, 0 );
    m_levelCtrl->SetStringSelection(_("Notice"));
    m_levelCtrl->SetHelpText(_("The error level."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_levelCtrl->SetToolTip(_("The error level."));
    itemBoxSizer60->Add(m_levelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer60->Add(wxDLG_UNIT(itemDialog1, wxSize(5, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 5)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_enabledCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESET_ENABLED_CTRL, _("&Enabled"), wxDefaultPosition, wxDefaultSize, 0 );
    m_enabledCtrl->SetValue(false);
    m_enabledCtrl->SetHelpText(_("Enables or disables this preset for proofing."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        m_enabledCtrl->SetToolTip(_("Enables or disables this preset for proofing."));
    itemBoxSizer60->Add(m_enabledCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer52->AddGrowableRow(1);
    itemFlexGridSizer52->AddGrowableCol(1);

    m_topSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine65 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_topSizer->Add(itemStaticLine65, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer66 = new wxStdDialogButtonSizer;

    m_topSizer->Add(itemStdDialogButtonSizer66, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton67 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton67->SetDefault();
    itemButton67->SetHelpText(_("Confirms your changes."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton67->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer66->AddButton(itemButton67);

    wxButton* itemButton68 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton68->SetHelpText(_("Cancels this operation."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton68->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer66->AddButton(itemButton68);

    wxButton* itemButton69 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton69->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextAdvancedFindPresetDialog::ShowToolTips())
        itemButton69->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer66->AddButton(itemButton69);

    itemStdDialogButtonSizer66->Realize();

    // Set validators
    m_findComboBox->SetValidator( wxGenericValidator(& m_preset.m_findData.m_searchText) );
    m_replaceComboBox->SetValidator( wxGenericValidator(& m_preset.m_findData.m_replaceText) );
    m_matchCaseCtrl->SetValidator( wxGenericValidator(& m_preset.m_findData.m_matchCase) );
    m_matchWholeWordsCtrl->SetValidator( wxGenericValidator(& m_preset.m_findData.m_matchWholeWord) );
    m_matchAccentsCtrl->SetValidator( wxGenericValidator(& m_preset.m_findData.m_matchAccents) );
    m_matchRegExCtrl->SetValidator( wxGenericValidator(& m_preset.m_findData.m_matchRegEx) );
    m_nameCtrl->SetValidator( wxGenericValidator(& m_preset.m_name) );
    m_messageCtrl->SetValidator( wxGenericValidator(& m_preset.m_message) );
    m_detailsCtrl->SetValidator( wxGenericValidator(& m_preset.m_furtherDetails) );
    m_enabledCtrl->SetValidator( wxGenericValidator(& m_preset.m_enabled) );
////@end wxRichTextAdvancedFindPresetDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    if (m_findOnly)
    {
        m_findReplaceSizer->Show(m_replaceWithLabel, false);
        m_findReplaceSizer->Show(m_replaceComboBox, false);
        
        m_additionalCriteriaSizer->Show(m_replaceFormatLabel, false);
        m_additionalCriteriaSizer->Show(m_replaceWithAdditionalCriteriaSizer, false);

        m_findAndReplaceTextLabel->SetLabel(_("Find text"));
    }

    if (!m_showAdvancedProperties)
        m_topSizer->Show(m_parentSizer, false);
}

void wxRichTextAdvancedFindPresetDialog::ShowAdvancedProperties(bool b)
{
    m_showAdvancedProperties = b;
    if (m_parentSizer)
        m_topSizer->Show(m_parentSizer, b);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindPresetDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedFindPresetDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedFindPresetDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedFindPresetDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindPresetDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindPresetDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindPresetDialog icon retrieval
}

bool wxRichTextAdvancedFindPresetDialog::TransferDataToWindow()
{
    // Level is 0 (Error) 1 (Warning) 2 (Tip)
    m_levelCtrl->SetSelection(m_preset.m_errorLevel);    
    
    m_findComboBox->Freeze();
    m_findComboBox->Clear();
    m_findComboBox->Append(m_preset.m_findData.m_searchHistory);
    m_findComboBox->Thaw();

    m_replaceComboBox->Freeze();
    m_replaceComboBox->Clear();
    m_replaceComboBox->Append(m_preset.m_findData.m_replaceHistory);
    m_replaceComboBox->Thaw();

    wxScrollingDialog::TransferDataToWindow();
    
    m_dialogHelper.DescribeFormat();

    m_findComboBox->SetFocus();
    
    return true;
}

bool wxRichTextAdvancedFindPresetDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    m_preset.m_errorLevel = m_levelCtrl->GetSelection();
    
    return true;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindCtrlUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceCtrlUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindWholeWordsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_matchRegExCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindStyleClick( wxCommandEvent& event )
{
    m_dialogHelper.AddAdditionalFindCriteria();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindStyleUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindResetClick( wxCommandEvent& event )
{
    m_dialogHelper.ClearAdditionalFindCriteria();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindFindResetUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceStyleClick( wxCommandEvent& event )
{
    m_dialogHelper.AddAdditionalReplaceCriteria();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceStyleUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceResetClick( wxCommandEvent& event )
{
    m_dialogHelper.ClearAdditionalReplaceCriteria();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
 */

void wxRichTextAdvancedFindPresetDialog::OnRichtextadvancedfindReplaceResetUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET in wxRichTextAdvancedFindPresetDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET in wxRichTextAdvancedFindPresetDialog. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindPresetDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAdvancedFindPresetDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

/*
 * wxRichTextAdvancedFindModalDialog
 */

long                wxRichTextAdvancedFindModalDialog::sm_helpModalId = -1;

IMPLEMENT_DYNAMIC_CLASS(wxRichTextAdvancedFindModalDialog, wxRichTextAdvancedFindPresetDialog)

BEGIN_EVENT_TABLE(wxRichTextAdvancedFindModalDialog, wxRichTextAdvancedFindPresetDialog)
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindModalDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAdvancedFindModalDialog::OnHelpUpdate )
END_EVENT_TABLE()

wxRichTextAdvancedFindModalDialog::wxRichTextAdvancedFindModalDialog()
{
    Init();
}

wxRichTextAdvancedFindModalDialog::wxRichTextAdvancedFindModalDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAdvancedFindPresetDialog creator
 */

bool wxRichTextAdvancedFindModalDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    SetFindOnly(true);
    ShowAdvancedProperties(false);

    return wxRichTextAdvancedFindPresetDialog::Create( parent, id, caption, pos, size, style );
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindModalDialog::Init()
{
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindModalDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAdvancedFindModalDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

#endif
    // wxHAVE_RICHTEXT2
