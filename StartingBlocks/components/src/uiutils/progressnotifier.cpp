/////////////////////////////////////////////////////////////////////////////
// Name:        progressnotifier.cpp
// Purpose:     Progress notification base class, for flexible and
//              customisable progress windows.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-20
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/progdlg.h"
#include "wx/arrimpl.cpp"

#include "uiutils/progressnotifier.h"

IMPLEMENT_CLASS(wxProgressNotifierTask, wxObject)

void wxProgressNotifierTask::Copy(const wxProgressNotifierTask& task)
{
    m_name = task.m_name;
    m_description = task.m_description;
    m_maxSteps = task.m_maxSteps;
    m_originalMaxSteps = task.m_originalMaxSteps;
}

// Make sure s is in the original max steps range, in case
// we set a more accurate number later on.
int wxProgressNotifierTask::ScaleStepToOriginal(int s) const
{
    if (m_originalMaxSteps <= 0 || m_maxSteps <= 0 || m_maxSteps == m_originalMaxSteps)
    {
        if (m_maxSteps > 0 && m_originalMaxSteps == -1)
        {
            if (s > m_maxSteps)
                s = m_maxSteps;
        }
        else if (m_originalMaxSteps > 0)
        {
            if (s > m_originalMaxSteps)
                s = m_originalMaxSteps;
        }
        return s;
    }

    double s1 = double(s) * double(m_originalMaxSteps) / double(m_maxSteps);
    double s2 = (int) (s1 + 0.5);
    if (s2 > m_originalMaxSteps)
        s2 = m_originalMaxSteps;

    // If the scaling is making our dialog end prematurely, make the scaled steps less than the total
    if (s2 == m_originalMaxSteps && s < m_maxSteps)
        s2 --;
    return s2;
}

WX_DEFINE_OBJARRAY(wxProgressNotifierTaskArray)

IMPLEMENT_CLASS(wxProgressNotifier, wxEvtHandler)

void wxProgressNotifier::Init()
{
    m_currentTask = 0;
    m_currentTaskPosition = 0;
    m_style = 0;
    m_parent = NULL;
}

// Clear the notifier
void wxProgressNotifier::Clear()
{
    m_tasks.Clear();
    Init();
}

// Advance to the next task. Returns false if there are no more tasks.
bool wxProgressNotifier::NextTask()
{
    if (m_currentTask < (GetTaskCount()-1))
    {
        m_currentTask ++;
        return ShowTask(m_currentTask);
    }
    else
        return false;
}

// Get total steps for all tasks
int wxProgressNotifier::GetTotalSteps() const
{
    int totalSteps = 0;
    int i;
    for (i = 0; i < GetTaskCount(); i ++)
    {
        if (GetTasks()[i].GetMaxSteps() > 0)
            totalSteps += GetTasks()[i].GetMaxSteps();
    }

    return totalSteps;
}

// Convert per-task update value to global value
int wxProgressNotifier::ConvertTaskToGlobalUpdatePosition(int task, int pos) const
{
    pos = GetTasks()[task].ScaleStepToOriginal(pos);
    int totalSteps = 0;
    int i;
    for (i = 0; i < task; i ++)
    {
        wxProgressNotifierTask& t = GetTasks()[i];
        if (t.GetMaxSteps() > 0)
        {
            int t2 = t.ScaleStepToOriginal(t.GetMaxSteps());
            totalSteps += t2;
        }
    }
    return totalSteps + pos;
}

// Find task
wxProgressNotifierTask* wxProgressNotifier::FindTask(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetTasks().GetCount(); i ++)
    {
        wxProgressNotifierTask& task = GetTasks()[i];
        if (task.GetName() == name)
            return & task;
    }
    return NULL;
}

// Find or add task
wxProgressNotifierTask& wxProgressNotifier::FindOrAddTask(const wxString& name)
{
    wxProgressNotifierTask* task = FindTask(name);
    if (task)
        return * task;

    wxProgressNotifierTask t(name);
    return GetTasks()[AddTask(t)];
}

bool wxProgressNotifier::ShowTask(int task)
{
    m_isShown = true;
    m_currentTask = task;
    return DoShowTask(task);
}

bool wxProgressNotifier::ShowTask(wxProgressNotifierTask& task)
{
    int idx = Index(task);
    if (idx != -1)
        return ShowTask(idx);
    else
        return false;
}

bool wxProgressNotifier::ShowTask(const wxString& name)
{
    wxProgressNotifierTask* task = FindTask(name);
    if (task)
        return ShowTask(*task);
    else
        return false;
}

