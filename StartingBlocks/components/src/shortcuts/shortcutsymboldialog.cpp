/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuts/shortcutsymboldialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/05/2020 11:22:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "shortcuts/shortcutsymboldialog.h"
#include "shortcuts/shortcuts.h"
#include "shortcuts/shortcuteditordialog.h"
#include "shortcuts/shortcutitemeditordialog.h"
#include "uiutils/uiutils.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxShortcutSymbolDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxShortcutSymbolDialog, wxDialog )

/*
 * wxShortcutSymbolDialog event table definition
 */

BEGIN_EVENT_TABLE( wxShortcutSymbolDialog, wxDialog )

////@begin wxShortcutSymbolDialog event table entries
    EVT_BUTTON( ID_SHORTCUTSYMBOLDIALOG_EDIT, wxShortcutSymbolDialog::OnShortcutsymboldialogEditClick )
    EVT_UPDATE_UI( ID_SHORTCUTSYMBOLDIALOG_EDIT, wxShortcutSymbolDialog::OnShortcutsymboldialogEditUpdate )
    EVT_BUTTON( ID_SHORTCUTSYMBOLDIALOG_ADD, wxShortcutSymbolDialog::OnShortcutsymboldialogAddClick )
    EVT_BUTTON( ID_SHORTCUTSYMBOLDIALOG_MANAGE, wxShortcutSymbolDialog::OnShortcutsymboldialogManageClick )
    EVT_BUTTON( wxID_OK, wxShortcutSymbolDialog::OnOkClick )
    EVT_UPDATE_UI( wxID_OK, wxShortcutSymbolDialog::OnOkUpdate )
    EVT_BUTTON( wxID_HELP, wxShortcutSymbolDialog::OnHelpClick )
////@end wxShortcutSymbolDialog event table entries

    EVT_LISTBOX_DCLICK(wxID_ANY, wxShortcutSymbolDialog::OnShortcutsymboldialogDoubleClick)

END_EVENT_TABLE()

wxUICustomization* wxShortcutSymbolDialog::sm_uiCustomization = NULL;
long wxShortcutSymbolDialog::sm_helpId = -1;

/*
 * wxShortcutSymbolDialog constructors
 */

wxShortcutSymbolDialog::wxShortcutSymbolDialog()
{
    Init();
}

wxShortcutSymbolDialog::wxShortcutSymbolDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}/*
 * wxShortcutSymbolDialog creator
 */

bool wxShortcutSymbolDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxShortcutSymbolDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxShortcutSymbolDialog creation
    return true;
}

/*
 * wxShortcutSymbolDialog destructor
 */

wxShortcutSymbolDialog::~wxShortcutSymbolDialog()
{
////@begin wxShortcutSymbolDialog destruction
////@end wxShortcutSymbolDialog destruction
}

/*
 * Member initialisation
 */

void wxShortcutSymbolDialog::Init()
{
    m_shortcutManager = NULL;
    
////@begin wxShortcutSymbolDialog member initialisation
    m_shortcutsCtrl = NULL;
////@end wxShortcutSymbolDialog member initialisation
}

/*
 * Control creation for wxShortcutSymbolDialog
 */

void wxShortcutSymbolDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxShortcutSymbolDialog content construction
    wxShortcutSymbolDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer1, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer1->Add(itemBoxSizer3, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_shortcutsCtrl = new wxShortcutFavouritesListBox( itemDialog1, ID_SHORTCUTSYMBOLDIALOG_SYMBOLS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(180, 150)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer3->Add(m_shortcutsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton6 = new wxButton( itemDialog1, ID_SHORTCUTSYMBOLDIALOG_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton6->SetHelpText(_("Edits the selected shortcut."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton6->SetToolTip(_("Edits the selected shortcut."));
    itemBoxSizer5->Add(itemButton6, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton7 = new wxButton( itemDialog1, ID_SHORTCUTSYMBOLDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetHelpText(_("Adds a symbol shortcut to the Symbols category."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton7->SetToolTip(_("Adds a symbol shortcut to the Symbols category."));
    itemBoxSizer5->Add(itemButton7, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer5->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_SHORTCUTSYMBOLDIALOG_MANAGE, _("&Manage"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Edits all of the shortcuts."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Edits all of the shortcuts."));
    itemBoxSizer5->Add(itemButton9, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer10 = new wxStdDialogButtonSizer;

    itemBoxSizer1->Add(itemStdDialogButtonSizer10, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_OK, _("&Insert"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemButton11->SetHelpText(_("Inserts the selected item."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Inserts the selected item."));
    itemStdDialogButtonSizer10->AddButton(itemButton11);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Closes the dialog without inserting a symbol."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Closes the dialog without inserting a symbol."));
    itemStdDialogButtonSizer10->AddButton(itemButton12);

    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Shows help on this dialog."));
    if (wxShortcutSymbolDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer10->AddButton(itemButton13);

    itemStdDialogButtonSizer10->Realize();

////@end wxShortcutSymbolDialog content construction

    m_shortcutsCtrl->SetShortcuts(GetShortcutManager());

    // Only show symbol shortcuts in this dialog
    m_shortcutsCtrl->SetCategory(wxT("Symbols"));

    m_shortcutsCtrl->UpdateView();
}

/*
 * Should we show tooltips?
 */

bool wxShortcutSymbolDialog::ShowToolTips()
{
    if (sm_uiCustomization)
        return sm_uiCustomization->UseToolTips();
    else
        return true;
}

// Returns the command id of the selected symbol, or -1 if none
long wxShortcutSymbolDialog::GetSelectedShortcutId() const
{
    return m_shortcutsCtrl->GetSelectedShortcutId();
}    

/*
 * Get bitmap resources
 */

wxBitmap wxShortcutSymbolDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxShortcutSymbolDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxShortcutSymbolDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxShortcutSymbolDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxShortcutSymbolDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxShortcutSymbolDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_EDIT
 */

void wxShortcutSymbolDialog::OnShortcutsymboldialogEditClick( wxCommandEvent& event )
{
    int cmdId = m_shortcutsCtrl->GetSelectedShortcutId();
    if (cmdId != -1)
    {
        int idx = m_shortcutManager->GetShortcuts().FindByCmd(cmdId);
        if (idx != -1)
        {
            wxShortcut& shortcut = m_shortcutManager->GetShortcuts().GetShortcuts()[idx];
            m_shortcutManager->EditShortcut(shortcut, this);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTSYMBOLDIALOG_EDIT
 */

void wxShortcutSymbolDialog::OnShortcutsymboldialogEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_shortcutsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_ADD
 */

void wxShortcutSymbolDialog::OnShortcutsymboldialogAddClick( wxCommandEvent& event )
{
    wxString name;
    wxShortcut shortcut;
    shortcut.SetName(name);
    shortcut.SetCategory(wxT("Symbols"));
    shortcut.SetFavourite(true);
    shortcut.SetType(wxT("symbol"));
    shortcut.SetCmd(wxWindow::NewControlId());

    wxShortcutItemEditorDialog dialog;
    dialog.SetShortcut(shortcut);
    dialog.SetShortcutManager(GetShortcutManager());
    dialog.SetSymbolMode(true);

    dialog.Create(this);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxShortcut shortcut2 = dialog.GetShortcut();
        GetShortcutManager()->GetShortcuts().AddShortcut(shortcut2);
        GetShortcutManager()->SetModified(true);

        m_shortcutsCtrl->UpdateView();
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTSYMBOLDIALOG_MANAGE
 */

void wxShortcutSymbolDialog::OnShortcutsymboldialogManageClick( wxCommandEvent& event )
{
    GetShortcutManager()->GetShortcuts().Sort();    

    wxShortcutEditorDialog dialog;
    //if (project && project->IsReadOnly())
    //    dialog.SetReadOnlyStyles(true);

    dialog.SetShortcutManager(GetShortcutManager());
    // ??
    //dialog.SetInitialFavouriteId(favouriteId);
    dialog.Create(this);
    dialog.ShowModal();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxShortcutSymbolDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_shortcutsCtrl->GetSelection() != -1)
    {
        EndModal(wxID_OK);
    }
    
    wxMessageBox(_("Please select an item in the list."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
}

void wxShortcutSymbolDialog::OnShortcutsymboldialogDoubleClick( wxCommandEvent& event )
{
    m_shortcutsCtrl->SetSelection(event.GetSelection());
    EndModal(wxID_OK);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wxShortcutSymbolDialog::OnOkUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_shortcutsCtrl && m_shortcutsCtrl->GetSelection() != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxShortcutSymbolDialog::OnHelpClick( wxCommandEvent& event )
{
    if (sm_uiCustomization && sm_helpId != -1)
        sm_uiCustomization->ShowHelp(sm_helpId, this);
}
