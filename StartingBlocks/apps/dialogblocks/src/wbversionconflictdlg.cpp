/////////////////////////////////////////////////////////////////////////////
// Name:        wbversionconflictdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/03/2007 11:30:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbversionconflictdlg.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbVersionConflictDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbVersionConflictDialog, wxDialog )

/*!
 * wbVersionConflictDialog event table definition
 */

BEGIN_EVENT_TABLE( wbVersionConflictDialog, wxDialog )

////@begin wbVersionConflictDialog event table entries
    EVT_BUTTON( wxID_OK, wbVersionConflictDialog::OnOkClick )

////@end wbVersionConflictDialog event table entries

END_EVENT_TABLE()

/*!
 * wbVersionConflictDialog constructors
 */

wbVersionConflictDialog::wbVersionConflictDialog()
{
    Init();
}

wbVersionConflictDialog::wbVersionConflictDialog( const wxString& msg, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(msg, parent, id, caption, pos, size, style);
}

/*!
 * wbVersionConflictDialog creator
 */

bool wbVersionConflictDialog::Create( const wxString& msg, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_msg = msg;
    
////@begin wbVersionConflictDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbVersionConflictDialog creation
    return true;
}

/*!
 * wbVersionConflictDialog destructor
 */

wbVersionConflictDialog::~wbVersionConflictDialog()
{
////@begin wbVersionConflictDialog destruction
////@end wbVersionConflictDialog destruction
}

/*!
 * Member initialisation 
 */

void wbVersionConflictDialog::Init()
{
////@begin wbVersionConflictDialog member initialisation
    m_msgCtrl = NULL;
    m_changeGlobalCtrl = NULL;
    m_changeConfigCtrl = NULL;
////@end wbVersionConflictDialog member initialisation
}

/*!
 * Control creation for wbVersionConflictDialog
 */

void wbVersionConflictDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbVersionConflictDialog content construction
    wbVersionConflictDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    m_msgCtrl = new wxStaticText( itemDialog1, ID_VERSIONCONFLICT_MESSAGE, _("Version conflict found"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_msgCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxGROW|wxALL, 5);

    itemBoxSizer5->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 1, wxGROW|wxALL, 5);

    m_changeGlobalCtrl = new wxRadioButton( itemDialog1, ID_VERSIONCONFLICT_CHANGE_GLOBAL, _("Change the global version, affecting all projects and configurations"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_changeGlobalCtrl->SetValue(true);
    itemBoxSizer7->Add(m_changeGlobalCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer7->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    m_changeConfigCtrl = new wxRadioButton( itemDialog1, ID_VERSIONCONFLICT_CHANGE_CONFIG, _("Change the version in the current configuration only"), wxDefaultPosition, wxDefaultSize, 0 );
    m_changeConfigCtrl->SetValue(false);
    itemBoxSizer7->Add(m_changeConfigCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer11 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer11, 0, wxGROW|wxALL, 5);
    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetDefault();
    itemButton12->SetHelpText(_("Click to change the version."));
    if (wbVersionConflictDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Click to change the version."));
    itemStdDialogButtonSizer11->AddButton(itemButton12);

    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Click to cancel any changes."));
    if (wbVersionConflictDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Click to cancel any changes."));
    itemStdDialogButtonSizer11->AddButton(itemButton13);

    itemStdDialogButtonSizer11->Realize();

////@end wbVersionConflictDialog content construction

    m_msgCtrl->SetLabel(m_msg);
}

/*!
 * Should we show tooltips?
 */

bool wbVersionConflictDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbVersionConflictDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbVersionConflictDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbVersionConflictDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbVersionConflictDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbVersionConflictDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbVersionConflictDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbVersionConflictDialog::OnOkClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbVersionConflictDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbVersionConflictDialog. 
}

bool wbVersionConflictDialog::ChangeGlobalVersion() const
{
    return m_changeGlobalCtrl->GetValue();
}

bool wbVersionConflictDialog::ChangeConfigVersion() const
{
    return m_changeConfigCtrl->GetValue();
}

