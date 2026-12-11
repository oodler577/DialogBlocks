/////////////////////////////////////////////////////////////////////////////
// Name:        pmframe.cpp
// Purpose:     UI main and undocked frame
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmframe.cpp,v 1.19 2007/09/03 08:22:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/laywin.h"
#include "wx/wxhtml.h"
#include "wx/srchctrl.h"

#include "guide/pmframe.h"
#include "guide/pmsplitwin.h"
#include "guide/pmcontain.h"
#include "guide/pmroot.h"
#include "guide/pmtreectrl.h"
#include "guide/pmmodule.h"

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(pmEventRecursionInfoArray);

IMPLEMENT_CLASS(pmFrame, wxFrame)

BEGIN_EVENT_TABLE(pmFrame, wxFrame)
    EVT_ACTIVATE(pmFrame::OnActivate)
    EVT_SIZE(pmFrame::OnSize)
    EVT_IDLE(pmFrame::OnIdle)
    // On wxGTK, can dock while moving which is surprising and can cause crashes.
#ifndef __WXGTK__
    EVT_MOVE(pmFrame::OnMove)
#endif
    EVT_CLOSE(pmFrame::OnCloseWindow)
    // Don't define this or the status bar will not be repainted properly on Mac OS X
    // EVT_ERASE_BACKGROUND(pmFrame::OnEraseBackground)

    EVT_FIND_CLOSE(-1, pmFrame::OnCloseFindDialog)
    EVT_FIND(-1, pmFrame::OnFindReplaceCmd)
    EVT_FIND_NEXT(-1, pmFrame::OnFindReplaceCmd)
    EVT_FIND_REPLACE(-1, pmFrame::OnFindReplaceCmd)
    EVT_FIND_REPLACE_ALL(-1, pmFrame::OnFindReplaceCmd)

    END_EVENT_TABLE()

// Define my frame constructor
pmFrame::pmFrame(wxFrame *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size,
	long style):
  wxFrame(parent, id, title, pos, size, style, _T("frame"))
{
    m_justUndocked = FALSE;
    m_mustRaise = FALSE;
    m_dlgFindReplace = NULL;
    m_clientAreaNotebook = NULL;
    m_mustDock = false;
#if pmUSE_AUI
    m_toolBar = NULL;
#endif

    m_frameEventHandler.SetFrame(this);
}

pmFrame::~pmFrame()
{
    wxDELETE(m_dlgFindReplace); // wxWin bug??? if we don't do this we get a memory leak!
}

pmContainerWindow* pmFrame::GetContainerWindow()
{
    return m_frameEventHandler.GetContainerWindow();
}

// Make sure the correct toolbars are showing for the active view
void pmFrame::OnIdle(wxIdleEvent& event)
{
    // wxFrame::OnIdle(event);

    m_justUndocked = FALSE;

    if (m_mustRaise)
    {
        m_mustRaise = FALSE;
        Raise();
    }

    if (!IsMainFrame() && m_mustDock && GetView() && GetView()->GetDocument())
    {
        m_mustDock = false;
        pmGetProjectManager().Dock(GetView()->GetDocument());
        return;
    }

    event.Skip();
}

/// Handles an erase background event.
void pmFrame::OnEraseBackground(wxEraseEvent& event)
{
    // Don't paint
}

// Define the behaviour for the frame closing
void pmFrame::OnCloseWindow(wxCloseEvent& event)
{
    bool isMainFrame = IsMainFrame();
    if (DoCloseWindow())
    {
        if (isMainFrame)
        {
            Destroy();
        }
    }
    else
        event.Veto();
}

bool pmFrame::DoCloseWindow()
{
    return m_frameEventHandler.DoCloseWindow();
}

// Is win really a descendant of parent, i.e. does it really exist?
static bool wxIsDescendant(wxWindow* parent, wxWindow* win)
{
    if (win == parent)
        return true;

    for ( wxWindowList::compatibility_iterator node = parent->GetChildren().GetFirst();
          node;
          node = node->GetNext() )
    {
        wxWindow *child = node->GetData();
        if (wxIsDescendant(child, win))
            return true;
    }
    return false;
}

// Forward command events to the view, if any
bool pmFrame::ProcessEvent(wxEvent& event)
{
    return m_frameEventHandler.DoFrameProcessEvent(event);
}

void pmFrame::OnActivate(wxActivateEvent& event)
{
    if (event.GetActive() && GetContainerWindow() && GetContainerWindow()->GetView() && GetContainerWindow()->IsShownOnScreen())
        GetContainerWindow()->GetView()->SetFocus();

    event.Skip();
}

bool pmFrame::IsMainFrame() const
{
    return m_frameEventHandler.IsMainFrame();
    // return ( this == (pmFrame*) wxTheApp->GetTopWindow() ) ;
}

// Disable this for now since it has bad
// side-effects (docks, but continues to be dragged)
void pmFrame::OnMove(wxMoveEvent& event)
{
    if (IsMainFrame())
        return;

    if (!GetView() || !GetView()->GetDocument() || GetView()->GetDocked())
        return;

    // This is the same move as generated when undocking -- don't
    // do anything.
    if (m_justUndocked)
        return;

    wxPoint pos = GetPosition();
    wxSize size = GetSize();

    pmFrame* mainFrame = (pmFrame*) wxTheApp->GetTopWindow();
    pmMultiDocumentContainerWindow* mainContainerWindow = mainFrame->GetMultiDocumentContainerWindow();
    wxPoint cPos = mainContainerWindow->GetPosition();
    wxSize cSize = mainContainerWindow->GetSize();

    // Find the point that's the midpoint of the current frame's titlebar
    wxPoint midPoint;
    midPoint.x = size.x/2 + pos.x;
    midPoint.y = pos.y + 5; // A little way down the title bar to be closer to where
                            // the user is dragging

    // Now check if this point is within the main container window
    wxPoint cPosScreen = mainContainerWindow->GetParent()->ClientToScreen(cPos);
    if ((midPoint.x > cPosScreen.x) && (midPoint.x < cPosScreen.x + cSize.x) &&
        (midPoint.y > cPosScreen.y) && (midPoint.y < cPosScreen.y + cSize.y))
    {
        // Dock the frame (but delay until after drag)
        // pmGetProjectManager().Dock(GetView()->GetDocument());
        m_mustDock = true;
    }
    else
        m_mustDock = false;
}