// Show the progress notification window, at the given task.
bool wxProgressNotifier::Show(wxWindow* parent, int task)
{
    m_isShown = true;
    return DoShow(parent, task);
}

bool wxProgressNotifier::Show(int task)
{
    m_isShown = true;
    wxWindow* parent = GetParent();
    if (!parent)
        parent = wxTheApp->GetTopWindow();
    wxASSERT(parent != NULL);
    return DoShow(parent, task);
}

// Find index for task
int wxProgressNotifier::Index(wxProgressNotifierTask& task) const
{
    return GetTasks().Index(task);
}


IMPLEMENT_CLASS(wxStandardProgressNotifier, wxProgressNotifier)

wxStandardProgressNotifier::wxStandardProgressNotifier(const wxString& descr, const wxString& caption, int style,
                           wxWindow* parent):
    wxProgressNotifier(descr, caption, style, parent)
{
    Init();

    // Make sure the progress dialog is a reasonable size
    int toPad = 80 - descr.Length();
    if (toPad > 0)
        m_description.Pad(toPad);
}

void wxStandardProgressNotifier::Init()
{
    m_progressDialog = NULL;
    m_maxValue = 0;
}

/// Show the progress notification window, at the given task.
bool wxStandardProgressNotifier::DoShow(wxWindow* parent, int task)
{
    wxASSERT_MSG(GetTaskCount() > 0, wxT("There should be at least one task."));

    if (!m_progressDialog)
    {
        // Save the original max steps frozen at this point (since we can't
        // change the range of the progress bar later).

        int i;
        for (i = 0; i < GetTaskCount(); i++)
        {
            wxProgressNotifierTask& task = GetTasks()[i];
            wxASSERT(task.GetMaxSteps() > -1);
            task.SetOriginalMaxSteps(task.GetMaxSteps());
        }

        int steps = GetTotalSteps();

        int flags = wxPD_APP_MODAL;
        flags |= wxPD_AUTO_HIDE;
        if (GetStyle() & wxNotifierCanAbort)
            flags |= wxPD_CAN_ABORT;
        if (GetStyle() & wxNotifierCanSkip)
            flags |= wxPD_CAN_SKIP;
        if (GetStyle() & wxNotifierElapsedTime)
            flags |= wxPD_ELAPSED_TIME;
        if (GetStyle() & wxNotifierEstimatedTime)
            flags |= wxPD_ESTIMATED_TIME;
        if (GetStyle() & wxNotifierRemainingTime)
            flags |= wxPD_REMAINING_TIME;

        m_maxValue = steps;

        m_progressDialog = new wxProgressDialog(GetCaption(), GetDescription(), steps, parent, flags);
#if !wxCHECK_VERSION(3,0,0)
        m_progressDialog->SetFocus();
#endif
        m_progressDialog->Update();
    }
    else
    {
        m_progressDialog->Show(true);
#if !wxCHECK_VERSION(3,0,0)
        m_progressDialog->SetFocus();
#endif
        m_progressDialog->Update();
    }

    // The dialog will be shown automatically on the first update
    if (task != -1)
        ShowTask(task);
    return true;
}

/// Hide the progress notification window
bool wxStandardProgressNotifier::Hide()
{
    m_isShown = false;
    if (m_progressDialog)
        m_progressDialog->Show(false);
    return true;
}

/// Update the current task.
bool wxStandardProgressNotifier::Update(int value, const wxString& msg, bool* skip)
{
    m_currentTaskPosition = value;
    m_currentMsg = msg;

    if (GetTotalSteps() == 1)
        return Pulse(msg, skip);

    if (skip)
        *skip = false;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressDialog)
    {
        int globalPos = ConvertTaskToGlobalUpdatePosition(GetCurrentTask(), value);
        if (globalPos > m_maxValue)
            globalPos = m_maxValue;

#if !wxCHECK_VERSION(3,0,0)
        m_progressDialog->SetFocus();
#endif

        wxSafeYield();

        return m_progressDialog->Update(globalPos, msg, skip);
    }
    else
        return false;
}

/// Update the current task.
bool wxStandardProgressNotifier::Pulse(const wxString& msg, bool* skip)
{
    if (skip)
        *skip = false;

    m_currentMsg = msg;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressDialog)
    {
#if !wxCHECK_VERSION(3,0,0)
        m_progressDialog->SetFocus();
#endif
        wxSafeYield();
        return m_progressDialog->Pulse(msg, skip);
    }
    else
        return false;
}

