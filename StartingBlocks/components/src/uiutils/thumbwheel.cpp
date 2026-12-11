/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/thumbwheel.cpp
// Purpose:     Implements wxThumbwheel, a spinning wheel with inertia
// Author:      Julian Smart
// Modified by: 
// Created:     2021-01-31
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

#include "wx/dcbuffer.h"
#include "wx/sysopt.h"
#include "uiutils/uiutils.h"
#include "uiutils/thumbwheel.h"
#include "datautils/datautils.h"

#include <math.h>

/**
    wxThumbwheel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxThumbwheel, wxControl )

/**
    wxThumbwheel event table definition
 */

BEGIN_EVENT_TABLE( wxThumbwheel, wxControl )
    EVT_PAINT(wxThumbwheel::OnPaint)
    EVT_ERASE_BACKGROUND(wxThumbwheel::OnErase)
    EVT_SIZE(wxThumbwheel::OnSize)
    EVT_TIMER(-1, wxThumbwheel::OnTimer)
    EVT_LEFT_DOWN(wxThumbwheel::OnMouse)
    EVT_LEFT_UP(wxThumbwheel::OnMouse)
    EVT_MIDDLE_UP(wxThumbwheel::OnMouse)
    EVT_MOTION(wxThumbwheel::OnMouse)
    EVT_LEAVE_WINDOW(wxThumbwheel::OnMouse)
    EVT_ENTER_WINDOW(wxThumbwheel::OnMouse)
    EVT_MOUSEWHEEL(wxThumbwheel::OnMouse)
    EVT_CHAR(wxThumbwheel::OnChar)
    EVT_KEY_DOWN(wxThumbwheel::OnKeyEvent)
    EVT_MOUSE_CAPTURE_LOST(wxThumbwheel::OnCaptureLost)
END_EVENT_TABLE()

/**
    wxThumbwheel constructors
 */

wxThumbwheel::wxThumbwheel()
{
    Init();
}

wxThumbwheel::wxThumbwheel(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxThumbwheel creator
 */

bool wxThumbwheel::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxControl::Create(parent, id, pos, size, style);

    CreateBuffer();
    
    return true;
}

/*
 * wxThumbwheel destructor
 */

wxThumbwheel::~wxThumbwheel()
{
    if (m_timer.IsRunning())
        m_timer.Stop();
    if (IsMouseCaptured())
        ThumbwheelReleaseMouse();
}

/*
 * Member initialisation
 */

void wxThumbwheel::Init()
{
    m_currentAngle = 0.0;
    m_cumulativeAngle = 0.0;
    m_grooveCount = 40;
    m_speed = 0.0;
    m_acceleration = 0.0;
    m_speedLineIncrement = 20.0;
    m_speedPageIncrement = 60.0;
    m_timerResolution = 50;
    m_lastAngle = 0.0;
    m_lastAngleTime = 0;
    m_cumulativeAngleAtLastEvent = 0.0;
    m_cumulativeAngleForEvents = 0.0;
    m_grooveHeight = 2;
    m_lastDragTime = 0;
    m_dragState = wxTHUMBWHEEL_DRAG_NONE;
    m_frictionFactor = 5;
    m_decoupleCount = 0;
    m_isMouseCaptured = false;
    m_isAutoScrolling = false;
    m_lastAutoScrollMoveTime = 0;
    m_lastAutoScrollRotateTime = 0;
    m_lastAutoScrollPosition = 0;
    m_autoScrollInterval = 300;
    m_autoScrollStartDelay = 400;
    m_reverseWheelDirection = false;

    m_timer.SetOwner(this);
}

wxSize wxThumbwheel::DoGetBestSize() const
{
    return wxWindow::DoGetBestSize();
}

void wxThumbwheel::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxControl::DoSetSize(x, y, width, height, sizeFlags);
}

void wxThumbwheel::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this, m_buffer);

    DrawBackground(dc);
    DrawGrooves(dc);
}

