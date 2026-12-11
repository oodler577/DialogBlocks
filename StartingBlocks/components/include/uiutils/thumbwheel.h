/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/thumbwheel.h
// Purpose:     Implements wxThumbwheel, a spinning wheel with inertia
// Author:      Julian Smart
// Modified by: 
// Created:     2021-01-31
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _THUMBWHEEL_H_
#define _THUMBWHEEL_H_

#include "wx/timer.h"

/**
    wxThumbwheel class declaration
 */

class wxThumbwheel: public wxControl
{    
    DECLARE_DYNAMIC_CLASS( wxThumbwheel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxThumbwheel();
    wxThumbwheel(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(30, 120), long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(30, 120), long style = 0);

    /// Destructor
    ~wxThumbwheel();

// Operations

    /// Reset the control
    virtual void Reset();

    /// Start spinning or prepare for spinning
    virtual void Start();

    /// Stop spinning
    virtual void Stop();

    /// Decouple spinning from events e.g. during long operation
    /// so allow catch-up time
    void Decouple();

    /// Recouple spinning to events
    void Recouple();

    /// Are we decoupled?
    bool IsDecoupled() const { return m_decoupleCount > 0; }

    /// Update calculations and wheel - can be called while uncoupled to ensure
    /// we don't get a big jump when we decouple and then get the first
    /// timer tick for a while
    void UpdateWheel();
    void UpdateWheelNoEvents();

    /// Just show the wheel and emit events
    void ShowWheel();

    /// Are we stationary?
    bool IsStationary() const { return m_speed == 0.0; }

    /// Are we freewheeling?
    bool IsFreewheeling() const { return m_frictionFactor < 10; }

// Accessors

    /// The current angle of the wheel (0-359.99)
    double GetCurrentAngle() const { return m_currentAngle; }
    void SetCurrentAngle(double angle) { m_currentAngle = angle; }

    /// The cumulative angle since it was last reset
    double GetCumulativeAngle() const { return m_cumulativeAngle; }
    void SetCumulativeAngle(double angle) { m_cumulativeAngle = angle; }

    /// The number of 'grooves' in the wheel
    int GetGrooveCount() const { return m_grooveCount; }
    void SetGrooveCount(int count) { m_grooveCount = count; }

    /// The height of each groove
    int GetGrooveHeight() const { return m_grooveHeight; }
    void SetGrooveHeight(int h) { m_grooveHeight = h; }

    /// The current speed of rotation (degrees per second)
    double GetSpeed() const { return m_speed; }
    void SetSpeed(double speed) { m_speed = speed; }

    /// Extra speed to add when rotating by line. Zero by default.
    double GetAcceleration() const { return m_acceleration; }
    void SetAcceleration(double d) { m_acceleration = d; }

    /// The speed increment when clicking at the top or bottom of the wheel
    double GetSpeedLineIncrement() const { return m_speedLineIncrement; }
    void SetSpeedLineIncrement(double inc) { m_speedLineIncrement = inc; }

    /// The speed increment when paging up or down
    double GetSpeedPageIncrement() const { return m_speedPageIncrement; }
    void SetSpeedPageIncrement(double inc) { m_speedPageIncrement = inc; }

    /// The friction factor, from 0 (no friction) to 10 (stops immediately)
    int GetFrictionFactor() const { return m_frictionFactor; }
    void SetFrictionFactor(int factor) { m_frictionFactor = factor; }

    /// The timer resolution: how many milliseconds between ticks
    int GetTimerResolution() const { return m_timerResolution; }
    void SetTimerResolution(int res) { m_timerResolution = res; }

    /// The interval in ms between auto-scrolls when dragging beyond the thumbwheel.
    int GetAutoScrollInterval() const { return m_autoScrollInterval; }
    void SetAutoScrollInterval(int i) { m_autoScrollInterval = i; }

    /// The interval in ms between stopping the mouse moving, and starting auto-scroll
    int GetAutoScrollStartDelay() const { return m_autoScrollStartDelay; }
    void SetAutoScrollStartDelay(int i) { m_autoScrollStartDelay = i; }

    /// Reverse the wheel direction, e.g. to override a system behaviour
    bool GetReverseWheelDirection() const { return m_reverseWheelDirection; }
    void SetReverseWheelDirection(bool b) { m_reverseWheelDirection = b; }

// Implementation

    /// Initialises member variables
    void Init();

    virtual wxSize DoGetBestSize() const;
    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

    virtual bool AcceptsFocus() const { return true; }

    void OnPaint(wxPaintEvent& event);
    void OnErase(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnMouse(wxMouseEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnKeyEvent(wxKeyEvent& event);
    void OnCaptureLost(wxMouseCaptureLostEvent& event);

    static double ToRadians(double d);
    static double ToDegrees(double r);

    void CreateBuffer();
    virtual void DrawBackground(wxDC& dc);
    virtual void DrawGrooves(wxDC& dc);
    virtual void ComputeCurrentAngle(bool emitEvents);

    /// Emit an event if we have turned enough
    void CheckEmitEvent();

    /// Add an angle and normalise to 0 .. 360
    void AddAngle(double inc);

    /// Is the mouse captured?
    bool IsMouseCaptured() const { return m_isMouseCaptured; }
    void ThumbwheelCaptureMouse();
    void ThumbwheelReleaseMouse();

// Member variables

    /// All angles in degrees

    /// The current angle of the wheel (0-359.99)
    double  m_currentAngle;

    /// The cumulative angle since it was last reset
    double  m_cumulativeAngle;

    /// The number of 'grooves' in the wheel
    int     m_grooveCount;

    /// The height of each groove
    int     m_grooveHeight;

    /// The current speed of rotation (degrees per second)
    double  m_speed;

    /// The speed increment when clicking at the top or bottom of the wheel
    double  m_speedLineIncrement;

    /// The speed increment when paging up or down
    double  m_speedPageIncrement;

    /// Extra speed to add when rotating by line. Zero by default.
    double  m_acceleration;

    /// The timer resolution: how many milliseconds between ticks
    int     m_timerResolution;

    /// The friction factor, from 0 (no friction) to 10 (stops immediately)
    int     m_frictionFactor;

    /// The interval in ms between auto-scrolls when dragging beyond the thumbwheel.
    int     m_autoScrollInterval;

    /// The interval in ms between stopping the mouse moving, and starting auto-scroll
    int     m_autoScrollStartDelay;

    /// The last angle drawn
    double  m_lastAngle;

    /// When the last angle was saved
    wxLongLong  m_lastAngleTime;

    /// Timer
    wxTimer m_timer;

    /// Buffer bitmap
    wxBitmap m_buffer;

    /// Current drag state
    int     m_dragState;

    /// Decouple count, allowing nested Decouple/Recouple calls
    int     m_decoupleCount;

    /// Is the mouse captured?
    bool    m_isMouseCaptured;

    /// Reverse the wheel direction, e.g. to override a system behaviour
    bool    m_reverseWheelDirection;

    /// True if we're out of the control window area
    /// and we've not moved the mouse for a bit
    bool    m_isAutoScrolling;
    wxLongLong m_lastAutoScrollMoveTime;
    wxLongLong m_lastAutoScrollRotateTime;
    int     m_lastAutoScrollPosition;

    /// Last mouse position
    wxPoint m_lastPosition;
    wxPoint m_dragStartPosition;
    wxLongLong m_lastDragTime;

    /// For calculating when to send an event
    double m_cumulativeAngleAtLastEvent;
    double m_cumulativeAngleForEvents;
};

// Dragging state
#define wxTHUMBWHEEL_DRAG_NONE                    0
#define wxTHUMBWHEEL_DRAG_START                   1
#define wxTHUMBWHEEL_DRAG_DRAGGING                2

#endif
    // _THUMBWHEEL_H_
