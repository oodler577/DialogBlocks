/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetmanagerdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/18/17 16:22:10
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if wxHAVE_RICHTEXT2

////@begin includes
////@end includes

#include "richtextutils/richtextadvancedfindpresetmanagerdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextAdvancedFindPresetManagerDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetManagerDialog, wxDialog )

/*
 * wxRichTextAdvancedFindPresetManagerDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindPresetManagerDialog, wxDialog )

////@begin wxRichTextAdvancedFindPresetManagerDialog event table entries
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindPresetManagerDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAdvancedFindPresetManagerDialog::OnHelpUpdate )
////@end wxRichTextAdvancedFindPresetManagerDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAdvancedFindPresetManagerDialog::sm_uiCustomization = NULL;
long wxRichTextAdvancedFindPresetManagerDialog::sm_helpId = -1;

/*
 * wxRichTextAdvancedFindPresetManagerDialog constructors
 */

wxRichTextAdvancedFindPresetManagerDialog::wxRichTextAdvancedFindPresetManagerDialog()
{
    Init();
}

wxRichTextAdvancedFindPresetManagerDialog::wxRichTextAdvancedFindPresetManagerDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAdvancedFindPresetManagerDialog creator
 */

bool wxRichTextAdvancedFindPresetManagerDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedFindPresetManagerDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindPresetManagerDialog creation
    return true;
}

/*
 * wxRichTextAdvancedFindPresetManagerDialog destructor
 */

wxRichTextAdvancedFindPresetManagerDialog::~wxRichTextAdvancedFindPresetManagerDialog()
{
////@begin wxRichTextAdvancedFindPresetManagerDialog destruction
////@end wxRichTextAdvancedFindPresetManagerDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindPresetManagerDialog::Init()
{
    m_readOnly = false;
    m_source = NULL;
    m_selectionMode = false;
    
////@begin wxRichTextAdvancedFindPresetManagerDialog member initialisation
    m_panel = NULL;
////@end wxRichTextAdvancedFindPresetManagerDialog member initialisation
}

/*
 * Control creation for wxRichTextAdvancedFindPresetManagerDialog
 */

void wxRichTextAdvancedFindPresetManagerDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

    // NB this is now manually edited below.

#if 0
////@begin wxRichTextAdvancedFindPresetManagerDialog content construction
    wxRichTextAdvancedFindPresetManagerDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_panel = new wxRichTextAdvancedFindPresetManagerPanel( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_PANEL, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(66, 61)), wxNO_BORDER );
    itemBoxSizer3->Add(m_panel, 1, wxGROW|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine5 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine5, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer6 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton7 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetDefault();
    itemButton7->SetHelpText(_("Closes the dialog."));
    if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
        itemButton7->SetToolTip(_("Closes the dialog."));
    itemStdDialogButtonSizer6->AddButton(itemButton7);

    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer6->AddButton(itemButton8);

    itemStdDialogButtonSizer6->Realize();

////@end wxRichTextAdvancedFindPresetManagerDialog content construction
#endif

    wxRichTextAdvancedFindPresetManagerDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_panel = new wxRichTextAdvancedFindPresetManagerPanel( itemDialog1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_PANEL, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(66, 61)), wxNO_BORDER );
    itemBoxSizer3->Add(m_panel, 1, wxGROW|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine5 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine5, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer6 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    
    if (GetSelectionMode())
    {
        wxButton* okButton = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
        okButton->SetHelpText(_("Confirms your choices."));
        if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
            okButton->SetToolTip(_("Confirms your choices."));
        itemStdDialogButtonSizer6->AddButton(okButton);

        wxButton* cancelButton = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
        cancelButton->SetHelpText(_("Cancels this operation."));
        if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
            cancelButton->SetToolTip(_("Cancels this operation."));
        itemStdDialogButtonSizer6->AddButton(cancelButton);
    }
    else
    {
        wxButton* itemButton7 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
        itemButton7->SetHelpText(_("Closes the dialog."));
        if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
            itemButton7->SetToolTip(_("Closes the dialog."));
        itemStdDialogButtonSizer6->AddButton(itemButton7);
    }
    
    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer6->AddButton(itemButton8);

    itemStdDialogButtonSizer6->Realize();


    m_panel->SetReadOnly(IsReadOnly());
    //m_panel->SetPresets(GetPresets());
    m_panel->SetSource(GetSource());
    m_panel->SetCustomization(GetCustomization());
    m_panel->SetSelectionMode(m_selectionMode);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindPresetManagerDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Change UI to selection of preset rather than just editing
void wxRichTextAdvancedFindPresetManagerDialog::SetSelectionMode(bool b)
{
    m_selectionMode = b;
    if (m_panel)
        m_panel->SetSelectionMode(b);
}

// Get the selected preset, if any
wxRichTextAdvancedFindPreset* wxRichTextAdvancedFindPresetManagerDialog::GetSelectedPreset() const
{
    if (m_panel)
        return m_panel->GetSelectedPreset();
    else
        return NULL;
}    

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedFindPresetManagerDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedFindPresetManagerDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedFindPresetManagerDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindPresetManagerDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindPresetManagerDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindPresetManagerDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindPresetManagerDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAdvancedFindPresetManagerDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && GetHelpId() != -1);
}

#endif
    // wxHAVE_RICHTEXT2
