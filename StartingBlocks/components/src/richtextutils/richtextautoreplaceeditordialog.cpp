/////////////////////////////////////////////////////////////////////////////
// Name:        autoreplaceeditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/03/2010 12:54:41
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "wx/richtext/richtextsymboldlg.h"
#include "richtextutils/richtextautoreplaceeditordialog.h"
#include "uiutils/checklistbox.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextAutoReplaceEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAutoReplaceEditorDialog, wxDialog )

/*
 * wxRichTextAutoReplaceEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAutoReplaceEditorDialog, wxDialog )

////@begin wxRichTextAutoReplaceEditorDialog event table entries
    EVT_LISTBOX( ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogListboxSelected )
    EVT_CHECKLISTBOX( ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogListboxToggled )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_ADD, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogAddClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_DELETE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogDeleteClick )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_DELETE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogDeleteUpdate )
    EVT_TEXT( ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogTargetTextTextUpdated )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogTargetTextUpdate )
    EVT_TEXT( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementTextTextUpdated )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementTextUpdate )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementInsertSymbolClick )
    EVT_UPDATE_UI( ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementInsertSymbolUpdate )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_START_SINGLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogStartSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_END_SINGLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogEndSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogResetSingleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogStartDoubleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogEndDoubleClick )
    EVT_BUTTON( ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE, wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogResetDoubleClick )
    EVT_BUTTON( wxID_HELP, wxRichTextAutoReplaceEditorDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAutoReplaceEditorDialog::OnHelpUpdate )
////@end wxRichTextAutoReplaceEditorDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAutoReplaceEditorDialog::sm_uiCustomization = NULL;
long wxRichTextAutoReplaceEditorDialog::sm_helpId = -1;

/*
 * wxRichTextAutoReplaceEditorDialog constructors
 */

wxRichTextAutoReplaceEditorDialog::wxRichTextAutoReplaceEditorDialog()
{
    Init();
}