void wxThumbwheel::OnErase(wxEraseEvent& event)
{
}

void wxThumbwheel::DrawBackground(wxDC& dc)
{
    wxColour darkCol(160, 160, 160);
    wxColour lightCol(240, 240, 240);
    wxRect rect = GetClientRect();
    wxRect upperRect(0, 0, rect.width, rect.height/2);
    wxRect lowerRect(0, rect.height/2, rect.width, rect.height/2);

    wxBrush bgBrush(darkCol);
    wxPen bgPen(darkCol);
    dc.SetBrush(bgBrush);
    dc.SetPen(bgPen);
    dc.DrawRectangle(rect);

    dc.GradientFillLinear(upperRect, darkCol, lightCol, wxSOUTH);
    dc.GradientFillLinear(lowerRect, darkCol, lightCol, wxNORTH);
}

void wxThumbwheel::DrawGrooves(wxDC& dc)
{
    wxColour grooveCol(140, 140, 140);
    wxBrush grooveBrush(grooveCol);
    wxPen groovePen(grooveCol);

    //wxColour alternateGrooveCol(200, 200, 200);
    wxColour alternateGrooveCol(grooveCol);
    wxBrush alternateGrooveBrush(alternateGrooveCol);
    wxPen alternateGroovePen(alternateGrooveCol);

    wxColour highlightColour(*wxWHITE);
    wxPen highlightPen(highlightColour);

    wxColour zeroPointColour(200,40,40);
    wxPen zeroPointPen(zeroPointColour);
    wxBrush zeroPointBrush(zeroPointColour);

    int controlWidth = GetClientSize().x;

    double inc = 360.0 / double(m_grooveCount);
    double angle = 0.0;
    double radius = GetClientSize().y / 2.0;
    double origin = radius;
    bool alternate = false;

    // Scale the groove height
    int grooveHeight = HiDPI::Scale(m_grooveHeight, this);

    while (angle < 360.0)
    {
        double grooveAngle = angle + m_currentAngle;

        if (grooveAngle > 360.0)
            grooveAngle -= 360.0;

        // Draw the groove
        double radians = ToRadians(grooveAngle);
        double y = origin + radius * sin(radians);
        double x = radius * cos(radians);

        if (x <= 0.0)
        {
            int yPos = int(y-(grooveHeight == 1 ? 0 : (double(grooveHeight)/2.0)));

            // Draw a highlight
            dc.SetPen(highlightPen);
            dc.DrawLine(0, yPos-1, controlWidth, yPos-1);

            if (angle == 0.0)
            {
                dc.SetPen(zeroPointPen);
                dc.SetBrush(zeroPointBrush);
            }
            else
            {
                if (alternate)
                {
                    dc.SetBrush(alternateGrooveBrush);
                    dc.SetPen(alternateGroovePen);
                }
                else
                {
                    dc.SetBrush(grooveBrush);
                    dc.SetPen(groovePen);
                }
            }

            dc.DrawRectangle(0, yPos, controlWidth, grooveHeight);
        }

        alternate = !alternate;

        angle += inc;
    }
}

void wxThumbwheel::OnSize(wxSizeEvent& event)
{
    CreateBuffer();

    Refresh(false);
}

void wxThumbwheel::ThumbwheelCaptureMouse()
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

void wxThumbwheel::ThumbwheelReleaseMouse()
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

// Reset the control
void wxThumbwheel::Reset()
{
    Stop();

    m_currentAngle = 0.0;
    m_cumulativeAngle = 0.0;
    m_cumulativeAngleAtLastEvent = 0.0;
    m_cumulativeAngleForEvents = 0.0;
    m_speed = 0.0;
    m_lastDragTime = 0;

    Refresh(false);
}

// Stop spinning
void wxThumbwheel::Stop()
{
    m_speed = 0.0;
    m_lastAngleTime = 0;
    m_lastDragTime = 0;
    if (m_timer.IsRunning())
        m_timer.Stop();
    Refresh(false);
}

