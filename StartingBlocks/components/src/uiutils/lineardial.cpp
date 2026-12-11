/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/lineardial.cpp
// Purpose:     Implements wxLinearDial, a control like an interactive gauge
// Author:      Julian Smart
// Modified by: 
// Created:     2021-02-02
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

#include "wx/dcbuffer.h"
#include "wx/sysopt.h"
#include "uiutils/uiutils.h"
#include "uiutils/lineardial.h"
#include "uiutils/htmltipwindow.h"
#include "datautils/datautils.h"

#include <math.h>

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wxLinearDialMarkerArray);
WX_DEFINE_OBJARRAY(wxLinearDialSegmentArray);

void wxLinearDialMarker::Init()
{
    m_logicalPosition = 0;
    m_physicalPosition = 0;
    m_colour = *wxBLACK;
    m_width = 2;
}

void wxLinearDialMarker::Copy(const wxLinearDialMarker& marker)
{
    m_logicalPosition = marker.m_logicalPosition;
    m_physicalPosition = marker.m_physicalPosition;
    m_colour = marker.m_colour;
    m_width = marker.m_width;
    m_id = marker.m_id;
    m_tip = marker.m_tip;
}

wxLinearDialSegment::wxLinearDialSegment(int logicalSize, const wxString& id, const wxString& tip, const wxColour& col)
{
    Init();

    m_logicalSize = logicalSize;
    m_id = id;
    m_tip = tip;
    m_colour = col;
}

void wxLinearDialSegment::Init()
{
    m_logicalSize = 0;
    m_physicalSize = 0;
    m_colour = *wxWHITE;
    m_y = -1;
}

void wxLinearDialSegment::Copy(const wxLinearDialSegment& segment)
{
    m_logicalSize = segment.m_logicalSize;
    m_physicalSize = segment.m_physicalSize;
    m_colour = segment.m_colour;
    m_id = segment.m_id;
    m_tip = segment.m_tip;
    m_markers = segment.m_markers;
    m_y = segment.m_y;
}

/**
    wxLinearDial type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxLinearDial, wxControl )

/**
    wxLinearDial event table definition
 */

BEGIN_EVENT_TABLE( wxLinearDial, wxControl )
    EVT_PAINT(wxLinearDial::OnPaint)
    EVT_ERASE_BACKGROUND(wxLinearDial::OnErase)
    EVT_SIZE(wxLinearDial::OnSize)
    EVT_TIMER(-1, wxLinearDial::OnTimer)
    EVT_LEFT_DOWN(wxLinearDial::OnMouse)
    EVT_LEFT_UP(wxLinearDial::OnMouse)
    EVT_MIDDLE_UP(wxLinearDial::OnMouse)
    EVT_MOTION(wxLinearDial::OnMouse)
    EVT_LEAVE_WINDOW(wxLinearDial::OnMouse)
    EVT_ENTER_WINDOW(wxLinearDial::OnMouse)
    EVT_MOUSEWHEEL(wxLinearDial::OnMouse)
    EVT_CHAR(wxLinearDial::OnChar)
    EVT_KEY_DOWN(wxLinearDial::OnKeyEvent)
    EVT_MOUSE_CAPTURE_LOST(wxLinearDial::OnCaptureLost)
END_EVENT_TABLE()

/**
    wxLinearDial constructors
 */

wxLinearDial::wxLinearDial()
{
    Init();
}

wxLinearDial::wxLinearDial(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxLinearDial creator
 */

bool wxLinearDial::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxControl::Create(parent, id, pos, size, style);

    //SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    SetBackgroundColour(wxColour(160,160,160));
    CreateBuffer();
    
    return true;
}

/*
 * wxLinearDial destructor
 */

wxLinearDial::~wxLinearDial()
{
    if (m_timer.IsRunning())
        m_timer.Stop();
    if (m_toolTipWindow)
        delete m_toolTipWindow;
}

/*
 * Member initialisation
 */