void pmFrame::OnSize(wxSizeEvent& event)
{
#ifdef __WXUNIVERSAL__
    // wxUniv needs the size event to position 
    // menubars, toolbars, etc correctly!
    wxFrame::OnSize(event);
#endif

    if (IsMainFrame())
    {
        if (!IsIconized() && !IsMaximized())
        {
            pmGetProjectManager().SetMainWindowRect(GetRect());
        }

        // if (GetContainerWindow())
        {
            LayoutWindows();
        }

#if pmUSE_AUI
        // ResizeToolBar();
#endif
    }
#ifndef __WXUNIVERSAL__
    else
        wxFrame::OnSize(event);
#endif
}

/// Resizes the toolbar to the width of the frame
void pmFrame::ResizeToolBar()
{
#if !pmUSE_FRAME_MANAGED_TOOLBAR
    wxToolBar* toolBar = GetFrameToolBar();
    if (toolBar && toolBar->IsShown())
    {
        wxSize sz = toolBar->GetSize();
        sz.x = GetClientSize().x;
        toolBar->SetSize(sz);
    }
#endif
}

// Layout the frame subwindows
void pmFrame::LayoutWindows()
{
    wxSize frameSize = GetClientSize();
    if (pmGetProjectManager().GetTopLevelSplitterWindow())
    {
        pmGetProjectManager().GetTopLevelSplitterWindow()->SetSize(0, 0, frameSize.x, frameSize.y);
    }
    else
    {
        if (pmGetProjectManager().GetSplitterWindow())
        {
            pmGetProjectManager().GetSplitterWindow()->SetSize(0, 0, frameSize.x, frameSize.y);
        }
    }
}

void pmFrame::OnCloseFindDialog(wxFindDialogEvent& WXUNUSED(event))
{
    wxDELETE(m_dlgFindReplace); // wxWin bug??? shouldn't it be enough to put the pointer to NULL?
}

void pmFrame::OnFindReplaceCmd(wxFindDialogEvent& event)
{
    // Note: we use the events client data to prevent going in an end-less
    //       loop when the value searched for is not found in the documents... 
    //       So code using this mechanism can no longer use this data area, 
    //       it shouldn't touch it!

    static bool proc = FALSE;    // Fail save in-case of recursive events... 
                                 // shouldn't happen as we post events
    if (!proc)
    {        
        proc = TRUE;
        if (IsMainFrame())
        {
            bool bShowMsg = FALSE;              
#if 0 // As I don't know the last document I cannot make it work in the other direction...
            if ((event.GetFlags() & wxFR_DOWN) == 0)
            {
                if (pmGetProjectManager().PreviousDocument(GetMultiDocumentContainerWindow()));
                    AddPendingEvent(event);
                else
                    bShowMsg = TRUE;
            }
            else
#endif
            {
                if (pmGetProjectManager().NextDocument(GetMultiDocumentContainerWindow()))
                {
                    pmDocument *pTemptDoc = pmGetProjectManager().GetSelectedDocument();

                    if (event.GetClientData() == pTemptDoc)
                    {
                        bShowMsg = TRUE; // Done!
                    }
                    else
                    {
                        if (event.GetClientData() == NULL)
                            event.SetClientData(pTemptDoc);

                        AddPendingEvent(event);
                    }
                }
                else
                {
                    pmDocument *pTemptDoc = pmGetProjectManager().GetRootNode();
                    if (pTemptDoc != pmGetProjectManager().GetSelectedDocument())
                    {
                        pmGetProjectManager().DisplayDocument(pTemptDoc, GetMultiDocumentContainerWindow());
                        AddPendingEvent(event);
                    }
                    else
                    {
                        bShowMsg = TRUE; // No need to continue...
                    }
                }                    
            }

            if (bShowMsg)
            {
                wxString foundString = event.GetFindString();
                wxMessageBox(wxString::Format(_("No more matches for \"%s\" found."), (const wxChar*) foundString), 
                             _("Find Text"), wxOK | wxICON_EXCLAMATION, this);
            }
        }
        proc = FALSE;
    }
}

pmView* pmFrame::GetView()
{
	if (GetContainerWindow())
		return GetContainerWindow()->GetView();
	else
		return NULL;
}

void pmFrame::ActivateFindDialog(int flag)
{
    wxDELETE(m_dlgFindReplace); // Force termination of the find or replace dialog.
    m_dlgFindReplace = new wxFindReplaceDialog(this, &(pmGetProjectManager().GetFindReplaceData()),
                                               _("Find"), flag&~wxFR_REPLACEDIALOG);
    m_dlgFindReplace->Show();
}

void pmFrame::ActivateFindReplaceDialog(int flag)
{   
    wxDELETE(m_dlgFindReplace); // Force termination of the find or replace dialog.
    m_dlgFindReplace = new wxFindReplaceDialog(this, &(pmGetProjectManager().GetFindReplaceData()),
                                               _("Replace"), flag|wxFR_REPLACEDIALOG);
    m_dlgFindReplace->Show();
}

/// Get toolbar - AUI-managed or wxFrame-managed as appropriate
wxToolBar* pmFrame::GetFrameToolBar() const
{
#if !pmUSE_FRAME_MANAGED_TOOLBAR
    return m_toolBar;
#else
    return wxFrame::GetToolBar();
#endif
}

/// Set toolbar - AUI-managed or wxFrame-managed as appropriate
void pmFrame::SetFrameToolBar(wxToolBar* toolBar)
{
#if !pmUSE_FRAME_MANAGED_TOOLBAR
    m_toolBar = toolBar;

#ifdef __WXMAC__
    //    m_toolBar->MacInstallNativeToolbar(true);
#endif
    
#else
    wxFrame::SetToolBar(toolBar);
#endif
}


#if 0 // pmUSE_AUI
/// Allow DnD between panes
void pmFrame::OnAllowNotebookDnD(wxAuiNotebookEvent& evt)
{
    evt.Allow();
}

/// Notebook close
void pmFrame::OnNotebookClose(wxAuiNotebookEvent& evt)
{
    evt.Veto();
}

#endif

/// The frame event handler

IMPLEMENT_CLASS(pmFrameEventHandler, wxEvtHandler)

