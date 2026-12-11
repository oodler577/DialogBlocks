/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewprojectwizard.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/06/04 17:26:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/tokenzr.h"

////@begin includes
////@end includes

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "wbnewprojectwizard.h"
#include "wbutils.h"
#include "dialogblocks.h"
#include "wbmodule.h"
#include "fileutils/fileutils.h"

#if wbUSE_CONFIGURATION
#include "wbconfig.h"
#include "wbstandardconfigsdlg.h"
#include "wbconfigpage.h"
#endif

////@begin XPM images
////@end XPM images

/*!
 * wbNewProjectWizard type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizard, wxScrollingWizard )

/*!
 * wbNewProjectWizard event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizard, wxScrollingWizard )

////@begin wbNewProjectWizard event table entries
    EVT_WIZARD_HELP( ID_WIZARD, wbNewProjectWizard::OnWizardHelp )
////@end wbNewProjectWizard event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectWizard constructors
 */

wbNewProjectWizard::wbNewProjectWizard( )
{
    m_tempProject = new pmProject(false);
}

wbNewProjectWizard::wbNewProjectWizard( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    m_tempProject = new pmProject(false);

    Create(parent, id, pos);
}

wbNewProjectWizard::~wbNewProjectWizard( )
{
    delete m_tempProject;
}

/*!
 * wbNewProjectWizard creator
 */

bool wbNewProjectWizard::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    SetBitmapPlacement(wxWIZARD_VALIGN_CENTRE);

    wxString path = wxGetApp().GetPaths().GetPath(wxT("DBPROJECTS"));

    if (!wxDirExists(path))
    {
        wxLogNull log;
        wxMkdir(path);
    }

    m_projectFolder = path;

    if (!path.IsEmpty())
    {
        path += wxFILE_SEP_PATH;


        wxString fullPath;
        int i = 1;
        do
        {
            m_projectFilename = wxString::Format(wxT("Project%d.pjd"), i);

            fullPath = path + m_projectFilename;
            i ++;
        }
        while (wxFileExists(fullPath));
    }

////@begin wbNewProjectWizard member initialisation
    m_appClassHeader = wxT("app.h");
    m_appClassImplementation = wxT("app.cpp");
    m_appClassName = wxT("Application");
    m_generateAppClass = true;
    m_projectEncoding = wxT("<System>");
    m_sourceEncoding = wxT("<System>");
    m_useTemplate = false;
    m_workingMode = 0;
    m_xrcEncoding = wxT("<System>");
    m_initialDetailsPage = NULL;
    m_xrcPage = NULL;
    m_appPage = NULL;
    m_configsPage = NULL;
#if defined(USE_PALETTE_MODULES)
    m_appKindPage = NULL;
#endif
    m_encodingsPage = NULL;
////@end wbNewProjectWizard member initialisation

    m_appKindName = wbStandardAppKind;

    m_userName = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Project author"));
    if (m_userName.IsEmpty())
        pmGetProjectManager().GetConfigValue(wxT("General/ProjectUserName"), m_userName);

    m_copyright = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Project copyright"));
    if (m_copyright.IsEmpty())
        pmGetProjectManager().GetConfigValue(wxT("General/ProjectCopyright"), m_copyright);

    m_sourceEncoding = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Source encoding"));
    if (m_sourceEncoding.IsEmpty())
        m_sourceEncoding = wxT("iso-8859-1");

    m_projectEncoding = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Project encoding"));
    m_xrcEncoding = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("XRC encoding"));

#if wxUSE_UNICODE
    if (m_projectEncoding.IsEmpty())
        m_projectEncoding = wxT("utf-8");

    if (m_xrcEncoding.IsEmpty())
        m_xrcEncoding = wxT("utf-8");
#else
    if (m_projectEncoding.IsEmpty())
        m_projectEncoding = wxT("iso-8859-1");
    if (m_xrcEncoding.IsEmpty())
        m_xrcEncoding = wxT("iso-8859-1");
#endif

////@begin wbNewProjectWizard creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP|wxWIZARD_EX_HELPBUTTON);
    wxBitmap wizardBitmap(GetBitmapResource(wxT("../resources/newprojectwizard.png")));
    wxScrollingWizard::Create( parent, id, _("New Project Wizard"), wizardBitmap, pos, wxDEFAULT_DIALOG_STYLE|wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX );

    CreateControls();
////@end wbNewProjectWizard creation
    return TRUE;
}

/*!
 * Control creation for wbNewProjectWizard
 */

void wbNewProjectWizard::CreateControls()
{    
#if !wbUSE_CONFIGURATION
    wxWizard* itemWizard1 = this;

    wbNewProjectInitialDetailsPage* itemWizardPageSimple2 = new wbNewProjectInitialDetailsPage( itemWizard1 );

    itemWizard1->FitToPage(itemWizardPageSimple2);
    wbNewProjectWizardXRCPage* itemWizardPageSimple14 = new wbNewProjectWizardXRCPage( itemWizard1 );

    itemWizard1->FitToPage(itemWizardPageSimple14);
    wbNewProjectWizardAppPage* itemWizardPageSimple24 = new wbNewProjectWizardAppPage( itemWizard1 );

    itemWizard1->FitToPage(itemWizardPageSimple24);
    wbNewProjectWizardConfigsPage* itemWizardPageSimple36 = new wbNewProjectWizardConfigsPage( itemWizard1 );

    wxWizardPageSimple::Chain(itemWizardPageSimple2, itemWizardPageSimple14);
    wxWizardPageSimple::Chain(itemWizardPageSimple14, itemWizardPageSimple24);
#else
//// @begin wbNewProjectWizard content construction
    wxWizard* itemWizard1 = this;

    m_initialDetailsPage = new wbNewProjectInitialDetailsPage( itemWizard1 );

    m_xrcPage = new wbNewProjectWizardXRCPage( itemWizard1 );
    m_appPage = new wbNewProjectWizardAppPage( itemWizard1 );

#if wbUSE_PALETTE_MODULES_IN_UI
    bool usePaletteModulePage = (wxGetApp().GetElementDescriptions().GetToolkitModules().GetCount() > 1);

    if (usePaletteModulePage)
        m_appKindPage = new wbNewProjectWizardAppKindPage( itemWizard1 );
#endif
    m_configsPage = new wbNewProjectWizardConfigsPage( itemWizard1 );
    m_encodingsPage = new wbNewProjectWizardDetailsPage( itemWizard1 );

    itemWizard1->GetPageAreaSizer()->Add(m_initialDetailsPage);
    itemWizard1->GetPageAreaSizer()->Add(m_xrcPage);
    itemWizard1->GetPageAreaSizer()->Add(m_appPage);
#if wbUSE_PALETTE_MODULES_IN_UI
    if (m_appKindPage)
        itemWizard1->GetPageAreaSizer()->Add(m_appKindPage);
#endif
    itemWizard1->GetPageAreaSizer()->Add(m_configsPage);
    itemWizard1->GetPageAreaSizer()->Add(m_encodingsPage);

    wxWizardPageSimple* lastPage = NULL;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_initialDetailsPage);
    lastPage = m_initialDetailsPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_xrcPage);
    lastPage = m_xrcPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_appPage);
    lastPage = m_appPage;
