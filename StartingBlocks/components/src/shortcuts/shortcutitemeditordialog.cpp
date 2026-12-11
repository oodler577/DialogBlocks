/////////////////////////////////////////////////////////////////////////////
// Name:        wxshortcutitemeditordialog.cp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     02/02/2011 14:54:01
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "datautils/datautils.h"
#include "shortcuts/shortcutitemeditordialog.h"
#include "wx/richtext/richtextsymboldlg.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * wxShortcutItemEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxShortcutItemEditorDialog, wxScrollingDialog )


/*
 * wxShortcutItemEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxShortcutItemEditorDialog, wxScrollingDialog )

////@begin wxShortcutItemEditorDialog event table entries
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_PRIMARY_SHIFT, wxShortcutItemEditorDialog::OnShortcuteditorPrimaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_PRIMARY_CTRL, wxShortcutItemEditorDialog::OnShortcuteditorPrimaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_PRIMARY_ALT, wxShortcutItemEditorDialog::OnShortcuteditorPrimaryUpdate )
#if defined(__WXMAC__)
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_PRIMARY_RAW_CTRL, wxShortcutItemEditorDialog::OnShortcuteditorPrimaryRawCtrlUpdate )
#endif

    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_PRIMARY_KEY, wxShortcutItemEditorDialog::OnShortcuteditorPrimaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_SECONDARY_SHIFT, wxShortcutItemEditorDialog::OnShortcuteditorSecondaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_SECONDARY_CTRL, wxShortcutItemEditorDialog::OnShortcuteditorSecondaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_SECONDARY_ALT, wxShortcutItemEditorDialog::OnShortcuteditorSecondaryUpdate )
#if defined(__WXMAC__)
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_SECONDARY_RAW_CTRL, wxShortcutItemEditorDialog::OnShortcuteditorSecondaryRawCtrlUpdate )
#endif

    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_SECONDARY_KEY, wxShortcutItemEditorDialog::OnShortcuteditorSecondaryUpdate )
    EVT_UPDATE_UI( ID_SHORTCUTEDITOR_NAME, wxShortcutItemEditorDialog::OnShortcuteditorNameUpdate )
    EVT_BUTTON( ID_SHORTCUTEDITOR_INSERT_SYMBOL, wxShortcutItemEditorDialog::OnShortcuteditorInsertSymbolClick )
    EVT_BUTTON( wxID_OK, wxShortcutItemEditorDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxShortcutItemEditorDialog::OnHelpClick )
////@end wxShortcutItemEditorDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxShortcutItemEditorDialog::sm_uiCustomization = NULL;
long wxShortcutItemEditorDialog::sm_helpId = -1;

/*
 * wxShortcutItemEditorDialog constructors
 */

wxShortcutItemEditorDialog::wxShortcutItemEditorDialog()
{
    Init();
}

wxShortcutItemEditorDialog::wxShortcutItemEditorDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxShortcutItemEditorDialog creator
 */

bool wxShortcutItemEditorDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxShortcutItemEditorDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxShortcutItemEditorDialog creation
    return true;
}

/*
 * wxShortcutItemEditorDialog destructor
 */

wxShortcutItemEditorDialog::~wxShortcutItemEditorDialog()
{
////@begin wxShortcutItemEditorDialog destruction
////@end wxShortcutItemEditorDialog destruction
}

/*
 * Member initialisation
 */

void wxShortcutItemEditorDialog::Init()
{
    m_shortcutManager = NULL;
    m_symbolMode = false;
    m_newShortcut = false;

////@begin wxShortcutItemEditorDialog member initialisation
    m_innerSizer = NULL;
    m_titleCtrl = NULL;
    m_primaryShortcutCheckbox = NULL;
    m_primaryShiftCtrl = NULL;
    m_primaryCtrlCtrl = NULL;
    m_primaryAltCtrl = NULL;
#if defined(__WXMAC__)
    m_primaryRawCtrlCtrl = NULL;
#endif
    m_primaryKeyCtrl = NULL;
    m_secondaryShortcutCheckbox = NULL;
    m_secondaryShiftCtrl = NULL;
    m_secondaryCtrlCtrl = NULL;
    m_secondaryAltCtrl = NULL;
#if defined(__WXMAC__)
    m_secondaryRawCtrlCtrl = NULL;
#endif
    m_secondaryKeyCtrl = NULL;
    m_symbolSizer = NULL;
    m_shortcutName = NULL;
    m_symbolCtrl = NULL;
    m_buttonSizer = NULL;
    m_okButton = NULL;
    m_helpButton = NULL;
////@end wxShortcutItemEditorDialog member initialisation
}

