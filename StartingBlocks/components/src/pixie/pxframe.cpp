/////////////////////////////////////////////////////////////////////////////
// Name:        pxframe.cpp
// Purpose:     UI main and undocked frame
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxframe.cpp,v 1.19 2007/09/03 08:22:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/laywin.h>
#include <wx/wxhtml.h>
#include <wx/srchctrl.h>

#include "pixie/pxframe.h"
#include "pixie/pxsplitwin.h"
#include "pixie/pxcontain.h"
#include "pixie/pxroot.h"
#include "pixie/pxmodule.h"

#include <wx/arrimpl.cpp>

WX_DEFINE_OBJARRAY(pxEventRecursionInfoArray);

IMPLEMENT_CLASS(pxFrame, wxFrame)

BEGIN_EVENT_TABLE(pxFrame, wxFrame)
    EVT_ACTIVATE(pxFrame::OnActivate)
    EVT_SIZE(pxFrame::OnSize)
    EVT_IDLE(pxFrame::OnIdle)
    // On wxGTK, can dock while moving which is surprising and can cause crashes.
#ifndef __WXGTK__
//    EVT_MOVE(pxFrame::OnMove)
#endif
    EVT_CLOSE(pxFrame::OnCloseWindow)
    // Don't define this or the status bar will not be repainted properly on Mac OS X
    // EVT_ERASE_BACKGROUND(pxFrame::OnEraseBackground)

    EVT_FIND_CLOSE(-1, pxFrame::OnCloseFindDialog)
    EVT_FIND(-1, pxFrame::OnFindReplaceCmd)
    EVT_FIND_NEXT(-1, pxFrame::OnFindReplaceCmd)
    EVT_FIND_REPLACE(-1, pxFrame::OnFindReplaceCmd)
    EVT_FIND_REPLACE_ALL(-1, pxFrame::OnFindReplaceCmd)

END_EVENT_TABLE()

// Define my frame constructor
pxFrame::pxFrame(wxFrame *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size,
	long style):
  wxFrame(parent, id, title, pos, size, style, _T("frame"))
{
    m_justUndocked = false;
    m_mustRaise = false;
    m_dlgFindReplace = NULL;
    m_clientAreaNotebook = NULL;
    m_mustDock = false;
#if pxUSE_AUI
    m_toolBar = NULL;
#endif

    m_frameEventHandler = new pxFrameEventHandler;
    m_frameEventHandler->SetFrame(this);

    m_statusBarHelper.SetFrame(this);
}

pxFrame::~pxFrame()
{
    m_statusBarHelper.Stop();

    delete m_frameEventHandler;
    m_frameEventHandler = NULL;

    wxDELETE(m_dlgFindReplace); // wxWin bug??? if we don't do this we get a memory leak!
}

pxContainerWindow* pxFrame::GetContainerWindow()
{
    if (m_frameEventHandler)
        return m_frameEventHandler->GetContainerWindow();
    else
        return NULL;
}

// Make sure the correct toolbars are showing for the active view
void pxFrame::OnIdle(wxIdleEvent& event)
{
    // wxFrame::OnIdle(event);

    m_justUndocked = false;

    if (m_mustRaise)
    {
        m_mustRaise = false;
        Raise();
    }

    if (!IsMainFrame() && m_mustDock && GetView() && GetView()->GetDocument())
    {
        m_mustDock = false;
        pxGetProjectManager().Dock(GetView()->GetDocument());
        return;
    }

    if (IsMainFrame() && pxGetProjectManager().GetAutoSave())
    {
        pxGetProjectManager().AutoSave();
    }

    /// We need to set the focused container to be the current document selection.
    if (IsMainFrame() && GetMultiDocumentContainerWindow() && GetMultiDocumentContainerWindow()->GetNotebook()->IsSplit())
    {
        pxContainerAuiNotebook* nb = GetMultiDocumentContainerWindow()->GetNotebook();
        wxWindow* focusWindow = wxWindow::FindFocus();
        wxWindow* p = focusWindow;
        pxContainerWindow* c = NULL;
        while (p && !c)
        {
            c = wxDynamicCast(p, pxContainerWindow);
            p = p->GetParent();
        }

        if (c)
        {
            // We now have a container window for the focused window.
            // Is this window the selection
            int idx = nb->GetSelection();
            if (idx != -1)
            {
                wxWindow* selPage = nb->GetPage(idx);
                if (selPage)
                {
                    if (selPage == c || selPage == c->GetParent())
                    {
                        // Is the selection, do nothing.
                    }
                    else
                    {
                        int newIdx = GetMultiDocumentContainerWindow()->GetContainerWindowIndex(c);
                        if (newIdx != -1)
                        {
                            nb->SetSelection(newIdx);
                        }
                    }
                }
            }
        }
    }

    event.Skip();
}

/// Handles an erase background event.
void pxFrame::OnEraseBackground(wxEraseEvent& event)
{
    // Don't paint
}

// Define the behaviour for the frame closing
void pxFrame::OnCloseWindow(wxCloseEvent& event)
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

bool pxFrame::DoCloseWindow()
{
    if (m_frameEventHandler)
        return m_frameEventHandler->DoCloseWindow();
    else
        return false;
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
bool pxFrame::ProcessEvent(wxEvent& event)
{
#if 1
    if (m_frameEventHandler)
        return m_frameEventHandler->DoFrameProcessEvent(event);
    else
#endif
        return wxFrame::ProcessEvent(event);
}

void pxFrame::OnActivate(wxActivateEvent& event)
{
#if 1 // ndef __WXDEBUG__
    if (event.GetActive() && GetContainerWindow() && GetContainerWindow()->GetView() && GetContainerWindow()->IsShownOnScreen())
        GetContainerWindow()->GetView()->SetFocus();
#endif

    if (event.GetActive() && GetContainerWindow() && GetContainerWindow()->GetView() && GetContainerWindow()->GetView()->GetDocument())
    {
        pxGetProjectManager().CheckActiveProjectChange(GetContainerWindow()->GetView()->GetDocument()->GetProject());
    }

    event.Skip();
}

bool pxFrame::IsMainFrame() const
{
    if (m_frameEventHandler)
        return m_frameEventHandler->IsMainFrame();
    else
        return false;
    // return ( this == (pxFrame*) wxTheApp->GetTopWindow() ) ;
}

// Disable this for now since it has bad
// side-effects (docks, but continues to be dragged)
void pxFrame::OnMove(wxMoveEvent& event)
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

    pxFrame* mainFrame = wxDynamicCast(wxTheApp->GetTopWindow(), pxFrame);
    if (!mainFrame)
        return;

    pxMultiDocumentContainerWindow* mainContainerWindow = mainFrame->GetMultiDocumentContainerWindow();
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
        // pxGetProjectManager().Dock(GetView()->GetDocument());
        m_mustDock = true;
    }
    else
        m_mustDock = false;
}

void pxFrame::OnSize(wxSizeEvent& event)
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
            pxGetProjectManager().SetMainWindowRect(GetRect());
        }

        // if (GetContainerWindow())
        {
            LayoutWindows();
        }

#if pxUSE_AUI
        // ResizeToolBar();