// Update a detail of the current task (at the current task position)
bool wxStandardProgressNotifier::UpdateDetail(const wxString& msg, bool* skip)
{
    if (skip)
        *skip = false;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressDialog)
    {
        int globalPos = ConvertTaskToGlobalUpdatePosition(GetCurrentTask(), GetCurrentTaskPosition());
        if (globalPos > m_maxValue)
            globalPos = m_maxValue;

        wxProgressNotifierTask& t = GetTask(GetCurrentTask());

        wxString newMsg;
        if (!GetCurrentMsg().IsEmpty())
            newMsg = GetCurrentMsg();
        else
            newMsg = t.GetDescription();

        if (!msg.IsEmpty())
        {
            if (!newMsg.IsEmpty())
                newMsg += wxT(" ");
            newMsg += msg;
        }

#if !wxCHECK_VERSION(3,0,0)
        m_progressDialog->SetFocus();
#endif
        wxSafeYield();
        if (GetTotalSteps() == 1)
            return m_progressDialog->Pulse(newMsg, skip);
        else
            return m_progressDialog->Update(globalPos, newMsg, skip);
    }
    else
        return false;
}

void wxStandardProgressNotifier::DestroyDialog()
{
    if (m_progressDialog)
    {
        m_progressDialog->Destroy();
        m_progressDialog = NULL;
    }
}

// Show a task.
bool wxStandardProgressNotifier::DoShowTask(int task)
{
    wxASSERT(task >= 0 && task < GetTaskCount());

    if (!m_progressDialog && GetParent())
        Show(GetParent(), -1);

    wxASSERT(m_progressDialog != NULL);

    if (task >= 0 && task < GetTaskCount() && m_progressDialog)
    {
        m_currentTaskPosition = 0;

        const wxProgressNotifierTask& nt = GetTask(task);

        // TODO: what if some tasks didn't have max values?
        int globalPos = ConvertTaskToGlobalUpdatePosition(task, 0);

        wxString msg = nt.GetName();
        if (!nt.GetDescription().IsEmpty())
            msg = nt.GetDescription();

        m_currentMsg = msg;

        wxSafeYield();
        return m_progressDialog->Update(globalPos, msg);
    }
    else
        return false;
}

/* Macro for avoiding #ifdefs when value have to be different depending on size of
   device we display on - take it from something like wxDesktopPolicy in the future
 */

#define wxLARGESMALL(large,small) large

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

#define LAYOUT_MARGIN wxLARGESMALL(8,2)

static const int wxID_SKIP = 32000;  // whatever

// ----------------------------------------------------------------------------
// private functions
// ----------------------------------------------------------------------------

// update the label to show the given time (in seconds)
static void SetTimeLabel(unsigned long val, wxStaticText *label);

// ----------------------------------------------------------------------------
// event tables
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wxProgressPanel, wxPanel)
    EVT_BUTTON(wxID_CANCEL, wxProgressPanel::OnCancel)
    EVT_BUTTON(wxID_SKIP, wxProgressPanel::OnSkip)

    EVT_CLOSE(wxProgressPanel::OnClose)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wxProgressPanel, wxPanel)

// ============================================================================
// wxProgressPanel implementation
// ============================================================================

// ----------------------------------------------------------------------------
// wxProgressPanel creation
// ----------------------------------------------------------------------------

wxProgressPanel::wxProgressPanel(wxWindow* parent, long id, const wxPoint& pt, const wxSize& sz, long style):
                  wxPanel(parent, id, pt, sz, style),
                  m_skip(false),
                  m_delay(3),
                  m_hasAbortButton(false),
                  m_hasSkipButton(false)

#if 0
wxProgressPanel::wxProgressPanel(const wxString &title,
                                   const wxString &message,
                                   int maximum,
                                   wxWindow *parent,
                                   int style)
                : wxPanel(parent, wxID_ANY),
                  m_skip(false),
                  m_delay(3),
                  m_hasAbortButton(false),
                  m_hasSkipButton(false)