void wxLinearDial::Init()
{
    m_toolTipWindow = NULL;
    m_timerResolution = 100;
    m_lastDragTime = 0;
    m_dragState = wxLINEARDIAL_DRAG_NONE;
    m_isValid = false;
    m_needleStyle = NeedStyle_BothArrows;
    m_needleArrowSize = 6;
    m_needleLineSize = 3;
    m_needleColour = *wxRED;
#if 1
    m_defaultSegmentColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    //m_defaultSegmentColour = wxColour(187, 208, 255);
#else
    m_defaultSegmentColour = wxColour(160, 160, 160);
#endif
    m_currentSegmentColour = wxColour(187, 208, 255);
    m_dividerSize = 2;
    m_borderSize = 1;
    m_segmentNeedlePosition = -1;
    m_currentSegment = 0;
    m_physicalNeedlePosition = -1;
    m_needleShown = false;
    m_isMouseCaptured = false;
    m_showDragTooltips = true;
    m_tooltipWidth = 240;
    m_lastPosition = wxDefaultPosition;
    m_drawingSegments = false;
    m_reverseWheelDirection = false;
    m_hoverTipDelayBeforeShowing = 800;
    m_hoverTipLastMoveTime = 0;
    m_hoverTipShowing = false;
    m_hoverTipWasShown = false;

    m_timer.SetOwner(this);
}

wxSize wxLinearDial::DoGetBestSize() const
{
    return wxWindow::DoGetBestSize();
}

void wxLinearDial::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this, m_buffer);

    DrawBackground(dc);

    DrawSegments(dc);
    DrawNeedle(dc);
}

void wxLinearDial::OnErase(wxEraseEvent& event)
{
}

void wxLinearDial::DrawBackground(wxDC& dc)
{
    wxRect rect(wxPoint(0, 0), GetClientRect().GetSize());
    wxColour bgCol(GetBackgroundColour());
    wxBrush bgBrush(bgCol);
    wxPen bgPen(bgCol);
    dc.SetLogicalFunction(wxCOPY);
    dc.SetBrush(bgBrush);
    dc.SetPen(bgPen);
    dc.DrawRectangle(rect);
}

void wxLinearDial::DrawSegments(wxDC& dc)
{
    if (!IsValid())
        Compute();
    if (IsValid())
    {
        dc.SetLogicalFunction(wxCOPY);

        // If we didn't have space, draw a white gauge
        if (!m_drawingSegments)
        {
            wxPen pen(m_defaultSegmentColour);
            wxBrush brush(m_defaultSegmentColour);
            dc.SetPen(pen);
            dc.SetBrush(brush);

            wxRect rect(m_borderSize, m_borderSize, GetClientSize().x - 2*m_borderSize, GetClientSize().y - 2*m_borderSize);
            dc.DrawRectangle(rect);

            return;
        }

        int borderSize = m_borderSize;
        int x = borderSize;
        int y = borderSize;
        int w = GetClientSize().x - 2*borderSize;
        //int h = GetClientSize().y - 2*borderSize;

        size_t i;
        for (i = 0; i < m_segments.GetCount(); i++)
        {
            const wxLinearDialSegment& segment = m_segments[i];

            wxRect rect(x, y, w, segment.m_physicalSize);
            if (i == (m_segments.GetCount()-1))
            {
                // Ensure draws to the bottom of the control
                rect.height = (GetClientSize().y - borderSize) - rect.y;
            }

            wxColour col(segment.m_colour);
            if (!col.IsOk())
                col = m_defaultSegmentColour;

            if (GetCurrentSegment() == (int) i && m_currentSegmentColour.IsOk())
            {
                col = m_currentSegmentColour;
            }

            wxPen pen(col);
            wxBrush brush(col);
            dc.SetPen(col);
            dc.SetBrush(col);
            dc.DrawRectangle(rect);

            y += (m_dividerSize + segment.m_physicalSize);
        }
    }
}

