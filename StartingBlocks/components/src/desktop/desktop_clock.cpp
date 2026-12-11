/////////////////////////////////////////////////////////////////////////////
// Name:        desktop_clock.cpp
// Purpose:     Clock shape implementation
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-25
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/filename.h"
#include "wx/datetime.h"

#include "desktop/desktop_clock.h"
#include "variantutils/varianthandlers.h"

#if !wxCHECK_VERSION(2,9,0)
#define wxBRUSHSTYLE_SOLID wxSOLID
#endif

/*!
 * An icon shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxClockShape, wxImagePinboardShape)

BEGIN_EVENT_TABLE(wxClockShape, wxImagePinboardShape)
    EVT_TIMER(wxID_ANY, wxClockShape::OnTimeout)
END_EVENT_TABLE()

wxClockShape::wxClockShape()
{
    Init();
}

wxClockShape::~wxClockShape()
{
    m_timer.Stop();
}

void wxClockShape::Copy(const wxClockShape& shape)
{
    wxImagePinboardShape::Copy(shape);
}

void wxClockShape::Init()
{
    m_lastMonth = wxDateTime::Now().GetMonth();
    m_maxIconSize = wxSize(64, 64);
    m_size = wxSize(10, 10);
    m_internalMargins = wxSize(3, 3);

    wxFont font(wxPINBOARD_SHAPE_DEFAULT_LABEL_FONT);
    font.SetWeight(wxFONTWEIGHT_BOLD);
    SetFont(font);

    m_timer.SetOwner(this);
    m_timer.Start(2000);

}

/// Override to make the shape active or inactive, for example when
/// the shape has a timer and is saved, where it should be dormant
void wxClockShape::MakeActive(bool active, wxPinboardCtrl* WXUNUSED(ctrl))
{
    if (active)
    {
        if (!m_timer.IsRunning())
        {
            m_timer.Start(2000);
        }
    }
    else
    {
        if (m_timer.IsRunning())
            m_timer.Stop();
    }
}

/// Set size from font
bool wxClockShape::SetSizeFromFont(wxPinboardData* data)
{
    int marginX = m_internalMargins.x;
    int marginY = m_internalMargins.y;

    //wxRect contentRect = GetContentRect(data);

    wxFont font(GetFont());

    wxClientDC dc(data->GetPinboardCtrl());
    dc.SetFont(font);

    // Get the maximum space it will take up
    wxString timeStr;
    int maxWidth = 0;

    int tw, th;
#if 1
    wxString monthStr = wxDateTime::GetMonthName(wxDateTime::Now().GetMonth());
    timeStr = wxString::Format(wxT("XX:XX  %s XX"), monthStr.c_str());
    dc.GetTextExtent(timeStr, & tw, & th);
    maxWidth = tw;
#else
    wxDateTime::Month i;
    for (i = wxDateTime::Jan; i < wxDateTime::Inv_Month; i = (wxDateTime::Month) (int(i) + 1))
    {
        wxString monthStr = wxDateTime::GetMonthName(i);

        timeStr = wxString::Format(wxT("XX:XX  %s XX"), monthStr.c_str());
        dc.GetTextExtent(timeStr, & tw, & th);
        if (tw > maxWidth)
            maxWidth = tw;
    }
#endif

    // The minimum content size for drawing the time
    wxSize minContentSize((maxWidth + marginX*3), (th + marginY*3));

    // Set the size if necessary. TODO: need to refresh the control probably; make sure this doesn't
    // loop
    // if (minContentSize.x > contentRect.width || minContentSize.y > contentRect.height)
    {
        SetSizeFromContent(minContentSize);
        return true;
    }
}

// Draw the object.
void wxClockShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    wxImagePinboardShape::Draw(dc, data, flags|wxPINBOARD_DRAW_NO_RESIZE_CORNER, pt);

    int marginX = m_internalMargins.x;
    int marginY = m_internalMargins.y;

    wxRect contentRect = GetContentRect(data, pt);
    wxSize internalSize((contentRect.GetWidth() - marginX*3), (contentRect.GetHeight() - marginY*3));

    wxFont font(GetFont());

    dc.SetFont(font);
    dc.SetTextForeground(GetTextColour());
    dc.SetBackgroundMode(wxTRANSPARENT);

    wxString timeStr = GetDisplayString();
    m_lastTime = timeStr;
    m_lastMonth = wxDateTime::Now().GetMonth();

    int tw, th;
    dc.GetTextExtent(timeStr, & tw, & th);

    int x = contentRect.x + marginX + (contentRect.width - 2*marginX - tw)/2;
    int y = contentRect.y + marginY + (contentRect.height - 2*marginY - th)/2;

    dc.DrawText(timeStr, x, y);

}

// Draw the background
void wxClockShape::DrawBackground(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    wxPoint pos = GetPosition();
    if (pt)
        pos = *pt;

    wxPen pen;

    wxBrush brush(m_backgroundColour, wxBRUSHSTYLE_SOLID);

    if (flags & (wxPINBOARD_DRAW_FOCUSED|wxPINBOARD_DRAW_SELECTED))
    {
        wxColour outlineColour = GetFocusRectangleOutlineColour(data);
        pen = wxPen(outlineColour);
    }
    else
    {
        // pen = wxPen(*wxBLACK);
        // pen = wxPen(wxColour(128, 128, 128));
        pen = wxPen(wxColour(100, 100, 100));
    }

    dc.SetPen(pen);
    dc.SetBrush(brush);

    dc.DrawRoundedRectangle(pos.x, pos.y, m_size.x, m_size.y, 8);
}

// Start editing in place
bool wxClockShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    return false;
}

// Finish editing in place
bool wxClockShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    return false;
}

// Called when the object is resized.
void wxClockShape::OnSize(const wxSize& sz, bool duringSize)
{
    wxImagePinboardShape::OnSize(sz, duringSize);
}

// Recreate bitmap cache
bool wxClockShape::RecreateBitmapCache(bool highQuality)
{
    return wxImagePinboardShape::RecreateBitmapCache(highQuality);
}

// Perform initial layout tasks when first displayed
void wxClockShape::InitialLayout(wxPinboardCtrl* ctrl)
{
    wxPinboardShape::InitialLayout(ctrl);

    SetSizeFromFont(ctrl->GetData());
}

/// Called after properties have been been changed
void wxClockShape::OnPropertiesChanged(wxPinboardCtrl* ctrl)
{
    wxPinboardShape::OnPropertiesChanged(ctrl);

    SetSizeFromFont(ctrl->GetData());
}

// Write data
bool wxClockShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxImagePinboardShape::Write(stream, dataStream);

    wxWriteVariant(wxVariant(m_maxIconSize.x, wxT("icon-shape-max-icon-width")), stream, dataStream);
    wxWriteVariant(wxVariant(m_maxIconSize.y, wxT("icon-shape-max-icon-height")), stream, dataStream);

    wxWriteVariant(wxVariant(m_contentSize.x, wxT("icon-shape-content-width")), stream, dataStream);
    wxWriteVariant(wxVariant(m_contentSize.y, wxT("icon-shape-content-height")), stream, dataStream);
    
    return true;
}

// Read data at attribute at a time
bool wxClockShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());

    if (name == wxT("icon-shape-max-icon-width"))
        m_maxIconSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-max-icon-height"))
        m_maxIconSize.y = attr.GetLong();

    else if (name == wxT("icon-shape-content-width"))
        m_contentSize.x = attr.GetLong();
    else if (name == wxT("icon-shape-content-height"))
        m_contentSize.y = attr.GetLong();
    else
        return wxImagePinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);

    return true;
}

// Create context menu
wxMenu* wxClockShape::CreateContextMenu(wxPinboardCtrl* ctrl)
{
    wxMenu* menu = new wxMenu;
    
    menu = new wxMenu;
    menu->Append(wxID_DELETE, _("&Delete"));
    menu->AppendSeparator();
    menu->Append(wxID_UNDO, _("&Undo\tCtrl+Z"));
    menu->Append(wxID_REDO, _("&Redo\tCtrl+Y"));
    menu->AppendSeparator();
    
    wxMenu* alignMenu = new wxMenu;
    alignMenu->AppendRadioItem(wxID_PINBOARD_ALIGN_LEFT, _("&Left"));
    alignMenu->AppendRadioItem(wxID_PINBOARD_ALIGN_TOP, _("&Top"));
    alignMenu->AppendRadioItem(wxID_PINBOARD_ALIGN_RIGHT, _("&Right"));
    alignMenu->AppendRadioItem(wxID_PINBOARD_ALIGN_BOTTOM, _("&Bottom"));
    alignMenu->AppendRadioItem(wxID_PINBOARD_ALIGN_NONE, _("&None"));
    
    menu->AppendSubMenu(alignMenu, _("&Align"));
    menu->AppendSeparator();
    menu->Append(wxID_PINBOARD_SHAPE_FONT, _("&Font..."));

    return menu;
}

bool wxClockShape::EditProperties(wxPinboardCtrl* WXUNUSED(ctrl), wxWindow* WXUNUSED(parent))
{
    return false;
}

bool wxClockShape::FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    if (wxImagePinboardShape::FinishEditingCaption(ctrl, data, cancelEdit))
    {
        return true;
    }
    else
        return false;
}

// Get the tooltip
wxString wxClockShape::GetToolTip() const
{
    return wxEmptyString;
}

/// Get the content string that should be drawn
wxString wxClockShape::GetDisplayString() const
{
    wxDateTime nowTime(wxDateTime::Now());
    wxString timeStr = nowTime.Format(wxT("%H:%M"));
    wxString dateStr = nowTime.GetMonthName(nowTime.GetMonth());

    // Couldn't make %e work to get date
    
    wxString displayStr(wxString::Format(wxT("%s %s %d"), timeStr.c_str(), dateStr.c_str(), (int) nowTime.GetDay()));
    return displayStr;
}

/// Draw time
void wxClockShape::OnTimeout(wxTimerEvent& event)
{
    //if (IsShown() && GetMainFrame() && GetMainFrame()->GetHomeWindow() && GetMainFrame()->GetHomeWindow()->GetDesktopWindow())
    if (IsShown() && GetData() && GetData()->GetPinboardCtrl())
    {
        wxString newStr = GetDisplayString();
        if (newStr != m_lastTime && GetData())
        {
            if (m_lastMonth != wxDateTime::Now().GetMonth())
                SetSizeFromFont(GetData());

            Refresh(GetData());
        }
    }
}
