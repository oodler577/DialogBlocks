/////////////////////////////////////////////////////////////////////////////
// Name:        wbimportconfigdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     05/29/06 14:58:27
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "dialogblocks.h"
#include "wbimportconfigdlg.h"
#include "wbconfig.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbImportConfigurationsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbImportConfigurationsDialog, wxDialog )

/*!
 * wbImportConfigurationsDialog event table definition
 */

BEGIN_EVENT_TABLE( wbImportConfigurationsDialog, wxDialog )

////@begin wbImportConfigurationsDialog event table entries
    EVT_BUTTON( ID_IMPORT_CONFIGURATIONS_CHECK_ALL, wbImportConfigurationsDialog::OnImportConfigurationsCheckAllClick )

    EVT_BUTTON( ID_IMPORT_CONFIGURATIONS_CLEAR_ALL, wbImportConfigurationsDialog::OnImportConfigurationsClearAllClick )

    EVT_BUTTON( wxID_OK, wbImportConfigurationsDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbImportConfigurationsDialog::OnHelpClick )

////@end wbImportConfigurationsDialog event table entries

END_EVENT_TABLE()

/*!
 * wbImportConfigurationsDialog constructors
 */

wbImportConfigurationsDialog::wbImportConfigurationsDialog( )
{
}

wbImportConfigurationsDialog::wbImportConfigurationsDialog( wxList* configs, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(configs, parent, id, caption, pos, size, style);
}

/*!
 * wbImportConfigurationsDialog creator
 */

bool wbImportConfigurationsDialog::Create( wxList* configs, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_configs = configs;
    
////@begin wbImportConfigurationsDialog member initialisation
    m_configurationsCtrl = NULL;
    m_replaceExistingCtrl = NULL;
////@end wbImportConfigurationsDialog member initialisation

////@begin wbImportConfigurationsDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbImportConfigurationsDialog creation

    FillConfigs();

    return true;
}

/// Should we silently replace any existing configuration?
bool wbImportConfigurationsDialog::ReplaceExisting()
{
    return m_replaceExistingCtrl->GetValue();
}

/*!
 * Control creation for wbImportConfigurationsDialog
 */

void wbImportConfigurationsDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbImportConfigurationsDialog content construction
    wbImportConfigurationsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please check the configurations you would like to import."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(0, 0, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("Configurations:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 1, wxGROW, 5);

    wxArrayString m_configurationsCtrlStrings;
    m_configurationsCtrl = new wxCheckListBox( itemDialog1, ID_IMPORT_CONFIGURATIONS_LISTBOX, wxDefaultPosition, wxSize(240, 180), m_configurationsCtrlStrings, wxLB_SINGLE );
    m_configurationsCtrl->SetHelpText(_("The available configurations."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        m_configurationsCtrl->SetToolTip(_("The available configurations."));
    itemBoxSizer7->Add(m_configurationsCtrl, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer9, 0, wxGROW, 5);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_IMPORT_CONFIGURATIONS_CHECK_ALL, _("Check &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to choose all configurations."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Click to choose all configurations."));
    itemBoxSizer9->Add(itemButton10, 0, wxALIGN_LEFT|wxALL, 5);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_IMPORT_CONFIGURATIONS_CLEAR_ALL, _("C&lear All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Click to clear all configurations."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Click to clear all configurations."));
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    itemBoxSizer9->Add(5, 5, 1, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_replaceExistingCtrl = new wxCheckBox( itemDialog1, ID_IMPORT_CONFIGURATIONS_REPLACE_EXISTING, _("Replace existing"), wxDefaultPosition, wxDefaultSize, 0 );
    m_replaceExistingCtrl->SetValue(false);
    m_replaceExistingCtrl->SetHelpText(_("Check to replace existing configurations automatically."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        m_replaceExistingCtrl->SetToolTip(_("Check to replace existing configurations automatically."));
    itemBoxSizer9->Add(m_replaceExistingCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticLine* itemStaticLine14 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine14, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer15 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer15, 0, wxGROW|wxALL, 5);
    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetDefault();
    itemButton16->SetHelpText(_("Click to import the chosen configurations."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to import the chosen configurations."));
    itemStdDialogButtonSizer15->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Click to cancel the import."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Click to cancel the import."));
    itemStdDialogButtonSizer15->AddButton(itemButton17);

    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Click for more help on importing configurations."));
    if (wbImportConfigurationsDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Click for more help on importing configurations."));
    itemStdDialogButtonSizer15->AddButton(itemButton18);

    itemStdDialogButtonSizer15->Realize();

////@end wbImportConfigurationsDialog content construction
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbImportConfigurationsDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Import configurations dialog"), this);
}

/// Fills the list of configurations
void wbImportConfigurationsDialog::FillConfigs()
{
    m_configurationsCtrl->Clear();
    
    wxObjectList::compatibility_iterator node = m_configs->GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
        m_configurationsCtrl->Append(doc->GetName());
        m_configurationsCtrl->Check((m_configurationsCtrl->GetCount()-1), true);
        
        node = node->GetNext();
    }
}

/*!
 * Should we show tooltips?
 */

bool wbImportConfigurationsDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbImportConfigurationsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbImportConfigurationsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbImportConfigurationsDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbImportConfigurationsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbImportConfigurationsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbImportConfigurationsDialog icon retrieval
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_IMPORT_CONFIGURATIONS_CHECK_ALL
 */

void wbImportConfigurationsDialog::OnImportConfigurationsCheckAllClick( wxCommandEvent& event )
{
    int i;
    for (i = 0; i < (int) m_configurationsCtrl->GetCount(); i++)
        m_configurationsCtrl->Check(i, true);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_IMPORT_CONFIGURATIONS_CLEAR_ALL
 */

void wbImportConfigurationsDialog::OnImportConfigurationsClearAllClick( wxCommandEvent& event )
{
    int i;
    for (i = 0; i < (int) m_configurationsCtrl->GetCount(); i++)
        m_configurationsCtrl->Check(i, false);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbImportConfigurationsDialog::OnOkClick( wxCommandEvent& event )
{
    wxList toRemove;
    int i;
    for (i = 0; i < (int) m_configurationsCtrl->GetCount(); i++)
    {
        if (!m_configurationsCtrl->IsChecked(i))
        {
            toRemove.Append(m_configs->Item(i)->GetData());
        }
    }
    wxObjectList::compatibility_iterator node = toRemove.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
        m_configs->DeleteObject(doc);
        node = node->GetNext();
    }

    EndModal(wxID_OK);
}
