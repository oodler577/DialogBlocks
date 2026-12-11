/////////////////////////////////////////////////////////////////////////////
// Name:        pxwelcome.cpp
// Purpose:     Welcome window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxwelcome.cpp,v 1.2 2005/12/20 09:00:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxprojman.h"
#include "pixie/pxwelcome.h"
#include "pixie/pxutils.h"

/*
 * pxWelcomeWindow paints a pretty background and has some introductory text and buttons.
 */

IMPLEMENT_CLASS(pxWelcomeWindow, wxWindow)

BEGIN_EVENT_TABLE(pxWelcomeWindow, wxWindow)
    EVT_PAINT(pxWelcomeWindow::OnPaint)
    EVT_SIZE(pxWelcomeWindow::OnSize)
END_EVENT_TABLE()

pxWelcomeWindow::pxWelcomeWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    SetBackgroundColour(wxColour(140, 172, 179)); // blue-grey

    wxString appTitle = pxGetProjectManager().GetAppTitle();
    wxString msg(wxString::Format(_("Welcome to %s!"), (const wxChar*) appTitle));
    SetHelpText(msg);
}

void pxWelcomeWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);

    if (m_bitmap.Ok())
    {
        CentreBitmap(dc, m_bitmap);
    }
}

void pxWelcomeWindow::OnSize(wxSizeEvent& event)
{
    Refresh(TRUE);
}

void pxWelcomeWindow::CentreBitmap(wxDC& dc, wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    wxSize sz = GetSize();

    int x = wxMax(0, (sz.x - w)/2);
    int y = wxMax(0, (sz.y - h)/2);

    dc.DrawBitmap(bitmap, x, y);
}

