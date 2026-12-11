/////////////////////////////////////////////////////////////////////////////
// Name:        wbconfigpage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/16/04 22:32:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/generic/statusbr.h"

////@begin includes
////@end includes

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "dialogblocks.h"
#include "propertyeditor/propertyeditor.h"

#include "symbols.h"

#if wbUSE_CONFIGURATION

#include "wbconfigpage.h"
#include "wbconfig.h"
#include "wbaddconfigdlg.h"
#include "wbexpandvariablesdlg.h"
#include "wbstandardconfigsdlg.h"
#include "wbimportconfigdlg.h"

#if wbUSE_PROPERTYGRID
#include "wx/propgrid/propgrid.h"
#endif


////@begin XPM images
////@end XPM images

/*!
 * wbConfigurationSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbConfigurationSettingsPage, pmSettingsPage )

/*!
 * wbConfigurationSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbConfigurationSettingsPage, pmSettingsPage )

////@begin wbConfigurationSettingsPage event table entries
    EVT_UPDATE_UI( ID_CONFIG_SETTINGS_STATIC, wbConfigurationSettingsPage::OnConfigSettingsStaticUpdate )

    EVT_LISTBOX( ID_CONFIGURATION_SETTINGS_CONFIGS, wbConfigurationSettingsPage::OnConfigurationSettingsConfigsSelected )
    EVT_CHECKLISTBOX( ID_CONFIGURATION_SETTINGS_CONFIGS, wbConfigurationSettingsPage::OnConfigurationSettingsConfigsToggled )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_CONFIGS, wbConfigurationSettingsPage::OnConfigurationSettingsConfigsUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_ADD, wbConfigurationSettingsPage::OnConfigurationSettingsAddClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_ADD, wbConfigurationSettingsPage::OnConfigurationSettingsAddUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_ADD_STANDARD, wbConfigurationSettingsPage::OnConfigurationSettingsAddStandardClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_ADD_STANDARD, wbConfigurationSettingsPage::OnConfigurationSettingsAddStandardUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_DELETE, wbConfigurationSettingsPage::OnConfigurationSettingsDeleteClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_DELETE, wbConfigurationSettingsPage::OnConfigurationSettingsDeleteUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_RENAME, wbConfigurationSettingsPage::OnConfigurationSettingsRenameClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_RENAME, wbConfigurationSettingsPage::OnConfigurationSettingsRenameUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_IMPORT, wbConfigurationSettingsPage::OnConfigurationSettingsImportClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_IMPORT, wbConfigurationSettingsPage::OnConfigurationSettingsImportUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_ABOUT, wbConfigurationSettingsPage::OnConfigurationSettingsAboutClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_ABOUT, wbConfigurationSettingsPage::OnConfigurationSettingsAboutUpdate )

    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_PROPERTIES, wbConfigurationSettingsPage::OnConfigurationSettingsPropertiesUpdate )

    EVT_BUTTON( ID_CONFIGURATION_SETTINGS_EXPAND_SETTING, wbConfigurationSettingsPage::OnConfigurationSettingsExpandSettingClick )
    EVT_UPDATE_UI( ID_CONFIGURATION_SETTINGS_EXPAND_SETTING, wbConfigurationSettingsPage::OnConfigurationSettingsExpandSettingUpdate )

////@end wbConfigurationSettingsPage event table entries

#if wbUSE_PROPERTYGRID
    EVT_PG_SELECTED( wxID_ANY, wbConfigurationSettingsPage::OnSelectProperty )
#else
    EVT_GRID_SELECT_CELL(wbConfigurationSettingsPage::OnSelectCell)
#endif

END_EVENT_TABLE()

/*!
 * wbConfigurationSettingsPage constructors
 */

wbConfigurationSettingsPage::wbConfigurationSettingsPage( )
{
    m_propertyEditorData = new wbConfigPropertyEditorData;
    m_changed = false;
    m_project = NULL;
    m_pageStyle = wbCONFIG_PAGE_STYLE_FULL;
    m_configsCtrl = NULL;
    m_originalDoc = NULL;
    m_currentConfigDoc = NULL;
}