#endif
{
    // we may disappear at any moment, let the others know about it
    SetExtraStyle(GetExtraStyle() | wxWS_EX_TRANSIENT);
    m_windowStyle |= style;
    m_winDisabler = NULL;

    m_hasAbortButton = (style & wxPD_CAN_ABORT) != 0;
    m_hasSkipButton = (style & wxPD_CAN_SKIP) != 0;

    bool isPda = (wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA);

#if defined(__WXMSW__) && !defined(__WXUNIVERSAL__)
    // we have to remove the "Close" button from the title bar then as it is
    // confusing to have it - it doesn't work anyhow
    //
    // FIXME: should probably have a (extended?) window style for this
    if ( !m_hasAbortButton )
    {
        //EnableCloseButton(false);
    }
#endif // wxMSW

    // TODO
    wxString message = wxT("Progress");

    m_state = m_hasAbortButton ? Continue : Uncancelable;
    m_maximum = 100; // maximum; // TODO

#if defined(__WXMSW__) || defined(__WXPM__)
    // we can't have values > 65,536 in the progress control under Windows, so
    // scale everything down
    m_factor = m_maximum / 65536 + 1;
    m_maximum /= m_factor;
#endif // __WXMSW__

    m_parentTop = wxGetTopLevelParent(parent);

    wxClientDC dc(this);
    dc.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
    wxCoord widthText = 0;
    dc.GetTextExtent(message, &widthText, NULL, NULL, NULL, NULL);

    wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);

    m_msg = new wxStaticText(this, wxID_ANY, message);
    sizer->Add(m_msg, 0, wxLEFT | wxTOP, /* 2* */ LAYOUT_MARGIN);

    wxSize sizeDlg,
           sizeLabel = m_msg->GetSize();
    sizeDlg.y = 2*LAYOUT_MARGIN + sizeLabel.y;

    if ( m_maximum > 0 )
    {
        int gauge_style = wxGA_HORIZONTAL;
        if ( ( style & wxPD_SMOOTH ) == wxPD_SMOOTH )
            gauge_style |= wxGA_SMOOTH;
        m_gauge = new wxGauge(this, wxID_ANY, m_maximum,
                              wxDefaultPosition, wxDefaultSize,
                              gauge_style );

        sizer->Add(m_gauge, 0, wxLEFT | wxRIGHT | wxTOP | wxEXPAND, /* 2* */ LAYOUT_MARGIN);
        m_gauge->SetValue(0);

        wxSize sizeGauge = m_gauge->GetSize();
        sizeDlg.y += 2*LAYOUT_MARGIN + sizeGauge.y;
    }
    else
        m_gauge = (wxGauge *)NULL;

    // create the estimated/remaining/total time zones if requested
    m_elapsed = m_estimated = m_remaining = (wxStaticText*)NULL;
    m_display_estimated = m_last_timeupdate = m_break = 0;
    m_ctdelay = 0;

    // if we are going to have at least one label, remember it in this var
    wxStaticText *label = NULL;

    // also count how many labels we really have
    size_t nTimeLabels = 0;

    if ( style & wxPD_ELAPSED_TIME )
    {
        nTimeLabels++;

        label =
        m_elapsed = CreateLabel(_("Elapsed time: "), sizer);
    }

    if ( style & wxPD_ESTIMATED_TIME )
    {
        nTimeLabels++;

        label =
        m_estimated = CreateLabel(_("Estimated time: "), sizer);
    }

    if ( style & wxPD_REMAINING_TIME )
    {
        nTimeLabels++;

        label =
        m_remaining = CreateLabel(_("Remaining time: "), sizer);
    }

    if ( nTimeLabels > 0 )
    {
        // set it to the current time
        m_timeStart = wxGetCurrentTime();
        sizeDlg.y += nTimeLabels * (label->GetSize().y + LAYOUT_MARGIN);
    }

    m_btnAbort = m_btnSkip = (wxButton *)NULL;
    bool sizeDlgModified = false;
    wxBoxSizer *buttonSizer = new wxBoxSizer(wxHORIZONTAL);

    const int sizerFlags =
#if defined(__WXMSW__) || defined(__WXPM__)
                           wxALIGN_RIGHT | wxALL
#else // !MSW
                           wxALIGN_CENTER_HORIZONTAL | wxBOTTOM | wxTOP
