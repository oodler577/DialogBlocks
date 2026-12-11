/////////////////////////////////////////////////////////////////////////////
// Name:        wbdataexchangewizard.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     30/06/2007 11:01:32
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbdataexchangewizard.h"
#include "wbdataexchangeclassmanager.h"
#include "dialogblocks.h"
#include "wbmodule.h"
#include "wbproxy.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

wbDataExchangeWizard* wbDataExchangeWizard::sm_dataExchangeWizard = NULL;

/*!
 * wbDataExchangeWizard type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizard, wxScrollingWizard )


/*!
 * wbDataExchangeWizard event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizard, wxScrollingWizard )

////@begin wbDataExchangeWizard event table entries
    EVT_WIZARD_HELP( ID_DATAEXCHANGEWIZARD, wbDataExchangeWizard::OnDataexchangewizardHelp )
////@end wbDataExchangeWizard event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizard constructors
 */

wbDataExchangeWizard::wbDataExchangeWizard()
{
    Init();
}

wbDataExchangeWizard::wbDataExchangeWizard( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    Init();
    Create(parent, id, pos);
}


/*!
 * wbDataExchangeWizard creator
 */

bool wbDataExchangeWizard::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos )
{
    UIUtilities::SetStandardWindowVariant(this);

    SetExtraStyle(wxWIZARD_EX_HELPBUTTON);
    wxBitmap wizardBitmap(GetBitmapResource(wxT("../resources/dataexchangewizard.png")));
    wxScrollingWizard::Create( parent, id, _("Data Exchange Wizard"), wizardBitmap, pos, wxDEFAULT_DIALOG_STYLE|wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX );

    CreateControls();
    return true;
}


/*!
 * wbDataExchangeWizard destructor
 */

wbDataExchangeWizard::~wbDataExchangeWizard()
{
    sm_dataExchangeWizard = NULL;
////@begin wbDataExchangeWizard destruction
////@end wbDataExchangeWizard destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizard::Init()
{
    sm_dataExchangeWizard = this;
    m_proxy = NULL;
    
////@begin wbDataExchangeWizard member initialisation
    m_classPage = NULL;
    m_classLocationPage = NULL;
    m_dataSourcePage = NULL;
    m_filenamePage = NULL;
    m_finishPage = NULL;
////@end wbDataExchangeWizard member initialisation
}

/*!
 * Control creation for wbDataExchangeWizard
 */

void wbDataExchangeWizard::CreateControls()
{    
////@begin wbDataExchangeWizard content construction
    wbDataExchangeWizard* itemScrollingWizard1 = this;

    m_classPage = new wbDataExchangeWizardClassPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_classPage);

    m_classLocationPage = new wbDataExchangeWizardClassLocationPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_classLocationPage);

    m_dataSourcePage = new wbDataExchangeWizardDataSourcePage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_dataSourcePage);

    m_filenamePage = new wbDataExchangeWizardFilenamePage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_filenamePage);

    m_finishPage = new wbDataExchangeWizardFinishPage( itemScrollingWizard1 );
    itemScrollingWizard1->GetPageAreaSizer()->Add(m_finishPage);

    wxWizardPageSimple* lastPage = NULL;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_classPage);
    lastPage = m_classPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_classLocationPage);
    lastPage = m_classLocationPage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_dataSourcePage);
    lastPage = m_dataSourcePage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_filenamePage);
    lastPage = m_filenamePage;
    if (lastPage)
        wxWizardPageSimple::Chain(lastPage, m_finishPage);
    lastPage = m_finishPage;
////@end wbDataExchangeWizard content construction

    UIUtilities::FixBoldHeadings(this, true);
}

/*!
 * Runs the wizard.
 */

bool wbDataExchangeWizard::Run()
{
    // Initialize the class source choices once only since we don't want to
    // keep resetting it as the user goes back and forth
    m_classLocationPage->m_createNewClass = false;
    m_classLocationPage->m_useExistingClass = false;
    m_classLocationPage->m_useExternalClass = false;

    if (m_classLocationPage->m_windowClass == wxT("<None>"))
        m_classLocationPage->m_useExternalClass = true;
    else if (m_classLocationPage->m_windowClass == wxT("<This>") || m_classLocationPage->m_windowClass.IsEmpty())
        m_classLocationPage->m_createNewClass = true;
    else
        m_classLocationPage->m_useExistingClass = true;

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

bool wbDataExchangeWizard::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizard::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
    wxUnusedVar(name);
    if (name == _T("../resources/dataexchangewizard.png"))
    {
        wxBitmap bitmap;
        wxGetApp().GetAppResources().LoadBitmapResource(bitmap, _T("dataexchangewizard.png"), wxBITMAP_TYPE_PNG);
        return bitmap;
    }
    return wxNullBitmap;
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizard::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizard icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizard icon retrieval
}


