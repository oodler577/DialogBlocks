/////////////////////////////////////////////////////////////////////////////
// Name:        pmprojman.cpp
// Purpose:     Project management classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmprojman.cpp,v 1.45 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/tokenzr.h"
#include "wx/config.h"
#include "wx/file.h"
#include "wx/wfstream.h"
#include "wx/variant.h"
#include "wx/notebook.h"
#include "wx/sysopt.h"
#include "wx/display.h"

#include "uiutils/uitheme.h"
#include "fileutils/fileutils.h"

#include "guide/pmprojman.h"

#include "guide/pmtreectrl.h"
#include "guide/pmreportctrl.h"
#include "guide/pmsplitwin.h"
#include "guide/pmtextnote.h"
#include "guide/pmfolder.h"
#include "guide/pmcontain.h"
#include "guide/pmroot.h"
#include "guide/pmframe.h"
#include "guide/pmproject.h"
#include "guide/pmdoctemplate.h"
#include "guide/pmutils.h"
#include "guide/pmdialogs.h"
#include "guide/pmmodule.h"

#ifdef __WXMSW__
#include <windows.h>
#include <wininet.h>
#endif

/*
 * pmProjectManager: manages projects. There is one project loaded at a time,
 * and one filename associated with a project (though in theory some tools may decide
 * to write separate files for certain data).
 */

IMPLEMENT_DYNAMIC_CLASS(pmProjectManager, wxObject)
IMPLEMENT_CLASS(pmSearchData, wxObject)

pmProjectManager* pmProjectManager::sm_projectManager = NULL;

int pmProjectManager::sm_processEventStyle = pmEVENT_PROCESSEVENT_NEW;

pmProjectManager::pmProjectManager(): m_imageList(16, 16), m_imageListMapping(wxKEY_STRING)

{
    m_uiTheme = NULL;
    m_useSeparateDataFolder = FALSE;
    m_projectCounter = 1;
    sm_projectManager = this;
    m_rootNode = CreateRootNode();
    m_rootView = (pmView*) NULL;
    m_searchPosition = (wxObjectList::compatibility_iterator) NULL;
    m_treeClipboard = (pmDocument*) NULL;
    m_clipboardProject = (pmProject*) NULL;
    m_titleStyle = pmTITLE_STYLE_SHADOW|pmTITLE_STYLE_CENTRE|pmTITLE_STYLE_BORDERS|pmTITLE_STYLE_BOLD;

    m_treeCtrl = NULL;
    m_listCtrl = NULL;
    m_splitterWindow = NULL;
    m_topLevelSplitterWindow = NULL;
    m_outputWindow = NULL;
    m_welcomeWindow = NULL;
    m_workspaceWindow = NULL;
    m_htmlPrinting = NULL;

    m_multiDocumentMode = TRUE;

    // Persistent settings
    m_mainWindowStatus = pmSHOW_STATUS_NORMAL;

    //  By default, get the initial size from the display size.
    m_initialMainWindowRect = wxRect(-1, -1, -1, -1);

    m_mainWindowRect = m_initialMainWindowRect;
    m_projectWorkspaceSplitterSize = 200;
    m_topLevelSplitterSize = 300;

    m_config = NULL;
    m_deleteConfig = TRUE;
    m_useFilenameAsTitle = FALSE;

    m_documentTitleColour = wxColour(140, 172, 179); // blue-grey
    m_createClientAreaNotebook = FALSE;

    m_previewSize = wxSize(128, 128);

    m_ioMethod = pmFILE_IO_ASCII;

    m_pasteInDrag = false;
    m_mainFrame = NULL;

    m_dockingAllowed = true;

    m_autoSetFrameTitle = true;

    m_exportFlags = 0;

#if pmUSE_AUI // && defined(__WXMAC__)
    m_auiFrameManager.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
#endif
}

pmProjectManager::~pmProjectManager()
{
    ClearSearchResults();
    ClearAllViews();

    // Clipboard should have been emptied by virtue of closing a project
    wxASSERT_MSG( (m_treeClipboard == (pmDocument*) NULL), _T("Clipboard should be empty in ~pmProjectManager()") );

//    ClearClipboard();

    delete m_rootNode;

    ClearTemplates();

    if (m_deleteConfig)
    {
        delete m_config;
        m_config = NULL;
    }
}

// Initialize the project manager, before any UI
// has been created.
bool pmProjectManager::Initialize(const wxString& appDir)
{
    m_appDir = appDir;

    pmModule::RegisterModules();
    pmModule::InitializeModules();    
    
    return TRUE;
}

// Set the optionally-themed dock art for the frame manager
void pmProjectManager::SetDockArt()
{
#if pmUSE_AUI
    if (GetUITheme() && GetUITheme()->IsEnabled())
    {
        m_auiFrameManager.SetArtProvider(GetUITheme()->GetAuiDockArt());
    }
#endif    
}

void pmProjectManager::Cleanup()
{
    pmModule::CleanUpModules();

    if (GetConfig())
        GetConfig()->Flush();
}

/// Returns the main frame, as set by the app, otherwise the top level window
wxFrame* pmProjectManager::GetMainFrame()  const
{
    if (m_mainFrame)
        return m_mainFrame;
    else
        return wxDynamicCast(wxTheApp->GetTopWindow(), wxFrame);
}


/// Create the main UI elements for the main frame, excluding
/// menubar, statusbar.
bool pmProjectManager::CreateMainFrameElements(pmFrame* parent, int uiStyle)
{
#if pmUSE_AUI
    GetAuiManager().SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
    GetAuiManager().SetManagedWindow(parent);
#endif

    parent->GetFrameEventHandler().SetMainFrame(true);

    if (uiStyle & pmUI_CLIENT_AREA_NOTEBOOK)
        m_createClientAreaNotebook = TRUE;

    wxWindow* topParentWindow = NULL;

#if pmUSE_AUI
    topParentWindow = parent;
#endif

    CreateMenuBar(parent, FALSE);
    CreateToolBar(parent, FALSE);

#if !pmUSE_FRAME_MANAGED_TOOLBAR
    wxToolBar* toolBar = parent->GetFrameToolBar();
    GetAuiManager().AddPane(toolBar, wxAuiPaneInfo().ToolbarPane().Name(wxT("Main Toolbar")).Gripper(false).Caption(wxT("Main Toolbar")).
                  Top().PaneBorder(false).CaptionVisible(false).Dockable(false).Fixed());
#endif

    if (uiStyle & pmUI_OUTPUT_WINDOW)
    {
#if !pmUSE_AUI
        // The top-level, main window/output splitter window
        m_topLevelSplitterWindow = new pmSplitterWindow(parent, -1, wxDefaultPosition, wxSize(600, 600),
            //        wxSP_3DSASH|wxSP_3DBORDER|wxCLIP_CHILDREN|wxNO_FULL_REPAINT_ON_RESIZE);
            wxCLIP_CHILDREN|wxSP_3DSASH /* |wxSP_3DBORDER */
#if 1 // def __WXMAC__
            |wxSP_LIVE_UPDATE
#endif
#if wxCHECK_VERSION(2,5,2)
            |wxSP_NO_XP_THEME
#endif
            );
        m_topLevelSplitterWindow->SetMinimumPaneSize(5);
        topParentWindow = m_topLevelSplitterWindow;
#endif
        m_outputWindow = CreateOutputWindow(parent, topParentWindow);

#if pmUSE_AUI
        GetAuiManager().AddPane(m_outputWindow, wxAuiPaneInfo().Name(wxT("Output")).MinSize(100,100).
                  Bottom().PaneBorder(false).CaptionVisible(false));
#endif
    }

    
#if !pmUSE_AUI
    // The Workspace/main windows splitter window
    pmSplitterWindow* splitterWindow = new pmSplitterWindow(m_topLevelSplitterWindow ? (wxWindow*) m_topLevelSplitterWindow : (wxWindow*) parent, -1, wxDefaultPosition, wxSize(600, 600),
//        wxSP_3DSASH|wxSP_3DBORDER|/*wxCLIP_CHILDREN|*/wxNO_FULL_REPAINT_ON_RESIZE);
        wxCLIP_CHILDREN/* |wxSP_3DSASH|wxSP_3DBORDER */
#ifdef __WXMAC__
            |wxSP_LIVE_UPDATE
#endif
#if 0 // wxCHECK_VERSION(2,5,2)
        |wxSP_NO_XP_THEME
#endif
        );

    splitterWindow->SetMinimumPaneSize(50);
    SetDocumentWorkspaceSplitterWindow(splitterWindow);

    if (m_topLevelSplitterWindow)
        m_topLevelSplitterWindow->SplitHorizontally(splitterWindow, m_outputWindow, m_topLevelSplitterSize);
    wxWindow* clientParent = splitterWindow;
#else
    wxWindow* clientParent = parent;
#endif

    // The Workspace Panel
    pmWorkspace* notebookWindow = new pmWorkspace(clientParent, this, -1, uiStyle, &GetImageList());
    SetWorkspaceWindow(notebookWindow);

#if pmUSE_AUI
    GetAuiManager().AddPane(notebookWindow, wxAuiPaneInfo().Name(wxT("Workspace")).
                  Left().PaneBorder(false).CaptionVisible(false).MinSize(100,100).BestSize(250,100));
#endif
    
    wxWindow* clientArea = NULL;
    
    pmClientNotebook* clientNotebook = NULL;
    if (CreateClientAreaNotebook())
    {
#if pmUSE_AUI
        long clientNotebookStyle = (wxAUI_NB_TAB_EXTERNAL_MOVE|wxAUI_NB_DEFAULT_STYLE|wxNO_BORDER) &
                         ~(wxAUI_NB_CLOSE_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_CLOSE_ON_ALL_TABS);

#else
        long clientNotebookStyle = wxCLIP_CHILDREN;
#endif

        clientNotebook = new pmClientNotebook(clientParent, pmID_WINDOW_CLIENT_AREA_NOTEBOOK, wxDefaultPosition, wxDefaultSize,
            clientNotebookStyle);
        clientParent = clientNotebook;
        parent->SetClientAreaNotebook(clientNotebook);
    }
    
    // The Document Container
    pmMultiDocumentContainerWindow* containerWindow = new pmMultiDocumentContainerWindow(GetMultiDocumentMode(), clientParent, -1, wxDefaultPosition, wxDefaultSize,
        wxCLIP_CHILDREN|wxNO_BORDER|wxNO_FULL_REPAINT_ON_RESIZE);
    parent->SetMultiDocumentContainerWindow(containerWindow);

#if pmUSE_AUI
    // if (CreateClientAreaNotebook())
    {
        GetAuiManager().AddPane(CreateClientAreaNotebook() ? (wxWindow*) parent->GetClientAreaNotebook() : (wxWindow*) containerWindow, wxAuiPaneInfo().Name(wxT("Client Area"))./* Caption(wxT("Client Area")). */
                  CentrePane().PaneBorder(false).CaptionVisible(false));
    }
#endif
    
    if (CreateClientAreaNotebook())
    {
        clientArea = clientNotebook;
        wxString documentsName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENTS);
        documentsName[0] = wxToupper(documentsName[0]);

        clientNotebook->AddPage(containerWindow, documentsName, TRUE);
#ifdef __WXGTK__
        // AddPage sets to theme enabled, which we don't want
        containerWindow->SetThemeEnabled(FALSE);
#endif

    }
    else
        clientArea = containerWindow;
    
