/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextautoreplaceeditorpanel.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/04/2020 17:32:11
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "richtextutils/richtextautoreplaceeditorpanel.h"

#include "wx/richtext/richtextsymboldlg.h"
#include "richtextutils/richtextautoreplaceeditordialog.h"
#include "uiutils/checklistbox.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextAutoReplaceEditorPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAutoReplaceEditorPanel, wxPanel )

/*
 * wxRichTextAutoReplaceEditorPanel event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAutoReplaceEditorPanel, wxPanel )

////@begin wxRichTextAutoReplaceEditorPanel event table entries
    EVT_LISTBOX( ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogListboxSelected )
    EVT_CHECKLISTBOX( ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogListboxToggled )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_ADD, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogAddClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_DELETE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogDeleteClick )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_DELETE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogDeleteUpdate )
    EVT_TEXT( ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogTargetTextTextUpdated )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogTargetTextUpdate )
    EVT_TEXT( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementTextTextUpdated )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementTextUpdate )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementInsertSymbolClick )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementInsertSymbolUpdate )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_START_SINGLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogStartSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_END_SINGLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogEndSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogResetSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogStartDoubleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogEndDoubleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE, wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogResetDoubleClick )
////@end wxRichTextAutoReplaceEditorPanel event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAutoReplaceEditorPanel::sm_uiCustomization = NULL;

/*
 * wxRichTextAutoReplaceEditorPanel constructors
 */

wxRichTextAutoReplaceEditorPanel::wxRichTextAutoReplaceEditorPanel()
{
    Init();
}

wxRichTextAutoReplaceEditorPanel::wxRichTextAutoReplaceEditorPanel( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(autoReplaceDB, parent, id, pos, size, style);
}

/*
 * wxRichTextAutoReplaceEditorPanel creator
 */

bool wxRichTextAutoReplaceEditorPanel::Create( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_autoReplaceDB = autoReplaceDB;
    
////@begin wxRichTextAutoReplaceEditorPanel creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAutoReplaceEditorPanel creation
    return true;
}

/*
 * wxRichTextAutoReplaceEditorPanel destructor
 */

wxRichTextAutoReplaceEditorPanel::~wxRichTextAutoReplaceEditorPanel()
{
////@begin wxRichTextAutoReplaceEditorPanel destruction
////@end wxRichTextAutoReplaceEditorPanel destruction
}

/*
 * Member initialisation
 */

void wxRichTextAutoReplaceEditorPanel::Init()
{
    m_autoReplaceDB = NULL;
    m_ignoreUpdates = false;
    
////@begin wxRichTextAutoReplaceEditorPanel member initialisation
    m_enableCtrl = NULL;
    m_itemsCtrl = NULL;
    m_targetTextCtrl = NULL;
    m_replacementTextCtrl = NULL;
    m_singleQuoteStartTextCtrl = NULL;
    m_startSingleQuoteButton = NULL;
    m_singleQuoteEndTextCtrl = NULL;
    m_endSingleQuoteButton = NULL;
    m_doubleQuoteStartTextCtrl = NULL;
    m_startDoubleQuoteButton = NULL;
    m_doubleQuoteEndTextCtrl = NULL;
    m_endDoubleQuoteButton = NULL;
////@end wxRichTextAutoReplaceEditorPanel member initialisation
}

/*
 * Control creation for wxRichTextAutoReplaceEditorPanel
 */