#endif
    }
    else if (GetView() && GetView()->GetDocument() && !GetView()->GetDocked())
    {
        if (!IsIconized() && !IsMaximized())
            GetView()->GetDocument()->SetUndockedRect(GetRect());

        event.Skip();
    }
#ifndef __WXUNIVERSAL__
    else
        wxFrame::OnSize(event);
#endif
#if wxCHECK_VERSION(2,9,0) && defined(__WXMAC__)
    // Calls wxOSX implementation to reposition status bars etc.,
    // since it's done in wxFrame::OnSize but we don't want it to also
    // call DoLayout().
    PositionBars();
#endif
    
}

/// Resizes the toolbar to the width of the frame
void pxFrame::ResizeToolBar()
{
#if !pxUSE_FRAME_MANAGED_TOOLBAR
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
void pxFrame::LayoutWindows()
{
    wxSize frameSize = GetClientSize();
    if (pxGetProjectManager().GetTopLevelSplitterWindow())
    {
        pxGetProjectManager().GetTopLevelSplitterWindow()->SetSize(0, 0, frameSize.x, frameSize.y);
    }
    else
    {
        if (pxGetProjectManager().GetSplitterWindow())
        {
            pxGetProjectManager().GetSplitterWindow()->SetSize(0, 0, frameSize.x, frameSize.y);
        }
    }
}

void pxFrame::OnCloseFindDialog(wxFindDialogEvent& WXUNUSED(event))
{
    wxDELETE(m_dlgFindReplace); // wxWin bug??? shouldn't it be enough to put the pointer to NULL?
}

void pxFrame::OnFindReplaceCmd(wxFindDialogEvent& event)
{
    // Note: we use the events client data to prevent going in an end-less
    //       loop when the value searched for is not found in the documents... 
    //       So code using this mechanism can no longer use this data area, 
    //       it shouldn't touch it!

    static bool proc = false;    // Fail save in-case of recursive events... 
                                 // shouldn't happen as we post events
    if (!proc)
    {        
        proc = true;
        if (IsMainFrame())
        {
            bool bShowMsg = false;              
#if 0 // As I don't know the last document I cannot make it work in the other direction...
            if ((event.GetFlags() & wxFR_DOWN) == 0)
            {
                if (pxGetProjectManager().PreviousDocument(GetMultiDocumentContainerWindow()));
                    AddPendingEvent(event);
                else
                    bShowMsg = true;
            }
            else
#endif
            {
                if (pxGetProjectManager().NextDocument(GetMultiDocumentContainerWindow()))
                {
                    pxDocument *pTemptDoc = pxGetProjectManager().GetSelectedDocument();

                    if (event.GetClientData() == pTemptDoc)
                    {
                        bShowMsg = true; // Done!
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
                    pxDocument *pTemptDoc = pxGetProjectManager().GetRootNode();
                    if (pTemptDoc != pxGetProjectManager().GetSelectedDocument())
                    {
                        pxGetProjectManager().DisplayDocument(pTemptDoc, GetMultiDocumentContainerWindow());
                        AddPendingEvent(event);
                    }
                    else
                    {
                        bShowMsg = true; // No need to continue...
                    }
                }                    
            }

            if (bShowMsg)
            {
                wxString foundString = event.GetFindString();
                wxMessageBox(wxString::Format(_("No more matches for \"%s\" found."), foundString.c_str()), 
                             _("Find Text"), wxOK | wxICON_EXCLAMATION, this);
            }
        }
        proc = false;
    }
}

// Override the wxWidgets implementation to use wxStatusBarHelper
// show help text (typically in the statusbar); show is false
// if you are hiding the help, true otherwise
void pxFrame::DoGiveHelp(const wxString& text, bool show)
{
    // Not necessary to use show parameter since text will be empty
    m_statusBarHelper.SetTransientMessage(text);
}

pxView* pxFrame::GetView()
{
	if (GetContainerWindow())
		return GetContainerWindow()->GetView();
	else
		return NULL;
}

void pxFrame::ActivateFindDialog(int flag)
{
    wxDELETE(m_dlgFindReplace); // Force termination of the find or replace dialog.
    m_dlgFindReplace = new wxFindReplaceDialog(this, &(pxGetProjectManager().GetFindReplaceData()),
                                               _("Find"), flag&~wxFR_REPLACEDIALOG);
    m_dlgFindReplace->Show();
}

void pxFrame::ActivateFindReplaceDialog(int flag)
{   
    wxDELETE(m_dlgFindReplace); // Force termination of the find or replace dialog.
    m_dlgFindReplace = new wxFindReplaceDialog(this, &(pxGetProjectManager().GetFindReplaceData()),
                                               _("Replace"), flag|wxFR_REPLACEDIALOG);
    m_dlgFindReplace->Show();
}

/// Get toolbar - AUI-managed or wxFrame-managed as appropriate
wxToolBar* pxFrame::GetFrameToolBar() const
{
#if !pxUSE_FRAME_MANAGED_TOOLBAR
    return m_toolBar;
#else
    return wxFrame::GetToolBar();
#endif
}

/// Set toolbar - AUI-managed or wxFrame-managed as appropriate
void pxFrame::SetFrameToolBar(wxToolBar* toolBar)
{
#if !pxUSE_FRAME_MANAGED_TOOLBAR
    m_toolBar = toolBar;

#ifdef __WXMAC__
    //    m_toolBar->MacInstallNativeToolbar(true);
#endif
    
#else
    wxFrame::SetToolBar(toolBar);
#endif
}

void pxFrame::SetFrameEventHandler(pxFrameEventHandler* handler)
{
    if (m_frameEventHandler && m_frameEventHandler != handler)
        delete m_frameEventHandler;
    m_frameEventHandler = handler;
    if (m_frameEventHandler)
        m_frameEventHandler->SetFrame(this);
}

#if 0 // pxUSE_AUI
/// Allow DnD between panes
void pxFrame::OnAllowNotebookDnD(wxAuiNotebookEvent& evt)
{
    evt.Allow();
}

/// Notebook close
void pxFrame::OnNotebookClose(wxAuiNotebookEvent& evt)
{
    evt.Veto();
}

#endif

/// The frame event handler

IMPLEMENT_CLASS(pxFrameEventHandler, wxEvtHandler)

BEGIN_EVENT_TABLE(pxFrameEventHandler, wxEvtHandler)
    EVT_MENU(wxID_CLOSE, pxFrameEventHandler::OnClose)
    EVT_MENU(wxID_EXIT, pxFrameEventHandler::OnQuit)
    EVT_UPDATE_UI(wxID_EXIT, pxFrameEventHandler::OnUpdateQuit)
    EVT_MENU(pxID_CLOSE_WINDOW, pxFrameEventHandler::OnCloseFrame)
    EVT_UPDATE_UI(pxID_CLOSE_WINDOW, pxFrameEventHandler::OnUpdateCloseFrame)

    EVT_MENU(pxID_DOC_TOGGLE_DOCKED, pxFrameEventHandler::OnDock)
    EVT_MENU(wxID_OPEN, pxFrameEventHandler::OnOpen)
    EVT_MENU(pxID_DOC_ADD_PROJECT, pxFrameEventHandler::OnAdd)
    EVT_MENU(pxID_DOC_CLOSE_ALL, pxFrameEventHandler::OnCloseAll)
    EVT_MENU(wxID_NEW, pxFrameEventHandler::OnNew)
    EVT_MENU(wxID_SAVE, pxFrameEventHandler::OnSave)
    EVT_MENU(wxID_SAVEAS, pxFrameEventHandler::OnSaveAs)
    EVT_MENU(wxID_PRINT, pxFrameEventHandler::OnPrint)
    EVT_MENU(wxID_PREVIEW, pxFrameEventHandler::OnPrintPreview)
    EVT_MENU(wxID_PRINT_SETUP, pxFrameEventHandler::OnPageSetup)
    EVT_MENU(pxID_IMPORT, pxFrameEventHandler::OnImportDocument)
#ifdef __WXMSW__
    EVT_MENU(pxID_EXPLORE, pxFrameEventHandler::OnExplore)
    EVT_UPDATE_UI(pxID_EXPLORE, pxFrameEventHandler::OnUpdateExplore)
#endif
    EVT_MENU(pxID_DOC_LEFT, pxFrameEventHandler::OnPreviousDocument)
    EVT_MENU(pxID_DOC_RIGHT, pxFrameEventHandler::OnNextDocument)
    EVT_MENU(pxID_DOC_DEL, pxFrameEventHandler::OnDeleteDocument)
    EVT_MENU(wxID_COPY, pxFrameEventHandler::OnCopyDocument)
    EVT_MENU(wxID_CUT, pxFrameEventHandler::OnCutDocument)
    EVT_MENU(wxID_PASTE, pxFrameEventHandler::OnPasteDocument)
    EVT_MENU(pxID_DOC_EDIT_TITLE, pxFrameEventHandler::OnEditTitle)
    EVT_MENU(pxID_DOC_PASTE_NEW_NOTE, pxFrameEventHandler::OnPasteNewNote)
    EVT_MENU(pxID_DOC_NEW, pxFrameEventHandler::OnNewDocument)

    // Tools
    EVT_MENU(pxID_CLEANPROJECT, pxFrameEventHandler::OnCleanProject)
    EVT_MENU(pxID_TREE_PASTE_BEFORE, pxFrameEventHandler::OnTreePasteBefore)
    EVT_MENU(pxID_TREE_PASTE_AFTER, pxFrameEventHandler::OnTreePasteAfter)
    EVT_MENU(pxID_TREE_PASTE_AS_CHILD, pxFrameEventHandler::OnTreePasteAsChild)
    EVT_MENU(pxID_TREE_MOVE_UNDER_HERE, pxFrameEventHandler::OnTreeMoveUnderHere)
    EVT_MENU(pxID_TREE_SWAP_PREVIOUS, pxFrameEventHandler::OnTreeSwapPrevious)
    EVT_MENU(pxID_TREE_SWAP_NEXT, pxFrameEventHandler::OnTreeSwapNext)
    EVT_MENU(pxID_TREE_CUT, pxFrameEventHandler::OnTreeCut)
    EVT_MENU(pxID_TREE_COPY, pxFrameEventHandler::OnTreeCopy)
    EVT_MENU(pxID_TREE_RENAME, pxFrameEventHandler::OnTreeRename)
    EVT_MENU(pxID_TREE_CLOSE_PROJECT, pxFrameEventHandler::OnTreeCloseProject)
    EVT_MENU(pxID_TREE_DELETE, pxFrameEventHandler::OnTreeDelete)
    EVT_MENU(pxID_DOCUMENT_PROPERTIES, pxFrameEventHandler::OnDocumentProperties)
    EVT_MENU(pxID_PROJECT_PROPERTIES, pxFrameEventHandler::OnProjectProperties)
    EVT_MENU(pxID_CLOSE_DOCUMENT, pxFrameEventHandler::OnCloseDocument)
    EVT_MENU(pxID_TOGGLE_MULTIDOCUMENT_MODE, pxFrameEventHandler::OnToggleMultiDocumentMode)

    EVT_MENU(pxID_SORT_CHILDREN, pxFrameEventHandler::OnSortChildren)
    EVT_UPDATE_UI(pxID_SORT_CHILDREN, pxFrameEventHandler::OnUpdateSortChildren)

    EVT_MENU(pxID_SORT_CHILDREN_UP, pxFrameEventHandler::OnSortChildrenUp)
    EVT_UPDATE_UI(pxID_SORT_CHILDREN_UP, pxFrameEventHandler::OnUpdateSortChildren)

    EVT_MENU(pxID_SORT_CHILDREN_DOWN, pxFrameEventHandler::OnSortChildrenDown)
    EVT_UPDATE_UI(pxID_SORT_CHILDREN_DOWN, pxFrameEventHandler::OnUpdateSortChildren)

    EVT_UPDATE_UI(pxID_TREE_PASTE_BEFORE, pxFrameEventHandler::OnUpdateTreePasteBefore)
    EVT_UPDATE_UI(pxID_TREE_PASTE_AFTER, pxFrameEventHandler::OnUpdateTreePasteAfter)
    EVT_UPDATE_UI(pxID_TREE_PASTE_AS_CHILD, pxFrameEventHandler::OnUpdateTreePasteAsChild)
    EVT_UPDATE_UI(pxID_TREE_MOVE_UNDER_HERE, pxFrameEventHandler::OnUpdateTreeMoveUnderHere)
    EVT_UPDATE_UI(pxID_TREE_SWAP_PREVIOUS, pxFrameEventHandler::OnUpdateTreeSwapPrevious)
    EVT_UPDATE_UI(pxID_TREE_SWAP_NEXT, pxFrameEventHandler::OnUpdateTreeSwapNext)
    EVT_UPDATE_UI(pxID_TREE_CUT, pxFrameEventHandler::OnUpdateTreeCut)
    EVT_UPDATE_UI(pxID_TREE_COPY, pxFrameEventHandler::OnUpdateTreeCopy)
    EVT_UPDATE_UI(pxID_TREE_RENAME, pxFrameEventHandler::OnUpdateTreeRename)
    EVT_UPDATE_UI(pxID_TREE_DELETE, pxFrameEventHandler::OnUpdateTreeDelete)
    EVT_UPDATE_UI(pxID_DOCUMENT_PROPERTIES, pxFrameEventHandler::OnUpdateDocumentProperties)
    EVT_UPDATE_UI(pxID_PROJECT_PROPERTIES, pxFrameEventHandler::OnUpdateProjectProperties)
    EVT_UPDATE_UI(pxID_CLOSE_DOCUMENT, pxFrameEventHandler::OnUpdateCloseDocument)
    EVT_UPDATE_UI(pxID_TOGGLE_MULTIDOCUMENT_MODE, pxFrameEventHandler::OnUpdateToggleMultiDocumentMode)

    EVT_COMMAND_RANGE(wxID_FILE1, wxID_FILE9, wxEVT_COMMAND_MENU_SELECTED, pxFrameEventHandler::OnRecentFile)

    EVT_UPDATE_UI(pxID_DOC_TOGGLE_DOCKED, pxFrameEventHandler::OnUpdateDock)
    EVT_UPDATE_UI(pxID_DOC_RIGHT, pxFrameEventHandler::OnUpdateNextDocument)
    EVT_UPDATE_UI(pxID_DOC_DEL, pxFrameEventHandler::OnUpdateDeleteDocument)
    EVT_UPDATE_UI(wxID_COPY, pxFrameEventHandler::OnUpdateCopyDocument)
    EVT_UPDATE_UI(wxID_CUT, pxFrameEventHandler::OnUpdateCutDocument)
    EVT_UPDATE_UI(wxID_PASTE, pxFrameEventHandler::OnUpdatePasteDocument)
    EVT_UPDATE_UI(pxID_DOC_EDIT_TITLE, pxFrameEventHandler::OnUpdateEditTitle)
    EVT_UPDATE_UI(wxID_OPEN, pxFrameEventHandler::OnUpdateOpen)
    EVT_UPDATE_UI(pxID_DOC_ADD_PROJECT, pxFrameEventHandler::OnUpdateAdd)
    EVT_UPDATE_UI(wxID_CLOSE, pxFrameEventHandler::OnUpdateClose)
    EVT_UPDATE_UI(pxID_DOC_CLOSE_ALL, pxFrameEventHandler::OnUpdateCloseAll)
    EVT_UPDATE_UI(wxID_NEW, pxFrameEventHandler::OnUpdateNew)
    EVT_UPDATE_UI(wxID_PRINT, pxFrameEventHandler::OnUpdatePrint)
    EVT_UPDATE_UI(wxID_PREVIEW, pxFrameEventHandler::OnUpdatePrintPreview)
    EVT_UPDATE_UI(wxID_PRINT_SETUP, pxFrameEventHandler::OnUpdatePageSetup)
    EVT_UPDATE_UI(wxID_SAVE, pxFrameEventHandler::OnUpdateSave)
    EVT_UPDATE_UI(wxID_SAVEAS, pxFrameEventHandler::OnUpdateSaveAs)
    EVT_UPDATE_UI(wxID_UNDO, pxFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_REDO, pxFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_CUT, pxFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_COPY, pxFrameEventHandler::OnUpdateDisable)
    EVT_UPDATE_UI(wxID_PASTE, pxFrameEventHandler::OnUpdateDisable)
    //EVT_UPDATE_UI(wxID_FIND, pxFrameEventHandler::OnUpdateDisable)
    //EVT_UPDATE_UI(pxID_REPLACE, pxFrameEventHandler::OnUpdateDisable)

    EVT_UPDATE_UI(pxID_DOC_NEW, pxFrameEventHandler::OnUpdateNewDocument)
    EVT_UPDATE_UI(pxID_IMPORT, pxFrameEventHandler::OnUpdateImportDocument)
    EVT_UPDATE_UI(pxID_DOC_LEFT, pxFrameEventHandler::OnUpdatePreviousDocument)
    EVT_UPDATE_UI(pxID_DOC_PASTE_NEW_NOTE, pxFrameEventHandler::OnUpdatePasteNewNote)

    EVT_UPDATE_UI(pxID_CLEANPROJECT, pxFrameEventHandler::OnUpdateCleanProject)

    EVT_MENU(pxID_SEARCH_GO, pxFrameEventHandler::OnSearch)
    EVT_MENU(pxID_SEARCH_FIRST, pxFrameEventHandler::OnSearchFirst)
    EVT_MENU(pxID_SEARCH_NEXT, pxFrameEventHandler::OnSearchNext)
    EVT_MENU(pxID_SEARCH_PREVIOUS, pxFrameEventHandler::OnSearchPrevious)
    EVT_MENU(pxID_SEARCH_LAST, pxFrameEventHandler::OnSearchLast)

    EVT_UPDATE_UI(pxID_SEARCH_GO, pxFrameEventHandler::OnUpdateSearch)
    EVT_UPDATE_UI(pxID_SEARCH_FIRST, pxFrameEventHandler::OnUpdateSearchFirst)
    EVT_UPDATE_UI(pxID_SEARCH_NEXT, pxFrameEventHandler::OnUpdateSearchNext)
    EVT_UPDATE_UI(pxID_SEARCH_PREVIOUS, pxFrameEventHandler::OnUpdateSearchPrevious)
    EVT_UPDATE_UI(pxID_SEARCH_LAST, pxFrameEventHandler::OnUpdateSearchLast)
#if pxUSE_AUI
    EVT_AUINOTEBOOK_ALLOW_DND(wxID_ANY, pxFrameEventHandler::OnAllowNotebookDnD)
    EVT_AUINOTEBOOK_PAGE_CLOSE(wxID_ANY, pxFrameEventHandler::OnNotebookClose)
#endif

    EVT_MENU(pxID_CLOSE_TAB, pxFrameEventHandler::OnCloseTab)
    EVT_MENU(pxID_NEW_TAB, pxFrameEventHandler::OnNewTab)
    EVT_MENU(pxID_CLOSE_OTHER_TABS, pxFrameEventHandler::OnCloseOtherTabs)
    EVT_MENU(pxID_CLOSE_DOCUMENT_ONLY, pxFrameEventHandler::OnCloseDocumentOnly)
    EVT_MENU(pxID_STICKY_TAB, pxFrameEventHandler::OnStickyTab)

    EVT_UPDATE_UI(pxID_CLOSE_TAB, pxFrameEventHandler::OnUpdateCloseTab)
    EVT_UPDATE_UI(pxID_NEW_TAB, pxFrameEventHandler::OnUpdateNewTab)
    EVT_UPDATE_UI(pxID_CLOSE_OTHER_TABS, pxFrameEventHandler::OnUpdateCloseOtherTabs)
    EVT_UPDATE_UI(pxID_CLOSE_DOCUMENT_ONLY, pxFrameEventHandler::OnUpdateCloseDocumentOnly)
    EVT_UPDATE_UI(pxID_STICKY_TAB, pxFrameEventHandler::OnUpdateStickyTab)

    EVT_MENU(pxID_PROJECT_UNDO, pxFrameEventHandler::OnProjectUndo)
    EVT_UPDATE_UI(pxID_PROJECT_UNDO, pxFrameEventHandler::OnUpdateProjectUndo)

    EVT_MENU(pxID_PROJECT_REDO, pxFrameEventHandler::OnProjectRedo)
    EVT_UPDATE_UI(pxID_PROJECT_REDO, pxFrameEventHandler::OnUpdateProjectRedo)

END_EVENT_TABLE()

/// Initialisation
void pxFrameEventHandler::Init()
{
    m_frame = NULL;
    m_multiDocumentContainerWindow = NULL;
    m_isMainFrame = false;
}

pxFrameEventHandler::~pxFrameEventHandler()
{
}

pxContainerWindow* pxFrameEventHandler::GetContainerWindow()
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
bool pxFrameEventHandler::DoCloseWindow()
{
    if (IsMainFrame())
    {
        pxGetProjectManager().SaveProjects(); // Save list of filenames before they disappear

        pxModuleList::Node *node;
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnCloseMainWindow())
                return false;
        }

        if (!pxGetProjectManager().Close(false))
            return false;

#if pxUSE_AUI
        pxGetProjectManager().GetAuiManager().UnInit();
#endif

        // Record the size before hiding - on Mac at least, hiding the frame affects the size.
        if (!m_frame->IsIconized() && !m_frame->IsMaximized())
        {
            if (m_frame->IsShown())
                pxGetProjectManager().SetMainWindowRect(m_frame->GetRect());
        }

        // Hide the frame while it's closing
        m_frame->Show(false);

        // Make sure views are really cleared including for the root node
        pxGetProjectManager().ClearAllViews();
        pxGetProjectManager().GetNavigator()->DeleteAllItems();

        if (m_frame->IsMaximized())
            pxGetProjectManager().SetMainWindowStatus(pxSHOW_STATUS_MAXIMIZED) ;
        else if (m_frame->IsIconized())
            pxGetProjectManager().SetMainWindowStatus(pxSHOW_STATUS_MINIMIZED) ;
        else
            pxGetProjectManager().SetMainWindowStatus(pxSHOW_STATUS_NORMAL) ;

#if !pxUSE_AUI
        if (pxGetProjectManager().GetSplitterWindow()->IsSplit())
            pxGetProjectManager().SetProjectWorkspaceSplitterSize(pxGetProjectManager().GetSplitterWindow()->GetSashPosition());

        if (pxGetProjectManager().GetTopLevelSplitterWindow() && pxGetProjectManager().GetTopLevelSplitterWindow()->IsSplit())
            pxGetProjectManager().SetTopLevelSplitterSize(pxGetProjectManager().GetTopLevelSplitterWindow()->GetSashPosition());
#endif

        return true;
    }
    else
    {
        // This will implicitly close the frame
        pxView* view = GetView();
        // Dock the window if we're currently viewing it in the tree, so
        // we immediately see it in the main window.
        if (view && pxGetProjectManager().GetSelectedDocument() == view->GetDocument())
        {
            pxGetProjectManager().Dock(view->GetDocument());
        }
        else // Otherwise, undisplay it but don't redisplay it docked or we'll
            // knock out the currently displayed document.
            return pxGetProjectManager().UndisplayDocument(view->GetDocument(), GetMultiDocumentContainerWindow());
        return true;
    }
}

