/////////////////////////////////////////////////////////////////////////////
// Name:        timerctrl.h
// Purpose:     Timer control
// Author:      Julian Smart
// Modified by:
// Created:     2004-06-05
// RCS-ID:      $Id: timerctrl.h,v 1.2 2007/02/02 15:56:36 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TIMERCTRL_H_
#define _WX_TIMERCTRL_H_

#include "wx/window.h"
#include "wx/control.h"

#include "uiutils/ledctrl.h"

class wxEraseEvent;
class wxPaintEvent;
class wxSizeEvent;

/*
 * A class to implement a count-down timer
 */

class wxTimer;
class wxStopWatch;
class wxCountdownEvent;

class wxCountdownTimer: public wxEvtHandler
{
public:
    wxCountdownTimer();
    ~wxCountdownTimer();

    // Start the timer and stopwatch
    bool Start(long seconds, int id = -1, const wxString& taskDescription = wxEmptyString, const wxString& finishMessage = wxEmptyString);

    // Start counting up instead of down
    bool StartCountingUp(int id = -1, const wxString& taskDescription = wxEmptyString, const wxString& finishMessage = wxEmptyString);

    // Stop the timer
    bool Stop();

    // Pause the timer
    bool Pause();

    // Pause the timer
    bool Resume();

    // Is the timer going?
    bool IsRunning() const;

    // Is the timer paused?
    bool IsPaused() const { return m_paused; }

    // The total number of seconds requested in Start
    long GetSecondsRequested();

    // The minutes and seconds requested
    bool GetMinutesSecondsRequested(int& minutes, int& seconds);

    // The total number of seconds yet to go
    long GetTotalSecondsToGo();

    // The total number of seconds elapsed
    long GetTotalSecondsElapsed();

    // The total number of seconds yet to go
    long GetTotalMillisecondsToGo();

    // The total number of seconds elapsed
    long GetTotalMillisecondsElapsed();

    // True if counting down, false if counting up
    bool IsCountingDown() const { return m_countingDown; }
    void SetCountingDown(bool b) { m_countingDown = b; }

    // The timer id passed to Start
    int GetId() const { return m_id; }
    void SetId(int id) { m_id = id; }

    // The task description as passed to Start()
    void SetTaskDescription(const wxString& descr) { m_taskDescription = descr; }
    const wxString& GetTaskDescription() const { return m_taskDescription ; }

    // The task description as passed to Start()
    void SetFinishMessage(const wxString& finishMsg) { m_finishMessage = finishMsg; }
    const wxString& GetFinishMessage() const { return m_finishMessage; }

    // The number of milliseconds between ticks
    void SetTimerResolution(int resolution) { m_timerResolution = resolution; }
    int GetTimerResolution() const { return m_timerResolution ; }

    // The formatted minutes and seconds, e.g. "12", "59"
    bool GetMinutesAndSecondsToGo(wxString& minutes, wxString& seconds, int maxMinutesDigits = 2, bool padZeroes = true);

    // Add client
    void AddClient(wxEvtHandler* client);

    // Insert client (and therefore give it priority)
    void InsertClient(wxEvtHandler* client);

    // Remove client
    void RemoveClient(wxEvtHandler* client);

    // Notify event handler, which we then pass on as a wxCountdownEvent
    void OnNotify(wxTimerEvent& event);

    // Notify clients
    void NotifyClients(wxCountdownEvent& event);

    // Get timer
    wxTimer* GetTimer() const { return m_timer; }

    DECLARE_EVENT_TABLE()
protected:
    // True if counting down, false if counting up
    bool            m_countingDown;
    long            m_secondsRequested; // how many seconds requested
    long            m_secondsToGo; // If inactive/paused, when the clock was stopped
    wxTimer*        m_timer;
    wxStopWatch*    m_stopwatch;
    bool            m_paused;
    wxList          m_clients;
    int             m_id;
    int             m_timerResolution; // how many milliseconds between ticks
    wxString        m_taskDescription;
    wxString        m_finishMessage;
};


// ----------------------------------------------------------------------------
// enum and styles
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// wxLEDNumberCtrl
// ----------------------------------------------------------------------------

class wxTimerCtrl : public wxLEDNumberCtrl
{
public:
    // Constructors.
    wxTimerCtrl();
    wxTimerCtrl(wxWindow *parent, wxWindowID id = -1,
                    const wxPoint& pos = wxDefaultPosition,
                    const wxSize& size = wxDefaultSize,
                    long style = wxLED_ALIGN_LEFT | wxLED_DRAW_FADED);