wxRichTextAutoReplaceEditorDialog::wxRichTextAutoReplaceEditorDialog( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(autoReplaceDB, parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAutoReplaceEditorDialog creator
 */

bool wxRichTextAutoReplaceEditorDialog::Create( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_autoReplaceDB = autoReplaceDB;
    
////@begin wxRichTextAutoReplaceEditorDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAutoReplaceEditorDialog creation
    return true;
}

/*
 * wxRichTextAutoReplaceEditorDialog destructor
 */

wxRichTextAutoReplaceEditorDialog::~wxRichTextAutoReplaceEditorDialog()
{
////@begin wxRichTextAutoReplaceEditorDialog destruction
////@end wxRichTextAutoReplaceEditorDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextAutoReplaceEditorDialog::Init()
{
    m_autoReplaceDB = NULL;
    m_ignoreUpdates = false;
    
////@begin wxRichTextAutoReplaceEditorDialog member initialisation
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
////@end wxRichTextAutoReplaceEditorDialog member initialisation
}

/*
 * Control creation for wxRichTextAutoReplaceEditorDialog
 */
 
void wxRichTextAutoReplaceEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAutoReplaceEditorDialog content construction
    wxRichTextAutoReplaceEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook4 = new wxNotebook( itemDialog1, ID_AUTOREPLACEEDITORDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel5 = new wxPanel( itemNotebook4, ID_AUTOREPLACEEDITORDIALOG_REPLACE_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemPanel5->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText8 = new wxStaticText( itemPanel5, wxID_STATIC, _("Auto-replace replaces text as you type."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText8->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer7->Add(itemStaticText8, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine9 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer7->Add(itemStaticLine9, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_enableCtrl = new wxCheckBox( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_ENABLE, _("Ena&ble auto-replace"), wxDefaultPosition, wxDefaultSize, 0 );
    m_enableCtrl->SetValue(false);
    m_enableCtrl->SetHelpText(_("Enables or disables automatic replacements as you type."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_enableCtrl->SetToolTip(_("Enables or disables automatic replacements as you type."));
    itemBoxSizer7->Add(m_enableCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Auto-replace items:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer13, 1, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxArrayString m_itemsCtrlStrings;
    m_itemsCtrl = new wxCheckListBoxEx( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(187, 111)), m_itemsCtrlStrings, wxLB_SINGLE );
    m_itemsCtrl->SetHelpText(_("The replacements currently defined."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_itemsCtrl->SetToolTip(_("The replacements currently defined."));
    itemBoxSizer13->Add(m_itemsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer15, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxButton* itemButton16 = new wxButton( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Adds an auto-replace item."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Adds an auto-replace item."));
    itemBoxSizer15->Add(itemButton16, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxButton* itemButton17 = new wxButton( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Deletes the selected replacement definition."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Deletes the selected replacement definition."));
    itemBoxSizer15->Add(itemButton17, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer18, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer18->Add(itemBoxSizer19, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText20 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Replace:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_targetTextCtrl = new wxTextCtrl( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_targetTextCtrl->SetHelpText(_("The string to be replaced."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_targetTextCtrl->SetToolTip(_("The string to be replaced."));
    itemBoxSizer19->Add(m_targetTextCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer18->Add(itemBoxSizer22, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText23 = new wxStaticText( itemPanel5, wxID_STATIC, _("&With:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText23, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer24, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_replacementTextCtrl = new wxTextCtrl( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_replacementTextCtrl->SetHelpText(_("The replacement string."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_replacementTextCtrl->SetToolTip(_("The replacement string."));
    itemBoxSizer24->Add(m_replacementTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxButton* itemButton26 = new wxButton( itemPanel5, ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton26->SetHelpText(_("Click to insert a symbol."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Click to insert a symbol."));
    itemBoxSizer24->Add(itemButton26, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemNotebook4->AddPage(itemPanel5, _("Replace"));

    wxPanel* itemPanel27 = new wxPanel( itemNotebook4, ID_AUTOREPLACEEDITORDIALOG_QUOTES_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxVERTICAL);
    itemPanel27->SetSizer(itemBoxSizer28);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer28->Add(itemBoxSizer29, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxStaticText* itemStaticText30 = new wxStaticText( itemPanel27, wxID_STATIC, _("Specify how quotation marks will be replaced as you type."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText30->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer29->Add(itemStaticText30, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine31 = new wxStaticLine( itemPanel27, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer29->Add(itemStaticLine31, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemBoxSizer29->Add(wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox33 = new wxCheckBox( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_REPLACE_SINGLE, _("&Replace single quotation marks"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox33->SetValue(false);
    itemCheckBox33->SetHelpText(_("Enables or disables single quote replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemCheckBox33->SetToolTip(_("Enables or disables single quote replacement."));
    itemBoxSizer29->Add(itemCheckBox33, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer29->Add(itemBoxSizer34, 0, wxGROW, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    itemBoxSizer34->Add(wxDLG_UNIT(itemPanel27, wxSize(13, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer36 = new wxFlexGridSizer(0, 3, 0, 0);
    itemBoxSizer34->Add(itemFlexGridSizer36, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxStaticText* itemStaticText37 = new wxStaticText( itemPanel27, wxID_STATIC, _("&Start single quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText37, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_singleQuoteStartTextCtrl = new wxTextCtrl( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_START_SINGLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(20, -1)), 0 );
    m_singleQuoteStartTextCtrl->SetHelpText(_("Specify the single quote start replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_singleQuoteStartTextCtrl->SetToolTip(_("Specify the single quote start replacement."));
    itemFlexGridSizer36->Add(m_singleQuoteStartTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_startSingleQuoteButton = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_START_SINGLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(27, -1)), 0 );
    m_startSingleQuoteButton->SetHelpText(_("Specify the single quote start replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_startSingleQuoteButton->SetToolTip(_("Specify the single quote start replacement."));
    itemFlexGridSizer36->Add(m_startSingleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticText* itemStaticText40 = new wxStaticText( itemPanel27, wxID_STATIC, _("&End single quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText40, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_singleQuoteEndTextCtrl = new wxTextCtrl( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_END_SINGLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(20, -1)), 0 );
    m_singleQuoteEndTextCtrl->SetHelpText(_("Specify the single quote end replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_singleQuoteEndTextCtrl->SetToolTip(_("Specify the single quote end replacement."));
    itemFlexGridSizer36->Add(m_singleQuoteEndTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_endSingleQuoteButton = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_END_SINGLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(27, -1)), 0 );
    m_endSingleQuoteButton->SetHelpText(_("Specify the single quote end replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_endSingleQuoteButton->SetToolTip(_("Specify the single quote end replacement."));
    itemFlexGridSizer36->Add(m_endSingleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemBoxSizer34->Add(wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxButton* itemButton44 = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_RESET_SINGLE, _("Re&set"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton44->SetHelpText(_("Resets to the default settings."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton44->SetToolTip(_("Resets to the default settings."));
    itemBoxSizer34->Add(itemButton44, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemBoxSizer29->Add(wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox46 = new wxCheckBox( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_REPLACE_DOUBLE, _("Replace &double quotation marks"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox46->SetValue(false);
    itemCheckBox46->SetHelpText(_("Enables or disables double quote replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemCheckBox46->SetToolTip(_("Enables or disables double quote replacement."));
    itemBoxSizer29->Add(itemCheckBox46, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer29->Add(itemBoxSizer47, 0, wxGROW, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    itemBoxSizer47->Add(wxDLG_UNIT(itemPanel27, wxSize(13, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer49 = new wxFlexGridSizer(0, 3, 0, 0);
    itemBoxSizer47->Add(itemFlexGridSizer49, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxStaticText* itemStaticText50 = new wxStaticText( itemPanel27, wxID_STATIC, _("St&art double quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer49->Add(itemStaticText50, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_doubleQuoteStartTextCtrl = new wxTextCtrl( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(20, -1)), 0 );
    m_doubleQuoteStartTextCtrl->SetHelpText(_("Specify the double quote start replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_doubleQuoteStartTextCtrl->SetToolTip(_("Specify the double quote start replacement."));
    itemFlexGridSizer49->Add(m_doubleQuoteStartTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_startDoubleQuoteButton = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_START_DOUBLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(27, -1)), 0 );
    m_startDoubleQuoteButton->SetHelpText(_("Specify the double quote start replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_startDoubleQuoteButton->SetToolTip(_("Specify the double quote start replacement."));
    itemFlexGridSizer49->Add(m_startDoubleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticText* itemStaticText53 = new wxStaticText( itemPanel27, wxID_STATIC, _("E&nd double quote:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer49->Add(itemStaticText53, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_doubleQuoteEndTextCtrl = new wxTextCtrl( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(20, -1)), 0 );
    m_doubleQuoteEndTextCtrl->SetHelpText(_("Specify the double quote end replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_doubleQuoteEndTextCtrl->SetToolTip(_("Specify the double quote end replacement."));
    itemFlexGridSizer49->Add(m_doubleQuoteEndTextCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_endDoubleQuoteButton = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_END_DOUBLE, _("..."), wxDefaultPosition, wxDLG_UNIT(itemPanel27, wxSize(27, -1)), 0 );
    m_endDoubleQuoteButton->SetHelpText(_("Specify the double quote end replacement."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        m_endDoubleQuoteButton->SetToolTip(_("Specify the double quote end replacement."));
    itemFlexGridSizer49->Add(m_endDoubleQuoteButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemBoxSizer47->Add(wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxButton* itemButton57 = new wxButton( itemPanel27, ID_AUTOREPLACEEDITORDIALOG_RESET_DOUBLE, _("Rese&t"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton57->SetHelpText(_("Resets to the default settings."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton57->SetToolTip(_("Resets to the default settings."));
    itemBoxSizer47->Add(itemButton57, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemNotebook4->AddPage(itemPanel27, _("Custom Quotes"));

    itemBoxSizer3->Add(itemNotebook4, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer58 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer58, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton59 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton59->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton59->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer58->AddButton(itemButton59);

    wxButton* itemButton60 = new wxButton( itemDialog1, wxID_OK, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton60->SetHelpText(_("Closes this dialog."));
    if (wxRichTextAutoReplaceEditorDialog::ShowToolTips())
        itemButton60->SetToolTip(_("Closes this dialog."));
    itemStdDialogButtonSizer58->AddButton(itemButton60);

    itemStdDialogButtonSizer58->Realize();

    // Set validators
    m_enableCtrl->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_autoReplaceEnabled) );
    itemCheckBox33->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_singleQuoteReplacementEnabled) );
    itemCheckBox46->SetValidator( wxGenericValidator(& m_autoReplaceDB->GetProperties().m_doubleQuoteReplacementEnabled) );
////@end wxRichTextAutoReplaceEditorDialog content construction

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
    
    //m_startSingleQuoteButton->SetLabel(m_autoReplaceDB->GetProperties().m_singleQuoteStart);
    //m_endSingleQuoteButton->SetLabel(m_autoReplaceDB->GetProperties().m_singleQuoteEnd);

    //m_startDoubleQuoteButton->SetLabel(m_autoReplaceDB->GetProperties().m_doubleQuoteStart);
    //m_endDoubleQuoteButton->SetLabel(m_autoReplaceDB->GetProperties().m_doubleQuoteEnd);

    m_itemsCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAutoReplaceEditorDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Data transfer
bool wxRichTextAutoReplaceEditorDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    m_autoReplaceDB->GetProperties().m_singleQuoteStart = m_singleQuoteStartTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_singleQuoteEnd = m_singleQuoteEndTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_doubleQuoteStart = m_doubleQuoteStartTextCtrl->GetValue();
    m_autoReplaceDB->GetProperties().m_doubleQuoteEnd = m_doubleQuoteEndTextCtrl->GetValue();
    
    return true;
}

// Format an item
wxString wxRichTextAutoReplaceEditorDialog::FormatItem(wxRichTextAutoReplaceItem* item)
{
    wxString str = wxString::Format(_("%s becomes %s"), item->m_textTarget.c_str(), item->m_textReplacement.c_str());
    return str;
}

// Populate replace list
void wxRichTextAutoReplaceEditorDialog::PopulateReplaceList()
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
void wxRichTextAutoReplaceEditorDialog::ShowReplaceItem(int i)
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

wxBitmap wxRichTextAutoReplaceEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAutoReplaceEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAutoReplaceEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAutoReplaceEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAutoReplaceEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAutoReplaceEditorDialog icon retrieval
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogListboxSelected( wxCommandEvent& event )
{
    if (!m_ignoreUpdates)
        ShowReplaceItem(event.GetSelection());
}

/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_AUTOREPLACEEDITORDIALOG_LISTBOX
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogListboxToggled( wxCommandEvent& event )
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
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_ADD
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogAddClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogDeleteClick( wxCommandEvent& event )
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
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_DELETE
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogTargetTextTextUpdated( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementTextTextUpdated( wxCommandEvent& event )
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
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_TEXT
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementTextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_TARGET_TEXT
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogTargetTextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAutoReplaceEditorDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAutoReplaceEditorDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && GetHelpId() != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_START_SINGLE
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogStartSingleClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogEndSingleClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogStartDoubleClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogEndDoubleClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogResetSingleClick( wxCommandEvent& event )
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

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogResetDoubleClick( wxCommandEvent& event )
{
    //m_startDoubleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart());
    m_doubleQuoteStartTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart());
    m_autoReplaceDB->GetProperties().m_doubleQuoteStart = wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart();

    //m_endDoubleQuoteButton->SetLabel(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd());
    m_doubleQuoteEndTextCtrl->SetValue(wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd());
    m_autoReplaceDB->GetProperties().m_doubleQuoteEnd = wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementInsertSymbolClick( wxCommandEvent& WXUNUSED(event) )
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
 * wxEVT_UPDATE_UI event handler for ID_AUTOREPLACEEDITORDIALOG_REPLACEMENT_INSERT_SYMBOL
 */

void wxRichTextAutoReplaceEditorDialog::OnAutoreplaceeditordialogReplacementInsertSymbolUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_itemsCtrl->GetSelection() != -1);
}