#if !pmUSE_AUI
    splitterWindow->SplitVertically(notebookWindow, clientArea, m_projectWorkspaceSplitterSize);
#endif

#if pmUSE_AUI
    GetAuiManager().Update();
#endif

    return TRUE;
}

/// Override to create an output window. By default, a text control is created.
wxWindow* pmProjectManager::CreateOutputWindow(wxFrame* WXUNUSED(frame), wxWindow* parent)
{
    return new wxTextCtrl(parent, pmID_OUTPUT_WINDOW, wxEmptyString, wxDefaultPosition, wxDefaultSize,
        wxTE_RICH2|wxTE_MULTILINE);
}

/// Queries the modules to add permanent items to the menubar.
bool pmProjectManager::CreateMenuBar(wxFrame* parent, bool undockedFrame)
{
	wxMenuBar* menuBar = new wxMenuBar;

    // Create the menu items
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->AddPermanentMenuItems(menuBar, undockedFrame);
    }

    parent->SetMenuBar(menuBar);

	return TRUE;
}

IMPLEMENT_CLASS(pmToolBar, wxToolBar)

void pmToolBar::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxWindow* parent = GetParent();
    wxSize sz = parent->GetClientSize();
    if (width != -1)
        width = sz.x;

    wxToolBar::DoSetSize(x, y, width, height, sizeFlags);
}


/// Queries the modules to add permanent items to the menubar.
bool pmProjectManager::CreateToolBar(wxFrame* parent, bool undockedFrame)
{
    wxToolBar* toolBar = NULL;
#if !pmUSE_FRAME_MANAGED_TOOLBAR
    if (!undockedFrame)
    {
        pmFrame* f = wxDynamicCast(parent, pmFrame);
        // wxSystemOptions::SetOption(wxT("mac.toolbar.no-native"), 1);
        toolBar = new pmToolBar(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL|wxNO_FULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
        // wxSystemOptions::SetOption(wxT("mac.toolbar.no-native"), 0);
        if (f)
            f->SetFrameToolBar(toolBar);
    }
    else
#endif
    {
        parent->CreateToolBar(wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL|wxNO_FULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
        toolBar = parent->GetToolBar();
    }

    // Create the menu items
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->AddPermanentToolBarItems(toolBar, undockedFrame);
    }

    // after adding the buttons to the toolbar, must call Realize() to reflect
    // the changes
    toolBar->Realize();

    return TRUE;
}

void pmProjectManager::Test()
{
#ifdef __WXDEBUG__
    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        wxLogDebug(project->GetFilename());
        node = node->GetNext();
    }
#endif
}

// Temporary HTML file management
void pmProjectManager::AddTemporaryFile(const wxString& string)
{
    m_tempFiles.Add(string);
}

void pmProjectManager::DeleteTemporaryFiles()
{
    int i;
    int count = m_tempFiles.GetCount();
    for (i = 0; i < count; i++)
    {
        wxString tempFile(m_tempFiles[i]);
        wxRemoveFile(tempFile);
    }
    m_tempFiles.Clear();
}

/// Clears the temporary files list
void pmProjectManager::ClearTemporaryFiles()
{
    m_tempFiles.Clear();
}

#define SUPRESS_RECURSIVE_DISPLAY 1

// Associate the document with a new view, create the windows etc.
bool pmProjectManager::DisplayDocument(pmDocument* doc, pmMultiDocumentContainerWindow* multiDocContainer, bool selectItem, pmDocument* childDoc)
{
    static bool s_InDisplayDocument = FALSE;

    if (s_InDisplayDocument)
        return true;

    s_InDisplayDocument = TRUE;

    if (doc->IsDisplayed())
    {
        if (selectItem)
        {
#if SUPRESS_RECURSIVE_DISPLAY
            GetTreeCtrl()->SetSuppressDisplay(TRUE);
#endif
            if (childDoc)
            {
                GetTreeCtrl()->SetDoubleEventChecking(true, childDoc->GetTreeItem());

                GetTreeCtrl()->SelectItem(childDoc->GetTreeItem());
                GetTreeCtrl()->EnsureVisible(childDoc->GetTreeItem());

                GetTreeCtrl()->SetDoubleEventChecking(false);
            }
            else
            {
                GetTreeCtrl()->SetDoubleEventChecking(true, doc->GetTreeItem());

                GetTreeCtrl()->SelectItem(doc->GetTreeItem());
                GetTreeCtrl()->EnsureVisible(doc->GetTreeItem());

                GetTreeCtrl()->SetDoubleEventChecking(false);
            }
#if SUPRESS_RECURSIVE_DISPLAY
            GetTreeCtrl()->SetSuppressDisplay(FALSE);
#endif
        }

        if (doc->GetView() && !doc->GetView()->GetDocked())
        {
            // Bring undocked frame to the front
            doc->GetView()->GetUndockedFrame()->Show(TRUE);
        }

        if (doc->GetView())
        {
            pmContainerWindow* container = doc->GetView()->GetContainerWindow();
            multiDocContainer->ShowContainer(container);
        }
        s_InDisplayDocument = FALSE;
        return true;
    }

	pmContainerWindow* container =
        (doc->IsTransient() || !doc->IsViewable()) ? multiDocContainer->GetTransientContainer() : multiDocContainer->NewContainer(multiDocContainer->GetMultipleDocumentMode());

    // First undisplay the currently displayed document, if any.
    pmView* view = (pmView*) NULL;
    bool reuseOldView = FALSE;

    if (container->GetView() && (container->GetView()->GetDocument() == doc))
    {
        s_InDisplayDocument = TRUE;

        return true; // Document is already being viewed, so return
    }

    bool destroyUndockedFrame = FALSE; // Don't want to destroy our frame

    view = doc->CreateViewObject();

    if (view)
    {
        // Now let's reuse the view.
        
        pmView* cachedView = container->FindCachedView(view); // If type not in cache, adds to cache
        
        if (cachedView != view)
        {
            // We're using a different view from the one we created,
            // so we delete the original and use the cached one.
            delete view;
            view = cachedView;
            
            reuseOldView = TRUE; // The windows are already created
        }
        else
            reuseOldView = FALSE; // The windows need to be created
        
        // Undisplay the original view, if any, but not destroying the view.
        // If the old view is the same type as the new one, don't hide the
        // windows: we can avoid flicker.
        if (container->GetView())
        {
            bool hideWindows = (container->GetView()->GetClassInfo() != view->GetClassInfo());

            if (!container->GetView()->SaveBeforeUndisplay(container->GetView()->GetDocument()))
            {
                s_InDisplayDocument = FALSE;
                return false;
            }
            
            if (!UndisplayDocument(container->GetView()->GetDocument(), multiDocContainer, TRUE,
                destroyUndockedFrame, hideWindows))
            {
                s_InDisplayDocument = FALSE;
                return false;
            }
        }
        
        wxASSERT_MSG( (view != (pmView*) NULL), _T("pmView must not be NULL in DisplayDocument"));
        
        if (doc->GetProject())
        {
            if (!GetViews().Member(view))
                AddView(view);
        }
        else
            SetRootView(view);
        
        view->SetDocument(doc);
        doc->SetView(view);
        container->SetView(view);
        view->SetContainerWindow(container);
        
        // A view may have become undocked as a result of being displayed
        // in the given container
        if (container->FindFrame() && (container->FindFrame() != GetMainFrame()))
        {
            view->SetDocked(FALSE);
            view->SetUndockedFrame(wxDynamicCast(container->FindFrame(), pmFrame));
        }
        
        // Create the windows for the view
        if (!reuseOldView)
            view->CreateWindows(container);
        
        // Fill controls with content, etc.
        view->Activate();
        
        wxString title(GetFrameTitle(doc));
        
        if (!view->GetDocked())
        {
            if (pmGetProjectManager().GetAutoSetFrameTitle())
                view->GetUndockedFrame()->SetTitle(title);
        }
        else
        {
            if (pmGetProjectManager().GetAutoSetFrameTitle())
                ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(title);
        }
        
        if (!doc->IsTransient() && multiDocContainer->GetMultipleDocumentMode() && multiDocContainer->GetNavigationBar())
        {
            multiDocContainer->GetNavigationBar()->OnNewDocument(multiDocContainer->GetContainerWindowIndex(container));
        }
        
        multiDocContainer->ShowContainer(container, TRUE, TRUE);
    }
    
    if (selectItem)
    {
        // Update the tree selection
        if (childDoc)
        {
            //GetTreeCtrl()->SetSuppressDisplay(TRUE);
            GetTreeCtrl()->SetDoubleEventChecking(true, childDoc->GetTreeItem());
            
            GetTreeCtrl()->SelectItem(childDoc->GetTreeItem());
            GetTreeCtrl()->EnsureVisible(childDoc->GetTreeItem());

            GetTreeCtrl()->SetDoubleEventChecking(false);

            //GetTreeCtrl()->SetSuppressDisplay(FALSE);
        }
        else
        {
            //GetTreeCtrl()->SetSuppressDisplay(TRUE);
            GetTreeCtrl()->SetDoubleEventChecking(true, doc->GetTreeItem());

            GetTreeCtrl()->SelectItem(doc->GetTreeItem());
            GetTreeCtrl()->EnsureVisible(doc->GetTreeItem());

            GetTreeCtrl()->SetDoubleEventChecking(false);

            //GetTreeCtrl()->SetSuppressDisplay(FALSE);
        }
    }

    // Make sure the search list control selection is also updated
    if (doc->GetListItem() != -1)
    {
        if (GetListCtrl())
            GetListCtrl()->SetSelection(doc->GetListItem());
    }

    // Send a size event to the container
    if (view) // (!reuseOldView) // Actually, this may still be necessary, e.g. to reposition images
    {
        wxSizeEvent sizeEvent(wxSize(0, 0), container->GetId());
        sizeEvent.SetEventObject(container);
        container->GetEventHandler()->ProcessEvent(sizeEvent);
    }
    s_InDisplayDocument = FALSE;

    return true;
}

/// Override to append to the frame title
wxString pmProjectManager::GetFrameTitle(pmDocument* doc)
{
    if (doc)
    {
        wxString title(GetAppTitle());
        if (doc->GetParent())
        {
            title += wxT(" - [");
            title += doc->GetEffectiveName();
            if (doc->IsModified())
                title += wxT("*");
            title += wxT("]");
        }
        return title;
    }
    else
        return GetAppTitle();
}

/// Returns the container window of the currently active window.
pmContainerWindow* pmProjectManager::GetCurrentContainerWindow()
{
    pmMultiDocumentContainerWindow* win = GetCurrentMultiDocumentContainerWindow();
    if (win)
        return win->GetCurrentContainer();
    else
        return NULL;
}

/// Returns the multi-doc container window of the currently active window.
pmMultiDocumentContainerWindow* pmProjectManager::GetCurrentMultiDocumentContainerWindow()
{
    wxFrame* frame = GetCurrentFrame();
    if (frame)
        return GetMultiDocumentContainerWindowForFrame(frame);
    else
        return NULL;
}

/// Returns the multi-doc container window for the given wxFrame. Overridable if you're
/// using a different frame class.
pmMultiDocumentContainerWindow* pmProjectManager::GetMultiDocumentContainerWindowForFrame(wxFrame* frame)
{
    pmFrame* f = wxDynamicCast(frame, pmFrame);
    if (f)
        return f->GetMultiDocumentContainerWindow();
    else
        return NULL;
}

