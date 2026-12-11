/////////////////////////////////////////////////////////////////////////////
// Name:        wbaddconfigdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/18/04 13:39:51
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"

#include "symbols.h"

#if wbUSE_CONFIGURATION

#include "wbmodule.h"
#include "wbutils.h"
#include "dialogblocks.h"
#include "wbconfig.h"
#include "wbaddconfigdlg.h"

////@begin XPM images
////@end XPM images

/*!
 * wbAddConfigurationDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbAddConfigurationDialog, wxDialog )

/*!
 * wbAddConfigurationDialog event table definition
 */

BEGIN_EVENT_TABLE( wbAddConfigurationDialog, wxDialog )

////@begin wbAddConfigurationDialog event table entries
    EVT_CHOICE( ID_ADD_CONFIGURATION_COMPILERS, wbAddConfigurationDialog::OnAddConfigurationCompilersSelected )
    EVT_UPDATE_UI( ID_ADD_CONFIGURATION_COMPILERS, wbAddConfigurationDialog::OnAddConfigurationCompilersUpdate )

    EVT_CHECKBOX( ID_ADD_CONFIGURATION_DEBUG, wbAddConfigurationDialog::OnAddConfigurationDebugClick )
    EVT_UPDATE_UI( ID_ADD_CONFIGURATION_DEBUG, wbAddConfigurationDialog::OnAddConfigurationDebugUpdate )

    EVT_BUTTON( ID_ADD_CONFIGURATION_ABOUT_COMPILER, wbAddConfigurationDialog::OnAddConfigurationAboutCompilerClick )
    EVT_UPDATE_UI( ID_ADD_CONFIGURATION_ABOUT_COMPILER, wbAddConfigurationDialog::OnAddConfigurationAboutCompilerUpdate )

    EVT_CHOICE( ID_ADD_CONFIGURATION_CONFIGS, wbAddConfigurationDialog::OnAddConfigurationConfigsSelected )
    EVT_UPDATE_UI( ID_ADD_CONFIGURATION_CONFIGS, wbAddConfigurationDialog::OnAddConfigurationConfigsUpdate )

    EVT_BUTTON( wxID_OK, wbAddConfigurationDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbAddConfigurationDialog::OnHelpClick )

////@end wbAddConfigurationDialog event table entries

END_EVENT_TABLE()

/*!
 * wbAddConfigurationDialog constructors
 */

wbAddConfigurationDialog::wbAddConfigurationDialog( )
{
    m_project = NULL;
    m_config = NULL;
}

wbAddConfigurationDialog::wbAddConfigurationDialog( pmProject* project, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(project, parent, id, caption, pos, size, style);
}

/*!
 * wbAddConfigurationDialog creator
 */

bool wbAddConfigurationDialog::Create( pmProject* project, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_project = project;
    m_config = NULL;

////@begin wbAddConfigurationDialog member initialisation
////@end wbAddConfigurationDialog member initialisation

////@begin wbAddConfigurationDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbAddConfigurationDialog creation
    return TRUE;
}

/*!
 * Control creation for wbAddConfigurationDialog
 */

void wbAddConfigurationDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbAddConfigurationDialog content construction
    wbAddConfigurationDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Add a compiler configuration. You can either create a new one\nfrom the list of supported compilers, or create one based on an\nexisting configuration."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("Configuration &name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl7 = new wxTextCtrl( itemDialog1, ID_ADD_CONFIGURATION_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemTextCtrl7, 0, wxGROW|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer9 = new wxFlexGridSizer(4, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer9, 1, wxGROW, 5);

    wxRadioButton* itemRadioButton10 = new wxRadioButton( itemDialog1, ID_ADD_CONFIGURATION_BY_COMPILER, _("By &compiler:"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    itemRadioButton10->SetValue(false);
    itemFlexGridSizer9->Add(itemRadioButton10, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString itemChoice11Strings;
    wxChoice* itemChoice11 = new wxChoice( itemDialog1, ID_ADD_CONFIGURATION_COMPILERS, wxDefaultPosition, wxDefaultSize, itemChoice11Strings, 0 );
    itemFlexGridSizer9->Add(itemChoice11, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer9->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer9->Add(itemBoxSizer13, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox14 = new wxCheckBox( itemDialog1, ID_ADD_CONFIGURATION_DEBUG, _("Debug version"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox14->SetValue(false);
    itemBoxSizer13->Add(itemCheckBox14, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton15 = new wxButton( itemDialog1, ID_ADD_CONFIGURATION_ABOUT_COMPILER, _("&About..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Shows information about the selected compiler."));
    if (wbAddConfigurationDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Shows information about the selected compiler."));
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    itemFlexGridSizer9->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer9->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxRadioButton* itemRadioButton18 = new wxRadioButton( itemDialog1, ID_ADD_CONFIGURATION_BASED_ON, _("&Based on:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton18->SetValue(false);
    itemFlexGridSizer9->Add(itemRadioButton18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString itemChoice19Strings;
    wxChoice* itemChoice19 = new wxChoice( itemDialog1, ID_ADD_CONFIGURATION_CONFIGS, wxDefaultPosition, wxDefaultSize, itemChoice19Strings, 0 );
    itemFlexGridSizer9->Add(itemChoice19, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer9->AddGrowableCol(1);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer21 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer21, 0, wxGROW|wxALL, 5);
    wxButton* itemButton22 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetDefault();
    itemStdDialogButtonSizer21->AddButton(itemButton22);

    wxButton* itemButton23 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer21->AddButton(itemButton23);

    wxButton* itemButton24 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer21->AddButton(itemButton24);

    itemStdDialogButtonSizer21->Realize();

////@end wbAddConfigurationDialog content construction

    wxRadioButton* byCompiler = (wxRadioButton*) FindWindow( ID_ADD_CONFIGURATION_BY_COMPILER );
    byCompiler->SetValue(true);

    FillControls();
    SuggestName();
}

/// Fill choice controls
void wbAddConfigurationDialog::FillControls()
{
#if wbUSE_CONFIGURATION
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_project && dialogModule)
    {
        wxChoice* configChoice = (wxChoice*) FindWindow( ID_ADD_CONFIGURATION_CONFIGS );

        wxList configs;
        dialogModule->GetConfigurations(m_project, configs);
        wxObjectList::compatibility_iterator node = configs.GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc)
                configChoice->Append(doc->GetName());
            node = node->GetNext();
        }
        if (configChoice->GetCount() > 0)
            configChoice->SetSelection(0);

        wxChoice* compilerChoice = (wxChoice*) FindWindow( ID_ADD_CONFIGURATION_COMPILERS );

        wxArrayString compilers;
        dialogModule->GetCompilers(compilers);
        size_t i;
        for (i = 0; i < compilers.GetCount(); i++)
        {
            compilerChoice->Append(compilers[i]);
        }
        if (compilerChoice->GetCount() > 0)
            compilerChoice->SetSelection(0);
    }
#endif
}

/// Set the name according to the current state of
/// the controls (i.e. something changed)
void wbAddConfigurationDialog::SuggestName()
{
#if wbUSE_CONFIGURATION
    wxString name;

    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);
    if (compilersRadio->GetValue())
    {
        // By compiler
        wxCheckBox* checkBox = (wxCheckBox*) FindWindow(ID_ADD_CONFIGURATION_DEBUG);
        wxChoice* compilers = (wxChoice*) FindWindow(ID_ADD_CONFIGURATION_COMPILERS);
        bool useDebug = checkBox->GetValue();

        int sel = compilers->GetSelection();
        if (sel > -1)
        {
            wxString compilerName = compilers->GetStringSelection();
            name = compilerName;
            name += wxT(" ");
            if (useDebug)
                name += wxT("Debug");
            else
                name += wxT("Release");
        }
    }
    else
    {
        wxChoice* configs = (wxChoice*) FindWindow(ID_ADD_CONFIGURATION_CONFIGS);
        int sel = configs->GetSelection();
        if (sel > -1)
        {
            wxString configName = configs->GetStringSelection();
            name = configName;
        }
    }

    if (!name.IsEmpty())
    {
        wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_ADD_CONFIGURATION_NAME);
        textCtrl->SetValue(name);
        textCtrl->SetInsertionPointEnd();
    }
#endif
}


/*!
 * Should we show tooltips?
 */

bool wbAddConfigurationDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbAddConfigurationDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbAddConfigurationDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbAddConfigurationDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbAddConfigurationDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbAddConfigurationDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbAddConfigurationDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbAddConfigurationDialog::OnOkClick( wxCommandEvent& event )
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_ADD_CONFIGURATION_NAME);
    wxString name = textCtrl->GetValue();
    if (name.IsEmpty())
    {
        wxMessageBox(_("Please enter a configuration name"), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }

    pmDocument* existingDoc = dialogModule->FindConfiguration(m_project, name);
    if (existingDoc)
    {
        wxMessageBox(_("Sorry, this name is already taken. Please choose another."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }

    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);
    if (compilersRadio->GetValue())
    {
        // By compiler
        wxCheckBox* checkBox = (wxCheckBox*) FindWindow(ID_ADD_CONFIGURATION_DEBUG);
        wxChoice* compilers = (wxChoice*) FindWindow(ID_ADD_CONFIGURATION_COMPILERS);
        bool useDebug = checkBox->GetValue();
        int configFlags = useDebug ? wbCONFIG_PROPERTIES_DEBUG : wbCONFIG_PROPERTIES_RELEASE;

        int sel = compilers->GetSelection();
        if (sel > -1)
        {
            wxString compilerName = compilers->GetStringSelection();
            wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(compilerName);
            if (templ)
            {
                pmDocument* doc = templ->CreateDocument();

                wxASSERT( doc->IsKindOf(CLASSINFO(wbConfigDataDocument)) );

                wbConfigDataDocument* configDoc = wxDynamicCast(doc, wbConfigDataDocument);
                if (configDoc)
                {
                    // Success!
                    doc->SetName(name);
                    templ->PopulateProperties(configDoc, configFlags);
                    templ->ApplyDefaultProperties(configDoc, configFlags);

                    m_config = configDoc;
                    EndModal(wxID_OK);
                    return;
                }
                else
                {
                    delete doc;
                    wxMessageBox(_("Sorry, there was a problem creating a configuration for this compiler."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
                    return;
                }
            }
            else
            {
                wxMessageBox(_("Sorry, could not find the template for this compiler."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
                return;
            }
        }
        else
        {
            wxMessageBox(_("Please choose a compiler."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
            return;
        }
    }
    else
    {
        wxChoice* configs = (wxChoice*) FindWindow(ID_ADD_CONFIGURATION_CONFIGS);
        int sel = configs->GetSelection();
        if (sel > -1)
        {
            wxString configName = configs->GetStringSelection();
            wbConfigDataDocument* baseConfigDoc = wxDynamicCast(dialogModule->FindConfiguration(m_project, configName), wbConfigDataDocument);
            if (baseConfigDoc)
            {
                wbConfigDataDocument* newDoc = (wbConfigDataDocument*) baseConfigDoc->Clone();
                if (newDoc)
                {
                    newDoc->CopyObject(*baseConfigDoc);
                    newDoc->SetName(name);
                    m_config = newDoc;
                    EndModal(wxID_OK);
                    return;
                }
                else
                {
                    wxMessageBox(_("Sorry, there was a problem creating the configuration."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
                    return;
                }
            }
            else
            {
                wxMessageBox(_("Sorry, there was a problem finding the base configuration."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
                return;
            }

        }
        else
        {
            wxMessageBox(_("Please choose a base configuration."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, this);
            return;
        }
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_DEBUG
 */

void wbAddConfigurationDialog::OnAddConfigurationDebugUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);

    event.Enable(compilersRadio->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_COMPILERS
 */

void wbAddConfigurationDialog::OnAddConfigurationCompilersUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);

    event.Enable(compilersRadio->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_CONFIGS
 */

void wbAddConfigurationDialog::OnAddConfigurationConfigsUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);

    event.Enable(!compilersRadio->GetValue());
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_ADD_CONFIGURATION_DEBUG
 */

void wbAddConfigurationDialog::OnAddConfigurationDebugClick( wxCommandEvent& event )
{
    SuggestName();
}


/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_ADD_CONFIGURATION_CONFIGS
 */

void wbAddConfigurationDialog::OnAddConfigurationConfigsSelected( wxCommandEvent& event )
{
    SuggestName();
}


/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_ADD_CONFIGURATION_COMPILERS
 */

void wbAddConfigurationDialog::OnAddConfigurationCompilersSelected( wxCommandEvent& event )
{
    SuggestName();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ADD_CONFIGURATION_ABOUT_COMPILER
 */

void wbAddConfigurationDialog::OnAddConfigurationAboutCompilerClick( wxCommandEvent& event )
{
    wxChoice* compilers = (wxChoice*) FindWindow(ID_ADD_CONFIGURATION_COMPILERS);
    wxString compilerName = compilers->GetStringSelection();
    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(compilerName);
    if (templ)
    {
        wbConfigInfoDialog dlg(templ, NULL, this);
        dlg.ShowModal();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ADD_CONFIGURATION_ABOUT_COMPILER
 */

void wbAddConfigurationDialog::OnAddConfigurationAboutCompilerUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* compilersRadio = (wxRadioButton*) FindWindow(ID_ADD_CONFIGURATION_BY_COMPILER);
    event.Enable(compilersRadio->GetValue());
}

#endif
    // wbUSE_CONFIGURATION

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbAddConfigurationDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Add configuration dialog"), this);
}