/// Do the processing in the base class of the frame.
/// Override if the frame is not derived directly from wxFrame.
bool pxFrameEventHandler::DoProcessFrameBaseEvent(wxEvent& event)
{
    if (ProcessEvent(event))
        return true;

    return m_frame->CallBaseProcessEvent(event);
}

/// Do the specific processing, e.g. modules, view.
/// Override to replace this, for example if you want to
/// forward events to a different kind of view, notebook tab, etc.
bool pxFrameEventHandler::DoPriorityProcessing(wxEvent& event)
{
    // Try the current view
    pxContainerWindow* container = GetContainerWindow();
    if (container && container->GetView() &&
        container->GetView()->ProcessEvent(event))
    {
        return true;
    }
    
    // Next try all the modules
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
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
wxWindow* pxFindFocusDescendant(wxWindow* ancestor)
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
bool pxFrameEventHandler::DoFrameProcessEvent(wxEvent& event)
{
    if (pxProjectManager::GetProcessEventStyle() == pxEVENT_PROCESSEVENT_OLD)
    {
        // Old event processing

        if (event.IsCommandEvent() && !event.IsKindOf(CLASSINFO(wxChildFocusEvent)))
        {
            // Problem: we can get infinite recursion because the events
            // climb back up to this frame, and repeat.
            // Assume that command events don't cause another command event
            // to be called, so we can rely on inCommand not being overwritten
            
            static bool inCommand = false;
            
            if (!inCommand)
            {
                inCommand = true;
                
                wxWindow* focusWin = wxFindFocusDescendant(m_frame);

                if (focusWin &&
#if wxCHECK_VERSION(2,9,0)
                    focusWin->ProcessWindowEvent(event)
#else
                    focusWin->ProcessEvent(event)
#endif
                    )
                {
                    inCommand = false;
                    return true;
                }
                
                inCommand = false;
            }
            
            // Try the current view
            if (GetContainerWindow() && GetContainerWindow()->GetView() &&
                GetContainerWindow()->GetView()->ProcessEvent(event))
                return true;
            
            // Next try all the modules
            pxModuleList::Node *node;
            for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
            {
                if (node->GetData()->ProcessEvent(event))
                    return true;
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
            
            //static bool inCommand = false;
            // static wxEvent* s_command = NULL;

            static pxEventRecursionHelper s_recursionHelper;

#ifdef __WXDEBUG__
            if (event.IsCommandEvent() && event.GetEventType() != wxEVT_UPDATE_UI && event.GetId() == wxID_UNDO)
            {
                // To allow setting a breakpoint
                int i = 0;
                i ++;
            }
            if (event.IsCommandEvent() && event.GetEventType() == wxEVT_UPDATE_UI && event.GetId() == wxID_UNDO)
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
                
                wxWindow* focusWin = pxFindFocusDescendant(m_frame);
#ifdef __WXDEBUG__
                if (event.IsCommandEvent() && eventType != wxEVT_UPDATE_UI && eventId == wxID_UNDO)
                {
                    // To allow setting a breakpoint
                    int i = 0;
                    i ++;
                }
                if (event.IsCommandEvent() && event.GetEventType() == wxEVT_UPDATE_UI && event.GetId() == wxID_UNDO)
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

                    return true;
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
                return false;
            }
        }
        
        return DoProcessFrameBaseEvent(event);
    }
}

bool pxFrameEventHandler::IsMainFrame() const
{
    return ( m_isMainFrame || (m_frame == (wxFrame*) wxTheApp->GetTopWindow()) ) ;
}

void pxFrameEventHandler::OnClose(wxCommandEvent& event)
{
    if (IsMainFrame())
    {
        // TODO: is this the same thing as below?
        pxGetProjectManager().CloseProject();
    }
    else
        m_frame->Close();
        //GetView()->GetDocument()->GetProject()->Close();
}

// Tree editing
void pxFrameEventHandler::OnTreePasteBefore(wxCommandEvent& event)
{
    pxGetProjectManager().TreePasteBefore();
}

void pxFrameEventHandler::OnTreePasteAfter(wxCommandEvent& event)
{
    pxGetProjectManager().TreePasteAfter();
}

void pxFrameEventHandler::OnTreePasteAsChild(wxCommandEvent& event)
{
    pxGetProjectManager().TreePasteAsChild();
}

void pxFrameEventHandler::OnTreeMoveUnderHere(wxCommandEvent& event)
{
    pxGetProjectManager().TreeMoveUnderHere();
}

void pxFrameEventHandler::OnTreeSwapPrevious(wxCommandEvent& event)
{
    pxGetProjectManager().TreeSwapPrevious();
}

void pxFrameEventHandler::OnTreeSwapNext(wxCommandEvent& event)
{
    pxGetProjectManager().TreeSwapNext();
}

void pxFrameEventHandler::OnTreeCut(wxCommandEvent& event)
{
    pxGetProjectManager().TreeCut();
}

void pxFrameEventHandler::OnTreeCopy(wxCommandEvent& event)
{
    pxGetProjectManager().TreeCopy();
}

void pxFrameEventHandler::OnTreeRename(wxCommandEvent& event)
{
    pxGetProjectManager().TreeRename();
}

void pxFrameEventHandler::OnTreeCloseProject(wxCommandEvent& event)
{
    pxGetProjectManager().TreeCloseProject();
}

void pxFrameEventHandler::OnTreeDelete(wxCommandEvent& event)
{
    pxGetProjectManager().TreeDelete();
}

void pxFrameEventHandler::OnDocumentProperties(wxCommandEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetContextOrSelectedDocument();
    if (doc && doc->CanShowProperties())
    {
        if (!doc->GetView())
            pxGetProjectManager().ShowDocument(doc, true);
        if (doc->GetView())
            doc->GetView()->ShowProperties(m_frame);
    }
}

#ifdef __WXMSW__
void pxFrameEventHandler::OnExplore(wxCommandEvent& event)
{
    pxGetProjectManager().Explore();
}

void pxFrameEventHandler::OnUpdateExplore(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().CanExplore());
}
#endif