/// Returns the currently active frame.
/// Warning: this can sometimes hang on Mac if within an OnActivate handler.
wxFrame* pmProjectManager::GetCurrentFrame()
{
    wxWindow* win = wxGetActiveWindow();

    while (win && !win->IsKindOf(CLASSINFO(wxFrame)))
        win = win->GetParent();

    if (win && win->IsKindOf(CLASSINFO(wxFrame)))
        return (wxFrame*) win;
    else
    {
        return GetMainFrame();
    }
    return NULL;
}

bool pmProjectManager::DisplayDocument(pmDocument* doc, bool selectItem, pmDocument* childDoc)
{
    wxFrame* frame = GetMainFrame();
    if (frame)
        return DisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame), selectItem, childDoc);
    else
        return false;
}

// Disassociate the document from the view, delete the windows, delete the view
bool pmProjectManager::UndisplayDocument(pmDocument* doc, pmMultiDocumentContainerWindow* multiDocContainer, bool reuseView,
    bool destroyUndockedFrame, bool hideWindows)
{
//    reuseView = TRUE; // Always true?

    // Problem: if reuseView is FALSE, we delete the view, even if it's
    // cached in the container. Why would we not reuse the view, though?
    // We always want to reuse views where possible; when destroying an undocked
    // frame, the windows and view will be destroyed naturally when the container
    // is destroyed.

    pmView* view = doc->GetView();
    if (!view)
        return false;

    // End editing title, in case we're in the middle of editing
    view->EndEditTitle();

	pmContainerWindow* container = view->GetContainerWindow();
	wxASSERT (container != NULL) ;

	if (!container)
		return false;

    if (!multiDocContainer)
    {
        multiDocContainer = GetCurrentMultiDocumentContainerWindow();
        if (!view->GetDocked())
            multiDocContainer = GetMultiDocumentContainerWindowForFrame(view->GetFrame());
    }

    if (!view->GetDocked())
    {
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            GetMainFrame()->SetTitle(GetFrameTitle(NULL));
    }

    if (doc->GetProject())
        RemoveView(view); // No longer known to the project manager
    else
        SetRootView((pmView*) NULL);    // TODO: should really be called from RemoveView

    view->Deactivate(hideWindows);
    view->SetDocument(NULL);
    doc->SetView(NULL);

    wxFrame* undockedFrame = NULL;
    if (!view->GetDocked())
        undockedFrame = view->GetUndockedFrame();

    container->SetView(NULL);

    if (!reuseView)
    {
        view->DestroyWindows(container);
        if (doc->GetProject())
        {
            view->SetDocument(doc); // Temporary set this back, so the project can still know
                                    // what document belongs to this view... (CodeDragon change)
            doc->GetProject()->RemoveView(view);
            view->SetDocument(NULL);
        }
        else
            SetRootView((pmView*) NULL);

        delete view;
        container->GetViewCache().DeleteObject(view);

    }

    if (multiDocContainer->GetMultipleDocumentMode() && (container != multiDocContainer->GetTransientContainer()))
        multiDocContainer->CloseContainer(container);

    if (undockedFrame && destroyUndockedFrame)
        undockedFrame->Destroy();

    return true;
}

// Show the document in the appropriate window: different from DisplayDocument
// since it has to work out the container by itself.
// Called by pmTreeCtrl::OnSelChanged.
bool pmProjectManager::ShowDocument(pmDocument* doc, bool select, pmDocument* childDoc)
{
    // First check that this document is independently viewable
    if (!childDoc && !doc->IsViewable())
    {
        childDoc = doc;
        doc = doc->GetViewableDocument();
    }

    wxFrame* frame = GetMainFrame();
    if (!frame)
        return false;

    if (doc->GetView() && !doc->GetView()->GetDocked())
    {
        doc->GetView()->GetUndockedFrame()->Iconize(FALSE);

        // Have to have delayed raising (in idle time) since won't
        // work otherwise.
        doc->GetView()->GetUndockedFrame()->SetRaise(TRUE);
    }
    else
    {
        if (!DisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame), select, childDoc))
            return false;
    }

    if (childDoc && doc->GetView())
    {
        doc->GetView()->ShowChildDocument(childDoc);
    }
    else if (doc->GetView())
        // Show the top-level document.
        doc->GetView()->ShowChildDocument(doc);

    return true;
}

// Dock/undock a document, which may or may not already be displayed.
void pmProjectManager::Dock(pmDocument* doc)
{
    pmView* view = doc->GetView();
    if (view)
    {
        if (view->GetDocked())
            return;

        wxFrame* undockedFrame = view->GetContainerWindow()->FindFrame();

        wxASSERT(undockedFrame != NULL);

        if (undockedFrame)
            UndisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(undockedFrame), TRUE);
    }
    wxFrame* frame = GetMainFrame();
    if (frame)
    {
        DisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame));
        doc->GetView()->SetDocked(TRUE);
    }
}

void pmProjectManager::Undock(pmDocument* doc, wxRect* rect)
{
    if (doc->GetView() && !doc->GetView()->GetDocked())
        return; // Already undocked

    // Create a new frame and container, then call DisplayDocument.

    // First make sure this document is not still displayed
    if (doc->GetView())
    {
        wxFrame* undockedFrame = doc->GetView()->GetContainerWindow()->FindFrame();

        wxASSERT(undockedFrame != NULL);

        UndisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(undockedFrame), TRUE);
    }

    pmFrame* frame = CreateUndockedFrame(rect);
    if (!frame)
    {
        wxLogError(_T("CreateUndockedFrame returned NULL"));
        return;
    }

    DisplayDocument(doc, frame->GetMultiDocumentContainerWindow());
    doc->GetView()->SetUndockedFrame(frame);
    doc->GetView()->SetDocked(FALSE);

    wxString title(GetFrameTitle(doc));

    if (pmGetProjectManager().GetAutoSetFrameTitle())
        frame->SetTitle(title);

    frame->Show(TRUE);
}

bool pmProjectManager::CanToggleDocking(pmView* view) const
{
    return (GetMultiDocumentMode() && (view->GetClassInfo() != CLASSINFO(pmRootView)));
}

// For generating project names
wxString pmProjectManager::GetNewProjectName()
{
    wxString str;
    str.Printf(_T("project%d"), m_projectCounter);
    m_projectCounter ++;
    return str;
}

// Operations

// Delete all views
void pmProjectManager::ClearAllViews()
{
    wxObjectList::compatibility_iterator node = m_views.GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();

        wxFrame* frame = view->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        // Won't actually delete the view if it's cached by the container (usual)
        UndisplayDocument(view->GetDocument(), GetMultiDocumentContainerWindowForFrame(frame), FALSE);

        if (m_views.Find(view) != NULL)
            RemoveView(view); // Just removes it from the view list

        node = next;
    }

    if (m_rootNode && m_rootView)
    {
        wxFrame* frame = m_rootView->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        UndisplayDocument(m_rootView->GetDocument(), GetMultiDocumentContainerWindowForFrame(frame), FALSE);
    }
}

// Delete all documents
void pmProjectManager::ClearAllDocuments()
{
    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        project->ClearAllDocuments();
        node = node->GetNext();
    }
}

bool pmProjectManager::DeleteDocument(pmDocument* doc)
{
    if (doc->GetView())
    {
        wxFrame* frame = doc->GetView()->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        // Undisplay document and delete the view
        UndisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame), FALSE);
    }

    wxTreeItemId treeItem = doc->GetTreeItem();
    doc->GetProject()->SetModified(TRUE);

    doc->SetTreeItem(wxTreeItemId());

    if (!doc->DeleteDocument(pmDELETE_DOC_FORCE|pmDELETE_DOC_REMOVE_FILE))
        return FALSE;

    if (treeItem.IsOk())
    {
        GetTreeCtrl()->Delete(treeItem);
    }

    return TRUE;
}

// Initialize root document and clear the tree control except for the first entry
void pmProjectManager::InitializeRoot()
{
    if (GetTreeCtrl())
    {
        GetTreeCtrl()->DeleteAllItems();
        
        wxString projectsName = GetStandardTerminology(pmTERMINOLOGY_PROJECTS);
        projectsName[0] = wxToupper(projectsName[0]);
        
        // Has to be set here since root is created in projman constructor
        // and therefore overridden terminology doesn't work
        GetRootNode()->SetName(projectsName);
        GetRootNode()->SetTreeItem(wxTreeItemId());
        AssociateDocument(GetTreeCtrl(), GetRootNode(), (pmDocument*) NULL);
    }
}

// Adjust the toolbars and any other controls according to the current
// document, usually in idle time. Calls AdjustUI for the current tool view.

// This will probably be done now by the content window
void pmProjectManager::AdjustUI()
{
}

/// Refreshes frame titles for all views.
void pmProjectManager::RefreshTitles()
{
    // wxObjectList::compatibility_iterator node = m_views.GetFirst();
    wxObjectList::compatibility_iterator node = pmView::GetViews().GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        view->RefreshTitle();

        node = node->GetNext();
    }
    pmDocument* selDocument = GetSelectedDocument();
    if (selDocument == NULL || selDocument->GetView() == NULL || selDocument->GetParent() == NULL)
    {
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(GetFrameTitle(NULL));
    }
}

/// Refreshes the icon for the given document.
void pmProjectManager::RefreshDocumentIcon(pmDocument* doc)
{
    int image = FindIconIndex(doc->GetIconName());
    GetTreeCtrl()->SetItemImage(doc->GetTreeItem(), image, wxTreeItemIcon_Normal);
    GetTreeCtrl()->SetItemImage(doc->GetTreeItem(), image, wxTreeItemIcon_Selected);
}


bool pmProjectManager::EditTitle(pmContainerWindow* container)
{
    pmView* view = (pmView*) NULL;
    if (container)
        view = container->GetView();
    else
    {
        pmDocument* doc = GetSelectedDocument();
        if (doc)
            view = doc->GetView();
    }
    if (view)
    {
        view->EditTitle();
        return TRUE;
    }
    return FALSE;
}

bool pmProjectManager::EditTitle(pmMultiDocumentContainerWindow* container)
{
    if (container)
        return EditTitle(container->GetCurrentContainer());
    else
        return EditTitle((pmContainerWindow*) NULL);
}

pmDocument* pmProjectManager::NewDocument(wxWindow* dialogParent, pmMultiDocumentContainerWindow* multiDocContainer)
{
    pmNewDocumentDialog dialog(dialogParent);
    if (dialog.ShowModal() == wxID_OK)
    {
        pmDocument* doc = dialog.CreateDocument(multiDocContainer);
        return doc;
    }
    else
        return (pmDocument*) NULL;
}

pmDocument* pmProjectManager::NewDocument(wxClassInfo* type, pmMultiDocumentContainerWindow* multiDocContainer,
                                          const wxString& displayName, int flags)
{
    return NewDocument(FindTemplateByInfo(type), multiDocContainer, displayName, flags);
}