#endif // MSW/!MSW
                           ;

    if ( m_hasSkipButton )
    {
        m_btnSkip = new wxButton(this, wxID_SKIP, _("Skip"));

        // Windows dialogs usually have buttons in the lower right corner
        buttonSizer->Add(m_btnSkip, 0, sizerFlags, LAYOUT_MARGIN);
        sizeDlg.y += 2*LAYOUT_MARGIN + wxButton::GetDefaultSize().y;
        sizeDlgModified = true;
    }

    if ( m_hasAbortButton )
    {
        m_btnAbort = new wxButton(this, wxID_CANCEL);

        // Windows dialogs usually have buttons in the lower right corner
        buttonSizer->Add(m_btnAbort, 0, sizerFlags, LAYOUT_MARGIN);
        if(!sizeDlgModified)
            sizeDlg.y += 2*LAYOUT_MARGIN + wxButton::GetDefaultSize().y;
    }

    sizer->Add(buttonSizer, 0, sizerFlags, LAYOUT_MARGIN );

    SetSizerAndFit(sizer);

    if (!isPda)
    {
        sizeDlg.y += 2*LAYOUT_MARGIN;

        // try to make the dialog not square but rectangular of reasonable width
        sizeDlg.x = (wxCoord)wxMax(3*widthText/2, 4*sizeDlg.y/3);
        SetClientSize(sizeDlg);
    }

    //Centre(wxCENTER_FRAME | wxBOTH);

#if 0
    if ( style & wxPD_APP_MODAL )
    {
        m_winDisabler = new wxWindowDisabler(this);
    }
    else
    {
        if ( m_parentTop )
            m_parentTop->Disable();
        m_winDisabler = NULL;
    }
#endif
    Show();
    Enable();

    // this one can be initialized even if the others are unknown for now
    //
    // NB: do it after calling Layout() to keep the labels correctly aligned
    if ( m_elapsed )
    {
        SetTimeLabel(0, m_elapsed);
    }

    Update();
}

wxStaticText *wxProgressPanel::CreateLabel(const wxString& text,
                                            wxSizer *sizer)
{
    wxBoxSizer *locsizer = new wxBoxSizer(wxLARGESMALL(wxHORIZONTAL,wxVERTICAL));

    wxStaticText *dummy = new wxStaticText(this, wxID_ANY, text);
    wxStaticText *label = new wxStaticText(this, wxID_ANY, _("unknown"));

    // select placement most native or nice on target GUI
    // label and time centered in one row
    locsizer->Add(dummy, 1, wxLARGESMALL(wxALIGN_RIGHT,wxALIGN_LEFT));
    locsizer->Add(label, 1, wxALIGN_LEFT | wxLEFT, LAYOUT_MARGIN);
    sizer->Add(locsizer, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, LAYOUT_MARGIN);

    return label;
}

// ----------------------------------------------------------------------------
// wxProgressPanel operations
// ----------------------------------------------------------------------------

bool
wxProgressPanel::Update(int value, const wxString& newmsg, bool *skip)
{
    wxASSERT_MSG( value == -1 || m_gauge, wxT("cannot update non existent dialog") );

#ifdef __WXMSW__
    value /= m_factor;
#endif // __WXMSW__

    wxASSERT_MSG( value <= m_maximum, wxT("invalid progress value") );

    if ( m_gauge )
        m_gauge->SetValue(value);

    UpdateMessage(newmsg);

    if ( (m_elapsed || m_remaining || m_estimated) && (value != 0) )
    {
        unsigned long elapsed = wxGetCurrentTime() - m_timeStart;
        if (    m_last_timeupdate < elapsed
             || value == m_maximum
           )
        {
            m_last_timeupdate = elapsed;
            unsigned long estimated = m_break +
                  (unsigned long)(( (double) (elapsed-m_break) * m_maximum ) / ((double)value)) ;
            if (    estimated > m_display_estimated
                 && m_ctdelay >= 0
               )
            {
                ++m_ctdelay;
            }
            else if (    estimated < m_display_estimated
                      && m_ctdelay <= 0
                    )
            {
                --m_ctdelay;
            }
            else
            {
                m_ctdelay = 0;
            }
            if (    m_ctdelay >= m_delay          // enough confirmations for a higher value
                 || m_ctdelay <= (m_delay*-1)     // enough confirmations for a lower value
                 || value == m_maximum            // to stay consistent
                 || elapsed > m_display_estimated // to stay consistent
                 || ( elapsed > 0 && elapsed < 4 ) // additional updates in the beginning
               )
            {
                m_display_estimated = estimated;
                m_ctdelay = 0;
            }
        }

        long display_remaining = m_display_estimated - elapsed;
        if ( display_remaining < 0 )
        {
            display_remaining = 0;
        }

        SetTimeLabel(elapsed, m_elapsed);
        SetTimeLabel(m_display_estimated, m_estimated);
        SetTimeLabel(display_remaining, m_remaining);
    }

    if ( value == m_maximum )
    {
        if ( m_state == Finished )
        {
            // ignore multiple calls to Update(m_maximum): it may sometimes be
            // troublesome to ensure that Update() is not called twice with the
            // same value (e.g. because of the rounding errors) and if we don't
            // return now we're going to generate asserts below
            return true;
        }

        // so that we return true below and that out [Cancel] handler knew what
        // to do
        m_state = Finished;
        if( !(GetWindowStyle() & wxPD_AUTO_HIDE) )
        {
            EnableClose();
            DisableSkip();
#if defined(__WXMSW__) && !defined(__WXUNIVERSAL__)
            //EnableCloseButton();
#endif // __WXMSW__

            if ( newmsg.empty() )
            {
                // also provide the finishing message if the application didn't
                m_msg->SetLabel(_("Done."));
            }

            wxYieldIfNeeded() ;

            // (void)ShowModal();
        }
        else // auto hide
        {
            // reenable other windows before hiding this one because otherwise
            // Windows wouldn't give the focus back to the window which had
            // been previously focused because it would still be disabled
            ReenableOtherWindows();

            Hide();
        }
    }
    else // not at maximum yet
    {
        return DoAfterUpdate(skip);
    }

    // update the display in case yielding above didn't do it
    Update();

    return m_state != Canceled;
}