void wxLinearDial::DrawNeedle(wxDC& dc)
{
    if (IsNeedleShown() && m_physicalNeedlePosition != -1)
    {
        wxSize sz = GetClientSize();

        wxColour col(m_needleColour);
        wxBrush brush(col);
        wxPen pen(*wxBLACK);
        dc.SetBrush(brush);
        dc.SetPen(pen);

        if (GetNeedleStyle() == NeedleStyle_Line)
        {
            int needleWidth = m_needleLineSize;
            dc.DrawRectangle(wxRect(m_borderSize, m_physicalNeedlePosition, sz.GetWidth() - 2*m_borderSize, needleWidth));
        }
        else
        {
            int halfTriangleSize = HiDPI::Scale(m_needleArrowSize, this);

            if (GetNeedleStyle() == NeedStyle_LeftArrow || GetNeedleStyle() == NeedStyle_BothArrows)
            {
                wxPoint points[3];

                points[0] = wxPoint(0, m_physicalNeedlePosition - halfTriangleSize);
                points[1] = wxPoint(halfTriangleSize, m_physicalNeedlePosition);
                points[2] = wxPoint(0, m_physicalNeedlePosition + halfTriangleSize);
                dc.DrawPolygon(3, points);
            }

            if (GetNeedleStyle() == NeedStyle_RightArrow || GetNeedleStyle() == NeedStyle_BothArrows)
            {
                wxSize sz = GetClientSize();
                wxPoint points[3];

                points[0] = wxPoint(sz.x-1, m_physicalNeedlePosition - halfTriangleSize);
                points[1] = wxPoint(sz.x-1 - halfTriangleSize, m_physicalNeedlePosition);
                points[2] = wxPoint(sz.x-1, m_physicalNeedlePosition + halfTriangleSize);
                dc.DrawPolygon(3, points);
            }
        }
    }
}

void wxLinearDial::Compute()
{
    int totalLogicalSize = 0;
    int physicalSize = GetClientSize().y;
    int borderSize = m_borderSize;
    if (m_segments.GetCount() == 1)
        physicalSize -= 2*borderSize;
    else
        physicalSize -= (m_dividerSize * (int(m_segments.GetCount())-1) + 2*borderSize);
    int y = m_borderSize;

    size_t i;
    for (i = 0; i < m_segments.GetCount(); i++)
    {
        totalLogicalSize += m_segments[i].m_logicalSize;
    }

    if (totalLogicalSize > 0)
    {
        int minSize = HiDPI::Scale(4, this);

        physicalSize -= (minSize * int(m_segments.GetCount()));

        if (physicalSize <= 0)
        {
            m_drawingSegments = false;
        }
        else
        {
            m_drawingSegments = true;

            int remainingPixels = 0;

            for (i = 0; i < m_segments.GetCount(); i++)
            {
                wxLinearDialSegment& segment = m_segments[i];
                segment.m_physicalSize = minSize + double(physicalSize) * double(segment.m_logicalSize) / double(totalLogicalSize);
                segment.m_y = y;

                // We need to distribute the remaining pixels (due to calculation inaccuracy) over
                // the first few segments, so record what's left over.
                if (i == int(m_segments.GetCount())-1)
                {
                    remainingPixels = (GetClientSize().y - borderSize - y) - segment.m_physicalSize;
                }

                y += (segment.m_physicalSize + m_dividerSize);
            }

            // Divide the remaining pixels amongst some of the segments, so we don't
            // end up with a large segment at the end
            while (remainingPixels > 0)
            {
                y = m_borderSize;

                for (i = 0; i < m_segments.GetCount(); i++)
                {
                    wxLinearDialSegment& segment = m_segments[i];
                    if (remainingPixels > 0)
                    {
                        segment.m_physicalSize ++;
                        remainingPixels --;
                    }

                    segment.m_y = y;

#if 0
                    // Finally, if we still have some pixels left over,
                    // ensure the last segment extends to the bottom.
                    // Actually, we don't need this as we're looping until all
                    // pixels are accounted for.
                    if ((i == int(m_segments.GetCount())-1) && (remainingPixels > 0))
                    {
                        segment.m_physicalSize = GetClientSize().y - borderSize - y;
                    }
#endif

                    y += (segment.m_physicalSize + m_dividerSize);
                }
            }
        }

        SetValid(true);
    }
    else
        SetValid(false);
}

