/////////////////////////////////////////////////////////////////////////////
// Name:        search.cpp
// Purpose:     Search windows
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmsearch.cpp,v 1.2 2005/12/20 09:00:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmprojman.h"
#include "guide/pmsearch.h"

/*
 * Search controls container window
 */

IMPLEMENT_CLASS(pmSearchContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pmSearchContainerWindow, wxWindow)
    EVT_SIZE(pmSearchContainerWindow::OnSize)
    EVT_TEXT_ENTER(pmID_SEARCH_EDIT_CTRL, pmSearchContainerWindow::OnSearchEnter)
    EVT_BUTTON(pmID_SEARCH_GO, pmSearchContainerWindow::OnSearchGo)
    EVT_BUTTON(pmID_SEARCH_FIRST, pmSearchContainerWindow::OnSearchFirst)
    EVT_BUTTON(pmID_SEARCH_NEXT, pmSearchContainerWindow::OnSearchNext)
    EVT_BUTTON(pmID_SEARCH_PREVIOUS, pmSearchContainerWindow::OnSearchPrevious)
    EVT_BUTTON(pmID_SEARCH_LAST, pmSearchContainerWindow::OnSearchLast)
    EVT_BUTTON(pmID_SEARCH_OPTIONS, pmSearchContainerWindow::OnSearchOptions)

    EVT_UPDATE_UI(pmID_SEARCH_FIRST, pmSearchContainerWindow::OnUpdateSearchFirst)
    EVT_UPDATE_UI(pmID_SEARCH_NEXT, pmSearchContainerWindow::OnUpdateSearchNext)
    EVT_UPDATE_UI(pmID_SEARCH_PREVIOUS, pmSearchContainerWindow::OnUpdateSearchPrevious)
    EVT_UPDATE_UI(pmID_SEARCH_LAST, pmSearchContainerWindow::OnUpdateSearchLast)

END_EVENT_TABLE()

pmSearchContainerWindow::pmSearchContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxWindow(parent, id, pos, size, style)
{
    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    this->SetFont(font);

    m_editCtrl = new pmSearchTextCtrl(this, pmID_SEARCH_EDIT_CTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize,
      wxTE_PROCESS_ENTER);
    m_editCtrl->SetToolTip(_("Type your search text and press <return> or Go"));

    m_goButton = new wxButton(this, pmID_SEARCH_GO, _("Go"), wxDefaultPosition, wxDefaultSize, 0);
    m_goButton->SetToolTip(_("Start the search"));

    m_firstButton = new wxButton(this, pmID_SEARCH_FIRST, _T("|<"), wxDefaultPosition, wxDefaultSize, 0);

    wxString msg;
    wxString appTitle(pmGetProjectManager().GetAppTitle());

    msg.Printf(_("Go to the first document that %s found"), (const wxChar*) appTitle);
    m_firstButton->SetToolTip(msg);

    m_previousButton = new wxButton(this, pmID_SEARCH_PREVIOUS, _T("<<"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the previous document that %s found"), (const wxChar*) appTitle);
    m_previousButton->SetToolTip(msg);

    m_nextButton = new wxButton(this, pmID_SEARCH_NEXT, _T(">>"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the next document that %s found"), (const wxChar*) appTitle);
    m_nextButton->SetToolTip(msg);

    m_lastButton = new wxButton(this, pmID_SEARCH_LAST, _T(">|"), wxDefaultPosition, wxDefaultSize, 0);

    msg.Printf(_("Go to the last document that %s found"), (const wxChar*) appTitle);
    m_lastButton->SetToolTip(msg);

    m_optionsButton = new wxButton(this, pmID_SEARCH_OPTIONS, _T("..."), wxDefaultPosition, wxDefaultSize, 0);
    m_optionsButton->SetToolTip(_("Edit the search settings"));

//    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
//    m_editCtrl->SetFont(font);
}

pmSearchContainerWindow::~pmSearchContainerWindow()
{
}

void pmSearchContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    // wxRect clientRect(0, 0, sz.x, sz.y);

    int xMargin = 4;
    int yMargin = 4;

    if (m_editCtrl)
    {
        int buttonSpacing = 2;
        int buttonWidth = 30;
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

void pmSearchContainerWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
}

void pmSearchContainerWindow::OnSearchEnter(wxCommandEvent& event)
{
    wxTextCtrl* editCtrl = (wxTextCtrl*) FindWindow(pmID_SEARCH_EDIT_CTRL);
    wxString str = editCtrl->GetValue();

    pmGetProjectManager().Search(str);
}

void pmSearchContainerWindow::OnSearchGo(wxCommandEvent& event)
{
    wxTextCtrl* editCtrl = (wxTextCtrl*) FindWindow(pmID_SEARCH_EDIT_CTRL);
    wxString str = editCtrl->GetValue();

    pmGetProjectManager().Search(str);
}

void pmSearchContainerWindow::OnSearchFirst(wxCommandEvent& event)
{
    pmGetProjectManager().SearchFirst();
}

void pmSearchContainerWindow::OnSearchLast(wxCommandEvent& event)
{
    pmGetProjectManager().SearchLast();
}

void pmSearchContainerWindow::OnSearchPrevious(wxCommandEvent& event)
{
    pmGetProjectManager().SearchPrevious();
}

void pmSearchContainerWindow::OnSearchNext(wxCommandEvent& event)
{
    pmGetProjectManager().SearchNext();
}

void pmSearchContainerWindow::OnSearchOptions(wxCommandEvent& event)
{
    // TODO
    //pmGetProjectManager().SearchOptions(pmGetApp().GetTopWindow());
}

void pmSearchContainerWindow::OnUpdateSearchFirst(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchFirst() );
}

void pmSearchContainerWindow::OnUpdateSearchLast(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchLast() );
}

void pmSearchContainerWindow::OnUpdateSearchPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchPrevious() );
}

void pmSearchContainerWindow::OnUpdateSearchNext(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchNext() );
}

IMPLEMENT_CLASS(pmSearchTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmSearchTextCtrl, wxTextCtrl)
//    EVT_KILL_FOCUS(pmSearchTextCtrl::OnKillFocus)
    EVT_TEXT_ENTER(pmID_SEARCH_EDIT_CTRL, pmSearchTextCtrl::OnEnterKey)
END_EVENT_TABLE()

pmSearchTextCtrl::pmSearchTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
       wxTextCtrl(parent, id, value, pos, size, style)
{
}

// For when the focus leaves the edit control: hide the edit control.
/*
void pmSearchTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    pmHeaderWindow* parent = (pmHeaderWindow*) GetParent();
    parent->HideEditCtrl();

    // Allow the edit control to process this event too
    event.Skip();
}
*/

void pmSearchTextCtrl::OnEnterKey(wxCommandEvent& event)
{
    wxString str = GetValue();

    pmGetProjectManager().Search(str);
}
