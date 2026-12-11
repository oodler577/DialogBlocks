/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritycheckerpanel.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     02/06/2007 20:25:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#if wbUSE_INTEGRITY_CHECKER

#include "wbintegritycheckerpanel.h"
#include "wbintegritycheckeroptionsdlg.h"
#include "wbutils.h"
#include "wbproxy.h"
#include "wbdocview.h"

#include "dialogblocks.h"

#include "bitmaps/warning16x16.xpm"
#include "bitmaps/info16x16.xpm"
#include "bitmaps/error16x16.xpm"

#if wbUSE_BUILT_IN_HELP
//#include "helpctrlex.h"
#endif


////@begin XPM images
////@end XPM images


/*!
 * wbIntegrityCheckerPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbIntegrityCheckerPanel, wxPanel )


/*!
 * wbIntegrityCheckerPanel event table definition
 */

BEGIN_EVENT_TABLE( wbIntegrityCheckerPanel, wxPanel )

////@begin wbIntegrityCheckerPanel event table entries
    EVT_BUTTON( ID_INTEGRITYCHECKER_CHECK_NOW, wbIntegrityCheckerPanel::OnIntegritycheckerCheckNowClick )
    EVT_UPDATE_UI( ID_INTEGRITYCHECKER_CHECK_NOW, wbIntegrityCheckerPanel::OnIntegritycheckerCheckNowUpdate )

    EVT_BUTTON( ID_INTEGRITYCHECKER_OPTIONS, wbIntegrityCheckerPanel::OnIntegritycheckerOptionsClick )

    EVT_LIST_ITEM_SELECTED( ID_INTEGRITYCHECKER_LISTCTRL, wbIntegrityCheckerPanel::OnIntegritycheckerListctrlSelected )
    EVT_LIST_ITEM_ACTIVATED( ID_INTEGRITYCHECKER_LISTCTRL, wbIntegrityCheckerPanel::OnIntegritycheckerListctrlItemActivated )

////@end wbIntegrityCheckerPanel event table entries

END_EVENT_TABLE()


/*!
 * wbIntegrityCheckerPanel constructors
 */

wbIntegrityCheckerPanel::wbIntegrityCheckerPanel()
{
    Init();
}

wbIntegrityCheckerPanel::wbIntegrityCheckerPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * wbIntegrityCheckerPanel creator
 */

bool wbIntegrityCheckerPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbIntegrityCheckerPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbIntegrityCheckerPanel creation

    m_toolbarSizer->Show(m_gauge, false);
    m_toolbarSizer->Show(m_msg, false);

    return true;
}


/*!
 * wbIntegrityCheckerPanel destructor
 */

wbIntegrityCheckerPanel::~wbIntegrityCheckerPanel()
{
////@begin wbIntegrityCheckerPanel destruction
////@end wbIntegrityCheckerPanel destruction
}


/*!
 * Member initialisation
 */

void wbIntegrityCheckerPanel::Init()
{
    m_stepCount = 0;
 
////@begin wbIntegrityCheckerPanel member initialisation
    m_toolbarSizer = NULL;
    m_msg = NULL;
    m_gauge = NULL;
    m_listCtrl = NULL;
    m_descriptionCtrl = NULL;
////@end wbIntegrityCheckerPanel member initialisation
}


/*!
 * Control creation for wbIntegrityCheckerPanel
 */