void pxFrameEventHandler::OnProjectProperties(wxCommandEvent& event)
{
    pxGetProjectManager().ViewProjectProperties(m_frame);
}

void pxFrameEventHandler::OnUpdateProjectProperties(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().CanViewProjectProperties());
}

void pxFrameEventHandler::OnUpdateTreePasteBefore(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanPasteBefore() );
}

void pxFrameEventHandler::OnUpdateTreePasteAfter(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanPasteAfter() );
}

void pxFrameEventHandler::OnUpdateTreePasteAsChild(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanPasteAsChild() );
}

void pxFrameEventHandler::OnUpdateTreeMoveUnderHere(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanMoveUnderHere() );
}

void pxFrameEventHandler::OnUpdateTreeSwapPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanSwapPrevious() );
}

void pxFrameEventHandler::OnUpdateTreeSwapNext(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanSwapNext() );
}

void pxFrameEventHandler::OnUpdateTreeCut(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanCut() );
}

void pxFrameEventHandler::OnUpdateTreeDelete(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanDelete() );
}

void pxFrameEventHandler::OnUpdateTreeCopy(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanCopy() );
}

void pxFrameEventHandler::OnUpdateTreeRename(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().TreeCanRename() );
}

void pxFrameEventHandler::OnUpdateDocumentProperties(wxUpdateUIEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetContextOrSelectedDocument();
    event.Enable (doc && doc->CanShowProperties() ) ;
}