// Pass the type of note to create immediately
pmDocument* pmProjectManager::NewDocument(pmDocumentTemplate* docTemplate, pmMultiDocumentContainerWindow* multiDocContainer,
                                          const wxString& displayName, int flags)
{
    if (!CanCreateNewDocument())
        return (pmDocument*) NULL;

    wxString title = _("Untitled");
    pmDocument* selDoc = GetSelectedDocument();
    pmDocument* parentDoc = (pmDocument*) NULL;

    if (selDoc)
    {
        if (flags & pmNEW_DOCUMENT_PROMPT_TITLE)
        {
            wxString ans = wxGetTextFromUser(_("Please enter a title for this document."), _("New document"),
                title);
            if (!ans.IsEmpty() && title != ans)
                title = ans;
        }

        if (selDoc->GetClassInfo() == CLASSINFO(pmProjectRootNode))
        {
            parentDoc = selDoc;
        }
        else if (selDoc->IsFolder())
        {
            parentDoc = selDoc;
        }
        else
        {
            // Create as a sibling of the selected document
            parentDoc = selDoc->GetParent();
        }
        return CreateNewDocument(title, docTemplate, parentDoc, multiDocContainer, displayName);
    }
    else
        return (pmDocument*) NULL;
}


// Check if there's a valid parent or sibling
bool pmProjectManager::CanCreateNewDocument()
{
    if (GetProjects().GetCount() == 0)
        return FALSE;

    pmDocument* selDoc = GetSelectedDocument();
    if (selDoc)
    {
        if (selDoc->GetClassInfo() == CLASSINFO(pmRootDocument))
            return FALSE;
        else
            return TRUE;
    }
    else
        return FALSE;
}

// Determine the parent of a new note, with no other information than what's currently selected.
pmDocument* pmProjectManager::DetermineParentForNewNote() const
{
    if (GetProjects().GetCount() == 0)
        return (pmDocument*) NULL;

    pmDocument* selDoc = GetSelectedDocument();
    if (selDoc)
    {
        if (selDoc->IsFolder() || (selDoc->GetClassInfo() == CLASSINFO(pmProjectRootNode)))
            return selDoc;
        else if (selDoc->GetClassInfo() == CLASSINFO(pmRootDocument))
            return (pmDocument*) NULL;
        else
            return selDoc->GetParent(); // Current selection is sibling of new note
    }
    else
        return NULL;
}

bool pmProjectManager::PreviousDocument(pmMultiDocumentContainerWindow* multiDocContainer)
{
    pmDocument* doc = GetSelectedDocument();
    if (doc)
    {
        pmDocument* previous = FindPreviousDocument(doc);
        if (previous)
        {
            DisplayDocument(previous, multiDocContainer);
            return TRUE;
        }
        else
            return FALSE;
    }
    else
        return FALSE;
}

bool pmProjectManager::NextDocument(pmMultiDocumentContainerWindow* multiDocContainer)
{
    pmDocument* doc = GetSelectedDocument();
    if (doc)
    {
        pmDocument* next = FindNextDocument(doc);
        if (next)
        {
            DisplayDocument(next, multiDocContainer);
            return TRUE;
        }
        else
            return FALSE;
    }
    else
        return FALSE;
}

pmDocument* pmProjectManager::FindNextSibling(pmDocument* doc) const
{
    return doc->FindNextSibling();
}

pmDocument* pmProjectManager::FindFirstChild(pmDocument* doc) const
{
    if (doc->GetChildren().GetCount() > 0)
        return (pmDocument*) doc->GetChildren().GetFirst()->GetData();
    return (pmDocument*) NULL;
}

pmDocument* pmProjectManager::FindNextDocument(pmDocument* doc, pmDocument* inHierarchy) const
{
    /* To find the next document:
     * - find first child
     * - if none, find next sibling
     * - if none, go to parent, find next sibling
     * - TODO: call Next again if a node with no content
     */
    pmDocument* next = FindFirstChild(doc);
    if (!next)
    {
        pmDocument* doc1 = doc;
        while (doc1 && !next)
        {
            // If we're about to go outwith the named hierarchy, we've finished in this
            // hierarchy.
            if (doc1 == inHierarchy)
                return (pmDocument*) NULL;

            next = FindNextSibling(doc1);
            doc1 = doc1->GetParent();
        }
    }
    return next;
}

pmDocument* pmProjectManager::FindPreviousSibling(pmDocument* doc) const
{
    return doc->FindPreviousSibling();
}

pmDocument* pmProjectManager::FindLastChild(pmDocument* doc) const
{
    // Find the last child, possibly nested.
    if (doc->GetChildren().GetCount() > 0)
        return FindLastChild((pmDocument*) doc->GetChildren().GetLast()->GetData());
    else
        return doc;
}

pmDocument* pmProjectManager::FindPreviousDocument(pmDocument* doc) const
{
    pmDocument* previous = FindPreviousSibling(doc);
    if (previous)
    {
        pmDocument* lastChild = FindLastChild(previous);
        if (lastChild)
            previous = lastChild;
    }
    else
        previous = doc->GetParent();

    return previous;
}

bool pmProjectManager::DeleteDocument(pmMultiDocumentContainerWindow* multiDocContainer)
{
    pmDocument* doc = (pmDocument*) NULL;

    pmContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (container == (pmContainerWindow*) NULL)
    {
        doc = GetSelectedDocument();
    }
    else
    {
        doc = container->GetView()->GetDocument();
    }

    if (doc->GetLocked())
        return FALSE;

    if (doc && (!doc->IsKindOf(CLASSINFO(pmRootDocument))))
    {
        wxString msg;
        wxString name(doc->GetName());
        msg.Printf(_("Are you sure you wish to delete %s?"), (const wxChar*) name);
        if (MsgBox(msg, _("Delete Document"), wxYES_NO|wxICON_EXCLAMATION, wxTheApp->GetTopWindow()) == wxYES)
            return DeleteDocument(doc);
        else
            return FALSE;
    }
    else
        return FALSE;
}

pmProjectManager& pmGetProjectManager()
{
    return * pmProjectManager::sm_projectManager;
}

// Expand the given document to the given max. number of levels (-1 = any number)
bool pmProjectManager::ExpandDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, int noLevels)
{
    if (noLevels == -1)
        noLevels = 10000;
    if (noLevels == 0)
        return TRUE;

    if (doc->GetTreeItem().IsOk() && treeCtrl->GetChildrenCount(doc->GetTreeItem()) > 0)
        treeCtrl->Expand(doc->GetTreeItem());

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        ExpandDocument(treeCtrl, child, noLevels - 1);
        node = node->GetNext();
    }

    return TRUE;
}

// Associate the given document and its children with the tree control
bool pmProjectManager::AssociateDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, pmDocument* parent)
{
    InsertDocument(treeCtrl, doc, parent);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        AssociateDocument(treeCtrl, child, doc);
        node = node->GetNext();
    }
    return TRUE;
}

bool pmProjectManager::AssociateDocument(pmDocument* doc, pmDocument* parent)
{
    return AssociateDocument(GetTreeCtrl(), doc, parent);
}

bool pmProjectManager::CollapseDocument(pmDocument* doc)
{
    return CollapseDocument(GetTreeCtrl(), doc);
}

bool pmProjectManager::CollapseDocument(pmTreeCtrl* treeCtrl, pmDocument* doc)
{
    return TRUE;
}

// Insert document into tree control
void pmProjectManager::InsertDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, pmDocument* parent)
{
    if (doc->GetTreeItem().IsOk())
        return;

    wxTreeItemId parentId;
    wxTreeItemId childId;
    wxTreeItemId previousId;

    pmDocument* previousSibling = doc->FindPreviousSibling();
    if (previousSibling && previousSibling->GetTreeItem().IsOk())
        previousId = previousSibling->GetTreeItem();

    if (parent && (parent->GetTreeItem().IsOk()))
    {
        parentId = parent->GetTreeItem();
    }

    wxString title(doc->GetName());

    int image = pmGetProjectManager().FindIconIndex(doc->GetIconName());

    bool makeBold = FALSE;
    if (doc->IsKindOf(CLASSINFO(pmRootDocument)))
    {
        if (doc->GetParent())
        {
            title = doc->GetProject()->GetProjectName();
            makeBold = TRUE;
        }
    }

    if (!parentId.IsOk())
        childId = treeCtrl->AddRoot(title, image, -1, new pmTreeData(doc));
    else
    {
        childId = treeCtrl->InsertItem(parentId, previousId, title, image, -1, new pmTreeData(doc));
        // At least on Windows, the parent is not always updated
        // to reflect a new insertion.
#ifdef __WXMSW__
        wxRect rect;
        if ( treeCtrl->GetBoundingRect(parentId, rect) )
        {
            treeCtrl->RefreshRect(rect);
        }
#endif
    }

    if (makeBold)
        treeCtrl->SetItemBold(childId, TRUE);

    doc->SetTreeItem(childId);
}

pmDocument* pmProjectManager::GetSelectedDocument(int which) const
{
    // Find the selected document
    wxTreeCtrl* treeCtrl = GetTreeCtrl();
    if (treeCtrl && treeCtrl->GetSelection())
    {
        pmTreeData* treeData = (pmTreeData*) treeCtrl->GetItemData(treeCtrl->GetSelection());
        if (treeData && treeData->GetDocument())
        {
            pmDocument* doc = treeData->GetDocument();
            if (which == pmSELECTED_PARENT_DOCUMENT_ONLY)
                doc = doc->GetViewableDocument();
            return doc;
        }
    }
    return (pmDocument*) NULL;
}

bool pmProjectManager::TileBitmap(wxRect& rect, wxDC& dc, wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    int i, j;
    for (i = rect.x; i < rect.x + rect.width; i += w)
    {
        for (j = rect.y; j < rect.y + rect.height; j+= h)
            dc.DrawBitmap(bitmap, i, j);
    }
    return TRUE;
}

bool pmProjectManager::CanPasteNewNote(pmMultiDocumentContainerWindow* multiDocContainer)
{
    if ((GetProjects().GetCount() > 0) &&
         GetSelectedDocument() &&
         GetSelectedDocument()->GetProject())
    {
        // Iterate through all document templates until we find
        // one which allows pasting from the clipboard.
        wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
        while (node)
        {
            pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();

            if (t->CanPasteNewFromClipboard())
                return TRUE;

            node = node->GetNext();
        }
    }
    return FALSE;
}

pmDocument* pmProjectManager::PasteNewNote(pmMultiDocumentContainerWindow* multiDocContainer)
{
    pmDocument* parentDoc = DetermineParentForNewNote() ;
    if (!parentDoc)
    {
        MsgBox(_("Please select a document that will be the parent or sibling of the new document."), GetAppTitle());
        return NULL;
    }

    // Iterate through all document templates until we find
    // one which allows pasting from the clipboard.
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();

        if (t->CanPasteNewFromClipboard())
        {
            pmDocument* doc = t->PasteNewFromClipboard();

            if (doc)
            {
                parentDoc->AddChild(doc);
                doc->SetProject(parentDoc->GetProject());

                doc->CreateNewDocument(); // Create new text file etc.

                AssociateDocument(GetTreeCtrl(), doc, parentDoc);

                DisplayDocument(doc, multiDocContainer, TRUE);

                parentDoc->GetProject()->SetModified(TRUE);
                doc->Save();

                return doc;
            }
        }

        node = node->GetNext();
    }

    return NULL;
}