void wxLinearDial::ComputeNeedlePosition()
{
    if (!IsValid())
        Compute();
    if (m_currentSegment >= 0 && m_currentSegment < (int) m_segments.GetCount())
    {
        if (m_drawingSegments)
        {
            if (m_segments.GetCount() >= 0)
            {
                wxLinearDialSegment& segment = m_segments[m_currentSegment];
                if (segment.m_logicalSize > 0)
                {
                    int y = segment.m_y + double(segment.m_physicalSize) * (double(m_segmentNeedlePosition) / double(segment.m_logicalSize));
                    m_physicalNeedlePosition = y;
                }
            }
            else
                m_physicalNeedlePosition = m_borderSize;
        }
        else
        {
            if (m_segments.GetCount() >= 0)
            {
                int availableSpace = GetClientSize().y - 2*m_borderSize;
                m_physicalNeedlePosition = m_borderSize + int(double(availableSpace) * double(m_currentSegment) / double(m_segments.GetCount()));
            }
            else
                m_physicalNeedlePosition = m_borderSize;
        }
    }
}

// Returns a segment at this point or -1 if none found, and also returns the logical position
// within the segment.
int wxLinearDial::HitTest(const wxPoint& pos, int& logicalPosition) const
{
    if (m_drawingSegments)
    {
        size_t i;
        for (i = 0; i < m_segments.GetCount(); i++)
        {
            wxLinearDialSegment& segment = m_segments[i];

            if (pos.y >= segment.m_y && pos.y <= segment.m_y + segment.m_physicalSize)
            {
                int delta = pos.y - segment.m_y;
                logicalPosition = (int) (double(segment.m_logicalSize) * double(delta) / double(segment.m_physicalSize));

                return (int) i;
            }
        }
    }
    else
    {
        if (m_segments.GetCount() > 0)
        {
            if (pos.y >= m_borderSize && pos.y < (GetClientSize().y - m_borderSize))
            {
                int adjustedPos = pos.y - m_borderSize;
                int availableSpace = GetClientSize().y - 2 * m_borderSize;
                if (availableSpace > 0)
                {
                    int segment = (int) (double(m_segments.GetCount()) * double(adjustedPos) / double(availableSpace));
                    if (segment >= 0 && segment < (int) m_segments.GetCount())
                        return segment;
                }
            }
        }
    }

    return -1;
}

void wxLinearDial::OnSize(wxSizeEvent& event)
{
    CreateBuffer();
    Compute();
    ComputeNeedlePosition();

    Refresh(false);
}

void wxLinearDial::DialCaptureMouse()
{
    if (!IsMouseCaptured())
    {
        CaptureMouse();
#if 0 // def __WXMSW__
        wxSystemOptions::SetOption(wxT("mousewheel.send-to-focus"), 1);
#endif
        SetCursor(wxCURSOR_HAND);
    }
    m_isMouseCaptured = true;
}

void wxLinearDial::DialReleaseMouse()
{
    if (IsMouseCaptured())
    {
        ReleaseMouse();
#if 0 // def __WXMSW__
        wxSystemOptions::SetOption(wxT("mousewheel.send-to-focus"), 0);
#endif
        SetCursor(wxNullCursor);
    }
    m_isMouseCaptured = false;
}


// Clears the control
void wxLinearDial::Clear()
{
    m_segments.Clear();
    m_isValid = false;
    m_segmentNeedlePosition = -1;
    m_physicalNeedlePosition = -1;
    m_currentSegment = 0;
}