/*!
 * wbDataExchangeWizardClassPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizardClassPage, wxWizardPageSimple )


/*!
 * wbDataExchangeWizardClassPage event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizardClassPage, wxWizardPageSimple )

////@begin wbDataExchangeWizardClassPage event table entries
////@end wbDataExchangeWizardClassPage event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizardClassPage constructors
 */

wbDataExchangeWizardClassPage::wbDataExchangeWizardClassPage()
{
    Init();
}

wbDataExchangeWizardClassPage::wbDataExchangeWizardClassPage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * WizardPage creator
 */

bool wbDataExchangeWizardClassPage::Create( wxWizard* parent )
{
////@begin wbDataExchangeWizardClassPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbDataExchangeWizardClassPage creation
    return true;
}


/*!
 * wbDataExchangeWizardClassPage destructor
 */

wbDataExchangeWizardClassPage::~wbDataExchangeWizardClassPage()
{
////@begin wbDataExchangeWizardClassPage destruction
////@end wbDataExchangeWizardClassPage destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizardClassPage::Init()
{
////@begin wbDataExchangeWizardClassPage member initialisation
    m_innerSizer = NULL;
    m_initalPageExtraMsgCtrl = NULL;
    m_dataClassNameCtrl = NULL;
    m_dataBaseClassNameCtrl = NULL;
////@end wbDataExchangeWizardClassPage member initialisation
}


/*!
 * Control creation for WizardPage
 */

void wbDataExchangeWizardClassPage::CreateControls()
{    
////@begin wbDataExchangeWizardClassPage content construction
    wbDataExchangeWizardClassPage* itemWizardPageSimple2 = this;

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple2->SetSizer(itemBoxSizer3);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(m_innerSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("Welcome to the Data Transfer Wizard"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_innerSizer->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    m_initalPageExtraMsgCtrl = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("This wizard will help you add data transfer to your window class.\n\nInstead of adding data variables to the window class, you can use\na separate data class, and add variables to this instead.\nDialogBlocks will generate and maintain the class; when adding\nvariables, you must just remember to check \"Add to data class\"\nin the Variables editor."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_initalPageExtraMsgCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("First, choose a data class and its base class."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText7, 0, wxALIGN_LEFT|wxALL, 5);

    m_innerSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("&Data class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_dataClassNameCtrl = new wxTextCtrl( itemWizardPageSimple2, ID_DATAEXCHANGEWIZARD_CLASS_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_dataClassNameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemWizardPageSimple2, wxID_STATIC, _("&Base class name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_dataBaseClassNameCtrl = new wxTextCtrl( itemWizardPageSimple2, ID_DATAEXCHANGEWIZARD_BASE_CLASS_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_dataBaseClassNameCtrl, 0, wxGROW|wxALL, 5);

    // Set validators
    m_dataClassNameCtrl->SetValidator( wxGenericValidator(& m_className) );
    m_dataBaseClassNameCtrl->SetValidator( wxGenericValidator(& m_baseClassName) );
////@end wbDataExchangeWizardClassPage content construction

    if (wbHasSmallScreen())
    {
        m_innerSizer->Show(m_initalPageExtraMsgCtrl, false);
    }
}


/*!
 * Should we show tooltips?
 */

bool wbDataExchangeWizardClassPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizardClassPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbDataExchangeWizardClassPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbDataExchangeWizardClassPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizardClassPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizardClassPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizardClassPage icon retrieval
}


/*!
 * wbDataExchangeWizardFilenamePage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizardFilenamePage, wxWizardPageSimple )


/*!
 * wbDataExchangeWizardFilenamePage event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizardFilenamePage, wxWizardPageSimple )

////@begin wbDataExchangeWizardFilenamePage event table entries
////@end wbDataExchangeWizardFilenamePage event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizardFilenamePage constructors
 */

wbDataExchangeWizardFilenamePage::wbDataExchangeWizardFilenamePage()
{
    Init();
}

wbDataExchangeWizardFilenamePage::wbDataExchangeWizardFilenamePage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * WizardPage1 creator
 */

bool wbDataExchangeWizardFilenamePage::Create( wxWizard* parent )
{
////@begin wbDataExchangeWizardFilenamePage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbDataExchangeWizardFilenamePage creation
    return true;
}


/*!
 * wbDataExchangeWizardFilenamePage destructor
 */

wbDataExchangeWizardFilenamePage::~wbDataExchangeWizardFilenamePage()
{
////@begin wbDataExchangeWizardFilenamePage destruction
////@end wbDataExchangeWizardFilenamePage destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizardFilenamePage::Init()
{
////@begin wbDataExchangeWizardFilenamePage member initialisation
    m_headerFilenameCtrl = NULL;
    m_implementationFilenameCtrl = NULL;
////@end wbDataExchangeWizardFilenamePage member initialisation
}


/*!
 * Control creation for WizardPage1
 */

void wbDataExchangeWizardFilenamePage::CreateControls()
{    
////@begin wbDataExchangeWizardFilenamePage content construction
    wbDataExchangeWizardFilenamePage* itemWizardPageSimple45 = this;

    wxBoxSizer* itemBoxSizer46 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple45->SetSizer(itemBoxSizer46);

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer46->Add(itemBoxSizer47, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText48 = new wxStaticText( itemWizardPageSimple45, wxID_STATIC, _("Data class files"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText48->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer47->Add(itemStaticText48, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    wxStaticText* itemStaticText49 = new wxStaticText( itemWizardPageSimple45, wxID_STATIC, _("Choose filenames for your data class. These should be\nspecified relative to your DialogBlocks project."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(itemStaticText49, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer47->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText51 = new wxStaticText( itemWizardPageSimple45, wxID_STATIC, _("&Header filename (typically .h):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(itemStaticText51, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_headerFilenameCtrl = new wxTextCtrl( itemWizardPageSimple45, ID_DATAEXCHANGEWIZARD_HEADER_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(m_headerFilenameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText53 = new wxStaticText( itemWizardPageSimple45, wxID_STATIC, _("&Implementation filename (typically .cpp):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(itemStaticText53, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_implementationFilenameCtrl = new wxTextCtrl( itemWizardPageSimple45, ID_DATAEXCHANGEWIZARD_IMPLEMENTATION_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(m_implementationFilenameCtrl, 0, wxGROW|wxALL, 5);

    // Set validators
    m_headerFilenameCtrl->SetValidator( wxGenericValidator(& m_headerFilename) );
    m_implementationFilenameCtrl->SetValidator( wxGenericValidator(& m_implementationFilename) );
////@end wbDataExchangeWizardFilenamePage content construction
}


/*!
 * Should we show tooltips?
 */

bool wbDataExchangeWizardFilenamePage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Transfer data to window
 */
 
bool wbDataExchangeWizardFilenamePage::TransferDataToWindow()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (m_headerFilename.IsEmpty())
        m_headerFilename = dialogModule->GetFilenameForClassName(wbDataExchangeWizard::GetDataExchangeWizard()->m_classPage->m_className, wxT("h"));
    if (m_implementationFilename.IsEmpty())
        m_implementationFilename = dialogModule->GetFilenameForClassName(wbDataExchangeWizard::GetDataExchangeWizard()->m_classPage->m_className, wxT("cpp"));

    return wxWizardPageSimple::TransferDataToWindow();
}


/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizardFilenamePage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbDataExchangeWizardFilenamePage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbDataExchangeWizardFilenamePage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizardFilenamePage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizardFilenamePage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizardFilenamePage icon retrieval
}


/*!
 * wbDataExchangeWizardFinishPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizardFinishPage, wxWizardPageSimple )


/*!
 * wbDataExchangeWizardFinishPage event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizardFinishPage, wxWizardPageSimple )

////@begin wbDataExchangeWizardFinishPage event table entries
////@end wbDataExchangeWizardFinishPage event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizardFinishPage constructors
 */

wbDataExchangeWizardFinishPage::wbDataExchangeWizardFinishPage()
{
    Init();
}

wbDataExchangeWizardFinishPage::wbDataExchangeWizardFinishPage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * wbDataExchangeWizardFinishPage creator
 */

bool wbDataExchangeWizardFinishPage::Create( wxWizard* parent )
{
////@begin wbDataExchangeWizardFinishPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbDataExchangeWizardFinishPage creation
    return true;
}


/*!
 * wbDataExchangeWizardFinishPage destructor
 */

wbDataExchangeWizardFinishPage::~wbDataExchangeWizardFinishPage()
{
////@begin wbDataExchangeWizardFinishPage destruction
////@end wbDataExchangeWizardFinishPage destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizardFinishPage::Init()
{
////@begin wbDataExchangeWizardFinishPage member initialisation
    m_innerSizer = NULL;
    m_finishPageExtraMsgCtrl = NULL;
////@end wbDataExchangeWizardFinishPage member initialisation
}


/*!
 * Control creation for wbDataExchangeWizardFinishPage
 */

void wbDataExchangeWizardFinishPage::CreateControls()
{    
////@begin wbDataExchangeWizardFinishPage content construction
    wbDataExchangeWizardFinishPage* itemWizardPageSimple55 = this;

    wxBoxSizer* itemBoxSizer56 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple55->SetSizer(itemBoxSizer56);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer56->Add(m_innerSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText58 = new wxStaticText( itemWizardPageSimple55, wxID_STATIC, _("Done!"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText58->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_innerSizer->Add(itemStaticText58, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    wxStaticText* itemStaticText59 = new wxStaticText( itemWizardPageSimple55, wxID_STATIC, _("Now add data transfer for each required control, by adding\ndata variables and then on the Data Transfer property\npage, choosing your Data Variable and Data Validator. This\nwill connect the variable and data.\n\nIf there are no suitable validators for a data transfer task,\nyou can add code to TransferDataToWindow and\nTransferDataFromWindow instead.\n\nYou can always edit the data class name and filenames from the\nData Transfer page. By clearing the data class name, you\ncan remove the data class and its files."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText59, 0, wxALIGN_LEFT|wxALL, 5);

    m_finishPageExtraMsgCtrl = new wxStaticText( itemWizardPageSimple55, wxID_STATIC, _("If you have multiple pages, for example in a wizard or notebook,\nyou might run the Data Transfer wizard for the top-level window\n(to create a new data class), and then again for each page (to\nuse that data class)."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_finishPageExtraMsgCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText61 = new wxStaticText( itemWizardPageSimple55, wxID_STATIC, _("Click Finish to confirm this task, or Cancel to abort it."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText61, 0, wxALIGN_LEFT|wxALL, 5);

////@end wbDataExchangeWizardFinishPage content construction

    if (wbHasSmallScreen())
    {
        m_innerSizer->Show(m_finishPageExtraMsgCtrl, false);
    }
}


/*!
 * Should we show tooltips?
 */

bool wbDataExchangeWizardFinishPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizardFinishPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbDataExchangeWizardFinishPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbDataExchangeWizardFinishPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizardFinishPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizardFinishPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizardFinishPage icon retrieval
}

/// Page order
wxWizardPage* wbDataExchangeWizardFinishPage::GetPrev() const
{
    if (wbDataExchangeWizard::GetDataExchangeWizard()->m_classLocationPage->m_createNewClass)
        return wbDataExchangeWizard::GetDataExchangeWizard()->m_filenamePage;
    else
        return wbDataExchangeWizard::GetDataExchangeWizard()->m_dataSourcePage;
}

/*!
 * wbDataExchangeWizardClassLocationPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizardClassLocationPage, wxWizardPageSimple )


/*!
 * wbDataExchangeWizardClassLocationPage event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizardClassLocationPage, wxWizardPageSimple )

////@begin wbDataExchangeWizardClassLocationPage event table entries
    EVT_UPDATE_UI( ID_DATAEXCHANGEWIZARD_WINDOW_CLASS, wbDataExchangeWizardClassLocationPage::OnDataexchangewizardWindowClassUpdate )
////@end wbDataExchangeWizardClassLocationPage event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizardClassLocationPage constructors
 */

wbDataExchangeWizardClassLocationPage::wbDataExchangeWizardClassLocationPage()
{
    Init();
}

wbDataExchangeWizardClassLocationPage::wbDataExchangeWizardClassLocationPage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * WizardPage creator
 */

bool wbDataExchangeWizardClassLocationPage::Create( wxWizard* parent )
{
////@begin wbDataExchangeWizardClassLocationPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbDataExchangeWizardClassLocationPage creation
    return true;
}


/*!
 * wbDataExchangeWizardClassLocationPage destructor
 */

wbDataExchangeWizardClassLocationPage::~wbDataExchangeWizardClassLocationPage()
{
////@begin wbDataExchangeWizardClassLocationPage destruction
////@end wbDataExchangeWizardClassLocationPage destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizardClassLocationPage::Init()
{
////@begin wbDataExchangeWizardClassLocationPage member initialisation
    m_createNewClass = true;
    m_useExistingClass = false;
    m_useExternalClass = false;
    m_innerSizer = NULL;
    m_dataClassLocationMsg = NULL;
    m_createNewClassCtrl = NULL;
    m_useExistingClassCtrl = NULL;
    m_windowClassCtrl = NULL;
    m_useExternalClassCtrl = NULL;
    m_externalDataClassMsgSizer = NULL;
////@end wbDataExchangeWizardClassLocationPage member initialisation
}


/*!
 * Control creation for WizardPage
 */

void wbDataExchangeWizardClassLocationPage::CreateControls()
{    
////@begin wbDataExchangeWizardClassLocationPage content construction
    wbDataExchangeWizardClassLocationPage* itemWizardPageSimple13 = this;

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple13->SetSizer(itemBoxSizer14);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer14->Add(m_innerSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText16 = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Choose the Location of the Data Class"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText16->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_innerSizer->Add(itemStaticText16, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    m_dataClassLocationMsg = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Now you'll choose where the data class is to be found."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_dataClassLocationMsg, 0, wxALIGN_LEFT|wxALL, 5);

    m_innerSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    m_createNewClassCtrl = new wxRadioButton( itemWizardPageSimple13, ID_DATAEXCHANGEWIZARD_CREATE_NEW_CLASS, _("Create a new data class"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_createNewClassCtrl->SetValue(true);
    m_innerSizer->Add(m_createNewClassCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer20, 0, wxGROW, 5);

    itemBoxSizer20->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText22 = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Choose this option if you want to create a new data\nclass associated with this window."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer20->Add(itemStaticText22, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_useExistingClassCtrl = new wxRadioButton( itemWizardPageSimple13, ID_DATAEXCHANGEWIZARD_USE_EXISTING_CLASS, _("Use an existing data class associated with a different window"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useExistingClassCtrl->SetValue(false);
    m_innerSizer->Add(m_useExistingClassCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer24, 0, wxGROW, 5);

    itemBoxSizer24->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer24->Add(itemBoxSizer26, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText27 = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Choose this option if you want to use an existing data\nclass associated with another window. For example, wizard\npages might reference the wizard's data class."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText27, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer26->Add(itemBoxSizer28, 0, wxGROW, 5);

    wxStaticText* itemStaticText29 = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Window class:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer28->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString m_windowClassCtrlStrings;
    m_windowClassCtrl = new wxComboBox( itemWizardPageSimple13, ID_DATAEXCHANGEWIZARD_WINDOW_CLASS, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_windowClassCtrlStrings, wxCB_DROPDOWN );
    itemBoxSizer28->Add(m_windowClassCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_useExternalClassCtrl = new wxRadioButton( itemWizardPageSimple13, ID_DATAEXCHANGEWIZARD_USE_EXTERNAL_CLASS, _("Use an external data class"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useExternalClassCtrl->SetValue(false);
    m_innerSizer->Add(m_useExternalClassCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_externalDataClassMsgSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_externalDataClassMsgSizer, 0, wxGROW, 5);

    m_externalDataClassMsgSizer->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxBOTTOM, 5);

    wxStaticText* itemStaticText34 = new wxStaticText( itemWizardPageSimple13, wxID_STATIC, _("Choose this option if you maintain the data class outside of\nDialogBlocks."), wxDefaultPosition, wxDefaultSize, 0 );
    m_externalDataClassMsgSizer->Add(itemStaticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    m_createNewClassCtrl->SetValidator( wxGenericValidator(& m_createNewClass) );
    m_useExistingClassCtrl->SetValidator( wxGenericValidator(& m_useExistingClass) );
    m_windowClassCtrl->SetValidator( wxGenericValidator(& m_windowClass) );
    m_useExternalClassCtrl->SetValidator( wxGenericValidator(& m_useExternalClass) );
////@end wbDataExchangeWizardClassLocationPage content construction

    if (wbHasSmallScreen())
    {
        m_innerSizer->Show(m_dataClassLocationMsg, false);
        m_innerSizer->Show(m_externalDataClassMsgSizer, false);
    }
}


/*!
 * Should we show tooltips?
 */

bool wbDataExchangeWizardClassLocationPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Transfer data to window
 */
 
bool wbDataExchangeWizardClassLocationPage::TransferDataToWindow()
{
    wxArrayString classes;
    wxString defaultWindowClass;
    if (wbDataExchangeWizard::GetDataExchangeWizard()->GetProxy())
    {
        wbProxy* p = wbDataExchangeWizard::GetDataExchangeWizard()->GetProxy()->GetParent();
        while (p)
        {
            if (p->IsIndependent())
            {
                classes.Add(p->GetPropertyString(wxT("Class")));

                if (!wbDataExchangeWizard::GetDataExchangeWizard()->m_classPage->m_className.IsEmpty() &&
                    p->GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME) == wbDataExchangeWizard::GetDataExchangeWizard()->m_classPage->m_className)
                defaultWindowClass = p->GetPropertyString(wxT("Class"));
            }
            p = p->GetParent();
        }
    }

    if (classes.GetCount() > 0)
    {
        m_windowClassCtrl->Append(classes);

        if (!defaultWindowClass.IsEmpty())
        {
            m_windowClass = defaultWindowClass;
            m_useExistingClass = true;
            m_createNewClass = false;
            m_useExternalClass = false;
        }
    }

    return wxWizardPageSimple::TransferDataToWindow();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizardClassLocationPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbDataExchangeWizardClassLocationPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbDataExchangeWizardClassLocationPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizardClassLocationPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizardClassLocationPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizardClassLocationPage icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_DATAEXCHANGEWIZARD_WINDOW_CLASS
 */

void wbDataExchangeWizardClassLocationPage::OnDataexchangewizardWindowClassUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_useExistingClassCtrl->GetValue());
}

/*!
 * wbDataExchangeWizardDataSourcePage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbDataExchangeWizardDataSourcePage, wxWizardPageSimple )


/*!
 * wbDataExchangeWizardDataSourcePage event table definition
 */

BEGIN_EVENT_TABLE( wbDataExchangeWizardDataSourcePage, wxWizardPageSimple )

////@begin wbDataExchangeWizardDataSourcePage event table entries
////@end wbDataExchangeWizardDataSourcePage event table entries

END_EVENT_TABLE()


/*!
 * wbDataExchangeWizardDataSourcePage constructors
 */

wbDataExchangeWizardDataSourcePage::wbDataExchangeWizardDataSourcePage()
{
    Init();
}

wbDataExchangeWizardDataSourcePage::wbDataExchangeWizardDataSourcePage( wxWizard* parent )
{
    Init();
    Create( parent );
}


/*!
 * wbDataExchangeWizardDataSourcePage creator
 */

bool wbDataExchangeWizardDataSourcePage::Create( wxWizard* parent )
{
////@begin wbDataExchangeWizardDataSourcePage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBitmap wizardBitmap(wxNullBitmap);
    wxWizardPageSimple::Create( parent, NULL, NULL, wizardBitmap );

    CreateControls();
    if (GetSizer())
        GetSizer()->Fit(this);
////@end wbDataExchangeWizardDataSourcePage creation
    return true;
}


/*!
 * wbDataExchangeWizardDataSourcePage destructor
 */

wbDataExchangeWizardDataSourcePage::~wbDataExchangeWizardDataSourcePage()
{
////@begin wbDataExchangeWizardDataSourcePage destruction
////@end wbDataExchangeWizardDataSourcePage destruction
}


/*!
 * Member initialisation
 */

void wbDataExchangeWizardDataSourcePage::Init()
{
////@begin wbDataExchangeWizardDataSourcePage member initialisation
    m_innerSizer = NULL;
    m_dataSourceExtraMsg = NULL;
    m_dataSourceCtrl = NULL;
////@end wbDataExchangeWizardDataSourcePage member initialisation
}


/*!
 * Control creation for wbDataExchangeWizardDataSourcePage
 */

void wbDataExchangeWizardDataSourcePage::CreateControls()
{    
////@begin wbDataExchangeWizardDataSourcePage content construction
    wbDataExchangeWizardDataSourcePage* itemWizardPageSimple35 = this;

    wxBoxSizer* itemBoxSizer36 = new wxBoxSizer(wxVERTICAL);
    itemWizardPageSimple35->SetSizer(itemBoxSizer36);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer36->Add(m_innerSizer, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText38 = new wxStaticText( itemWizardPageSimple35, wxID_STATIC, _("Specify the Data Source"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText38->SetFont(wxFont(wxNORMAL_FONT->GetPointSize(), wxNORMAL_FONT->GetFamily(), wxNORMAL_FONT->GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_innerSizer->Add(itemStaticText38, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    wxStaticText* itemStaticText39 = new wxStaticText( itemWizardPageSimple35, wxID_STATIC, _("The Data Source is the location of the data object, containing\nthe data variables. DialogBlocks will suggest the location\nbased on your previous selections. You can customize this\nto provide a different location.\n\nData Source is used as the prefix for candidate data variables\nfor the Data Variable property. For example, if the data\nsource is GetData(), DialogBlocks will list available data variables\nsuch as \"GetData().m_customerName\". You can always type\nan entirely different variable in the Data Variable property, so\nlong as it is valid C++ code."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText39, 0, wxGROW|wxALL, 5);

    m_dataSourceExtraMsg = new wxStaticText( itemWizardPageSimple35, wxID_STATIC, _("Note that if you choose to use an existing window's data class,\nDialogBlocks will generate a helper function GetDataWindow()\nwhich will attempt to find that window. This function can be\nused in the Data Source."), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_dataSourceExtraMsg, 0, wxGROW|wxALL, 5);

    m_innerSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer42, 0, wxGROW, 5);

    wxStaticText* itemStaticText43 = new wxStaticText( itemWizardPageSimple35, wxID_STATIC, _("&Data source:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer42->Add(itemStaticText43, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_dataSourceCtrl = new wxTextCtrl( itemWizardPageSimple35, ID_DATAEXCHANGEWIZARD_DATA_SOURCE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer42->Add(m_dataSourceCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    m_dataSourceCtrl->SetValidator( wxGenericValidator(& m_dataSource) );
////@end wbDataExchangeWizardDataSourcePage content construction

    if (wbHasSmallScreen())
    {
        m_innerSizer->Show(m_dataSourceExtraMsg, false);
    }
}


/*!
 * Should we show tooltips?
 */

bool wbDataExchangeWizardDataSourcePage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Transfer data to window
 */
 
bool wbDataExchangeWizardDataSourcePage::TransferDataToWindow()
{
    //wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (wbDataExchangeWizard::GetDataExchangeWizard()->m_classLocationPage->m_createNewClass)
        m_dataSource = wxT("GetData()");
    else if (wbDataExchangeWizard::GetDataExchangeWizard()->m_classLocationPage->m_useExistingClass)
        m_dataSource = wxT("GetDataWindow()->GetData()");

    return wxWizardPageSimple::TransferDataToWindow();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbDataExchangeWizardDataSourcePage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbDataExchangeWizardDataSourcePage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbDataExchangeWizardDataSourcePage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbDataExchangeWizardDataSourcePage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbDataExchangeWizardDataSourcePage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbDataExchangeWizardDataSourcePage icon retrieval
}

/// Page order
wxWizardPage* wbDataExchangeWizardDataSourcePage::GetNext() const
{
    if (wbDataExchangeWizard::GetDataExchangeWizard()->m_classLocationPage->m_createNewClass)
        return wbDataExchangeWizard::GetDataExchangeWizard()->m_filenamePage;
    else
        return wbDataExchangeWizard::GetDataExchangeWizard()->m_finishPage;
}


/*!
 * wxEVT_WIZARD_HELP event handler for ID_DATAEXCHANGEWIZARD
 */

void wbDataExchangeWizard::OnDataexchangewizardHelp( wxWizardEvent& WXUNUSED(event) )
{
    wxString topic(wxTRANSLATE("Data transfer wizard"));

    wxGetApp().ShowHelp(topic, this);
}

