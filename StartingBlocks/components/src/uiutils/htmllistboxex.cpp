/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmllistboxex.cpp
// Purpose:     An HTML list box with extra functionality
// Author:      Julian Smart
// Modified by: 
// Created:     2019-10-22
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include <ctype.h>
#include "core/wxcompat.h"
#include "uiutils/htmllistboxex.h"
#include "uiutils/uiutils.h"

/*!
 * wxHtmlListBoxEx class
 */

int wxHtmlListBoxEx::sm_fontSizeIncrement = 0;

IMPLEMENT_CLASS(wxHtmlListBoxEx, wxHtmlListBox)

BEGIN_EVENT_TABLE(wxHtmlListBoxEx, wxHtmlListBox)
    EVT_LEFT_DOWN(wxHtmlListBoxEx::OnLeftDown)
    EVT_LEFT_UP(wxHtmlListBoxEx::OnLeftUp)
    EVT_LEFT_DCLICK(wxHtmlListBoxEx::OnLeftDoubleClick)
    EVT_KEY_DOWN(wxHtmlListBoxEx::OnKeyDown)
    EVT_CHAR(wxHtmlListBoxEx::OnChar)
END_EVENT_TABLE()

wxHtmlListBoxEx::wxHtmlListBoxEx(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    Create(parent, id, pos, size, style);
}

bool wxHtmlListBoxEx::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    wxHtmlListBox::Create(parent, id, pos, size, style);

    SetMargins(wxPoint(HiDPI::Scale(2, this), HiDPI::Scale(2, this)));

#if 0
    wxColour newBg(wxColour(230, 230, 230));
#endif

    wxColour newBg;
    if (UIUtilities::UsingDarkTheme())
        newBg = UIUtilities::GetGreySelectionBackgroundDarkTheme();
    else
        newBg = UIUtilities::GetGreySelectionBackground();
    SetSelectionBackground(newBg);

    return true;
}

wxHtmlListBoxEx::~wxHtmlListBoxEx()
{
}

void wxHtmlListBoxEx::Init()
{
    m_doubleClickDetected = false;
}

wxColour wxHtmlListBoxEx::GetSelectedTextBgColour(const wxColour& bg) const
{
    // Unfortunately can't return wxColour() to drawn transparently: consider changing our
    // copies of wxWidgets to do this.
    return GetSelectionBackground();
}

wxColour wxHtmlListBoxEx::GetSelectedTextColour(const wxColour& fg) const
{
    return wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
}

void wxHtmlListBoxEx::OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const
{
    // we need to render selected and current items differently
    const bool isSelected = IsSelected(n),
               isCurrent = IsCurrent(n);
    if ( isSelected || isCurrent )
    {
        if ( isSelected )
        {
            dc.SetBrush(wxBrush(GetSelectionBackground(), wxBRUSHSTYLE_SOLID));
        }
        else // !selected
        {
            dc.SetBrush(*wxTRANSPARENT_BRUSH);
        }

        wxPen darkPen(UIUtilities::GetGreySelectionOutline());

        dc.SetPen(*(isCurrent ? & darkPen : wxTRANSPARENT_PEN));

        dc.DrawRectangle(rect);
    }
    //else: do nothing for the normal items
}

void wxHtmlListBoxEx::OnLeftUp(wxMouseEvent& eventMouse)
{
    // This code ensures that we don't leave the left-up event to be picked
    // up by a different window, such as a help window which is shown
    // as a result of double-clicking and might receive a stray left-up event.
    if (m_doubleClickDetected)
    {
        m_doubleClickDetected = false;
#if wxCHECK_VERSION(2,9,0)
        int item = VirtualHitTest(eventMouse.GetPosition().y);
#else
        int item = HitTest(eventMouse.GetPosition());
#endif
        if ( item != wxNOT_FOUND )
        {
            // if item double-clicked was not yet selected, then treat
            // this event as a left-click instead
            if ( IsCurrent(item) )
            {
                wxCommandEvent event(wxEVT_COMMAND_LISTBOX_DOUBLECLICKED, GetId());
                event.SetEventObject(this);
                event.SetInt(item);

                (void)GetEventHandler()->ProcessEvent(event);
            }
            else
            {
                OnLeftDown(eventMouse);
            }
        }
    }
}

void wxHtmlListBoxEx::OnLeftDoubleClick(wxMouseEvent& event)
{
    m_doubleClickDetected = true;
}

void wxHtmlListBoxEx::OnLeftDown(wxMouseEvent& event)
{
    m_doubleClickDetected = false;

    event.Skip();
}

void wxHtmlListBoxEx::OnKeyDown(wxKeyEvent& event)
{
    if (GetSelection() != wxNOT_FOUND && event.GetKeyCode() == WXK_RETURN)
    {
        wxCommandEvent evt(wxEVT_COMMAND_LISTBOX_DOUBLECLICKED, GetId());
        evt.SetEventObject(this);
        evt.SetInt(GetSelection());

        (void)GetEventHandler()->ProcessEvent(evt);
    }
    else
        event.Skip();
}

void wxHtmlListBoxEx::OnChar(wxKeyEvent& event)
{
    if (isascii(event.GetKeyCode()))
    {
    }
    else
        event.Skip();
}

wxString wxHtmlListBoxEx::GetFontSizeSpec(int addSize)
{
    wxString fontSpec;
    int inc = GetFontSizeIncrement() + addSize;
    if (inc != 0)
    {
        fontSpec << wxT(" size=");
        if (inc > 0)
            fontSpec << wxT("+");
        fontSpec << inc;
    }
    return fontSpec;
}
