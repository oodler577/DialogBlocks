/////////////////////////////////////////////////////////////////////////////
// Name:        besttoolbar.cpp
// Purpose:     A class derived from wxToolBar or wxAuiToolBar depending on
//              which is better for a given platform.
// Author:      Julian Smart
// Modified by:
// Created:     2014-09-11
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/sysopt.h"

#include "uiutils/besttoolbar.h"

IMPLEMENT_CLASS(wxBestToolBar, BESTTOOLBARCLASS)

wxBestToolBar::wxBestToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style):
    BESTTOOLBARCLASS(parent, id, pos, sz, style)
{
    Init();
}

wxBestToolBar::~wxBestToolBar()
{
}

bool wxBestToolBar::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    return BESTTOOLBARCLASS::Create(parent, id, pos, sz, style);
}

wxSize wxBestToolBar::DoGetBestSize() const
{
#if BESTTOOLBAR_ISAUI
    return wxSize(GetSize().x, GetMinSize().y);
#else
    return wxToolBar::DoGetBestSize();
#endif
}

void wxBestToolBar::AddTool(int tool_id,
                 const wxString& label,
                 const wxBitmap& bitmap,
                 const wxBitmap& disabled_bitmap,
                 wxItemKind kind,
                 const wxString& short_help_string,
                 const wxString& long_help_string)
{
#if BESTTOOLBAR_ISAUI

#if wxCHECK_VERSION(3,1,4) && defined(__WXMAC__)
    // Work around the fact that XPMs break bitmaps in wxOSX 3.1.4, by
    // drawing into a new bitmap and converting it to the disabled bitmap
    if (!disabled_bitmap.IsOk() && wxSystemOptions::GetOptionInt(wxT("osx.auitoolbar.nodisabled")) == 1)
    {
        wxBitmap newBitmap(bitmap.GetScaledWidth(), bitmap.GetScaledHeight());
        {
            wxMemoryDC dc;
            dc.SelectObject(newBitmap);
            dc.SetBackground(wxBrush(wxColour(192,192,192)));
            dc.Clear();
            dc.DrawBitmap(bitmap, 0, 0, true);
            dc.SelectObject(wxNullBitmap);
        }
        wxBitmap disabledBitmap = newBitmap.ConvertToDisabled();
        BESTTOOLBARCLASS::AddTool(tool_id, label, bitmap, disabledBitmap, kind, short_help_string, long_help_string, NULL);
    }
    else
#endif
        BESTTOOLBARCLASS::AddTool(tool_id, label, bitmap, disabled_bitmap, kind, short_help_string, long_help_string, NULL);

#else
    BESTTOOLBARCLASS::AddTool(tool_id, label, bitmap, disabled_bitmap, kind, short_help_string, long_help_string);
#endif
}

void wxBestToolBar::AddTool(int toolId, const wxString& label, const wxBitmap& bitmap1, const wxString& shortHelpString,
        wxItemKind kind)
{
    AddTool(toolId, label, bitmap1, wxNullBitmap, kind, shortHelpString);
}
