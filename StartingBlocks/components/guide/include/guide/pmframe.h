/////////////////////////////////////////////////////////////////////////////
// Name:        pmframe.h
// Purpose:     UI frame: either the main or undocked note frame
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmframe.h,v 1.7 2007/04/21 17:45:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMFRAME_H_
#define _PM_PMFRAME_H_

#include "wx/frame.h"

#include "guide/pmcontain.h"

#if pmUSE_AUI
#include "wx/aui/aui.h"
#endif

class WXDLLEXPORT wxFindReplaceDialog;
class WXDLLEXPORT wxFindDialogEvent;

/*!
 * A class that stores event information to prevent recursion
 */

class pmEventRecursionInfo
{
public:
    pmEventRecursionInfo(wxWindowID id, int eventId)
    {
        m_id = id;
        m_eventId = eventId;
    }
    wxWindowID  m_id;
    int         m_eventId;
};

WX_DECLARE_OBJARRAY(pmEventRecursionInfo, pmEventRecursionInfoArray);

class pmEventRecursionHelper
{
  public:
    pmEventRecursionHelper() {}

    static bool HasEventInfo(wxWindowID id, int eventId);
    static void AddEventInfo(wxWindowID id, int eventId) { m_infos.Add(pmEventRecursionInfo(id, eventId)); }
    static void RemoveEventInfo(wxWindowID id, int eventId);

    static pmEventRecursionInfoArray m_infos;
};

/*!
 * An event handler class for frames that have containder windows
 */

class pmFrameEventHandler: public wxEvtHandler
{
DECLARE_CLASS(pmFrameEventHandler)
  public:
    pmFrameEventHandler(wxFrame *frame = NULL) { Init(); m_frame = frame; }
    ~pmFrameEventHandler();

    /// Initialisation
    void Init();

// Accessors

    /// Returns TRUE if it's the main frame.
    bool IsMainFrame() const;
    void SetMainFrame(bool mainFrame) { m_isMainFrame = mainFrame; }

    /// Returns the current container window for the frame (inside the
    /// multi-document container window).
    virtual pmContainerWindow* GetContainerWindow();

    /// Returns the multi-document container window for the frame.
    virtual pmMultiDocumentContainerWindow* GetMultiDocumentContainerWindow() { return m_multiDocumentContainerWindow; }

    /// Sets the multi-document container window.
    void SetMultiDocumentContainerWindow(pmMultiDocumentContainerWindow* container) { m_multiDocumentContainerWindow = container; }

    /// Returns the associated, current view.
    pmView* GetView();

    /// Sets the associated frame
    void SetFrame(wxFrame* frame) { m_frame = frame; }

    /// Gets the associated frame
    wxFrame* GetFrame() const { return m_frame; }

    /// The default closing behaviour, which can be called from
    /// the app's OnCloseWindow (which must then destroy the window)
    virtual bool DoCloseWindow();

// Event handling

    /// Do the processing in the base class of the frame.
    /// Override if the frame is not derived directly from wxFrame.
    virtual bool DoProcessFrameBaseEvent(wxEvent& event);

    /// Do the specific processing, e.g. modules, view.
    /// Override to replace this, for example if you want to
    /// forward events to a different kind of view, notebook tab, etc.
    virtual bool DoPriorityProcessing(wxEvent& event);

    /// Forwards events to the focus, modules, view etc. if any
    virtual bool DoFrameProcessEvent(wxEvent& event);

// Tree editing

    /// Handles command for paste before the selected item.
    void OnTreePasteBefore(wxCommandEvent& event);

    /// Handles command for paste after the selected item.
    void OnTreePasteAfter(wxCommandEvent& event);

    /// Handles command for paste as a child of the selected item.
    void OnTreePasteAsChild(wxCommandEvent& event);

    /// Handles swap command (not implemented).
    void OnTreeSwapPrevious(wxCommandEvent& event);

    /// Handles swap command (not implemented).
    void OnTreeSwapNext(wxCommandEvent& event);

    /// Handles cut command.
    void OnTreeCut(wxCommandEvent& event);

    /// Handles delete command.
    void OnTreeDelete(wxCommandEvent& event);

    /// Handles command for paste before the selected item.
    void OnTreeCopy(wxCommandEvent& event);

    /// Handles document renaming
    void OnTreeRename(wxCommandEvent& event);

    /// Shows document properties dialog.
    void OnDocumentProperties(wxCommandEvent& event);

#ifdef __WXMSW__
    /// Shows project folder in context (Windows only).
    void OnExplore(wxCommandEvent& event);
#endif