// Start spinning or prepare for spinning
void wxThumbwheel::Start()
{
    if (!m_timer.IsRunning())
    {
        m_timer.Start(m_timerResolution);
    }
    m_cumulativeAngleAtLastEvent = 0.0;
    m_cumulativeAngleForEvents = 0.0;
    m_lastAngleTime = ::wxGetLocalTimeMillis();
}

double wxThumbwheel::ToRadians(double d)
{
    return M_PI * d / 180.0;
}

double wxThumbwheel::ToDegrees(double r)
{
    return r * 180 / M_PI;
}

void wxThumbwheel::CreateBuffer()
{
    double scale = HiDPI::GetBitmapScale(this);
    wxSize sz = GetClientSize();
    if (sz.x >= 0 && sz.y >= 0 && (!m_buffer.IsOk() || (sz != wxSize(m_buffer.GetWidth(), m_buffer.GetHeight()))))
    {
        m_buffer = wxBitmap(int(scale*sz.x), int(scale*sz.y));
    }
}

void wxThumbwheel::ComputeCurrentAngle(bool emitEvents)
{
    if (m_speed != 0.0)
    {
        wxLongLong t = ::wxGetLocalTimeMillis();

        if (m_lastAngleTime != 0)
        {
            wxLongLong interval = t - m_lastAngleTime;
            double degreesPerMs = m_speed / 1000.0;
            double degreesTravelled = degreesPerMs * interval.GetValue();

            m_currentAngle = m_lastAngle + degreesTravelled;

            if (!IsDecoupled())
            {
                // If we are decoupled, the application won't receive events,
                // allowing it to catch up during a long operation. Effectively
                // the wheel is spinning, but not doing anything.
                m_cumulativeAngle += degreesTravelled;
                m_cumulativeAngleForEvents += degreesTravelled;
            }

            while (m_currentAngle > 360.0)
                m_currentAngle -= 360.0;
            while (m_currentAngle < 0.0)
                m_currentAngle += 360.0;

            // Apply friction
            if (m_frictionFactor == 10)
            {
                m_speed = 0.0;
                Stop();
            }
            else if (m_frictionFactor != 0)
            {
                double slowDownDegreesPerSecond = wxMax(fabs(m_speed), 10.0);
                double intervalInSeconds = double(interval.GetValue()) / 1000.0;
                double slowDown = (slowDownDegreesPerSecond * double(m_frictionFactor) / 10.0) * intervalInSeconds;
                if (m_speed > 0.0)
                {
                    m_speed -= slowDown;
                    if (m_speed <= 0.0)
                    {
                        m_speed = 0.0;
                        Stop();
                    }
                }
                else
                {
                    m_speed += slowDown;
                    if (m_speed >= 0.0)
                    {
                        m_speed = 0.0;
                        Stop();
                    }
                }
            }
        }

        if (emitEvents)
            CheckEmitEvent();
    
        m_lastAngleTime = t;
        m_lastAngle = m_currentAngle;
    }
}

void wxThumbwheel::AddAngle(double inc)
{
    m_currentAngle += inc;

    while (m_currentAngle > 360.0)
        m_currentAngle -= 360.0;
    while (m_currentAngle < 0.0)
        m_currentAngle += 360.0;
}

void wxThumbwheel::ShowWheel()
{
    Refresh(false);
    CheckEmitEvent();
}

void wxThumbwheel::UpdateWheel()
{
    double oldAngle = m_currentAngle;

    ComputeCurrentAngle(true);

    if (oldAngle != m_currentAngle)
        Refresh(false);
}

void wxThumbwheel::UpdateWheelNoEvents()
{
    double oldAngle = m_currentAngle;

    ComputeCurrentAngle(false);

    if (oldAngle != m_currentAngle)
        Refresh(false);
}

