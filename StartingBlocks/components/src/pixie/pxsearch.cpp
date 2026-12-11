/////////////////////////////////////////////////////////////////////////////
// Name:        search.cpp
// Purpose:     Search windows
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxsearch.cpp,v 1.2 2005/12/20 09:00:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxprojman.h"
#include "pixie/pxsearch.h"

/*
 * Search controls container window
 */

IMPLEMENT_CLASS(pxSearchContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pxSearchContainerWindow, wxWindow)
    EVT_SIZE(pxSearchContainerWindow::OnSize)
    EVT_TEXT_ENTER(pxID_SEARCH_EDIT_CTRL, pxSearchContainerWindow::OnSearchEnter)
    EVT_BUTTON(pxID_SEARCH_GO, pxSearchContainerWindow::OnSearchGo)
    EVT_BUTTON(pxID_SEARCH_FIRST, pxSearchContainerWindow::OnSearchFirst)
    EVT_BUTTON(pxID_SEARCH_NEXT, pxSearchContainerWindow::OnSearchNext)
    EVT_BUTTON(pxID_SEARCH_PREVIOUS, pxSearchContainerWindow::OnSearchPrevious)
    EVT_BUTTON(pxID_SEARCH_LAST, pxSearchContainerWindow::OnSearchLast)
    EVT_BUTTON(pxID_SEARCH_OPTIONS, pxSearchContainerWindow::OnSearchOptions)

    EVT_UPDATE_UI(pxID_SEARCH_FIRST, pxSearchContainerWindow::OnUpdateSearchFirst)
    EVT_UPDATE_UI(pxID_SEARCH_NEXT, pxSearchContainerWindow::OnUpdateSearchNext)
    EVT_UPDATE_UI(pxID_SEARCH_PREVIOUS, pxSearchContainerWindow::OnUpdateSearchPrevious)
    EVT_UPDATE_UI(pxID_SEARCH_LAST, pxSearchContainerWindow::OnUpdateSearchLast)

END_EVENT_TABLE()