/*
 * Control creation for wxShortcutItemEditorDialog
 */

void wxShortcutItemEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxShortcutItemEditorDialog content construction
    wxShortcutItemEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_titleCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("Editing shortcut for ..."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_titleCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(itemBoxSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_primaryShortcutCheckbox = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY, _("Primary shortcut, used from the main application window:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_primaryShortcutCheckbox->SetValue(false);
    m_primaryShortcutCheckbox->SetHelpText(_("Enables the primary shortcut."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryShortcutCheckbox->SetToolTip(_("Enables the primary shortcut."));
    itemBoxSizer6->Add(m_primaryShortcutCheckbox, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer8->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_primaryShiftCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY_SHIFT, _("Shift"), wxDefaultPosition, wxDefaultSize, 0 );
    m_primaryShiftCtrl->SetValue(false);
    m_primaryShiftCtrl->SetHelpText(_("The Shift modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryShiftCtrl->SetToolTip(_("The Shift modifier."));
    itemBoxSizer8->Add(m_primaryShiftCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_primaryCtrlCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY_CTRL, _("Ctrl"), wxDefaultPosition, wxDefaultSize, 0 );
    m_primaryCtrlCtrl->SetValue(false);
    m_primaryCtrlCtrl->SetHelpText(_("The Control modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryCtrlCtrl->SetToolTip(_("The Control modifier."));
    itemBoxSizer8->Add(m_primaryCtrlCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_primaryAltCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY_ALT, _("Alt"), wxDefaultPosition, wxDefaultSize, 0 );
    m_primaryAltCtrl->SetValue(false);
    m_primaryAltCtrl->SetHelpText(_("The Alt modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryAltCtrl->SetToolTip(_("The Alt modifier."));
    itemBoxSizer8->Add(m_primaryAltCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__WXMAC__)
    m_primaryRawCtrlCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY_RAW_CTRL, _("Ctrl"), wxDefaultPosition, wxDefaultSize, 0 );
    m_primaryRawCtrlCtrl->SetValue(false);
    m_primaryRawCtrlCtrl->SetHelpText(_("The Raw Control modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryRawCtrlCtrl->SetToolTip(_("The Raw Control modifier."));
    itemBoxSizer8->Add(m_primaryRawCtrlCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    wxArrayString m_primaryKeyCtrlStrings;
    m_primaryKeyCtrl = new wxComboBox( itemDialog1, ID_SHORTCUTEDITOR_PRIMARY_KEY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), m_primaryKeyCtrlStrings, wxCB_READONLY );
    m_primaryKeyCtrl->SetHelpText(_("The primary shortcut key."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_primaryKeyCtrl->SetToolTip(_("The primary shortcut key."));
    itemBoxSizer8->Add(m_primaryKeyCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_secondaryShortcutCheckbox = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY, _("Secondary shortcut, used after a \"prefix\" command:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_secondaryShortcutCheckbox->SetValue(false);
    m_secondaryShortcutCheckbox->SetHelpText(_("Enables the secondary shortcut."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryShortcutCheckbox->SetToolTip(_("Enables the secondary shortcut."));
    itemBoxSizer16->Add(m_secondaryShortcutCheckbox, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer16->Add(itemBoxSizer18, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer18->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_secondaryShiftCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY_SHIFT, _("Shift"), wxDefaultPosition, wxDefaultSize, 0 );
    m_secondaryShiftCtrl->SetValue(false);
    m_secondaryShiftCtrl->SetHelpText(_("The Shift modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryShiftCtrl->SetToolTip(_("The Shift modifier."));
    itemBoxSizer18->Add(m_secondaryShiftCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_secondaryCtrlCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY_CTRL, _("Ctrl"), wxDefaultPosition, wxDefaultSize, 0 );
    m_secondaryCtrlCtrl->SetValue(false);
    m_secondaryCtrlCtrl->SetHelpText(_("The Control modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryCtrlCtrl->SetToolTip(_("The Control modifier."));
    itemBoxSizer18->Add(m_secondaryCtrlCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_secondaryAltCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY_ALT, _("Alt"), wxDefaultPosition, wxDefaultSize, 0 );
    m_secondaryAltCtrl->SetValue(false);
    m_secondaryAltCtrl->SetHelpText(_("The Alt modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryAltCtrl->SetToolTip(_("The Alt modifier."));
    itemBoxSizer18->Add(m_secondaryAltCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__WXMAC__)
    m_secondaryRawCtrlCtrl = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY_RAW_CTRL, _("Ctrl"), wxDefaultPosition, wxDefaultSize, 0 );
    m_secondaryRawCtrlCtrl->SetValue(false);
    m_secondaryRawCtrlCtrl->SetHelpText(_("The Raw Control modifier."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryRawCtrlCtrl->SetToolTip(_("The Raw Control modifier."));
    itemBoxSizer18->Add(m_secondaryRawCtrlCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    wxArrayString m_secondaryKeyCtrlStrings;
    m_secondaryKeyCtrl = new wxComboBox( itemDialog1, ID_SHORTCUTEDITOR_SECONDARY_KEY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), m_secondaryKeyCtrlStrings, wxCB_READONLY );
    m_secondaryKeyCtrl->SetHelpText(_("The secondary shortcut key."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_secondaryKeyCtrl->SetToolTip(_("The secondary shortcut key."));
    itemBoxSizer18->Add(m_secondaryKeyCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_symbolSizer = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(m_symbolSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText27 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_symbolSizer->Add(itemStaticText27, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_shortcutName = new wxTextCtrl( itemDialog1, ID_SHORTCUTEDITOR_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_shortcutName->SetHelpText(_("The shortcut name."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_shortcutName->SetToolTip(_("The shortcut name."));
    m_symbolSizer->Add(m_shortcutName, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Symbol:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_symbolSizer->Add(itemStaticText29, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxHORIZONTAL);
    m_symbolSizer->Add(itemBoxSizer30, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_symbolCtrl = new wxTextCtrl( itemDialog1, ID_SHORTCUTEDITOR_SYMBOL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_symbolCtrl->SetHelpText(_("The symbol or text associated with this shortcut."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        m_symbolCtrl->SetToolTip(_("The symbol or text associated with this shortcut."));
    itemBoxSizer30->Add(m_symbolCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton32 = new wxButton( itemDialog1, ID_SHORTCUTEDITOR_INSERT_SYMBOL, _("Insert S&ymbol..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton32->SetHelpText(_("Prompts for a Unicode symbol."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Prompts for a Unicode symbol."));
    itemBoxSizer30->Add(itemButton32, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox33 = new wxCheckBox( itemDialog1, ID_SHORTCUTEDITOR_FAVOURITE, _("&Favourite"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox33->SetValue(false);
    itemCheckBox33->SetHelpText(_("If checked, will appear in favourites menu."));
    if (wxShortcutItemEditorDialog::ShowToolTips())
        itemCheckBox33->SetToolTip(_("If checked, will appear in favourites menu."));
    m_innerSizer->Add(itemCheckBox33, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine34 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine34, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer = new wxStdDialogButtonSizer;

    m_innerSizer->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    m_okButton = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    m_okButton->SetDefault();
    m_buttonSizer->AddButton(m_okButton);

    wxButton* itemButton37 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    m_buttonSizer->AddButton(itemButton37);

    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    m_buttonSizer->AddButton(m_helpButton);

    m_buttonSizer->Realize();

    // Set validators
    m_shortcutName->SetValidator( wxGenericValidator(& m_shortcut.m_name) );
    m_symbolCtrl->SetValidator( wxGenericValidator(& m_shortcut.m_stringValue) );
    itemCheckBox33->SetValidator( wxGenericValidator(& m_shortcut.m_isFavourite) );
////@end wxShortcutItemEditorDialog content construction

    m_originalName = m_shortcut.m_name;
    m_originalEditingFont = m_symbolCtrl->GetFont();

    if (!m_shortcut.GetFontName().IsEmpty())
    {
        wxFont font(m_originalEditingFont.GetPointSize(), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, m_shortcut.GetFontName());
        m_symbolCtrl->SetFont(font);
    }

#ifdef __WXMAC__
    m_primaryCtrlCtrl->SetLabel(wxT("Cmd"));
    m_secondaryCtrlCtrl->SetLabel(wxT("Cmd"));
#endif

    if (!m_symbolMode)
    {
        m_innerSizer->Show(m_symbolSizer, false);
    }
    else if (m_newShortcut)
    {
        m_innerSizer->Show(m_titleCtrl, false);
    }

    if (!sm_uiCustomization || sm_helpId == -1)
    {
        m_buttonSizer->Show(m_helpButton, false);
    }

    m_okButton->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxShortcutItemEditorDialog::ShowToolTips()
{
    if (sm_uiCustomization)
        return sm_uiCustomization->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxShortcutItemEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxShortcutItemEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxShortcutItemEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxShortcutItemEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxShortcutItemEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxShortcutItemEditorDialog icon retrieval
}

bool wxShortcutItemEditorDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    m_shortcut.GetPrimaryShortcut().Enable(m_primaryShortcutCheckbox->GetValue());

    int flags = 0;
    if (m_primaryShiftCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_SHIFT;
    if (m_primaryCtrlCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_CTRL;
    if (m_primaryAltCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_ALT;
#ifdef __WXMAC__
    if (m_primaryRawCtrlCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_RAW_CTRL;
#endif
    m_shortcut.GetPrimaryShortcut().SetInternalShortcutFlags(flags);

    int keyCode = 0;
    if (m_shortcut.GetPrimaryShortcut().IsEnabled())
    {
        int sel = m_primaryKeyCtrl->GetSelection();
        if (sel != -1)
        {
            keyCode = m_utils.GetKeyCodes()[sel];
        }
    }
    m_shortcut.GetPrimaryShortcut().SetShortcutKey(keyCode);

    m_shortcut.GetSecondaryShortcut().Enable(m_secondaryShortcutCheckbox->GetValue());

    flags = 0;
    if (m_secondaryShiftCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_SHIFT;
    if (m_secondaryCtrlCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_CTRL;
    if (m_secondaryAltCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_ALT;
#ifdef __WXMAC__
    if (m_secondaryRawCtrlCtrl->GetValue())
        flags |= wxSHORTCUT_ACCEL_RAW_CTRL;
#endif
    m_shortcut.GetSecondaryShortcut().SetInternalShortcutFlags(flags);

    keyCode = 0;
    if (m_shortcut.GetSecondaryShortcut().IsEnabled())
    {
        int sel = m_secondaryKeyCtrl->GetSelection();
        if (sel != -1)
        {
            keyCode = m_utils.GetKeyCodes()[sel];
        }
    }
    m_shortcut.GetSecondaryShortcut().SetShortcutKey(keyCode);

    return true;
}

bool wxShortcutItemEditorDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    m_titleCtrl->SetLabel(wxString(_("Editing shortcut for")) + wxString(wxT(" ")) + wxGetTranslation(m_shortcut.GetName()));

    m_primaryKeyCtrl->Clear();
    m_primaryKeyCtrl->Freeze();
    m_primaryKeyCtrl->Append(m_utils.GetKeyNames());
    m_primaryKeyCtrl->Thaw();

    m_secondaryKeyCtrl->Clear();
    m_secondaryKeyCtrl->Freeze();
    m_secondaryKeyCtrl->Append(m_utils.GetKeyNames());
    m_secondaryKeyCtrl->Thaw();

    m_primaryShortcutCheckbox->SetValue(m_shortcut.GetPrimaryShortcut().IsEnabled());

    m_primaryShiftCtrl->SetValue((m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_SHIFT) != 0);
    m_primaryCtrlCtrl->SetValue((m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_CTRL) != 0);
    m_primaryAltCtrl->SetValue((m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_ALT) != 0);
#ifdef __WXMAC__
    m_primaryRawCtrlCtrl->SetValue((m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_RAW_CTRL) != 0);
#endif

    int idx = 0;
    if (m_shortcut.GetPrimaryShortcut().IsEnabled())
    {
        idx = m_utils.GetKeyCodes().Index(m_shortcut.GetPrimaryShortcut().GetShortcutKey());
        if (idx == -1)
            idx = 0;
    }
    m_primaryKeyCtrl->SetSelection(idx);

    m_secondaryShortcutCheckbox->SetValue(m_shortcut.GetSecondaryShortcut().IsEnabled());

    m_secondaryShiftCtrl->SetValue((m_shortcut.GetSecondaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_SHIFT) != 0);
    m_secondaryCtrlCtrl->SetValue((m_shortcut.GetSecondaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_CTRL) != 0);
    m_secondaryAltCtrl->SetValue((m_shortcut.GetSecondaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_ALT) != 0);
#ifdef __WXMAC__
    m_secondaryRawCtrlCtrl->SetValue((m_shortcut.GetSecondaryShortcut().GetInternalShortcutFlags() & wxSHORTCUT_ACCEL_RAW_CTRL) != 0);
#endif

    idx = 0;
    if (m_shortcut.GetSecondaryShortcut().IsEnabled())
    {
        idx = m_utils.GetKeyCodes().Index(m_shortcut.GetSecondaryShortcut().GetShortcutKey());
        if (idx == -1)
            idx = 0;
    }
    m_secondaryKeyCtrl->SetSelection(idx);

    return true;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_PRIMARY_SHIFT
 */

void wxShortcutItemEditorDialog::OnShortcuteditorPrimaryUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_primaryShortcutCheckbox->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_SECONDARY_SHIFT
 */

void wxShortcutItemEditorDialog::OnShortcuteditorSecondaryUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_secondaryShortcutCheckbox->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxShortcutItemEditorDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    if (m_shortcutManager)
    {
        if (m_shortcut.GetPrimaryShortcut().IsEnabled())
        {
            wxShortcutUtils utils;
            wxArrayString badShortcuts;
            wxArrayInt arr = m_shortcutManager->GetShortcuts().FindIndexesByShortcut(m_shortcut.GetPrimaryShortcut().GetShortcutKey(), m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags(), true);
            if (arr.GetCount() > 0)
            {
                size_t i;
                for (i = 0; i < arr.GetCount(); i++)
                {
                    int idx = arr[i];
                    const wxShortcut& otherShortcut = m_shortcutManager->GetShortcuts().GetShortcuts()[idx];

                    // If not the exact same shortcut...
                    if (!(((otherShortcut.GetName() == m_shortcut.GetName()) || (otherShortcut.GetName() == m_originalName))
                            && otherShortcut.GetCategory() == m_shortcut.GetCategory()))
                    {
                        // If we have clashing shortcuts in the same dynamic menu group, that's fine,
                        // because the overall menubar would not have duplicates.
                        // We will pass on checking the possibility that there may be duplicates
                        // within the same dynamic menu.
                        if (otherShortcut.GetDynamicMenuGroup().IsEmpty() || m_shortcut.GetDynamicMenuGroup().IsEmpty() ||
                            (otherShortcut.GetDynamicMenuGroup() != m_shortcut.GetDynamicMenuGroup()))
                        {
                            //wxString shortcutStr = utils.MakeShortcutString(otherShortcut.GetPrimaryShortcut());
                            wxString name = otherShortcut.GetCategory() + wxT("/") + otherShortcut.GetName();
                            badShortcuts.Add(name);
                        }
                    }
                }

                if (badShortcuts.GetCount() > 0)
                {
                    wxString name = DataUtilities::ArrayToString(badShortcuts, wxT("\n"));
                    wxMessageBox(wxString::Format(_("Sorry, there is a clash with one or more primary shortcut:\n\n%s"), name.c_str()), _("Shortcut Clash"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                    return;
                }
            }
            int key = m_shortcut.GetPrimaryShortcut().GetShortcutKey();
            if (m_shortcut.GetPrimaryShortcut().GetInternalShortcutFlags() == 0 && !(key >= WXK_F1 && key <= WXK_F12))
            {
                wxMessageBox(_("At least one modifier must be specified for the primary shortcut."), _("Shortcut Modifier Problem"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                return;
            }
        }

        if (m_shortcut.GetSecondaryShortcut().IsEnabled())
        {
            wxShortcutUtils utils;
            wxArrayString badShortcuts;
            wxArrayInt arr = m_shortcutManager->GetShortcuts().FindIndexesByShortcut(m_shortcut.GetSecondaryShortcut().GetShortcutKey(), m_shortcut.GetSecondaryShortcut().GetInternalShortcutFlags(), false);
            if (arr.GetCount() > 0)
            {
                size_t i;
                for (i = 0; i < arr.GetCount(); i++)
                {
                    int idx = arr[i];
                    const wxShortcut& otherShortcut = m_shortcutManager->GetShortcuts().GetShortcuts()[idx];

                    // If not the exact same shortcut...
                    if (!(otherShortcut.GetName() == m_shortcut.GetName() && otherShortcut.GetCategory() == m_shortcut.GetCategory()))
                    {
                        // If we have clashing shortcuts in the same dynamic menu group, that's fine,
                        // because the overall menubar would not have duplicates.
                        // We will pass on checking the possibility that there may be duplicates
                        // within the same dynamic menu.
                        if (otherShortcut.GetDynamicMenuGroup().IsEmpty() || m_shortcut.GetDynamicMenuGroup().IsEmpty() ||
                            (otherShortcut.GetDynamicMenuGroup() != m_shortcut.GetDynamicMenuGroup()))
                        {
                            //wxString shortcutStr = utils.MakeShortcutString(otherShortcut.GetPrimaryShortcut());
                            wxString name = otherShortcut.GetCategory() + wxT("/") + otherShortcut.GetName();
                            badShortcuts.Add(name);
                        }
                    }
                }

                if (badShortcuts.GetCount() > 0)
                {
                    wxString name = DataUtilities::ArrayToString(badShortcuts, wxT("\n"));
                    wxMessageBox(wxString::Format(_("Sorry, there is a clash with one or more secondary shortcut %s:\n\n"), name.c_str()), _("Shortcut Clash"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                    return;
                }
            }
        }

        if (GetSymbolMode() /* && GetNewShortcut() */)
        {
            if (m_shortcut.GetName().IsEmpty())
            {
                wxMessageBox(wxString::Format(_("Sorry, you must give a name to this shortcut.")), _("New Shortcut"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                return;
            }

            if (m_originalName != m_shortcut.GetName() && -1 != m_shortcutManager->GetShortcuts().FindByCategoryAndName(m_shortcut.GetCategory(), m_shortcut.GetName()))
            {
                wxString name = m_shortcut.GetName();
                wxMessageBox(wxString::Format(_("Sorry, there was already a symbol shortcut called %s."), name.c_str()), _("New Shortcut"), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
                return;
            }
        }
    }

    EndModal(wxID_OK);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxShortcutItemEditorDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (sm_uiCustomization && sm_helpId != -1)
        sm_uiCustomization->ShowHelp(sm_helpId, this);
}

#ifdef __WXMAC__
/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_PRIMARY_SHIFT
 */

void wxShortcutItemEditorDialog::OnShortcuteditorPrimaryRawCtrlUpdate( wxUpdateUIEvent& event )
{
    OnShortcuteditorPrimaryUpdate(event);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_SECONDARY_SHIFT
 */

void wxShortcutItemEditorDialog::OnShortcuteditorSecondaryRawCtrlUpdate( wxUpdateUIEvent& event )
{
    OnShortcuteditorSecondaryUpdate(event);
}

#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITOR_INSERT_SYMBOL
 */

void wxShortcutItemEditorDialog::OnShortcuteditorInsertSymbolClick( wxCommandEvent& WXUNUSED(event) )
{
    wxSymbolPickerDialog dialog(wxEmptyString, m_shortcut.GetFontName(), wxEmptyString, this);
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!dialog.UseNormalFont() && !dialog.GetFontName().IsEmpty())
        {
            m_shortcut.SetFontName(dialog.GetFontName());

            wxFont font(m_originalEditingFont.GetPointSize(), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, m_shortcut.GetFontName());
            m_symbolCtrl->SetFont(font);
        }
        else
        {
            m_shortcut.SetFontName(wxEmptyString);
            m_symbolCtrl->SetFont(m_originalEditingFont);
        }
        
        m_symbolCtrl->SetInsertionPointEnd();
        m_symbolCtrl->WriteText(dialog.GetSymbol());
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITOR_NAME
 */

void wxShortcutItemEditorDialog::OnShortcuteditorNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
    //event.Enable(m_newShortcut);
}
