/////////////////////////////////////////////////////////////////////////////
// Name:        indexentrydialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     23/08/2010 10:58:17
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "richtextutils/indexentrydialog.h"
#include "datautils/datautils.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxIndexEntryDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxIndexEntryDialog, wxScrollingDialog )

wxUICustomization* wxIndexEntryDialog::sm_uiCustomization = NULL;
long               wxIndexEntryDialog::sm_helpId = -1;

/*
 * wxIndexEntryDialog event table definition
 */

BEGIN_EVENT_TABLE( wxIndexEntryDialog, wxScrollingDialog )

////@begin wxIndexEntryDialog event table entries
    EVT_UPDATE_UI( ID_INDEXENTRYDIALOG_SEE, wxIndexEntryDialog::OnIndexentrydialogSeeUpdate )
    EVT_BUTTON( wxID_OK, wxIndexEntryDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxIndexEntryDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxIndexEntryDialog::OnHelpUpdate )
////@end wxIndexEntryDialog event table entries

END_EVENT_TABLE()


/*
 * wxIndexEntryDialog constructors
 */

wxIndexEntryDialog::wxIndexEntryDialog()
{
    Init();
}

wxIndexEntryDialog::wxIndexEntryDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxIndexEntryDialog creator
 */

bool wxIndexEntryDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxIndexEntryDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxIndexEntryDialog creation
    return true;
}


/*
 * wxIndexEntryDialog destructor
 */

wxIndexEntryDialog::~wxIndexEntryDialog()
{
////@begin wxIndexEntryDialog destruction
////@end wxIndexEntryDialog destruction
}

/*
 * Member initialisation
 */

void wxIndexEntryDialog::Init()
{
////@begin wxIndexEntryDialog member initialisation
    m_typeCtrl = NULL;
    m_entryCtrl = NULL;
    m_key1Ctrl = NULL;
    m_key2Ctrl = NULL;
#if defined(INDEX_USE_FOUR_LEVELS)
    m_key3Ctrl = NULL;
#endif
    m_seeCtrl = NULL;
////@end wxIndexEntryDialog member initialisation
}


/*
 * Control creation for wxIndexEntryDialog
 */

void wxIndexEntryDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxIndexEntryDialog content construction
    wxIndexEntryDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_typeCtrlStrings;
    m_typeCtrlStrings.Add(_("Normal"));
    m_typeCtrlStrings.Add(_("See"));
    m_typeCtrlStrings.Add(_("See also"));
    m_typeCtrl = new wxChoice( itemDialog1, ID_INDEXENTRYDIALOG_TYPE, wxDefaultPosition, wxDefaultSize, m_typeCtrlStrings, 0 );
    m_typeCtrl->SetStringSelection(_("Normal"));
    m_typeCtrl->SetHelpText(_("The type of index entry."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_typeCtrl->SetToolTip(_("The type of index entry."));
    itemFlexGridSizer4->Add(m_typeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Entry:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_entryCtrl = new wxTextCtrl( itemDialog1, ID_INDEXENTRYDIALOG_ENTRY, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(253, -1)), 0 );
    m_entryCtrl->SetHelpText(_("The entry that will appear in the index."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_entryCtrl->SetToolTip(_("The entry that will appear in the index."));
    itemFlexGridSizer4->Add(m_entryCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&1st Key:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_key1Ctrl = new wxTextCtrl( itemDialog1, ID_INDEXENTRYDIALOG_KEY1, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_key1Ctrl->SetHelpText(_("The optional first-level key under which the entry will appear."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_key1Ctrl->SetToolTip(_("The optional first-level key under which the entry will appear."));
    itemFlexGridSizer4->Add(m_key1Ctrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&2nd Key:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_key2Ctrl = new wxTextCtrl( itemDialog1, ID_INDEXENTRYDIALOG_KEY2, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_key2Ctrl->SetHelpText(_("The optional second-level key under which the entry will appear."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_key2Ctrl->SetToolTip(_("The optional second-level key under which the entry will appear."));
    itemFlexGridSizer4->Add(m_key2Ctrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(INDEX_USE_FOUR_LEVELS)
    wxStaticText* itemStaticText1 = new wxStaticText( itemDialog1, wxID_STATIC, _("&3rd Key:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText1, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

#if defined(INDEX_USE_FOUR_LEVELS)
    m_key3Ctrl = new wxTextCtrl( itemDialog1, ID_INDEXENTRYDIALOG_KEY3, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_key3Ctrl->SetHelpText(_("The optional third-level key under which the entry will appear."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_key3Ctrl->SetToolTip(_("The optional third-level key under which the entry will appear."));
    itemFlexGridSizer4->Add(m_key3Ctrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&See:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_seeCtrl = new wxTextCtrl( itemDialog1, ID_INDEXENTRYDIALOG_SEE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_seeCtrl->SetHelpText(_("The see or see also text, if any."));
    if (wxIndexEntryDialog::ShowToolTips())
        m_seeCtrl->SetToolTip(_("The see or see also text, if any."));
    itemFlexGridSizer4->Add(m_seeCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    wxStaticLine* itemStaticLine15 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine15, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer16 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetDefault();
    itemButton17->SetHelpText(_("Confirms your changes."));
    if (wxIndexEntryDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer16->AddButton(itemButton17);

    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Cancels your changes."));
    if (wxIndexEntryDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer16->AddButton(itemButton18);

    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Shows help on this dialog."));
    if (wxIndexEntryDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer16->AddButton(itemButton19);

    itemStdDialogButtonSizer16->Realize();

    // Set validators
    m_typeCtrl->SetValidator( wxGenericValidator(& m_type) );
    m_entryCtrl->SetValidator( wxGenericValidator(& m_entry) );
    m_key1Ctrl->SetValidator( wxGenericValidator(& m_key1) );
    m_key2Ctrl->SetValidator( wxGenericValidator(& m_key2) );
#if defined(INDEX_USE_FOUR_LEVELS)
    m_key3Ctrl->SetValidator( wxGenericValidator(& m_key3) );
#endif
    m_seeCtrl->SetValidator( wxGenericValidator(& m_see) );
////@end wxIndexEntryDialog content construction

    m_entryCtrl->SetFocus();
}


/*
 * Should we show tooltips?
 */

bool wxIndexEntryDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxIndexEntryDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxIndexEntryDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxIndexEntryDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxIndexEntryDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxIndexEntryDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxIndexEntryDialog icon retrieval
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxIndexEntryDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxIndexEntryDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxIndexEntryDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    DataUtilities::RemoveBadCharacters(m_entry);
    DataUtilities::RemoveBadCharacters(m_key1);
    DataUtilities::RemoveBadCharacters(m_key2);
#if defined(INDEX_USE_FOUR_LEVELS)
    DataUtilities::RemoveBadCharacters(m_key3);
#endif
    
    if (m_entry.IsEmpty())
    {
        wxMessageBox(_("Please enter text for the Entry field."), _("Index Entry"), wxICON_INFORMATION|wxOK, this);
        return;
    }
    
    if (m_key1.IsEmpty() && !m_key2.IsEmpty())
    {
        wxMessageBox(_("Please enter text for the 1st Key field, or clear the 2nd Key field."), _("Index Entry"), wxICON_INFORMATION|wxOK, this);
        return;
    }
    
    EndModal(wxID_OK);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_INDEXENTRYDIALOG_SEE
 */

void wxIndexEntryDialog::OnIndexentrydialogSeeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_typeCtrl->GetSelection() != 0);
}

