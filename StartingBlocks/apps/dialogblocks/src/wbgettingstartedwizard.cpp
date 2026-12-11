/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedwizard.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:20:25
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "dbprec.h"

#include "wbgettingstartedinitialpage.h"
#include "wbgettingstartedlocationspage.h"
#include "wbgettingstartedversionpage.h"

#ifdef __WXMSW__
#include "wbgettingstartedcompilerpage.h"
#endif

#include "wbgettingstartedfinalpage.h"

#include "wbutils.h"
#include "wbgettingstartedwizard.h"

////@begin XPM images
////@end XPM images

wbGettingStartedWizard* wbGettingStartedWizard::sm_wizard = NULL;

/*!
 * wbGettingStartedWizard type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizard, wxScrollingWizard )

/*!
 * wbGettingStartedWizard event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizard, wxScrollingWizard )

////@begin wbGettingStartedWizard event table entries
    EVT_WIZARD_HELP( ID_GETTINGSTARTEDWIZARD, wbGettingStartedWizard::OnGettingstartedwizardHelp )
////@end wbGettingStartedWizard event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizard constructors
 */

wbGettingStartedWizard::wbGettingStartedWizard()
{
    Init();
}

wbGettingStartedWizard::wbGettingStartedWizard( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    Init();
    Create(parent, id, pos);
}

/*!
 * wbGettingStartedWizard creator
 */

bool wbGettingStartedWizard::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    UIUtilities::SetStandardWindowVariant(this);

    SetBitmapPlacement(wxWIZARD_VALIGN_CENTRE);
    
////@begin wbGettingStartedWizard creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxWIZARD_EX_HELPBUTTON);
    wxBitmap wizardBitmap(GetBitmapResource(wxT("../resources/gettingstartedwizard.png")));
    wxScrollingWizard::Create( parent, id, _("DialogBlocks Setup Wizard"), wizardBitmap, pos, wxDEFAULT_DIALOG_STYLE|wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX );

    CreateControls();
////@end wbGettingStartedWizard creation
    return true;
}

/*!
 * wbGettingStartedWizard destructor
 */

wbGettingStartedWizard::~wbGettingStartedWizard()
{
    sm_wizard = NULL;

////@begin wbGettingStartedWizard destruction
////@end wbGettingStartedWizard destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizard::Init()
{
    sm_wizard = this;
    
////@begin wbGettingStartedWizard member initialisation
    m_startPage = NULL;
    m_locationDetailsPage = NULL;
    m_versionPage = NULL;
#if defined(__WXMSW__)
    m_compilerPage = NULL;
#endif
    m_finalPage = NULL;
////@end wbGettingStartedWizard member initialisation
}

/*!
 * Control creation for wbGettingStartedWizard
 */

void wbGettingStartedWizard::CreateControls()
{
////@begin wbGettingStartedWizard content construction
    wbGettingStartedWizard* itemScrollingWizard1 = this;

    m_startPage = new wbGettingStartedWizardAuthorPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_startPage);

    m_locationDetailsPage = new wbGettingStartedWizardFrameworkLocationDetailsPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_locationDetailsPage);

    m_versionPage = new wbGettingStartedWizardFrameworkVersionPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_versionPage);

#if defined(__WXMSW__)
    m_compilerPage = new wbGettingStartedWizardCompilerPage( itemScrollingWizard1 );
#endif
#if defined(__WXMSW__)
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_compilerPage);
#endif

    m_finalPage = new wbGettingStartedWizardFinalPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_finalPage);

    wxWizardPageSimple* lastPage = NULL;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_startPage);
    lastPage = m_startPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_locationDetailsPage);
    lastPage = m_locationDetailsPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_versionPage);
    lastPage = m_versionPage;
#if defined(__WXMSW__)
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_compilerPage);
    lastPage = m_compilerPage;
#endif
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_finalPage);
    lastPage = m_finalPage;
////@end wbGettingStartedWizard content construction

    UIUtilities::FixBoldHeadings(this, true);
}

/*!
 * Runs the wizard.
 */

bool wbGettingStartedWizard::Run()
{
    wxWindowList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wxWizardPage* startPage = wxDynamicCast(node->GetData(), wxWizardPage);
        if (startPage) return RunWizard(startPage);
        node = node->GetNext();
    }
    return false;
}

/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizard::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizard::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
    wxUnusedVar(name);
    if (name == _T("../resources/gettingstartedwizard.png"))
    {
        wxBitmap bitmap;
        wxGetApp().GetAppResources().LoadBitmapResource(bitmap, _T("gettingstartedwizard.png"), wxBITMAP_TYPE_PNG);
        return bitmap;
    }
    return wxNullBitmap;
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizard::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizard icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizard icon retrieval
}

/*!
 * wxEVT_WIZARD_HELP event handler for ID_GETTINGSTARTEDWIZARD
 */

void wbGettingStartedWizard::OnGettingstartedwizardHelp( wxWizardEvent& WXUNUSED(event) )
{
    wxString topic;

    wxWizardPage* page = GetCurrentPage();

    if (page->GetClassInfo() == CLASSINFO(wbGettingStartedWizardAuthorPage))
        topic = wxTRANSLATE("Setup wizard initial details page");
    else if (page->GetClassInfo() == CLASSINFO(wbGettingStartedWizardFrameworkLocationDetailsPage))
        topic = wxTRANSLATE("Setup wizard location details page");
    else if (page->GetClassInfo() == CLASSINFO(wbGettingStartedWizardFrameworkVersionPage))
        topic = wxTRANSLATE("Setup wizard wxWidgets version page");
#ifdef __WXMSW__
    else if (page->GetClassInfo() == CLASSINFO(wbGettingStartedWizardCompilerPage))
        topic = wxTRANSLATE("Setup wizard compiler locations page");
#endif
    else if (page->GetClassInfo() == CLASSINFO(wbGettingStartedWizardFinalPage))
        topic = wxTRANSLATE("Setup wizard final page");
    if (!topic.IsEmpty())
        wxGetApp().ShowHelp(topic, this);
}

