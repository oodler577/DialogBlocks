/////////////////////////////////////////////////////////////////////////////
// Name:        wxActiveXOld
// Purpose:     Web browser window
// Author:      Julian Smart
// Modified by:
// Created:     2003-11-30
// RCS-ID:      $Id: webbrowser.cpp,v 1.4 2007/02/20 11:26:31 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "web/webbrowser.h"

#ifdef __WXMAC__
#include "wx/html/webkit.h"
#elif defined(__WXMSW__)
#include "web/IEHtmlWin.h"
#endif

#include "web/bitmaps/open_small.xpm"
#include "web/bitmaps/back_small.xpm"
#include "web/bitmaps/forward_small.xpm"
#include "web/bitmaps/home_small.xpm"
#include "web/bitmaps/stop_small.xpm"
#include "web/bitmaps/refresh_small.xpm"
#include "web/bitmaps/browser_search.xpm"
#include "web/bitmaps/browser_newwindow.xpm"
#include "web/bitmaps/weblink_tool.xpm"

/*
 * wbWebBrowserWindow draws a texture and holds an HTML window.
 */

IMPLEMENT_CLASS(wbWebBrowserWindow, wxWindow)

BEGIN_EVENT_TABLE(wbWebBrowserWindow, wxWindow)
//    EVT_PAINT(wbWebBrowserWindow::OnPaint)
    EVT_ERASE_BACKGROUND(wbWebBrowserWindow::OnEraseBackground)
    EVT_SIZE(wbWebBrowserWindow::OnSize)
#ifdef __WXMSW__
    EVT_IDLE(wbWebBrowserWindow::OnIdle)
#endif
#ifdef __WXMAC__
    EVT_WEBKIT_STATE_CHANGED(wbWebBrowserWindow::OnStateChanged)
#endif
    EVT_TOOL(wbID_BROWSER_OPEN_URL, wbWebBrowserWindow::OnOpenURL)
    EVT_TOOL(wbID_BROWSER_GO_HOME, wbWebBrowserWindow::OnHome)
    EVT_TOOL(wbID_BROWSER_GO_BACK, wbWebBrowserWindow::OnBack)
    EVT_TOOL(wbID_BROWSER_GO_FORWARD, wbWebBrowserWindow::OnForward)
    EVT_TOOL(wbID_BROWSER_STOP, wbWebBrowserWindow::OnStop)
    EVT_TOOL(wbID_BROWSER_REFRESH, wbWebBrowserWindow::OnReload)
    EVT_TOOL(wbID_BROWSER_URL_TEXT, wbWebBrowserWindow::OnURLEnter)
    EVT_TOOL(wbID_BROWSER_SEARCH, wbWebBrowserWindow::OnSearch)
    EVT_TOOL(wbID_BROWSER_NEW_WINDOW, wbWebBrowserWindow::OnNewWindow)
    EVT_TEXT_ENTER(wbID_BROWSER_URL_CTRL, wbWebBrowserWindow::OnURLEnter)

    EVT_TOOL_ENTER(-1, wbWebBrowserWindow::OnToolEnter)

    // Causes crash on init :-(
//    EVT_ACTIVEX(wbID_BROWSER_CTRL, "BeforeNavigate2", wbWebBrowserWindow::OnMSHTMLBeforeNavigate)
END_EVENT_TABLE()

wbWebBrowserWindow::wbWebBrowserWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    m_urlTextCtrl = NULL;
}

/// Create windows. Must be called outside of ctor for virtual functions
/// to work.
bool wbWebBrowserWindow::CreateWindows()
{
    CreateToolbar();

#ifdef __WXMAC__
    // Needs a positive size
    m_browserWindow = new wxWebKitCtrl(this, wbID_BROWSER_CTRL, wxEmptyString, wxDefaultPosition, wxSize(20, 20),
        /* wxNO_BORDER */ 0);
#elif defined(__WXMSW__)
    m_browserWindow = new wxIEHtmlWin(this, wbID_BROWSER_CTRL, wxDefaultPosition, wxDefaultSize,
        wxNO_BORDER );
#endif

    return true;
}

wxString wbWebBrowserWindow::GetCurrentURL() const
{
    return m_browserWindow->GetPropAsString(wxT("LocationURL"));
}

// Prepend http:// if necessary
void wbWebBrowserWindow::MakeRealURL(wxString& url)
{
    if (url.Find(wxT("://")) == -1 && url.Find(wxT("file:")) == -1)
        url = wxT("http://") + url;
}

