/////////////////////////////////////////////////////////////////////////////
// Name:        bmpbuttonminimal.cpp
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

#include "pch/pch.h"

#include "uiutils/bmpbuttonminimal.h"

/*
 * A small bitmap button control.
 */

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
BEGIN_EVENT_TABLE(wxBitmapButtonMinimal, wxStaticBitmap)
#else
BEGIN_EVENT_TABLE(wxBitmapButtonMinimal, wxBitmapButton)
#endif
#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
    EVT_MOUSE_EVENTS(wxBitmapButtonMinimal::OnMouseEvent)
#endif
END_EVENT_TABLE()

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
IMPLEMENT_DYNAMIC_CLASS(wxBitmapButtonMinimal, wxStaticBitmap)
#else
IMPLEMENT_DYNAMIC_CLASS(wxBitmapButtonMinimal, wxBitmapButton)
#endif

bool wxBitmapButtonMinimal::Create(wxWindow* parent, wxWindowID id, const wxBitmap& bitmap, const wxPoint& pos, const wxSize& size, long style,
            const wxValidator& validator)
{
    style |= wxNO_BORDER;
    bool success =
#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
        wxStaticBitmap::Create(parent, id, bitmap, pos, size, style);
    SetValidator(validator);
#else
        wxBitmapButton::Create(parent, id, bitmap, pos, size, style, validator);
#endif
    return success;
}

#if wxUSE_GENERIC_BITMAPBUTTONMINIMAL
void wxBitmapButtonMinimal::OnMouseEvent(wxMouseEvent& event)
{
    if (event.ButtonUp())
    {
        wxCommandEvent cmdEvent(wxEVT_COMMAND_BUTTON_CLICKED, GetId());
        cmdEvent.SetEventObject(this);
        GetEventHandler()->ProcessEvent(cmdEvent);
    }
}

#endif
