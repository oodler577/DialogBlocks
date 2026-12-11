/////////////////////////////////////////////////////////////////////////////
// Name:        splitwin.cpp
// Purpose:     Splitter window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmsplitwin.cpp,v 1.1 2005/12/01 06:51:03 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmsplitwin.h"

BEGIN_EVENT_TABLE(pmSplitterWindow, wxSplitterWindow)
    EVT_SIZE(pmSplitterWindow::OnSize)
//    EVT_ERASE_BACKGROUND(pmSplitterWindow::OnEraseBackground)
END_EVENT_TABLE()

pmSplitterWindow::pmSplitterWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxSplitterWindow(parent, id, pos, size, style)
{
}

void pmSplitterWindow::OnUnsplit(wxWindow* removed)
{
}

void pmSplitterWindow::OnSize(wxSizeEvent& event)
{
    wxSplitterWindow::OnSize(event);
}

void pmSplitterWindow::OnEraseBackground(wxEraseEvent& event)
{
}