bool wxProgressPanel::Pulse(const wxString& newmsg, bool *skip)
{
    wxASSERT_MSG( m_gauge, wxT("cannot update non existent dialog") );

    // show a bit of progress
    m_gauge->Pulse();

    UpdateMessage(newmsg);

    if (m_elapsed || m_remaining || m_estimated)
    {
        unsigned long elapsed = wxGetCurrentTime() - m_timeStart;

        SetTimeLabel(elapsed, m_elapsed);
        SetTimeLabel((unsigned long)-1, m_estimated);
        SetTimeLabel((unsigned long)-1, m_remaining);
    }

    return DoAfterUpdate(skip);
}

bool wxProgressPanel::DoAfterUpdate(bool *skip)
{
    // we have to yield because not only we want to update the display but
    // also to process the clicks on the cancel and skip buttons
    wxYieldIfNeeded();

    Update();

    if ( m_skip && skip && !*skip )
    {
        *skip = true;
        m_skip = false;
        EnableSkip();
    }

    return m_state != Canceled;
}

void wxProgressPanel::Resume()
{
    m_state = Continue;
    m_ctdelay = m_delay; // force an update of the elapsed/estimated/remaining time
    m_break += wxGetCurrentTime()-m_timeStop;

    EnableAbort();
    EnableSkip();
    m_skip = false;
}

void wxProgressPanel::SetSteps(int steps)
{
    if (m_gauge)
        m_gauge->SetRange(steps);
}

bool wxProgressPanel::Show( bool show )
{
    // reenable other windows before hiding this one because otherwise
    // Windows wouldn't give the focus back to the window which had
    // been previously focused because it would still be disabled
    if(!show)
        ReenableOtherWindows();

    return wxPanel::Show(show);
}

// ----------------------------------------------------------------------------
// event handlers
// ----------------------------------------------------------------------------

void wxProgressPanel::OnCancel(wxCommandEvent& event)
{
    if ( m_state == Finished )
    {
        // this means that the count down is already finished and we're being
        // shown as a modal dialog - so just let the default handler do the job
        event.Skip();
    }
    else
    {
        // request to cancel was received, the next time Update() is called we
        // will handle it
        m_state = Canceled;

        // update the buttons state immediately so that the user knows that the
        // request has been noticed
        DisableAbort();
        DisableSkip();

        // save the time when the dialog was stopped
        m_timeStop = wxGetCurrentTime();
    }
}

void wxProgressPanel::OnSkip(wxCommandEvent& WXUNUSED(event))
{
    DisableSkip();
    m_skip = true;
}

void wxProgressPanel::OnClose(wxCloseEvent& event)
{
    if ( m_state == Uncancelable )
    {
        // can't close this dialog
        event.Veto();
    }
    else if ( m_state == Finished )
    {
        // let the default handler close the window as we already terminated
        event.Skip();
    }
    else
    {
        // next Update() will notice it
        m_state = Canceled;
        DisableAbort();
        DisableSkip();

        m_timeStop = wxGetCurrentTime();
    }
}

// ----------------------------------------------------------------------------
// destruction
// ----------------------------------------------------------------------------

wxProgressPanel::~wxProgressPanel()
{
    // normally this should have been already done, but just in case
    ReenableOtherWindows();
}