// Find a segment
int wxLinearDial::FindSegment(const wxString& id) const
{
    size_t i;
    for (i = 0; i < m_segments.GetCount(); i++)
    {
        if (m_segments[i].m_id == id)
            return (int) i;
    }
    return -1;
}

// Set the needle position, given a segment identifier and the logical position within the segment
bool wxLinearDial::SetNeedlePosition(int segment, int logicalPosition, bool refresh)
{
    if (segment < int(m_segments.GetCount()))
    {
        m_currentSegment = segment;
        m_segmentNeedlePosition = logicalPosition;

        ComputeNeedlePosition();

        if (refresh)
            Refresh(false);

        return true;
    }
    else
    {
        ShowNeedle(false);
        return false;
    }
}

void wxLinearDial::CreateBuffer()
{
    double scale = HiDPI::GetBitmapScale(this);
    wxSize sz = GetClientSize();
    if (sz.x >= 0 && sz.y >= 0 && (!m_buffer.IsOk() || (sz != wxSize(m_buffer.GetWidth(), m_buffer.GetHeight()))))
    {
        m_buffer = wxBitmap(int(scale*sz.x), int(scale*sz.y));
    }
}

void wxLinearDial::OnTimer(wxTimerEvent& event)
{
    if (m_lastPosition != wxDefaultPosition && !m_hoverTipShowing && m_dragState == wxLINEARDIAL_DRAG_NONE && !m_hoverTipWasShown &&
        !wxGetMouseState().LeftIsDown() // In case we're in another captured control, but happen to be over this control
        )
    {
        wxLongLong t = ::wxGetLocalTimeMillis();

        const int msBeforeShowTip = m_hoverTipDelayBeforeShowing;
        const int countsAsMovement = 3;

        wxLongLong deltaT = t - m_hoverTipLastMoveTime;
        int deltaY = abs(m_lastPosition.y - m_hoverTipLastMovePosition.y);

        if (deltaT >= msBeforeShowTip && deltaY < countsAsMovement)
        {
            m_hoverTipShowing = true;
        }
        else if (deltaY >= countsAsMovement)
        {
            m_hoverTipLastMoveTime = t;
            m_hoverTipLastMovePosition = m_lastPosition;
        }
    }

    if (m_hoverTipShowing && !m_hoverTipWasShown && (!m_toolTipWindow || !m_toolTipWindow->IsShown()))
    {
        int logicalPosition = 0;
        int idx = HitTest(m_lastPosition, logicalPosition);
        if (idx != -1)
        {
            wxString tooltip = GetSegments()[idx].m_tip;
            if (!tooltip.IsEmpty())
            {
                ShowTooltip(tooltip, m_lastPosition, 5000, true, ComputeMaxTooltipWidth());

                // Set a flag for 'don't show again until there's movement'
                // or it would appear as soon as it had been hidden
                m_hoverTipWasShown = true;
            }
        }
    }
}