wbConfigurationSettingsPage::wbConfigurationSettingsPage( int pageStyle, pmProject* project, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_propertyEditorData = new wbConfigPropertyEditorData;
    m_changed = false;
    m_project = NULL;
    m_configsCtrl = NULL;
    m_originalDoc = NULL;
    m_currentConfigDoc = NULL;

    Create(pageStyle, project, parent, id, pos, size, style);
}

wbConfigurationSettingsPage::~wbConfigurationSettingsPage( )
{
    delete m_propertyEditorData;

    if (m_currentConfigDoc)
    {
        m_currentConfigDoc->SetProject(NULL);
        delete m_currentConfigDoc;
    }
}

/*!
 * wbConfigurationSettingsPage creator
 */

bool wbConfigurationSettingsPage::Create( int pageStyle, pmProject* project, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_pageStyle = pageStyle;
    m_project = project;
    if (!m_project)
        m_project = pmGetProjectManager().GetSelectedProject();

////@begin wbConfigurationSettingsPage member initialisation
    m_parentSizer = NULL;
    m_listBoxParentSizer = NULL;
    m_buttonGroupSizer = NULL;
    m_importButton = NULL;
    m_detailsSizer = NULL;
    m_statusMsg = NULL;
    m_expandMsg = NULL;
////@end wbConfigurationSettingsPage member initialisation

//// @begin wbConfigurationSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbConfigurationSettingsPage creation

    // Only show current config after we've done the layout, or
    // the grid can size itself too big
    // Find current configuration
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_project && dialogModule)
    {
        wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(m_project);
        if (clientData && !clientData->m_configuration.IsEmpty())
        {
            wbConfigDataDocument* doc = wxDynamicCast(dialogModule->FindConfiguration(m_project, clientData->m_configuration),
                                            wbConfigDataDocument);
            if (doc)
            {
                wxListBox* listBox = (wxListBox*) FindWindow( ID_CONFIGURATION_SETTINGS_CONFIGS );
                listBox->SetStringSelection(doc->GetName());
                ShowConfig(doc);
            }
        }
    }
    return TRUE;
}

/*!
 * Control creation for wbConfigurationSettingsPage
 */