void wxProgressPanel::ReenableOtherWindows()
{
#if 0
    if ( GetWindowStyle() & wxPD_APP_MODAL )
    {
        delete m_winDisabler;
        m_winDisabler = (wxWindowDisabler *)NULL;
    }
    else
    {
        if ( m_parentTop )
            m_parentTop->Enable();
    }
#endif
}

// ----------------------------------------------------------------------------
// private functions
// ----------------------------------------------------------------------------

static void SetTimeLabel(unsigned long val, wxStaticText *label)
{
    if ( label )
    {
        wxString s;

        if (val != (unsigned long)-1)
        {
        unsigned long hours = val / 3600;
        unsigned long minutes = (val % 3600) / 60;
        unsigned long seconds = val % 60;
        s.Printf(wxT("%lu:%02lu:%02lu"), hours, minutes, seconds);
        }
        else
        {
            s = _("Unknown");
        }

        if ( s != label->GetLabel() )
            label->SetLabel(s);
    }
}

void wxProgressPanel::EnableSkip(bool enable)
{
    if(m_hasSkipButton)
    {
        if(m_btnSkip)
            m_btnSkip->Enable(enable);
    }
}

void wxProgressPanel::EnableAbort(bool enable)
{
    if(m_hasAbortButton)
    {
        if(m_btnAbort)
            m_btnAbort->Enable(enable);
    }
}

void wxProgressPanel::EnableClose()
{
    if(m_hasAbortButton)
    {
        if(m_btnAbort)
        {
            m_btnAbort->Enable();
            m_btnAbort->SetLabel(_("Close"));
        }
    }
}

void wxProgressPanel::UpdateMessage(const wxString &newmsg)
{
    if ( !newmsg.empty() && newmsg != m_msg->GetLabel() )
    {
        m_msg->SetLabel(newmsg);

        wxYieldIfNeeded() ;
    }
}

// Clear the labels
void wxProgressPanel::Clear()
{
    if (m_msg)
        m_msg->SetLabel(wxEmptyString);
    if (m_elapsed)
        m_elapsed->SetLabel(wxEmptyString);
    if (m_estimated)
        m_estimated->SetLabel(wxEmptyString);
    if (m_remaining)
        m_remaining->SetLabel(wxEmptyString);
    if (m_gauge)
        m_gauge->SetValue(0);
}

IMPLEMENT_CLASS(wxPanelProgressNotifier, wxProgressNotifier)

wxPanelProgressNotifier::wxPanelProgressNotifier(wxProgressPanel* panel, const wxString& descr, const wxString& caption, int style,
                           wxWindow* parent):
    wxProgressNotifier(descr, caption, style, parent)
{
    Init();

    m_progressPanel = panel;

    // Make sure the progress dialog is a reasonable size
    int toPad = 80 - descr.Length();
    if (toPad > 0)
        m_description.Pad(toPad);
}

wxPanelProgressNotifier::wxPanelProgressNotifier():
    wxProgressNotifier(wxEmptyString, wxEmptyString, 0, NULL)
{
    Init();
}

void wxPanelProgressNotifier::Init()
{
    m_progressPanel = NULL;
    m_maxValue = 0;
}

/// Show the progress notification window, at the given task.
bool wxPanelProgressNotifier::DoShow(wxWindow* WXUNUSED(parent), int task)
{
    wxASSERT_MSG(GetTaskCount() > 0, wxT("There should be at least one task."));

    if (m_progressPanel)
    {
        // Save the original max steps frozen at this point (since we can't
        // change the range of the progress bar later).

        int i;
        for (i = 0; i < GetTaskCount(); i++)
        {
            wxProgressNotifierTask& task = GetTasks()[i];
            wxASSERT(task.GetMaxSteps() > -1);
            task.SetOriginalMaxSteps(task.GetMaxSteps());
        }

        int steps = GetTotalSteps();

        int flags = wxPD_APP_MODAL;
        flags |= wxPD_AUTO_HIDE;
        if (GetStyle() & wxNotifierCanAbort)
            flags |= wxPD_CAN_ABORT;
        if (GetStyle() & wxNotifierCanSkip)
            flags |= wxPD_CAN_SKIP;
        if (GetStyle() & wxNotifierElapsedTime)
            flags |= wxPD_ELAPSED_TIME;
        if (GetStyle() & wxNotifierEstimatedTime)
            flags |= wxPD_ESTIMATED_TIME;
        if (GetStyle() & wxNotifierRemainingTime)
            flags |= wxPD_REMAINING_TIME;

        m_maxValue = steps;

        m_progressPanel->UpdateMessage(GetDescription());
        m_progressPanel->SetSteps(m_maxValue);
        m_progressPanel->SetFocus();
        m_progressPanel->Update();

#if 0
        m_progressPanel = new wxProgressDialog(GetCaption(), GetDescription(), steps, parent, flags);
        m_progressPanel->SetFocus();
        m_progressPanel->Update();
#endif
    }
#if 0
    else
    {
        m_progressPanel->Show(true);
        m_progressPanel->SetFocus();
        m_progressPanel->Update();
    }
#endif

    // The dialog will be shown automatically on the first update
    if (task != -1)
        ShowTask(task);
    return true;
}