void wbWebBrowserWindow::LoadInitialPage()
{
    wxString initialFile(GetInitialPage());
    initialFile.Replace(wxT("\\"), wxT("/"));
    initialFile = wxT("file:///") + initialFile;

    LoadPage(initialFile);
}

void wbWebBrowserWindow::OnSize(wxSizeEvent& event)
{
    if (m_browserWindow && m_toolBar)
    {
        wxSize clientSize = GetClientSize();
        wxSize toolBarSize = m_toolBar->GetSize();
        m_toolBar->SetSize(0, 0, clientSize.x, toolBarSize.y);

        // On Windows, setting the size can cause adjustment of the returned size, so
        // get the size again
        toolBarSize = m_toolBar->GetSize();

        m_browserWindow->SetSize(0, toolBarSize.y, clientSize.x, clientSize.y-toolBarSize.y);

        //        wxSize toolBarNewSize = m_toolBar->GetSize();
        //        printf("Client width: %d\n", clientSize.x);
        //        printf("Toolbar old and new widths: %d, %d\n", toolBarSize.x, toolBarNewSize.x);

        wxPoint pos = GetURLTextCtrl()->GetPosition();
        wxSize sz = GetURLTextCtrl()->GetSize();

        // int margin = 4;
        int margin = 2;

        GetURLTextCtrl()->SetSize(pos.x, pos.y, clientSize.x - pos.x - margin, sz.y);

    }
}

void wbWebBrowserWindow::OnEraseBackground(wxEraseEvent& event)
{
}

void wbWebBrowserWindow::OnIdle(wxIdleEvent& event)
{
#ifdef __WXMSW__
    if (GetBrowser() && GetURLTextCtrl() && FindFocus() != GetURLTextCtrl())
    {
        wxString currentURL = m_browserWindow->GetPropAsString(wxT("LocationURL"));
        wxString displayedURL = GetURLTextCtrl()->GetValue();
        if (currentURL != m_lastUrl && currentURL != displayedURL)
            GetURLTextCtrl()->SetValue(currentURL);
    }
#endif
    event.Skip();
}

bool wbWebBrowserWindow::LoadPage(const wxString& url)
{
#ifdef __WXMAC__
    wxString url1 = url;
    url1.Replace(wxT("é"), wxT("%E9"));
    MakeRealURL(url1);

    GetURLTextCtrl()->SetValue(url1);
    m_browserWindow->LoadURL(url1);
    return TRUE;
#elif defined(__WXMSW__)
    m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));

    wxString url1 = url;
    url1.Replace(wxT("é"), wxT("%E9"));

    GetURLTextCtrl()->SetValue(url1);
    m_browserWindow->LoadUrl(url1);
    return TRUE;
#endif
}

/// Called to add permanent (document-independent) tools to
/// the main toolbar for the main window or undocked window.
bool wbWebBrowserWindow::CreateToolbar()
{
    m_toolBar = CreateToolBarObject();

    AddToolBarTools(m_toolBar);
    AddURLControl(m_toolBar);

    m_toolBar->Realize();

    return true;
}

wxToolBarBase* wbWebBrowserWindow::CreateToolBarObject()
{
    return new wxToolBar(this, -1, wxDefaultPosition, wxSize(-1, -1), wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN);
}

