/////////////////////////////////////////////////////////////////////////////
// Name:        pmwelcome.cpp
// Purpose:     Welcome window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmwelcome.cpp,v 1.2 2005/12/20 09:00:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmprojman.h"
#include "guide/pmwelcome.h"
#include "guide/pmutils.h"

/*
 * pmWelcomeWindow paints a pretty background and has some introductory text and buttons.
 */

IMPLEMENT_CLASS(pmWelcomeWindow, wxWindow)

BEGIN_EVENT_TABLE(pmWelcomeWindow, wxWindow)
    EVT_PAINT(pmWelcomeWindow::OnPaint)
    EVT_SIZE(pmWelcomeWindow::OnSize)
END_EVENT_TABLE()

pmWelcomeWindow::pmWelcomeWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    SetBackgroundColour(wxColour(140, 172, 179)); // blue-grey

    wxString appTitle = pmGetProjectManager().GetAppTitle();
    wxString msg(wxString::Format(_("Welcome to %s!"), (const wxChar*) appTitle));
    SetHelpText(msg);
}

void pmWelcomeWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);

    if (m_bitmap.Ok())
    {
        CentreBitmap(dc, m_bitmap);
    }
}

void pmWelcomeWindow::OnSize(wxSizeEvent& event)
{
    Refresh(TRUE);
}

void pmWelcomeWindow::CentreBitmap(wxDC& dc, wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    wxSize sz = GetSize();

    int x = wxMax(0, (sz.x - w)/2);
    int y = wxMax(0, (sz.y - h)/2);

    dc.DrawBitmap(bitmap, x, y);
}