BEGIN_EVENT_TABLE(pmFrameEventHandler, wxEvtHandler)
    EVT_MENU(wxID_CLOSE, pmFrameEventHandler::OnClose)
    EVT_MENU(wxID_EXIT, pmFrameEventHandler::OnQuit)
    EVT_UPDATE_UI(wxID_EXIT, pmFrameEventHandler::OnUpdateQuit)
    EVT_MENU(pmID_CLOSE_WINDOW, pmFrameEventHandler::OnCloseFrame)
    EVT_UPDATE_UI(pmID_CLOSE_WINDOW, pmFrameEventHandler::OnUpdateCloseFrame)

    EVT_MENU(pmID_DOC_TOGGLE_DOCKED, pmFrameEventHandler::OnDock)
    EVT_MENU(wxID_OPEN, pmFrameEventHandler::OnOpen)
    EVT_MENU(pmID_DOC_ADD_PROJECT, pmFrameEventHandler::OnAdd)
    EVT_MENU(pmID_DOC_CLOSE_ALL, pmFrameEventHandler::OnCloseAll)
    EVT_MENU(wxID_NEW, pmFrameEventHandler::OnNew)
    EVT_MENU(wxID_SAVE, pmFrameEventHandler::OnSave)
    EVT_MENU(wxID_SAVEAS, pmFrameEventHandler::OnSaveAs)
    EVT_MENU(wxID_PRINT, pmFrameEventHandler::OnPrint)
    EVT_MENU(wxID_PREVIEW, pmFrameEventHandler::OnPrintPreview)
    EVT_MENU(wxID_PRINT_SETUP, pmFrameEventHandler::OnPageSetup)
    EVT_MENU(pmID_IMPORT, pmFrameEventHandler::OnImportDocument)
#ifdef __WXMSW__
    EVT_MENU(pmID_EXPLORE, pmFrameEventHandler::OnExplore)
    EVT_UPDATE_UI(pmID_EXPLORE, pmFrameEventHandler::OnUpdateExplore)