    /// Handles a UI update event.
    void OnUpdateTreePasteBefore(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreePasteAfter(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreePasteAsChild(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeSwapPrevious(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeSwapNext(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeCut(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeDelete(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeCopy(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateTreeRename(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateDocumentProperties(wxUpdateUIEvent& event);

    /// Handles a UI update event.
    void OnUpdateProjectProperties(wxUpdateUIEvent& event);

#ifdef __WXMSW__
    /// Handles a UI update event.
    void OnUpdateExplore(wxUpdateUIEvent& event);
#endif

    /// Handles a file history event.
    void OnRecentFile(wxCommandEvent& event);

    /// Handles a quit app event.
    void OnQuit(wxCommandEvent& event);

    /// Update handler for quit/exit
    void OnUpdateQuit(wxUpdateUIEvent& event);

    /// Handles a close frame event.
    void OnCloseFrame(wxCommandEvent& event);

    /// Update handler for close frame
    void OnUpdateCloseFrame(wxUpdateUIEvent& event);

// Project commands

    /// Handles a new project command event.
    void OnNew(wxCommandEvent& event);

    /// Handles an open project command event.
    void OnOpen(wxCommandEvent& event);

    /// Handles an add project command event.
    void OnAdd(wxCommandEvent& event);

    /// Handles a save project command event.
    void OnSave(wxCommandEvent& event);

    /// Handles a 'save as' project command event.
    void OnSaveAs(wxCommandEvent& event);

    /// Handles a close project command event.
    void OnClose(wxCommandEvent& event);

    /// Handles a close all projects command event.
    void OnCloseAll(wxCommandEvent& event);

    /// Handles a print command event.
    void OnPrint(wxCommandEvent& event);

    /// Handles a page setup event.
    void OnPageSetup(wxCommandEvent& event);

    /// Handles a print preview event.
    void OnPrintPreview(wxCommandEvent& event);

// Document commands

    /// Handles a new document command event.
    void OnNewDocument(wxCommandEvent& event);

    /// Handles an import command event.
    void OnImportDocument(wxCommandEvent& event);

    /// Handles a previous document navigation command event.
    void OnPreviousDocument(wxCommandEvent& event);

    /// Handles a next document navigation command event.
    void OnNextDocument(wxCommandEvent& event);

    /// Handles a delete document command event.
    void OnDeleteDocument(wxCommandEvent& event);

    /// Handles a cut document command event.
    void OnCutDocument(wxCommandEvent& event);

    /// Handles a copy document command event.
    void OnCopyDocument(wxCommandEvent& event);

    /// Handles a paste document command event.
    void OnPasteDocument(wxCommandEvent& event);

    /// Handles an edit title command event.
    void OnEditTitle(wxCommandEvent& event);

    /// Handles a paste new document command event.
    void OnPasteNewNote(wxCommandEvent& event);

    /// Handles a dock command event.
    void OnDock(wxCommandEvent& event);

    /// Handles a close document command event.
    void OnCloseDocument(wxCommandEvent& event);

    /// Handles a toggle-multi-document-mode command event.
    void OnToggleMultiDocumentMode(wxCommandEvent& event);

    /// Sorts children
    void OnSortChildren(wxCommandEvent& event);

    /// Handlers for the search facility (optionally
    /// available from the Search tab)
    void OnSearch(wxCommandEvent& event);
    void OnSearchFirst(wxCommandEvent& event);
    void OnSearchLast(wxCommandEvent& event);
    void OnSearchPrevious(wxCommandEvent& event);
    void OnSearchNext(wxCommandEvent& event);
    void OnUpdateSearch(wxUpdateUIEvent& event);
    void OnUpdateSearchFirst(wxUpdateUIEvent& event);
    void OnUpdateSearchLast(wxUpdateUIEvent& event);
    void OnUpdateSearchPrevious(wxUpdateUIEvent& event);
    void OnUpdateSearchNext(wxUpdateUIEvent& event);
    void OnUpdateProperties(wxUpdateUIEvent& event);
    void OnUpdateCopyDocument(wxUpdateUIEvent& event);
    void OnUpdateCutDocument(wxUpdateUIEvent& event);
    void OnUpdateDeleteDocument(wxUpdateUIEvent& event);
    void OnUpdatePasteDocument(wxUpdateUIEvent& event);
    void OnUpdateSortChildren(wxUpdateUIEvent& event);

// Tools

    /// Handles Project properties command event.
    void OnProjectProperties(wxCommandEvent& event);

    /// Clean up current project (remove old files not in the index).
    void OnCleanProject(wxCommandEvent& event);

    /// Handles UI update event.
    void OnUpdateNew(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateOpen(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateAdd(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateSave(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateSaveAs(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateClose(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateCloseAll(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdatePrint(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdatePageSetup(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdatePrintPreview(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateNewDocument(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateImportDocument(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdatePreviousDocument(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateNextDocument(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateEditTitle(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdatePasteNewNote(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateDock(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateCloseDocument(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateToggleMultiDocumentMode(wxUpdateUIEvent& event);

    /// Handles UI update event.
    void OnUpdateCleanProject(wxUpdateUIEvent& event);

    /// General handler for disabling items.
    void OnUpdateDisable(wxUpdateUIEvent& event);

// AUI
#if pmUSE_AUI
    /// Allow DnD between panes
    void OnAllowNotebookDnD(wxAuiNotebookEvent& evt);

    /// Notebook close
    void OnNotebookClose(wxAuiNotebookEvent& evt);
#endif

    DECLARE_EVENT_TABLE()

protected:
    pmMultiDocumentContainerWindow* m_multiDocumentContainerWindow;
    bool                m_isMainFrame;
    wxFrame*            m_frame;
};


/*!
 * A base class for main and undocked document frames.
 */

class pmFrame: public wxFrame
{
DECLARE_CLASS(pmFrame)
  public:
    pmFrame(wxFrame *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style);
    ~pmFrame();

// Accessors

    /// Returns TRUE if it's the main frame.
    bool IsMainFrame() const;

    /// Returns the current container window for the frame (inside the
    /// multi-document container window).
    virtual pmContainerWindow* GetContainerWindow();

    /// Returns the multi-document container window for the frame.
    virtual pmMultiDocumentContainerWindow* GetMultiDocumentContainerWindow() { return m_frameEventHandler.GetMultiDocumentContainerWindow(); }

    /// Sets the multi-document container window.
    void SetMultiDocumentContainerWindow(pmMultiDocumentContainerWindow* container) { m_frameEventHandler.SetMultiDocumentContainerWindow(container); }

    /// Returns optional client area notebook
    pmClientNotebook* GetClientAreaNotebook() const { return m_clientAreaNotebook; }

    /// Sets optional client area notebook
    void SetClientAreaNotebook(pmClientNotebook* notebook) { m_clientAreaNotebook = notebook; }

    /// Returns the associated, current view.
    pmView* GetView();

    /// The default closing behaviour, which can be called from
    /// the app's OnCloseWindow (which must then destroy the window)
    virtual bool DoCloseWindow();

    /// Sets the 'raise' flag, to be taken care of in idle time.
    void SetRaise(bool raise) { m_mustRaise = raise; }

    /// Returns the 'raise' flag, to be taken care of in idle time.
    bool GetRaise() const { return m_mustRaise; }

    /// Layout the frame subwindows
    virtual void LayoutWindows();

    /// Activate the frame Find dialog.
    /// For possible flag values see: wxFindReplaceDialogStyles
    void ActivateFindDialog(int flag = 0);
    /// Activate the frame Find/Replace dialog.
    /// For possible flag values see: wxFindReplaceDialogStyles
    void ActivateFindReplaceDialog(int flag = 0);

    /// Set the flag so OnMove can tell we don't want to dock again
    void SetJustUndocked(bool justUndocked) { m_justUndocked = justUndocked; }

    /// Get the frame event handler that does a lot of the work
    pmFrameEventHandler& GetFrameEventHandler() { return m_frameEventHandler; }
    const pmFrameEventHandler& GetFrameEventHandler() const { return m_frameEventHandler; }

    /// Get toolbar - AUI-managed or wxFrame-managed as appropriate
    wxToolBar* GetFrameToolBar() const;

    /// Set toolbar - AUI-managed or wxFrame-managed as appropriate
    void SetFrameToolBar(wxToolBar* toolBar);

    /// Call the base wxFrame::ProcessEvent function
    bool CallBaseProcessEvent(wxEvent& event) { return wxFrame::ProcessEvent(event); }

// Event handling

    /// Handles a close event.
    void OnCloseWindow(wxCloseEvent& event);

    /// Handles a size event.
    void OnSize(wxSizeEvent& event);

    /// Handles a move event.
    void OnMove(wxMoveEvent& event);

    /// Handles an idle event.
    void OnIdle(wxIdleEvent& event);

    /// Handles an activation event.
    void OnActivate(wxActivateEvent& event);

    /// Handles an erase background event.
    void OnEraseBackground(wxEraseEvent& event);

    /// Forwards events to the view, if any
    virtual bool ProcessEvent(wxEvent& event);

    /// Resizes the toolbar to the width of the frame
    void ResizeToolBar();

// Find operations

    /// Handles the closing of the find/replace dialog.
    void OnCloseFindDialog(wxFindDialogEvent& event);

    /// Handles moving to the next possible document
    /// and forward the find/replace event to that document.
    void OnFindReplaceCmd(wxFindDialogEvent& event);

    DECLARE_EVENT_TABLE()

protected:
    pmClientNotebook*   m_clientAreaNotebook;
    bool                m_justUndocked;
    bool                m_mustDock;  // Must dock in OnIdle
    bool                m_mustRaise; // Raise frame on idle time
    wxFindReplaceDialog *m_dlgFindReplace;

    pmFrameEventHandler m_frameEventHandler;

#if pmUSE_AUI
    wxToolBar*          m_toolBar;
#endif
};

#endif
  // _PM_PMFRAME_H_

