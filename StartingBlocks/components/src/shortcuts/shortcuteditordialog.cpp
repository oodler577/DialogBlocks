/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuteditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     02/02/2011 13:00:56
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "shortcuts/shortcuteditordialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxShortcutEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxShortcutEditorDialog, wxDialog )


/*
 * wxShortcutEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxShortcutEditorDialog, wxDialog )

////@begin wxShortcutEditorDialog event table entries
    EVT_BUTTON( wxID_HELP, wxShortcutEditorDialog::OnHelpClick )
////@end wxShortcutEditorDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxShortcutEditorDialog::sm_uiCustomization = NULL;
long wxShortcutEditorDialog::sm_helpId = -1;


/*
 * wxShortcutEditorDialog constructors
 */

wxShortcutEditorDialog::wxShortcutEditorDialog()
{
    Init();
}

wxShortcutEditorDialog::wxShortcutEditorDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxShortcutEditorDialog creator
 */

bool wxShortcutEditorDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxShortcutEditorDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxShortcutEditorDialog creation
    return true;
}

// Sets the shortcut manager
void wxShortcutEditorDialog::SetShortcutManager(wxShortcutManager* manager)
{
    wxShortcutEditorPanel::SetShortcutManager(manager);
}

/*
 * wxShortcutEditorDialog destructor
 */

wxShortcutEditorDialog::~wxShortcutEditorDialog()
{
////@begin wxShortcutEditorDialog destruction
////@end wxShortcutEditorDialog destruction
}


/*
 * Member initialisation
 */

void wxShortcutEditorDialog::Init()
{
    m_initialFavouriteId = -1;
    m_readOnlyStyles = false;

////@begin wxShortcutEditorDialog member initialisation
    m_shortcutPanel = NULL;
    m_buttonSizer = NULL;
    m_helpButton = NULL;
////@end wxShortcutEditorDialog member initialisation
}


/*
 * Control creation for wxShortcutEditorDialog
 */

void wxShortcutEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxShortcutEditorDialog content construction
    wxShortcutEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_shortcutPanel = new wxShortcutEditorPanel( itemDialog1, ID_SHORTCUTEDITORDIALOG_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemBoxSizer3->Add(m_shortcutPanel, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton6 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton6->SetDefault();
    itemButton6->SetHelpText(_("Closes the dialog."));
    if (wxShortcutEditorDialog::ShowToolTips())
        itemButton6->SetToolTip(_("Closes the dialog."));
    m_buttonSizer->AddButton(itemButton6);

    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    m_buttonSizer->AddButton(m_helpButton);

    m_buttonSizer->Realize();

////@end wxShortcutEditorDialog content construction

    m_shortcutPanel->SetInitialFavouriteId(GetInitialFavouriteId());
    m_shortcutPanel->SetReadOnlyStyles(GetReadOnlyStyles());
    
    UIUtilities::SetSuitablePanelBackgroundColour(m_shortcutPanel);

    if (!sm_uiCustomization || sm_helpId == -1)
    {
        m_buttonSizer->Show(m_helpButton, false);
    }
}


/*
 * Should we show tooltips?
 */

bool wxShortcutEditorDialog::ShowToolTips()
{
    if (sm_uiCustomization)
        return sm_uiCustomization->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxShortcutEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxShortcutEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxShortcutEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxShortcutEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxShortcutEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxShortcutEditorDialog icon retrieval
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxShortcutEditorDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (sm_uiCustomization && sm_helpId != -1)
        sm_uiCustomization->ShowHelp(sm_helpId, this);
}

