/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedlocationspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:18:45
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"
#include "guide/valconfig.h"

////@begin includes
////@end includes

#include "wbgettingstartedlocationspage.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizardFrameworkLocationDetailsPage, wxWizardPageSimple )

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizardFrameworkLocationDetailsPage, wxWizardPageSimple )

////@begin wbGettingStartedWizardFrameworkLocationDetailsPage event table entries
    EVT_WIZARD_PAGE_CHANGING( -1, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedwizardWxdetailsPageChanging )
    EVT_UPDATE_UI( ID_GETTINGSTARTED_WXWIN_LOCATION, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationUpdate )
    EVT_BUTTON( ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationBrowseClick )
    EVT_UPDATE_UI( ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationBrowseUpdate )
    EVT_UPDATE_UI( ID_GETTINGSTARTED_WXCONFIG_LOCATION_CHECKBOX, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationCheckboxUpdate )
    EVT_UPDATE_UI( ID_GETTINGSTARTED_WXCONFIG_LOCATION, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationUpdate )
    EVT_BUTTON( ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationBrowseClick )
    EVT_UPDATE_UI( ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE, wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationBrowseUpdate )
////@end wbGettingStartedWizardFrameworkLocationDetailsPage event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage constructors
 */

wbGettingStartedWizardFrameworkLocationDetailsPage::wbGettingStartedWizardFrameworkLocationDetailsPage()
{
    Init();
}

wbGettingStartedWizardFrameworkLocationDetailsPage::wbGettingStartedWizardFrameworkLocationDetailsPage( wxWizard* parent )
{
    Init();
    Create( parent );
}

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage creator
 */

bool wbGettingStartedWizardFrameworkLocationDetailsPage::Create( wxWizard* parent )
{
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbGettingStartedWizardFrameworkLocationDetailsPage creation
    return true;
}

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage destructor
 */