void wbConfigurationSettingsPage::CreateControls()
{    
////@begin wbConfigurationSettingsPage content construction
    wbConfigurationSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Configurations"));
    m_parentSizer = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(m_parentSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, ID_CONFIG_SETTINGS_STATIC, _("&Compiler configurations:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_listBoxParentSizer = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(m_listBoxParentSizer, 0, wxGROW, 5);

    wxArrayString itemCheckListBox7Strings;
    wxCheckListBox* itemCheckListBox7 = new wxCheckListBox( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_CONFIGS, wxDefaultPosition, wxSize(200, 80), itemCheckListBox7Strings, wxLB_SINGLE|wxLB_SORT );
    itemCheckListBox7->SetHelpText(_("The available configurations. Check to apply edits to more than one."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemCheckListBox7->SetToolTip(_("The available configurations. Check to apply edits to more than one."));
    m_listBoxParentSizer->Add(itemCheckListBox7, 1, wxGROW|wxALL, 5);

    m_buttonGroupSizer = new wxBoxSizer(wxVERTICAL);
    m_listBoxParentSizer->Add(m_buttonGroupSizer, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton9 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_ADD, _("&Add..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Add a new configuration."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton9->SetToolTip(_("Add a new configuration."));
    m_buttonGroupSizer->Add(itemButton9, 0, wxGROW|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_ADD_STANDARD, _("S&tandard..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to add several standard configurations."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton10->SetToolTip(_("Click to add several standard configurations."));
    m_buttonGroupSizer->Add(itemButton10, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton11 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_DELETE, _("&Delete..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Delete the selected configuration."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton11->SetToolTip(_("Delete the selected configuration."));
    m_buttonGroupSizer->Add(itemButton11, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton12 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_RENAME, _("&Rename..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Rename the selected configuration."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton12->SetToolTip(_("Rename the selected configuration."));
    m_buttonGroupSizer->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_importButton = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_IMPORT, _("&Import..."), wxDefaultPosition, wxDefaultSize, 0 );
    m_importButton->SetHelpText(_("Import the configurations of another project."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        m_importButton->SetToolTip(_("Import the configurations of another project."));
    m_buttonGroupSizer->Add(m_importButton, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton14 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_ABOUT, _("&About..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("About the selected configuration."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton14->SetToolTip(_("About the selected configuration."));
    m_buttonGroupSizer->Add(itemButton14, 0, wxGROW|wxLEFT|wxRIGHT, 5);

    m_detailsSizer = new wxBoxSizer(wxVERTICAL);
    m_parentSizer->Add(m_detailsSizer, 1, wxGROW, 5);

    wxStaticText* itemStaticText16 = new wxStaticText( itempmSettingsPage1, ID_CONFIG_SETTINGS_STATIC, _("Configuration &settings:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_detailsSizer->Add(itemStaticText16, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxPropertyEditorCtrl* itemPanel17 = new wxPropertyEditorCtrl( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_PROPERTIES, wxDefaultPosition, wxSize(200, 120), wxNO_BORDER|wxPE_CATEGORIES );
    itemPanel17->SetHelpText(_("The settings for the selected configuration."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemPanel17->SetToolTip(_("The settings for the selected configuration."));
    m_detailsSizer->Add(itemPanel17, 1, wxGROW|wxALL, 5);

    m_statusMsg = new wxStaticText( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_STATUSMSG, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    m_detailsSizer->Add(m_statusMsg, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    m_detailsSizer->Add(itemBoxSizer19, 0, wxGROW, 5);

    m_expandMsg = new wxStaticText( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_EXPANDMSG, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer19->Add(m_expandMsg, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itempmSettingsPage1, ID_CONFIGURATION_SETTINGS_EXPAND_SETTING, _("&Expand..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton21->SetHelpText(_("Click to show or expand the selected setting."));
    if (wbConfigurationSettingsPage::ShowToolTips())
        itemButton21->SetToolTip(_("Click to show or expand the selected setting."));
    itemBoxSizer19->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

////@end wbConfigurationSettingsPage content construction

    if (wbHasSmallScreen())
        m_buttonGroupSizer->Show(m_importButton, false);

    m_configsCtrl = (wxListBox*) FindWindow(ID_CONFIGURATION_SETTINGS_CONFIGS);

    if (m_pageStyle == wbCONFIG_PAGE_STYLE_MINIMAL)
    {
        m_parentSizer->Hide(m_detailsSizer);

        m_listBoxParentSizer->Detach(m_configsCtrl);
        delete m_configsCtrl;

        m_configsCtrl = new wxListBox( this, ID_CONFIGURATION_SETTINGS_CONFIGS, wxDefaultPosition, wxSize(200, 130), itemCheckListBox7Strings, wxLB_SINGLE|wxLB_SORT );
        m_listBoxParentSizer->Insert(0, m_configsCtrl, 1, wxGROW|wxALL, 5);
    }

    FillConfigs();
}

/// Set the configs to modify as well as the current one
void wbConfigurationSettingsPage::ApplyCheckedConfigs()
{
    wxCheckListBox* checkListBox = wxDynamicCast(m_configsCtrl, wxCheckListBox);
    if (!checkListBox)
        return;

    wxArrayString configs;
    size_t i;
    for (i = 0; i < checkListBox->GetCount(); i++)
    {
        if (checkListBox->IsChecked(i))
            configs.Add(m_configsCtrl->GetString(i));
    }
    
    m_propertyEditorData->SetConfigs(configs);    
}

/// Fill configurations
void wbConfigurationSettingsPage::FillConfigs()
{
#if wbUSE_CONFIGURATION
#if 0
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_CONFIGURATION_SETTINGS_PROPERTIES );
    editor->ClearCategories();
    editor->AddCategory(wxT("Basic"));
    editor->AddCategory(wxT("Components"));
    editor->AddCategory(wxT("Locations"));
    editor->AddCategory(wxT("Commands"));
    editor->AddCategory(wxT("Flags"));
    editor->AddCategory(wxT("Customisation"));
    editor->AddCategory(wxT("Project"));
    editor->AddCategory(wxT("Mac"));
#endif

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_project && dialogModule)
    {
        wxListBox* listBox = (wxListBox*) FindWindow( ID_CONFIGURATION_SETTINGS_CONFIGS );
        listBox->Clear();

        wxList configs;
        dialogModule->GetConfigurations(m_project, configs);
        wxObjectList::compatibility_iterator node = configs.GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc)
                listBox->Append(doc->GetName());
            node = node->GetNext();
        }
    }
#endif
}

/// Show config
void wbConfigurationSettingsPage::ShowConfig(wbConfigDataDocument* doc)
{
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_CONFIGURATION_SETTINGS_PROPERTIES );
    editor->SaveCurrentValue();

    if (m_currentConfigDoc)
    {
        wbProperties oldProperties(m_currentConfigDoc->GetProperties());

        m_propertyEditorData->TransferToDocument(m_currentConfigDoc);

        bool thisOneChanged = false;

        if (!(m_originalDoc->GetProperties() == m_currentConfigDoc->GetProperties()))
        {
            // Anything changed during the lifetime of this dialog
            m_changed = true;

            // Just this configuration changed
            thisOneChanged = true;
        }

        if (thisOneChanged)
        {
            m_originalDoc->GetProperties() = m_currentConfigDoc->GetProperties();

            // Make all related configurations dirty
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->SetMakefileDirty(m_project, m_originalDoc, true, true);
        }
    }

    if (doc)
    {
        if (doc != m_originalDoc)
        {
            if (m_currentConfigDoc)
            {
                m_currentConfigDoc->SetProject(NULL);
                delete m_currentConfigDoc;
            }

            m_currentConfigDoc = new wbConfigDataDocument(*doc);
            m_currentConfigDoc->SetParent(NULL);

            m_originalDoc = doc;

            m_propertyEditorData->TransferFromDocument(m_currentConfigDoc);
            
            editor->ShowData(m_propertyEditorData);
        }
    }
    else
    {
        if (m_currentConfigDoc)
        {
            m_currentConfigDoc->SetProject(NULL);
            delete m_currentConfigDoc;
        }

        m_currentConfigDoc = NULL;
        m_originalDoc = NULL;

        editor->ShowData(NULL);
    }
}

/// Transfer data
bool wbConfigurationSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

    wxString selectedConfig ;
    if (m_currentConfigDoc)
        selectedConfig = m_currentConfigDoc->GetName();

    ShowConfig(NULL);

    if (m_project)
    {
        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
        if (m_changed)
        {
            m_project->SetModified(true);
            if (dialogModule)
            {
                dialogModule->UpdateConfigSelector();
            }
        }

        // Set the current configuration to the selected configuration
        wxString oldSel = dialogModule->GetSelectedConfigurationName(m_project);

        if (!selectedConfig.IsEmpty() && oldSel != selectedConfig)
        {
            dialogModule->SetConfiguration(m_project, selectedConfig);
        }
    }

    return true;
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIG_SETTINGS_STATIC
 */

void wbConfigurationSettingsPage::OnConfigSettingsStaticUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_CONFIG_SETTINGS_STATIC in wbConfigurationSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_CONFIG_SETTINGS_STATIC in wbConfigurationSettingsPage. 
}

/*!
 * Should we show tooltips?
 */

bool wbConfigurationSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbConfigurationSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbConfigurationSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbConfigurationSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbConfigurationSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbConfigurationSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbConfigurationSettingsPage icon retrieval
}
/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsConfigsSelected( wxCommandEvent& event )
{
#if wbUSE_CONFIGURATION
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_project && dialogModule)
    {
        wxListBox* listBox = (wxListBox*) FindWindow( ID_CONFIGURATION_SETTINGS_CONFIGS );
        wxString sel = listBox->GetStringSelection();
        wbConfigDataDocument* doc = wxDynamicCast(dialogModule->FindConfiguration(m_project, sel), wbConfigDataDocument);
        if (doc)
        {
            ShowConfig(doc);
        }
    }
#endif
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsConfigsUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL );
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ADD
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAddClick( wxCommandEvent& event )
{
#if wbUSE_CONFIGURATION
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_project)
    {
        wbAddConfigurationDialog addDialog(m_project, wbGetParentWindow(this), wxID_ANY);
        if (addDialog.ShowModal() == wxID_OK)
        {
            if (addDialog.GetConfig())
            {
                pmDocument* configRoot = dialogModule->FindRootConfigurationDocument(m_project);
                if (!configRoot)
                {
                    if (m_project->GetDataRootNode())
                    {
                        wbConfigDataDocument* doc = new wbConfigDataDocument(wxT("Configurations"));
                        doc->SetProject(m_project);
                        m_project->GetDataRootNode()->AddChild(doc);
                        configRoot = doc;
                    }
                }
                wxASSERT( configRoot != NULL );
                if (!configRoot)
                    return;

                addDialog.GetConfig()->SetProject(m_project);
                configRoot->AddChild(addDialog.GetConfig());
                wxListBox* listBox = (wxListBox*) FindWindow( ID_CONFIGURATION_SETTINGS_CONFIGS );
                int pos = listBox->Append(addDialog.GetConfig()->GetName());
                listBox->SetSelection(pos);

                ShowConfig(addDialog.GetConfig());

                // Make all related configurations dirty
                dialogModule->SetMakefileDirty(m_project, addDialog.GetConfig(), true, true);

                m_changed = true;
            }
            else
            {
                wxMessageBox(_("Sorry, the configuration was not created."), _("Add configuration"), wxOK|wxICON_EXCLAMATION, wbGetParentWindow(this));
                return;
            }
        }
    }
#endif
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ADD
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL );
}



/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_RENAME
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsRenameClick( wxCommandEvent& event )
{
#if wbUSE_CONFIGURATION
    if (m_project != NULL && m_currentConfigDoc != NULL )
    {
        wxString oldName = m_currentConfigDoc->GetName();
        wxString newName = wxGetTextFromUser(_("Please enter a new name"), _("Rename configuration"),
            oldName, wbGetParentWindow(this));
        if (!newName.IsEmpty() && oldName != newName)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            pmDocument* oldDoc = dialogModule->FindConfiguration(m_project, newName);
            if (oldDoc)
            {
                wxMessageBox(_("Sorry, this name is already taken. Please choose another name."), _("Rename configuration"), wxOK|wxICON_EXCLAMATION, wbGetParentWindow(this));
            }
            else
            {
                m_currentConfigDoc->SetName(newName);
                m_originalDoc->SetName(newName);
                m_project->SetModified(true);
                wxListBox* listBox = (wxListBox*) FindWindow( ID_CONFIGURATION_SETTINGS_CONFIGS );
                int pos = listBox->FindString(oldName);
                listBox->SetString(pos, newName);

                // Make all related configurations dirty
                dialogModule->SetMakefileDirty(m_project, m_originalDoc, true, true);

                m_changed = true;
            }            
        }
    }
#endif
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_RENAME
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsRenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL && m_currentConfigDoc != NULL );    
}

#if wbUSE_PROPERTYGRID
/// Intercept selection event.
void wbConfigurationSettingsPage::OnSelectProperty(wxPropertyGridEvent& event)
{
    if (m_currentConfigDoc)
        m_propertyEditorData->TransferToDocument(m_currentConfigDoc);

    wxPGProperty* id = event.GetProperty();
    if ( id )
    {
        wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_CONFIGURATION_SETTINGS_PROPERTIES );
        wxString name = editor->GetAttributeEditorGrid()->GetPropertyName(id);
        if (m_propertyEditorData)
        {
            wbProperty* prop = m_propertyEditorData->FindProperty(name);
            if (prop && m_statusMsg)
            {
                m_statusMsg->SetLabel(prop->GetDescription());
            }

            if (prop && m_expandMsg && m_currentConfigDoc)
            {
                wxString originalSetting, expandedSetting;
                originalSetting = prop->GetValue();

                wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(m_currentConfigDoc->GetTemplateName());
                if (templ)
                {
                    templ->ExpandVariable(m_currentConfigDoc, prop->GetName(), originalSetting, expandedSetting);

                    m_expandMsg->SetLabel(expandedSetting);
                }
            }
        }
    }
}
#else
/// Intercept selection event.
void wbConfigurationSettingsPage::OnSelectCell(wxGridEvent& event)
{
    int row = event.GetRow();
    if (m_propertyEditorData)
    {
        if (m_propertyEditorData->GetProperties().GetCount() > 0)
        {
            wbProperty* prop = m_propertyEditorData->GetProperty(row);
            if (prop && m_statusMsg)
            {
                m_statusMsg->SetLabel(prop->GetDescription());
            }
            if (prop && m_expandMsg && m_currentConfigDoc)
            {
                wxString originalSetting, expandedSetting;
                originalSetting = prop->GetValue();

                wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(m_currentConfigDoc->GetTemplateName());
                if (templ)
                {
                    templ->ExpandVariable(m_currentConfigDoc, prop->GetName(), originalSetting, expandedSetting);

                    m_expandMsg->SetLabel(expandedSetting);
                }
            }
        }
    }
    event.Skip();
}
#endif

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_DELETE
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsDeleteClick( wxCommandEvent& event )
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    if ( m_project != NULL && m_currentConfigDoc != NULL )
    {
        wxString name = m_currentConfigDoc->GetName();
        wxString msg;
        msg.Printf(_("Really delete configuration %s?"), (const wxChar*) name);
        if (wxYES == wxMessageBox(msg, _("Delete configuration"), wxYES_NO, wbGetParentWindow(this)))
        {
            // Make all related configurations dirty
            dialogModule->SetMakefileDirty(m_project, m_currentConfigDoc, true, true);

            pmDocument* doc = m_originalDoc;
            ShowConfig(NULL);

            doc->DeleteDocument(pmDELETE_DOC_FORCE);
            FillConfigs();

            m_changed = true;
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_DELETE
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL && m_currentConfigDoc != NULL );    
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_PROPERTIES
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsPropertiesUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_EXPAND_SETTING
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsExpandSettingClick( wxCommandEvent& event )
{
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_CONFIGURATION_SETTINGS_PROPERTIES );
    wbProperty* prop = editor->FindSelectedProperty();
    if (prop && m_currentConfigDoc)
    {
        wxString originalSetting, expandedSetting;
        originalSetting = prop->GetValue();

        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(m_currentConfigDoc->GetTemplateName());
        if (templ)
        {
            templ->ExpandVariable(m_currentConfigDoc, prop->GetName(), originalSetting, expandedSetting);

            wbExpandVariablesDialog dialog(prop->GetName(), originalSetting, expandedSetting, wbGetParentWindow(this));
            if (dialog.ShowModal() == wxID_OK)
            {
                prop->SetValue(dialog.GetExpandedSetting());
                editor->UpdateData();
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_EXPAND_SETTING
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsExpandSettingUpdate( wxUpdateUIEvent& event )
{
    wxPropertyEditorCtrl* editor = (wxPropertyEditorCtrl*) FindWindow( ID_CONFIGURATION_SETTINGS_PROPERTIES );
    wbProperty* prop = editor->FindSelectedProperty();
    event.Enable( prop != NULL && m_project != NULL );
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ABOUT
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAboutClick( wxCommandEvent& event )
{
    if (m_project && m_currentConfigDoc != NULL )
    {
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(m_currentConfigDoc->GetTemplateName());
        if (templ)
        {
            // Make sure the config is up-to-date
            m_propertyEditorData->TransferToDocument(m_currentConfigDoc);

            wbConfigInfoDialog dlg(templ, m_currentConfigDoc, wbGetParentWindow(this));
            dlg.ShowModal();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ABOUT
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAboutUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_project != NULL && m_currentConfigDoc != NULL );    
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_ADD_STANDARD
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAddStandardClick( wxCommandEvent& event )
{
    if (m_project)
    {
        wbStandardConfigurationsDialog dlg(m_project, NULL, wbGetParentWindow(this));
        if (dlg.ShowModal() == wxID_OK)
        {
            ShowConfig(NULL);
            FillConfigs();
            m_changed = true;
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATION_SETTINGS_IMPORT
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsImportClick( wxCommandEvent& event )
{
    if (!m_project)
        return;

    wxString filename;
    wxString path;
    wxString wildcard = _("Project files (*.pjd)|*.pjd|All files (*.*)|*.*");
    wxFileDialog dialog(wbGetParentWindow(this), _("Import Configurations"), path, filename,
        wildcard, wxFD_OPEN);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString projectFile = dialog.GetPath();

        if (wxFileExists(projectFile))
        {
            pmProject* project = new pmProject(false);
            if (project->OpenIndex(projectFile))
            {
                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

                pmDocument* otherConfigRoot = dialogModule->FindRootConfigurationDocument(project);
                pmDocument* thisConfigRoot = dialogModule->FindRootConfigurationDocument(m_project);

                if (!otherConfigRoot)
                    return;

                if (!thisConfigRoot)
                {
                    if (m_project->GetDataRootNode())
                    {
                        wbConfigDataDocument* doc = new wbConfigDataDocument(wxT("Configurations"));
                        doc->SetProject(m_project);
                        m_project->GetDataRootNode()->AddChild(doc);
                        thisConfigRoot = doc;
                    }
                }
                if (!thisConfigRoot)
                    return;

                // Now clone the configurations in the other project
                wxList configs;
                dialogModule->GetConfigurations(project, configs);

                wbImportConfigurationsDialog dlg(& configs, wbGetParentWindow(this));
                if ((dlg.ShowModal() == wxID_OK) && (configs.GetCount() > 0))
                {
                    ShowConfig(NULL);
                    bool replaceSilently = dlg.ReplaceExisting();

                    wxObjectList::compatibility_iterator node = configs.GetFirst();
                    while (node)
                    {
                        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
                        if (doc)
                        {
                            bool deleteOld = false;
                            pmDocument* existingDoc = dialogModule->FindConfiguration(m_project, doc->GetName());
                            if (existingDoc)
                            {
                                if (replaceSilently)
                                    deleteOld = true;
                                else
                                {
                                    wxString name = doc->GetName();
                                    wxString msg;
                                    msg.Printf(_("Delete old configuration %s?"), (const wxChar*) name);
                                    int ans = wxMessageBox(msg, _("Import Configurations"), wxYES_NO|wxCANCEL|wxICON_QUESTION, wbGetParentWindow(this));
                                    if (ans == wxYES)
                                        deleteOld = true;
                                    else if (ans == wxCANCEL)
                                    {
                                        node = NULL;
                                        break;
                                    }
                                }
                            }

                            wbConfigDataDocument* clonedDoc = new wbConfigDataDocument(*doc);
                            clonedDoc->SetProject(m_project);
                            thisConfigRoot->AddChild(clonedDoc);

                            if (deleteOld)
                            {
                                doc->DeleteDocument(pmDELETE_DOC_FORCE);
                            }
                        }
                        
                        node = node->GetNext();
                    }

                    m_project->SetModified(true);
                    dialogModule->SetMakefileDirty(m_project, NULL, true, true);

                    FillConfigs();
                }

                // Now close the project
                if (!project->Close())
                    delete project;
            }
        }
    }    
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_IMPORT
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_project != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATION_SETTINGS_ADD_STANDARD
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsAddStandardUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_project != NULL);
}

/*!
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_CONFIGURATION_SETTINGS_CONFIGS
 */

void wbConfigurationSettingsPage::OnConfigurationSettingsConfigsToggled( wxCommandEvent& WXUNUSED(event) )
{
    ApplyCheckedConfigs();
}

#endif
    // wbUSE_CONFIGURATION