void wxThumbwheel::OnTimer(wxTimerEvent& event)
{
    if (m_speed != 0.0)
    {
        UpdateWheel();
    }

    // Check whether we can start or end auto-scrolling
    if (m_dragState == wxTHUMBWHEEL_DRAG_DRAGGING)
    {
        wxLongLong t = ::wxGetLocalTimeMillis();

        if (m_lastPosition.y < 0 || m_lastPosition.y > GetClientSize().y)
        {
            const int msBeforeStartAutoScrolling = m_autoScrollStartDelay;
            const int countsAsMovement = 3;

            wxLongLong deltaT = t - m_lastAutoScrollMoveTime;
            int deltaY = abs(m_lastPosition.y - m_lastAutoScrollPosition);

            if (deltaY >= countsAsMovement)
            {
                m_isAutoScrolling = false;
                m_lastAutoScrollMoveTime = t;
                m_lastAutoScrollPosition = m_lastPosition.y;
            }
            else if (deltaT >= msBeforeStartAutoScrolling && deltaY < countsAsMovement)
            {
                m_isAutoScrolling = true;
            }
        }
        else
        {
            // Within the window, stop auto-scrolling
            if (m_isAutoScrolling)
                m_isAutoScrolling = false;
        }

        if (m_isAutoScrolling)
        {
            const int intervalBetweenAutoScrolls = m_autoScrollInterval;
            wxLongLong deltaT = t - m_lastAutoScrollRotateTime;
            if (deltaT >= intervalBetweenAutoScrolls)
            {
                double inc;
                if (m_lastPosition.y < 0)
                    inc = m_speedLineIncrement + m_acceleration;
                else
                    inc = -m_speedLineIncrement - m_acceleration;

                AddAngle(inc);

                m_lastAutoScrollRotateTime = t;

                if (IsStationary() && !IsFreewheeling())
                {
                    m_cumulativeAngleAtLastEvent = 0.0;
                    m_cumulativeAngleForEvents = inc;

                    ShowWheel();
                }
                else
                {
                    m_speed += inc;
                }
            }
        }
    }
}

