// ============================================================================
// headers
// ============================================================================

#include "pch/pch.h"

#include "wx/dcclient.h"
#include "wx/dcmemory.h"
#include "wx/intl.h"

#include "wx/timer.h"
#include "uiutils/timerctrl.h"

// ============================================================================
// wxTimerCtrl class implementation
// ============================================================================

BEGIN_EVENT_TABLE(wxTimerCtrl, wxLEDNumberCtrl)
    EVT_COUNTDOWN_TICK(-1, wxTimerCtrl::OnTick)
    EVT_COUNTDOWN_STARTED(-1, wxTimerCtrl::OnTick)
    EVT_COUNTDOWN_FINISHED(-1, wxTimerCtrl::OnTick)
    EVT_COUNTDOWN_STOPPED(-1, wxTimerCtrl::OnTick)
    EVT_LEFT_DOWN(wxTimerCtrl::OnLeftClick)
END_EVENT_TABLE()


wxTimerCtrl::wxTimerCtrl()
{
}


wxTimerCtrl::wxTimerCtrl(wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style)
{
    Create(parent, id, pos, size, style);
}


bool wxTimerCtrl::Create(wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style)
{
    bool RetVal = wxLEDNumberCtrl::Create(parent, id, pos, size, style);

    SetInitialSize(size);

    wxString str = FormatTimeRemaining(0, 3);
    SetTimeRemaining(0, 3);

    return RetVal;
}

// The formatted minutes and seconds, e.g. "12 59"
wxString wxTimerCtrl::FormatTimeRemaining(long secondsRemaining, int maxMinutesDigits)
{
    wxString minutes, seconds;

    long minutesOnly = secondsRemaining/60;
    long secondsOnly = secondsRemaining - minutesOnly * 60;

    minutes.Printf(wxT("%d"), (int) minutesOnly);
    minutes.Pad(maxMinutesDigits - minutes.Length(), wxT('0'), false);

    seconds.Printf(wxT("%d"), (int) secondsOnly);
    seconds.Pad(2 - seconds.Length(), wxT('0'), false);

    return minutes + wxT(" ") + seconds;
}

void wxTimerCtrl::OnTick(wxCountdownEvent& event)
{
    if (event.GetCountingDown())
        SetTimeRemaining(event.GetSecondsToGo(), 3);
    else
        SetTimeRemaining(event.GetSecondsElapsed(), 3);
}

void wxTimerCtrl::OnLeftClick(wxMouseEvent& event)
{
    wxCommandEvent commandEvent(wxEVT_COMMAND_BUTTON_CLICKED, GetId());
    GetEventHandler()->ProcessEvent(commandEvent);
}

void wxTimerCtrl::SetTimeRemaining(long secondsRemaining, int maxMinutesDigits)
{
    wxString str = FormatTimeRemaining(secondsRemaining, maxMinutesDigits);
    SetValue(str);
}

/*
 * A class to implement a count-down timer
 */

BEGIN_EVENT_TABLE(wxCountdownTimer, wxEvtHandler)
    EVT_TIMER(-1, wxCountdownTimer::OnNotify)
END_EVENT_TABLE()

wxCountdownTimer::wxCountdownTimer()
{
    m_countingDown = true;
    m_secondsRequested = 0; // how many seconds requested
    m_secondsToGo = 0; // If inactive, when the clock was stopped
    m_timer = new wxTimer;
    m_stopwatch = new wxStopWatch;
    m_stopwatch->Pause();
    m_paused = false;
    m_timerResolution = 200; // Get called back every 200 ms to make sure updating is OK
}

wxCountdownTimer::~wxCountdownTimer()
{
    if (m_timer->IsRunning())
        m_timer->Stop();

    delete m_timer;
    delete m_stopwatch;
}

// Start the timer and stopwatch
bool wxCountdownTimer::Start(long seconds, int id, const wxString& taskDescription, const wxString& finishMessage)
{
    if (m_timer->IsRunning())
    {
        m_timer->Stop();
    }

    m_countingDown = true;
    m_taskDescription = taskDescription;
    m_finishMessage = finishMessage;
    m_id = id;
    m_secondsToGo = seconds;
    m_secondsRequested = seconds;
    m_paused = false;
    m_timer->SetOwner(this, id);
    m_timer->Start(m_timerResolution, wxTIMER_CONTINUOUS);
    m_stopwatch->Start(0);

    wxCountdownEvent countDownEvent(GetId(), wxEVT_COUNTDOWN_STARTED, GetTotalSecondsToGo(), GetTotalSecondsElapsed());
    NotifyClients(countDownEvent);

    return true;
}

// Start the timer and stopwatch
bool wxCountdownTimer::StartCountingUp(int id, const wxString& taskDescription, const wxString& finishMessage)
{
    if (m_timer->IsRunning())
    {
        m_timer->Stop();
    }

    m_countingDown = false;
    m_taskDescription = taskDescription;
    m_finishMessage = finishMessage;
    m_id = id;
    m_secondsToGo = 0;
    m_secondsRequested = 0;
    m_paused = false;
    m_timer->SetOwner(this, id);
    m_timer->Start(m_timerResolution, wxTIMER_CONTINUOUS);
    m_stopwatch->Start(0);

    wxCountdownEvent countDownEvent(GetId(), wxEVT_COUNTDOWN_STARTED, GetTotalSecondsToGo(), GetTotalSecondsElapsed(), false);
    NotifyClients(countDownEvent);

    return true;
}