void wbIntegrityCheckerPanel::CreateControls()
{    
////@begin wbIntegrityCheckerPanel content construction
    wbIntegrityCheckerPanel* itemPanel1 = this;

    this->SetHelpText(_("The Analyzer identifies possible problems with your project."));
    if (ShowToolTips())
        this->SetToolTip(_("The Analyzer identifies possible problems with your project."));
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 2);

    m_toolbarSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_toolbarSizer, 0, wxGROW, 5);

    wxButton* itemButton5 = new wxButton( itemPanel1, ID_INTEGRITYCHECKER_CHECK_NOW, _("&Analyze Now"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetHelpText(_("Click to check your project for possible problems."));
    if (wbIntegrityCheckerPanel::ShowToolTips())
        itemButton5->SetToolTip(_("Click to check your project for possible problems."));
    m_toolbarSizer->Add(itemButton5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton6 = new wxButton( itemPanel1, ID_INTEGRITYCHECKER_OPTIONS, _("&Options..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton6->SetHelpText(_("Click to restrict what the Analyzer checks."));
    if (wbIntegrityCheckerPanel::ShowToolTips())
        itemButton6->SetToolTip(_("Click to restrict what the Analyzer checks."));
    m_toolbarSizer->Add(itemButton6, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_msg = new wxStaticText( itemPanel1, wxID_STATIC, _T(""), wxDefaultPosition, wxSize(200, -1), 0 );
    m_toolbarSizer->Add(m_msg, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_gauge = new wxGauge( itemPanel1, ID_INTEGRITYCHECKER_GAUGE, 100, wxDefaultPosition, wxSize(-1, 24), wxGA_HORIZONTAL );
    m_gauge->SetValue(1);
    m_toolbarSizer->Add(m_gauge, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 1, wxGROW, 5);

    m_listCtrl = new wxListCtrl( itemPanel1, ID_INTEGRITYCHECKER_LISTCTRL, wxDefaultPosition, wxSize(50, 40), wxLC_REPORT|wxLC_NO_HEADER|wxLC_SORT_ASCENDING );
    m_listCtrl->SetHelpText(_("Lists problems with your project."));
    if (wbIntegrityCheckerPanel::ShowToolTips())
        m_listCtrl->SetToolTip(_("Lists problems with your project."));
    itemBoxSizer9->Add(m_listCtrl, 1, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_descriptionCtrl = new wbIntegrityCheckerHtmlWindow( itemPanel1, ID_INTEGRITYCHECKER_DESCRIPTION, wxDefaultPosition, wxSize(50, 40), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    m_descriptionCtrl->SetHelpText(_("Displays a description of the selected problem."));
    if (wbIntegrityCheckerPanel::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("Displays a description of the selected problem."));
    itemBoxSizer9->Add(m_descriptionCtrl, 1, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

////@end wbIntegrityCheckerPanel content construction

    wxImageList* imageList = new wxImageList(16, 16, true, 3);
    imageList->Add(wxIcon(error16x16_xpm));
    imageList->Add(wxIcon(warning16x16_xpm));
    imageList->Add(wxIcon(info16x16_xpm));

    m_listCtrl->AssignImageList(imageList, wxIMAGE_LIST_SMALL);

    m_listCtrl->InsertColumn(0, wxT("Error"), wxLIST_FORMAT_LEFT, 1000);
}


/*!
 * Should we show tooltips?
 */

bool wbIntegrityCheckerPanel::ShowToolTips()
{
    // Tooltips are too intrusive here
    return false;
    // return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbIntegrityCheckerPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbIntegrityCheckerPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbIntegrityCheckerPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbIntegrityCheckerPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbIntegrityCheckerPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbIntegrityCheckerPanel icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INTEGRITYCHECKER_CHECK_NOW
 */

void wbIntegrityCheckerPanel::OnIntegritycheckerCheckNowClick( wxCommandEvent& event )
{
    if (pmGetProjectManager().GetSelectedProject())
        wxGetApp().GetIntegrityChecker().Check();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INTEGRITYCHECKER_OPTIONS
 */

void wbIntegrityCheckerPanel::OnIntegritycheckerOptionsClick( wxCommandEvent& event )
{
    wbIntegrityCheckerOptionsDialog dlg(wbGetParentWindow(this));

    dlg.ShowModal();
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_INTEGRITYCHECKER_CHECK_NOW
 */

void wbIntegrityCheckerPanel::OnIntegritycheckerCheckNowUpdate( wxUpdateUIEvent& event )
{
    event.Enable( pmGetProjectManager().GetSelectedProject() != NULL );
}


/*!
 * wxEVT_COMMAND_LIST_ITEM_SELECTED event handler for ID_INTEGRITYCHECKER_LISTCTRL
 */

void wbIntegrityCheckerPanel::OnIntegritycheckerListctrlSelected( wxListEvent& event )
{
    int index = (int) m_listCtrl->GetItemData(event.GetIndex());
    wxGetApp().GetIntegrityChecker().ShowErrorDescription(index);
}

void wbIntegrityCheckerPanel::ProgressStart(int noSteps)
{
    m_stepCount = 0;
    m_gauge->SetRange(noSteps);
    m_gauge->SetValue(0);

    m_toolbarSizer->Show(m_gauge, true);
    m_toolbarSizer->Show(m_msg, true);
    Layout();
    m_gauge->Update();
    m_msg->Update();
}

void wbIntegrityCheckerPanel::ProgressTick(const wxString& msg)
{
    m_gauge->SetValue(m_stepCount);
    m_msg->SetLabel(msg);

    m_gauge->Update();
    m_msg->Update();

    m_stepCount ++;
}

void wbIntegrityCheckerPanel::ProgressEnd()
{
    m_msg->SetLabel(wxEmptyString);
    m_toolbarSizer->Show(m_gauge, false);
    m_toolbarSizer->Show(m_msg, false);
    m_gauge->Update();
}

/*!
 * wxEVT_COMMAND_LIST_ITEM_ACTIVATED event handler for ID_INTEGRITYCHECKER_LISTCTRL
 */

void wbIntegrityCheckerPanel::OnIntegritycheckerListctrlItemActivated( wxListEvent& event )
{
    int index = (int) m_listCtrl->GetItemData(event.GetIndex());
    wxGetApp().GetIntegrityChecker().GoToItem(index);
}

/*
 * wbIntegrityCheckerHtmlWindow
 */

wbIntegrityCheckerHtmlWindow::wbIntegrityCheckerHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wbHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(5);

    int fontSize = 10;

    SetStandardFonts(fontSize);
}

void wbIntegrityCheckerHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();

    wxString linkType = url.BeforeFirst(wxT(':'));
    wxString linkValue = url.AfterFirst(wxT(':'));

    if (linkType == wxT("proxy"))
    {
        // A bit dangerous. Any other way to do it?
        wbProxy* proxy = (wbProxy*) wxAtol(linkValue);

        wbDialogDocument* childDoc = proxy->GetDocument();
        if (childDoc)
        {
            pmDocument* doc = childDoc->GetViewableDocument();
            if (doc == childDoc)
                childDoc = NULL;
        
            if (doc)
			    pmGetProjectManager().ShowDocument(doc, true, childDoc);
        }
    }
    else if (linkType == wxT("topic"))
    {
        wxString topic(linkValue);
        
#if wbUSE_BUILT_IN_HELP
        wxHtmlHelpController* helpController = wxGetApp().GetReferenceHelpController() ;
        if (helpController)
        {
            ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(1);
            helpController->Display(topic);
        }
#else
        wxGetApp().ShowHelp(topic);
#endif
    }
    else if (linkType == wxT("disable"))
    {
        wbIntegrityErrorId checkId = (wbIntegrityErrorId) wxAtoi(linkValue);

        wbIntegrityErrorDefinition* def = wxGetApp().GetIntegrityChecker().FindErrorDefinition(checkId);
        if (def)
        {
            def->SetEnabled(false);
            wxGetApp().GetIntegrityChecker().SetDirty(true);
        }

        wxGetApp().GetIntegrityChecker().RemoveErrorsMatchingId(checkId);
        wxGetApp().GetIntegrityChecker().ShowErrorDescription(-1);
    }
    else if (linkType == wxT("disablestyle"))
    {
        wxString strErrorType = linkValue.Before(wxT(','));
        wxString strStyle = linkValue.After(wxT(','));
        if (wxGetApp().GetIntegrityChecker().DisableStyles((wbIntegrityErrorId) wxAtoi(strErrorType), strStyle))
            wxGetApp().GetIntegrityChecker().ShowErrorDescription(-1);
    }
}

#endif
    // wbUSE_INTEGRITY_CHECKER
