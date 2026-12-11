/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedcompilerpage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:19:58
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbutils.h"
#include "wbconfig.h"
#include "guide/valconfig.h"
#include "wbgettingstartedcompilerpage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbGettingStartedWizardCompilerPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizardCompilerPage, wxWizardPageSimple )

/*!
 * wbGettingStartedWizardCompilerPage event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizardCompilerPage, wxWizardPageSimple )

////@begin wbGettingStartedWizardCompilerPage event table entries
#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_VC_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_COMBOBOX( ID_GETTINGSTARTED_VC_COMPILER_VERSION, wbGettingStartedWizardCompilerPage::OnGettingstartedVcCompilerVersionSelected )
#endif

#if defined(__WXMSW__)
    EVT_COMBOBOX( ID_GETTINGSTARTED_PLATFORM_DIR, wbGettingStartedWizardCompilerPage::OnGettingstartedPlatformDirSelected )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_PLATFORM_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_MSBUILD_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_BC_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__NONE__)
    EVT_BUTTON( ID_GETTINGSTARTED_DM_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__NONE__)
    EVT_BUTTON( ID_GETTINGSTARTED_WATCOM_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_MINGW_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_MSYS_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

#if defined(__WXMSW__)
    EVT_BUTTON( ID_GETTINGSTARTED_CYGWIN_BROWSE, wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick )
#endif

////@end wbGettingStartedWizardCompilerPage event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizardCompilerPage constructors
 */

wbGettingStartedWizardCompilerPage::wbGettingStartedWizardCompilerPage()
{
    Init();
}

wbGettingStartedWizardCompilerPage::wbGettingStartedWizardCompilerPage( wxWizard* parent )
{
    Init();
    Create( parent );
}

/*!
 * wbGettingStartedWizardCompilerPage creator
 */

bool wbGettingStartedWizardCompilerPage::Create( wxWizard* parent )
{
////@begin wbGettingStartedWizardCompilerPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbGettingStartedWizardCompilerPage creation
    return true;
}

/*!
 * wbGettingStartedWizardCompilerPage destructor
 */

