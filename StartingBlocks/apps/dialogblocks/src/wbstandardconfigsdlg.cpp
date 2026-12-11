/////////////////////////////////////////////////////////////////////////////
// Name:        wbstandardconfigsdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/14/04 23:38:49
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbstandardconfigsdlg.h"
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

////@begin XPM images
////@end XPM images

/*!
 * wbStandardConfigurationsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbStandardConfigurationsDialog, wxDialog )

/*!
 * wbStandardConfigurationsDialog event table definition
 */

BEGIN_EVENT_TABLE( wbStandardConfigurationsDialog, wxDialog )

////@begin wbStandardConfigurationsDialog event table entries
    EVT_BUTTON( wxID_OK, wbStandardConfigurationsDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbStandardConfigurationsDialog::OnHelpClick )

////@end wbStandardConfigurationsDialog event table entries

END_EVENT_TABLE()

/*!
 * wbStandardConfigurationsDialog constructors
 */

wbStandardConfigurationsDialog::wbStandardConfigurationsDialog( )
{
    m_project = NULL;
    m_permutations = NULL;
}

wbStandardConfigurationsDialog::wbStandardConfigurationsDialog( pmProject* project, wxList* configList, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(project, configList, parent, id, caption, pos, size, style);
}

wbStandardConfigurationsDialog::~wbStandardConfigurationsDialog( )
{
    delete m_permutations;
}

/*!
 * wbStandardConfigurationsDialog creator
 */

bool wbStandardConfigurationsDialog::Create( pmProject* project, wxList* configList, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_project = project;
    m_configList = configList;
    m_permutations = new wbConfigPermutations;
    m_permutations->InitPermutations();

////@begin wbStandardConfigurationsDialog member initialisation
////@end wbStandardConfigurationsDialog member initialisation

////@begin wbStandardConfigurationsDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbStandardConfigurationsDialog creation
    return TRUE;
}

/*!
 * Control creation for wbStandardConfigurationsDialog
 */

void wbStandardConfigurationsDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbStandardConfigurationsDialog content construction
    wbStandardConfigurationsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Add a set of standard configurations here, for your chosen compiler.\nIf there is already a configuration whose name is of the form:\n\n<compiler> <configuration>\n\n- for example, MinGW Debug - the configuration will not be added."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Compiler:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice7Strings;
    wxChoice* itemChoice7 = new wxChoice( itemDialog1, ID_STANDARD_CONFIG_COMPILER, wxDefaultPosition, wxDefaultSize, itemChoice7Strings, 0 );
    itemBoxSizer3->Add(itemChoice7, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Standard configurations:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemCheckListBox9Strings;
    wxCheckListBox* itemCheckListBox9 = new wxCheckListBox( itemDialog1, ID_STANDARD_CONFIG_CONFIGS, wxDefaultPosition, wxSize(130, 130), itemCheckListBox9Strings, wxLB_SINGLE );
    itemBoxSizer3->Add(itemCheckListBox9, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer10 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer10, 0, wxGROW|wxALL, 5);
    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemStdDialogButtonSizer10->AddButton(itemButton11);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer10->AddButton(itemButton12);

    wxButton* itemButton13 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer10->AddButton(itemButton13);

    itemStdDialogButtonSizer10->Realize();

////@end wbStandardConfigurationsDialog content construction


    // Fill the compiler list
    wxChoice* compilerChoice = (wxChoice*) FindWindow(ID_STANDARD_CONFIG_COMPILER);
    wxCheckListBox* checkListBox = (wxCheckListBox*) FindWindow( ID_STANDARD_CONFIG_CONFIGS );

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (dialogModule)
    {
        wxArrayString compilers;
        dialogModule->GetCompilers(compilers);
        size_t i;
        for (i = 0; i < compilers.GetCount(); i++)
        {
            compilerChoice->Append(compilers[i]);
        }
        if (compilerChoice->GetCount() > 0)
            compilerChoice->SetSelection(0);

        for (i = 0; i < m_permutations->GetCount(); i++)
        {
            wbConfigPermutation* perm = m_permutations->GetPermutation(i);
            int pos = checkListBox->Append(perm->GetName());
            checkListBox->Check(pos, true);
        }
    }
}

