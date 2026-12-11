/////////////////////////////////////////////////////////////////////////////
// Name:        wbxrcsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     17/02/2006 12:14:43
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
#include "dialogblocks.h"
#include "wbdocview.h"
#include "wbmodule.h"
#include "wbutils.h"


////@begin includes
////@end includes

#include "wbxrcsettingspage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbXRCCodeGenerationSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbXRCCodeGenerationSettingsPage, pmSettingsPage )

/*!
 * wbXRCCodeGenerationSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbXRCCodeGenerationSettingsPage, pmSettingsPage )

////@begin wbXRCCodeGenerationSettingsPage event table entries
    EVT_UPDATE_UI( ID_XRC_SETTINGS_STATIC, wbXRCCodeGenerationSettingsPage::OnXrcSettingsStaticUpdate )

    EVT_UPDATE_UI( ID_CODE_SETTINGS_WORKING_MODE_PROJECT, wbXRCCodeGenerationSettingsPage::OnCodeSettingsWorkingModeProjectUpdate )

    EVT_UPDATE_UI( ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT_LABEL, wbXRCCodeGenerationSettingsPage::OnCodeSettingsGenerateCppForXrcThisElementLabelUpdate )

    EVT_UPDATE_UI( ID_CODE_SETTINGS_WORKING_MODE_THIS_ELEMENT, wbXRCCodeGenerationSettingsPage::OnCodeSettingsWorkingModeThisElementUpdate )

    EVT_UPDATE_UI( ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC, wbXRCCodeGenerationSettingsPage::OnXrcSettingsAlwaysGenerateXrcUpdate )

    EVT_UPDATE_UI( ID_CODE_SETTINGS_XRC_FILENAME, wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcFilenameUpdate )

    EVT_BUTTON( ID_CODE_SETTINGS_XRC_BROWSE, wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcBrowseClick )
    EVT_UPDATE_UI( ID_CODE_SETTINGS_XRC_BROWSE, wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcBrowseUpdate )

    EVT_UPDATE_UI( ID_CODE_SETTINGS_RESOURCE_PREFIX, wbXRCCodeGenerationSettingsPage::OnCodeSettingsResourcePrefixUpdate )

    EVT_UPDATE_UI( ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH, wbXRCCodeGenerationSettingsPage::OnXrcSettingsRetainRelativePathUpdate )

    EVT_UPDATE_UI( ID_XRC_SETTINGS_GENERATE_ID, wbXRCCodeGenerationSettingsPage::OnXrcSettingsGenerateIdUpdate )

    EVT_UPDATE_UI( ID_XRC_SETTINGS_USE_NAME_PROPERTY, wbXRCCodeGenerationSettingsPage::OnXrcSettingsUseNamePropertyUpdate )

    EVT_UPDATE_UI( ID_XRC_SETTINGS_GENERATE_FOR_XRCED, wbXRCCodeGenerationSettingsPage::OnXrcSettingsGenerateForXrcedUpdate )

////@end wbXRCCodeGenerationSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbXRCCodeGenerationSettingsPage constructors
 */

wbXRCCodeGenerationSettingsPage::wbXRCCodeGenerationSettingsPage( )
{
}

wbXRCCodeGenerationSettingsPage::wbXRCCodeGenerationSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )

{
    Create(parent, id, pos, size, style);
}

/*!
 * wbXRCCodeGenerationSettingsPage creator
 */

bool wbXRCCodeGenerationSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_projectWorkingMode = 0;
    m_elementWorkingMode = 0;

////@begin wbXRCCodeGenerationSettingsPage member initialisation
    m_innerSizer = NULL;
    m_generateForXRCEd = NULL;
////@end wbXRCCodeGenerationSettingsPage member initialisation

//// @begin wbXRCCodeGenerationSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbXRCCodeGenerationSettingsPage creation
    return true;
}

/*!
 * Control creation for wbXRCCodeGenerationSettingsPage
 */