    // Create functions.
    bool Create(wxWindow *parent, wxWindowID id = -1,
                    const wxPoint& pos = wxDefaultPosition,
                    const wxSize& size = wxDefaultSize,
                    long style = 0);

    // The formatted minutes and seconds, e.g. "12 59"
    wxString FormatTimeRemaining(long secondsRemaining, int maxMinutesDigits = 2);
    void SetTimeRemaining(long secondsRemaining, int maxMinutesDigits = 2);

private:
    // Events.
    DECLARE_EVENT_TABLE()

    void OnTick(wxCountdownEvent& event);
    void OnLeftClick(wxMouseEvent& event);
};

// ----------------------------------------------------------------------------
// wxCountdownEvent
// ----------------------------------------------------------------------------

class WXDLLEXPORT wxCountdownEvent : public wxEvent
{
public:
    wxCountdownEvent()
    {
        m_eventType = -1;
        m_secondsToGo = -1;
        m_secondsElapsed = 0;
        m_countingDown = true;
        m_client = NULL;
    }
    wxCountdownEvent(const wxCountdownEvent& event)
    {
        m_eventType = event.m_eventType;
        m_secondsToGo = event.m_secondsToGo;
        m_countingDown = event.m_countingDown;
        m_secondsElapsed = event.m_secondsElapsed;
        m_client = event.m_client;
    }
    wxCountdownEvent(int timerid, int eventType, int secondsToGo, int secondsElapsed, bool countingDown = true) : wxEvent(timerid)
    {
        m_eventType = eventType;
        m_secondsToGo = secondsToGo;
        m_secondsElapsed = secondsElapsed;
        m_countingDown = countingDown;
        m_client = NULL;
    }

    // accessors
    int GetSecondsToGo() const { return m_secondsToGo; }
    void SetSecondsToGo(int sec) { m_secondsToGo = sec; }

    int GetSecondsElapsed() const { return m_secondsElapsed; }
    void SetSecondsElapsed(int sec) { m_secondsElapsed = sec; }

    bool GetCountingDown() const { return m_countingDown; }
    void SetCountingDown(bool b) { m_countingDown = b; }

    wxEvtHandler* GetClient() const { return m_client; }
    void SetClient(wxEvtHandler* evtHandler) { m_client = evtHandler; }

    // implement the base class pure virtual
    virtual wxEvent *Clone() const { return new wxCountdownEvent(*this); }

private:
    int m_secondsToGo;
    int m_secondsElapsed;
    bool m_countingDown;
    wxEvtHandler*   m_client;

    DECLARE_DYNAMIC_CLASS(wxCountdownEvent)
};

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COUNTDOWN_TICK, 850)
    DECLARE_EVENT_TYPE(wxEVT_COUNTDOWN_FINISHED, 851)
    DECLARE_EVENT_TYPE(wxEVT_COUNTDOWN_STOPPED, 852)
    DECLARE_EVENT_TYPE(wxEVT_COUNTDOWN_STARTED, 853)
END_DECLARE_EVENT_TYPES()


typedef void (wxEvtHandler::*wxCountdownEventFunction)(wxCountdownEvent&);

#define EVT_COUNTDOWN_TICK(timerid, func) \
    DECLARE_EVENT_TABLE_ENTRY( wxEVT_COUNTDOWN_TICK, timerid, -1, (wxObjectEventFunction) (wxEventFunction)  (wxCountdownEventFunction) & func, NULL),

#define EVT_COUNTDOWN_FINISHED(timerid, func) \
    DECLARE_EVENT_TABLE_ENTRY( wxEVT_COUNTDOWN_FINISHED, timerid, -1, (wxObjectEventFunction) (wxEventFunction)  (wxCountdownEventFunction) & func, NULL),

#define EVT_COUNTDOWN_STOPPED(timerid, func) \
    DECLARE_EVENT_TABLE_ENTRY( wxEVT_COUNTDOWN_STOPPED, timerid, -1, (wxObjectEventFunction) (wxEventFunction)  (wxCountdownEventFunction) & func, NULL),

#define EVT_COUNTDOWN_STARTED(timerid, func) \
    DECLARE_EVENT_TABLE_ENTRY( wxEVT_COUNTDOWN_STARTED, timerid, -1, (wxObjectEventFunction) (wxEventFunction)  (wxCountdownEventFunction) & func, NULL),


#endif
