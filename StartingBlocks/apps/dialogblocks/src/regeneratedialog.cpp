/////////////////////////////////////////////////////////////////////////////
// Name:        regeneratedialog.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/statline.h>
#include <wx/valgen.h>
#include <wx/file.h>
#include <wx/cshelp.h>

////@begin includes
////@end includes

#include "regeneratedialog.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbRegenerateDialog type definition
 */

IMPLEMENT_CLASS( wbRegenerateDialog, wxDialog )

/*!
 * wbRegenerateDialog event table definition
 */

BEGIN_EVENT_TABLE( wbRegenerateDialog, wxDialog )

////@begin wbRegenerateDialog event table entries
    EVT_BUTTON( wxID_HELP, wbRegenerateDialog::OnHelp )

////@end wbRegenerateDialog event table entries

END_EVENT_TABLE()

/*!
 * wbRegenerateDialog constructor
 */

wbRegenerateDialog::wbRegenerateDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbRegenerateDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbRegenerateDialog creation
}

/*!
 * Control creation for wbRegenerateDialog
 */

void wbRegenerateDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbRegenerateDialog content construction
    wbRegenerateDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxStaticBox* itemStaticBoxSizer3Static = new wxStaticBox(itemDialog1, wxID_ANY, _("Select a regeneration mode"));
    wxStaticBoxSizer* itemStaticBoxSizer3 = new wxStaticBoxSizer(itemStaticBoxSizer3Static, wxVERTICAL);
    itemBoxSizer2->Add(itemStaticBoxSizer3, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("DialogBlocks can either merge its code with edits you have made,\nor regenerate the files completely (overwriting any edits you have made)."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(2, 2, 0, 0);
    itemStaticBoxSizer3->Add(itemFlexGridSizer6, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxRadioButton* itemRadioButton7 = new wxRadioButton( itemDialog1, ID_REGENERATE_MERGE, _("&Merge"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    itemRadioButton7->SetValue(true);
    itemRadioButton7->SetHelpText(_("Choose this to merge code blocks into source"));
    if (wbRegenerateDialog::ShowToolTips())
        itemRadioButton7->SetToolTip(_("Choose this to merge code blocks into source"));
    itemFlexGridSizer6->Add(itemRadioButton7, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Regenerates only specially-commented code blocks,\nleaving your manual changes outside these blocks intact.\n"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText8, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxRadioButton* itemRadioButton9 = new wxRadioButton( itemDialog1, ID_REGENERATE_OVERWRITE, _("&Overwrite"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton9->SetValue(false);
    itemRadioButton9->SetHelpText(_("Choose this option to completely regenerate the code"));
    if (wbRegenerateDialog::ShowToolTips())
        itemRadioButton9->SetToolTip(_("Choose this option to completely regenerate the code"));
    itemFlexGridSizer6->Add(itemRadioButton9, 0, wxALIGN_LEFT|wxALIGN_TOP|wxALL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("Completely regenerates implementation and header\nfiles, overwriting any changes you made to the files.\nUse this option with caution."), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText10, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer11 = new wxStdDialogButtonSizer;

    itemBoxSizer2->Add(itemStdDialogButtonSizer11, 0, wxGROW|wxALL, 5);
    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetDefault();
    itemButton12->SetHelpText(_("Click to confirm your selection."));
    if (wbRegenerateDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Click to confirm your selection."));
    itemStdDialogButtonSizer11->AddButton(itemButton12);

    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Click to cancel your selection."));
    if (wbRegenerateDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Click to cancel your selection."));
    itemStdDialogButtonSizer11->AddButton(itemButton13);

    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Click to get further help."));
    if (wbRegenerateDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Click to get further help."));
    itemStdDialogButtonSizer11->AddButton(itemButton14);

    itemStdDialogButtonSizer11->Realize();

////@end wbRegenerateDialog content construction
}

/*!
 * Event handler for wxID_HELP
 */

void wbRegenerateDialog::OnHelp( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Regenerate source dialog"));

    wxGetApp().ShowHelp(topic, this);
}

/*!
 * Should we show tooltips?
 */

bool wbRegenerateDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/// Return true if we should merge rather than completely regenerate. 
bool wbRegenerateDialog::Merge()
{
    wxRadioButton* radioButton = (wxRadioButton*) FindWindow(ID_REGENERATE_MERGE);
    return radioButton->GetValue();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbRegenerateDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbRegenerateDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbRegenerateDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbRegenerateDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbRegenerateDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbRegenerateDialog icon retrieval
}