void wxThumbwheel::OnMouse(wxMouseEvent& event)
{
    if (!IsEnabled())
        return;

    if (event.GetEventType() == wxEVT_LEAVE_WINDOW)
    {
        if (!IsMouseCaptured())
        {
            m_dragState = wxTHUMBWHEEL_DRAG_NONE;
            SetCursor(wxNullCursor);
        }
    }
    else if (event.GetEventType() == wxEVT_LEFT_DOWN)
    {
        m_dragState = wxTHUMBWHEEL_DRAG_START;
        m_dragStartPosition = event.GetPosition();
        m_lastPosition = event.GetPosition();
        m_lastDragTime = ::wxGetLocalTimeMillis();

        SetFocus();
    }
    else if (event.GetEventType() == wxEVT_MIDDLE_UP)
    {
        SetFocus();
        if (IsMouseCaptured())
            ThumbwheelReleaseMouse();
        else
            ThumbwheelCaptureMouse();
    }
    else if (event.GetEventType() == wxEVT_LEFT_UP)
    {
        if (IsMouseCaptured())
            ThumbwheelReleaseMouse();

        if (m_dragState != wxTHUMBWHEEL_DRAG_DRAGGING)
        {
            wxRect rect(GetClientRect());
            wxRect rectUpper(wxRect(0, 0, rect.GetWidth(), rect.GetHeight()/3));
            wxRect rectMiddle(wxRect(0, rect.GetHeight()/3, rect.GetWidth(), rect.GetHeight()/3));
            wxRect rectLower(wxRect(0, 2*rect.GetHeight()/3, rect.GetWidth(), rect.GetHeight()/3));

            if (IsStationary() && !IsFreewheeling())
            {
                if (m_timer.IsRunning())
                    Stop();

                if (rectUpper.Contains(event.GetPosition()))
                {
                    AddAngle(m_speedLineIncrement + m_acceleration);

                    m_cumulativeAngleAtLastEvent = 0.0;
                    m_cumulativeAngleForEvents = m_speedLineIncrement + m_acceleration;

                    ShowWheel();
                }
                else if (rectLower.Contains(event.GetPosition()))
                {
                    AddAngle(- m_speedLineIncrement - m_acceleration);

                    m_cumulativeAngleAtLastEvent = 0.0;
                    m_cumulativeAngleForEvents = - m_speedLineIncrement - m_acceleration;

                    ShowWheel();
                }
            }
            else
            {
                double oldSpeed = m_speed;

                if (rectUpper.Contains(event.GetPosition()))
                {
                    m_speed += m_speedLineIncrement + m_acceleration;
                }
                else if (rectLower.Contains(event.GetPosition()))
                {
                    m_speed -= m_speedLineIncrement - m_acceleration;
                }
                else if (rectMiddle.Contains(event.GetPosition()))
                {
                    m_speed = 0.0;
                }

                if (m_speed == 0.0)
                    Stop();
                else if (oldSpeed == 0.0 || !m_timer.IsRunning())
                    Start();
            }
        }
        m_dragState = wxTHUMBWHEEL_DRAG_NONE;
    }
    else if (event.GetEventType() == wxEVT_MOTION)
    {
        if (event.LeftIsDown() && (m_dragState == wxTHUMBWHEEL_DRAG_START || m_dragState == wxTHUMBWHEEL_DRAG_DRAGGING))
        {
            if (GetClientSize().y > 0)
            {
                int deltaY = event.GetPosition().y - m_lastPosition.y;
                int deltaFromStartY = abs(event.GetPosition().y - m_dragStartPosition.y);
                if (m_dragState == wxTHUMBWHEEL_DRAG_START && deltaFromStartY < 3)
                {
                    return;
                }

                if (!IsMouseCaptured())
                    ThumbwheelCaptureMouse();

                int oldState = m_dragState;

                m_dragState = wxTHUMBWHEEL_DRAG_DRAGGING;

                double circumference = 2 * M_PI * (GetClientSize().y / 2.0);

                if (oldState == wxTHUMBWHEEL_DRAG_START)
                {
                    m_lastAutoScrollMoveTime = ::wxGetLocalTimeMillis();
                    m_lastAutoScrollRotateTime = 0;
                    m_lastAutoScrollPosition = event.GetPosition().y;
                    m_isAutoScrolling = false;
                }

                if (IsStationary() && !IsFreewheeling())
                {
                    if (oldState == wxTHUMBWHEEL_DRAG_START)
                    {
                        m_cumulativeAngleAtLastEvent = 0.0;
                        m_cumulativeAngleForEvents = 0.0;

                        // Start so we can turn the wheel automatically if we've dragged out
                        // of the window area
                        if (!m_timer.IsRunning())
                            Start();
                    }

                    // Use position change to calculate rotation angle
                    double degreesMoved = (360.0 * double(-deltaY) / circumference);
                    
                    AddAngle(degreesMoved);

                    m_cumulativeAngleForEvents += degreesMoved;

                    ShowWheel();

                    m_lastPosition = event.GetPosition();
                }
                else
                {
                    wxLongLong t = ::wxGetLocalTimeMillis();

                    // Drag the wheel
                    wxLongLong deltaT = t - m_lastDragTime;

                    if (deltaT.GetValue() > 0)
                    {
                        // Calculate how many degrees this pixel delta accounts for;
                        // then we can calculate the angular speed.
                        double degreesPerSecond = (360.0 * double(-deltaY) / circumference) / (deltaT.GetValue() / 1000.0);

                        double oldSpeed = m_speed;
                        m_speed = degreesPerSecond;

                        if (oldSpeed == 0.0 || !m_timer.IsRunning())
                            Start();

                        m_lastPosition = event.GetPosition();
                        m_lastDragTime = t;
                    }
                }
            }
        }
    }
    else if (event.GetEventType() == wxEVT_MOUSEWHEEL)
    {
        // Let's assume, for now, that one event equals one line up/down.
        // In future, use rotation value to calculate how much actually we have rotated,
        // by dividing by delta and using that as a proportion of a line.

        double customDirection = m_reverseWheelDirection ? -1.0 : 1.0;

        if (IsStationary() && !IsFreewheeling())
        {
            // Use position change to calculate rotation angle
            double degreesMoved = 0.0;
            if (event.GetWheelRotation() > 0)
                degreesMoved = customDirection * (m_speedLineIncrement + m_acceleration);
            else
                degreesMoved = customDirection * (- m_speedLineIncrement - m_acceleration);

            AddAngle(degreesMoved);

            m_cumulativeAngleAtLastEvent = 0.0;
            m_cumulativeAngleForEvents = degreesMoved;

            ShowWheel();

            m_lastPosition = event.GetPosition();
        }
        else
        {
            wxLongLong t = ::wxGetLocalTimeMillis();

            // Drag the wheel
            wxLongLong deltaT = t - m_lastDragTime;

            double direction = event.GetWheelRotation() > 0 ? (customDirection * 1.0) : (customDirection * -1.0);

            if (deltaT.GetValue() > 0)
            {
                // Calculate how many degrees this pixel delta accounts for;
                // then we can calculate the angular speed.
                double degreesPerSecond = direction * double(m_speedLineIncrement + m_acceleration) / (deltaT.GetValue() / 1000.0);

                double oldSpeed = m_speed;
                m_speed = degreesPerSecond;

                if (oldSpeed == 0.0 || !m_timer.IsRunning())
                    Start();

                m_lastPosition = event.GetPosition();
                m_lastDragTime = t;
            }
        }
    }
}