// Create a new undocked frame, and any container window
pmFrame* pmProjectManager::CreateUndockedFrame(wxRect* rect)
{
    wxPoint pos = wxDefaultPosition;
    wxSize sz = wxDefaultSize;
    if (rect)
    {
        pos.x = rect->x;
        pos.y = rect->y;
        sz.x = rect->width;
        sz.y = rect->height;
    }

    pmFrame* frame = new pmFrame(NULL, -1,
        _("Undocked Frame"), pos, sz, wxDEFAULT_FRAME_STYLE);

    pmMultiDocumentContainerWindow* container = new pmMultiDocumentContainerWindow(FALSE, frame, -1,
        wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);

    frame->SetMultiDocumentContainerWindow(container);

    if (wxTheApp->GetTopWindow() && wxTheApp->GetTopWindow()->IsKindOf(CLASSINFO(wxFrame)))
    {
        wxFrame* topFrame = (wxFrame*) wxTheApp->GetTopWindow();
        frame->SetIcon(topFrame->GetIcon());
    }
    frame->SetJustUndocked(true);

    CreateMenuBar(frame, TRUE);
    CreateToolBar(frame, TRUE);

    return frame;
}

/// Create the main frame. The position and size will be take
/// from GetMainWindowRect() which will have been read in from config,
/// or will take default values.
pmFrame* pmProjectManager::CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style)
{
    pmFrame* frame = new pmFrame(NULL, windowId, title,
        m_mainWindowRect.GetPosition(), m_mainWindowRect.GetSize(),
        style);
    frame->SetIcon(icon);

    switch (m_mainWindowStatus)
    {
    case pmSHOW_STATUS_MAXIMIZED:
        {
            frame->Maximize(TRUE);
            break;
        }
    case pmSHOW_STATUS_MINIMIZED:
        {
            frame->Iconize(TRUE);
            break;
        }
    default:
    case pmSHOW_STATUS_NORMAL:
        {
            break;
        }
    }

    return frame;
}

// Override to create an object derived from pmProject.
pmProject* pmProjectManager::CreateProject()
{
    return new pmProject;
}

/// Override to create an object derived from pmRootDocument.
pmDocument* pmProjectManager::CreateRootNode()
{
    return new pmRootDocument();
}

pmProject* pmProjectManager::GetSelectedProject() const
{
    if (GetSelectedDocument())
        return GetSelectedDocument()->GetProject();
    else
    {
        if (m_projects.GetCount() == 1)
            return (pmProject*) m_projects.GetFirst()->GetData();
    }
    return (pmProject*) NULL;
}

pmProject* pmProjectManager::Open(const wxString& filename, bool replaceProject)
{
    wxBusyCursor busy;

    if (IsProjectFilenameUsed(filename))
    {
        MsgBox(_("Sorry, this project is already in use.\nPlease choose another project."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return NULL;
    }

    if (replaceProject)
    {
        if (!SaveModifiedAll())
            return NULL;
        Close(TRUE);
    }

    pmProject* newProject = CreateProject();
    newProject->SetFilename(filename);

    if (newProject->OpenIndex(filename))
    {
        GetFileHistory().AddFileToHistory(filename);
        return newProject;
    }
    else
    {
        newProject->Close();
        return NULL;
    }
}

pmProject* pmProjectManager::Open(bool replaceProject)
{
    wxString ext(GetProjectExtension());

    wxString projectFileTerm = GetStandardTerminology(pmTERMINOLOGY_PROJECT, true);

    wxString wildcard = wxString::Format(wxT("%s files (*.%s)|*.%s"), projectFileTerm.c_str(), ext.c_str(), ext.c_str());

    wxString title(wxString::Format(_("Open %s File"), projectFileTerm.c_str()));
    
    wxFileDialog dialog(wxTheApp->GetTopWindow(), title, wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        if (IsProjectFilenameUsed(dialog.GetPath()))
        {
            MsgBox(_("Sorry, this project is already in use.\nPlease choose another project."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return NULL;
        }
        
        return Open(dialog.GetPath(), replaceProject);
    }
    else
        return NULL;
}

bool pmProjectManager::SaveModifiedAll()
{
    return Save(TRUE);
}

// Saves any modified files. If force is TRUE,
// no prompting if the file has been modified.
bool pmProjectManager::Save(bool force)
{
    wxBusyCursor busy;

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();

        if (!project->SaveDocuments())
            return FALSE;

        if (!project->SaveModified(!force))
            return FALSE;
        node = node->GetNext();
    }
    return TRUE;
}

bool pmProjectManager::SaveAs()
{
    if (GetSelectedProject())
    {
        return GetSelectedProject()->SaveAs();
    }
    else
        return FALSE;
}

bool pmProjectManager::CloseProject()
{
    wxBusyCursor busy;

    if (GetSelectedProject())
    {
        return GetSelectedProject()->Close();
    }
    else
        return FALSE;
}


bool pmProjectManager::New(bool replaceProject)
{
    // TODO: allow modules to replace this.
    // Have a project manager module that
    // implements the default behaviour.
    // Or replace 

    wxString ext(GetProjectExtension());
    wxString wildcard = wxString(_T("*.")) + ext;
    // TODO: set extension/wildcard
    wxString filename = wxFileSelector(_("Please enter a new project filename"), wxEmptyString, wxEmptyString, ext, wildcard,
            wxFD_SAVE|wxFD_OVERWRITE_PROMPT, wxTheApp->GetTopWindow());
    if (filename == wxEmptyString)
        return FALSE;

    pmProject* newProject = New(filename);

    return newProject != NULL;
}

pmProject* pmProjectManager::New(const wxString& filename, bool replaceProject)
{
    if (replaceProject)
    {
        if (!SaveModifiedAll())
            return NULL;
        Close(TRUE);
    }

    pmProject* newProject = CreateProject();

    // Give modules a chance to do something after the
    // project object has been created.
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectCreate(newProject);
    }

    wxString f(filename);
    FileUtilities::StripExtension(f);
    f += wxT(".") + GetProjectExtension();

    if (!newProject->InitNewProject(f))
    {
        newProject->SetModified(FALSE);
        newProject->Close();
        return NULL;
    }
    else
        return newProject;
}

// Returns FALSE only if the user vetoed the close.
// This function closes ALL projects.

bool pmProjectManager::Close(bool initRoot)
{
    // On wxGTK, can cause unexpected UI update events
    // wxBusyCursor busy;

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        if (!project->Close())
            return FALSE;
        node = next;
    }
    ClearClipboard();
    return TRUE;
}

//// View operations
void pmProjectManager::AddView(pmView* view)
{
    wxASSERT_MSG( !m_views.Member(view), _T("View should not be in project manager already"));
    m_views.Append(view);
}

void pmProjectManager::RemoveView(pmView* view)
{
    m_views.DeleteObject(view);
}

void pmProjectManager::AddProject(pmProject* project)
{
    wxASSERT_MSG( (!m_projects.Member(project)), _T("Project already added!"));

    GetRootNode()->AddChild(project->GetProjectRootNode());
    m_projects.Append(project);
}

void pmProjectManager::RemoveProject(pmProject* project)
{
    // Might deliberately not be a member, if loading the project
    // just to inspect it.
    //wxASSERT_MSG( (m_projects.Member(project)), _T("Project not a member."));

    if (project->GetProjectRootNode())
        GetRootNode()->RemoveChild(project->GetProjectRootNode());
    m_projects.DeleteObject(project);
}

/// Returns true if the project is found in the project manager.
bool pmProjectManager::ProjectExists(pmProject* project)
{
    return (m_projects.Find(project) != NULL);
}

// Check if this file is already being used for a loaded project
bool pmProjectManager::IsProjectFilenameUsed(const wxString& filename) const
{
    wxString file(filename);
#ifdef __WXMSW__
    file.LowerCase();
#endif

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        wxString file2(project->GetFilename());
#ifdef __WXMSW__
        file2.LowerCase();
#endif
        if (file2 == file)
            return TRUE;
        node = node->GetNext();
    }
    return FALSE;
}

/// Assign identifiers to all documents, so we can refer to them
void pmProjectManager::AssignIdentifiers()
{
    long id = 1;
    pmDocument* doc = GetRootNode();

    while (doc)
    {
        doc->SetId(id);
        doc = FindNextDocument(doc);
        id ++;
    }

}

/// Find a document by identifier
pmDocument* pmProjectManager::FindDocumentById(long id)
{
    pmDocument* doc = GetRootNode();

    while (doc)
    {
        if (doc->GetId() == id)
            return doc;
        doc = FindNextDocument(doc);
    }

    return NULL;
}


// Search operations

bool pmProjectManager::Search(const wxString& searchString)
{
    if (!pmGetProjectManager().GetListCtrl())
        return FALSE;

    // This is a really noddy implementation, to be improved.
    // TODO: search only the branch below the selection.
    // TODO: search content as well as title.
    // TODO: allow case-[in]sensitive search
    // TODO: allow regexp search

    wxBusyCursor busy;

    ClearSearchResults();

    pmDocument* doc = GetRootNode();
    pmDocument* searchInHierarchy = doc;

    bool searchUnderSelection = FALSE;
    bool searchIgnoreCase = TRUE;
    bool searchTitlesOnly = TRUE;
    pmGetProjectManager().GetConfigValue(wxT("Search/SearchUnderSelection"), searchUnderSelection);
    pmGetProjectManager().GetConfigValue(wxT("Search/SearchIgnoreCase"), searchIgnoreCase);
    pmGetProjectManager().GetConfigValue(wxT("Search/SearchTitlesOnly"), searchTitlesOnly);

    if (searchUnderSelection && GetSelectedDocument())
    {
        searchInHierarchy = GetSelectedDocument();
        doc = searchInHierarchy;
    }

    bool findAll = FALSE;
    if (searchString == _T("*"))
        findAll = TRUE;

    wxString searchString1(searchString);

    if (searchIgnoreCase)
        searchString1.MakeLower();

    int searchFlags = pmSEARCH_TITLE;

    if (searchIgnoreCase)
        searchFlags |= pmSEARCH_CASE_INSENS;
    if (searchTitlesOnly)
        searchFlags |= pmSEARCH_TITLE_ONLY;

//    int i = 0;
    while (doc)
    {
        wxString name(doc->GetName());

        if (searchIgnoreCase)
            name.MakeLower();

        if (!doc->IsKindOf(CLASSINFO(pmRootDocument)))
        {
            long titleSearch = -1;
            long contentSearch = -1;

            if (!findAll)
                titleSearch = name.Find(searchString1);

            if (!findAll && (titleSearch == -1) && !searchTitlesOnly)
                contentSearch = doc->SearchContent(searchString1, 0, searchFlags);

            wxString formattedDate(wxT("??"));
            if (doc->GetCreationDate().IsValid())
                formattedDate = doc->GetCreationDate().FormatDate();
            
            if (findAll || (titleSearch != -1) || (contentSearch != -1))
            {
                pmSearchData data(doc->GetName(), formattedDate, doc->GetParentPath(), doc->GetIconName(), doc);
                AddSearchItem(data);
                doc->SetListItem(GetListCtrl()->GetItemCount()-1);
#if 0
                m_searchResults.Append(doc);

                wxListItem info;
                info.m_text = doc->GetName();
                info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE | wxLIST_MASK_DATA;
                info.m_itemId = i;
                info.m_image = pmGetProjectManager().FindIconIndex(doc->GetIconName());
                info.m_data = (long) doc;

                long item = GetListCtrl()->InsertItem(info);
                doc->SetListItem(item);

                if (pmGetProjectManager().GetListCtrl())
                {
                    pmGetProjectManager().GetListCtrl()->SetItem(i, 1, formattedDate);
                    pmGetProjectManager().GetListCtrl()->SetItem(i, 2, doc->GetParentPath());
                }

                i ++;
#endif
            }
        }

        doc = FindNextDocument(doc, searchInHierarchy);
    }

    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnSearch(searchString, searchFlags, this);
    }

    int statusIndex = -1;
    wxFrame* frame = ((wxFrame*) wxTheApp->GetTopWindow());
    if (frame->GetStatusBar())
    {
#if 0
        if (frame->GetStatusBar()->GetFieldsCount() > 1)
            statusIndex = 1;
        else
#endif
            statusIndex = 0;
    }

    int n = m_searchResults.GetCount();
    if (n > 0)
    {
        SearchFirst(); // Display first found document, if any
        wxString str;
        if (n == 1)
            str.Printf(_("1 document found."));
        else
            str.Printf(_("%d documents found."), n);

        if (statusIndex > -1)
        {
            frame->SetStatusText(str, statusIndex);
        }

    }
    else
    {
        if (statusIndex > -1)
        {
            frame->SetStatusText(_("No documents found."), statusIndex);
        }
    }

    // Indicates that the search is complete.
    OnCompleteSearch();

    return (n > 0) ;
}