/// Add toolbar tools
void wbWebBrowserWindow::AddToolBarTools(wxToolBarBase* toolBar)
{
    wxBitmap toolBarBitmaps[30];

    toolBarBitmaps[0] = wxBitmap(open_small_xpm);
    toolBarBitmaps[1] = wxBitmap(back_small_xpm);
    toolBarBitmaps[2] = wxBitmap(forward_small_xpm);
    toolBarBitmaps[3] = wxBitmap(home_small_xpm);
    toolBarBitmaps[4] = wxBitmap(browser_search_xpm);
    toolBarBitmaps[5] = wxBitmap(stop_small_xpm);
    toolBarBitmaps[6] = wxBitmap(refresh_small_xpm);
    toolBarBitmaps[7] = wxBitmap(browser_newwindow_xpm);
    toolBarBitmaps[8] = wxBitmap(weblink_tool_xpm);

    m_toolBar->SetToolBitmapSize(wxSize(16, 16));
    m_toolBar->AddTool(wbID_BROWSER_OPEN_URL, wxEmptyString, toolBarBitmaps[0], wxNullBitmap, wxITEM_NORMAL, _("Open URL"), _("Prompts for a web address to open"));
    m_toolBar->AddSeparator();
    m_toolBar->AddTool(wbID_BROWSER_GO_BACK, wxEmptyString, toolBarBitmaps[1], wxNullBitmap, wxITEM_NORMAL, _("Go back"), _("Goes back a page"));
    m_toolBar->AddTool(wbID_BROWSER_GO_FORWARD, wxEmptyString, toolBarBitmaps[2], wxNullBitmap, wxITEM_NORMAL, _("Go forward"), _("Goes forward a page"));
    m_toolBar->AddTool(wbID_BROWSER_STOP, wxEmptyString, toolBarBitmaps[5], wxNullBitmap, wxITEM_NORMAL, _("Stop"), _("Stops the current operation"));
    m_toolBar->AddTool(wbID_BROWSER_GO_HOME, wxEmptyString, toolBarBitmaps[3], wxNullBitmap, wxITEM_NORMAL, _("Go home"), _("Goes to the user's designated home page"));
    m_toolBar->AddTool(wbID_BROWSER_REFRESH, wxEmptyString, toolBarBitmaps[6], wxNullBitmap, wxITEM_NORMAL, _("Reload"), _("Reloads the current page"));
    m_toolBar->AddTool(wbID_BROWSER_NEW_WINDOW, wxEmptyString, toolBarBitmaps[7], wxNullBitmap, wxITEM_NORMAL, _("Show page in browser"), _("Shows the current page in an external browser"));

    m_toolBar->AddSeparator();
    m_toolBar->AddTool(wbID_BROWSER_SEARCH, wxEmptyString, toolBarBitmaps[4], wxNullBitmap, wxITEM_NORMAL, _("Search"), _("Shows the web search page"));
}

/// Add the URL control (usually the last one)
void wbWebBrowserWindow::AddURLControl(wxToolBarBase* toolBar)
{
    m_toolBar->AddSeparator();
    m_urlTextCtrl = new wbURLTextCtrl(m_toolBar, wbID_BROWSER_URL_CTRL, wxT(""), wxDefaultPosition, wxSize(100, -1));
    m_toolBar->AddControl(m_urlTextCtrl);
}


void wbWebBrowserWindow::OnBack(wxCommandEvent& event)
{
#if defined(__WXMSW__)
    m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));
#endif
    m_browserWindow->GoBack();
}

void wbWebBrowserWindow::OnForward(wxCommandEvent& event)
{
#if defined(__WXMSW__)
    m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));
#endif
    m_browserWindow->GoForward();
}

void wbWebBrowserWindow::OnHome(wxCommandEvent& event)
{
#ifdef __WXMAC__
    // FIXME: no Go Home?
    // For now, go to the app-designated home page.
    LoadInitialPage();
#elif defined(__WXMSW__)
    m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));
    m_browserWindow->GoHome();
#endif
}

void wbWebBrowserWindow::OnReload(wxCommandEvent& event)
{
#ifdef __WXMAC__
    m_browserWindow->Reload();
#elif defined(__WXMSW__)
    m_browserWindow->Refresh(wxIEHTML_REFRESH_NORMAL);
#endif
}

void wbWebBrowserWindow::OnOpenURL(wxCommandEvent& event)
{
//    wxString location = m_browserWindow->GetPropAsString(wxT("LocationURL"));
//    wxMessageBox(location);
    wxString url = wxGetTextFromUser(_("Please enter a URL"), _("Open URL"),
        wxEmptyString, this);
    if (!url.IsEmpty())
    {
#ifdef __WXMAC__
        MakeRealURL(url);
        m_browserWindow->LoadURL(url);
        m_browserWindow->SetFocus();
#elif defined(__WXMSW__)
        m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));
        m_browserWindow->LoadUrl(url);
        m_browserWindow->SetFocus();
#endif
    }
}

void wbWebBrowserWindow::OnStop(wxCommandEvent& event)
{
    m_browserWindow->Stop();
}

void wbWebBrowserWindow::OnSearch(wxCommandEvent& event)
{
    wxString searchEngine = GetSearchEngine();
    if (!searchEngine.IsEmpty() && searchEngine.Find(wxT("http://")) == wxNOT_FOUND)
        searchEngine = wxT("http://") + searchEngine;
#ifdef __WXMAC__
    if (searchEngine.IsEmpty())
        searchEngine = wxT("http://www.google.com");
    m_browserWindow->LoadURL(searchEngine);
    m_browserWindow->SetFocus();
#elif defined(__WXMSW__)
    if (!searchEngine.IsEmpty())
    {
        m_browserWindow->LoadUrl(searchEngine);
        m_browserWindow->SetFocus();
    }
    else
        m_browserWindow->GoSearch();
#endif
}