#endif
    EVT_MENU(pmID_DOC_LEFT, pmFrameEventHandler::OnPreviousDocument)
    EVT_MENU(pmID_DOC_RIGHT, pmFrameEventHandler::OnNextDocument)
    EVT_MENU(pmID_DOC_DEL, pmFrameEventHandler::OnDeleteDocument)
    EVT_MENU(wxID_COPY, pmFrameEventHandler::OnCopyDocument)
    EVT_MENU(wxID_CUT, pmFrameEventHandler::OnCutDocument)
    EVT_MENU(wxID_PASTE, pmFrameEventHandler::OnPasteDocument)
    EVT_MENU(pmID_DOC_EDIT_TITLE, pmFrameEventHandler::OnEditTitle)
    EVT_MENU(pmID_DOC_PASTE_NEW_NOTE, pmFrameEventHandler::OnPasteNewNote)
    EVT_MENU(pmID_DOC_NEW, pmFrameEventHandler::OnNewDocument)

    // Tools
    EVT_MENU(pmID_CLEANPROJECT, pmFrameEventHandler::OnCleanProject)
    EVT_MENU(pmID_TREE_PASTE_BEFORE, pmFrameEventHandler::OnTreePasteBefore)
    EVT_MENU(pmID_TREE_PASTE_AFTER, pmFrameEventHandler::OnTreePasteAfter)
    EVT_MENU(pmID_TREE_PASTE_AS_CHILD, pmFrameEventHandler::OnTreePasteAsChild)
    EVT_MENU(pmID_TREE_SWAP_PREVIOUS, pmFrameEventHandler::OnTreeSwapPrevious)
    EVT_MENU(pmID_TREE_SWAP_NEXT, pmFrameEventHandler::OnTreeSwapNext)
    EVT_MENU(pmID_TREE_CUT, pmFrameEventHandler::OnTreeCut)
    EVT_MENU(pmID_TREE_COPY, pmFrameEventHandler::OnTreeCopy)
    EVT_MENU(pmID_TREE_RENAME, pmFrameEventHandler::OnTreeRename)
    EVT_MENU(pmID_TREE_DELETE, pmFrameEventHandler::OnTreeDelete)
    EVT_MENU(pmID_DOCUMENT_PROPERTIES, pmFrameEventHandler::OnDocumentProperties)
    EVT_MENU(pmID_PROJECT_PROPERTIES, pmFrameEventHandler::OnProjectProperties)
    EVT_MENU(pmID_CLOSE_DOCUMENT, pmFrameEventHandler::OnCloseDocument)
    EVT_MENU(pmID_TOGGLE_MULTIDOCUMENT_MODE, pmFrameEventHandler::OnToggleMultiDocumentMode)

    EVT_MENU(pmID_SORT_CHILDREN, pmFrameEventHandler::OnSortChildren)
    EVT_UPDATE_UI(pmID_SORT_CHILDREN, pmFrameEventHandler::OnUpdateSortChildren)

    EVT_UPDATE_UI(pmID_TREE_PASTE_BEFORE, pmFrameEventHandler::OnUpdateTreePasteBefore)
    EVT_UPDATE_UI(pmID_TREE_PASTE_AFTER, pmFrameEventHandler::OnUpdateTreePasteAfter)
    EVT_UPDATE_UI(pmID_TREE_PASTE_AS_CHILD, pmFrameEventHandler::OnUpdateTreePasteAsChild)
    EVT_UPDATE_UI(pmID_TREE_SWAP_PREVIOUS, pmFrameEventHandler::OnUpdateTreeSwapPrevious)
    EVT_UPDATE_UI(pmID_TREE_SWAP_NEXT, pmFrameEventHandler::OnUpdateTreeSwapNext)
    EVT_UPDATE_UI(pmID_TREE_CUT, pmFrameEventHandler::OnUpdateTreeCut)
    EVT_UPDATE_UI(pmID_TREE_COPY, pmFrameEventHandler::OnUpdateTreeCopy)
    EVT_UPDATE_UI(pmID_TREE_RENAME, pmFrameEventHandler::OnUpdateTreeRename)
    EVT_UPDATE_UI(pmID_TREE_DELETE, pmFrameEventHandler::OnUpdateTreeDelete)
    EVT_UPDATE_UI(pmID_DOCUMENT_PROPERTIES, pmFrameEventHandler::OnUpdateDocumentProperties)
    EVT_UPDATE_UI(pmID_PROJECT_PROPERTIES, pmFrameEventHandler::OnUpdateProjectProperties)
    EVT_UPDATE_UI(pmID_CLOSE_DOCUMENT, pmFrameEventHandler::OnUpdateCloseDocument)
    EVT_UPDATE_UI(pmID_TOGGLE_MULTIDOCUMENT_MODE, pmFrameEventHandler::OnUpdateToggleMultiDocumentMode)

    EVT_COMMAND_RANGE(wxID_FILE1, wxID_FILE9, wxEVT_COMMAND_MENU_SELECTED, pmFrameEventHandler::OnRecentFile)

    EVT_UPDATE_UI(pmID_DOC_TOGGLE_DOCKED, pmFrameEventHandler::OnUpdateDock)
    EVT_UPDATE_UI(pmID_DOC_RIGHT, pmFrameEventHandler::OnUpdateNextDocument)
    EVT_UPDATE_UI(pmID_DOC_DEL, pmFrameEventHandler::OnUpdateDeleteDocument)
    EVT_UPDATE_UI(wxID_COPY, pmFrameEventHandler::OnUpdateCopyDocument)
    EVT_UPDATE_UI(wxID_CUT, pmFrameEventHandler::OnUpdateCutDocument)
    EVT_UPDATE_UI(wxID_PASTE, pmFrameEventHandler::OnUpdatePasteDocument)
    EVT_UPDATE_UI(pmID_DOC_EDIT_TITLE, pmFrameEventHandler::OnUpdateEditTitle)
    EVT_UPDATE_UI(wxID_OPEN, pmFrameEventHandler::OnUpdateOpen)
    EVT_UPDATE_UI(pmID_DOC_ADD_PROJECT, pmFrameEventHandler::OnUpdateAdd)
    EVT_UPDATE_UI(wxID_CLOSE, pmFrameEventHandler::OnUpdateClose)
    EVT_UPDATE_UI(pmID_DOC_CLOSE_ALL, pmFrameEventHandler::OnUpdateCloseAll)
    EVT_UPDATE_UI(wxID_NEW, pmFrameEventHandler::OnUpdateNew)
    EVT_UPDATE_UI(wxID_PRINT, pmFrameEventHandler::OnUpdatePrint)
    EVT_UPDATE_UI(wxID_PREVIEW, pmFrameEventHandler::OnUpdatePrintPreview)
    EVT_UPDATE_UI(wxID_PRINT_SETUP, pmFrameEventHandler::OnUpdatePageSetup)
    EVT_UPDATE_UI(wxID_SAVE, pmFrameEventHandler::OnUpdateSave)
    EVT_UPDATE_UI(wxID_SAVEAS, pmFrameEventHandler::OnUpdateSaveAs)
    EVT_UPDATE_UI(wxID_UNDO, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_REDO, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_CUT, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_COPY, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_PASTE, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_FIND, pmFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(pmID_REPLACE, pmFrameEventHandler::OnUpdateDisable)

    EVT_UPDATE_UI(pmID_DOC_NEW, pmFrameEventHandler::OnUpdateNewDocument)
    EVT_UPDATE_UI(pmID_IMPORT, pmFrameEventHandler::OnUpdateImportDocument)
    EVT_UPDATE_UI(pmID_DOC_LEFT, pmFrameEventHandler::OnUpdatePreviousDocument)
    EVT_UPDATE_UI(pmID_DOC_PASTE_NEW_NOTE, pmFrameEventHandler::OnUpdatePasteNewNote)

    EVT_UPDATE_UI(pmID_CLEANPROJECT, pmFrameEventHandler::OnUpdateCleanProject)

    EVT_MENU(pmID_SEARCH_GO, pmFrameEventHandler::OnSearch)
    EVT_MENU(pmID_SEARCH_FIRST, pmFrameEventHandler::OnSearchFirst)
    EVT_MENU(pmID_SEARCH_NEXT, pmFrameEventHandler::OnSearchNext)
    EVT_MENU(pmID_SEARCH_PREVIOUS, pmFrameEventHandler::OnSearchPrevious)
    EVT_MENU(pmID_SEARCH_LAST, pmFrameEventHandler::OnSearchLast)

    EVT_UPDATE_UI(pmID_SEARCH_GO, pmFrameEventHandler::OnUpdateSearch)
    EVT_UPDATE_UI(pmID_SEARCH_FIRST, pmFrameEventHandler::OnUpdateSearchFirst)
    EVT_UPDATE_UI(pmID_SEARCH_NEXT, pmFrameEventHandler::OnUpdateSearchNext)
    EVT_UPDATE_UI(pmID_SEARCH_PREVIOUS, pmFrameEventHandler::OnUpdateSearchPrevious)
    EVT_UPDATE_UI(pmID_SEARCH_LAST, pmFrameEventHandler::OnUpdateSearchLast)
#if pmUSE_AUI
    EVT_AUINOTEBOOK_ALLOW_DND(wxID_ANY, pmFrameEventHandler::OnAllowNotebookDnD)
    EVT_AUINOTEBOOK_PAGE_CLOSE(wxID_ANY, pmFrameEventHandler::OnNotebookClose)
#endif
END_EVENT_TABLE()

/// Initialisation
void pmFrameEventHandler::Init()
{
    m_frame = NULL;
    m_multiDocumentContainerWindow = NULL;
    m_isMainFrame = false;
}

pmFrameEventHandler::~pmFrameEventHandler()
{
}

pmContainerWindow* pmFrameEventHandler::GetContainerWindow()
{
	if (m_multiDocumentContainerWindow)
    {
        if (m_multiDocumentContainerWindow->GetCurrentContainer())
		    return m_multiDocumentContainerWindow->GetCurrentContainer();
        else
            return m_multiDocumentContainerWindow->GetTransientContainer();
    }
	else
		return NULL;
}


// Define the behaviour for the frame closing
// - must delete all frames except for the main one.
bool pmFrameEventHandler::DoCloseWindow()
{
    if (IsMainFrame())
    {
        pmGetProjectManager().SaveProjects(); // Save list of filenames before they disappear

        pmModuleList::Node *node;
        for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnCloseMainWindow())
                return false;
        }

        if (!pmGetProjectManager().Close(FALSE))
            return FALSE;

#if pmUSE_AUI
        pmGetProjectManager().GetAuiManager().UnInit();
#endif

        // Record the size before hiding - on Mac at least, hiding the frame affects the size.
        if (!m_frame->IsIconized() && !m_frame->IsMaximized())
        {
            wxSize sz = m_frame->GetSize();

            if (m_frame->IsShown())
                pmGetProjectManager().SetMainWindowRect(m_frame->GetRect());
        }

        // Hide the frame while it's closing
        m_frame->Show(FALSE);

        // Make sure views are really cleared including for the root node
        pmGetProjectManager().ClearAllViews();

        if (pmGetProjectManager().GetTreeCtrl())
            pmGetProjectManager().GetTreeCtrl()->DeleteAllItems();

        if (m_frame->IsMaximized())
            pmGetProjectManager().SetMainWindowStatus(pmSHOW_STATUS_MAXIMIZED) ;
        else if (m_frame->IsIconized())
            pmGetProjectManager().SetMainWindowStatus(pmSHOW_STATUS_MINIMIZED) ;
        else
            pmGetProjectManager().SetMainWindowStatus(pmSHOW_STATUS_NORMAL) ;

#if !pmUSE_AUI
        if (pmGetProjectManager().GetSplitterWindow()->IsSplit())
            pmGetProjectManager().SetProjectWorkspaceSplitterSize(pmGetProjectManager().GetSplitterWindow()->GetSashPosition());

        if (pmGetProjectManager().GetTopLevelSplitterWindow() && pmGetProjectManager().GetTopLevelSplitterWindow()->IsSplit())
            pmGetProjectManager().SetTopLevelSplitterSize(pmGetProjectManager().GetTopLevelSplitterWindow()->GetSashPosition());
#endif

        return TRUE;
    }
    else
    {
        // This will implicitly close the frame
        pmView* view = GetView();
        // Dock the window if we're currently viewing it in the tree, so
        // we immediately see it in the main window.
        if (view && pmGetProjectManager().GetSelectedDocument() == view->GetDocument())
        {
            pmGetProjectManager().Dock(view->GetDocument());
        }
        else // Otherwise, undisplay it but don't redisplay it docked or we'll
            // knock out the currently displayed document.
            pmGetProjectManager().UndisplayDocument(view->GetDocument(), GetMultiDocumentContainerWindow());
        return TRUE;
    }
}

