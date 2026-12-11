/////////////////////////////////////////////////////////////////////////////
// Name:        splitwin.cpp
// Purpose:     Splitter window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxsplitwin.cpp,v 1.1 2005/12/01 06:51:03 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxsplitwin.h"

BEGIN_EVENT_TABLE(pxSplitterWindow, wxSplitterWindow)
    EVT_SIZE(pxSplitterWindow::OnSize)
//    EVT_ERASE_BACKGROUND(pxSplitterWindow::OnEraseBackground)
END_EVENT_TABLE()

pxSplitterWindow::pxSplitterWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxSplitterWindow(parent, id, pos, size, style)
{
}

void pxSplitterWindow::OnUnsplit(wxWindow* removed)
{
}

void pxSplitterWindow::OnSize(wxSizeEvent& event)
{
    wxSplitterWindow::OnSize(event);
}

void pxSplitterWindow::OnEraseBackground(wxEraseEvent& event)
{
}
