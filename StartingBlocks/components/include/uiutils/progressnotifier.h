/////////////////////////////////////////////////////////////////////////////
// Name:        progressnotifier.h
// Purpose:     Progress notification base class, for flexible and
//              customisable progress windows.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-20
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_PROGRESSNOTIFIER_H_
#define _WX_PROGRESSNOTIFIER_H_

#include "wx/dynarray.h"
#include "wx/window.h"
#include "wx/progdlg.h"

class wxProgressDialog;

/*!
    @class wxProgressNotifierTask

    Class representing a task that wxProgressNotifier will do.
    There may be many tasks, or just one.
   */

class wxProgressNotifierTask: public wxObject
{
public:
    wxProgressNotifierTask(const wxProgressNotifierTask& task) { Copy(task); }
    wxProgressNotifierTask(const wxString& taskName, int maxSteps = -1,
        const wxString& description = wxEmptyString)
    { Init(); m_name = taskName; m_description = description; m_maxSteps = maxSteps; }

    void Init() { m_maxSteps = -1; m_originalMaxSteps = -1; }

    void Copy(const wxProgressNotifierTask& task);

    void operator=(const wxProgressNotifierTask& task) { Copy(task); }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// Max number of steps for this task, or -1 if unknown.
    int GetMaxSteps() const { return m_maxSteps; }
    void SetMaxSteps(int m) { m_maxSteps = m; }

    /// The original max number of steps for this task, or -1 if unknown.
    /// This can be an estimate, applicable at the time the dialog is created.
    /// If a more accurate figure is set later, it must be scaled to the
    /// range of the original estimate.
    int GetOriginalMaxSteps() const { return m_originalMaxSteps; }
    void SetOriginalMaxSteps(int m) { m_originalMaxSteps = m; }

    /// Make sure s is in the original max steps range, in case
    /// we set a more accurate number later on.
    int ScaleStepToOriginal(int s) const;

    DECLARE_CLASS(wxProgressNotifierTask)

protected:
    wxString    m_name;
    wxString    m_description;
    int         m_maxSteps;
    int         m_originalMaxSteps;
};

WX_DECLARE_OBJARRAY(wxProgressNotifierTask, wxProgressNotifierTaskArray);

/*!
    @class wxProgressNotifier

    Base class for progress notification classes.
   */

enum {  wxNotifierCanAbort =        0x01,
        wxNotifierCanSkip =         0x02,
        wxNotifierElapsedTime =     0x04,
        wxNotifierEstimatedTime =   0x08,
        wxNotifierRemainingTime =   0x10 };

class wxProgressNotifier: public wxEvtHandler
{
public:
    DECLARE_CLASS(wxProgressNotifier)

    wxProgressNotifier(const wxString& descr,
                       const wxString& caption = _("Progress"),
                       int style = 0,
                       wxWindow* parent = NULL)
    { Init(); m_style = style; m_description = descr; m_caption = caption;
      m_parent = parent; m_isShown = false;
    }
    ~wxProgressNotifier() {}

    void Init();

    /// Advance to the next task. Returns false if there are no more tasks.
    virtual bool NextTask();

    /// Show the progress notification window, at the given task.
    virtual bool Show(wxWindow* parent, int task = 0);
    virtual bool Show(int task = 0);

    /// Implementation for show the progress notification window, at the given task.
    virtual bool DoShow(wxWindow* parent, int task = 0) = 0;

    /// Hide the progress notification window
    virtual bool Hide() = 0;

    /// Show a task.
    virtual bool ShowTask(int task);
    virtual bool ShowTask(wxProgressNotifierTask& task);
    virtual bool ShowTask(const wxString& name);

    /// Implementation for showing a task
    virtual bool DoShowTask(int task) = 0;

    /// Update the current task.
    virtual bool Update(int value, const wxString& msg = wxEmptyString, bool* skip = NULL) = 0;

    /// Update the current task.
    virtual bool Pulse(const wxString& msg = wxEmptyString, bool* skip = NULL) = 0;

    /// Update a detail of the current task (at the current task position)
    virtual bool UpdateDetail(const wxString& msg = wxEmptyString, bool* skip = NULL) = 0;

    /// Add a task, returning its index
    int AddTask(const wxProgressNotifierTask& task) { m_tasks.Add(task); return int(m_tasks.GetCount()) - 1; }

    /// Find task
    wxProgressNotifierTask* FindTask(const wxString& name) const;

    /// Find or add task
    wxProgressNotifierTask& FindOrAddTask(const wxString& name);

    /// Get task count
    int GetTaskCount() const { return (int) m_tasks.GetCount(); }

    /// Find index for task
    int Index(wxProgressNotifierTask& task) const;