void wxLinearDial::OnMouse(wxMouseEvent& event)
{
    if (!IsEnabled())
        return;

    if (event.GetEventType() == wxEVT_LEAVE_WINDOW)
    {
        if (!IsMouseCaptured())
        {
            m_dragState = wxLINEARDIAL_DRAG_NONE;
            m_lastPosition = wxDefaultPosition;
            m_hoverTipShowing = false;
            m_hoverTipWasShown = false;
            if (m_timer.IsRunning())
                m_timer.Stop();
            if (m_toolTipWindow && m_toolTipWindow->IsShown())
                m_toolTipWindow->HideTip();
        }
    }
    else if (event.GetEventType() == wxEVT_ENTER_WINDOW)
    {
        m_hoverTipShowing = false;
        m_hoverTipWasShown = false;
        m_hoverTipLastMoveTime = ::wxGetLocalTimeMillis();
        m_hoverTipLastMovePosition = event.GetPosition();
        if (!m_timer.IsRunning())
            m_timer.Start(m_timerResolution);
    }
    else if (event.GetEventType() == wxEVT_LEFT_DOWN)
    {
        m_dragState = wxLINEARDIAL_DRAG_START;
        m_dragStartPosition = event.GetPosition();
        m_lastPosition = event.GetPosition();
        m_lastDragTime = ::wxGetLocalTimeMillis();
        m_hoverTipShowing = false;

        SetFocus();
    }
    else if (event.GetEventType() == wxEVT_LEFT_UP)
    {
        if (IsMouseCaptured())
            DialReleaseMouse();

        m_dragState = wxLINEARDIAL_DRAG_NONE;

        if (m_toolTipWindow)
            m_toolTipWindow->HideTip();

        // Suppress immediate showing of the tip
        m_hoverTipWasShown = true;
        m_hoverTipLastMoveTime = ::wxGetLocalTimeMillis();
        m_hoverTipLastMovePosition = event.GetPosition();

        int logicalPosition = 0;
        int idx = HitTest(event.GetPosition(), logicalPosition);
        if (idx != -1)
        {
            if (IsNeedleShown())
            {
                SetNeedlePosition(idx, logicalPosition, true);
                Update();
            }

            wxCommandEvent cmdEvent(wxEVT_COMMAND_LISTBOX_SELECTED, GetId());
            cmdEvent.SetInt(idx);
            cmdEvent.SetEventObject(this);
            cmdEvent.SetExtraLong(logicalPosition);

            GetEventHandler()->ProcessEvent(cmdEvent);
        }
    }
    else if (event.GetEventType() == wxEVT_MIDDLE_UP)
    {
        SetFocus();
        if (!IsMouseCaptured())
            DialCaptureMouse();
        else
            DialReleaseMouse();
    }
    else if (event.GetEventType() == wxEVT_MOTION)
    {
        wxLongLong t = ::wxGetLocalTimeMillis();

        if (event.LeftIsDown() && (m_dragState == wxLINEARDIAL_DRAG_START || m_dragState == wxLINEARDIAL_DRAG_DRAGGING))
        {
            int deltaFromStartY = abs(event.GetPosition().y - m_dragStartPosition.y);
            if (m_dragState == wxLINEARDIAL_DRAG_START && deltaFromStartY < 3)
            {
                return;
            }

            int oldDragState = m_dragState;

            if (!IsMouseCaptured())
                DialCaptureMouse();

            m_lastPosition = event.GetPosition();
            m_dragState = wxLINEARDIAL_DRAG_DRAGGING;
            m_lastDragTime = t;

            int logicalPosition = 0;
            int idx = HitTest(event.GetPosition(), logicalPosition);
            if (idx != -1)
            {
                if (IsNeedleShown())
                {
                    SetNeedlePosition(idx, logicalPosition, true);
                    Update();
                }

                if (GetShowDragTooltips())
                {
                    wxString tooltip = GetSegments()[idx].m_tip;
                    if (!tooltip.IsEmpty())
                    {
                        ShowTooltip(tooltip, event.GetPosition(), 10000, (oldDragState == wxLINEARDIAL_DRAG_START), ComputeMaxTooltipWidth());
                        
                        m_hoverTipWasShown = true;
                        m_hoverTipLastMoveTime = t;
                        m_hoverTipLastMovePosition = event.GetPosition();
                    }
                }
            }
        }
        else
        {
            m_lastPosition = event.GetPosition();
            if (m_hoverTipShowing && !event.LeftIsDown() && m_dragState == wxLINEARDIAL_DRAG_NONE)
            {
                // Allow tip to be shown again
                m_hoverTipWasShown = false;
                m_hoverTipLastMoveTime = t;
                m_hoverTipLastMovePosition = event.GetPosition();

                int logicalPosition = 0;
                int idx = HitTest(event.GetPosition(), logicalPosition);
                if (idx != -1)
                {
                    wxString tooltip = GetSegments()[idx].m_tip;
                    if (!tooltip.IsEmpty())
                        ShowTooltip(tooltip, event.GetPosition(), 5000, true, ComputeMaxTooltipWidth());
                }
            }
        }
    }
    else if (event.GetEventType() == wxEVT_MOUSEWHEEL)
    {
        // Suppress hover tip
        if (m_toolTipWindow && m_toolTipWindow->IsShown())
        {
            m_toolTipWindow->HideTip();
            m_hoverTipShowing = false;
        }

        m_hoverTipWasShown = true;

        bool changePos = false;
        int idx = -1;
        int logicalPosition = -1;

        double direction = event.GetWheelRotation() > 0 ? 1.0 : -1.0;
        if (m_reverseWheelDirection)
            direction = direction * -1.0;

        if (direction > 0)
        {
            if (m_currentSegment > 0 && IsNeedleShown())
            {
                idx = m_currentSegment-1;
                logicalPosition = 0;
                changePos = true;
            }
        }
        else
        {
            if ((m_currentSegment < int(GetSegments().GetCount())-1) && IsNeedleShown())
            {
                idx = m_currentSegment+1;
                logicalPosition = 0;
                changePos = true;
            }
        }

        if (changePos)
        {
            SetNeedlePosition(idx, logicalPosition, true);
            Update();

            wxCommandEvent cmdEvent(wxEVT_COMMAND_LISTBOX_SELECTED, GetId());
            cmdEvent.SetInt(idx);
            cmdEvent.SetEventObject(this);
            cmdEvent.SetExtraLong(logicalPosition);
            GetEventHandler()->ProcessEvent(cmdEvent);
        }
    }
}