// Stop the timer
bool wxCountdownTimer::Stop()
{
    if (m_timer->IsRunning())
    {
        m_timer->Stop();
    }
    m_stopwatch->Pause();
    m_paused = false;

    wxCountdownEvent countDownEvent(GetId(), wxEVT_COUNTDOWN_STOPPED, GetTotalSecondsToGo(), GetTotalSecondsElapsed(), IsCountingDown());
    NotifyClients(countDownEvent);

    return true;
}

// Pause the timer
bool wxCountdownTimer::Pause()
{
    if (!IsRunning() || IsPaused())
        return false;

    m_timer->Stop();
    m_stopwatch->Pause();
    m_paused = true;
    if (m_countingDown)
    {
        m_secondsToGo = wxMax(0, m_secondsRequested - (m_stopwatch->Time() / 1000)) ;

        if (m_secondsToGo == 0)
        {
            m_paused = false;
        }
    }

    return true;
}

// Pause the timer
bool wxCountdownTimer::Resume()
{
    if (!IsPaused() || IsRunning())
        return false;

    m_paused = false;
    m_timer->SetOwner(this, m_id);
    m_timer->Start(m_timerResolution, wxTIMER_CONTINUOUS);
    m_stopwatch->Resume();
    return true;
}


// Is the timer going?
bool wxCountdownTimer::IsRunning() const
{
    return m_timer->IsRunning();
}

// The total number of seconds requested in Start
long wxCountdownTimer::GetSecondsRequested()
{
    return m_secondsRequested;
}

// The total number of seconds yet to go
long wxCountdownTimer::GetTotalSecondsToGo()
{
    if (IsPaused())
        return m_secondsToGo;
    else if (IsRunning())
        return wxMax(0, m_secondsRequested - (m_stopwatch->Time() / 1000)) ;
    else
        return 0;
}

// The total number of seconds elapsed
long wxCountdownTimer::GetTotalSecondsElapsed()
{
    return (m_stopwatch->Time() / 1000);
}

// The total number of milliseconds yet to go
long wxCountdownTimer::GetTotalMillisecondsToGo()
{
    if (IsPaused())
        return m_secondsToGo*1000;
    else if (IsRunning())
        return wxMax(0, m_secondsRequested*1000 - (m_stopwatch->Time())) ;
    else
        return 0;
}

// The total number of milliseconds elapsed
long wxCountdownTimer::GetTotalMillisecondsElapsed()
{
    return m_stopwatch->Time();
}

// The minutes and seconds requested
bool wxCountdownTimer::GetMinutesSecondsRequested(int& minutes, int& seconds)
{
    minutes = m_secondsRequested/60;
    seconds = m_secondsRequested - minutes * 60;
    return true;
}


// The formatted minutes and seconds, e.g. "12", "59"
bool wxCountdownTimer::GetMinutesAndSecondsToGo(wxString& minutes, wxString& seconds, int maxMinutesDigits, bool padZeroes)
{
    long secondsToGo = GetTotalSecondsToGo();

    long minutesOnly = secondsToGo/60;
    long secondsOnly = secondsToGo - minutesOnly * 60;

    minutes.Printf(wxT("%d"), (int) minutesOnly);
    minutes.Pad(maxMinutesDigits - minutes.Length(), wxT('0'), false);

    seconds.Printf(wxT("%d"), (int) secondsOnly);
    seconds.Pad(2 - seconds.Length(), wxT('0'), false);

    return true;
}

// Notify event handler, which we then pass on as a wxCountdownEvent
void wxCountdownTimer::OnNotify(wxTimerEvent& event)
{
    long secondsLeft = GetTotalSecondsToGo();
    long secondsElapsed = GetTotalSecondsElapsed();

    if (secondsLeft <= 0 && IsCountingDown())
    {
        m_timer->Stop();

        wxCountdownEvent countDownEvent(GetId(), wxEVT_COUNTDOWN_FINISHED, secondsLeft, secondsElapsed, IsCountingDown());
        NotifyClients(countDownEvent);
    }
    else
    {
        wxCountdownEvent countDownEvent(GetId(), wxEVT_COUNTDOWN_TICK, secondsLeft, secondsElapsed, IsCountingDown());
        NotifyClients(countDownEvent);
    }
}

// Notify clients
void wxCountdownTimer::NotifyClients(wxCountdownEvent& event)
{
    wxList::compatibility_iterator node = m_clients.GetFirst();
    while (node)
    {
        wxEvtHandler* client = (wxEvtHandler*) node->GetData();
        event.SetClient(client);
        client->ProcessEvent(event);

        node = node->GetNext();
    }
}

// Add client
void wxCountdownTimer::AddClient(wxEvtHandler* client)
{
    if (!m_clients.Find(client))
        m_clients.Append(client);
}

// Insert client (give it priority)
void wxCountdownTimer::InsertClient(wxEvtHandler* client)
{
    if (!m_clients.Find(client))
        m_clients.Insert(client);
}

// Remove client
void wxCountdownTimer::RemoveClient(wxEvtHandler* client)
{
    m_clients.DeleteObject(client);
}

IMPLEMENT_DYNAMIC_CLASS(wxCountdownEvent, wxEvent)

DEFINE_EVENT_TYPE(wxEVT_COUNTDOWN_TICK)
DEFINE_EVENT_TYPE(wxEVT_COUNTDOWN_FINISHED)
DEFINE_EVENT_TYPE(wxEVT_COUNTDOWN_STARTED)
DEFINE_EVENT_TYPE(wxEVT_COUNTDOWN_STOPPED)