// File history
void pxFrameEventHandler::OnRecentFile(wxCommandEvent& event)
{
#if wxCHECK_VERSION(2,8,0)
    wxString filename = pxGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - pxGetProjectManager().GetFileHistory().GetBaseId());
#else
    wxString filename = pxGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - wxID_FILE1);
#endif

    pxGetProjectManager().Open(filename, true);
}

void pxFrameEventHandler::OnQuit(wxCommandEvent& event)
{
    wxTheApp->GetTopWindow()->Close(false);
}

void pxFrameEventHandler::OnUpdateQuit(wxUpdateUIEvent& event)
{
#ifndef __WXMAC__
    event.Enable(true);
#endif
}

void pxFrameEventHandler::OnCloseFrame(wxCommandEvent& event)
{
    m_frame->Close(false);
}

void pxFrameEventHandler::OnUpdateCloseFrame(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void pxFrameEventHandler::OnDock(wxCommandEvent& event)
{
    pxView* view = GetView();

    if (view)
    {
        if (!pxGetProjectManager().CanToggleDocking(view))
            return;

        if (view->GetDocked())
            pxGetProjectManager().Undock(view->GetDocument());
        else
            pxGetProjectManager().Dock(view->GetDocument());
    }
}

void pxFrameEventHandler::OnNew(wxCommandEvent& event)
{
    pxGetProjectManager().New(false);
}

void pxFrameEventHandler::OnOpen(wxCommandEvent& event)
{
    pxGetProjectManager().Open();
}

void pxFrameEventHandler::OnAdd(wxCommandEvent& event)
{
    pxGetProjectManager().Open(false);
}

void pxFrameEventHandler::OnSave(wxCommandEvent& event)
{
    pxGetProjectManager().Save(true);
}

void pxFrameEventHandler::OnSaveAs(wxCommandEvent& event)
{
    pxGetProjectManager().SaveAs();
}

void pxFrameEventHandler::OnCloseAll(wxCommandEvent& event)
{
    pxGetProjectManager().Close();
}

void pxFrameEventHandler::OnPrint(wxCommandEvent& event)
{
    pxGetProjectManager().Print();
}

void pxFrameEventHandler::OnPrintPreview(wxCommandEvent& event)
{
    pxGetProjectManager().PrintPreview();
}

void pxFrameEventHandler::OnPageSetup(wxCommandEvent& event)
{
    pxGetProjectManager().PageSetup();
}

// Document commands
void pxFrameEventHandler::OnImportDocument(wxCommandEvent& event)
{
    // Import a file into the current document
    if (pxGetProjectManager().CanImport())
        pxGetProjectManager().Import(m_frame);
}

void pxFrameEventHandler::OnEditTitle(wxCommandEvent& event)
{
    pxGetProjectManager().EditTitle(GetMultiDocumentContainerWindow());
}

void pxFrameEventHandler::OnPreviousDocument(wxCommandEvent& event)
{
    pxGetProjectManager().PreviousDocument(GetMultiDocumentContainerWindow());
}

void pxFrameEventHandler::OnNextDocument(wxCommandEvent& event)
{
    pxGetProjectManager().NextDocument(GetMultiDocumentContainerWindow());
}

void pxFrameEventHandler::OnDeleteDocument(wxCommandEvent& event)
{
    pxDocument* doc = NULL;
    if (pxGetProjectManager().GetContextDocument())
    {
        doc = pxGetProjectManager().GetContextDocument();
    }
    else
    {
        if (!GetContainerWindow())
            return;

        doc = GetContainerWindow()->GetView()->GetDocument();
    }

    if (doc && pxGetProjectManager().CanDeleteNote(doc))
    {
        bool prompt = true;
        if (pxGetProjectManager().HasConfigEntry(wxT("Prompts/DeleteDocument")))
            prompt = pxGetProjectManager().GetConfigValueBool(wxT("Prompts/DeleteDocument"));

        if (prompt)
        {
            wxString msg;
            wxString name(doc->GetName());
            msg.Printf(_("Are you sure you wish to delete %s?"), name.c_str());
            if (wxMessageBox(msg, _("Delete Document"), wxYES_NO|wxICON_QUESTION) == wxNO)
                return;
        }
        pxGetProjectManager().DeleteNote(doc);
    }
}

void pxFrameEventHandler::OnCutDocument(wxCommandEvent& event)
{
	if (!GetContainerWindow())
		return;

    pxDocument* doc = GetContainerWindow()->GetView()->GetDocument();

    if (doc && pxGetProjectManager().CanCutNote(doc))
    {
        bool prompt = true;
        if (pxGetProjectManager().HasConfigEntry(wxT("Prompts/DeleteDocument")))
            prompt = pxGetProjectManager().GetConfigValueBool(wxT("Prompts/DeleteDocument"));

        if (prompt)
        {
            wxString msg;
            wxString name(doc->GetName());
            msg.Printf(_("Are you sure you wish to delete %s?"), name.c_str());
            if (wxMessageBox(msg, _("Delete Document"), wxYES_NO|wxICON_QUESTION) == wxNO)
                return;
        }
        pxGetProjectManager().CutNote(doc);
    }
}

void pxFrameEventHandler::OnCopyDocument(wxCommandEvent& event)
{
	if (!GetContainerWindow())
		return;

    pxDocument* doc = GetContainerWindow()->GetView()->GetDocument();

    if (doc && pxGetProjectManager().CanCopyNote(doc))
    {
        pxGetProjectManager().CopyNote(doc);
    }
}

void pxFrameEventHandler::OnPasteDocument(wxCommandEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetSelectedDocument();
    pxDocument* clipboard = pxGetProjectManager().GetTreeClipboard();
    if (clipboard && doc)
    {
        if (clipboard->CanPaste(doc, NULL))
            pxGetProjectManager().PasteNote(doc, NULL);
        else if (clipboard->CanPaste(doc->GetParent(), doc))
            pxGetProjectManager().PasteNote(doc->GetParent(), doc);
    }
}

void pxFrameEventHandler::OnUpdateCopyDocument(wxUpdateUIEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCopy() );
}