/// Do the processing in the base class of the frame.
/// Override if the frame is not derived directly from wxFrame.
bool pmFrameEventHandler::DoProcessFrameBaseEvent(wxEvent& event)
{
    if (ProcessEvent(event))
        return true;

#if wxCHECK_VERSION(2,9,0)
    return m_frame->wxEvtHandler::ProcessEvent(event);
#else
    return m_frame->wxWindow::ProcessEvent(event);
#endif
}

/// Do the specific processing, e.g. modules, view.
/// Override to replace this, for example if you want to
/// forward events to a different kind of view, notebook tab, etc.
bool pmFrameEventHandler::DoPriorityProcessing(wxEvent& event)
{
    // Try the current view
    if (GetContainerWindow() && GetContainerWindow()->GetView() &&
        GetContainerWindow()->GetView()->ProcessEvent(event))
    {
        return true;
    }
    
    // Next try all the modules
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (node->GetData()->ProcessEvent(event))
        {
            return true;
        }
    }
    return false;
}

// Find a window with the focus, that is also a descendant of the given window.
// This is used to determine the window to initially send commands to.
// This version, unlike wxFindFocusDescendant, doesn't allow events that emanate
// from top-level windows other than the actual ancestor.
wxWindow* pmFindFocusDescendant(wxWindow* ancestor)
{
    // Process events starting with the window with the focus, if any.
    wxWindow* focusWin = wxWindow::FindFocus();
    wxWindow* win = focusWin;

    // Check if this is a descendant of this frame.
    // If not, win will be set to NULL.
    while (win)
    {
        if ((win->IsTopLevel() && !win->GetParent()) && win != ancestor)
            return NULL;
        else if (win == ancestor)
            break;
        else
            win = win->GetParent();
    }
    if (win == (wxWindow*) NULL)
        focusWin = (wxWindow*) NULL;

    return focusWin;
}
// Forward command events to the view, if any
bool pmFrameEventHandler::DoFrameProcessEvent(wxEvent& event)
{
    if (pmProjectManager::GetProcessEventStyle() == pmEVENT_PROCESSEVENT_OLD)
    {
        // Old event processing

        if (event.IsCommandEvent() && !event.IsKindOf(CLASSINFO(wxChildFocusEvent)))
        {
            // Problem: we can get infinite recursion because the events
            // climb back up to this frame, and repeat.
            // Assume that command events don't cause another command event
            // to be called, so we can rely on inCommand not being overwritten
            
            static bool inCommand = FALSE;
            
            if (!inCommand)
            {
                inCommand = TRUE;
                
                wxWindow* focusWin = wxFindFocusDescendant(m_frame);
                
                if (focusWin && focusWin->GetEventHandler()->ProcessEvent(event))
                {
                    inCommand = FALSE;
                    return TRUE;
                }
                
                inCommand = FALSE;
            }
            
            // Try the current view
            if (GetContainerWindow() && GetContainerWindow()->GetView() &&
                GetContainerWindow()->GetView()->ProcessEvent(event))
                return TRUE;
            
            // Next try all the modules
            pmModuleList::Node *node;
            for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
            {
                if (node->GetData()->ProcessEvent(event))
                    return TRUE;
            }
        }
        
        return DoProcessFrameBaseEvent(event);
    }
    else
    {
        // New event processing
        if (event.IsCommandEvent() && !event.IsKindOf(CLASSINFO(wxChildFocusEvent)))
        {
            // Problem: we can get infinite recursion because the events
            // climb back up to this frame, and repeat.
            // Assume that command events don't cause another command event
            // to be called, so we can rely on inCommand not being overwritten
            
            //static bool inCommand = FALSE;
            // static wxEvent* s_command = NULL;

            static pmEventRecursionHelper s_recursionHelper;

#ifdef __WXDEBUG__
            if (event.IsCommandEvent() && event.GetEventType() != wxEVT_UPDATE_UI && event.GetId() == wxID_UNDO)
            {
                // To allow setting a breakpoint
                int i = 0;
                i ++;
            }
#endif

            int eventId = event.GetId();
            int eventType = event.GetEventType();

            if (!s_recursionHelper.HasEventInfo(eventId, eventType))
            {
                s_recursionHelper.AddEventInfo(eventId, eventType);
                
                wxWindow* focusWin = pmFindFocusDescendant(m_frame);
#ifdef __WXDEBUG__
                if (event.IsCommandEvent() && eventType != wxEVT_UPDATE_UI && eventId == wxID_UNDO)
                {
                    // To allow setting a breakpoint
                    int i = 0;
                    i ++;
                }
#endif
                if (focusWin)
                {
#if 0 // def __WXDEBUG__
                    const wxChar* className = focusWin->GetClassInfo()->GetClassName();
                    wxLogDebug(className);
#endif
                    
                    // Check that the focus window was indeed a valid window in the
                    // hierarchy, since sometimes we can get hold of a bogus
                    // pointer.
                    if (!wxIsDescendant(m_frame, focusWin))
                    {
                        wxLogDebug(wxT("Invalid focus window found."));
                        focusWin = NULL;
                    }

                    // Special case: wxSearchCtrl sends the event back to itself from the wxTextCtrl that implements it,
                    // so ignore the focus control in this case to avoid recursion
                    if (focusWin && focusWin->GetParent() && focusWin->GetParent()->IsKindOf(CLASSINFO(wxSearchCtrl)))
                        focusWin = NULL;
                    
                }
                if (focusWin && focusWin->GetEventHandler()->ProcessEvent(event))
                {
                    s_recursionHelper.RemoveEventInfo(eventId, eventType);

                    return TRUE;
                }

                if (DoPriorityProcessing(event))
                {
                    s_recursionHelper.RemoveEventInfo(eventId, eventType);
                    return true;
                }
                
                s_recursionHelper.RemoveEventInfo(eventId, eventType);
            }
            else
            {
                // Dropping through to default processing for frame may
                // not give above code a chance when comes out from recursive
                // call. So need to fail here.
                return FALSE;
            }
        }
        
        return DoProcessFrameBaseEvent(event);
    }
}