#if wbUSE_PALETTE_MODULES_IN_UI
    if (m_appKindPage)
    {
        if (lastPage)
            wxWizardPageSimple::Chain(lastPage, m_appKindPage);
        lastPage = m_appKindPage;
    }
#endif
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_configsPage);
    lastPage = m_configsPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_encodingsPage);
    lastPage = m_encodingsPage;
//// @end wbNewProjectWizard content construction
#endif
}

/*!
 * Runs the wizard.
 */

bool wbNewProjectWizard::Run()
{
    wxWindowListNode* node = GetChildren().GetFirst();
    while (node)
    {
        wxWizardPage* startPage = wxDynamicCast(node->GetData(), wxWizardPage);
        if (startPage) return RunWizard(startPage);
        node = node->GetNext();
    }
    return FALSE;
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizard::ShowToolTips()
{
    return wbUseToolTips();
}

/// Apply or delete the configurations, according to whether project is NULL
void wbNewProjectWizard::ApplyOrDeleteConfigurations(pmProject* project)
{
#if wbUSE_CONFIGURATION
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmDocument* configRoot = NULL;
    if (project)
    {
        configRoot = dialogModule->FindRootConfigurationDocument(project);
        if (!configRoot)
        {
            if (project->GetDataRootNode())
            {
                wbConfigDataDocument* doc = new wbConfigDataDocument(wxT("Configurations"));
                doc->SetProject(project);
                project->GetDataRootNode()->AddChild(doc);
                configRoot = doc;
                project->SetModified(true);
            }
        }
    }

    if (project)
    {
        pmDocument* tempConfigRoot = dialogModule->FindRootConfigurationDocument(m_tempProject);
        if (tempConfigRoot)
        {
            wxObjectList::compatibility_iterator node = tempConfigRoot->GetChildren().GetFirst();
            while (node)
            {
                wbConfigDataDocument* child = wxDynamicCast(node->GetData(), wbConfigDataDocument);
                if (child)
                {
                    wbConfigDataDocument* newChild = new wbConfigDataDocument(*child);
                    newChild->SetProject(project);
                    configRoot->AddChild(newChild);
                }
                
                node = node->GetNext();
            }
        }
    }
#endif
}


/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizard::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
    wxUnusedVar(name);
    if (name == _T("../resources/newprojectwizard.png"))
    {
        wxBitmap bitmap;
        wxGetApp().GetAppResources().LoadBitmapResource(bitmap, _T("newprojectwizard.png"), wxBITMAP_TYPE_PNG);
        return bitmap;
    }
    return wxNullBitmap;
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizard::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizard icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizard icon retrieval
}

/*!
 * wbNewProjectInitialDetailsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectInitialDetailsPage, wxWizardPageSimple )

/*!
 * wbNewProjectInitialDetailsPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectInitialDetailsPage, wxWizardPageSimple )

////@begin wbNewProjectInitialDetailsPage event table entries
    EVT_WIZARD_PAGE_CHANGING( -1, wbNewProjectInitialDetailsPage::OnNewprojectWizardInitialDetailsPageChanging )
    EVT_BUTTON( ID_NEWPROJECT_WIZARD_PROJECT_BROWSE, wbNewProjectInitialDetailsPage::OnNewprojectWizardProjectBrowseClick )
    EVT_UPDATE_UI( ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME, wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateFilenameUpdate )
    EVT_BUTTON( ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE, wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateBrowseClick )
    EVT_UPDATE_UI( ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE, wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateBrowseUpdate )
////@end wbNewProjectInitialDetailsPage event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectInitialDetailsPage constructors
 */

wbNewProjectInitialDetailsPage::wbNewProjectInitialDetailsPage( )
{
}

wbNewProjectInitialDetailsPage::wbNewProjectInitialDetailsPage( wxWizard* parent )
{
    Create( parent );
}

/*!
 * WizardPage creator
 */

bool wbNewProjectInitialDetailsPage::Create( wxWizard* parent )
{
////@begin wbNewProjectInitialDetailsPage member initialisation
    m_initialDetailsExtraMsg = NULL;
    m_projectNameCtrl = NULL;
    m_projectFolderCtrl = NULL;
    m_projectTemplateCtrl = NULL;
    m_userNameCtrl = NULL;
    m_copyrightCtrl = NULL;
////@end wbNewProjectInitialDetailsPage member initialisation

    // Load user name and copyright
    wbNewProjectWizard* wizard = (wbNewProjectWizard*) parent;

    pmGetProjectManager().GetConfigValue(wxT("Templates/TemplateFilename"), wizard->m_templateFilename);
    pmGetProjectManager().GetConfigValue(wxT("Templates/UseTemplate"), wizard->m_useTemplate);

////@begin wbNewProjectInitialDetailsPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectInitialDetailsPage creation

    // Fill the filename combobox from recently-visited directories. Must be done
    // after Fit is called, otherwise the combobox will size to the biggest dir size.
    wxFileHistory& fileHistory = pmGetProjectManager().GetFileHistory();
    wxComboBox* comboBox = wxDynamicCast(FindWindow(ID_NEWPROJECT_WIZARD_PROJECT_FILENAME), wxComboBox);

    wxSize sz = comboBox->GetSize();

    size_t i;
    for (i = 0; i < fileHistory.GetCount(); i++)
    {
        wxString file = fileHistory.GetHistoryFile(i);
        wxString dir = wxPathOnly(file);
        // dir += wxFILE_SEP_PATH;
        if (comboBox->FindString(dir) == wxNOT_FOUND)
            comboBox->Append(dir);
    }

    comboBox->SetInitialSize(sz);

	// Populate the recently-visited templates combobox
    wxComboBox* templatesComboBox = wxDynamicCast(FindWindow(ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME), wxComboBox);
	if (!((wbNewProjectWizard*) parent)->m_templateFilename.IsEmpty())
	{
		templatesComboBox->Append(((wbNewProjectWizard*) parent)->m_templateFilename);
	}

	wxString templates;
    pmGetProjectManager().GetConfigValue(wxT("Templates/RecentTemplates"), templates);
	wxArrayString arrTemplates;
	wbSplitPaths(templates, wxT(";"), arrTemplates);
	for (i = 0; i < arrTemplates.GetCount(); i++)
	{
		wxString str = arrTemplates[i];
		if (templatesComboBox->FindString(str) == wxNOT_FOUND)
		{
			templatesComboBox->Append(str);
		}
	}

    return TRUE;
}