wbGettingStartedWizardCompilerPage::~wbGettingStartedWizardCompilerPage()
{
////@begin wbGettingStartedWizardCompilerPage destruction
////@end wbGettingStartedWizardCompilerPage destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizardCompilerPage::Init()
{
    m_disableEvents = false;
    
////@begin wbGettingStartedWizardCompilerPage member initialisation
#if defined(__WXMSW__)
    m_vcTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_vcVersionCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_platformTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_msBuildTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_fullVCVersionCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_fullSDKVersionCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_bccTextCtrl = NULL;
#endif
#if defined(__NONE__)
    m_dmTextCtrl = NULL;
#endif
#if defined(__NONE__)
    m_watcomTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_mingwTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_msysTextCtrl = NULL;
#endif
#if defined(__WXMSW__)
    m_cygwinTextCtrl = NULL;
#endif
////@end wbGettingStartedWizardCompilerPage member initialisation
}

/*!
 * Control creation for wbGettingStartedWizardCompilerPage
 */

void wbGettingStartedWizardCompilerPage::CreateControls()
{
    wxConfigBase* c = pmGetProjectManager().GetConfig();
    
////@begin wbGettingStartedWizardCompilerPage content construction
    wbGettingStartedWizardCompilerPage* itemWizardPageSimple66 = this;

    wxBoxSizer* itemBoxSizer67 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple66->SetSizer(itemBoxSizer67);

    wxStaticText* itemStaticText68 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("Compilers"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText68->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer67->Add(itemStaticText68, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText69 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("If you wish, specify locations for compilers to be used with DialogBlocks. Choose the top-most directory in the compiler installation. For VS 2017+, the path should end with something like Microsoft Visual Studio\\2017\\Community"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText69->Wrap(400);
    itemBoxSizer67->Add(itemStaticText69, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer67->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxFlexGridSizer* itemFlexGridSizer71 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer67->Add(itemFlexGridSizer71, 0, wxGROW, 5);

    wxStaticText* itemStaticText72 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_VC, _("MS Visual C++"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText72, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

    wxBoxSizer* itemBoxSizer73 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer73, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxBoxSizer* itemBoxSizer74 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer73->Add(itemBoxSizer74, 0, wxGROW, 5);

    m_vcTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_VC_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer74->Add(m_vcTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton76 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_VC_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer74->Add(itemButton76, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer77 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer73->Add(itemBoxSizer77, 0, wxGROW, 5);

    wxStaticText* itemStaticText78 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("Compiler version:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer77->Add(itemStaticText78, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString m_vcVersionCtrlStrings;
    m_vcVersionCtrl = new wxComboBox( itemWizardPageSimple66, ID_GETTINGSTARTED_VC_COMPILER_VERSION, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_vcVersionCtrlStrings, wxCB_READONLY );
    itemBoxSizer77->Add(m_vcVersionCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText80 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("Platform SDK (required for some free versions):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer73->Add(itemStaticText80, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer81 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer73->Add(itemBoxSizer81, 0, wxGROW, 5);

    wxArrayString m_platformTextCtrlStrings;
    m_platformTextCtrl = new wxComboBox( itemWizardPageSimple66, ID_GETTINGSTARTED_PLATFORM_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_platformTextCtrlStrings, wxCB_DROPDOWN );
    itemBoxSizer81->Add(m_platformTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton83 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_PLATFORM_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer81->Add(itemButton83, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText84 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("MSBuild.exe path location (VS 2010 and above):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer73->Add(itemStaticText84, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer85 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer73->Add(itemBoxSizer85, 0, wxGROW, 5);

    m_msBuildTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_MSBUILD_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer85->Add(m_msBuildTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton87 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_MSBUILD_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer85->Add(itemButton87, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText88 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("The VC++ command-line tools and SDK version numbers are needed for recent Visual Studio releases. DialogBlocks will try to autodetect them. They can be edited later in Settings/Global Defaults."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText88->Wrap(350);
    itemBoxSizer73->Add(itemStaticText88, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer89 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer73->Add(itemBoxSizer89, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer90 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer89->Add(itemBoxSizer90, 1, wxGROW, 5);

    wxStaticText* itemStaticText91 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("VC++ tools version:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer90->Add(itemStaticText91, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_fullVCVersionCtrlStrings;
    m_fullVCVersionCtrl = new wxComboBox( itemWizardPageSimple66, ID_GETTINGSTARTED_FULL_VC_VERSION, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_fullVCVersionCtrlStrings, wxCB_DROPDOWN );
    m_fullVCVersionCtrl->SetHelpText(_("For example, 14.10.24629"));
    if (wbGettingStartedWizardCompilerPage::ShowToolTips())
        m_fullVCVersionCtrl->SetToolTip(_("For example, 14.10.24629"));
    itemBoxSizer90->Add(m_fullVCVersionCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer93 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer89->Add(itemBoxSizer93, 1, wxGROW, 5);

    wxStaticText* itemStaticText94 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("Full SDK version:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer93->Add(itemStaticText94, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_fullSDKVersionCtrlStrings;
    m_fullSDKVersionCtrl = new wxComboBox( itemWizardPageSimple66, ID_GETTINGSTARTED_FULL_SDK_VERSION, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_fullSDKVersionCtrlStrings, wxCB_DROPDOWN );
    m_fullSDKVersionCtrl->SetHelpText(_("For example, 10.0.14393.0"));
    if (wbGettingStartedWizardCompilerPage::ShowToolTips())
        m_fullSDKVersionCtrl->SetToolTip(_("For example, 10.0.14393.0"));
    itemBoxSizer93->Add(m_fullSDKVersionCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText96 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_BC, _("Borland C++"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText96, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

    wxBoxSizer* itemBoxSizer97 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer97, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxBoxSizer* itemBoxSizer98 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer97->Add(itemBoxSizer98, 0, wxGROW, 5);

    m_bccTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_BC_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer98->Add(m_bccTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton100 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_BC_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer98->Add(itemButton100, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#if defined(__NONE__)
    wxStaticText* itemStaticText101 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_DM, _("Digital Mars C++"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText101, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

#endif

    wxBoxSizer* itemBoxSizer102 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer102, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

#if defined(__NONE__)
    wxBoxSizer* itemBoxSizer103 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer102->Add(itemBoxSizer103, 0, wxGROW, 5);

#if defined(__NONE__)
    m_dmTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_DM_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer103->Add(m_dmTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

    wxButton* itemButton105 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_DM_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer103->Add(itemButton105, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#endif

#if defined(__NONE__)
    wxStaticText* itemStaticText106 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_WATCOM, _("Watcom C++"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText106, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

#endif

    wxBoxSizer* itemBoxSizer107 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer107, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

#if defined(__NONE__)
    wxBoxSizer* itemBoxSizer108 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer107->Add(itemBoxSizer108, 0, wxGROW, 5);

    m_watcomTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_WATCOM_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer108->Add(m_watcomTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton110 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_WATCOM_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer108->Add(itemButton110, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#endif

    wxStaticText* itemStaticText111 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_MINGW, _("MinGW"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText111, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

    wxBoxSizer* itemBoxSizer112 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer112, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxBoxSizer* itemBoxSizer113 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer112->Add(itemBoxSizer113, 0, wxGROW, 5);

    m_mingwTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_MINGW_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer113->Add(m_mingwTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton115 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_MINGW_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer113->Add(itemButton115, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText116 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("MSYS (only necessary when using GCC configurations):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer112->Add(itemStaticText116, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT, 5);

    wxBoxSizer* itemBoxSizer117 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer112->Add(itemBoxSizer117, 0, wxGROW, 5);

    m_msysTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_MYS_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer117->Add(m_msysTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton119 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_MSYS_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer117->Add(itemButton119, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText120 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_CYGWIN, _("Cygwin"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer71->Add(itemStaticText120, 0, wxALIGN_LEFT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, 10);

    wxBoxSizer* itemBoxSizer121 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer71->Add(itemBoxSizer121, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxBoxSizer* itemBoxSizer122 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer121->Add(itemBoxSizer122, 0, wxGROW, 5);

    m_cygwinTextCtrl = new wxTextCtrl( itemWizardPageSimple66, ID_GETTINGSTARTED_CYGWIN_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer122->Add(m_cygwinTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton124 = new wxButton( itemWizardPageSimple66, ID_GETTINGSTARTED_CYGWIN_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer122->Add(itemButton124, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText125 = new wxStaticText( itemWizardPageSimple66, ID_GETTINGSTARTED_GCC, _("GCC"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText125->Show(false);
    itemFlexGridSizer71->Add(itemStaticText125, 0, wxALIGN_LEFT|wxALIGN_TOP|wxTOP|wxBOTTOM, 10);

    wxStaticText* itemStaticText126 = new wxStaticText( itemWizardPageSimple66, wxID_STATIC, _("GCC should be found in your PATH environment variable."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText126->Show(false);
    itemFlexGridSizer71->Add(itemStaticText126, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer71->AddGrowableCol(1);

    // Set validators
#if defined(__WXMSW__)
    m_vcTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("MSVCDIR"))) );
#endif
#if defined(__WXMSW__)
    m_vcVersionCtrl->SetValidator( wxConfigValidator(wxT("General/VCVersion"), wxVAL_STRING, c) );
#endif
#if defined(__WXMSW__)
    m_platformTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("PLATFORMSDK"))) );
#endif
#if defined(__WXMSW__)
    m_msBuildTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("MSBUILDDIR"))) );
#endif
#if defined(__WXMSW__)
    m_bccTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("BCCDIR"))) );
#endif
#if defined(__NONE__)
    m_dmTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("DMCDIR"))) );
#endif
#if defined(__NONE__)
    m_watcomTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("WATCOM"))) );
#endif
#if defined(__WXMSW__)
    m_mingwTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("MINGWDIR"))) );
#endif
#if defined(__WXMSW__)
    m_msysTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("MSYSDIR"))) );
#endif
#if defined(__WXMSW__)
    m_cygwinTextCtrl->SetValidator( wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("CYGWINDIR"))) );
#endif
////@end wbGettingStartedWizardCompilerPage content construction

#if defined(__WXMSW__)
    wxArrayString versionCtrlStrings = wbToolDetector::GetVCVersionComboValues();
    m_vcVersionCtrl->Freeze();
    m_vcVersionCtrl->Append(versionCtrlStrings);
    m_vcVersionCtrl->Thaw();
    m_vcVersionCtrl->SetSelection(0);

    wbProperty* prop = wxGetApp().GetDefaultProperties().GetProperties().FindProperty(wxT("VC++ tools version"));
    if (prop)
        m_oldFullVCVersion = prop->GetValue();
    prop = wxGetApp().GetDefaultProperties().GetProperties().FindProperty(wxT("Full Windows SDK version"));
    if (prop)
        m_oldFullSDKVersion = prop->GetValue();
#endif
}

/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizardCompilerPage::ShowToolTips()
{
    return wbUseToolTips();
}

/// Data transfer
bool wbGettingStartedWizardCompilerPage::TransferDataToWindow()
{
    m_disableEvents = true;

#ifdef __WXMSW__
    // If the last version was zero, it means we may have installed a new version of wxWidgets or MinGW
    long lastVer = pmGetProjectManager().GetConfigValueLong(_T("General/SetupWizardRunLastVersion"));

    m_vsVersions.Clear();
    m_vsPathNames.Clear();
    m_vsFolders.Clear();

    wbToolDetector::FindVCInstallationDirectories(m_vsVersions, m_vsPathNames, m_vsFolders);

    wxString* msvcPath = wxGetApp().GetPaths().GetPathPtr(wxT("MSVCDIR"));
    
    // Find the newest compiler and set the current compiler to that
    
    int latestVisualStudio = -1; // an index
    int latestVisualStudioVersion = -1; // e.g. 140
    
    size_t i;
    for (i = 0; i < m_vsVersions.GetCount(); i++)
    {
        int ver = m_vsVersions[i];
        wxString pathName = m_vsPathNames[i];
        wxString folder = m_vsFolders[i];
        
        if (!folder.IsEmpty())
        {
            wxGetApp().GetPaths().SetPath(pathName, folder);
            latestVisualStudio = i;
        }
    }
    
    if (latestVisualStudio != -1)
    {
        latestVisualStudioVersion = m_vsVersions[latestVisualStudio];
        wxString strVersion = VersionIntToString(m_vsVersions[latestVisualStudio]);
        pmGetProjectManager().SetConfigValue(wxT("General/VCVersion"), strVersion);
        (*msvcPath) = m_vsFolders[latestVisualStudio];
        
        m_vcVersionCtrl->SetSelection(latestVisualStudio);
    }    

    wxString* platformPath = wxGetApp().GetPaths().GetPathPtr(wxT("PLATFORMSDK"));
    //if (platformPath->IsEmpty())
    if (platformPath)
    {
        wxArrayString folders;
        (*platformPath) = wbToolDetector::FindPlatformSDKInstallationDirectory(latestVisualStudioVersion, & folders);

        m_platformTextCtrl->Freeze();
        m_platformTextCtrl->Clear();
        m_platformTextCtrl->Append(folders);
        m_platformTextCtrl->Thaw();
    }

    wxString* msBuildPath = wxGetApp().GetPaths().GetPathPtr(wxT("MSBUILDDIR"));
    //if (msBuildPath->IsEmpty())
    if (msBuildPath && msvcPath)
    {
        (*msBuildPath) = wbToolDetector::FindMSBuildToolsDirectory((*msvcPath));
    }

    wxString* mingPath = wxGetApp().GetPaths().GetPathPtr(wxT("MINGWDIR"));

    if (mingPath->IsEmpty() || lastVer == 0)
    {
        wxString path = wbToolDetector::FindMinGWInstallationDirectory();
        if (!path.IsEmpty())
            (*mingPath) = path;
    }

    wxString* watcomPath = wxGetApp().GetPaths().GetPathPtr(wxT("WATCOM"));

    if (watcomPath->IsEmpty())
    {
        wxString path = wbToolDetector::FindWatcomInstallationDirectory();
        if (!path.IsEmpty())
            (*watcomPath) = path;
    }
#endif

    wxWizardPageSimple::TransferDataToWindow();

#ifdef __WXMSW__
    // Deduce full VC++ and SDK versions. Must be done after TransferDataToWindow() since
    // it uses paths that are only set there.
    SetFullVersions();
#endif

    m_disableEvents = false;

    return true;
}

void wbGettingStartedWizardCompilerPage::SetFullVersions()
{
#ifdef __WXMSW__
    // Do some choices initialisation
    {
        wxArrayString folders;
        wxString path = wbToolDetector::GetVCVersionedFolder(m_vcTextCtrl->GetValue(), & folders);
        if (!m_oldFullVCVersion.IsEmpty() && folders.Index(m_oldFullVCVersion) == wxNOT_FOUND)
            folders.Add(m_oldFullVCVersion);

        m_fullVCVersionCtrl->Freeze();
        m_fullVCVersionCtrl->Clear();
        m_fullVCVersionCtrl->Append(folders);
        m_fullVCVersionCtrl->SetValue(path);
        m_fullVCVersionCtrl->Thaw();
    }

    {
        wxArrayString folders;
        wxString path = wbToolDetector::GetPlatformVersionedFolder(m_platformTextCtrl->GetValue(), & folders);
        if (!m_oldFullSDKVersion.IsEmpty() && folders.Index(m_oldFullSDKVersion) == wxNOT_FOUND)
            folders.Add(m_oldFullSDKVersion);

        m_fullSDKVersionCtrl->Freeze();
        m_fullSDKVersionCtrl->Clear();
        m_fullSDKVersionCtrl->Append(folders);
        m_fullSDKVersionCtrl->SetValue(path);
        m_fullSDKVersionCtrl->Thaw();
    }
#endif
}

/// Data transfer
bool wbGettingStartedWizardCompilerPage::TransferDataFromWindow()
{
    if (m_msBuildTextCtrl->GetValue().IsEmpty() && !m_vcTextCtrl->GetValue().IsEmpty())
    {
        m_msBuildTextCtrl->SetValue(wbToolDetector::FindMSBuildToolsDirectory(m_vcTextCtrl->GetValue()));
    }

    wxWizardPageSimple::TransferDataFromWindow();

    int ver = ComboIndexToVersion(m_vcVersionCtrl->GetSelection());
    // Not yet used, but might come in handy
    pmGetProjectManager().SetConfigValue(wxT("General/VCVersionNumber"), ver);

    // Set the global default to be used in new projects (and existing ones with %AUTO% set)
    wxString verStr = VersionToConfigPropertyValue(ver);
    wxGetApp().GetDefaultProperties().SetProperty(wxT("VC++ version"), verStr);

    // Set the VC and platform SDK versioned folder names
    // Now set them from the fields on the page, not deduced again, in case
    // changed by user.
    wxGetApp().GetDefaultProperties().SetProperty(wxT("VC++ tools version"), m_fullVCVersionCtrl->GetValue());
    wxGetApp().GetDefaultProperties().SetProperty(wxT("Full Platform SDK version"), m_fullSDKVersionCtrl->GetValue());

#if 0
    if (!m_vcTextCtrl->GetValue().IsEmpty())
    {
        wxString folder(wbToolDetector::GetVCVersionedFolder(m_vcTextCtrl->GetValue()));
        if (!folder.IsEmpty())
            wxGetApp().GetDefaultProperties().SetProperty(wxT("VC++ tools version"), folder);
    }
    if (!m_platformTextCtrl->GetValue().IsEmpty())
    {
        wxString folder(wbToolDetector::GetPlatformVersionedFolder(m_platformTextCtrl->GetValue()));
        if (!folder.IsEmpty())
            wxGetApp().GetDefaultProperties().SetProperty(wxT("Full Platform SDK version"), folder);
    }
#endif

    return true;
}

wxString wbGettingStartedWizardCompilerPage::VersionToConfigPropertyValue(int idx) const
{
    return wbToolDetector::VCVersionToConfigPropertyValue(idx);
}

int wbGettingStartedWizardCompilerPage::ComboIndexToVersion(int idx) const
{
    return wbToolDetector::VCComboIndexToVersion(idx);
}

// Convert integer VS compiler version to string
wxString wbGettingStartedWizardCompilerPage::VersionIntToString(int compilerVersion)
{
    return wbToolDetector::VCVersionIntToString(compilerVersion);
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizardCompilerPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGettingStartedWizardCompilerPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGettingStartedWizardCompilerPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizardCompilerPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizardCompilerPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizardCompilerPage icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_VC_BROWSE
 */

void wbGettingStartedWizardCompilerPage::OnGettingStartedCompilerBrowseClick( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = NULL;
    wxComboBox* comboBox = NULL;
    int id = event.GetId();
    if (id == ID_GETTINGSTARTED_VC_BROWSE)
        textCtrl = m_vcTextCtrl;
    else if (id == ID_GETTINGSTARTED_PLATFORM_BROWSE)
        comboBox = m_platformTextCtrl;
    else if (id == ID_GETTINGSTARTED_MSBUILD_BROWSE)
        textCtrl = m_msBuildTextCtrl;
    else if (id == ID_GETTINGSTARTED_BC_BROWSE)
        textCtrl = m_bccTextCtrl;    
#if 0
    else if (id == ID_GETTINGSTARTED_DM_BROWSE)
        textCtrl = m_dmTextCtrl;
    else if (id == ID_GETTINGSTARTED_WATCOM_BROWSE)
        textCtrl = m_watcomTextCtrl;
#endif
    else if (id == ID_GETTINGSTARTED_MINGW_BROWSE)
        textCtrl = m_mingwTextCtrl;
    else if (id == ID_GETTINGSTARTED_MSYS_BROWSE)
        textCtrl = m_msysTextCtrl;
    else if (id == ID_GETTINGSTARTED_CYGWIN_BROWSE)
        textCtrl = m_cygwinTextCtrl;
        
    if (textCtrl || comboBox)
    {
        wxString path;
        if (textCtrl)
            path = textCtrl->GetValue();
        if (comboBox)
            path = comboBox->GetValue();

        wxString msg = _("Choose a path");
        wxDirDialog dialog(GetParent(), msg, path);
        if (dialog.ShowModal() == wxID_OK)
        {
            m_disableEvents = true;

            if (textCtrl)            
                textCtrl->SetValue(dialog.GetPath());
            if (comboBox)
                comboBox->SetValue(dialog.GetPath());

            if (id == ID_GETTINGSTARTED_VC_BROWSE)
            {
                if (m_msBuildTextCtrl->GetValue().IsEmpty() && !m_vcTextCtrl->GetValue().IsEmpty())
                {
                    m_msBuildTextCtrl->SetValue(wbToolDetector::FindMSBuildToolsDirectory(m_vcTextCtrl->GetValue()));
                }

                // Deduce full VC++ and SDK versions
                SetFullVersions();
            }
            else if (id == ID_GETTINGSTARTED_PLATFORM_BROWSE)
            {
                // Deduce full VC++ and SDK versions
                SetFullVersions();
            }

            m_disableEvents = false;
        }
    }
}

#if defined(__WXMSW__)

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_GETTINGSTARTED_VC_COMPILER_VERSION
 */

void wbGettingStartedWizardCompilerPage::OnGettingstartedVcCompilerVersionSelected( wxCommandEvent& event )
{
    if (m_disableEvents)
        return;

    m_disableEvents = true;

    int idx = event.GetSelection();
    if (idx != -1 && idx < (int) m_vsPathNames.GetCount())
    {
        m_vcTextCtrl->ChangeValue(m_vsFolders[idx]);
    }

    if (/* m_msBuildTextCtrl->GetValue().IsEmpty() && */ !m_vcTextCtrl->GetValue().IsEmpty())
    {
        m_msBuildTextCtrl->SetValue(wbToolDetector::FindMSBuildToolsDirectory(m_vcTextCtrl->GetValue()));
    }

    // Deduce full VC++ and SDK versions
    SetFullVersions();

    if (idx != -1)
    {
        wxString sdkPath = wbToolDetector::FindPlatformSDKInstallationDirectory(m_vsVersions[idx]);
        m_platformTextCtrl->SetValue(sdkPath);
    }

    m_disableEvents = false;
}
#endif

#if defined(__WXMSW__)

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_GETTINGSTARTED_PLATFORM_DIR
 */

void wbGettingStartedWizardCompilerPage::OnGettingstartedPlatformDirSelected( wxCommandEvent& event )
{
    m_disableEvents = true;

    // Deduce full VC++ and SDK versions
    SetFullVersions();

    m_disableEvents = false;
}
#endif