void wbXRCCodeGenerationSettingsPage::CreateControls()
{    
////@begin wbXRCCodeGenerationSettingsPage content construction
    wbXRCCodeGenerationSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("XRC code generation settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 0, wxGROW|wxALL, 5);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemStaticBoxSizer4->Add(m_innerSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Generation mode"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText6, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer7, 0, wxGROW, 5);

    itemBoxSizer7->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer9 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer7->Add(itemFlexGridSizer9, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itempmSettingsPage1, ID_XRC_SETTINGS_STATIC, _("For the &whole project:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText10, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString itemComboBox11Strings;
    itemComboBox11Strings.Add(_("Generate for C++"));
    itemComboBox11Strings.Add(_("Generate C++ for XRC"));
    itemComboBox11Strings.Add(_("Generate XRC only"));
    wxComboBox* itemComboBox11 = new wxComboBox( itempmSettingsPage1, ID_CODE_SETTINGS_WORKING_MODE_PROJECT, _("Generate for C++"), wxDefaultPosition, wxDefaultSize, itemComboBox11Strings, wxCB_READONLY );
    itemComboBox11->SetStringSelection(_("Generate for C++"));
    itemComboBox11->SetHelpText(_("What kind of code to generate for this project."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemComboBox11->SetToolTip(_("What kind of code to generate for this project."));
    itemFlexGridSizer9->Add(itemComboBox11, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itempmSettingsPage1, ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT_LABEL, _("For this &element:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString itemComboBox13Strings;
    itemComboBox13Strings.Add(_("As per global setting"));
    itemComboBox13Strings.Add(_("Generate for C++"));
    itemComboBox13Strings.Add(_("Generate C++ for XRC"));
    itemComboBox13Strings.Add(_("Generate XRC only"));
    wxComboBox* itemComboBox13 = new wxComboBox( itempmSettingsPage1, ID_CODE_SETTINGS_WORKING_MODE_THIS_ELEMENT, _("As per global setting"), wxDefaultPosition, wxDefaultSize, itemComboBox13Strings, wxCB_READONLY );
    itemComboBox13->SetStringSelection(_("As per global setting"));
    itemComboBox13->SetHelpText(_("What kind of code to generate for this element."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemComboBox13->SetToolTip(_("What kind of code to generate for this element."));
    itemFlexGridSizer9->Add(itemComboBox13, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer9->AddGrowableCol(1);

    wxCheckBox* itemCheckBox14 = new wxCheckBox( itempmSettingsPage1, ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC, _("Generate &XRC even for elements with no filename"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox14->SetValue(false);
    itemCheckBox14->SetHelpText(_("Clear to speed up generation if no XRC is required."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemCheckBox14->SetToolTip(_("Clear to speed up generation if no XRC is required."));
    m_innerSizer->Add(itemCheckBox14, 0, wxALIGN_LEFT|wxALL, 5);

    m_innerSizer->Add(5, 8, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText16 = new wxStaticText( itempmSettingsPage1, ID_XRC_SETTINGS_STATIC, _("Global &XRC filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText16, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer17, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl18 = new wxTextCtrl( itempmSettingsPage1, ID_CODE_SETTINGS_XRC_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl18->SetHelpText(_("Enter the class name used to aggregate functions returning menus and other resources."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemTextCtrl18->SetToolTip(_("Enter the class name used to aggregate functions returning menus and other resources."));
    itemBoxSizer17->Add(itemTextCtrl18, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton19 = new wxButton( itempmSettingsPage1, ID_CODE_SETTINGS_XRC_BROWSE, _("Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Click to browse for the XRC filename."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemButton19->SetToolTip(_("Click to browse for the XRC filename."));
    itemBoxSizer17->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText20 = new wxStaticText( itempmSettingsPage1, ID_XRC_SETTINGS_STATIC, _("&Resource file system prefix:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl21 = new wxTextCtrl( itempmSettingsPage1, ID_CODE_SETTINGS_RESOURCE_PREFIX, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl21->SetHelpText(_("Enter the header filename for storing menus and other resources."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemTextCtrl21->SetToolTip(_("Enter the header filename for storing menus and other resources."));
    m_innerSizer->Add(itemTextCtrl21, 0, wxGROW|wxALL, 5);

    m_innerSizer->Add(5, 8, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxCheckBox* itemCheckBox23 = new wxCheckBox( itempmSettingsPage1, ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH, _("&Retain relative paths in referenced resources"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox23->SetValue(false);
    itemCheckBox23->SetHelpText(_("Check to retain relative paths for resources such as images."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemCheckBox23->SetToolTip(_("Check to retain relative paths for resources such as images."));
    m_innerSizer->Add(itemCheckBox23, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox24 = new wxCheckBox( itempmSettingsPage1, ID_XRC_SETTINGS_GENERATE_ID, _("Generate <id> &tag"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox24->SetValue(false);
    itemCheckBox24->SetHelpText(_("Check to write the identifier value for each element."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemCheckBox24->SetToolTip(_("Check to write the identifier value for each element."));
    m_innerSizer->Add(itemCheckBox24, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox25 = new wxCheckBox( itempmSettingsPage1, ID_XRC_SETTINGS_USE_NAME_PROPERTY, _("Use &Name property for name attribute"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox25->SetValue(false);
    itemCheckBox25->SetHelpText(_("Check to use the Name property for the XRC name attribute if present."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        itemCheckBox25->SetToolTip(_("Check to use the Name property for the XRC name attribute if present."));
    m_innerSizer->Add(itemCheckBox25, 0, wxALIGN_LEFT|wxALL, 5);

    m_generateForXRCEd = new wxCheckBox( itempmSettingsPage1, ID_XRC_SETTINGS_GENERATE_FOR_XRCED, _("Generate for XR&Ced"), wxDefaultPosition, wxDefaultSize, 0 );
    m_generateForXRCEd->SetValue(false);
    m_generateForXRCEd->SetHelpText(_("Check to generate XRCed compatible XRC."));
    if (wbXRCCodeGenerationSettingsPage::ShowToolTips())
        m_generateForXRCEd->SetToolTip(_("Check to generate XRCed compatible XRC."));
    m_innerSizer->Add(m_generateForXRCEd, 0, wxALIGN_LEFT|wxALL, 5);

////@end wbXRCCodeGenerationSettingsPage content construction
    // Set validators

    wbDialogDocument* dialogDoc = GetSelectedDialogDocument();

    // These are project-wide settings
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (clientData)
    {
        FindWindow( ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC )->SetValidator(
            wxGenericValidator(& clientData->m_alwaysGenerateXRC));

        wbSetHelpText(this, ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC,
            _("Clear to speed up navigation when XRC generation is not necessary."));

        FindWindow( ID_CODE_SETTINGS_XRC_FILENAME )->SetValidator(
            wxGenericValidator(& clientData->m_xrcFilename));

        wbSetHelpText(this, ID_CODE_SETTINGS_XRC_FILENAME,
            _("The XRC filename for the whole project (optional)."));

        FindWindow( ID_CODE_SETTINGS_WORKING_MODE_PROJECT )->SetValidator(
            wxGenericValidator(& m_projectWorkingMode));

        FindWindow( ID_CODE_SETTINGS_RESOURCE_PREFIX )->SetValidator(
            wxGenericValidator(& clientData->m_resourcePrefix));

        wbSetHelpText(this, ID_CODE_SETTINGS_RESOURCE_PREFIX,
            _("Enter a prefix for bitmap files in XRC files, for example 'memory:'."));

        FindWindow( ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH )->SetValidator(
            wxGenericValidator(& clientData->m_xrcRetainRelativePaths));

        FindWindow( ID_XRC_SETTINGS_GENERATE_ID )->SetValidator(
            wxGenericValidator(& clientData->m_xrcGenerateIdTags));

        FindWindow( ID_XRC_SETTINGS_USE_NAME_PROPERTY )->SetValidator(
            wxGenericValidator(& clientData->m_xrcUseNameProperty));

        FindWindow( ID_XRC_SETTINGS_GENERATE_FOR_XRCED )->SetValidator(
            wxGenericValidator(& clientData->m_generateForXRCEd));

        if (dialogDoc)
        {
            FindWindow( ID_CODE_SETTINGS_WORKING_MODE_THIS_ELEMENT )->SetValidator(
                wxGenericValidator(& m_elementWorkingMode ));
        }
    }

    SetHelpText(_("This dialog allows you to set XRC code generation settings."));
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_STATIC
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsStaticUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_XRC_FILENAME
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcFilenameUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_RESOURCE_PREFIX
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsResourcePrefixUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

/*!
 * Should we show tooltips?
 */

bool wbXRCCodeGenerationSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbXRCCodeGenerationSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbXRCCodeGenerationSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbXRCCodeGenerationSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbXRCCodeGenerationSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbXRCCodeGenerationSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbXRCCodeGenerationSettingsPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT_LABEL
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsGenerateCppForXrcThisElementLabelUpdate( wxUpdateUIEvent& event )
{
    OnCodeSettingsWorkingModeThisElementUpdate(event);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsWorkingModeThisElementUpdate( wxUpdateUIEvent& event )
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);

    event.Enable(selProject != NULL && doc != NULL);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CODE_SETTINGS_XRC_BROWSE
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcBrowseClick( wxCommandEvent& event )
{
    wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!clientData)
        return;

    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_CODE_SETTINGS_XRC_FILENAME );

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

    wxString filter = wxT("XRC file (*.xrc)|*.xrc");

    wxFileDialog dialog(GetParent(),
                _("Choose an XRC export filename"),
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
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_XRC_BROWSE
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsXrcBrowseUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

void wbXRCCodeGenerationSettingsPage::OnUpdateIfProjectPresent(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(selProject != NULL);
}

void wbXRCCodeGenerationSettingsPage::OnUpdateXrcThisElement(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);

    event.Enable(selProject != NULL && doc != NULL);
}

wbDialogModuleClientData* wbXRCCodeGenerationSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}

wbDialogDocument* wbXRCCodeGenerationSettingsPage::GetSelectedDialogDocument()
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    return doc;
}

bool wbXRCCodeGenerationSettingsPage::TransferDataFromWindow()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        project->SetModified(TRUE);

    pmSettingsPage::TransferDataFromWindow();

    wbDialogDocument* dialogDoc = GetSelectedDialogDocument();
    wbDialogModuleClientData* clientData = GetProjectClientData();

    if (clientData)
        clientData->m_workingMode = (wbWorkingModeType) (m_projectWorkingMode + 1);

    if (dialogDoc)
        dialogDoc->SetWorkingMode((wbWorkingModeType) m_elementWorkingMode);

    return true;
}

bool wbXRCCodeGenerationSettingsPage::TransferDataToWindow()
{
    wbDialogDocument* dialogDoc = GetSelectedDialogDocument();
    wbDialogModuleClientData* clientData = GetProjectClientData();

    if (clientData)
    {
        m_projectWorkingMode = (int) (clientData->m_workingMode - 1);
        if (m_projectWorkingMode < 0)
            m_projectWorkingMode = 0;
    }

    if (dialogDoc)
        m_elementWorkingMode = (int) dialogDoc->GetWorkingMode();
    
    pmSettingsPage::TransferDataToWindow();

    return true;
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsRetainRelativePathUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsAlwaysGenerateXrcUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_WORKING_MODE_PROJECT
 */

void wbXRCCodeGenerationSettingsPage::OnCodeSettingsWorkingModeProjectUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_GENERATE_FOR_XRCED
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsGenerateForXrcedUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_GENERATE_ID
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsGenerateIdUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_USE_NAME_PROPERTY
 */

void wbXRCCodeGenerationSettingsPage::OnXrcSettingsUseNamePropertyUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}