    /// Get task
    const wxProgressNotifierTask& GetTask(int i) const { return m_tasks[i]; }
    wxProgressNotifierTask& GetTask(int i) { return m_tasks[i]; }

    /// Get tasks
    const wxProgressNotifierTaskArray& GetTasks() const { return m_tasks; }
    wxProgressNotifierTaskArray& GetTasks() { return m_tasks; }

    /// Current task
    int GetCurrentTask() const { return m_currentTask; }
    void SetCurrentTask(int t) { m_currentTask = t; }

    /// The position in the current task, as passed to Update
    int GetCurrentTaskPosition() const { return m_currentTaskPosition; }
    void SetCurrentTaskPosition(int pos) { m_currentTaskPosition = pos; }

    /// The current update message
    const wxString& GetCurrentMsg() const { return m_currentMsg; }
    void SetCurrentMsg(const wxString& msg) { m_currentMsg = msg; }

    /// Style
    int GetStyle() const { return m_style; }
    void SetStyle(int style) { m_style = style; }

    /// Window caption
    const wxString& GetCaption() const { return m_caption; }
    void SetCaption(const wxString& caption) { m_caption = caption; }

    /// Short description of the overall task
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// Get total steps for all tasks
    int GetTotalSteps() const;

    /// Convert per-task update value to global value
    int ConvertTaskToGlobalUpdatePosition(int task, int pos) const;

    wxWindow* GetParent() const { return m_parent; }
    void SetParent(wxWindow* parent) { m_parent = parent; }

    /// Clear the notifier
    virtual void Clear();

    /// Is the notifier shown yet?
    bool IsShown() const { return m_isShown; }

protected:

    wxProgressNotifierTaskArray m_tasks;
    int                         m_currentTask;
    int                         m_currentTaskPosition;
    wxString                    m_currentMsg;
    int                         m_style;
    wxString                    m_caption;
    wxString                    m_description;
    wxWindow*                   m_parent;
    bool                        m_isShown;
};

/*!
    @class wxStandardProgressNotifier

    Standard notification class.
   */

class wxStandardProgressNotifier: public wxProgressNotifier
{
public:
    DECLARE_CLASS(wxStandardProgressNotifier)

    wxStandardProgressNotifier(const wxString& descr, const wxString& caption = _("Progress"), int style = 0,
                               wxWindow* parent = NULL);
    ~wxStandardProgressNotifier() { DestroyDialog(); }

    void Init();

    /// Show the progress notification window, at the given task.
    virtual bool DoShow(wxWindow* parent, int task = 0);

    /// Hide the progress notification window
    virtual bool Hide();

    /// Show a task.
    virtual bool DoShowTask(int task);

    /// Update the current task.
    virtual bool Update(int value, const wxString& msg = wxEmptyString, bool* skip = NULL);

    /// Update the current task.
    virtual bool Pulse(const wxString& msg = wxEmptyString, bool* skip = NULL);

    /// Update a detail of the current task (at the current task position)
    virtual bool UpdateDetail(const wxString& msg = wxEmptyString, bool* skip = NULL);

    void DestroyDialog();

protected:
    wxProgressDialog*   m_progressDialog;
    int                 m_maxValue;
};

class WXDLLEXPORT wxProgressPanel : public wxPanel
{
DECLARE_DYNAMIC_CLASS(wxProgressPanel)
public:
   /* Creates and displays dialog, disables event handling for other
       frames or parent frame to avoid recursion problems.
       @param title title for window
       @param message message to display in window
       @param maximum value for status bar, if <= 0, no bar is shown
       @param parent window or NULL
       @param style is the bit mask of wxPD_XXX constants from wx/defs.h
   */
  wxProgressPanel(wxWindow* parent, long id = wxID_ANY, const wxPoint& pt = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxPD_APP_MODAL|wxPD_AUTO_HIDE);
#if 0
    wxProgressPanel(const wxString &title, const wxString &message,
                    int maximum = 100,
                    wxWindow *parent = NULL,
                    int style = wxPD_APP_MODAL | wxPD_AUTO_HIDE);
#endif

   /* Destructor.
       Re-enables event handling for other windows.
   */
   virtual ~wxProgressPanel();

   /* Update the status bar to the new value.
       @param value new value
       @param newmsg if used, new message to display
       @returns true if ABORT button has not been pressed
   */
   virtual bool Update(int value, const wxString& newmsg = wxEmptyString, bool *skip = NULL);

    /* Switches the dialog to use a gauge in indeterminate mode and calls
       wxGauge::Pulse() to show to the user a bit of progress */
    virtual bool Pulse(const wxString& newmsg = wxEmptyString, bool *skip = NULL);

    // Must provide overload to avoid hiding it (and warnings about it)
    virtual void Update() { wxPanel::Update(); }

   /* Can be called to continue after the cancel button has been pressed, but
       the program decided to continue the operation (e.g., user didn't
       confirm it)
   */
   void Resume();