void wxRichTextAutoReplaceEditorPanel::CreateControls()
{    
////@begin wxRichTextAutoReplaceEditorPanel content construction
    wxRichTextAutoReplaceEditorPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer1, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxNotebook* itemNotebook2 = new wxNotebook( itemPanel1, ID_AUTOREPLACEEDITORDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel3 = new wxPanel( itemNotebook2, ID_AUTOREPLACEEDITORDIALOG_REPLACE_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    itemPanel3->SetSizer(itemBoxSizer4);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel3, wxID_STATIC, _("Auto-replace replaces text as you type."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText6->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer5->Add(itemStaticText6, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxStaticLine* itemStaticLine7 = new wxStaticLine( itemPanel3, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer5->Add(itemStaticLine7, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    itemBoxSizer5->Add(wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x, wxDLG_UNIT(itemPanel3, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    m_enableCtrl = new wxCheckBox( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_ENABLE, _("Ena&ble auto-replace"), wxDefaultPosition, wxDefaultSize, 0 );
    m_enableCtrl->SetValue(false);
    m_enableCtrl->SetHelpText(_("Enables or disables automatic replacements as you type."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_enableCtrl->SetToolTip(_("Enables or disables automatic replacements as you type."));
    itemBoxSizer5->Add(m_enableCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemPanel3, wxID_STATIC, _("&Auto-replace items:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer5->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer11, 1, wxGROW, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxArrayString m_itemsCtrlStrings;
    m_itemsCtrl = new wxCheckListBoxEx( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemPanel3, wxSize(187, 111)), m_itemsCtrlStrings, wxLB_SINGLE );
    m_itemsCtrl->SetHelpText(_("The replacements currently defined."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_itemsCtrl->SetToolTip(_("The replacements currently defined."));
    itemBoxSizer11->Add(m_itemsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer11->Add(itemBoxSizer13, 0, wxGROW, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxButton* itemButton14 = new wxButton( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Adds an auto-replace item."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemButton14->SetToolTip(_("Adds an auto-replace item."));
    itemBoxSizer13->Add(itemButton14, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxButton* itemButton15 = new wxButton( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Deletes the selected replacement definition."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemButton15->SetToolTip(_("Deletes the selected replacement definition."));
    itemBoxSizer13->Add(itemButton15, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer16->Add(itemBoxSizer17, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxStaticText* itemStaticText18 = new wxStaticText( itemPanel3, wxID_STATIC, _("&Replace:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    m_targetTextCtrl = new wxTextCtrl( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_targetTextCtrl->SetHelpText(_("The string to be replaced."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_targetTextCtrl->SetToolTip(_("The string to be replaced."));
    itemBoxSizer17->Add(m_targetTextCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer16->Add(itemBoxSizer20, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    wxStaticText* itemStaticText21 = new wxStaticText( itemPanel3, wxID_STATIC, _("&With:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer20->Add(itemStaticText21, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer20->Add(itemBoxSizer22, 0, wxGROW, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);
    m_replacementTextCtrl = new wxTextCtrl( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_replacementTextCtrl->SetHelpText(_("The replacement string."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_replacementTextCtrl->SetToolTip(_("The replacement string."));
    itemBoxSizer22->Add(m_replacementTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    wxButton* itemButton24 = new wxButton( itemPanel3, ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton24->SetHelpText(_("Click to insert a symbol."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemButton24->SetToolTip(_("Click to insert a symbol."));
    itemBoxSizer22->Add(itemButton24, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel3, wxSize(2, -1)).x);

    itemNotebook2->AddPage(itemPanel3, _("Replace"));

    wxPanel* itemPanel25 = new wxPanel( itemNotebook2, ID_AUTOREPLACEEDITORDIALOG_QUOTES_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxVERTICAL);
    itemPanel25->SetSizer(itemBoxSizer26);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer26->Add(itemBoxSizer27, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);
    wxStaticText* itemStaticText28 = new wxStaticText( itemPanel25, wxID_STATIC, _("Specify how quotation marks will be replaced as you type."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText28->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer27->Add(itemStaticText28, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxStaticLine* itemStaticLine29 = new wxStaticLine( itemPanel25, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer27->Add(itemStaticLine29, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    itemBoxSizer27->Add(wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxCheckBox* itemCheckBox31 = new wxCheckBox( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_REPLACE_SINGLE, _("&Replace single quotation marks"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox31->SetValue(false);
    itemCheckBox31->SetHelpText(_("Enables or disables single quote replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemCheckBox31->SetToolTip(_("Enables or disables single quote replacement."));
    itemBoxSizer27->Add(itemCheckBox31, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer27->Add(itemBoxSizer32, 0, wxGROW, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);
    itemBoxSizer32->Add(wxDLG_UNIT(itemPanel25, wxSize(9, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer34 = new wxFlexGridSizer(0, 3, 0, 0);
    itemBoxSizer32->Add(itemFlexGridSizer34, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);
    wxStaticText* itemStaticText35 = new wxStaticText( itemPanel25, wxID_STATIC, _("&Start single quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText35, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_singleQuoteStartTextCtrl = new wxTextCtrl( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_START_SINGLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(13, -1)), 0 );
    m_singleQuoteStartTextCtrl->SetHelpText(_("Specify the single quote start replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_singleQuoteStartTextCtrl->SetToolTip(_("Specify the single quote start replacement."));
    itemFlexGridSizer34->Add(m_singleQuoteStartTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_startSingleQuoteButton = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_START_SINGLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(18, -1)), 0 );
    m_startSingleQuoteButton->SetHelpText(_("Specify the single quote start replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_startSingleQuoteButton->SetToolTip(_("Specify the single quote start replacement."));
    itemFlexGridSizer34->Add(m_startSingleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxStaticText* itemStaticText38 = new wxStaticText( itemPanel25, wxID_STATIC, _("&End single quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText38, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_singleQuoteEndTextCtrl = new wxTextCtrl( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_END_SINGLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(13, -1)), 0 );
    m_singleQuoteEndTextCtrl->SetHelpText(_("Specify the single quote end replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_singleQuoteEndTextCtrl->SetToolTip(_("Specify the single quote end replacement."));
    itemFlexGridSizer34->Add(m_singleQuoteEndTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_endSingleQuoteButton = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_END_SINGLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(18, -1)), 0 );
    m_endSingleQuoteButton->SetHelpText(_("Specify the single quote end replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_endSingleQuoteButton->SetToolTip(_("Specify the single quote end replacement."));
    itemFlexGridSizer34->Add(m_endSingleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    itemBoxSizer32->Add(wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxButton* itemButton42 = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE, _("Re&set"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton42->SetHelpText(_("Resets to the default settings."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemButton42->SetToolTip(_("Resets to the default settings."));
    itemBoxSizer32->Add(itemButton42, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    itemBoxSizer27->Add(wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxCheckBox* itemCheckBox44 = new wxCheckBox( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_REPLACE_DOUBLE, _("Replace &double quotation marks"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox44->SetValue(false);
    itemCheckBox44->SetHelpText(_("Enables or disables double quote replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemCheckBox44->SetToolTip(_("Enables or disables double quote replacement."));
    itemBoxSizer27->Add(itemCheckBox44, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer27->Add(itemBoxSizer45, 0, wxGROW, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);
    itemBoxSizer45->Add(wxDLG_UNIT(itemPanel25, wxSize(9, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer47 = new wxFlexGridSizer(0, 3, 0, 0);
    itemBoxSizer45->Add(itemFlexGridSizer47, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);
    wxStaticText* itemStaticText48 = new wxStaticText( itemPanel25, wxID_STATIC, _("St&art double quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer47->Add(itemStaticText48, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_doubleQuoteStartTextCtrl = new wxTextCtrl( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(13, -1)), 0 );
    m_doubleQuoteStartTextCtrl->SetHelpText(_("Specify the double quote start replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_doubleQuoteStartTextCtrl->SetToolTip(_("Specify the double quote start replacement."));
    itemFlexGridSizer47->Add(m_doubleQuoteStartTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_startDoubleQuoteButton = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(18, -1)), 0 );
    m_startDoubleQuoteButton->SetHelpText(_("Specify the double quote start replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_startDoubleQuoteButton->SetToolTip(_("Specify the double quote start replacement."));
    itemFlexGridSizer47->Add(m_startDoubleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxStaticText* itemStaticText51 = new wxStaticText( itemPanel25, wxID_STATIC, _("E&nd double quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer47->Add(itemStaticText51, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_doubleQuoteEndTextCtrl = new wxTextCtrl( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(13, -1)), 0 );
    m_doubleQuoteEndTextCtrl->SetHelpText(_("Specify the double quote end replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_doubleQuoteEndTextCtrl->SetToolTip(_("Specify the double quote end replacement."));
    itemFlexGridSizer47->Add(m_doubleQuoteEndTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    m_endDoubleQuoteButton = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel25, wxSize(18, -1)), 0 );
    m_endDoubleQuoteButton->SetHelpText(_("Specify the double quote end replacement."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        m_endDoubleQuoteButton->SetToolTip(_("Specify the double quote end replacement."));
    itemFlexGridSizer47->Add(m_endDoubleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    itemBoxSizer45->Add(wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x, wxDLG_UNIT(itemPanel25, wxSize(-1, 2)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    wxButton* itemButton55 = new wxButton( itemPanel25, ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE, _("Rese&t"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetHelpText(_("Resets to the default settings."));
    if (wxRichTextAutoReplaceEditorPanel::ShowToolTips())
        itemButton55->SetToolTip(_("Resets to the default settings."));
    itemBoxSizer45->Add(itemButton55, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel25, wxSize(2, -1)).x);

    itemNotebook2->AddPage(itemPanel25, _("Custom Quotes"));

    itemBoxSizer1->Add(itemNotebook2, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    // Set validators
    m_enableCtrl->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_autoReplaceEnabled) );
    itemCheckBox31->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_singleQuoteReplacementEnabled) );
    itemCheckBox44->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_doubleQuoteReplacementEnabled) );
////@end wxRichTextAutoReplaceEditorPanel content construction

    UIUtilities::FixBoldHeadings(this, true);

    PopulateReplaceList();
    if (m_itemsCtrl->GetCount() > 0)
    {
        m_itemsCtrl->SetSelection(0);
        ShowReplaceItem(0);
    }

    m_singleQuoteStartTextCtrl->SetValue(m_autoReplaceDB->GetProperties().m_singleQuoteStart);
    m_singleQuoteEndTextCtrl->SetValue(m_autoReplaceDB->GetProperties().m_singleQuoteEnd);
    
    m_doubleQuoteStartTextCtrl->SetValue(m_autoReplaceDB->GetProperties().m_doubleQuoteStart);
    m_doubleQuoteEndTextCtrl->SetValue(m_autoReplaceDB->GetProperties().m_doubleQuoteEnd);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAutoReplaceEditorPanel::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Data transfer
bool wxRichTextAutoReplaceEditorPanel::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    m_autoReplaceDB->GetProperties().m_singleQuoteStart = m_singleQuoteStartTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_singleQuoteEnd = m_singleQuoteEndTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_doubleQuoteStart = m_doubleQuoteStartTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_doubleQuoteEnd = m_doubleQuoteEndTextCtrl->GetValue();
    
    return true;
}

// Format an item
wxString wxRichTextAutoReplaceEditorPanel::FormatItem(wxRichTextAutoReplaceItem* item)
{
    wxString str = wxString::Format(_("%s becomes %s"), item->m_textTarget.c_str(), item->m_textReplacement.c_str());
    return str;
}

// Populate replace list
void wxRichTextAutoReplaceEditorPanel::PopulateReplaceList()
{
    m_itemsCtrl->Clear();
    size_t i;
    for (i = 0; i < m_autoReplaceDB->GetCount(); i++)
    {
        wxRichTextAutoReplaceItem* item = m_autoReplaceDB->GetItem(i);
        wxString str = FormatItem(item);
        m_itemsCtrl->Append(str);
        m_itemsCtrl->Check(i, item->m_enabled);
    }
}
    
// Show replace item
void wxRichTextAutoReplaceEditorPanel::ShowReplaceItem(int i)
{
    m_ignoreUpdates = true;

    if (i == -1)
    {
        m_targetTextCtrl->ChangeValue(wxEmptyString);
        m_replacementTextCtrl->ChangeValue(wxEmptyString);
    }
    else
    {
        wxRichTextAutoReplaceItem* item = m_autoReplaceDB->GetItem(i);
        m_targetTextCtrl->ChangeValue(item->m_textTarget);
        m_replacementTextCtrl->ChangeValue(item->m_textReplacement);
    }
    
    m_ignoreUpdates = false;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAutoReplaceEditorPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAutoReplaceEditorPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAutoReplaceEditorPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAutoReplaceEditorPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAutoReplaceEditorPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAutoReplaceEditorPanel icon retrieval
}

/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogListboxToggled( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    //int sel = m_itemsCtrl->GetSelection();
    int sel = event.GetInt();
    if (sel != -1)
    {
        wxRichTextAutoReplaceItem* item = m_autoReplaceDB->GetItem(sel);
        bool b = m_itemsCtrl->IsChecked(sel);
        item->m_enabled = b;
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_DELETE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogTargetTextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementTextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementInsertSymbolUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogListboxSelected( wxCommandEvent& event )
{
    if (!m_ignoreUpdates)
        ShowReplaceItem(event.GetSelection());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementInsertSymbolClick( wxCommandEvent& event )
{
    wxString currentFontName; // TODO

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.

    wxString symbol;
    if (m_replacementTextCtrl->GetValue().Length() > 0)
        symbol = m_replacementTextCtrl->GetValue().Mid(0, 1);

    wxSymbolPickerDialog dlg(symbol, wxEmptyString, currentFontName, wxGetTopLevelParent(this));

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_replacementTextCtrl->WriteText(dlg.GetSymbol());
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_ADD
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogAddClick( wxCommandEvent& event )
{
    wxRichTextAutoReplaceItem item;
    m_autoReplaceDB->Add(item);
    
    PopulateReplaceList();
    m_itemsCtrl->SetSelection(m_itemsCtrl->GetCount()-1);
    ShowReplaceItem(m_autoReplaceDB->GetCount()-1);
    
    m_targetTextCtrl->SetFocus();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_DELETE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogDeleteClick( wxCommandEvent& event )
{
    int sel = m_itemsCtrl->GetSelection();
    if (sel != -1)
    {
        m_ignoreUpdates = true;

        m_autoReplaceDB->Delete(sel);
        m_itemsCtrl->Delete(sel);

        if (sel >= (int) m_itemsCtrl->GetCount())
            sel --;
        if (sel < 0)
            sel = 0;
        if (sel >= (int) m_itemsCtrl->GetCount())
            ShowReplaceItem(-1);
        else
        {
            m_itemsCtrl->SetSelection(sel);
            ShowReplaceItem(sel);
        }
        
        m_ignoreUpdates = false;
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogTargetTextTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;

    int sel = m_itemsCtrl->GetSelection();
    if (sel != -1)
    {
        wxRichTextAutoReplaceItem* item = m_autoReplaceDB->GetItem(sel);
        item->m_textTarget = event.GetString();
        
        wxString str = FormatItem(item);
        m_itemsCtrl->SetString(sel, str);
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogReplacementTextTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;

    int sel = m_itemsCtrl->GetSelection();
    if (sel != -1)
    {
        wxRichTextAutoReplaceItem* item = m_autoReplaceDB->GetItem(sel);
        item->m_textReplacement = event.GetString();
        
        wxString str = FormatItem(item);
        m_itemsCtrl->SetString(sel, str);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_START_SINGLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogStartSingleClick( wxCommandEvent& event )
{
    wxString currentFontName; // TODO

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.

    wxSymbolPickerDialog dlg(m_startSingleQuoteButton->GetLabel(), wxEmptyString, currentFontName, wxGetTopLevelParent(this));
    dlg.SetSymbol(m_singleQuoteStartTextCtrl->GetValue());

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_singleQuoteStartTextCtrl->SetValue(dlg.GetSymbol());
            //m_startSingleQuoteButton->SetLabel(dlg.GetSymbol());
            m_autoReplaceDB->GetProperties().m_singleQuoteStart = dlg.GetSymbol();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_END_SINGLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogEndSingleClick( wxCommandEvent& event )
{
    wxString currentFontName; // TODO

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.

    wxSymbolPickerDialog dlg(m_endSingleQuoteButton->GetLabel(), wxEmptyString, currentFontName, wxGetTopLevelParent(this));
    dlg.SetSymbol(m_singleQuoteEndTextCtrl->GetValue());

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_singleQuoteEndTextCtrl->SetValue(dlg.GetSymbol());
            //m_endSingleQuoteButton->SetLabel(dlg.GetSymbol());
            m_autoReplaceDB->GetProperties().m_singleQuoteEnd = dlg.GetSymbol();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogStartDoubleClick( wxCommandEvent& event )
{
    wxString currentFontName; // TODO

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.

    wxSymbolPickerDialog dlg(m_startDoubleQuoteButton->GetLabel(), wxEmptyString, currentFontName, wxGetTopLevelParent(this));
    dlg.SetSymbol(m_doubleQuoteStartTextCtrl->GetValue());

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_doubleQuoteStartTextCtrl->SetValue(dlg.GetSymbol());
            //m_startDoubleQuoteButton->SetLabel(dlg.GetSymbol());
            m_autoReplaceDB->GetProperties().m_doubleQuoteStart = dlg.GetSymbol();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogEndDoubleClick( wxCommandEvent& event )
{
    wxString currentFontName; // TODO

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.

    wxSymbolPickerDialog dlg(m_endDoubleQuoteButton->GetLabel(), wxEmptyString, currentFontName, wxGetTopLevelParent(this));
    dlg.SetSymbol(m_doubleQuoteEndTextCtrl->GetValue());

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            m_doubleQuoteEndTextCtrl->SetValue(dlg.GetSymbol());
            //m_endDoubleQuoteButton->SetLabel(dlg.GetSymbol());
            m_autoReplaceDB->GetProperties().m_doubleQuoteEnd = dlg.GetSymbol();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogResetSingleClick( wxCommandEvent& event )
{
    //m_startSingleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteStart());
    m_singleQuoteStartTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteStart());
    m_autoReplaceDB->GetProperties().m_singleQuoteStart = wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteStart();

    //m_endSingleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteEnd());
    m_singleQuoteEndTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteEnd());
    m_autoReplaceDB->GetProperties().m_singleQuoteEnd = wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteEnd();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE
 */

void wxRichTextAutoReplaceEditorPanel::OnAutoreplaceeditordialogResetDoubleClick( wxCommandEvent& event )
{
    //m_startDoubleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart());
    m_doubleQuoteStartTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart());
    m_autoReplaceDB->GetProperties().m_doubleQuoteStart = wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart();

    //m_endDoubleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd());
    m_doubleQuoteEndTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd());
    m_autoReplaceDB->GetProperties().m_doubleQuoteEnd = wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd();
}