void pxFrameEventHandler::OnUpdateCutDocument(wxUpdateUIEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCut() );
}

void pxFrameEventHandler::OnUpdatePasteDocument(wxUpdateUIEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetSelectedDocument();
    pxDocument* clipboard = pxGetProjectManager().GetTreeClipboard();
    event.Enable( (doc != NULL)  && (clipboard != NULL) &&
                    (clipboard->CanPaste(doc, NULL) || (doc->GetParent() && clipboard->CanPaste(doc->GetParent(), doc))) );
}

void pxFrameEventHandler::OnNewDocument(wxCommandEvent& event)
{
    pxDocument* doc = pxGetProjectManager().GetSelectedDocument();
    if (doc && doc->GetProject())
        pxGetProjectManager().NewDocument(m_frame, GetMultiDocumentContainerWindow(), doc->GetProject());
}

// Clean up current project (remove old files not in the index)
void pxFrameEventHandler::OnCleanProject(wxCommandEvent& event)
{
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    if (project)
        project->Clean();
}

void pxFrameEventHandler::OnPasteNewNote(wxCommandEvent& event)
{
    pxGetProjectManager().PasteNewNote(GetMultiDocumentContainerWindow());
}

void pxFrameEventHandler::OnCloseDocument(wxCommandEvent& event)
{
    pxContainerWindow* currentContainer = GetMultiDocumentContainerWindow()->GetCurrentContainer();
    if (currentContainer)
    {
        pxView* view = currentContainer->GetView();
        if (view)
        {
            if (!view->OnCloseContainer())
                return;

            pxDocument* doc = view->GetDocument();
            if (doc)
            {
                pxGetProjectManager().UndisplayDocument(doc, GetMultiDocumentContainerWindow(), pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
            }
        }
    }
}

void pxFrameEventHandler::OnToggleMultiDocumentMode(wxCommandEvent& event)
{
    pxGetProjectManager().SetMultiDocumentMode(!pxGetProjectManager().GetMultiDocumentMode());
}

void pxFrameEventHandler::OnUpdateToggleMultiDocumentMode(wxUpdateUIEvent& event)
{
    event.Check(pxGetProjectManager().GetMultiDocumentMode());
}

void pxFrameEventHandler::OnUpdateDock(wxUpdateUIEvent& event)
{
    pxView* view = GetView();

    event.Enable( (view != NULL) && pxGetProjectManager().CanToggleDocking(view) );
    if (view)
    {
        if (view->GetDocked())
            event.SetText(_("Undoc&k\tShift+Ctrl+Enter"));
        else
            event.SetText(_("Doc&k\tShift+Ctrl+Enter"));
    }
}

void pxFrameEventHandler::OnUpdatePreviousDocument(wxUpdateUIEvent& event)
{
    if (GetFrame() && !GetFrame()->IsMainFrame())
    {
        event.Enable(false);
        return;
    }

    pxView* view = GetView();
    if (view)
    {
        pxDocument* doc = view->GetDocument();
        if (doc)
        {
            pxDocument* prevDoc = pxGetProjectManager().FindPreviousDocument(doc);
            event.Enable( (prevDoc != (pxDocument*) NULL) );
            return;
        }
    }
    event.Enable(false);
}

void pxFrameEventHandler::OnUpdateNextDocument(wxUpdateUIEvent& event)
{
    if (GetFrame() && !GetFrame()->IsMainFrame())
    {
        event.Enable(false);
        return;
    }

    pxView* view = GetView();
    if (view)
    {
        pxDocument* doc = view->GetDocument();
        if (doc)
        {
            pxDocument* nextDoc = pxGetProjectManager().FindNextDocument(doc);
            event.Enable( (nextDoc != (pxDocument*) NULL) );
            return;
        }
    }
    event.Enable(false);
}

void pxFrameEventHandler::OnUpdateDeleteDocument(wxUpdateUIEvent& event)
{
    pxDocument* doc = NULL;
    if (pxGetProjectManager().GetContextDocument())
    {
        doc = pxGetProjectManager().GetContextDocument();
    }
    else
    {
        pxView* view = GetView();
        if (view)
        {
            doc = view->GetDocument();
        }
    }

    if (doc && pxGetProjectManager().CanCutNote(doc))
        event.Enable( true );
    else
        event.Enable( false );
}

void pxFrameEventHandler::OnUpdateEditTitle(wxUpdateUIEvent& event)
{
    pxView* view = GetView();
    if (view)
    {
        pxDocument* doc = view->GetDocument();
        event.Enable( (doc && (!doc->GetProject() || !doc->GetProject()->IsReadOnly()) && !doc->IsKindOf(CLASSINFO(pxRootDocument)) && !doc->GetLocked() && !(doc->GetTitleMode() & pxTITLE_MODE_READONLY) ) );
    }
    else
        event.Enable( false );
}

void pxFrameEventHandler::OnUpdateImportDocument(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanImport() );
}