void wxThumbwheel::OnChar(wxKeyEvent& event)
{
    event.Skip();
}

void wxThumbwheel::OnKeyEvent(wxKeyEvent& event)
{
    if (IsEnabled() &&
       (event.GetKeyCode() == WXK_UP ||
        event.GetKeyCode() == WXK_DOWN ||
        event.GetKeyCode() == WXK_PAGEUP ||
        event.GetKeyCode() == WXK_PAGEDOWN ||
        event.GetKeyCode() == WXK_HOME ||
        event.GetKeyCode() == WXK_END ||
        event.GetKeyCode() == WXK_RETURN ||
        event.GetKeyCode() == WXK_ESCAPE
        ))
    {
        double oldSpeed = m_speed;

        if (IsStationary() && !IsFreewheeling())
        {
            if (event.GetKeyCode() == WXK_UP)
            {
                AddAngle(m_speedLineIncrement + m_acceleration);

                m_cumulativeAngleAtLastEvent = 0.0;
                m_cumulativeAngleForEvents = m_speedLineIncrement + m_acceleration;

                ShowWheel();
            }
            else if (event.GetKeyCode() == WXK_DOWN)
            {
                AddAngle(- m_speedLineIncrement - m_acceleration);

                m_cumulativeAngleAtLastEvent = 0.0;
                m_cumulativeAngleForEvents = - m_speedLineIncrement - m_acceleration;

                ShowWheel();
            }
            if (event.GetKeyCode() == WXK_PAGEUP)
            {
                AddAngle(m_speedPageIncrement);

                m_cumulativeAngleAtLastEvent = 0.0;
                m_cumulativeAngleForEvents = m_speedPageIncrement;

                ShowWheel();
            }
            else if (event.GetKeyCode() == WXK_PAGEDOWN)
            {
                AddAngle(- m_speedPageIncrement);

                m_cumulativeAngleAtLastEvent = 0.0;
                m_cumulativeAngleForEvents = - m_speedPageIncrement;

                ShowWheel();
            }
        }
        else
        {
            if (event.GetKeyCode() == WXK_UP)
            {
                m_speed += (m_speedLineIncrement + m_acceleration);
            }
            else if (event.GetKeyCode() == WXK_DOWN)
            {
                m_speed -= (m_speedLineIncrement + m_acceleration);
            }
            if (event.GetKeyCode() == WXK_PAGEUP)
            {
                m_speed += m_speedPageIncrement;
            }
            else if (event.GetKeyCode() == WXK_PAGEDOWN)
            {
                m_speed -= m_speedPageIncrement;
            }
            else if (event.GetKeyCode() == WXK_RETURN || event.GetKeyCode() == WXK_ESCAPE)
            {
                m_speed = 0.0;
            }
            if (m_speed == 0.0)
                Stop();
            else if (oldSpeed == 0.0)
                Start();
        }

        if (event.GetKeyCode() == WXK_ESCAPE && (!wxGetMouseState().LeftIsDown()))
        {
            if (IsMouseCaptured())
                ThumbwheelReleaseMouse();
        }
        
        if (event.GetKeyCode() == WXK_HOME)
        {
            wxScrollEvent event(wxEVT_SCROLL_TOP, GetId(), (int) 0, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);
        }
        else if (event.GetKeyCode() == WXK_END)
        {
            wxScrollEvent event(wxEVT_SCROLL_BOTTOM, GetId(), (int) 0, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);
        }

        return;
    }

    event.Skip();
}