/// Shows the tooltip at the given position
void wxLinearDial::ShowTooltip(const wxString& text, const wxPoint& pos, long msDuration, bool initAppearance, int width)
{
    if (!text.IsEmpty())
    {
        if (!m_toolTipWindow)
        {
            m_toolTipWindow = new wxTextToolTip(this);
            m_toolTipWindow->SetAutoDestroy(false);
            m_toolTipWindow->SetShowDuration(msDuration);
        }

        if (initAppearance)
        {
            if (GetTooltipBackgroundColour().IsOk())
                m_toolTipWindow->SetTipBackgroundColour(GetTooltipBackgroundColour());
            if (GetTooltipForegroundColour().IsOk())
                m_toolTipWindow->SetTipForegroundColour(GetTooltipForegroundColour());
            if (GetTooltipFont().IsOk())
                m_toolTipWindow->SetTipFont(GetTooltipFont());
        }

        //int toolTipWidth = HiDPI::Scale(m_tooltipWidth, this);
        int toolTipWidth = width;

        m_toolTipWindow->SetWidth(toolTipWidth);
        m_toolTipWindow->SetTip(text);

        wxRect thisWindowRect = GetRect();
        wxPoint thisWindowPosScreen = ClientToScreen(wxPoint(0, 0));

        // Find the side that has the most space within the current window
        wxWindow* topLevelParent = wxGetTopLevelParent(this);
        wxRect topLevelParentRect = topLevelParent->GetRect();
        int leftHandSpace = thisWindowPosScreen.x - topLevelParentRect.x;
        int rightHandSpace = topLevelParentRect.GetRight() - thisWindowRect.GetRight();
        int tooltipHeight = m_toolTipWindow->GetSize().y;

        wxPoint toolTipPos;
        if (leftHandSpace > rightHandSpace)
            toolTipPos = wxPoint(thisWindowPosScreen.x - toolTipWidth, pos.y + thisWindowPosScreen.y - tooltipHeight/2);
        else
            toolTipPos = wxPoint(thisWindowPosScreen.x + thisWindowRect.width, pos.y + thisWindowPosScreen.y - tooltipHeight/2);

        m_toolTipWindow->Move(toolTipPos);
        m_toolTipWindow->StartShowing();
    }
}

void wxLinearDial::OnCaptureLost(wxMouseCaptureLostEvent& event)
{
    SetCursor(wxNullCursor);
    m_isMouseCaptured = false;
    m_dragState = wxLINEARDIAL_DRAG_NONE;
#if 0 // def __WXMSW__
    wxSystemOptions::SetOption(wxT("mousewheel.send-to-focus"), 0);
#endif
}

