/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedfinalpage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     23/03/2007 11:15:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wx/filesys.h"
#include "wbgettingstartedfinalpage.h"
#include "wbgettingstartedcompilerpage.h"
#include "wbgettingstartedversionpage.h"
#include "wbgettingstartedwizard.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbGettingStartedWizardFinalPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizardFinalPage, wxWizardPageSimple )

/*!
 * wbGettingStartedWizardFinalPage event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizardFinalPage, wxWizardPageSimple )

////@begin wbGettingStartedWizardFinalPage event table entries
////@end wbGettingStartedWizardFinalPage event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizardFinalPage constructors
 */

wbGettingStartedWizardFinalPage::wbGettingStartedWizardFinalPage()
{
    Init();
}

wbGettingStartedWizardFinalPage::wbGettingStartedWizardFinalPage( wxWizard* parent )
{
    Init();
    Create( parent );
}

/*!
 * wbGettingStartedWizardFinalPage creator
 */

bool wbGettingStartedWizardFinalPage::Create( wxWizard* parent )
{
////@begin wbGettingStartedWizardFinalPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbGettingStartedWizardFinalPage creation
    return true;
}

/*!
 * wbGettingStartedWizardFinalPage destructor
 */

wbGettingStartedWizardFinalPage::~wbGettingStartedWizardFinalPage()
{
////@begin wbGettingStartedWizardFinalPage destruction
////@end wbGettingStartedWizardFinalPage destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizardFinalPage::Init()
{
////@begin wbGettingStartedWizardFinalPage member initialisation
    m_htmlWindow = NULL;
////@end wbGettingStartedWizardFinalPage member initialisation
}

/*!
 * Control creation for wbGettingStartedWizardFinalPage
 */

void wbGettingStartedWizardFinalPage::CreateControls()
{    
////@begin wbGettingStartedWizardFinalPage content construction
    wbGettingStartedWizardFinalPage* itemWizardPageSimple1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple1->SetSizer(itemBoxSizer2);

    m_htmlWindow = new wbWelcomeHtmlWindow( itemWizardPageSimple1, ID_GETTINGSTARTED_FINAL_HTMLWINDOW, wxDefaultPosition, wxSize(200, 150), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    itemBoxSizer2->Add(m_htmlWindow, 1, wxGROW, 5);

////@end wbGettingStartedWizardFinalPage content construction

    wxString htmlText;
    wxSetWorkingDirectory(pmGetProjectManager().GetAppDir());
    wxGetApp().GetAppResources().LoadTextResource(htmlText, wxT("setupwizardnotes.htm"));

    wxFileName fname(pmGetProjectManager().GetAppDir() + wxFILE_SEP_PATH + wxT("dialogblocks.bin"));
    wxString url = wxFileSystem::FileNameToURL(fname);

    htmlText.Replace(wxT("dialogblocks.bin"), url);

    if (htmlText.IsEmpty())
    {
        htmlText.Printf(wxT("<html><head><title>Warning</title></head><body><P>Sorry, could not find resource for Setup Wizard dialog<P></body></html>"));
    }

    m_htmlWindow->SetPage(htmlText);
}

/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizardFinalPage::ShowToolTips()
{
    return wbUseToolTips();
}

/// Get previous page
wxWizardPage* wbGettingStartedWizardFinalPage::GetPrev() const
{
#ifdef __WXMSW__
    return wbGettingStartedWizard::Get()->m_compilerPage;
#else
    return wbGettingStartedWizard::Get()->m_versionPage;
#endif
}


/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizardFinalPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGettingStartedWizardFinalPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGettingStartedWizardFinalPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizardFinalPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizardFinalPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizardFinalPage icon retrieval
}
