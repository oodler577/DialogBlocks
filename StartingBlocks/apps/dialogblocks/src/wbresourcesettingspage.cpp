/////////////////////////////////////////////////////////////////////////////
// Name:        wbresourcesettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/03/04 12:33:08
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"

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
#include "wbresourcesettingspage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbResourceSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbResourceSettingsPage, pmSettingsPage )

/*!
 * wbResourceSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbResourceSettingsPage, pmSettingsPage )

////@begin wbResourceSettingsPage event table entries
    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_STATIC, wbResourceSettingsPage::OnResourceSettingsStaticUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME, wbResourceSettingsPage::OnResourceSettingsResourceClassnameUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME, wbResourceSettingsPage::OnResourceSettingsResourceHeaderFilenameUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME, wbResourceSettingsPage::OnResourceSettingsResourceImplementationFilenameUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES, wbResourceSettingsPage::OnResourceSettingsSeparateResourceFilesUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_CREATE_ARCHIVE, wbResourceSettingsPage::OnResourceSettingsCreateArchiveUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME, wbResourceSettingsPage::OnResourceSettingsArchiveFilenameUpdate )

    EVT_BUTTON( ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE, wbResourceSettingsPage::OnResourceSettingsArchiveBrowseClick )
    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE, wbResourceSettingsPage::OnResourceSettingsArchiveBrowseUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_CREATE_CPP, wbResourceSettingsPage::OnResourceSettingsCreateCppUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_CPP_FILENAME, wbResourceSettingsPage::OnResourceSettingsCppFilenameUpdate )

    EVT_BUTTON( ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE, wbResourceSettingsPage::OnResourceSettingsCppFilenameBrowseClick )
    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE, wbResourceSettingsPage::OnResourceSettingsCppFilenameBrowseUpdate )

    EVT_UPDATE_UI( ID_RESOURCE_SETTINGS_ADD_ALL_IMAGES, wbResourceSettingsPage::OnResourceSettingsAddAllImagesUpdate )

////@end wbResourceSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbResourceSettingsPage constructors
 */

wbResourceSettingsPage::wbResourceSettingsPage( )
{
}

wbResourceSettingsPage::wbResourceSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbResourceSettingsPage creator
 */

bool wbResourceSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_separateXRCFiles = false;
    
////@begin wbResourceSettingsPage member initialisation
    m_archiveSizer = NULL;
    m_CPPXRCSizer = NULL;
    m_addAllImagesCtrl = NULL;
////@end wbResourceSettingsPage member initialisation

//// @begin wbResourceSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbResourceSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbResourceSettingsPage
 */