// General handler for disabling items
void pxFrameEventHandler::OnUpdateDisable(wxUpdateUIEvent& event)
{
    event.Enable(false);
}

void pxFrameEventHandler::OnUpdateOpen(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void pxFrameEventHandler::OnUpdateAdd(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void pxFrameEventHandler::OnUpdateSave(wxUpdateUIEvent& event)
{
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL && project->IsModified());
    //event.Enable(pxGetProjectManager().GetProjects().GetCount() > 0);
}

void pxFrameEventHandler::OnUpdateSaveAs(wxUpdateUIEvent& event)
{
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL);
    //event.Enable(pxGetProjectManager().GetProjects().GetCount() > 0);
}

void pxFrameEventHandler::OnUpdateClose(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().GetProjects().GetCount() > 0);
}

void pxFrameEventHandler::OnUpdateCloseAll(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().GetProjects().GetCount() > 0);
}

void pxFrameEventHandler::OnUpdatePrint(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().CanPrint());
}

void pxFrameEventHandler::OnUpdatePrintPreview(wxUpdateUIEvent& event)
{
    event.Enable(pxGetProjectManager().CanPrint());
}

void pxFrameEventHandler::OnUpdatePageSetup(wxUpdateUIEvent& event)
{
    event.Enable( true );
}