bool pmFrameEventHandler::IsMainFrame() const
{
    return ( m_isMainFrame || (m_frame == (wxFrame*) wxTheApp->GetTopWindow()) ) ;
}

void pmFrameEventHandler::OnClose(wxCommandEvent& event)
{
    if (IsMainFrame())
    {
        // TODO: is this the same thing as below?
        pmGetProjectManager().CloseProject();
    }
    else
        GetView()->GetDocument()->GetProject()->Close();
}

// Tree editing
void pmFrameEventHandler::OnTreePasteBefore(wxCommandEvent& event)
{
    pmGetProjectManager().TreePasteBefore();
}

void pmFrameEventHandler::OnTreePasteAfter(wxCommandEvent& event)
{
    pmGetProjectManager().TreePasteAfter();
}

void pmFrameEventHandler::OnTreePasteAsChild(wxCommandEvent& event)
{
    pmGetProjectManager().TreePasteAsChild();
}

void pmFrameEventHandler::OnTreeSwapPrevious(wxCommandEvent& event)
{
    pmGetProjectManager().TreeSwapPrevious();
}

void pmFrameEventHandler::OnTreeSwapNext(wxCommandEvent& event)
{
    pmGetProjectManager().TreeSwapNext();
}

void pmFrameEventHandler::OnTreeCut(wxCommandEvent& event)
{
    pmGetProjectManager().TreeCut();
}

void pmFrameEventHandler::OnTreeCopy(wxCommandEvent& event)
{
    pmGetProjectManager().TreeCopy();
}

void pmFrameEventHandler::OnTreeRename(wxCommandEvent& event)
{
    pmGetProjectManager().TreeRename();
}

void pmFrameEventHandler::OnTreeDelete(wxCommandEvent& event)
{
    pmGetProjectManager().TreeDelete();
}

void pmFrameEventHandler::OnDocumentProperties(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    if (doc && doc->GetView() && doc->GetView()->CanShowProperties())
    {
        doc->GetView()->ShowProperties(m_frame);
    }
}

#ifdef __WXMSW__
void pmFrameEventHandler::OnExplore(wxCommandEvent& event)
{
    pmGetProjectManager().Explore();
}

void pmFrameEventHandler::OnUpdateExplore(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().CanExplore());
}
#endif

void pmFrameEventHandler::OnProjectProperties(wxCommandEvent& event)
{
    pmGetProjectManager().ViewProjectProperties(m_frame);
}

void pmFrameEventHandler::OnUpdateProjectProperties(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().CanViewProjectProperties());
}

void pmFrameEventHandler::OnUpdateTreePasteBefore(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanPasteBefore() );
}

void pmFrameEventHandler::OnUpdateTreePasteAfter(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanPasteAfter() );
}

void pmFrameEventHandler::OnUpdateTreePasteAsChild(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanPasteAsChild() );
}

void pmFrameEventHandler::OnUpdateTreeSwapPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanSwapPrevious() );
}

void pmFrameEventHandler::OnUpdateTreeSwapNext(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanSwapNext() );
}

void pmFrameEventHandler::OnUpdateTreeCut(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanCut() );
}

void pmFrameEventHandler::OnUpdateTreeDelete(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanDelete() );
}

void pmFrameEventHandler::OnUpdateTreeCopy(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanCopy() );
}

void pmFrameEventHandler::OnUpdateTreeRename(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().TreeCanRename() );
}

void pmFrameEventHandler::OnUpdateDocumentProperties(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable (doc && doc->GetView() && doc->GetView()->CanShowProperties() ) ;
}


// File history
void pmFrameEventHandler::OnRecentFile(wxCommandEvent& event)
{
#if wxCHECK_VERSION(2,8,0)
    wxString filename = pmGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - pmGetProjectManager().GetFileHistory().GetBaseId());
#else
    wxString filename = pmGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - wxID_FILE1);
#endif

    pmGetProjectManager().Open(filename, TRUE);
}

void pmFrameEventHandler::OnQuit(wxCommandEvent& event)
{
    wxTheApp->GetTopWindow()->Close(TRUE);
}

void pmFrameEventHandler::OnUpdateQuit(wxUpdateUIEvent& event)
{
#ifndef __WXMAC__
    event.Enable(true);
#endif
}

void pmFrameEventHandler::OnCloseFrame(wxCommandEvent& event)
{
    m_frame->Close(true);
}