/// Can be called e.g. by pmModule::OnSearch
bool pmProjectManager::AddSearchItem(const pmSearchData& data)
{
    if (!GetListCtrl())
        return false;

    pmSearchData* newData = new pmSearchData(data);

    int i = GetListCtrl()->GetItemCount();

    wxListItem info;
    info.m_text = data.m_title;
    info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE | wxLIST_MASK_DATA;
    info.m_itemId = i;
    info.m_image = pmGetProjectManager().FindIconIndex(data.m_icon);
    info.m_data = (long) newData;
    
    /* long item = */ GetListCtrl()->InsertItem(info);

    m_searchResults.Append(newData);
    
    GetListCtrl()->SetItem(i, 1, data.m_date);
    GetListCtrl()->SetItem(i, 2, data.m_path);
    
    return true;
}

void pmProjectManager::OnCompleteSearch()
{
    // Implement something like this
#if 0
    bool searchShowReport = TRUE; // Show the report after search
    pmGetProjectManager().GetConfigBool(wxT("SearchShowReport"), searchShowReport);

    if (searchShowReport)
    {
        pmGetApp().GetNotebookWindow()->SetSelection(1);
    }
#endif
}

bool pmProjectManager::DisplaySearchItem(const pmSearchData& data)
{
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (node->GetData()->DisplaySearchItem(data))
            return true;
    }

    pmDocument* doc = wxDynamicCast(data.m_object, pmDocument);

    if (doc)
    {
        DisplayDocument(doc, TRUE);
        return true;
    }
    else
        return false;
}

bool pmProjectManager::SearchFirst()
{
    m_searchPosition = m_searchResults.GetFirst();

    if (m_searchPosition)
    {
        pmSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pmSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pmProjectManager::SearchLast()
{
    m_searchPosition = m_searchResults.GetLast();

    if (m_searchPosition)
    {
        pmSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pmSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pmProjectManager::SearchNext()
{
    if (m_searchPosition && m_searchPosition->GetNext())
    {
        m_searchPosition = m_searchPosition->GetNext();
    }
    if (m_searchPosition)
    {
        pmSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pmSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pmProjectManager::SearchPrevious()
{
    if (m_searchPosition && m_searchPosition->GetPrevious())
    {
        m_searchPosition = m_searchPosition->GetPrevious();
    }
    if (m_searchPosition)
    {
        pmSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pmSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pmProjectManager::SearchOptions(wxWindow* parent)
{
    // Override to display search options
    return FALSE;
}

bool pmProjectManager::CanSearch() const
{
    return (GetSelectedProject() != NULL);
}

bool pmProjectManager::CanSearchFirst() const
{
    return (m_searchResults.GetCount() > 0) ;
}

bool pmProjectManager::CanSearchLast() const
{
    return (m_searchResults.GetCount() > 0) ;
}

bool pmProjectManager::CanSearchNext() const
{
    return ((m_searchResults.GetCount() > 0) && m_searchPosition && m_searchPosition->GetNext()) ;
}

bool pmProjectManager::CanSearchPrevious() const
{
    return ((m_searchResults.GetCount() > 0) && m_searchPosition && m_searchPosition->GetPrevious()) ;
}

void pmProjectManager::RemoveFromSearchResults(wxObject* obj)
{
    if (!GetListCtrl())
        return;

    pmSearchData* data = NULL;
    wxObjectList::compatibility_iterator node = m_searchResults.GetFirst();
    while (node)
    {
        pmSearchData* d = (pmSearchData*) node->GetData();
        if (d && d->m_object == obj)
        {
            data = d;
            if (node == m_searchPosition)
            {
                m_searchPosition = m_searchPosition->GetNext();
            }

            m_searchResults.Erase(node);
            break;
        }
        node = node->GetNext();
    }

    // Find the list item corresponding to this data
    int i;
    for (i = 0; i < GetListCtrl()->GetItemCount(); i++)
    {
        pmSearchData* itemData = (pmSearchData*) GetListCtrl()->GetItemData(i);
        if (itemData && itemData == data)
        {
            GetListCtrl()->DeleteItem(i);
            break;
        }
    }

    if (data)
    {
        pmDocument* doc = wxDynamicCast(data->m_object, pmDocument);
        if (doc)
            doc->SetListItem(-1);
    }

    delete data;
}

void pmProjectManager::ClearSearchResults()
{
    if (GetListCtrl())
    {
        // Remove all references to list items from documents
        long i = 0;
        for (i = 0; i < GetListCtrl()->GetItemCount(); i ++)
        {
            pmSearchData* data = (pmSearchData*) GetListCtrl()->GetItemData(i);
            if (data)
            {
                pmDocument* doc = wxDynamicCast(data->m_object, pmDocument);
                if (doc)
                    doc->SetListItem(-1);
            }
        }
        GetListCtrl()->DeleteAllItems();
    }

    m_searchResults.DeleteContents(true);
    m_searchResults.Clear();
    m_searchResults.DeleteContents(false);
    m_searchPosition = NULL;
}

// Compare two items, according to the column type.
// The return value is a negative number if the first item should precede
// the second item, a positive number of the second item should precede the
// first, or zero if the two items are equivalent.
// This is called from pmSearchReportCtrl::OnColClick.

int pmProjectManager::CompareItems(pmDocument* doc1, pmDocument* doc2, int col)
{
    switch (col)
    {
        case 0:
        {
            // Name
            const wxString& name1 = doc1->GetName();
            const wxString& name2 = doc2->GetName();

            if (name1 == name2)
                return 0;
            else if (name1 < name2)
                return -1;
            else
                return 1;
            break;
        }
        case 1:
        {
            // Date
            wxDateTime date1 = doc1->GetCreationDate();
            wxDateTime date2 = doc2->GetCreationDate();

            if (date1 == date2)
                return 0;
            else if (date1 < date2)
                return -1;
            else
                return 1;
            break;
        }
        case 2:
        {
            // Path
            wxString path1 = doc1->GetParentPath();
            wxString path2 = doc2->GetParentPath();

            if (path1 == path2)
                return 0;
            else if (path1 < path2)
                return -1;
            else
                return 1;
            break;
        }
    }
    return 0;
}

// Save a list of project filenames
void pmProjectManager::SaveProjects()
{
    wxArrayString& stringList = GetProjectFiles();
    stringList.Clear();

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        wxString file(project->GetFilename());

        stringList.Add(file);

        node = node->GetNext();
    }
}

// Load last-loaded project file
bool pmProjectManager::LoadProjects()
{
    wxArrayString& stringList = GetProjectFiles();
    int n = stringList.GetCount();
    int i;
    for (i = 0; i < n; i++)
    {
        wxString name = stringList[i];
        if (wxFileExists(name))
        {
            Open(name, FALSE);
        }
    }
    return (n > 0);
}

/// Load last project in the file history, returning FALSE if
/// there were none.
bool pmProjectManager::LoadLastProject()
{
    if (m_fileHistory.GetCount() > 0)
    {
        if (wxFileExists(m_fileHistory.GetHistoryFile(0)))
            return Open(m_fileHistory.GetHistoryFile(0)) != NULL;
        else
            return FALSE;
    }
    return FALSE;
}

pmDocument* pmProjectManager::CreateNewDocument(const wxString& title, wxClassInfo* info,
    pmDocument* parentDoc, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName)
{
    return CreateNewDocument(title, FindTemplateByInfo(info), parentDoc, multiDocContainer, displayName);
}

pmDocument* pmProjectManager::CreateNewDocument(const wxString& title, pmDocumentTemplate* docTemplate,
    pmDocument* parentDoc, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName)
{
    pmDocument* doc = docTemplate->CreateDocumentForName(displayName);
    wxString errMsg;
    if (!docTemplate->CanCreateAsChild(parentDoc, doc, title, displayName, errMsg))
    {
        MsgBox(errMsg, _("Document Creation Problem"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
        delete doc;
        return NULL;
    }

    if (!doc)
        return (pmDocument*) NULL;

    doc->SetName(title);

    if (doc)
    {
        doc->SetProject(parentDoc->GetProject());
        if (!doc->CreateNewDocument()) // Create new file etc.
        {
            delete doc;
            return NULL;
        }
        parentDoc->AddChild(doc);

        if (multiDocContainer)
        {
            AssociateDocument(GetTreeCtrl(), doc, parentDoc);
            DisplayDocument(doc, multiDocContainer, TRUE);
        }
        docTemplate->OnNewDocument(parentDoc, doc);

        parentDoc->GetProject()->SetModified(TRUE);
    }
    return doc;
}

// Update the views in case the toolbar was (un)shown, etc.
void pmProjectManager::UpdateViewLayouts()
{
    bool show = TRUE;
    pmGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);
    // wxObjectList::compatibility_iterator node = m_views.GetFirst();
    wxObjectList::compatibility_iterator node = pmView::GetViews().GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        pmContainerWindow* container = view->GetContainerWindow();
        if (container)
        {
            wxBestToolBar* toolbar = view->GetToolbar();

            if (toolbar && (toolbar->IsShown() != show))
            {
                toolbar->Show(show);
            }

            wxSizeEvent event;
            container->OnSize(event);
        }
        node = node->GetNext();
    }
}

// Tree editing operations

bool pmProjectManager::TreePasteBefore()
{
    if (!TreeCanPasteBefore())
        return FALSE;

    return (NULL != PasteNote(GetSelectedDocument()->GetParent(), GetSelectedDocument()));
}

bool pmProjectManager::TreePasteAfter()
{
    if (!TreeCanPasteAfter())
        return FALSE;

    pmDocument* nextDoc = FindNextSibling(GetSelectedDocument());
    return (NULL != PasteNote(GetSelectedDocument()->GetParent(), nextDoc));
}

bool pmProjectManager::TreePasteAsChild()
{
    if (!TreeCanPasteAsChild())
        return FALSE;

    return (NULL != PasteNote(GetSelectedDocument(), NULL));
}

bool pmProjectManager::TreeSwapPrevious()
{
    if (!TreeCanSwapPrevious())
        return FALSE;

    return FALSE;
}

bool pmProjectManager::TreeSwapNext()
{
    if (!TreeCanSwapNext())
        return FALSE;

    return FALSE;
}

bool pmProjectManager::TreeCut()
{
    if (!TreeCanCut())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();
    return CutNote(doc);
}

bool pmProjectManager::TreeDelete()
{
    if (!TreeCanDelete())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();
    return DeleteNote(doc);
}

bool pmProjectManager::TreeCopy()
{
    if (!TreeCanCopy())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();
    return CopyNote(doc);
}

bool pmProjectManager::TreeRename()
{
    if (!TreeCanRename())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();
    return RenameDocument(doc);
}

bool pmProjectManager::TreeCanPasteBefore()
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc || !doc->GetParent())
        return FALSE;

    return CanPasteNote(doc->GetParent(), doc);
}

bool pmProjectManager::TreeCanPasteAfter()
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc)
        return FALSE;

    pmDocument* nextDoc = FindNextSibling(doc);
    if (!doc->GetParent())
        return FALSE;

    return CanPasteNote(doc->GetParent(), nextDoc);
}

bool pmProjectManager::TreeCanPasteAsChild()
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc)
        return FALSE;

    return CanPasteNote(doc, NULL);
}

bool pmProjectManager::TreeCanSwapPrevious()
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc)
        return FALSE;

    return FALSE;
}