// Project-related updates
void pxFrameEventHandler::OnUpdateNew(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void pxFrameEventHandler::OnUpdatePasteNewNote(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanPasteNewNote(NULL) );
}

// Document-related updates
void pxFrameEventHandler::OnUpdateNewDocument(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanCreateNewDocument() );
}

void pxFrameEventHandler::OnUpdateCleanProject(wxUpdateUIEvent& event)
{
    event.Enable((pxGetProjectManager().GetSelectedProject() != NULL));
}

void pxFrameEventHandler::OnUpdateCloseDocument(wxUpdateUIEvent& event)
{
    pxContainerWindow* currentContainer = GetMultiDocumentContainerWindow()->GetCurrentContainer();
    event.Enable( currentContainer != NULL && currentContainer->GetView() &&
        GetMultiDocumentContainerWindow()->GetMultipleDocumentMode() && pxGetProjectManager().GetSelectedDocument());
        
        //(!currentContainer->GetView()->GetDocument()->IsKindOf(CLASSINFO(pxRootDocument))));
}


pxView* pxFrameEventHandler::GetView()
{
	if (GetContainerWindow())
		return GetContainerWindow()->GetView();
	else
		return NULL;
}

void pxFrameEventHandler::OnSearch(wxCommandEvent& event)
{
    // TODO: show the search tab
}

void pxFrameEventHandler::OnSearchFirst(wxCommandEvent& event)
{
    pxGetProjectManager().SearchFirst();
}

void pxFrameEventHandler::OnSearchLast(wxCommandEvent& event)
{
    pxGetProjectManager().SearchLast();
}

void pxFrameEventHandler::OnSearchPrevious(wxCommandEvent& event)
{
    pxGetProjectManager().SearchPrevious();
}

void pxFrameEventHandler::OnSearchNext(wxCommandEvent& event)
{
    pxGetProjectManager().SearchNext();
}

void pxFrameEventHandler::OnUpdateSearch(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearch() );
}

void pxFrameEventHandler::OnUpdateSearchFirst(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchFirst() );
}

void pxFrameEventHandler::OnUpdateSearchLast(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchLast() );
}

void pxFrameEventHandler::OnUpdateSearchPrevious(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchPrevious() );
}

void pxFrameEventHandler::OnUpdateSearchNext(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSearchNext() );
}

/// Sorts children
void pxFrameEventHandler::OnSortChildren(wxCommandEvent& WXUNUSED(event))
{
    if (!GetFrame())
        return;

    wxMenu* menu = new wxMenu;
    menu->Append(pxID_SORT_CHILDREN_UP, _("Normal"));
    menu->Append(pxID_SORT_CHILDREN_DOWN, _("Reverse"));
    GetFrame()->PopupMenu(menu);
    delete menu;
}

void pxFrameEventHandler::OnSortChildrenUp(wxCommandEvent& event)
{
    pxGetProjectManager().SortChildren(true);
}

void pxFrameEventHandler::OnSortChildrenDown(wxCommandEvent& event)
{
    pxGetProjectManager().SortChildren(false);
}

void pxFrameEventHandler::OnUpdateSortChildren(wxUpdateUIEvent& event)
{
    event.Enable( pxGetProjectManager().CanSortChildren() );
}

void pxFrameEventHandler::OnCloseTab(wxCommandEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        GetMultiDocumentContainerWindow()->CloseTab();
}

void pxFrameEventHandler::OnNewTab(wxCommandEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        GetMultiDocumentContainerWindow()->CreateNewTab();
}

void pxFrameEventHandler::OnCloseOtherTabs(wxCommandEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        GetMultiDocumentContainerWindow()->CloseOtherTabs();
}

void pxFrameEventHandler::OnCloseDocumentOnly(wxCommandEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        GetMultiDocumentContainerWindow()->CloseDocumentOnly();
}

void pxFrameEventHandler::OnUpdateCloseTab(wxUpdateUIEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        event.Enable(GetMultiDocumentContainerWindow()->CanCloseTab());
    else
        event.Enable(false);
}

void pxFrameEventHandler::OnUpdateNewTab(wxUpdateUIEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        event.Enable(GetMultiDocumentContainerWindow()->CanCreateNewTab());
    else
        event.Enable(false);
}

void pxFrameEventHandler::OnUpdateCloseOtherTabs(wxUpdateUIEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        event.Enable(GetMultiDocumentContainerWindow()->CanCloseOtherTabs());
    else
        event.Enable(false);
}

void pxFrameEventHandler::OnUpdateCloseDocumentOnly(wxUpdateUIEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        event.Enable(GetMultiDocumentContainerWindow()->CanCloseDocumentOnly());
    else
        event.Enable(false);
}

void pxFrameEventHandler::OnStickyTab(wxCommandEvent& event)
{
    if (GetMultiDocumentContainerWindow())
        GetMultiDocumentContainerWindow()->StickyTab();
}

void pxFrameEventHandler::OnUpdateStickyTab(wxUpdateUIEvent& event)
{
    if (GetMultiDocumentContainerWindow())
    {
        event.Check(GetMultiDocumentContainerWindow()->IsStickyTab());
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
        event.Check(false);
    }
}

void pxFrameEventHandler::OnProjectUndo(wxCommandEvent& event)
{
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    if (project && project->GetCommandProcessor() && project->GetCommandProcessor()->CanUndo())
        project->GetCommandProcessor()->Undo();
}

void pxFrameEventHandler::OnUpdateProjectUndo(wxUpdateUIEvent& event)
{
    // Don't set text at present because we don't want to include accelerators for 'real' Undo.
    // Consider adding extra API for getting appropriate menu text.
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL && project->GetCommandProcessor() && project->GetCommandProcessor()->CanUndo());
}

void pxFrameEventHandler::OnProjectRedo(wxCommandEvent& event)
{
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    if (project && project->GetCommandProcessor() && project->GetCommandProcessor()->CanRedo())
        project->GetCommandProcessor()->Redo();
}

void pxFrameEventHandler::OnUpdateProjectRedo(wxUpdateUIEvent& event)
{
    // Don't set text at present because we don't want to include accelerators for 'real' Undo.
    // Consider adding extra API for getting appropriate menu text.
    pxProject* project = pxGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL && project->GetCommandProcessor() && project->GetCommandProcessor()->CanRedo());
}

#if pxUSE_AUI
/// Allow DnD between panes
void pxFrameEventHandler::OnAllowNotebookDnD(wxAuiNotebookEvent& evt)
{
    evt.Allow();
}

/// Notebook close
void pxFrameEventHandler::OnNotebookClose(wxAuiNotebookEvent& evt)
{
    evt.Veto();
}

#endif


/*!
 * A class that stores event information to prevent recursion
 */

pxEventRecursionInfoArray pxEventRecursionHelper::m_infos;

bool pxEventRecursionHelper::HasEventInfo(wxWindowID id, int eventId)
{
    size_t i;
    for (i = 0; i < m_infos.GetCount(); i++)
    {
        if (m_infos[i].m_id == id && m_infos[i].m_eventId == eventId)
            return true;
    }
    return false;
}

void pxEventRecursionHelper::RemoveEventInfo(wxWindowID id, int eventId)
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