wbGettingStartedWizardFrameworkLocationDetailsPage::~wbGettingStartedWizardFrameworkLocationDetailsPage()
{
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage destruction
////@end wbGettingStartedWizardFrameworkLocationDetailsPage destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::Init()
{
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage member initialisation
    m_specificLocation = true;
    m_useNone = false;
    m_useWxConfig = false;
    m_parentSizer = NULL;
    m_infoCtrl1 = NULL;
    m_specificLocationRadio = NULL;
    m_infoParentSizer2 = NULL;
    m_infoCtrl2 = NULL;
    m_toolkitRootTextCtrl = NULL;
    m_wxConfigRadio = NULL;
    m_infoParentSizer3 = NULL;
    m_infoCtrl3 = NULL;
    m_useSpecificConfigCheckBox = NULL;
    m_wxConfigTextCtrl = NULL;
    m_noLocationRadio = NULL;
////@end wbGettingStartedWizardFrameworkLocationDetailsPage member initialisation
}

/*!
 * Control creation for wbGettingStartedWizardFrameworkLocationDetailsPage
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::CreateControls()
{
    wxConfigBase* c = pmGetProjectManager().GetConfig();
    
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage content construction
    wbGettingStartedWizardFrameworkLocationDetailsPage* itemWizardPageSimple1 = this;

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple1->SetSizer(m_parentSizer);

    wxStaticText* itemStaticText3 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("wxWidgets Location"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText3->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_parentSizer->Add(itemStaticText3, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("This is needed if you want DialogBlocks to generate makefiles and project files, for\ncompiling within DialogBlocks or externally."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    m_infoCtrl1 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("It's recommended that you download the full wxWidgets source distribution\nand allow DialogBlocks to compile wxWidgets (when you have created a\nproject) for more effective debugging."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(m_infoCtrl1, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("Where is wxWidgets located on your system?"), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(itemStaticText6, 0, wxALIGN_LEFT|wxALL, 5);

    m_parentSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer8, 0, wxGROW, 5);

    itemBoxSizer8->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer10, 1, wxGROW|wxALL, 5);

    m_specificLocationRadio = new wxRadioButton( itemWizardPageSimple1, ID_GETTINGSTARTED_SPECIFIC_LOCATION_RADIO, _("At a specific location"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_specificLocationRadio->SetValue(false);
    itemBoxSizer10->Add(m_specificLocationRadio, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer10->Add(itemBoxSizer12, 0, wxGROW, 5);

    itemBoxSizer12->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_infoParentSizer2 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer12->Add(m_infoParentSizer2, 1, wxALIGN_CENTER_VERTICAL, 5);

    m_infoCtrl2 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("This is recommended on all systems if you have full wxWidgets\nsource available. DialogBlocks can compile wxWidgets for you."), wxDefaultPosition, wxDefaultSize, 0 );
    m_infoParentSizer2->Add(m_infoCtrl2, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText16 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("Enter the root of your wxWidgets distribution:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_infoParentSizer2->Add(itemStaticText16, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    m_infoParentSizer2->Add(itemBoxSizer17, 0, wxGROW, 5);

    m_toolkitRootTextCtrl = new wxTextCtrl( itemWizardPageSimple1, ID_GETTINGSTARTED_WXWIN_LOCATION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(m_toolkitRootTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton19 = new wxButton( itemWizardPageSimple1, ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer20, 0, wxGROW, 5);

    itemBoxSizer20->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer20->Add(itemBoxSizer22, 1, wxGROW|wxALL, 5);

    m_wxConfigRadio = new wxRadioButton( itemWizardPageSimple1, ID_GETTINGSTARTED_WXCONFIG_LOCATION_RADIO, _("At a location determined by invoking wx-config (usually Unix only)"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wxConfigRadio->SetValue(false);
    itemBoxSizer22->Add(m_wxConfigRadio, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer24, 0, wxGROW, 5);

    itemBoxSizer24->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_infoParentSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer24->Add(m_infoParentSizer3, 1, wxALIGN_CENTER_VERTICAL, 5);

    m_infoCtrl3 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("These settings affect the \"Use installed wxWidgets\" and\n\"Command for wx-config\" configuration properties in new configurations.\nYou can modify them individually later."), wxDefaultPosition, wxDefaultSize, 0 );
    m_infoParentSizer3->Add(m_infoCtrl3, 0, wxGROW|wxALL, 5);

    m_useSpecificConfigCheckBox = new wxCheckBox( itemWizardPageSimple1, ID_GETTINGSTARTED_WXCONFIG_LOCATION_CHECKBOX, _("Use a specified path for invoking wx-config, e.g. /usr/bin/wx-config"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useSpecificConfigCheckBox->SetValue(false);
    m_infoParentSizer3->Add(m_useSpecificConfigCheckBox, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxHORIZONTAL);
    m_infoParentSizer3->Add(itemBoxSizer29, 0, wxGROW, 5);

    m_wxConfigTextCtrl = new wxTextCtrl( itemWizardPageSimple1, ID_GETTINGSTARTED_WXCONFIG_LOCATION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(m_wxConfigTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton31 = new wxButton( itemWizardPageSimple1, ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(itemButton31, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer32, 0, wxGROW, 5);

    itemBoxSizer32->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer32->Add(itemBoxSizer34, 1, wxGROW|wxALL, 5);

    m_noLocationRadio = new wxRadioButton( itemWizardPageSimple1, ID_GETTINGSTARTED_NO_LOCATION_RADIO, _("None of the above, I'll set the location later"), wxDefaultPosition, wxDefaultSize, 0 );
    m_noLocationRadio->SetValue(false);
    itemBoxSizer34->Add(m_noLocationRadio, 0, wxALIGN_LEFT|wxALL, 5);

    // Set validators
    m_specificLocationRadio->SetValidator( wxGenericValidator(& m_specificLocation) );
    m_toolkitRootTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("WXWIN"))) );
    m_wxConfigRadio->SetValidator( wxGenericValidator(& m_useWxConfig) );
    m_useSpecificConfigCheckBox->SetValidator( wxConfigValidator(wxT("General/UseWxConfigLocation"), wxVAL_BOOL, c) );
    m_wxConfigTextCtrl->SetValidator( wxConfigValidator(wxT("General/WxConfigLocation"), wxVAL_STRING, c) );
    m_noLocationRadio->SetValidator( wxGenericValidator(& m_useNone) );
////@end wbGettingStartedWizardFrameworkLocationDetailsPage content construction

    if (wbHasSmallScreen())
    {
        m_parentSizer->Show(m_infoCtrl1, false);
        m_infoParentSizer2->Show(m_infoCtrl2, false);
        m_infoParentSizer3->Show(m_infoCtrl3, false);
    }
}

/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizardFrameworkLocationDetailsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/// Data transfer
bool wbGettingStartedWizardFrameworkLocationDetailsPage::TransferDataToWindow()
{
    int locationMode = pmGetProjectManager().GetConfigValueLong(wxT("General/FrameworkLocationMethod"));

    m_specificLocation = (locationMode == 0);
    m_useWxConfig = (locationMode == 1);
    m_useNone = (locationMode == 2);

#ifdef __WXMSW__
    // If the last version was zero, it means we may have installed a new version of wxWidgets or MinGW
    long lastVer = pmGetProjectManager().GetConfigValueLong(_T("General/SetupWizardRunLastVersion"));
    wxString* frameworkPath = wxGetApp().GetPaths().GetPathPtr(wxT("WXWIN"));
    if (frameworkPath->IsEmpty() || lastVer == 0)
        (*frameworkPath) = wbToolDetector::FindWXInstallationDirectory();
#endif

    wxWizardPageSimple::TransferDataToWindow();
    
    return true;
}

bool wbGettingStartedWizardFrameworkLocationDetailsPage::TransferDataFromWindow()
{
    wxWizardPageSimple::TransferDataFromWindow();
    
    int locationMode;
    if (m_specificLocation)
        locationMode = 0;
    else if (m_useWxConfig)
        locationMode = 1;
    else // if (m_useNone)
        locationMode = 2;

    pmGetProjectManager().SetConfigValue(wxT("General/FrameworkLocationMethod"), locationMode);
    
    return true;
}


/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizardFrameworkLocationDetailsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGettingStartedWizardFrameworkLocationDetailsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizardFrameworkLocationDetailsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizardFrameworkLocationDetailsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizardFrameworkLocationDetailsPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXWIN_LOCATION
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_specificLocationRadio->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_CHECKBOX
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationCheckboxUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_wxConfigRadio->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_wxConfigRadio->GetValue() && m_useSpecificConfigCheckBox->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationBrowseUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_specificLocationRadio->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationBrowseUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_wxConfigRadio->GetValue() && m_useSpecificConfigCheckBox->GetValue());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxwinLocationBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString path = m_toolkitRootTextCtrl->GetValue();

    wxString msg = _("Specify the root of your wxWidgets distribution");
    wxDirDialog dialog(GetParent(), msg, path);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_toolkitRootTextCtrl->SetValue(dialog.GetPath());        
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedWxconfigLocationBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString path = m_wxConfigTextCtrl->GetValue();
    wxString folder = wxPathOnly(path);
    wxString filename = wxFileNameFromPath(path);

    wxString msg = _("Specify a full path for wx-config");
    wxFileDialog dialog(GetParent(), msg, path, filename, wxT("*"),
        wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        m_wxConfigTextCtrl->SetValue(dialog.GetPath());        
    }
}

/*!
 * wxEVT_WIZARD_PAGE_CHANGING event handler for ID_GETTINGSTARTEDWIZARD_WXDETAILS
 */

void wbGettingStartedWizardFrameworkLocationDetailsPage::OnGettingstartedwizardWxdetailsPageChanging( wxWizardEvent& event )
{
    if (!event.GetDirection())
        return;

    if (m_specificLocation)
    {
        wxString frameworkLocation = m_toolkitRootTextCtrl->GetValue();
        if (!frameworkLocation.IsEmpty())
        {
            if (!wxDirExists(frameworkLocation))
            {
                if (wxNO == wxMessageBox(_("The specified wxWidgets location does not exist. Continue anyway?"), _("DialogBlocks Setup"), wxYES_NO|wxICON_QUESTION, GetParent()))
                {
                    event.Veto();
                    return;
                }
            }
            
            wxString versionFilename = frameworkLocation + wxT("/include/wx/version.h");
#ifdef __WXMSW__
            versionFilename.Replace(wxT("/"), wxT("\\"));
#endif
            if (!wxFileExists(versionFilename))
            {
                wxString msg;
                msg.Printf(_("The wxWidgets location may be wrong; DialogBlocks was unable to find the file:\n\n%s\n\nContinue anyway?"), versionFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("DialogBlocks Setup"), wxYES_NO|wxICON_QUESTION, GetParent()))
                {
                    event.Veto();
                    return;
                }
            }
        }
    }

    if (m_useWxConfig)
    {
        wxMessageBox(
_("Please note that when using wx-config to determine version and paths, \
you may not be using the latest wxWidgets version, which is why we recommend \
that you use a source version of wxWidgets as found in wxMac-x.y.z.tar.gz or \
wxWidgets-x.y.z.tar.gz, and let DialogBlocks build the source. You also get \
the benefit of better debugging and the ability to tailor your build to your \
requirements (for example ANSI/Unicode, or native/Universal on Mac).\n\n\
If you still want to use a previously installed version of wxWidgets, you can \
see what version you are about to use by running the command wx-config --version.\n\n\
You can press the Back button if you wish to revise your location options.\n\n\
Thanks for listening!"),
        _("A note about wx-config"), wxOK|wxICON_INFORMATION, GetParent());
    }
}