/// Hide the progress notification window
bool wxPanelProgressNotifier::Hide()
{
    m_isShown = false;
    if (m_progressPanel)
        m_progressPanel->Show(false);
    return true;
}

/// Update the current task.
bool wxPanelProgressNotifier::Update(int value, const wxString& msg, bool* skip)
{
    m_currentTaskPosition = value;
    m_currentMsg = msg;

    if (GetTotalSteps() == 1)
        return Pulse(msg, skip);

    if (skip)
        *skip = false;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressPanel)
    {
        int globalPos = ConvertTaskToGlobalUpdatePosition(GetCurrentTask(), value);
        if (globalPos > m_maxValue)
            globalPos = m_maxValue;

        m_progressPanel->SetFocus();

        wxSafeYield();

        return m_progressPanel->Update(globalPos, msg, skip);
    }
    else
        return false;
}

/// Update the current task.
bool wxPanelProgressNotifier::Pulse(const wxString& msg, bool* skip)
{
    if (skip)
        *skip = false;

    m_currentMsg = msg;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressPanel)
    {
        m_progressPanel->SetFocus();
        wxSafeYield();
        return m_progressPanel->Pulse(msg, skip);
    }
    else
        return false;
}

// Update a detail of the current task (at the current task position)
bool wxPanelProgressNotifier::UpdateDetail(const wxString& msg, bool* skip)
{
    if (skip)
        *skip = false;

    // In a more fancy dialog, we might have 2 progress bars.
    if (m_progressPanel)
    {
        int globalPos = ConvertTaskToGlobalUpdatePosition(GetCurrentTask(), GetCurrentTaskPosition());
        if (globalPos > m_maxValue)
            globalPos = m_maxValue;

        wxProgressNotifierTask& t = GetTask(GetCurrentTask());

        wxString newMsg;
        if (!GetCurrentMsg().IsEmpty())
            newMsg = GetCurrentMsg();
        else
            newMsg = t.GetDescription();

        if (!msg.IsEmpty())
        {
            if (!newMsg.IsEmpty())
                newMsg += wxT(" ");
            newMsg += msg;
        }

        m_progressPanel->SetFocus();
        wxSafeYield();
        if (GetTotalSteps() == 1)
            return m_progressPanel->Pulse(newMsg, skip);
        else
            return m_progressPanel->Update(globalPos, newMsg, skip);
    }
    else
        return false;
}

void wxPanelProgressNotifier::DestroyDialog()
{
#if 0
    if (m_progressPanel)
    {
        m_progressPanel->Destroy();
        m_progressPanel = NULL;
    }
#endif
}

// Show a task.
bool wxPanelProgressNotifier::DoShowTask(int task)
{
    wxASSERT(task >= 0 && task < GetTaskCount());

    if (!m_progressPanel && GetParent())
        Show(GetParent(), -1);

    wxASSERT(m_progressPanel != NULL);

    if (task >= 0 && task < GetTaskCount() && m_progressPanel)
    {
        m_currentTaskPosition = 0;

        const wxProgressNotifierTask& nt = GetTask(task);

        // TODO: what if some tasks didn't have max values?
        int globalPos = ConvertTaskToGlobalUpdatePosition(task, 0);

        wxString msg = nt.GetName();
        if (!nt.GetDescription().IsEmpty())
            msg = nt.GetDescription();

        m_currentMsg = msg;

        wxSafeYield();
        return m_progressPanel->Update(globalPos, msg);
    }
    else
        return false;
}

// Clear the notifier
void wxPanelProgressNotifier::Clear()
{
    wxProgressNotifier::Clear();
    if (m_progressPanel)
        m_progressPanel->Clear();
}