void pmFrameEventHandler::OnUpdateCloseFrame(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void pmFrameEventHandler::OnDock(wxCommandEvent& event)
{
    pmView* view = GetView();

    if (view)
    {
        if (!pmGetProjectManager().CanToggleDocking(view))
            return;

        if (view->GetDocked())
            pmGetProjectManager().Undock(view->GetDocument());
        else
            pmGetProjectManager().Dock(view->GetDocument());
    }
}

void pmFrameEventHandler::OnNew(wxCommandEvent& event)
{
    pmGetProjectManager().New(FALSE);
}

void pmFrameEventHandler::OnOpen(wxCommandEvent& event)
{
    pmGetProjectManager().Open();
}

void pmFrameEventHandler::OnAdd(wxCommandEvent& event)
{
    pmGetProjectManager().Open(FALSE);
}

void pmFrameEventHandler::OnSave(wxCommandEvent& event)
{
    pmGetProjectManager().Save(TRUE);
}

void pmFrameEventHandler::OnSaveAs(wxCommandEvent& event)
{
    pmGetProjectManager().SaveAs();
}

void pmFrameEventHandler::OnCloseAll(wxCommandEvent& event)
{
    pmGetProjectManager().Close();
}

void pmFrameEventHandler::OnPrint(wxCommandEvent& event)
{
    pmGetProjectManager().Print();
}

void pmFrameEventHandler::OnPrintPreview(wxCommandEvent& event)
{
    pmGetProjectManager().PrintPreview();
}

void pmFrameEventHandler::OnPageSetup(wxCommandEvent& event)
{
    pmGetProjectManager().PageSetup();
}

// Document commands
void pmFrameEventHandler::OnImportDocument(wxCommandEvent& event)
{
    // Import a file into the current document
    if (pmGetProjectManager().CanImport())
        pmGetProjectManager().Import(m_frame);
}

void pmFrameEventHandler::OnEditTitle(wxCommandEvent& event)
{
    pmGetProjectManager().EditTitle(GetMultiDocumentContainerWindow());
}

void pmFrameEventHandler::OnPreviousDocument(wxCommandEvent& event)
{
    pmGetProjectManager().PreviousDocument(GetMultiDocumentContainerWindow());
}

void pmFrameEventHandler::OnNextDocument(wxCommandEvent& event)
{
    pmGetProjectManager().NextDocument(GetMultiDocumentContainerWindow());
}

void pmFrameEventHandler::OnDeleteDocument(wxCommandEvent& event)
{
	if (!GetContainerWindow())
		return;

    pmDocument* doc = GetContainerWindow()->GetView()->GetDocument();

    if (doc && pmGetProjectManager().CanDeleteNote(doc))
    {
        wxString msg;
        wxString name(doc->GetName());
        msg.Printf(_("Are you sure you wish to delete %s?"), (const wxChar*) name);
        if (wxMessageBox(msg, _("Delete Document"), wxYES_NO|wxICON_EXCLAMATION) == wxYES)
            pmGetProjectManager().DeleteNote(doc);
    }
}

void pmFrameEventHandler::OnCutDocument(wxCommandEvent& event)
{
	if (!GetContainerWindow())
		return;

    pmDocument* doc = GetContainerWindow()->GetView()->GetDocument();

    if (doc && pmGetProjectManager().CanCutNote(doc))
    {
        wxString msg;
        wxString name(doc->GetName());
        msg.Printf(_("Are you sure you wish to delete %s?"), (const wxChar*) name);
        if (wxMessageBox(msg, _("Delete Document"), wxYES_NO|wxICON_EXCLAMATION) == wxYES)
            pmGetProjectManager().CutNote(doc);
    }
}

void pmFrameEventHandler::OnCopyDocument(wxCommandEvent& event)
{
	if (!GetContainerWindow())
		return;

    pmDocument* doc = GetContainerWindow()->GetView()->GetDocument();

    if (doc && pmGetProjectManager().CanCopyNote(doc))
    {
        pmGetProjectManager().CopyNote(doc);
    }
}

void pmFrameEventHandler::OnPasteDocument(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* clipboard = pmGetProjectManager().GetTreeClipboard();
    if (clipboard && doc)
    {
        if (clipboard->CanPaste(doc, NULL))
            pmGetProjectManager().PasteNote(doc, NULL);
        else if (clipboard->CanPaste(doc->GetParent(), doc))
            pmGetProjectManager().PasteNote(doc->GetParent(), doc);
    }
}

void pmFrameEventHandler::OnUpdateCopyDocument(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCopy() );
}

void pmFrameEventHandler::OnUpdateCutDocument(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCut() );
}

void pmFrameEventHandler::OnUpdatePasteDocument(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* clipboard = pmGetProjectManager().GetTreeClipboard();
    event.Enable( (doc != NULL)  && (clipboard != NULL) &&
                    (clipboard->CanPaste(doc, NULL) || (doc->GetParent() && clipboard->CanPaste(doc->GetParent(), doc))) );
}

void pmFrameEventHandler::OnNewDocument(wxCommandEvent& event)
{
    pmGetProjectManager().NewDocument(m_frame, GetMultiDocumentContainerWindow());
}

// Clean up current project (remove old files not in the index)
void pmFrameEventHandler::OnCleanProject(wxCommandEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        project->Clean();
}

void pmFrameEventHandler::OnPasteNewNote(wxCommandEvent& event)
{
    pmGetProjectManager().PasteNewNote(GetMultiDocumentContainerWindow());
}

void pmFrameEventHandler::OnCloseDocument(wxCommandEvent& event)
{
    pmContainerWindow* currentContainer = GetMultiDocumentContainerWindow()->GetCurrentContainer();
    if (currentContainer)
    {
        pmView* view = currentContainer->GetView();
        if (view)
        {
            pmDocument* doc = view->GetDocument();
            if (doc)
            {
                pmGetProjectManager().UndisplayDocument(doc, GetMultiDocumentContainerWindow());
            }
        }
    }
}

void pmFrameEventHandler::OnToggleMultiDocumentMode(wxCommandEvent& event)
{
    pmGetProjectManager().SetMultiDocumentMode(!pmGetProjectManager().GetMultiDocumentMode());
}

void pmFrameEventHandler::OnUpdateToggleMultiDocumentMode(wxUpdateUIEvent& event)
{
    event.Check(pmGetProjectManager().GetMultiDocumentMode());
}

void pmFrameEventHandler::OnUpdateDock(wxUpdateUIEvent& event)
{
    pmView* view = GetView();

    event.Enable( (view != NULL) && pmGetProjectManager().CanToggleDocking(view) );
}

void pmFrameEventHandler::OnUpdatePreviousDocument(wxUpdateUIEvent& event)
{
    pmView* view = GetView();
    if (view)
    {
        pmDocument* doc = view->GetDocument();
        pmDocument* prevDoc = pmGetProjectManager().FindPreviousDocument(doc);
        event.Enable( (prevDoc != (pmDocument*) NULL) );
    }
    else
    {
        event.Enable(FALSE);
    }
}