bool pmProjectManager::TreeCanSwapNext()
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc)
        return FALSE;

    return FALSE;
}

bool pmProjectManager::TreeCanCut()
{
    pmDocument* doc = GetSelectedDocument();
    return CanCutNote(doc);
}

bool pmProjectManager::TreeCanDelete()
{
    pmDocument* doc = GetSelectedDocument();
    return CanDeleteNote(doc);
}

bool pmProjectManager::TreeCanCopy()
{
    pmDocument* doc = GetSelectedDocument();
    return CanCopyNote(doc);
}

bool pmProjectManager::TreeCanRename()
{
    pmDocument* doc = GetSelectedDocument();
    return CanRenameDocument(doc);
}

///// Tree clipboard operations

// Cut document (remove from hierarchy and store in clipboard)
bool pmProjectManager::CutNote(pmDocument* doc)
{
    return doc->Cut();
}

// Delete document (remove from hierarchy)
bool pmProjectManager::DeleteNote(pmDocument* doc)
{
    return doc->Delete();
}

// Copy document (store in clipboard)
bool pmProjectManager::CopyNote(pmDocument* doc)
{
    return doc->Copy();
}

// Rename document
bool pmProjectManager::RenameDocument(pmDocument* doc)
{
    if (CanRenameDocument(doc))
    {
        wxString title = doc->GetName();
        wxString ans = wxGetTextFromUser(_("Please enter a new title."), _("Rename document"),
            title);
        if (!ans.IsEmpty() && title != ans)
        {
            doc->GetView()->OnChangeTitle(ans);
        }
        return true;
    }
    else
        return false;
}

// Paste contents of tree clipboard at the specified position.
pmDocument* pmProjectManager::PasteNote(pmDocument* parent, pmDocument* insertAt)
{
    if (CanPasteNote(parent, insertAt))
    {
        pmDocument* newDoc = m_treeClipboard->DeepClone();
        if (newDoc)
        {
            newDoc->SetProject(parent->GetProject());
            newDoc->Paste(parent, insertAt);
            return newDoc;
        }
        else
        {
            pmDocument* doc = m_treeClipboard;
            m_treeClipboard->Paste(parent, insertAt);
            m_treeClipboard = NULL;
            return doc;
        }
    }
    return NULL;
}

// Can we paste a note at this position in the tree?
bool pmProjectManager::CanPasteNote(pmDocument* parent, pmDocument* insertAt)
{
    // TODO:
    // if we do paste into another project, we must copy/move files to new location
    // (eventually extend it to copy notes).

    if (!m_treeClipboard)
        return FALSE;

    return m_treeClipboard->CanPaste(parent, insertAt);
}

// Can we cut a note at this position?
bool pmProjectManager::CanCutNote(pmDocument* doc)
{
    return (doc && doc->CanCut());
}

// Can we delete a note at this position?
bool pmProjectManager::CanDeleteNote(pmDocument* doc)
{
    return (doc && doc->CanDelete());
}

// Can we copy a note at this position?
bool pmProjectManager::CanCopyNote(pmDocument* doc)
{
    return (doc && doc->CanCopy());
}

// Can we rename this document?
bool pmProjectManager::CanRenameDocument(pmDocument* doc)
{
    return (doc && doc->GetParent() && !doc->GetLocked() && doc->GetView() != NULL);
}

// Clear the clipboard
void pmProjectManager::ClearClipboard()
{
    if (m_treeClipboard)
    {
        wxASSERT_MSG( (m_treeClipboard->GetParent() == (pmDocument*) NULL), _T("Parent must be NULL when clearing clipboard!") );

        m_treeClipboard->DeleteDocument();
        m_treeClipboard = (pmDocument*) NULL;
        m_clipboardProject = (pmProject*) NULL;
    }
}

// Clear the clipboard if the contents are associated with
// this project
void pmProjectManager::ClearClipboardIfFromProject(pmProject* project)
{
    if (project == m_clipboardProject)
    {
        ClearClipboard();
    }
}

/// Set the internal clipboard
void pmProjectManager::SetClipboard(pmDocument* doc)
{
    if (doc)
    {
        m_treeClipboard = doc;
        m_clipboardProject = doc->GetProject();

        // Flag associated physical files for deletion:
        // but not if we're in a drag operation.
        if (!GetPasteInDrag())
            m_treeClipboard->PurgeFiles(m_clipboardProject);
    }
    else
    {
        m_treeClipboard = NULL;
        m_clipboardProject = NULL;
    }
}


//// Import operations

// Can we import into the currently selected document?
bool pmProjectManager::CanImport() const
{
    pmDocument* doc = GetSelectedDocument();
    if (!doc)
        return FALSE;

    // View can be NULL, surely?
//    wxASSERT_MSG( (doc->GetView() != NULL), _T("View can't be NULL in CanImport"));

    if (!doc->GetView())
        return FALSE;

    return doc->GetView()->CanImport();
}

// Ask the selected view to do an import operation
bool pmProjectManager::Import(wxWindow* parent)
{
    if (CanImport())
    {
        return GetSelectedDocument()->GetView()->Import(parent);
    }
    else
        return FALSE;
}

// Explore the project folder using Windows Explorer
bool pmProjectManager::CanExplore()
{
#ifdef __WXMSW__
    pmProject* project = GetSelectedProject();
    return (project != NULL);
#else
    return FALSE;
#endif
    return TRUE;
}

bool pmProjectManager::Explore()
{
#ifdef __WXMSW__
    pmProject* project = GetSelectedProject();
    if (project == NULL)
        return FALSE;
    wxString path(project->GetFilename());
    if (path != wxEmptyString)
    {
        path = wxPathOnly(path);
        wxExecute(wxString(_T("explorer.exe ")) + path);
    }

#else
    MsgBox(_("Sorry, this feature only implemented under Windows."), GetAppTitle(), wxOK|wxICON_EXCLAMATION);
    return FALSE;
#endif
    return TRUE;
}

// View the project properties
bool pmProjectManager::CanViewProjectProperties()
{
    pmProject* project = GetSelectedProject();
    return (project != NULL);
}

bool pmProjectManager::ViewProjectProperties(wxWindow* parent)
{
    pmProject* project = GetSelectedProject();
    if (project == NULL)
        return FALSE;

    wxString msg;
    msg = _("Project name: ");
    msg += project->GetProjectName();
    msg += wxT("\n");
    msg += _("Filename: ");
    msg += project->GetFilename();
    MsgBox(msg, _("Project Properties"), wxOK|wxICON_INFORMATION, parent);

    return TRUE;
}

// Export the project as HTML
bool pmProjectManager::CanExportHTML()
{
    pmProject* project = GetSelectedProject();
    return (project != NULL);
}

bool pmProjectManager::ExportHTML()
{
    pmProject* project = GetSelectedProject();
    if (project == NULL)
        return FALSE;

    return project->ExportHTML();
}

/// Creates the document context menu.
wxMenu* pmProjectManager::CreateDocumentContextMenu(pmDocument* doc)
{
    return doc->CreateMenu();
}

/// Can we sort children?
bool pmProjectManager::CanSortChildren() const
{
    pmDocument* selDocument = GetSelectedDocument();
    return (selDocument && selDocument->IsFolder() && GetSelectedProject());
}

/// Sort children
void pmProjectManager::SortChildren()
{
    pmDocument* selDocument = GetSelectedDocument();
    if (selDocument && selDocument->IsFolder() && GetSelectedProject())
    {
        GetSelectedProject()->SortByTitle(selDocument, true /* sort folders */);
    }
}


/*
 * View an HTML file: Windows only at present
 */

void pmProjectManager::ViewHTMLFile(const wxString& url)
{
    pmViewHTMLFile(url);
}

//// Document template operations
void pmProjectManager::AddTemplate(pmDocumentTemplate* docTemplate)
{
    m_documentTemplates.Append(docTemplate);
}

pmDocumentTemplate* pmProjectManager::FindTemplateByInfo(wxClassInfo* docInfo)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();
        if (t->GetDocInfo() == docInfo)
            return t;
        node = node->GetNext();
    }
    return (pmDocumentTemplate*) NULL;
}

pmDocumentTemplate* pmProjectManager::FindTemplateByType(const wxString& typeName)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();
        if (t->GetTypeName() == typeName)
            return t;
        node = node->GetNext();
    }
    return (pmDocumentTemplate*) NULL;
}

pmDocumentTemplate* pmProjectManager::FindTemplateByExtension(const wxString& ext)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();
        if (t->GetDefaultExtension() == ext)
            return t;
        node = node->GetNext();
    }
    return (pmDocumentTemplate*) NULL;
}

pmDocumentTemplate* pmProjectManager::FindTemplateByDisplayName(const wxString& displayName)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();
        if (t->GetDisplayName() == displayName)
            return t;
        node = node->GetNext();
    }
    return (pmDocumentTemplate*) NULL;
}

void pmProjectManager::ClearTemplates()
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();
        delete t;
        node = node->GetNext();
    }
    m_documentTemplates.Clear();
}

void pmProjectManager::AddIcon(const wxString& name, const wxIcon& icon)
{
   int index = (int) (long) m_imageListMapping.Get(name);
   if (index != 0)
   {
      // Error: what to do if the string already exists?
      return;
   }
   index = m_imageList.Add(icon);
   m_imageListMapping.Put(name, (wxObject*) (long) index);
}


// Finds the index in the image list, from the given icon name.
// This function will normally only be used internally by the framework.
int pmProjectManager::FindIconIndex(const wxString& name) const
{
    int index = (int) (long) m_imageListMapping.Get(name);
    return index;
}

// Override to provide user customization
bool pmProjectManager::GetConfigValue(const wxString& name, wxVariant& value)
{
    return FALSE;
}

bool pmProjectManager::GetConfigValue(const wxString& name, bool& value)
{
    if (GetConfig())
    {
        return GetConfig()->Read(name, & value);
    }
    else
    {
        // Backward compatibility
        wxVariant variant;
        if (GetConfigValue(name, variant))
        {
            value = variant.GetBool();
            return TRUE;
        }
        else
            return FALSE;
    }
}

bool pmProjectManager::GetConfigValue(const wxString& name, wxString& value)
{
    if (GetConfig())
    {
        return GetConfig()->Read(name, & value);
    }
    else
    {
        // Backward compatibility
        wxVariant variant;
        if (GetConfigValue(name, variant))
        {
            value = variant.GetString();
            return TRUE;
        }
        else
            return FALSE;
    }
}