pxSearchContainerWindow::pxSearchContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxWindow(parent, id, pos, size, style)
{
    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    this->SetFont(font);

    m_editCtrl = new pxSearchTextCtrl(this, pxID_SEARCH_EDIT_CTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize,
      wxTE_PROCESS_ENTER);
    m_editCtrl->SetToolTip(_("Type your search text and press <return> or Go"));

    m_goButton = new wxButton(this, pxID_SEARCH_GO, _("Go"), wxDefaultPosition, wxDefaultSize, 0);
    m_goButton->SetToolTip(_("Start the search"));

    m_firstButton = new wxButton(this, pxID_SEARCH_FIRST, _T("|<"), wxDefaultPosition, wxDefaultSize, 0);

    wxString msg;
    wxString appTitle(pxGetProjectManager().GetAppTitle());

    msg.Printf(_("Go to the first document that %s found"), (const wxChar*) appTitle);
    m_firstButton->SetToolTip(msg);

    m_previousButton = new wxButton(this, pxID_SEARCH_PREVIOUS, _T("<<"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the previous document that %s found"), (const wxChar*) appTitle);
    m_previousButton->SetToolTip(msg);

    m_nextButton = new wxButton(this, pxID_SEARCH_NEXT, _T(">>"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the next document that %s found"), (const wxChar*) appTitle);
    m_nextButton->SetToolTip(msg);

    m_lastButton = new wxButton(this, pxID_SEARCH_LAST, _T(">|"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the last document that %s found"), (const wxChar*) appTitle);
    m_lastButton->SetToolTip(msg);

    m_optionsButton = new wxButton(this, pxID_SEARCH_OPTIONS, _T("..."), wxDefaultPosition, wxDefaultSize, 0);
    m_optionsButton->SetToolTip(_("Edit the search settings"));

//    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
//    m_editCtrl->SetFont(font);
}

pxSearchContainerWindow::~pxSearchContainerWindow()
{
}

void pxSearchContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    // wxRect clientRect(0, 0, sz.x, sz.y);

    int xMargin = HiDPI::Scale(4, this);
    int yMargin = HiDPI::Scale(4, this);

    if (m_editCtrl)
    {
        int buttonSpacing = HiDPI::Scale(2, this);
        int buttonWidth = HiDPI::Scale(30, this);
        int buttonHeight = sz.y - 2*yMargin;

        int y = yMargin;
        int x = sz.x - 2*xMargin - buttonWidth;

        m_optionsButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonWidth - buttonSpacing;

        m_lastButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonWidth - buttonSpacing;

        m_nextButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonWidth - buttonSpacing;

        m_previousButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonWidth - buttonSpacing;

        m_firstButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonWidth - buttonSpacing;

        m_goButton->SetSize(x, y, buttonWidth, buttonHeight);
        x = x - buttonSpacing;

//        m_editCtrl->SetSize(xMargin, yMargin, sz.x - 120, sz.y - 2*yMargin);
        m_editCtrl->SetSize(xMargin, yMargin, x - xMargin, sz.y - 2*yMargin);
    }
}

void pxSearchContainerWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
}

void pxSearchContainerWindow::OnSearchEnter(wxCommandEvent& event)
{
    wxTextCtrl* editCtrl = (wxTextCtrl*) FindWindow(pxID_SEARCH_EDIT_CTRL);
    wxString str = editCtrl->GetValue();

    pxGetProjectManager().Search(str);
}

void pxSearchContainerWindow::OnSearchGo(wxCommandEvent& event)
{
    wxTextCtrl* editCtrl = (wxTextCtrl*) FindWindow(pxID_SEARCH_EDIT_CTRL);
    wxString str = editCtrl->GetValue();

    pxGetProjectManager().Search(str);
}

void pxSearchContainerWindow::OnSearchFirst(wxCommandEvent& event)
{
    pxGetProjectManager().SearchFirst();
}

void pxSearchContainerWindow::OnSearchLast(wxCommandEvent& event)
{
    pxGetProjectManager().SearchLast();
}

void pxSearchContainerWindow::OnSearchPrevious(wxCommandEvent& event)
{
    pxGetProjectManager().SearchPrevious();
}

void pxSearchContainerWindow::OnSearchNext(wxCommandEvent& event)
{
    pxGetProjectManager().SearchNext();
}

void pxSearchContainerWindow::OnSearchOptions(wxCommandEvent& event)
{
    // TODO
    //pxGetProjectManager().SearchOptions(pxGetApp().GetTopWindow());
}

void pxSearchContainerWindow::OnUpdateSearchFirst(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchFirst() );
}

void pxSearchContainerWindow::OnUpdateSearchLast(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchLast() );
}

void pxSearchContainerWindow::OnUpdateSearchPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchPrevious() );
}

void pxSearchContainerWindow::OnUpdateSearchNext(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchNext() );
}

IMPLEMENT_CLASS(pxSearchTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxSearchTextCtrl, wxTextCtrl)
//    EVT_KILL_FOCUS(pxSearchTextCtrl::OnKillFocus)
    EVT_TEXT_ENTER(pxID_SEARCH_EDIT_CTRL, pxSearchTextCtrl::OnEnterKey)
END_EVENT_TABLE()

pxSearchTextCtrl::pxSearchTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
       wxTextCtrl(parent, id, value, pos, size, style)
{
}

// For when the focus leaves the edit control: hide the edit control.
/*
void pxSearchTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    pxHeaderWindow* parent = (pxHeaderWindow*) GetParent();
    parent->HideEditCtrl();

    // Allow the edit control to process this event too
    event.Skip();
}
*/

void pxSearchTextCtrl::OnEnterKey(wxCommandEvent& event)
{
    wxString str = GetValue();

    pxGetProjectManager().Search(str);
}
