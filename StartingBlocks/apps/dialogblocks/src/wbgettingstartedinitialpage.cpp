/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedinitialpage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:17:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"
#include "guide/valconfig.h"
#include "wbutils.h"

////@begin includes
////@end includes

#include "wbgettingstartedinitialpage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbGettingStartedWizardAuthorPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGettingStartedWizardAuthorPage, wxWizardPageSimple )

/*!
 * wbGettingStartedWizardAuthorPage event table definition
 */

BEGIN_EVENT_TABLE( wbGettingStartedWizardAuthorPage, wxWizardPageSimple )

////@begin wbGettingStartedWizardAuthorPage event table entries
    EVT_BUTTON( ID_GETTINGSTARTED_DEFAULT_PROJECT_BROWSE, wbGettingStartedWizardAuthorPage::OnGettingstartedDefaultProjectBrowseClick )
////@end wbGettingStartedWizardAuthorPage event table entries

END_EVENT_TABLE()

/*!
 * wbGettingStartedWizardAuthorPage constructors
 */

wbGettingStartedWizardAuthorPage::wbGettingStartedWizardAuthorPage()
{
    Init();
}

wbGettingStartedWizardAuthorPage::wbGettingStartedWizardAuthorPage( wxWizard* parent )
{
    Init();
    Create( parent );
}

/*!
 * wbGettingStartedWizardAuthorPage creator
 */

bool wbGettingStartedWizardAuthorPage::Create( wxWizard* parent )
{
////@begin wbGettingStartedWizardAuthorPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbGettingStartedWizardAuthorPage creation
    return true;
}

/*!
 * wbGettingStartedWizardAuthorPage destructor
 */

wbGettingStartedWizardAuthorPage::~wbGettingStartedWizardAuthorPage()
{
////@begin wbGettingStartedWizardAuthorPage destruction
////@end wbGettingStartedWizardAuthorPage destruction
}

/*!
 * Member initialisation 
 */

void wbGettingStartedWizardAuthorPage::Init()
{
////@begin wbGettingStartedWizardAuthorPage member initialisation
    m_initialMsg = NULL;
    m_authorDetailsMsgCtrl = NULL;
    m_defaultProjectsMsg = NULL;
    m_defaultProjectFolder = NULL;
////@end wbGettingStartedWizardAuthorPage member initialisation
}

/*!
 * Control creation for wbGettingStartedWizardAuthorPage
 */

void wbGettingStartedWizardAuthorPage::CreateControls()
{
    wxConfigBase* c = pmGetProjectManager().GetConfig();

////@begin wbGettingStartedWizardAuthorPage content construction
    wbGettingStartedWizardAuthorPage* itemWizardPageSimple1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple1->SetSizer(itemBoxSizer2);

    wxStaticText* itemStaticText3 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("Welcome to the DialogBlocks Setup Wizard"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText3->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer2->Add(itemStaticText3, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("This wizard will help you choose important DialogBlocks default settings. "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    m_initialMsg = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("You may invoke this wizard again from the View -> Setup Wizard\nmenu command, and you can also change the settings globally, per\nproject or per configuration depending on the setting."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(m_initialMsg, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer2->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("Author Details"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText7->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer2->Add(itemStaticText7, 0, wxALIGN_LEFT|wxALL, 5);

    m_authorDetailsMsgCtrl = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("These optional details will be inserted into file headers."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(m_authorDetailsMsgCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer2->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("&Author:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl11 = new wxTextCtrl( itemWizardPageSimple1, ID_GETTINGSTARTED_AUTHOR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemTextCtrl11, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("&Copyright message:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl13 = new wxTextCtrl( itemWizardPageSimple1, ID_GETTINGSTARTED_COPYRIGHT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemTextCtrl13, 0, wxGROW|wxALL, 5);

    itemBoxSizer2->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("DialogBlocks Projects Folder"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText15->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer2->Add(itemStaticText15, 0, wxALIGN_LEFT|wxALL, 5);

    m_defaultProjectsMsg = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("You may specify a default folder for new DialogBlocks projects. This can be\nchanged for each project, and also by editing the DBPROJECTS path in\nthe Path Settings dialog."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(m_defaultProjectsMsg, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer2->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText18 = new wxStaticText( itemWizardPageSimple1, wxID_STATIC, _("Default &projects folder:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer19, 0, wxGROW, 5);

    m_defaultProjectFolder = new wxTextCtrl( itemWizardPageSimple1, ID_GETTINGSTARTED_DEFAULT_PROJECT_FOLDER, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(m_defaultProjectFolder, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itemWizardPageSimple1, ID_GETTINGSTARTED_DEFAULT_PROJECT_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    itemTextCtrl11->SetValidator( wxConfigValidator(_T("General/ProjectUserName"), wxVAL_STRING, c) );
    itemTextCtrl13->SetValidator( wxConfigValidator(_T("General/ProjectCopyright"), wxVAL_STRING, c) );
////@end wbGettingStartedWizardAuthorPage content construction

    if (wbHasSmallScreen())
    {
        GetSizer()->Show(m_initialMsg, false);
        GetSizer()->Show(m_defaultProjectsMsg, false);
        GetSizer()->Show(m_authorDetailsMsgCtrl, false);
    }

    m_defaultProjectFolder->SetValidator(wxGenericValidator(wxGetApp().GetPaths().GetPathPtr(wxT("DBPROJECTS"))));
}

/*!
 * Should we show tooltips?
 */

bool wbGettingStartedWizardAuthorPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGettingStartedWizardAuthorPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGettingStartedWizardAuthorPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGettingStartedWizardAuthorPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGettingStartedWizardAuthorPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGettingStartedWizardAuthorPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGettingStartedWizardAuthorPage icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSSTARTED_DEFAULT_PROJECT_BROWSE
 */

void wbGettingStartedWizardAuthorPage::OnGettingstartedDefaultProjectBrowseClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString path = m_defaultProjectFolder->GetValue();

    wxString msg = _("Choose a default project folder");
    wxDirDialog dialog(GetParent(), msg, path);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_defaultProjectFolder->SetValue(dialog.GetPath());        
    }
}    