/*!
 * Should we show tooltips?
 */

bool wbStandardConfigurationsDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbStandardConfigurationsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbStandardConfigurationsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbStandardConfigurationsDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbStandardConfigurationsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbStandardConfigurationsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbStandardConfigurationsDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbStandardConfigurationsDialog::OnOkClick( wxCommandEvent& event )
{
    AddStandardConfigurations();
    EndModal(wxID_OK);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbStandardConfigurationsDialog::OnHelpClick( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Standard configurations dialog"));

    wxGetApp().ShowHelp(topic, this);
}

/// Adds all checked configurations
void wbStandardConfigurationsDialog::AddStandardConfigurations()
{
    wxCheckListBox* checkListBox = (wxCheckListBox*) FindWindow( ID_STANDARD_CONFIG_CONFIGS );
    wxChoice* compilerChoice = (wxChoice*) FindWindow(ID_STANDARD_CONFIG_COMPILER);
    wxString compilerName = compilerChoice->GetStringSelection();
    if (compilerName.IsEmpty())
        return;
    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(compilerName);
    if (!templ)
        return;

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (!dialogModule)
        return;

    // We either return a list of configs, or add them directly to the project,
    // depending on the m_project and m_configList variables.
    pmDocument* configRoot = NULL;
    if (m_project)
    {
        configRoot = dialogModule->FindRootConfigurationDocument(m_project);
        if (!configRoot)
        {
            if (m_project->GetDataRootNode())
            {
                wbConfigDataDocument* doc = new wbConfigDataDocument(wxT("Configurations"));
                doc->SetProject(m_project);
                m_project->GetDataRootNode()->AddChild(doc);
                configRoot = doc;
                m_project->SetModified(true);
            }
        }
    }

    size_t i;
    for (i = 0; i < (size_t) checkListBox->GetCount(); i++)
    {
        wxString name = checkListBox->GetString(i);
        wbConfigPermutation* perm = m_permutations->FindPermutation(name);
        if (perm && checkListBox->IsChecked(i))
        {
            pmDocument* doc = templ->CreateDocument();
            
            wxASSERT( doc->IsKindOf(CLASSINFO(wbConfigDataDocument)) );
            
            wxString configName = compilerName + wxT(" ") + name;

            if (m_project)
            {
                if (!dialogModule->FindConfiguration(m_project, configName))
                {
                    
                    wbConfigDataDocument* configDoc = wxDynamicCast(doc, wbConfigDataDocument);
                    if (configDoc)
                    {
                        // Success!
                        doc->SetName(configName);
                        templ->PopulateProperties(configDoc, 0);
                        perm->ApplyToConfiguration(configDoc);
                        templ->ApplyDefaultProperties(configDoc, 0);
                        
                        // Add config
                        doc->SetProject(m_project);
                        configRoot->AddChild(doc);
                        m_project->SetModified(true);
                    }
                    else
                    {
                        delete doc;
                        wxMessageBox(_("Sorry, there was a problem creating a configuration for this compiler."), _("Add standard configurations"), wxOK|wxICON_EXCLAMATION, this);
                    }
                }
            }
            else if (m_configList)
            {
                wbConfigDataDocument* configDoc = wxDynamicCast(doc, wbConfigDataDocument);
                if (configDoc)
                {
                    // Success!
                    doc->SetName(configName);
                    templ->PopulateProperties(configDoc, 0);
                    perm->ApplyToConfiguration(configDoc);
                    templ->ApplyDefaultProperties(configDoc, 0);
                    
                    // Add config
                    m_configList->Append(configDoc);
                }
            }
            else
                delete doc;
        }
    }
}

#endif
    // wbUSE_CONFIGURATION
