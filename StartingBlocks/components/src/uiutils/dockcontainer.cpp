/////////////////////////////////////////////////////////////////////////////
// Name:        dockcontainer.cpp
// Purpose:     Contains a window that can be undocked from this one.
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-12
// RCS-ID:      $Id: dockcontainer.cpp,v 1.6 2008/01/11 15:10:01 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/settings.h"

#include "uiutils/dockcontainer.h"

wxDockContainerWindow* wxDockContainerWindow::sm_currentFullScreenContainer = NULL;

/*
 * wxDockContainerWindow implementation
 */

IMPLEMENT_CLASS(wxDockContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(wxDockContainerWindow, wxWindow)
    EVT_PAINT(wxDockContainerWindow::OnPaint)
    EVT_SIZE(wxDockContainerWindow::OnSize)
    //EVT_ERASE_BACKGROUND(wxDockContainerWindow::OnEraseBackground)
    EVT_LEFT_DOWN(wxDockContainerWindow::OnLeftClick)
END_EVENT_TABLE()

wxDockContainerWindow::wxDockContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

bool wxDockContainerWindow::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxWindow::Create(parent, id, pos, size, style|wxFULL_REPAINT_ON_RESIZE);

    return true;
}

wxDockContainerWindow::~wxDockContainerWindow()
{
    if (!IsDocked())
        Dock();

    if (this == sm_currentFullScreenContainer)
        sm_currentFullScreenContainer = NULL;
}

void wxDockContainerWindow::Init()
{
    m_dockWindow = NULL;
    m_docked = true;
    m_fullScreen = false;
    m_undockedFrame = NULL;
}

// Define the repainting behaviour
void wxDockContainerWindow::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    if (IsDocked())
        return;

    dc.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));

    wxRect rect(GetClientRect());

    wxString text(_("This tool is currently undocked. Click to dock the window."));

    wxCoord tx, ty;
    dc.GetTextExtent(text, & tx, & ty);
    int x = wxMax(5, (rect.GetWidth() - tx)/2);
    int y = (rect.GetHeight() - ty)/2;
    dc.DrawText(text, x, y);
}

void wxDockContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
}

void wxDockContainerWindow::OnSize(wxSizeEvent& event)
{
    if (m_dockWindow && IsDocked())
        m_dockWindow->SetSize(GetClientRect());
}

void wxDockContainerWindow::OnLeftClick(wxMouseEvent& event)
{
    if (!IsDocked())
        Dock();
}

/// Make full screen or normal
bool wxDockContainerWindow::ToggleFullScreen()
{
    if (IsFullScreen())
    {
        Dock();
    }
    else
    {
        MakeFullScreen();
    }

    return true;
}

/// Make full screen
bool wxDockContainerWindow::MakeFullScreen()
{
    if (IsFullScreen())
        return false;

    if (!IsDocked())
    {
        if (m_undockedFrame)
        {
            sm_currentFullScreenContainer = this;

            SetFullScreen(true);
            m_undockedFrame->ShowFullScreen(true);
            m_undockedFrame->SendSizeEvent();
            return true;
        }
        else
            return false;
    }
    else
        return Undock(true);
}

/// Dock the child window to the parent window
bool wxDockContainerWindow::Dock()
{
    wxASSERT( !IsDocked() );

    if (IsDocked())
        return false;

    // reparent content window and close frame
    if (GetUndockedFrame())
    {
#ifdef __WXMAC__
        // Causes a display glitch on Windows; may only be required on Mac
        GetUndockedFrame()->ShowFullScreen(false);
#endif
        GetUndockedFrame()->SetDockContainerWindow(NULL);
        GetDockWindow()->Reparent(this);
        GetDockWindow()->SetSize(GetClientRect());
        GetUndockedFrame()->Destroy();
        SetUndockedFrame(NULL);
    }

    if (sm_currentFullScreenContainer == this)
        sm_currentFullScreenContainer = NULL;

    SetDocked(true);
    SetFullScreen(false);

    return true;
}

/// Undock the child window from the parent window
bool wxDockContainerWindow::Undock(bool makeFullScreen)
{
    wxASSERT( IsDocked() );
    if (!IsDocked())
        return false;

    // create frame and reparent content window
    wxDockContainerFrame* frame = CreateUndockedFrame(wxTheApp->GetTopWindow());
    SetUndockedFrame(frame);

    frame->SetDockContainerWindow(this);
    frame->SetContentWindow(GetDockWindow());

    GetDockWindow()->Reparent(frame);

    if (makeFullScreen)
    {
        SetFullScreen(true);
        frame->ShowFullScreen(true);
    }

    frame->Show(true);

    SetDocked(false);

    frame->GetContentWindow()->SetFocus();

    sm_currentFullScreenContainer = this;

    return true;
}

/// Provide a title
wxString wxDockContainerWindow::GetUndockedFrameTitle()
{
    wxString title = wxTheApp->GetAppName() + wxT(" ") + _("Tool");
    return title;
}

/// Optionally create a different kind of frame
wxDockContainerFrame* wxDockContainerWindow::CreateUndockedFrame(wxWindow* parent)
{
    wxDockContainerFrame* frame = new wxDockContainerFrame(parent, wxID_ANY, GetUndockedFrameTitle(), wxDefaultPosition, wxSize(500, 400));
    wxFrame* topWindow = wxDynamicCast(wxTheApp->GetTopWindow(), wxFrame);
    if (topWindow)
        frame->SetIcon(topWindow->GetIcon());
    return frame;
}

/*!
 * The dock frame
 */

IMPLEMENT_CLASS(wxDockContainerFrame, wxFrame)

BEGIN_EVENT_TABLE(wxDockContainerFrame, wxFrame)
    EVT_CLOSE(wxDockContainerFrame::OnClose)
END_EVENT_TABLE()

wxDockContainerFrame::wxDockContainerFrame(wxWindow *parent, wxWindowID id, const wxString& title,
        const wxPoint& pos, const wxSize& size, long style)
{
    Create(parent, id, title, pos, size, style);
}

wxDockContainerFrame::~wxDockContainerFrame()
{
}

bool wxDockContainerFrame::Create(wxWindow *parent, wxWindowID id, const wxString& title,
    const wxPoint& pos, const wxSize& size, long style)
{
    wxFrame::Create(parent, id, title, pos, size, style);

    return true;
}

void wxDockContainerFrame::Init()
{
    m_containerWindow = NULL;
    m_contentWindow = NULL;
}

void wxDockContainerFrame::OnClose(wxCloseEvent& event)
{
    if (m_containerWindow)
        m_containerWindow->Dock();
}
