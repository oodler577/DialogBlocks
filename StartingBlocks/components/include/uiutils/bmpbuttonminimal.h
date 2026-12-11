/////////////////////////////////////////////////////////////////////////////
// Name:        bmpbuttonminimal.h
// Purpose:     A version of wxBitmapButton that's as compact as possible
//              on all platforms. On wxGTK, it's implemented using
//              wxStaticBitmap.
// Author:      Julian Smart
// Modified by:
// Created:     2008-07-06
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_BITMAPBUTTONMINIMAL_H_
#define _WX_BITMAPBUTTONMINIMAL_H_

#ifdef __WXGTK__
#define wxUSE_GENERIC_BITMAPBUTTONMINIMAL 1
#else
#define wxUSE_GENERIC_BITMAPBUTTONMINIMAL 0
#endif

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
#include "wx/statbmp.h"
#else
#include "wx/bmpbuttn.h"
#endif


/*!
 * A small bitmap button control.
 */

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
class wxBitmapButtonMinimal: public wxStaticBitmap
#else
class wxBitmapButtonMinimal: public wxBitmapButton
#endif
{
    DECLARE_DYNAMIC_CLASS(wxBitmapButtonMinimal)
public:
    wxBitmapButtonMinimal() { }

    wxBitmapButtonMinimal(wxWindow* parent, wxWindowID id, const wxBitmap& bitmap, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBORDER_NONE,
        const wxValidator& validator = wxDefaultValidator)
    {
        Create(parent, id, bitmap, pos, size, style);
    }

    bool Create(wxWindow* parent, wxWindowID id, const wxBitmap& bitmap, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBORDER_NONE,
        const wxValidator& validator = wxDefaultValidator);

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
    void OnMouseEvent(wxMouseEvent& event);

    void SetBitmapLabel(const wxBitmap& label) { SetBitmap(label); }
#endif

protected:

DECLARE_EVENT_TABLE()
};

#endif
    // _WX_BITMAPBUTTONMINIMAL_H_