void wxThumbwheel::OnCaptureLost(wxMouseCaptureLostEvent& event)
{
    SetCursor(wxNullCursor);
    m_isMouseCaptured = false;
#if 0 // def __WXMSW__
    wxSystemOptions::SetOption(wxT("mousewheel.send-to-focus"), 0);
#endif
    m_dragState = wxTHUMBWHEEL_DRAG_NONE;
    if (m_speed == 0.0)
        Stop();
}

// Emit an event if we have turned enough
void wxThumbwheel::CheckEmitEvent()
{
    // TODO: not sure if m_speedPageIncrement is really the same as the actual angle used for
    // reporting events... is the speed (almost, force) given by a click or page key near enough
    // the angle turned before we report an event? Perhaps near enough.

    double delta = m_cumulativeAngleForEvents - m_cumulativeAngleAtLastEvent;
    bool sentEvent = false;

    if (delta > 0.0)
    {
        while (delta >= m_speedPageIncrement)
        {
            delta -= m_speedPageIncrement;

            wxScrollEvent event(wxEVT_SCROLL_PAGEUP, GetId(), (int) m_speedPageIncrement, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);

            sentEvent = true;
        }
        while (delta >= m_speedLineIncrement)
        {
            delta -= m_speedLineIncrement;

            wxScrollEvent event(wxEVT_SCROLL_LINEUP, GetId(), (int) m_speedLineIncrement, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);

            sentEvent = true;
        }
    }
    else if (delta < 0.0)
    {
        while (delta <= - m_speedPageIncrement)
        {
            delta += m_speedPageIncrement;

            wxScrollEvent event(wxEVT_SCROLL_PAGEDOWN, GetId(), (int) m_speedPageIncrement, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);

            sentEvent = true;
        }
        while (delta <= - m_speedLineIncrement)
        {
            delta += m_speedLineIncrement;

            wxScrollEvent event(wxEVT_SCROLL_LINEDOWN, GetId(), (int) m_speedLineIncrement, wxVERTICAL);
            event.SetEventObject(this);
            GetEventHandler()->ProcessEvent(event);

            sentEvent = true;
        }
    }
    
    if (sentEvent)
        m_cumulativeAngleAtLastEvent = m_cumulativeAngleForEvents;
}

// Decouple spinning from events e.g. during long operation
// so allow catch-up time
void wxThumbwheel::Decouple()
{
    m_decoupleCount ++;
}

// Recouple spinning to events
void wxThumbwheel::Recouple()
{
    m_decoupleCount --;
}
