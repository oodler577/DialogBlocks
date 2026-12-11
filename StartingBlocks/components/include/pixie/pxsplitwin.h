/////////////////////////////////////////////////////////////////////////////
// Name:        pxsplitwin.h
// Purpose:     UI framework main splitter window class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxsplitwin.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSPLITWIN_H_
#define _PM_PMSPLITWIN_H_

#include "wx/splitter.h"

/*
 * A splitter window. Actually, this does precisely nothing
 * more than wxSplitterWindow so should be removed.
 */

class pxSplitterWindow: public wxSplitterWindow
{
  public:
    pxSplitterWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

    void OnUnsplit(wxWindow* removed);

    void OnSize(wxSizeEvent& event);
    void OnEraseBackground(wxEraseEvent& event);

DECLARE_EVENT_TABLE()
};

#endif
  // _PM_PMSPLITWIN_H_