void pmFrameEventHandler::OnUpdateNextDocument(wxUpdateUIEvent& event)
{
    pmView* view = GetView();
    if (view)
    {
        pmDocument* doc = view->GetDocument();
        pmDocument* nextDoc = pmGetProjectManager().FindNextDocument(doc);
        event.Enable( (nextDoc != (pmDocument*) NULL) );
    }
    else
    {
        event.Enable(FALSE);
    }
}

void pmFrameEventHandler::OnUpdateDeleteDocument(wxUpdateUIEvent& event)
{
    pmView* view = GetView();
    if (view)
    {
        pmDocument* doc = view->GetDocument();

        if (doc && pmGetProjectManager().CanCutNote(doc))
            event.Enable( TRUE );
        else
            event.Enable( FALSE );
    }
    else
        event.Enable( FALSE );
}

void pmFrameEventHandler::OnUpdateEditTitle(wxUpdateUIEvent& event)
{
    pmView* view = GetView();
    if (view)
    {
        pmDocument* doc = view->GetDocument();
        event.Enable( (doc && !doc->IsKindOf(CLASSINFO(pmRootDocument)) && !doc->GetLocked() && !(doc->GetTitleMode() & pmTITLE_MODE_READONLY) ) );
    }
    else
        event.Enable( FALSE );
}

void pmFrameEventHandler::OnUpdateImportDocument(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanImport() );
}

// General handler for disabling items
void pmFrameEventHandler::OnUpdateDisable(wxUpdateUIEvent& event)
{
    event.Enable(FALSE);
}

void pmFrameEventHandler::OnUpdateOpen(wxUpdateUIEvent& event)
{
    event.Enable(TRUE);
}

void pmFrameEventHandler::OnUpdateAdd(wxUpdateUIEvent& event)
{
    event.Enable(TRUE);
}

void pmFrameEventHandler::OnUpdateSave(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetProjects().GetCount() > 0);
}

void pmFrameEventHandler::OnUpdateSaveAs(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetProjects().GetCount() > 0);
}

void pmFrameEventHandler::OnUpdateClose(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetProjects().GetCount() > 0);
}

void pmFrameEventHandler::OnUpdateCloseAll(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetProjects().GetCount() > 0);
}

void pmFrameEventHandler::OnUpdatePrint(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().CanPrint());
}

void pmFrameEventHandler::OnUpdatePrintPreview(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().CanPrint());
}

void pmFrameEventHandler::OnUpdatePageSetup(wxUpdateUIEvent& event)
{
    event.Enable( TRUE );
}

// Project-related updates
void pmFrameEventHandler::OnUpdateNew(wxUpdateUIEvent& event)
{
    event.Enable(TRUE);
}

void pmFrameEventHandler::OnUpdatePasteNewNote(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanPasteNewNote(NULL) );
}

// Document-related updates
void pmFrameEventHandler::OnUpdateNewDocument(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void pmFrameEventHandler::OnUpdateCleanProject(wxUpdateUIEvent& event)
{
    event.Enable((pmGetProjectManager().GetSelectedProject() != NULL));
}

void pmFrameEventHandler::OnUpdateCloseDocument(wxUpdateUIEvent& event)
{
    pmContainerWindow* currentContainer = GetMultiDocumentContainerWindow()->GetCurrentContainer();
    event.Enable( currentContainer != NULL && currentContainer->GetView() &&
        GetMultiDocumentContainerWindow()->GetMultipleDocumentMode() &&
        (!currentContainer->GetView()->GetDocument()->IsKindOf(CLASSINFO(pmRootDocument))));
}


pmView* pmFrameEventHandler::GetView()
{
	if (GetContainerWindow())
		return GetContainerWindow()->GetView();
	else
		return NULL;
}

void pmFrameEventHandler::OnSearch(wxCommandEvent& event)
{
    // TODO: show the search tab
}

void pmFrameEventHandler::OnSearchFirst(wxCommandEvent& event)
{
    pmGetProjectManager().SearchFirst();
}

void pmFrameEventHandler::OnSearchLast(wxCommandEvent& event)
{
    pmGetProjectManager().SearchLast();
}

void pmFrameEventHandler::OnSearchPrevious(wxCommandEvent& event)
{
    pmGetProjectManager().SearchPrevious();
}

void pmFrameEventHandler::OnSearchNext(wxCommandEvent& event)
{
    pmGetProjectManager().SearchNext();
}

void pmFrameEventHandler::OnUpdateSearch(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearch() );
}

void pmFrameEventHandler::OnUpdateSearchFirst(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchFirst() );
}

void pmFrameEventHandler::OnUpdateSearchLast(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchLast() );
}

void pmFrameEventHandler::OnUpdateSearchPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchPrevious() );
}

void pmFrameEventHandler::OnUpdateSearchNext(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSearchNext() );
}

/// Sorts children
void pmFrameEventHandler::OnSortChildren(wxCommandEvent& WXUNUSED(event))
{
    pmGetProjectManager().SortChildren();
}

void pmFrameEventHandler::OnUpdateSortChildren(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanSortChildren() );
}

#if pmUSE_AUI
/// Allow DnD between panes
void pmFrameEventHandler::OnAllowNotebookDnD(wxAuiNotebookEvent& evt)
{
    evt.Allow();
}

/// Notebook close
void pmFrameEventHandler::OnNotebookClose(wxAuiNotebookEvent& evt)
{
    evt.Veto();
}

#endif


/*!
 * A class that stores event information to prevent recursion
 */

pmEventRecursionInfoArray pmEventRecursionHelper::m_infos;

bool pmEventRecursionHelper::HasEventInfo(wxWindowID id, int eventId)
{
    size_t i;
    for (i = 0; i < m_infos.GetCount(); i++)
    {
        if (m_infos[i].m_id == id && m_infos[i].m_eventId == eventId)
            return true;
    }
    return false;
}

void pmEventRecursionHelper::RemoveEventInfo(wxWindowID id, int eventId)
{
    size_t i;
    for (i = 0; i < m_infos.GetCount(); i++)
    {
        if (m_infos[i].m_id == id && m_infos[i].m_eventId == eventId)
        {
            m_infos.RemoveAt(i);
            return;
        }
    }
}