void wxLinearDial::OnChar(wxKeyEvent& event)
{
    event.Skip();
}

void wxLinearDial::OnKeyEvent(wxKeyEvent& event)
{
    if (IsEnabled() &&
       (event.GetKeyCode() == WXK_UP ||
        event.GetKeyCode() == WXK_DOWN ||
        event.GetKeyCode() == WXK_HOME ||
        event.GetKeyCode() == WXK_END ||
        event.GetKeyCode() == WXK_PAGEUP ||
        event.GetKeyCode() == WXK_PAGEDOWN ||
        event.GetKeyCode() == WXK_RETURN ||
        event.GetKeyCode() == WXK_ESCAPE
        ))
    {
        // Suppress hover tip
        if (m_toolTipWindow && m_toolTipWindow->IsShown())
        {
            m_toolTipWindow->HideTip();
            m_hoverTipShowing = false;
        }

        m_hoverTipWasShown = true;

        bool changePos = false;
        int idx = -1;
        int logicalPosition = -1;

        if (event.GetKeyCode() == WXK_UP || event.GetKeyCode() == WXK_PAGEUP)
        {
            if (m_currentSegment > 0 && IsNeedleShown())
            {
                idx = m_currentSegment-1;
                logicalPosition = 0;
                changePos = true;
            }
        }
        else if (event.GetKeyCode() == WXK_DOWN || event.GetKeyCode() == WXK_PAGEDOWN)
        {
            if ((m_currentSegment < int(GetSegments().GetCount())-1) && IsNeedleShown())
            {
                idx = m_currentSegment+1;
                logicalPosition = 0;
                changePos = true;
            }
        }
        else if (event.GetKeyCode() == WXK_HOME)
        {
            if (m_currentSegment > 0 && IsNeedleShown())
            {
                idx = 0;
                logicalPosition = 0;
                changePos = true;
            }
        }
        else if (event.GetKeyCode() == WXK_END)
        {
            if ((m_currentSegment < int(GetSegments().GetCount())-1) && IsNeedleShown())
            {
                idx = int(GetSegments().GetCount())-1;
                logicalPosition = 0;
                changePos = true;
            }
        }
        else if (event.GetKeyCode() == WXK_RETURN || event.GetKeyCode() == WXK_ESCAPE)
        {
        }

        if (event.GetKeyCode() == WXK_ESCAPE && (!wxGetMouseState().LeftIsDown()))
        {
            if (IsMouseCaptured())
                DialReleaseMouse();
        }

        if (changePos)
        {
            SetNeedlePosition(idx, logicalPosition, true);
            Update();

            wxCommandEvent cmdEvent(wxEVT_COMMAND_LISTBOX_SELECTED, GetId());
            cmdEvent.SetInt(idx);
            cmdEvent.SetEventObject(this);
            cmdEvent.SetExtraLong(logicalPosition);
            GetEventHandler()->ProcessEvent(cmdEvent);
        }

        return;
    }

    event.Skip();
}

int wxLinearDial::ComputeMaxTooltipWidth()
{
    int maxWidth = 100;

    int margin = HiDPI::Scale(3, this);
    int limit = HiDPI::Scale(320, this);
    int clientMargin = 2;

    wxClientDC dc(this);
    if (GetTooltipFont().IsOk())
        dc.SetFont(GetTooltipFont());
    else
        dc.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));

    size_t i;
    for (i = 0; i < m_segments.GetCount(); i++)
    {
        const wxString& text(m_segments[i].m_tip);
        if (!text.IsEmpty())
        {
            wxSize sz = dc.GetTextExtent(text);
            if (sz.x + 2*margin > maxWidth)
                maxWidth = sz.x + 2*margin;
        }
    }

    // Add border margins
    return wxMin((maxWidth + 2), limit);
}
