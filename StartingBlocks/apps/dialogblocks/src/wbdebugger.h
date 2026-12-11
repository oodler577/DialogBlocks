/////////////////////////////////////////////////////////////////////////////
// Name:        wbdebugger.h
// Purpose:     Debugger integration
// Author:      Julian Smart
// Modified by:
// Created:     2004-11-24
// RCS-ID:      $Id: wbdebugger.h,v 1.1 2005/12/01 05:06:53 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBDEBUGGER_H_
#define _WBDEBUGGER_H_

class wbDebuggerProcess;
class wbDebuggerConsoleCtrl;

#include "uiutils/besttoolbar.h"

/*!
 * A debugger window class (gdb)
 */

class wbDebuggerWindow: public wxPanel
{
DECLARE_CLASS(wbDebuggerWindow)
  public:
    wbDebuggerWindow(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

// Accessors

    /// Input/output window
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    wbDebuggerConsoleCtrl*
#else
    wxTextCtrl*
#endif
        GetConsoleWindow() const { return m_consoleWindow; }

    /// Debugger process
    void SetDebuggerProcess(wbDebuggerProcess* process) { m_process = process; }
    wbDebuggerProcess* GetDebuggerProcess() const { return m_process; }

    /// Last known console (text) position
    int GetLastConsolePosition() const { return m_lastConsolePosition; }

// Operations

    /// *** CONSOLE WINDOW FUNCTIONS ***

    /// Adds a line to the output window (appends newline)
    void AddLine(const wxString& line, bool appendNewline = true);

    /// Clears output log, and errors and warnings.
    void ClearConsole();

    /// Gets the number of lines in the log window
    size_t GetConsoleLineCount() ;

    /// Gets the given line in the log window
    wxString GetConsoleLineText(size_t i) ;

    /// Gets the line of text at the current caret position
    wxString GetConsoleLineAtCaret();

    /// Have got a line of text from the user
    void UserCommand(const wxString& line);

    /// *** OTHER FUNCTIONS ***

    /// Clears console
    void Clear();

// Debugger process handling

    /// Notification that a line has been read from the debugger output
    void ReadDebuggerOutput(const wxString& line, bool isErrorStream);

    /// Notification that the debugger process has terminates
    void DebuggerTerminated();

    /// Start debugger
    bool StartDebugger(const wxString& executable, const wxArrayString& dirs);

    /// Kill debugger
    bool KillDebugger();

    /// Are we debugging?
    bool IsDebuggerRunning();

    /// Send a command to the debugger
    bool SendDebugCommand(const wxString& cmd, bool needEcho = false);

// Tools

    /// Add all standard tools
    void AddTools();

    /// Add a tool. If prompt is present, will prompt for an argument for the command.
    int AddTool(int id, const wxBitmap& bitmap, const wxString& label, const wxString& cmd, const wxString& prompt = wxEmptyString);

    /// Finds a tool position
    int FindToolIndex(int id);
    int FindToolIndexByLabel(const wxString& label);

    /// Finds a command for the given tool id
    wxString FindToolCommand(int id);

    /// Finds a prompt for the given tool id
    wxString FindToolPrompt(int id);

    /// Finds a label for the given tool id
    wxString FindToolLabel(int id);

    /// Hands a tool button press
    bool HandleToolButton(int id);

// Event handling

    /// Detect a tool button press
    void OnToolButton(wxCommandEvent& event);

    /// Update toolbar buttons
    void OnUpdateToolButton(wxUpdateUIEvent& event);


DECLARE_EVENT_TABLE()

protected:
    wxBestToolBar*          m_toolBar;
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    wbDebuggerConsoleCtrl* m_consoleWindow;
#else
    wxTextCtrl* m_consoleWindow;
#endif
    wbDebuggerProcess*  m_process;
    long                m_pid;
    int                 m_lastConsolePosition;

// TOOLS

    /// Tool labels
    wxArrayString       m_toolLabels;
    wxArrayString       m_toolCommands;
    wxArrayInt          m_toolIds;
    wxArrayString       m_toolPrompts;
};

enum {
    wbDebuggerFIRST = 100,
    wbDebuggerStep,
    wbDebuggerContinue,
    wbDebuggerNext,
    wbDebuggerQuit,
    wbDebuggerPrint,
    wbDebuggerBreak,
    wbDebuggerBreakpoints,
    wbDebuggerTracepoints,
    wbDebuggerDelete,
    wbDebuggerBacktrace,
    wbDebuggerUp,
    wbDebuggerDown,
    wbDebuggerReturn,
    wbDebuggerHelp,
    wbDebuggerWatch,
    wbDebuggerRun,
    wbDebuggerFinish,
    wbDebuggerLAST
};

#endif
  // _WBDEBUGGER_H_