bool pmProjectManager::GetConfigValue(const wxString& name, long& value)
{
    if (GetConfig())
    {
        return GetConfig()->Read(name, & value);
    }
    else
    {
        // Backward compatibility
        wxVariant variant;
        if (GetConfigValue(name, variant))
        {
            value = variant.GetLong();
            return TRUE;
        }
        else
            return FALSE;
    }
}

bool pmProjectManager::GetConfigValue(const wxString& name, int& value)
{
    if (GetConfig())
    {
        return GetConfig()->Read(name, & value);
    }
    else
    {
        // Backward compatibility
        wxVariant variant;
        if (GetConfigValue(name, variant))
        {
            value = (int) variant.GetLong();
            return TRUE;
        }
        else
            return FALSE;
    }
}

wxVariant pmProjectManager::GetConfigValueVariant(const wxString& name, const wxVariant& defaultValue)
{
    wxVariant val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

bool pmProjectManager::GetConfigValueBool(const wxString& name, bool defaultValue)
{
    bool val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

wxString pmProjectManager::GetConfigValueString(const wxString& name, const wxString& defaultValue)
{
    wxString val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

long pmProjectManager::GetConfigValueLong(const wxString& name, long defaultValue)
{
    long val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

int pmProjectManager::GetConfigValueInt(const wxString& name, int defaultValue)
{
    int val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

bool pmProjectManager::SetConfigValue(const wxString& name, bool value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return FALSE;
}

bool pmProjectManager::SetConfigValue(const wxString& name, const wxString& value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return FALSE;
}

bool pmProjectManager::SetConfigValue(const wxString& name, long value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return FALSE;
}

bool pmProjectManager::SetConfigValue(const wxString& name, int value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return FALSE;
}

void pmProjectManager::SetMultiDocumentMode(bool mode)
{
    m_multiDocumentMode = mode;

    wxFrame* topFrame = GetMainFrame();
    if (topFrame && GetMultiDocumentContainerWindowForFrame(topFrame))
        GetMultiDocumentContainerWindowForFrame(topFrame)->SetMultipleDocumentMode(mode);    
}

/// Saves config; first the project manager's internal data,
/// then each module's.
bool pmProjectManager::SaveConfig(wxConfigBase& config)
{
    // wxLogDebug(wxT("Saving frame size %d, %d"), m_mainWindowRect.GetSize().x, m_mainWindowRect.GetSize().y);

    config.Write(wxT("Windows/MainWindowX"), (long) m_mainWindowRect.x);
    config.Write(wxT("Windows/MainWindowY"), (long) m_mainWindowRect.y);
    config.Write(wxT("Windows/MainWindowWidth"), (long) m_mainWindowRect.width);
    config.Write(wxT("Windows/MainWindowHeight"), (long) m_mainWindowRect.height);
    config.Write(wxT("Windows/MainWindowStatus"), (long) m_mainWindowStatus);
    config.Write(wxT("Windows/WorkspaceSplitterSize"), (long) m_projectWorkspaceSplitterSize);
    config.Write(wxT("Windows/TopLevelSplitterSize"), (long) m_topLevelSplitterSize);
    config.Write(wxT("View/MultiDocumentMode"), m_multiDocumentMode);

    config.Write(wxT("FindReplace/FindText"), m_findData.GetFindString());    
    config.Write(wxT("FindReplace/ReplaceText"), m_findData.GetReplaceString());
    config.Write(wxT("FindReplace/FindReplaceFlags"), m_findData.GetFlags());

    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->SaveConfig(config);
    }

    return TRUE;
}

bool pmProjectManager::SaveConfig()
{
    wxConfigBase *pConfig = GetConfig();
    if (pConfig )
        return SaveConfig(*pConfig );

    return FALSE;
}

/// Loads config; first the project manager's internal data,
/// then each module's.
bool pmProjectManager::LoadConfig(wxConfigBase& config)
{
    if (!config.Read(wxT("Windows/MainWindowX"), & m_mainWindowRect.x))
    {
        m_mainWindowRect = m_initialMainWindowRect;

        if (m_mainWindowRect == wxRect(-1, -1, -1, -1))
        {
            // Set the initial main window rect
            wxDisplay display;
            wxRect displayRect = display.GetClientArea();
            wxSize displaySz = displayRect.GetSize();
            if (displaySz.y <= 600)
                m_mainWindowRect = displayRect;
            else
            {
                wxSize sz;
                sz.x = (int) (displaySz.x * 0.8);
                sz.y = (int) (displaySz.y * 0.8);
                
                int x = (displaySz.x - sz.x)/2;
                int y = (displaySz.y - sz.y)/2;
                
                m_mainWindowRect.SetPosition(wxPoint(x, y));
                m_mainWindowRect.SetSize(sz);
            }
        }
    }

    config.Read(wxT("Windows/MainWindowY"), & m_mainWindowRect.y);

    // In some circumstances the window position can be saved as strange negative numbers, e.g.
    // 0xffff8300, so make sure it's visible.
    if (m_mainWindowRect.x < 0)
        m_mainWindowRect.x = 0;
    if (m_mainWindowRect.y < 0)
        m_mainWindowRect.y = 0;

    config.Read(wxT("Windows/MainWindowWidth"), & m_mainWindowRect.width);
    config.Read(wxT("Windows/MainWindowHeight"), & m_mainWindowRect.height);
    config.Read(wxT("Windows/MainWindowStatus"), & m_mainWindowStatus);

    config.Read(wxT("Windows/WorkspaceSplitterSize"), & m_projectWorkspaceSplitterSize);
    config.Read(wxT("Windows/TopLevelSplitterSize"), & m_topLevelSplitterSize);
    config.Read(wxT("View/MultiDocumentMode"), & m_multiDocumentMode);
    
    wxString findText, replaceText;
    int findFlags = wxFR_DOWN;
    config.Read(wxT("FindReplace/FindText"), &findText);    
    config.Read(wxT("FindReplace/ReplaceText"), &replaceText);
    config.Read(wxT("FindReplace/FindReplaceFlags"), &findFlags);
    m_findData.SetFindString(findText);
    m_findData.SetReplaceString(replaceText);
    m_findData.SetFlags(findFlags);
    // Make sure there is a system wide default for the following find/replace stuff.
    bool btemp;
    if (!GetConfigValue(wxT("FindReplace/WrapFind"), btemp))
    {
        SetConfigValue(wxT("FindReplace/WrapFind"), TRUE);
        SetConfigValue(wxT("FindReplace/DocWrapFind"), FALSE);
        SetConfigValue(wxT("FindReplace/DocWrapReplace"), FALSE);
    }

    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->LoadConfig(config);
    }

    return TRUE;
}

bool pmProjectManager::LoadConfig()
{
    wxConfigBase *pConfig = GetConfig();
    if (pConfig )
        return LoadConfig(*pConfig );

    return FALSE;
}

/// Override to customize fonts
wxFont pmProjectManager::GetStandardFont(int id)
{
    switch (id)
    {
    case pmFONT_MULTILINE_TEXT:
        return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    case pmFONT_TITLE:
        return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    }
    return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
}

/// Override to customize colours
wxColour pmProjectManager::GetStandardColour(int id)
{
    switch (id)
    {
    case pmCOLOUR_TITLEBAR:
        return GetDocumentTitleColour();
    case pmCOLOUR_BACKGROUND:
        return wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
    default:
        break;
    }
    return wxColour();
}

/// Refreshes the appearance for visible document(s)
void pmProjectManager::RefreshAppearance()
{
    // get all shown views
#if 1
    wxObjectList::compatibility_iterator node = pmView::GetViews().GetFirst();
    //wxObjectList::compatibility_iterator node = m_views.GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        // if (view->GetDocument())
        {
            view->RefreshAppearance();
        }

        node = node->GetNext();
    }

#else    
    if (GetSelectedDocument() && GetSelectedDocument()->GetView())
        GetSelectedDocument()->GetView()->RefreshAppearance();
#endif
}

/// Override to customize terminology
wxString pmProjectManager::GetStandardTerminology(int id, bool capitalizeFirst)
{
    wxString str;
    switch (id)
    {
    case pmTERMINOLOGY_PROJECTS:
        str = _("projects");
        break;
    case pmTERMINOLOGY_PROJECT:
        str = _("project");
        break;
    case pmTERMINOLOGY_DOCUMENTS:
        str = _("documents");
        break;
    case pmTERMINOLOGY_DOCUMENT:
        str = _("document");
        break;
    default:
        break;
    }
    if (capitalizeFirst && !str.IsEmpty())
    {
        str[0] = wxToupper(str[0]);
    }
    return str;
}


/// Get the icon resource name for the given art id
wxString pmProjectManager::GetHTMLIconName(const wxString& artId)
{
    if (artId == pmART_FOLDER_ICON_ID)
        return wxT("folder.gif");
    else if (artId == pmART_IMAGE_ICON_ID)
        return wxT("image.gif");
    else if (artId == pmART_TEXT_ICON_ID)
        return wxT("text.gif");
    else if (artId == pmART_URL_ICON_ID)
        return wxT("url.gif");
    else if (artId == pmART_PROJECT_ICON_ID)
        return wxT("project.gif");
    else if (artId == pmART_SHORTCUT_ICON_ID)
        return wxT("shortcut.gif");
    else
        return wxT("none.gif");
}

/// Clears the file history.
void pmProjectManager::ClearFileHistory()
{
    while (GetFileHistory().GetCount() > 0)
        GetFileHistory().RemoveFileFromHistory(0);
}

/// Handle save failure for a document
pmSaveFailureHandlingType pmProjectManager::OnDocumentSaveFailure(pmDocument* doc, const wxString& filename)
{
    wxWindow* parent = GetMainFrame();
    if (doc->GetView() && doc->GetView()->GetContainerWindow())
        parent = wxGetTopLevelParent(doc->GetView()->GetContainerWindow());

    wxString msg(wxString::Format(_("Could not save %s.\nReturn (Yes), continue anyway (No), or cancel this operation (Cancel)?"), filename.c_str()));
    int ans = MsgBox(msg, _("Saving Problem"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxCANCEL)
        return pmSaveFailureCancel;
    else if (ans == wxYES)
        return pmSaveFailureRetry;
    else
        return pmSaveFailureContinue;
}

/// Handle save failure for a project
pmSaveFailureHandlingType pmProjectManager::OnProjectSaveFailure(pmProject* WXUNUSED(project), const wxString& filename)
{
    wxWindow* parent = GetMainFrame();

    wxString msg(wxString::Format(_("Could not save %s.\nReturn (Yes), continue anyway (No), or cancel this operation (Cancel)?"), filename.c_str()));
    int ans = MsgBox(msg, _("Saving Problem"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxCANCEL)
        return pmSaveFailureCancel;
    else if (ans == wxYES)
        return pmSaveFailureRetry;
    else
        return pmSaveFailureContinue;
}

// Message box that closes splash screen if necessary
int pmProjectManager::MsgBox(const wxString& message, const wxString& caption, long style, wxWindow *parent, int x, int y)
{
    return wxMessageBox(message, caption, style, parent, x, y);
}

// Launch file or document. This is the default implementation, and will need
// overriding for realistic behaviour.
int pmProjectManager::ExecuteFile(const wxString& location, wxWindow* parentWindow)
{
    return wxExecute(location);
}