/*!
 * Control creation for WizardPage
 */

void wbNewProjectInitialDetailsPage::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbNewProjectInitialDetailsPage content construction
    wbNewProjectInitialDetailsPage* itemWizardPageSimple2 = this;

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple2->SetSizer(itemBoxSizer3);

    m_initialDetailsExtraMsg = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("Please enter some details for your new project.\n\nSelect a name for the project. The extenson \"pjd\" will be added. You may wish to create a new folder for the project, since DialogBlocks will generate a number of files."), wxDefaultPosition, wxDefaultSize, 0 );
    m_initialDetailsExtraMsg->Wrap(350);
    itemBoxSizer3->Add(m_initialDetailsExtraMsg, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("&Project name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxGROW, 5);

    m_projectNameCtrl = new wxTextCtrl( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_PROJECT_NAME, wxEmptyString, wxDefaultPosition, wxSize(250, -1), 0 );
    m_projectNameCtrl->SetHelpText(_("Type the project name here."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        m_projectNameCtrl->SetToolTip(_("Type the project name here."));
    itemBoxSizer6->Add(m_projectNameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL|wxFIXED_MINSIZE, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("Project &folder:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxGROW, 5);

    wxArrayString m_projectFolderCtrlStrings;
    m_projectFolderCtrl = new wxComboBox( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_PROJECT_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(250, -1), m_projectFolderCtrlStrings, wxCB_DROPDOWN );
    m_projectFolderCtrl->SetHelpText(_("Type the project filename here."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        m_projectFolderCtrl->SetToolTip(_("Type the project filename here."));
    itemBoxSizer9->Add(m_projectFolderCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM|wxFIXED_MINSIZE, 5);

    wxButton* itemButton11 = new wxButton( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_PROJECT_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Click to browse for a project folder."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        itemButton11->SetToolTip(_("Click to browse for a project folder."));
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox12 = new wxCheckBox( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_USE_TEMPLATE, _("&Use template:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox12->SetValue(false);
    itemCheckBox12->SetHelpText(_("Check to base the new project on a template."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        itemCheckBox12->SetToolTip(_("Check to base the new project on a template."));
    itemBoxSizer3->Add(itemCheckBox12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer13, 0, wxGROW, 5);

    wxArrayString m_projectTemplateCtrlStrings;
    m_projectTemplateCtrl = new wxComboBox( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(250, -1), m_projectTemplateCtrlStrings, wxCB_DROPDOWN );
    m_projectTemplateCtrl->SetHelpText(_("Type the template filename here."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        m_projectTemplateCtrl->SetToolTip(_("Type the template filename here."));
    itemBoxSizer13->Add(m_projectTemplateCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM|wxFIXED_MINSIZE, 5);

    wxButton* itemButton15 = new wxButton( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Click to browse for a new template."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        itemButton15->SetToolTip(_("Click to browse for a new template."));
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 1, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText17 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("&Your name. This is optional."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText17, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_userNameCtrl = new wxTextCtrl( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_AUTHOR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_userNameCtrl->SetHelpText(_("Type your name here."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        m_userNameCtrl->SetToolTip(_("Type your name here."));
    itemBoxSizer3->Add(m_userNameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText19 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("A copyright &message for source files. This is optional."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText19, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    m_copyrightCtrl = new wxTextCtrl( itemWizardPageSimple2, ID_NEWPROJECT_WIZARD_COPYRIGHT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_copyrightCtrl->SetHelpText(_("Type a copyright message here."));
    if (wbNewProjectInitialDetailsPage::ShowToolTips())
        m_copyrightCtrl->SetToolTip(_("Type a copyright message here."));
    itemBoxSizer3->Add(m_copyrightCtrl, 0, wxGROW|wxALL, 5);

    // Set validators
    m_projectNameCtrl->SetValidator( wxGenericValidator(& GetWizard()->m_projectFilename) );
    m_projectFolderCtrl->SetValidator( wxGenericValidator(& GetWizard()->m_projectFolder) );
    itemCheckBox12->SetValidator( wxGenericValidator(& GetWizard()->m_useTemplate) );
    m_projectTemplateCtrl->SetValidator( wxGenericValidator(& GetWizard()->m_templateFilename) );
    m_userNameCtrl->SetValidator( wxGenericValidator(& GetWizard()->m_userName) );
    m_copyrightCtrl->SetValidator( wxGenericValidator(& GetWizard()->m_copyright) );
////@end wbNewProjectInitialDetailsPage content construction

    if (wbHasSmallScreen())
    {
        GetSizer()->Show(m_initialDetailsExtraMsg, false);
    }
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectInitialDetailsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectInitialDetailsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectInitialDetailsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectInitialDetailsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectInitialDetailsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectInitialDetailsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectInitialDetailsPage icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEWPROJECT_WIZARD_PROJECT_BROWSE
 */

void wbNewProjectInitialDetailsPage::OnNewprojectWizardProjectBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString dir = m_projectFolderCtrl->GetValue();

    wxDirDialog dialog(GetParent(),
                _("Choose a folder for your new project"),
                dir,
                wxDD_DEFAULT_STYLE);

    if (dialog.ShowModal() == wxID_OK)
    {
        dir = dialog.GetPath();

        m_projectFolderCtrl->SetValue(dir);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE
 */

void wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateBrowseClick( wxCommandEvent& event )
{
    wxString filename = m_projectTemplateCtrl->GetValue();
    wxString dir;
    if (wxDirExists(filename) || (!filename.IsEmpty() && filename.Last() == wxFILE_SEP_PATH))
    {
        dir = filename;
        filename = wxEmptyString;
    }
    else
    {
        dir = wxPathOnly(filename);
        filename = wxFileNameFromPath(filename);
    }


    wxString filter = wxT("PJD file (*.pjd)|*.pjd");

    wxFileDialog dialog(GetParent(),
                _("Choose a DialogBlocks template filename"),
                dir,
                filename,
                filter,
                wxFD_OPEN);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        m_projectTemplateCtrl->SetValue(filename);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME
 */

void wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateFilenameUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* checkBox = (wxCheckBox*) FindWindow(ID_NEWPROJECT_WIZARD_USE_TEMPLATE);
	event.Enable(checkBox->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE
 */

void wbNewProjectInitialDetailsPage::OnNewprojectWizardTemplateBrowseUpdate( wxUpdateUIEvent& event )
{
    wxCheckBox* checkBox = (wxCheckBox*) FindWindow(ID_NEWPROJECT_WIZARD_USE_TEMPLATE);
	event.Enable(checkBox->GetValue());
}

#if 0

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEWPROJECT_WIZARD_PROJECT_BROWSE
 */

void wbNewProjectInitialDetailsPage::OnButtonClick( wxCommandEvent& event )
{
    wxComboBox* filenameCtrl = wxDynamicCast(FindWindow(ID_NEWPROJECT_WIZARD_PROJECT_FILENAME), wxComboBox);
    wxString filename = filenameCtrl->GetValue();
    wxString dir;
    if (wxDirExists(filename))
    {
        dir = filename;
        filename = wxEmptyString;
    }
    else
    {
        dir = wxPathOnly(filename);
        filename = wxFileNameFromPath(filename);
    }


    wxString filter = wxT("PJD file (*.pjd)|*.pjd");

    wxFileDialog dialog(GetParent(),
                _("Choose a DialogBlocks project filename"),
                dir,
                filename,
                filter,
                wxFD_SAVE);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        filenameCtrl->SetValue(filename);
    }
}

#endif


/*!
 * wxEVT_WIZARD_PAGE_CHANGING event handler for ID_NEWPROJECT_WIZARD_INITIAL_DETAILS
 */

void wbNewProjectInitialDetailsPage::OnNewprojectWizardInitialDetailsPageChanging( wxWizardEvent& event )
{
    if (event.GetDirection())
    {
        if (GetWizard()->m_projectFilename.IsEmpty())
        {
            wxMessageBox(_("Please enter a project name."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
            event.Veto();
            return;
        }

        if (GetWizard()->m_projectFolder.IsEmpty())
        {
            wxMessageBox(_("Please enter a project folder."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
            event.Veto();
            return;
        }

        wxString fullFilename = wbStripTrailingSeparator(GetWizard()->m_projectFolder) + wxFILE_SEP_PATH + GetWizard()->m_projectFilename;

        if (wbGetExtension(fullFilename) == wxEmptyString)
        {
            FileUtilities::StripExtension(fullFilename);
            fullFilename += wxT(".pjd");
        }

        if (!wxIsAbsolutePath(fullFilename))
        {
            wxMessageBox(_("Please enter an absolute filename."), _("New Project Wizard"), wxOK|wxICON_INFORMATION);
            event.Veto();
            return;
        }

        if (wxFileExists(fullFilename))
        {
            int ans = wxMessageBox(_("This filename exists. OK to overwrite?"), _("New Project Wizard"), wxYES_NO|wxICON_QUESTION);
            if (ans == wxNO)
            {
                event.Veto();
                return;
            }
        }

        if (wxDirExists(GetWizard()->m_projectFilename))
        {
            wxMessageBox(_("Sorry, this is a directory name. Please enter a filename in an existing directory."), _("New Project Wizard"), wxOK|wxICON_INFORMATION);
            event.Veto();
            return;
        }

                //wxComboBox* filenameCtrl = wxDynamicCast(FindWindow(ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME), wxComboBox);
		wxCheckBox* useTemplateCtrl = wxDynamicCast(FindWindow(ID_NEWPROJECT_WIZARD_USE_TEMPLATE), wxCheckBox);
		if (useTemplateCtrl->GetValue())
		{
			if (GetWizard()->m_templateFilename.IsEmpty())
			{
				wxMessageBox(_("Please enter a template filename."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
				event.Veto();
				return;
			}
			if (!wxFileExists(GetWizard()->m_templateFilename))
			{
				wxMessageBox(_("The specified template file does not exist."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
				event.Veto();
				return;
			}
		}		

        wxString dir = GetWizard()->m_projectFolder;
        if (!wxDirExists(dir))
        {
            int ans = wxMessageBox(_("The folder does not exist. OK to create it?"), _("New Project Wizard"), wxYES_NO|wxICON_QUESTION);
            if (ans == wxNO)
            {
                event.Veto();
                return;
            }
            wxMkdir(dir);
            if (!wxDirExists(dir))
            {
                wxMessageBox(_("Sorry, folder creation failed."), _("New Project Wizard"), wxOK|wxICON_INFORMATION);
                event.Veto();
                return;
            }
        }
    }
    wbNewProjectWizard* wizard = GetWizard();
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    wxString projectName = wizard->m_projectFilename;
    FileUtilities::StripExtension(projectName);

    dialogModule->GetSuggestedAppObjectNames(projectName, wizard->m_appClassName, wizard->m_appClassImplementation, wizard->m_appClassHeader);
}


/*!
 * wbNewProjectWizardXRCPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizardXRCPage, wxWizardPageSimple )

/*!
 * wbNewProjectWizardXRCPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizardXRCPage, wxWizardPageSimple )

////@begin wbNewProjectWizardXRCPage event table entries
////@end wbNewProjectWizardXRCPage event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectWizardXRCPage constructors
 */

wbNewProjectWizardXRCPage::wbNewProjectWizardXRCPage( )
{
}

wbNewProjectWizardXRCPage::wbNewProjectWizardXRCPage( wxWizard* parent )
{
    Create( parent );
}

/*!
 * wbNewProjectWizardXRCPage creator
 */

bool wbNewProjectWizardXRCPage::Create( wxWizard* parent )
{
////@begin wbNewProjectWizardXRCPage member initialisation
////@end wbNewProjectWizardXRCPage member initialisation

////@begin wbNewProjectWizardXRCPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectWizardXRCPage creation
    return TRUE;
}

/*!
 * Control creation for wbNewProjectWizardXRCPage
 */

void wbNewProjectWizardXRCPage::CreateControls()
{    
////@begin wbNewProjectWizardXRCPage content construction
    wbNewProjectWizardXRCPage* itemWizardPageSimple21 = this;

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple21->SetSizer(itemBoxSizer22);

    wxStaticText* itemStaticText23 = new wxStaticText( itemWizardPageSimple21, wxID_STATIC, _("You can choose to generate pure C++ code, or C++ code that uses the XRC system, placing layouts in a dynamically loadable file. Some DialogBlocks features are not supported by XRC. Or, if you're not using C++ at all, you can choose to generate XRC only, and DialogBlocks will keep irrelevant information to a minimum.\n\nYou can change this option later from Settings."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText23->Wrap(350);
    itemBoxSizer22->Add(itemStaticText23, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer22->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer25, 0, wxGROW, 5);

    wxStaticText* itemStaticText26 = new wxStaticText( itemWizardPageSimple21, wxID_STATIC, _("&Mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer25->Add(itemStaticText26, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString itemChoice27Strings;
    itemChoice27Strings.Add(_("Generate for C++"));
    itemChoice27Strings.Add(_("Generate C++ for XRC"));
    itemChoice27Strings.Add(_("Generate XRC only"));
    wxChoice* itemChoice27 = new wxChoice( itemWizardPageSimple21, ID_NEWPROJECT_WIZARD_WORKING_MODE, wxDefaultPosition, wxDefaultSize, itemChoice27Strings, 0 );
    itemChoice27->SetStringSelection(_("Generate for C++"));
    itemChoice27->SetHelpText(_("Choose a generation mode."));
    if (wbNewProjectWizardXRCPage::ShowToolTips())
        itemChoice27->SetToolTip(_("Choose a generation mode."));
    itemBoxSizer25->Add(itemChoice27, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer22->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText29 = new wxStaticText( itemWizardPageSimple21, wxID_STATIC, _("Choose a filename to contain the XRC definitions for all windows in\nthe project. Leave this blank if you're not using XRC."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText29, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer22->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText31 = new wxStaticText( itemWizardPageSimple21, wxID_STATIC, _("&Global XRC filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText31, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl32 = new wxTextCtrl( itemWizardPageSimple21, ID_NEWPROJECT_WIZARD_XRC_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl32->SetHelpText(_("Enter the relative or absolute global XRC filename here."));
    if (wbNewProjectWizardXRCPage::ShowToolTips())
        itemTextCtrl32->SetToolTip(_("Enter the relative or absolute global XRC filename here."));
    itemBoxSizer22->Add(itemTextCtrl32, 0, wxGROW|wxALL, 5);

    // Set validators
    itemChoice27->SetValidator( wxGenericValidator(& GetWizard()->m_workingMode) );
    itemTextCtrl32->SetValidator( wxGenericValidator(& GetWizard()->m_xrcFilename) );
////@end wbNewProjectWizardXRCPage content construction
}

/// Get next page
wxWizardPage* wbNewProjectWizardXRCPage::GetNext() const
{
    wbNewProjectWizard* wiz = ((wbNewProjectWizardXRCPage*) this)->GetWizard();
    if ((wiz->m_workingMode+1) == wbWORKING_MODE_XRC)
        return wiz->m_configsPage;
    else
        return wxWizardPageSimple::GetNext();
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizardXRCPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizardXRCPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectWizardXRCPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectWizardXRCPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizardXRCPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizardXRCPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizardXRCPage icon retrieval
}

/*!
 * wbNewProjectWizardAppPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizardAppPage, wxWizardPageSimple )

/*!
 * wbNewProjectWizardAppPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizardAppPage, wxWizardPageSimple )

////@begin wbNewProjectWizardAppPage event table entries
    EVT_WIZARD_PAGE_CHANGING( -1, wbNewProjectWizardAppPage::OnNewprojectWizardAppPagePageChanging )
////@end wbNewProjectWizardAppPage event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectWizardAppPage constructors
 */

wbNewProjectWizardAppPage::wbNewProjectWizardAppPage( )
{
}

wbNewProjectWizardAppPage::wbNewProjectWizardAppPage( wxWizard* parent )
{
    Create( parent );
}

/*!
 * wbNewProjectWizardAppPage creator
 */

bool wbNewProjectWizardAppPage::Create( wxWizard* parent )
{
////@begin wbNewProjectWizardAppPage member initialisation
    m_appExtraMsgCtrl = NULL;
////@end wbNewProjectWizardAppPage member initialisation

////@begin wbNewProjectWizardAppPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectWizardAppPage creation
    return TRUE;
}

/*!
 * Control creation for wbNewProjectWizardAppPage
 */

void wbNewProjectWizardAppPage::CreateControls()
{    
////@begin wbNewProjectWizardAppPage content construction
    wbNewProjectWizardAppPage* itemWizardPageSimple33 = this;

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple33->SetSizer(itemBoxSizer34);

    wxStaticText* itemStaticText35 = new wxStaticText( itemWizardPageSimple33, wxID_STATIC, _("DialogBlocks can generate a skeleton application class, which you'll need for compilation of a wxWidgets application. Clear this option if you already have an application class or wish to write it separately."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText35->Wrap(350);
    itemBoxSizer34->Add(itemStaticText35, 0, wxALIGN_LEFT|wxALL, 5);

    m_appExtraMsgCtrl = new wxStaticText( itemWizardPageSimple33, wxID_STATIC, _("You can always add it later, using Elements | Add Application Class."), wxDefaultPosition, wxDefaultSize, 0 );
    m_appExtraMsgCtrl->Wrap(350);
    itemBoxSizer34->Add(m_appExtraMsgCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer34->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxCheckBox* itemCheckBox38 = new wxCheckBox( itemWizardPageSimple33, ID_NEWPROJECT_WIZARD_GENERATE_APP, _("&Generate application class"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox38->SetValue(true);
    itemCheckBox38->SetHelpText(_("Check to generate a wxApp class."));
    if (wbNewProjectWizardAppPage::ShowToolTips())
        itemCheckBox38->SetToolTip(_("Check to generate a wxApp class."));
    itemBoxSizer34->Add(itemCheckBox38, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer34->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText40 = new wxStaticText( itemWizardPageSimple33, wxID_STATIC, _("&Application class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText40, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl41 = new wxTextCtrl( itemWizardPageSimple33, ID_NEWPROJECT_WIZARD_APPCLASS_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl41->SetHelpText(_("Type the application class name here."));
    if (wbNewProjectWizardAppPage::ShowToolTips())
        itemTextCtrl41->SetToolTip(_("Type the application class name here."));
    itemBoxSizer34->Add(itemTextCtrl41, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText42 = new wxStaticText( itemWizardPageSimple33, wxID_STATIC, _("Application class &header file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText42, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl43 = new wxTextCtrl( itemWizardPageSimple33, ID_NEWPROJECT_WIZARD_APPCLASS_HEADER, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl43->SetHelpText(_("Type the absolute or relative application class header filename here."));
    if (wbNewProjectWizardAppPage::ShowToolTips())
        itemTextCtrl43->SetToolTip(_("Type the absolute or relative application class header filename here."));
    itemBoxSizer34->Add(itemTextCtrl43, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText44 = new wxStaticText( itemWizardPageSimple33, wxID_STATIC, _("Application class &implementation file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText44, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl45 = new wxTextCtrl( itemWizardPageSimple33, ID_NEWPROJECT_WIZARD_APPCLASS_IMPLEMENTATION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl45->SetHelpText(_("Type the absolute or relative application class implementation filename here."));
    if (wbNewProjectWizardAppPage::ShowToolTips())
        itemTextCtrl45->SetToolTip(_("Type the absolute or relative application class implementation filename here."));
    itemBoxSizer34->Add(itemTextCtrl45, 0, wxGROW|wxALL, 5);

    // Set validators
    itemCheckBox38->SetValidator( wxGenericValidator(& GetWizard()->m_generateAppClass) );
    itemTextCtrl41->SetValidator( wxGenericValidator(& GetWizard()->m_appClassName) );
    itemTextCtrl43->SetValidator( wxGenericValidator(& GetWizard()->m_appClassHeader) );
    itemTextCtrl45->SetValidator( wxGenericValidator(& GetWizard()->m_appClassImplementation) );
////@end wbNewProjectWizardAppPage content construction

    if (wbHasSmallScreen())
    {
        GetSizer()->Show(m_appExtraMsgCtrl, false);
    }
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizardAppPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizardAppPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectWizardAppPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectWizardAppPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizardAppPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizardAppPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizardAppPage icon retrieval
}

/*!
 * wxEVT_WIZARD_PAGE_CHANGING event handler for ID_NEWPROJECT_WIZARD_APP_PAGE
 */

void wbNewProjectWizardAppPage::OnNewprojectWizardAppPagePageChanging( wxWizardEvent& event )
{
    if (event.GetDirection())
    {
        if (GetWizard()->m_generateAppClass)
        {
            if (GetWizard()->m_appClassName.IsEmpty())
            {
                wxMessageBox(_("Please enter a class name."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
                event.Veto();
                return;
            }
            if (!wbIsValidClass(GetWizard()->m_appClassName))
            {
                wxMessageBox(_("Please enter a valid C++ class name."), _("New Project Wizard"), wxOK|wxICON_EXCLAMATION);
                event.Veto();
                return;
            }
        }
    }
}

/*!
 * wxEVT_WIZARD_HELP event handler for ID_WIZARD
 */

void wbNewProjectWizard::OnWizardHelp( wxWizardEvent& event )
{
    wxString topic;

    wxWizardPage* page = GetCurrentPage();

    if (page->GetClassInfo() == CLASSINFO(wbNewProjectInitialDetailsPage))
        topic = wxTRANSLATE("Project basics page");
    else if (page->GetClassInfo() == CLASSINFO(wbNewProjectWizardXRCPage))
        topic = wxTRANSLATE("XRC page");
    else if (page->GetClassInfo() == CLASSINFO(wbNewProjectWizardAppPage))
        topic = wxTRANSLATE("Application page");
    else if (page->GetClassInfo() == CLASSINFO(wbNewProjectWizardDetailsPage))
        topic = wxTRANSLATE("Encodings page");
#if wbUSE_CONFIGURATION
    else if (page->GetClassInfo() == CLASSINFO(wbNewProjectWizardConfigsPage))
        topic = wxTRANSLATE("Configuration page");
#endif
#if defined(USE_PALETTE_MODULES)
    else if (m_appKindPage && (page->GetClassInfo() == CLASSINFO(wbNewProjectWizardAppKindPage)))
    {
        topic = wxTRANSLATE("Application kind page");
    }
#endif

    if (!topic.IsEmpty())
        wxGetApp().ShowHelp(topic, this);
}

/*!
 * wbNewProjectWizardConfigsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizardConfigsPage, wxWizardPageSimple )

/*!
 * wbNewProjectWizardConfigsPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizardConfigsPage, wxWizardPageSimple )

////@begin wbNewProjectWizardConfigsPage event table entries
////@end wbNewProjectWizardConfigsPage event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectWizardConfigsPage constructors
 */

wbNewProjectWizardConfigsPage::wbNewProjectWizardConfigsPage( )
{
}

wbNewProjectWizardConfigsPage::wbNewProjectWizardConfigsPage( wxWizard* parent )
{
    Create( parent );
}

/*!
 * wbNewProjectWizardConfigsPage creator
 */

bool wbNewProjectWizardConfigsPage::Create( wxWizard* parent )
{
////@begin wbNewProjectWizardConfigsPage member initialisation
////@end wbNewProjectWizardConfigsPage member initialisation

////@begin wbNewProjectWizardConfigsPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectWizardConfigsPage creation
    return TRUE;
}

/*!
 * Control creation for wbNewProjectWizardConfigsPage
 */

void wbNewProjectWizardConfigsPage::CreateControls()
{    
////@begin wbNewProjectWizardConfigsPage content construction
    wbNewProjectWizardConfigsPage* itemWizardPageSimple46 = this;

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple46->SetSizer(itemBoxSizer47);

    wxStaticText* itemStaticText48 = new wxStaticText( itemWizardPageSimple46, wxID_STATIC, _("To generate makefiles/project files, create configurations. Click 'Standard' for quick configuration addition. You can edit these later from Settings."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText48->Wrap(350);
    itemBoxSizer47->Add(itemStaticText48, 0, wxALIGN_LEFT|wxALL, 5);

    wbConfigurationSettingsPage* itemPanel49 = new wbConfigurationSettingsPage( wbCONFIG_PAGE_STYLE_MINIMAL, GetWizard()->m_tempProject, this );
    itemBoxSizer47->Add(itemPanel49, 1, wxGROW, 5);

////@end wbNewProjectWizardConfigsPage content construction
}

/// Get previous page
wxWizardPage* wbNewProjectWizardConfigsPage::GetPrev() const
{
    wbNewProjectWizard* wiz = ((wbNewProjectWizardXRCPage*) this)->GetWizard();
    if ((wiz->m_workingMode+1) == wbWORKING_MODE_XRC)
        return wiz->m_xrcPage;
    else
        return wxWizardPageSimple::GetPrev();
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizardConfigsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizardConfigsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectWizardConfigsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectWizardConfigsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizardConfigsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizardConfigsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizardConfigsPage icon retrieval
}

/*!
 * wbNewProjectWizardDetailsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizardDetailsPage, wxWizardPageSimple )

/*!
 * wbNewProjectWizardDetailsPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizardDetailsPage, wxWizardPageSimple )

////@begin wbNewProjectWizardDetailsPage event table entries
////@end wbNewProjectWizardDetailsPage event table entries

END_EVENT_TABLE()

/*!
 * wbNewProjectWizardDetailsPage constructors
 */

wbNewProjectWizardDetailsPage::wbNewProjectWizardDetailsPage( )
{
}

wbNewProjectWizardDetailsPage::wbNewProjectWizardDetailsPage( wxWizard* parent )
{
    Create( parent );
}

/*!
 * WizardPage creator
 */

bool wbNewProjectWizardDetailsPage::Create( wxWizard* parent )
{
////@begin wbNewProjectWizardDetailsPage member initialisation
    m_sourceEncodingCombo = NULL;
    m_xrcEncodingCombo = NULL;
    m_projectEncodingCombo = NULL;
////@end wbNewProjectWizardDetailsPage member initialisation

////@begin wbNewProjectWizardDetailsPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectWizardDetailsPage creation
    return true;
}

/*!
 * Control creation for WizardPage
 */

void wbNewProjectWizardDetailsPage::CreateControls()
{    
////@begin wbNewProjectWizardDetailsPage content construction
    wbNewProjectWizardDetailsPage* itemWizardPageSimple58 = this;

    wxBoxSizer* itemBoxSizer59 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple58->SetSizer(itemBoxSizer59);

    wxStaticText* itemStaticText60 = new wxStaticText( itemWizardPageSimple58, ID_NEWPROJECT_WIZARD_DETAILS_PAGE_LABEL, _("Choose a character encoding for your generated C++ source, XRC, and project files.\n\nIf in doubt, just leave the values as they are. You can change them later from the Project page of the Settings dialog."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText60->Wrap(300);
    itemBoxSizer59->Add(itemStaticText60, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer59->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText62 = new wxStaticText( itemWizardPageSimple58, wxID_STATIC, _("&Source encoding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer59->Add(itemStaticText62, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_sourceEncodingComboStrings;
    m_sourceEncodingCombo = new wxComboBox( itemWizardPageSimple58, ID_NEWPROJECT_DETAILS_PAGE_ENCODING_COMBO, wxEmptyString, wxDefaultPosition, wxSize(200, -1), m_sourceEncodingComboStrings, wxCB_READONLY );
    m_sourceEncodingCombo->SetHelpText(_("Choose an encoding for your source files."));
    if (wbNewProjectWizardDetailsPage::ShowToolTips())
        m_sourceEncodingCombo->SetToolTip(_("Choose an encoding for your source files."));
    itemBoxSizer59->Add(m_sourceEncodingCombo, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer59->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText65 = new wxStaticText( itemWizardPageSimple58, wxID_STATIC, _("&XRC encoding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer59->Add(itemStaticText65, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_xrcEncodingComboStrings;
    m_xrcEncodingCombo = new wxComboBox( itemWizardPageSimple58, ID_NEWPROJECT_DETAILS_PAGE_XRC_ENCODING_COMBO, wxEmptyString, wxDefaultPosition, wxSize(200, -1), m_xrcEncodingComboStrings, wxCB_READONLY );
    m_xrcEncodingCombo->SetHelpText(_("Choose an encoding for your XRC files."));
    if (wbNewProjectWizardDetailsPage::ShowToolTips())
        m_xrcEncodingCombo->SetToolTip(_("Choose an encoding for your XRC files."));
    itemBoxSizer59->Add(m_xrcEncodingCombo, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer59->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText68 = new wxStaticText( itemWizardPageSimple58, wxID_STATIC, _("&Project encoding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer59->Add(itemStaticText68, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_projectEncodingComboStrings;
    m_projectEncodingCombo = new wxComboBox( itemWizardPageSimple58, ID_NEWPROJECT_DETAILS_PAGE_PROJECT_ENCODING_COMBOBOX, wxEmptyString, wxDefaultPosition, wxSize(200, -1), m_projectEncodingComboStrings, wxCB_READONLY );
    m_projectEncodingCombo->SetHelpText(_("Choose an encoding for your source files."));
    if (wbNewProjectWizardDetailsPage::ShowToolTips())
        m_projectEncodingCombo->SetToolTip(_("Choose an encoding for your source files."));
    itemBoxSizer59->Add(m_projectEncodingCombo, 0, wxALIGN_LEFT|wxALL, 5);

    // Set validators
    m_sourceEncodingCombo->SetValidator( wxGenericValidator(& GetWizard()->m_sourceEncoding) );
    m_xrcEncodingCombo->SetValidator( wxGenericValidator(& GetWizard()->m_xrcEncoding) );
    m_projectEncodingCombo->SetValidator( wxGenericValidator(& GetWizard()->m_projectEncoding) );
////@end wbNewProjectWizardDetailsPage content construction

    wxArrayString encodings;
    AnthemionUI::GetCharacterSetNames(encodings);
    encodings.Add(wxT("<System>"));

    m_sourceEncodingCombo->Append(encodings);
    m_projectEncodingCombo->Append(encodings);
    m_xrcEncodingCombo->Append(encodings);
}

/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizardDetailsPage::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizardDetailsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectWizardDetailsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectWizardDetailsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizardDetailsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizardDetailsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizardDetailsPage icon retrieval
}

#if wbUSE_PALETTE_MODULES

/*!
 * wbNewProjectWizardAppKindPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbNewProjectWizardAppKindPage, wxWizardPageSimple )


/*!
 * wbNewProjectWizardAppKindPage event table definition
 */

BEGIN_EVENT_TABLE( wbNewProjectWizardAppKindPage, wxWizardPageSimple )

////@begin wbNewProjectWizardAppKindPage event table entries
#if defined(USE_PALETTE_MODULES)
    EVT_COMBOBOX( ID_NEWPROJECT_WIZARD_APP_KIND, wbNewProjectWizardAppKindPage::OnNewprojectWizardAppKindSelected )
#endif

////@end wbNewProjectWizardAppKindPage event table entries

END_EVENT_TABLE()


/*!
 * wbNewProjectWizardAppKindPage constructors
 */

wbNewProjectWizardAppKindPage::wbNewProjectWizardAppKindPage()
{
    Init();
}

wbNewProjectWizardAppKindPage::wbNewProjectWizardAppKindPage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * wbNewProjectWizardPaletteSetPage creator
 */

bool wbNewProjectWizardAppKindPage::Create( wxWizard* parent )
{
////@begin wbNewProjectWizardAppKindPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbNewProjectWizardAppKindPage creation
    return true;
}


/*!
 * wbNewProjectWizardAppKindPage destructor
 */

wbNewProjectWizardAppKindPage::~wbNewProjectWizardAppKindPage()
{
////@begin wbNewProjectWizardAppKindPage destruction
////@end wbNewProjectWizardAppKindPage destruction
}


/*!
 * Member initialisation
 */

void wbNewProjectWizardAppKindPage::Init()
{
    m_ignoreUpdates = false;
////@begin wbNewProjectWizardAppKindPage member initialisation
#if defined(USE_PALETTE_MODULES)
    m_appKindCtrl = NULL;
#endif
#if defined(USE_PALETTE_MODULES)
    m_appKindDescription = NULL;
#endif
////@end wbNewProjectWizardAppKindPage member initialisation
}


/*!
 * Control creation for wbNewProjectWizardPaletteSetPage
 */

void wbNewProjectWizardAppKindPage::CreateControls()
{    
////@begin wbNewProjectWizardAppKindPage content construction
    wbNewProjectWizardAppKindPage* itemWizardPageSimple50 = this;

    wxBoxSizer* itemBoxSizer51 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple50->SetSizer(itemBoxSizer51);

    wxStaticText* itemStaticText52 = new wxStaticText( itemWizardPageSimple50, wxID_STATIC, _("Choose the kind of application you will be creating. This will influence the set of elements that you can create in this project."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText52->Wrap(350);
    itemBoxSizer51->Add(itemStaticText52, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer51->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText54 = new wxStaticText( itemWizardPageSimple50, wxID_STATIC, _("&Application kind:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer51->Add(itemStaticText54, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_appKindCtrlStrings;
    m_appKindCtrl = new wxComboBox( itemWizardPageSimple50, ID_NEWPROJECT_WIZARD_APP_KIND, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_appKindCtrlStrings, wxCB_READONLY );
    itemBoxSizer51->Add(m_appKindCtrl, 0, wxGROW|wxALL, 5);

    itemBoxSizer51->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_appKindDescription = new wxStaticText( itemWizardPageSimple50, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer51->Add(m_appKindDescription, 0, wxALIGN_LEFT|wxALL, 5);

////@end wbNewProjectWizardAppKindPage content construction

    m_ignoreUpdates = true;

    size_t i;
    for (i = 0; i < wxGetApp().GetElementDescriptions().GetToolkitModules().GetCount(); i++)
    {
        wbToolkit* toolkit = wxGetApp().GetElementDescriptions().GetToolkitModule(i);
        if (toolkit)
        {
            m_appKindCtrl->Append(toolkit->GetDisplayName());
        }
    }
    
    SetAppKind(0);
    
    m_ignoreUpdates = false;
}


/*!
 * Should we show tooltips?
 */

bool wbNewProjectWizardAppKindPage::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbNewProjectWizardAppKindPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewProjectWizardAppKindPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewProjectWizardAppKindPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewProjectWizardAppKindPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewProjectWizardAppKindPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewProjectWizardAppKindPage icon retrieval
}

// Sets the palette set
void wbNewProjectWizardAppKindPage::SetAppKind(int i)
{
    m_ignoreUpdates = true;
    m_appKindCtrl->SetSelection(i);
    
    wbToolkit* toolkit = wxGetApp().GetElementDescriptions().GetToolkitModule(i);
    if (toolkit)
    {
        wxString descr = toolkit->GetDescription();
        m_appKindDescription->SetLabel(descr);
        m_appKindDescription->Wrap(320);
        //GetWizard()->SetAppKindName(toolkit->GetAppKind());
    }
    m_ignoreUpdates = false;
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_NEWPROJECT_WIZARD_PALETTE_SET
 */

void wbNewProjectWizardAppKindPage::OnNewprojectWizardAppKindSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    SetAppKind(event.GetSelection());
}

#endif