void wbResourceSettingsPage::CreateControls()
{    
////@begin wbResourceSettingsPage content construction
    wbResourceSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Resources"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Resource generation functions for objects such as menus are stored \nin a special class. This is not relevant for XRC output."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itempmSettingsPage1, ID_RESOURCE_SETTINGS_STATIC, _("Resource &class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl8 = new wxTextCtrl( itempmSettingsPage1, ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl8->SetHelpText(_("Enter the class name used to aggregate functions returning menus and other resources."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemTextCtrl8->SetToolTip(_("Enter the class name used to aggregate functions returning menus and other resources."));
    itemStaticBoxSizer4->Add(itemTextCtrl8, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itempmSettingsPage1, ID_RESOURCE_SETTINGS_STATIC, _("Resource header &filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl10 = new wxTextCtrl( itempmSettingsPage1, ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl10->SetHelpText(_("Enter the header filename for storing menus and other resources."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemTextCtrl10->SetToolTip(_("Enter the header filename for storing menus and other resources."));
    itemStaticBoxSizer4->Add(itemTextCtrl10, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itempmSettingsPage1, ID_RESOURCE_SETTINGS_STATIC, _("Resource &implementation filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl12 = new wxTextCtrl( itempmSettingsPage1, ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl12->SetHelpText(_("Enter the implementation filename for storing resources such as menus."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemTextCtrl12->SetToolTip(_("Enter the implementation filename for storing resources such as menus."));
    itemStaticBoxSizer4->Add(itemTextCtrl12, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    m_archiveSizer = new wxBoxSizer(wxVERTICAL);
    itemStaticBoxSizer4->Add(m_archiveSizer, 0, wxGROW, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("The following settings tell DialogBlocks how XRC and image files will be\npackaged for use by the application."), wxDefaultPosition, wxDefaultSize, 0 );
    m_archiveSizer->Add(itemStaticText15, 0, wxALIGN_LEFT|wxALL, 5);

    m_archiveSizer->Add(5, 8, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxRadioButton* itemRadioButton17 = new wxRadioButton( itempmSettingsPage1, ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES, _("Use &separate XRC and image files"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton17->SetValue(true);
    itemRadioButton17->SetHelpText(_("Select to simply use separate XRC and image files."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemRadioButton17->SetToolTip(_("Select to simply use separate XRC and image files."));
    m_archiveSizer->Add(itemRadioButton17, 0, wxALIGN_LEFT|wxALL, 5);

    wxRadioButton* itemRadioButton18 = new wxRadioButton( itempmSettingsPage1, ID_RESOURCE_SETTINGS_CREATE_ARCHIVE, _("Create a &zip archive:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton18->SetValue(false);
    itemRadioButton18->SetHelpText(_("Select to create a zip archive containing the resources."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemRadioButton18->SetToolTip(_("Select to create a zip archive containing the resources."));
    m_archiveSizer->Add(itemRadioButton18, 0, wxALIGN_LEFT|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    m_archiveSizer->Add(itemBoxSizer19, 1, wxGROW, 5);

    wxTextCtrl* itemTextCtrl20 = new wxTextCtrl( itempmSettingsPage1, ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl20->SetHelpText(_("A name for the zip file."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemTextCtrl20->SetToolTip(_("A name for the zip file."));
    itemBoxSizer19->Add(itemTextCtrl20, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itempmSettingsPage1, ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Click to browse for an archive filename."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemButton21->SetToolTip(_("Click to browse for an archive filename."));
    itemBoxSizer19->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxRadioButton* itemRadioButton22 = new wxRadioButton( itempmSettingsPage1, ID_RESOURCE_SETTINGS_CREATE_CPP, _("Generate &C++ file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton22->SetValue(false);
    itemRadioButton22->SetHelpText(_("Select to create a C++ file containing the resources."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemRadioButton22->SetToolTip(_("Select to create a C++ file containing the resources."));
    m_archiveSizer->Add(itemRadioButton22, 0, wxALIGN_LEFT|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_CPPXRCSizer = new wxBoxSizer(wxHORIZONTAL);
    m_archiveSizer->Add(m_CPPXRCSizer, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl24 = new wxTextCtrl( itempmSettingsPage1, ID_RESOURCE_SETTINGS_CPP_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl24->SetHelpText(_("A name for the generated C++ resource file."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemTextCtrl24->SetToolTip(_("A name for the generated C++ resource file."));
    m_CPPXRCSizer->Add(itemTextCtrl24, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton25 = new wxButton( itempmSettingsPage1, ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Click to browse for a C++ filename."));
    if (wbResourceSettingsPage::ShowToolTips())
        itemButton25->SetToolTip(_("Click to browse for a C++ filename."));
    m_CPPXRCSizer->Add(itemButton25, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_archiveSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxHORIZONTAL);
    m_archiveSizer->Add(itemBoxSizer27, 0, wxGROW, 5);

    itemBoxSizer27->Add(20, 5, 0, wxALIGN_CENTER_VERTICAL, 5);

    m_addAllImagesCtrl = new wxCheckBox( itempmSettingsPage1, ID_RESOURCE_SETTINGS_ADD_ALL_IMAGES, _("Add all &images"), wxDefaultPosition, wxDefaultSize, 0 );
    m_addAllImagesCtrl->SetValue(false);
    m_addAllImagesCtrl->SetHelpText(_("Check to add all images and not just those that are used."));
    if (wbResourceSettingsPage::ShowToolTips())
        m_addAllImagesCtrl->SetToolTip(_("Check to add all images and not just those that are used."));
    itemBoxSizer27->Add(m_addAllImagesCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

////@end wbResourceSettingsPage content construction

    wbDialogModuleClientData* clientData = NULL;
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);

    if (clientData)
    {
        wxTextCtrl* classCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME);
        wxTextCtrl* headerCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME);
        wxTextCtrl* implCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME);

        classCtrl->SetValidator(wxGenericValidator(& clientData->m_resourceClassName));
        headerCtrl->SetValidator(wxGenericValidator(& clientData->m_resourceHeader));
        implCtrl->SetValidator(wxGenericValidator(& clientData->m_resourceImplementation));        
        
        // Archive settings
        
        wxTextCtrl* archiveCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME);
        wxTextCtrl* xrcCPPCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_CPP_FILENAME);

        wxRadioButton* separateXRCFiles = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES);
        wxRadioButton* createArchiveCtrl = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_ARCHIVE);
        wxRadioButton* createXRCCPP = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_CPP);
        wxButton* xrcCPPButton = (wxButton*) FindWindow(ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE);

        // Default is to not use a zip or generate C++ from XRC resources
        if (!clientData->m_useResourceArchive && !clientData->m_useResourceCPP)
            m_separateXRCFiles = true;

        separateXRCFiles->SetValidator(wxGenericValidator(& m_separateXRCFiles));
        createArchiveCtrl->SetValidator(wxGenericValidator(& clientData->m_useResourceArchive));
        createXRCCPP->SetValidator(wxGenericValidator(& clientData->m_useResourceCPP));

        archiveCtrl->SetValidator(wxGenericValidator(& clientData->m_resourceArchive));
        xrcCPPCtrl->SetValidator(wxGenericValidator(& clientData->m_resourceCPP));
        
        m_addAllImagesCtrl->SetValidator(wxGenericValidator(& clientData->m_archiveAllImageFiles));

        if (!wxGetApp().GetShareware().IsFeatureAvailable(wbFEATURE_CPP_XRC))
        {
            // Doesn't work
            // m_flexGridSizer->Show(m_CPPXRCSizer, false);
            m_CPPXRCSizer->Detach(createXRCCPP);
            m_CPPXRCSizer->Detach(xrcCPPCtrl);
            m_CPPXRCSizer->Detach(xrcCPPButton);
            
            m_archiveSizer->Remove(m_CPPXRCSizer);
            createXRCCPP->Destroy();
            xrcCPPCtrl->Destroy();
            xrcCPPButton->Destroy();

            if (clientData->m_useResourceCPP)
            {
                clientData->m_useResourceCPP = false;
                m_separateXRCFiles = true;
            }
        }        
    }
}

/*!
 * Should we show tooltips?
 */

bool wbResourceSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbResourceSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbResourceSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbResourceSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbResourceSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbResourceSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbResourceSettingsPage icon retrieval
}

wbDialogModuleClientData* wbResourceSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_STATIC
 */

void wbResourceSettingsPage::OnResourceSettingsStaticUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME
 */

void wbResourceSettingsPage::OnResourceSettingsResourceClassnameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME
 */

void wbResourceSettingsPage::OnResourceSettingsResourceHeaderFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME
 */

void wbResourceSettingsPage::OnResourceSettingsResourceImplementationFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES
 */

void wbResourceSettingsPage::OnResourceSettingsSeparateResourceFilesUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CREATE_ARCHIVE
 */

void wbResourceSettingsPage::OnResourceSettingsCreateArchiveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME
 */

void wbResourceSettingsPage::OnResourceSettingsArchiveFilenameUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* createArchiveCtrl = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_ARCHIVE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && createArchiveCtrl->GetValue());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE
 */

void wbResourceSettingsPage::OnResourceSettingsArchiveBrowseClick( wxCommandEvent& event )
{
    wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!clientData)
        return;

    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME);

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    // Need to translate from relative to absolute path
    if (!filename.IsEmpty())
    {
        if (!wxIsAbsolutePath(filename))
        {
            if (project)
            {
                filename = project->GetProjectFolder() + wxFILE_SEP_PATH + filename;
                wxFileName fn(filename);
                fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
                filename = fn.GetFullPath();
            }
        }
        file = wxFileNameFromPath(filename);
        path = wxPathOnly(filename);
    }

    wxString filter = wxT("Zip file (*.zip)|*.zip|All files (*.*)|*.*");

    wxFileDialog dialog(GetParent(),
                _("Choose a zip archive filename"),
                path,
                file,
                filter,
                wxFD_SAVE);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        if (project)
        {
            // wxFileName::MakeRelativeTo doesn't seem to work properly,
            // so do it ourselves.
            if (filename.Mid(0, project->GetProjectFolder().Length()) == project->GetProjectFolder())
                filename = filename.Mid(project->GetProjectFolder().Length() + 1);
        }

        textCtrl->SetValue(filename);
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE
 */

void wbResourceSettingsPage::OnResourceSettingsArchiveBrowseUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* createArchiveCtrl = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_ARCHIVE);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && createArchiveCtrl->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CREATE_CPP
 */

void wbResourceSettingsPage::OnResourceSettingsCreateCppUpdate( wxUpdateUIEvent& event )
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME
 */

void wbResourceSettingsPage::OnResourceSettingsCppFilenameUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* generateCPPCtrl = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_CPP);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCPPCtrl->GetValue());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE
 */

void wbResourceSettingsPage::OnResourceSettingsCppFilenameBrowseClick( wxCommandEvent& event )
{
    wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!clientData)
        return;

    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_RESOURCE_SETTINGS_CPP_FILENAME);

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    // Need to translate from relative to absolute path
    if (!filename.IsEmpty())
    {
        if (!wxIsAbsolutePath(filename))
        {
            if (project)
            {
                filename = project->GetProjectFolder() + wxFILE_SEP_PATH + filename;
                wxFileName fn(filename);
                fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
                filename = fn.GetFullPath();
            }
        }
        file = wxFileNameFromPath(filename);
        path = wxPathOnly(filename);
    }

    wxString filter = wxT("C++ file (*.cpp)|*.cpp|All files (*.*)|*.*");

    wxFileDialog dialog(GetParent(),
                _("Choose a C++ filename"),
                path,
                file,
                filter,
                wxFD_SAVE);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        if (project)
        {
            // wxFileName::MakeRelativeTo doesn't seem to work properly,
            // so do it ourselves.
            if (filename.Mid(0, project->GetProjectFolder().Length()) == project->GetProjectFolder())
                filename = filename.Mid(project->GetProjectFolder().Length() + 1);
        }

        textCtrl->SetValue(filename);
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE
 */

void wbResourceSettingsPage::OnResourceSettingsCppFilenameBrowseUpdate( wxUpdateUIEvent& event )
{
    wxRadioButton* generateCPPCtrl = (wxRadioButton*) FindWindow(ID_RESOURCE_SETTINGS_CREATE_CPP);
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL && generateCPPCtrl->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ADD_ALL_IMAGES
 */

void wbResourceSettingsPage::OnResourceSettingsAddAllImagesUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

void wbResourceSettingsPage::OnUpdateIfProjectPresent(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(selProject != NULL);
}