void wbWebBrowserWindow::OnURLEnter(wxCommandEvent& event)
{
#ifdef __WXMAC__
    wxString url = GetURLTextCtrl()->GetValue();
    if (!url.IsEmpty())
    {
        MakeRealURL(url);
        m_browserWindow->LoadURL(url);
        m_browserWindow->SetFocus();
    }

#elif defined(__WXMSW__)
    wxString url = GetURLTextCtrl()->GetValue();
    if (!url.IsEmpty())
    {
        m_lastUrl = m_browserWindow->GetPropAsString(wxT("LocationURL"));
        m_browserWindow->LoadUrl(url);
        m_browserWindow->SetFocus();
    }
#endif
}

#ifdef __WXMSW__
void wbWebBrowserWindow::OnMSHTMLBeforeNavigate(wxActiveXOldEvent& event)
{
    wxString url = event[wxT("Url")];
    if (url == wxT("about:blank"))
        url = wxEmptyString;
    m_urlTextCtrl->SetValue(url);
}
#endif

#ifdef __WXMAC__
void wbWebBrowserWindow::OnStateChanged(wxWebKitStateChangedEvent& myEvent)
{
    wxFrame* frame = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFrame)))
        p = p->GetParent();
    if (p)
        frame = wxDynamicCast(p, wxFrame);

    if (myEvent.GetState() == wxWEBKIT_STATE_NEGOTIATING)
    {
        if (frame && frame->GetStatusBar())
            frame->GetStatusBar()->SetStatusText(_("Contacting ") + myEvent.GetURL());
        m_urlTextCtrl->SetValue(myEvent.GetURL());
    }
    else if (myEvent.GetState() == wxWEBKIT_STATE_TRANSFERRING)
    {
        if (frame && frame->GetStatusBar())
            frame->GetStatusBar()->SetStatusText(_("Loading ") + myEvent.GetURL());
    }
    else if (myEvent.GetState() == wxWEBKIT_STATE_STOP)
    {
        m_lastUrl = myEvent.GetURL();
        m_urlTextCtrl->SetValue(m_lastUrl);
        if (frame && frame->GetStatusBar())
            frame->GetStatusBar()->SetStatusText(_("Load complete."));
//        SetTitle(mySafari->GetTitle());
    }
    else if (myEvent.GetState() == wxWEBKIT_STATE_FAILED)
    {
        if (frame && frame->GetStatusBar())
            frame->GetStatusBar()->SetStatusText(_("Failed to load ") + myEvent.GetURL());
    }
}
#endif

void wbWebBrowserWindow::OnNewWindow(wxCommandEvent& event)
{
    wxString displayedURL = GetURLTextCtrl()->GetValue();
    if (!displayedURL.IsEmpty())
        ViewInBrowser(displayedURL);
        // stViewHTMLFile(displayedURL);
}

void wbWebBrowserWindow::OnToolEnter(wxCommandEvent& event)
{
    wxWindow* parent = GetParent();
    while (parent && !parent->IsKindOf(CLASSINFO(wxFrame)))
    {
        parent = parent->GetParent();
    }
    wxFrame* frameParent = wxDynamicCast(parent, wxFrame);
    if (frameParent)
    {
        long id = event.GetInt();
        wxToolBarToolBase* tool = id == -1 ? (wxToolBarToolBase*)0 : m_toolBar->FindById(id);
        wxString help = tool ? tool->GetLongHelp() : wxString();
        frameParent->DoGiveHelp(help, id != -1);
    }
}

/*
 * wbURLTextCtrl
 */

IMPLEMENT_CLASS(wbURLTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(wbURLTextCtrl, wxTextCtrl)
    EVT_CHAR(wbURLTextCtrl::OnChar)
    EVT_SET_FOCUS(wbURLTextCtrl::OnSetFocus)
END_EVENT_TABLE()

wbURLTextCtrl::wbURLTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void wbURLTextCtrl::OnChar(wxKeyEvent& event)
{
    event.Skip();
}

void wbURLTextCtrl::OnSetFocus(wxFocusEvent& event)
{
    SetSelection(-1, -1);
}

void wbURLTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
#if 0
    wbWebBrowserWindow* parent = wxDynamicCast(GetParent()->GetParent(), wbWebBrowserWindow);
    if (parent)
    {
    }
#endif
    event.Skip();
}

