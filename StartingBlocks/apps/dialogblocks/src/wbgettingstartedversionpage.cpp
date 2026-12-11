/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedversionpage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:19:23
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"
#include "guide/valconfig.h"
#include "wbconfig.h"

////@begin includes
////@end includes

#include "wbgettingstartedversionpage.h"
#include "wbgettingstartedwizard.h"
#include "wbgettingstartedcompilerpage.h"
#include "wbgettingstartedfinalpage.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbGettingStartedWizardFrameworkVersionPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizardFrameworkVersionPage, wxWizardPageSimple )

/*!
 * wbGettingStartedWizardFrameworkVersionPage event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizardFrameworkVersionPage, wxWizardPageSimple )

////@begin wbGettingStartedWizardFrameworkVersionPage event table entries
////@end wbGettingStartedWizardFrameworkVersionPage event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizardFrameworkVersionPage constructors
 */

wbGettingStartedWizardFrameworkVersionPage::wbGettingStartedWizardFrameworkVersionPage()
{
    Init();
}

wbGettingStartedWizardFrameworkVersionPage::wbGettingStartedWizardFrameworkVersionPage( wxWizard* parent )
{
    Init();
    Create( parent );
}

/*!
 * wbGettingStartedWizardFrameworkVersionPage creator
 */

bool wbGettingStartedWizardFrameworkVersionPage::Create( wxWizard* parent )
{
////@begin wbGettingStartedWizardFrameworkVersionPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbGettingStartedWizardFrameworkVersionPage creation
    return true;
}

/*!
 * wbGettingStartedWizardFrameworkVersionPage destructor
 */

wbGettingStartedWizardFrameworkVersionPage::~wbGettingStartedWizardFrameworkVersionPage()
{
////@begin wbGettingStartedWizardFrameworkVersionPage destruction
////@end wbGettingStartedWizardFrameworkVersionPage destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizardFrameworkVersionPage::Init()
{
////@begin wbGettingStartedWizardFrameworkVersionPage member initialisation
    m_wxVersionCtrl = NULL;
////@end wbGettingStartedWizardFrameworkVersionPage member initialisation
}

/*!
 * Control creation for wbGettingStartedWizardFrameworkVersionPage
 */

void wbGettingStartedWizardFrameworkVersionPage::CreateControls()
{    
    wxConfigBase* c = pmGetProjectManager().GetConfig();
    
////@begin wbGettingStartedWizardFrameworkVersionPage content construction
    wbGettingStartedWizardFrameworkVersionPage* itemWizardPageSimple1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple1->SetSizer(itemBoxSizer2);

    wxStaticText* itemStaticText3 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("wxWidgets Version"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText3->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer2->Add(itemStaticText3, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("What version of wxWidgets will you be using most of the time?\n\nYou can set this later in Settings/C++ Generation, per project, and you\ncan also override the project setting per configuration with the\n\"wxWidgets version\" property.\n\nDialogBlocks uses the wxWidgets version in its generated makefiles,\nand also to adapt generated C++ code to small variations between\nversions of wxWidgets, so it's important to set it correctly."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer2->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer6, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("&wxWidgets version:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString m_wxVersionCtrlStrings;
    m_wxVersionCtrl = new wxComboBox( itemWizardPageSimple1, ID_GETTINGSTARTED_WX_VERSION_COMBO, wxEmptyString, wxDefaultPosition, wxSize(100, -1), m_wxVersionCtrlStrings, wxCB_DROPDOWN );
    itemBoxSizer6->Add(m_wxVersionCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    m_wxVersionCtrl->SetValidator( wxConfigValidator(wxT("General/DefaultFrameworkVersion"), wxVAL_STRING, c) );
////@end wbGettingStartedWizardFrameworkVersionPage content construction

    wxArrayString versionCtrlStrings = wbToolDetector::GetWXVersions();

    m_wxVersionCtrl->Freeze();
    m_wxVersionCtrl->Append(versionCtrlStrings);
    m_wxVersionCtrl->Thaw();
}

/// Data transfer
bool wbGettingStartedWizardFrameworkVersionPage::TransferDataToWindow()
{
    wxString location = wxGetApp().GetPaths().GetPath(wxT("WXWIN"));
    wxString version = pmGetProjectManager().GetConfigValueString(wxT("General/DefaultFrameworkVersion"));

    if (!location.IsEmpty())
    {
        wxString versionFilename = location + wxT("/include/wx/version.h");
        if (wxFileExists(versionFilename))
        {
            // Check config version matches actual wxWidgets version
            wbVersionChecker versionChecker(versionFilename);

            if (versionChecker.Ok())
            {
                version = versionChecker.GetVersion();
                pmGetProjectManager().SetConfigValue(wxT("General/DefaultFrameworkVersion"), version);
            }
        }
    }

    return wxWizardPageSimple::TransferDataToWindow();
}

bool wbGettingStartedWizardFrameworkVersionPage::TransferDataFromWindow()
{
    return wxWizardPageSimple::TransferDataFromWindow();
}

/// Get next page
wxWizardPage* wbGettingStartedWizardFrameworkVersionPage::GetNext() const
{
#ifdef __WXMSW__
    return wbGettingStartedWizard::Get()->m_compilerPage;
#else
    return wbGettingStartedWizard::Get()->m_finalPage;
#endif
}


/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizardFrameworkVersionPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizardFrameworkVersionPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGettingStartedWizardFrameworkVersionPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGettingStartedWizardFrameworkVersionPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizardFrameworkVersionPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizardFrameworkVersionPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizardFrameworkVersionPage icon retrieval
}
