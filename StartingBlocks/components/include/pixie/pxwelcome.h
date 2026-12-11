/////////////////////////////////////////////////////////////////////////////
// Name:        pxwelcome.h
// Purpose:     'Welcome' tool view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxwelcome.h,v 1.1 2005/12/01 06:50:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMWELCOME_H_
#define _PM_PMWELCOME_H_

#include "pixie/pxprojman.h"

/*!
 * pxWelcomeWindow paints a pretty background and has some introductory text and buttons.
 */

class pxWelcomeWindow: public wxWindow
{
DECLARE_CLASS(pxWelcomeWindow)
public:
    pxWelcomeWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void CentreBitmap(wxDC& dc, wxBitmap& bitmap);

    void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }
    wxBitmap& GetBitmap() { return m_bitmap; }

protected:
    wxBitmap    m_bitmap;

DECLARE_EVENT_TABLE()
};
#endif
    // _PM_PMWELCOME_H_

