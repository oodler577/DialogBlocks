/////////////////////////////////////////////////////////////////////////////
// Name:        commandhistorydialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/17/17 12:11:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
////@end includes

#include "uiutils/commandhistorydialog.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

wxUICustomization* wxCommandHistoryDialog::sm_uiCustomization = NULL;
long               wxCommandHistoryDialog::sm_helpId = -1;
/*
 * wxCommandHistoryDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxCommandHistoryDialog, wxDialog )

/*
 * wxCommandHistoryDialog event table definition
 */

BEGIN_EVENT_TABLE( wxCommandHistoryDialog, wxDialog )

////@begin wxCommandHistoryDialog event table entries
    EVT_BUTTON( ID_COMMANDHISTORYDIALOG_UNDO, wxCommandHistoryDialog::OnCommandhistorydialogUndoClick )
    EVT_UPDATE_UI( ID_COMMANDHISTORYDIALOG_UNDO, wxCommandHistoryDialog::OnCommandhistorydialogUndoUpdate )
    EVT_BUTTON( ID_COMMANDHISTORYDIALOG_REDO, wxCommandHistoryDialog::OnCommandhistorydialogRedoClick )
    EVT_UPDATE_UI( ID_COMMANDHISTORYDIALOG_REDO, wxCommandHistoryDialog::OnCommandhistorydialogRedoUpdate )
    EVT_BUTTON( wxID_HELP, wxCommandHistoryDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxCommandHistoryDialog::OnHelpUpdate )
////@end wxCommandHistoryDialog event table entries

END_EVENT_TABLE()

/*
 * wxCommandHistoryDialog constructors
 */

wxCommandHistoryDialog::wxCommandHistoryDialog()
{
    Init();
}

wxCommandHistoryDialog::wxCommandHistoryDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxCommandHistoryDialog creator
 */

bool wxCommandHistoryDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxCommandHistoryDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxCommandHistoryDialog creation
    return true;
}

/*
 * wxCommandHistoryDialog destructor
 */

wxCommandHistoryDialog::~wxCommandHistoryDialog()
{
////@begin wxCommandHistoryDialog destruction
////@end wxCommandHistoryDialog destruction
}

/*
 * Member initialisation
 */

void wxCommandHistoryDialog::Init()
{
    m_commandProcessor = NULL;
    
////@begin wxCommandHistoryDialog member initialisation
    m_commandsCtrl = NULL;
////@end wxCommandHistoryDialog member initialisation
}

/*
 * Control creation for wxCommandHistoryDialog
 */

void wxCommandHistoryDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxCommandHistoryDialog content construction
    wxCommandHistoryDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Command history"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_commandsCtrl = new wxCommandHistoryListBox( itemDialog1, ID_COMMANDHISTORYDIALOG_COMMANDS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(240, 160)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer3->Add(m_commandsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton6 = new wxButton( itemDialog1, ID_COMMANDHISTORYDIALOG_UNDO, _("Undo"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton6->SetHelpText(_("Undoes the last command"));
    if (wxCommandHistoryDialog::ShowToolTips())
        itemButton6->SetToolTip(_("Undoes the last command"));
    itemBoxSizer3->Add(itemButton6, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton7 = new wxButton( itemDialog1, ID_COMMANDHISTORYDIALOG_REDO, _("Redo"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetHelpText(_("Repeats the last undone command"));
    if (wxCommandHistoryDialog::ShowToolTips())
        itemButton7->SetToolTip(_("Repeats the last undone command"));
    itemBoxSizer3->Add(itemButton7, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine8 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine8, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer9 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetDefault();
    itemButton10->SetHelpText(_("Closes this dialog."));
    if (wxCommandHistoryDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Closes this dialog."));
    itemStdDialogButtonSizer9->AddButton(itemButton10);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Shows help on this dialog."));
    if (wxCommandHistoryDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer9->AddButton(itemButton11);

    itemStdDialogButtonSizer9->Realize();

////@end wxCommandHistoryDialog content construction

    m_commandsCtrl->SetDialog(this);
}

/*
 * Should we show tooltips?
 */

bool wxCommandHistoryDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Data transfer
bool wxCommandHistoryDialog::TransferDataToWindow()
{
    if (m_commandProcessor)
    {
        size_t count = m_commandProcessor->GetCommands().GetCount();
        m_commandsCtrl->SetItemCount(count);
        m_commandsCtrl->RefreshAll();
    }

    return wxDialog::TransferDataToWindow();
}

// Override to return HTML for the given command
wxString wxCommandHistoryDialog::GetCommandHTML(size_t i) const
{
    wxString html;
    if (m_commandProcessor && m_commandProcessor->GetCommands().GetCount() > 0 && i < m_commandProcessor->GetCommands().GetCount())
    {
        wxCommand* cmd = (wxCommand*) m_commandProcessor->GetCommands().Item(i)->GetData();
        wxString name = DataUtilities::TextToHTML(cmd->GetName());
        if (name.Find(wxT("\t")) != wxNOT_FOUND)
            name = name.BeforeFirst(wxT('\t'));
        html << name;
    }
    return html;
}

/*
 * Get bitmap resources
 */

wxBitmap wxCommandHistoryDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxCommandHistoryDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxCommandHistoryDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxCommandHistoryDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxCommandHistoryDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxCommandHistoryDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxCommandHistoryDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
    {
        GetCustomization()->ShowHelp(GetHelpId(), this);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxCommandHistoryDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMMANDHISTORYDIALOG_UNDO
 */

void wxCommandHistoryDialog::OnCommandhistorydialogUndoClick( wxCommandEvent& event )
{
    if (GetCommandProcessor() && GetCommandProcessor()->CanUndo())
    {
        GetCommandProcessor()->Undo();
        m_commandsCtrl->RefreshAll();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_COMMANDHISTORYDIALOG_UNDO
 */

void wxCommandHistoryDialog::OnCommandhistorydialogUndoUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCommandProcessor() && GetCommandProcessor()->CanUndo());
    if (GetCommandProcessor() && GetCommandProcessor()->CanUndo())
    {
        wxString str(GetCommandProcessor()->GetUndoMenuLabel());
        if (str.Find(wxT("\t")) != wxNOT_FOUND)
            str = str.BeforeFirst(wxT('\t'));
        str.Replace(wxT("&"), wxEmptyString);
        event.SetText(str);
    }
    else
        event.SetText(_("Undo"));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMMANDHISTORYDIALOG_REDO
 */

void wxCommandHistoryDialog::OnCommandhistorydialogRedoClick( wxCommandEvent& event )
{
    if (GetCommandProcessor() && GetCommandProcessor()->CanRedo())
    {
        GetCommandProcessor()->Redo();
        m_commandsCtrl->RefreshAll();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_COMMANDHISTORYDIALOG_REDO
 */

void wxCommandHistoryDialog::OnCommandhistorydialogRedoUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCommandProcessor() && GetCommandProcessor()->CanRedo());
    if (GetCommandProcessor() && GetCommandProcessor()->CanRedo())
    {
        wxString str(GetCommandProcessor()->GetRedoMenuLabel());
        if (str.Find(wxT("\t")) != wxNOT_FOUND)
            str = str.BeforeFirst(wxT('\t'));
        str.Replace(wxT("&"), wxEmptyString);
        event.SetText(str);
    }
    else
        event.SetText(_("Redo"));
}

/*!
 * wxRichTextSymbolHighlightListBox class
 */

IMPLEMENT_CLASS(wxCommandHistoryListBox, wxHtmlListBox)

BEGIN_EVENT_TABLE(wxCommandHistoryListBox, wxHtmlListBox)
    EVT_LEFT_DOWN(wxCommandHistoryListBox::OnLeftDown)
END_EVENT_TABLE()

// #define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)

wxCommandHistoryListBox::wxCommandHistoryListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBox(parent, id, pos, size, style)
{
    m_dialog = NULL;
    SetSelectionBackground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
}

wxCommandHistoryListBox::~wxCommandHistoryListBox()
{
}

/// Returns the HTML for this item
wxString wxCommandHistoryListBox::OnGetItem(size_t n) const
{
    wxString str;
    if (m_dialog)
    {
        str = m_dialog->GetCommandHTML(n);
    }
    return str;
}

void wxCommandHistoryListBox::OnLeftDown(wxMouseEvent& event)
{
#if wxCHECK_VERSION(3,0,0)
    int item = VirtualHitTest(event.GetPosition().y);
#else
    int item = HitTest(event.GetPosition());
#endif
    if ( item != wxNOT_FOUND)
    {
    }
    event.Skip();
}