   void SetSteps(int steps);

   virtual bool Show( bool show = true );

   // updates the label message
   void UpdateMessage(const wxString &newmsg);

   /// Clear the labels
   void Clear();

protected:
   // callback for optional abort button
   void OnCancel(wxCommandEvent& event);

   // callback for optional skip button
   void OnSkip(wxCommandEvent& event);

   // callback to disable "hard" window closing
   void OnClose(wxCloseEvent& event);

   // must be called to reenable the other windows temporarily disabled while
   // the dialog was shown
   void ReenableOtherWindows();

private:
   // create the label with given text and another one to show the time nearby
   // as the next windows in the sizer, returns the created control
   wxStaticText *CreateLabel(const wxString& text, wxSizer *sizer);

   // common part of Update() and Pulse(), returns true if not cancelled
   bool DoAfterUpdate(bool *skip);

   // shortcuts for enabling buttons
   void EnableClose();
   void EnableSkip(bool enable=true);
   void EnableAbort(bool enable=true);
   inline void DisableSkip() { EnableSkip(false); }
   inline void DisableAbort() { EnableAbort(false); }

   // the status bar
   wxGauge *m_gauge;
   // the message displayed
   wxStaticText *m_msg;
   // displayed elapsed, estimated, remaining time
   class wxStaticText *m_elapsed,
                      *m_estimated,
                      *m_remaining;
   // time when the dialog was created
   unsigned long m_timeStart;
   // time when the dialog was closed or cancelled
   unsigned long m_timeStop;
   // time between the moment the dialog was closed/cancelled and resume
   unsigned long m_break;

   // parent top level window (may be NULL)
   wxWindow *m_parentTop;

    // continue processing or not (return value for Update())
    enum
    {
        Uncancelable = -1,   // dialog can't be canceled
        Canceled,            // can be cancelled and, in fact, was
        Continue,            // can be cancelled but wasn't
        Finished             // finished, waiting to be removed from screen
    } m_state;

    // skip some portion
    bool m_skip;

#if !defined(__SMARTPHONE__)
    // the abort and skip buttons (or NULL if none)
    wxButton *m_btnAbort;
    wxButton *m_btnSkip;
#endif

    // the maximum value
    int m_maximum;

    // saves the time when elapsed time was updated so there is only one
    // update per second
    unsigned long m_last_timeupdate;
    // tells how often a change of the estimated time has to be confirmed
    // before it is actually displayed - this reduces the frequence of updates
    // of estimated and remaining time
    const int m_delay;
    // counts the confirmations
    int m_ctdelay;
    unsigned long m_display_estimated;

    bool m_hasAbortButton,
         m_hasSkipButton;

#if defined(__WXMSW__ ) || defined(__WXPM__)
    // the factor we use to always keep the value in 16 bit range as the native
    // control only supports ranges from 0 to 65,535
    size_t m_factor;
#endif // __WXMSW__

    // for wxPD_APP_MODAL case
    class WXDLLIMPEXP_FWD_CORE wxWindowDisabler *m_winDisabler;

    DECLARE_EVENT_TABLE()
    DECLARE_NO_COPY_CLASS(wxProgressPanel)
};

/*!
    @class wxPanelProgressNotifier

    Standard notification class.
   */

class wxPanelProgressNotifier: public wxProgressNotifier
{
public:
    DECLARE_CLASS(wxPanelProgressNotifier)

    wxPanelProgressNotifier();
    wxPanelProgressNotifier(wxProgressPanel* panel, const wxString& descr, const wxString& caption = _("Progress"), int style = 0,
                               wxWindow* parent = NULL);
    ~wxPanelProgressNotifier() { DestroyDialog(); }

    void Init();

    /// Show the progress notification window, at the given task.
    virtual bool DoShow(wxWindow* parent, int task = 0);

    /// Hide the progress notification window
    virtual bool Hide();

    /// Show a task.
    virtual bool DoShowTask(int task);

    /// Update the current task.
    virtual bool Update(int value, const wxString& msg = wxEmptyString, bool* skip = NULL);

    /// Update the current task.
    virtual bool Pulse(const wxString& msg = wxEmptyString, bool* skip = NULL);

    /// Update a detail of the current task (at the current task position)
    virtual bool UpdateDetail(const wxString& msg = wxEmptyString, bool* skip = NULL);

    /// Clear the notifier
    virtual void Clear();

    void DestroyDialog();

    void SetPanel(wxProgressPanel* panel) { m_progressPanel = panel; }
    wxProgressPanel* GetPanel() const { return m_progressPanel; }

protected:
    wxProgressPanel*   m_progressPanel;
    int                m_maxValue;
};

#endif
    // _WX_PROGRESSNOTIFIER_H_
