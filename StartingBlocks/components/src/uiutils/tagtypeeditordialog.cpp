/////////////////////////////////////////////////////////////////////////////
// Name:        tagtypeeditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2011 13:54:05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/tagtypeeditordialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxTagTypeEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTagTypeEditorDialog, wxDialog )


/*
 * wxTagTypeEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTagTypeEditorDialog, wxDialog )

////@begin wxTagTypeEditorDialog event table entries
////@end wxTagTypeEditorDialog event table entries

END_EVENT_TABLE()


/*
 * wxTagTypeEditorDialog constructors
 */

wxTagTypeEditorDialog::wxTagTypeEditorDialog()
{
    Init();
}

wxTagTypeEditorDialog::wxTagTypeEditorDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxTagTypeEditorDialog creator
 */

bool wxTagTypeEditorDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxTagTypeEditorDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTagTypeEditorDialog creation
    return true;
}


/*
 * wxTagTypeEditorDialog destructor
 */

wxTagTypeEditorDialog::~wxTagTypeEditorDialog()
{
////@begin wxTagTypeEditorDialog destruction
////@end wxTagTypeEditorDialog destruction
}


/*
 * Member initialisation
 */

void wxTagTypeEditorDialog::Init()
{
////@begin wxTagTypeEditorDialog member initialisation
////@end wxTagTypeEditorDialog member initialisation
}


/*
 * Control creation for wxTagTypeEditorDialog
 */

void wxTagTypeEditorDialog::CreateControls()
{    
////@begin wxTagTypeEditorDialog content construction
    wxTagTypeEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer4, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl6 = new wxTextCtrl( itemDialog1, ID_TAGTYPEEDITORDIALOG_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, -1)), 0 );
    itemTextCtrl6->SetHelpText(_("The tag name."));
    if (wxTagTypeEditorDialog::ShowToolTips())
        itemTextCtrl6->SetToolTip(_("The tag name."));
    itemFlexGridSizer4->Add(itemTextCtrl6, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&olour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxColourSwatch* itemWindow8 = new wxColourSwatch( itemDialog1, ID_TAGTYPEEDITORDIALOG_COLOUR, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, 15)), wxBORDER_THEME );
    itemWindow8->SetHelpText(_("The tag colour."));
    if (wxTagTypeEditorDialog::ShowToolTips())
        itemWindow8->SetToolTip(_("The tag colour."));
    itemFlexGridSizer4->Add(itemWindow8, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl10 = new wxTextCtrl( itemDialog1, ID_TAGTYPEEDITORDIALOG_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, 37)), wxTE_MULTILINE );
    itemTextCtrl10->SetHelpText(_("An optional description."));
    if (wxTagTypeEditorDialog::ShowToolTips())
        itemTextCtrl10->SetToolTip(_("An optional description."));
    itemFlexGridSizer4->Add(itemTextCtrl10, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine11 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine11, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer12 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer12, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetDefault();
    itemButton13->SetHelpText(_("Confirms any changes."));
    if (wxTagTypeEditorDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Confirms any changes."));
    itemStdDialogButtonSizer12->AddButton(itemButton13);

    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Cancels any changes."));
    if (wxTagTypeEditorDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Cancels any changes."));
    itemStdDialogButtonSizer12->AddButton(itemButton14);

    itemStdDialogButtonSizer12->Realize();

    // Set validators
    itemTextCtrl6->SetValidator( wxGenericValidator(& m_name) );
    itemWindow8->SetValidator( wxColourSwatchValidator(& m_colour) );
    itemTextCtrl10->SetValidator( wxGenericValidator(& m_description) );
////@end wxTagTypeEditorDialog content construction
}


/*
 * Should we show tooltips?
 */

bool wxTagTypeEditorDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxTagTypeEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTagTypeEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTagTypeEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxTagTypeEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTagTypeEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTagTypeEditorDialog icon retrieval
}
