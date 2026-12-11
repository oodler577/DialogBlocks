/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojman.cpp
// Purpose:     Project management classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxprojman.cpp,v 1.45 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/tokenzr.h>
#include <wx/config.h>
#include <wx/file.h>
#include <wx/wfstream.h>
#include <wx/variant.h>
#include <wx/notebook.h>
#include <wx/sysopt.h>
#include <wx/display.h>

#include "fileutils/fileutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxreportctrl.h"
#include "pixie/pxsplitwin.h"
#include "pixie/pxtextnote.h"
#include "pixie/pxfolder.h"
#include "pixie/pxcontain.h"
#include "pixie/pxroot.h"
#include "pixie/pxframe.h"
#include "pixie/pxproject.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxutils.h"
#include "pixie/pxdialogs.h"
#include "pixie/pxmodule.h"
#include "pixie/pxstorage_file.h"
#include "pixie/pxprojecttemplate.h"
#include "pixie/pxmultipledocselectiondialog.h"

#include "uiutils/uitheme.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"

#ifdef __WXMSW__
#include <windows.h>
#include <wininet.h>
#endif

#if !defined(__WXMAC__) && !defined(__FreeBSD__)
#include "malloc.h"
#endif

/*
 * pxProjectManager: manages projects. There is one project loaded at a time,
 * and one filename associated with a project (though in theory some tools may decide
 * to write separate files for certain data).
 */

IMPLEMENT_DYNAMIC_CLASS(pxProjectManager, wxObject)
IMPLEMENT_CLASS(pxSearchData, wxObject)

pxProjectManager* pxProjectManager::sm_projectManager = NULL;

int pxProjectManager::sm_processEventStyle = pxEVENT_PROCESSEVENT_NEW;

pxProjectManager::pxProjectManager() /* : m_imageList(16, 16) , m_imageListMapping(wxKEY_STRING) */

{
    //m_imageListManager.CreateImageList(wxSize(16, 16));
    m_lastActiveProject = NULL;
    m_uiTheme = NULL;
    m_useSeparateDataFolder = false;
    m_projectCounter = 1;
    sm_projectManager = this;
    m_rootNode = NULL;
    m_contextDocument = NULL;
    m_rootView = (pxView*) NULL;
    m_searchPosition = (wxObjectList::compatibility_iterator) NULL;
    m_treeClipboard = (pxDocument*) NULL;
    m_clipboardProject = (pxProject*) NULL;
    m_titleStyle = pxTITLE_STYLE_SHADOW|pxTITLE_STYLE_CENTRE|pxTITLE_STYLE_BORDERS|pxTITLE_STYLE_BOLD;

    m_projectNavigator = NULL;
    //m_treeCtrl = NULL;
    m_listCtrl = NULL;
    m_splitterWindow = NULL;
    m_topLevelSplitterWindow = NULL;
    m_outputWindow = NULL;
    m_welcomeWindow = NULL;
    m_workspaceWindow = NULL;
    m_htmlPrinting = NULL;
    m_tabContextMenu = NULL;
    m_globalDocumentTemplates = NULL;
    m_multiDocumentMode = true;

    // Persistent settings
    m_mainWindowStatus = pxSHOW_STATUS_NORMAL;

    //  By default, get the initial size from the display size.
    m_initialMainWindowRect = wxRect(-1, -1, -1, -1);

    m_mainWindowRect = m_initialMainWindowRect;
    m_projectWorkspaceSplitterSize = 200;
    m_topLevelSplitterSize = 300;

    m_config = NULL;
    m_deleteConfig = true;
    m_useFilenameAsTitle = false;

    m_maxTabs = 40;

    m_documentTitleColour = wxColour(140, 172, 179); // blue-grey
    m_createClientAreaNotebook = false;

    m_previewSize = wxSize(128, 128);

    m_ioMethod = pxFILE_IO_ASCII;

    m_promptForAllModifiedDocumentsOnClose = false;

    m_pasteInDrag = false;
    m_mainFrame = NULL;

    m_dockingAllowed = true;

    m_autoSetFrameTitle = true;

    m_exportFlags = 0;

#if pxUSE_AUI // && defined(__WXMAC__)
    m_auiFrameManager.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
#endif

    m_autoSave = true;
    m_lastTryAutoSaveTime = 0;
    m_autoSaveInterval = 5; // Interval in minutes
    m_autoBackup = false;

    m_projectClosing = false;
    m_logging = false;

    m_thumbnailSize = wxSize(120, 120);

    m_keepDocumentsInMemory = false;
    m_useFileLocking = false;
    m_projectStructureUndo = false;

    m_documentIcons = true;
}

pxProjectManager::~pxProjectManager()
{
    ClearSearchResults();
    ClearAllViews();

    // Clipboard should have been emptied by virtue of closing a project
    wxASSERT_MSG( (m_treeClipboard == (pxDocument*) NULL), _T("Clipboard should be empty in ~pxProjectManager()") );

//    ClearClipboard();

    delete m_rootNode;

    ClearTemplates();

    if (m_deleteConfig)
    {
        delete m_config;
        m_config = NULL;
    }

    delete m_projectNavigator;
}

// Initialize the project manager, before any UI
// has been created.
bool pxProjectManager::Initialize(const wxString& appDir)
{
    m_appDir = appDir;

    m_tabContextMenu = new wxMenu;
    m_tabContextMenu->Append(pxID_NEW_TAB, _("New &Tab"));
    m_tabContextMenu->AppendSeparator();
    m_tabContextMenu->AppendCheckItem(pxID_STICKY_TAB, _("&Sticky"));
    m_tabContextMenu->Append(pxID_CLOSE_TAB, _("&Close Tab"));
    m_tabContextMenu->Append(pxID_CLOSE_OTHER_TABS, _("Close &Other Tabs"));
    m_tabContextMenu->Append(pxID_CLOSE_DOCUMENT_ONLY, _("Close &Document Only"));

    m_globalDocumentTemplates = new pxProjectTemplate;
    m_globalDocumentTemplates->SetDisplayName(wxT("Global"));

    pxModule::RegisterModules();
    pxModule::InitializeModules();

    if (!m_rootNode)
        m_rootNode = CreateRootNode();

    return true;
}

// Set the optionally-themed dock art for the frame manager
void pxProjectManager::SetDockArt()
{
#if pxUSE_AUI
    if (GetUITheme() && GetUITheme()->IsEnabled())
    {
        m_auiFrameManager.SetArtProvider(GetUITheme()->GetAuiDockArt());
    }
#endif    
}

void pxProjectManager::Cleanup()
{
    pxModule::CleanUpModules();
    pxProject::CleanUpHandlers();

    if (GetConfig())
    {
#if 0
        if (IsLogging())
            wxLogMessage(wxT("Flushing settings to disk."));
#endif
        GetConfig()->Flush();
    }

    delete m_tabContextMenu;
    m_tabContextMenu = NULL;

    DeleteTemporaryFiles();
}

/// Returns the main frame, as set by the app, otherwise the top level window
wxFrame* pxProjectManager::GetMainFrame()  const
{
    if (m_mainFrame)
        return m_mainFrame;
    else
        return wxDynamicCast(wxTheApp->GetTopWindow(), wxFrame);
}

/// Create the main UI elements for the main frame, excluding
/// menubar, statusbar.
bool pxProjectManager::CreateMainFrameElements(pxFrame* parent, int uiStyle)
{
#if pxUSE_AUI
    GetAuiManager().SetManagedWindow(parent);
#endif

    parent->GetFrameEventHandler()->SetMainFrame(true);

    if (uiStyle & pxUI_CLIENT_AREA_NOTEBOOK)
        m_createClientAreaNotebook = true;

    wxWindow* topParentWindow = NULL;

#if pxUSE_AUI
    topParentWindow = parent;
#endif

    CreateMenuBar(parent, false);
    CreateToolBar(parent, false);

#if !pxUSE_FRAME_MANAGED_TOOLBAR
    wxToolBar* toolBar = parent->GetFrameToolBar();
    GetAuiManager().AddPane(toolBar, wxAuiPaneInfo().ToolbarPane().Name(wxT("Main Toolbar")).Gripper(false).Caption(wxT("Main Toolbar")).
                  Top().PaneBorder(false).CaptionVisible(false).Dockable(false).Fixed());
#endif

    if (uiStyle & pxUI_OUTPUT_WINDOW)
    {
#if !pxUSE_AUI
        // The top-level, main window/output splitter window
        m_topLevelSplitterWindow = new pxSplitterWindow(parent, -1, wxDefaultPosition, wxSize(600, 600),
            //        wxSP_3DSASH|wxSP_3DBORDER|wxCLIP_CHILDREN|wxNO_FULL_REPAINT_ON_RESIZE);
            wxCLIP_CHILDREN|wxSP_3DSASH /* |wxSP_3DBORDER */
#ifdef __WXMAC__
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

#if pxUSE_AUI
        GetAuiManager().AddPane(m_outputWindow, wxAuiPaneInfo().Name(wxT("Output")).MinSize(100,100).
                  Bottom().PaneBorder(false).CaptionVisible(false));
#endif
    }

    
#if !pxUSE_AUI
    // The Workspace/main windows splitter window
    pxSplitterWindow* splitterWindow = new pxSplitterWindow(m_topLevelSplitterWindow ? (wxWindow*) m_topLevelSplitterWindow : (wxWindow*) parent, -1, wxDefaultPosition, wxSize(600, 600),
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
    pxWorkspace* notebookWindow = new pxWorkspace(clientParent, this, -1, uiStyle, NULL /* GetImageList() */);
    SetWorkspaceWindow(notebookWindow);

#if pxUSE_AUI
    GetAuiManager().AddPane(notebookWindow, wxAuiPaneInfo().Name(wxT("Workspace")).
                  Left().PaneBorder(false).CaptionVisible(false).MinSize(100,100).BestSize(250,100));
#endif
    
    wxWindow* clientArea = NULL;
    wxUnusedVar(clientArea);
    
    pxClientNotebook* clientNotebook = NULL;
    if (CreateClientAreaNotebook())
    {
#if pxUSE_AUI
        long clientNotebookStyle = (wxAUI_NB_TAB_EXTERNAL_MOVE|wxAUI_NB_DEFAULT_STYLE|wxNO_BORDER) &
                         ~(wxAUI_NB_CLOSE_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_CLOSE_ON_ALL_TABS);

#else
        long clientNotebookStyle = wxCLIP_CHILDREN;
#endif

        clientNotebook = new pxClientNotebook(clientParent, pxID_WINDOW_CLIENT_AREA_NOTEBOOK, wxDefaultPosition, wxDefaultSize,
            clientNotebookStyle);
        clientParent = clientNotebook;
        parent->SetClientAreaNotebook(clientNotebook);
    }
    
    // The Document Container
    pxMultiDocumentContainerWindow* containerWindow = new pxMultiDocumentContainerWindow(GetMultiDocumentMode(), clientParent, -1, wxDefaultPosition, wxDefaultSize,
        wxCLIP_CHILDREN|wxNO_BORDER|wxNO_FULL_REPAINT_ON_RESIZE);
    parent->SetMultiDocumentContainerWindow(containerWindow);

#if pxUSE_AUI
    //if (CreateClientAreaNotebook())
    {
        GetAuiManager().AddPane(CreateClientAreaNotebook() ? (wxWindow*) parent->GetClientAreaNotebook() : (wxWindow*) containerWindow, wxAuiPaneInfo().Name(wxT("Client Area"))./* Caption(wxT("Client Area")). */
                  CentrePane().PaneBorder(false).CaptionVisible(false));
    }
#endif
    
    if (CreateClientAreaNotebook())
    {
        clientArea = clientNotebook;
        wxString documentsName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENTS);
        documentsName[0] = wxToupper(documentsName[0]);

        clientNotebook->AddPage(containerWindow, documentsName, true);
#ifdef __WXGTK__
        // AddPage sets to theme enabled, which we don't want
        containerWindow->SetThemeEnabled(false);
#endif

    }
    else
        clientArea = containerWindow;
    
#if !pxUSE_AUI
    splitterWindow->SplitVertically(notebookWindow, clientArea, m_projectWorkspaceSplitterSize);
#endif

#if pxUSE_AUI
    GetAuiManager().Update();
#endif

    return true;
}

/// Override to create an output window. By default, a text control is created.
wxWindow* pxProjectManager::CreateOutputWindow(wxFrame* WXUNUSED(frame), wxWindow* parent)
{
    return new wxTextCtrl(parent, pxID_OUTPUT_WINDOW, wxEmptyString, wxDefaultPosition, wxDefaultSize,
        wxTE_RICH2|wxTE_MULTILINE);
}

/// Queries the modules to add permanent items to the menubar.
bool pxProjectManager::CreateMenuBar(wxFrame* parent, bool undockedFrame)
{
	wxMenuBar* menuBar = new wxMenuBar;

    // Create the menu items
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->AddPermanentMenuItems(menuBar, undockedFrame);
    }

    parent->SetMenuBar(menuBar);

	return true;
}

IMPLEMENT_CLASS(pxToolBar, wxToolBar)

void pxToolBar::DoSetSize(int x, int y,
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
bool pxProjectManager::CreateToolBar(wxFrame* parent, bool undockedFrame)
{
    wxToolBar* toolBar = NULL;
#if !pxUSE_FRAME_MANAGED_TOOLBAR
    if (!undockedFrame)
    {
        pxFrame* f = wxDynamicCast(parent, pxFrame);
        // wxSystemOptions::SetOption(wxT("mac.toolbar.no-native"), 1);
        toolBar = new pxToolBar(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL|wxNO_FULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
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
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->AddPermanentToolBarItems(toolBar, undockedFrame);
    }

    // after adding the buttons to the toolbar, must call Realize() to reflect
    // the changes
    toolBar->Realize();

    return true;
}

void pxProjectManager::Test()
{
#ifdef __WXDEBUG__
    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        wxLogDebug(project->GetFilename());
        node = node->GetNext();
    }
#endif
}

// Temporary HTML file management
void pxProjectManager::AddTemporaryFile(const wxString& str)
{
    if (m_tempFiles.Index(str) == wxNOT_FOUND)
        m_tempFiles.Add(str);
}

void pxProjectManager::DeleteTemporaryFiles()
{
    int i;
    int count = m_tempFiles.GetCount();
    for (i = 0; i < count; i++)
    {
        wxString tempFile(m_tempFiles[i]);
        if (wxFileExists(tempFile))
            wxRemoveFile(tempFile);
    }
    m_tempFiles.Clear();
}

/// Clears the temporary files list
void pxProjectManager::ClearTemporaryFiles()
{
    m_tempFiles.Clear();
}

#define SUPRESS_RECURSIVE_DISPLAY 1

// Associate the document with a new view, create the windows etc.
bool pxProjectManager::DisplayDocument(pxDocument* doc, pxMultiDocumentContainerWindow* multiDocContainer, bool selectItem, pxDocument* childDoc)
{
    static bool s_InDisplayDocument = false;

    if (s_InDisplayDocument)
        return true;

    s_InDisplayDocument = true;

    if (doc->IsDisplayed())
    {
        wxASSERT(doc->GetView()->GetDocument() == doc);

        if (selectItem)
        {
#if SUPRESS_RECURSIVE_DISPLAY
            GetNavigator()->SetSuppressDisplay(true);
#endif
            if (childDoc)
            {
                GetNavigator()->SelectDocument(childDoc);
                GetNavigator()->EnsureDocumentVisible(childDoc);
            }
            else
            {
                GetNavigator()->SelectDocument(doc);
                GetNavigator()->EnsureDocumentVisible(doc);
            }
#if SUPRESS_RECURSIVE_DISPLAY
            GetNavigator()->SetSuppressDisplay(false);
#endif
        }

        if (doc->GetView() && !doc->GetView()->GetDocked())
        {
            // Bring undocked frame to the front
            doc->GetView()->GetUndockedFrame()->Show(true);
        }

        if (doc->GetView())
        {
            pxContainerWindow* container = doc->GetView()->GetContainerWindow();

            if (container->GetView() && container->GetView() != doc->GetView())
                container->GetView()->ShowWindows(false);

            doc->GetView()->ShowWindows(true);
            container->SetView(doc->GetView());

            multiDocContainer->ShowContainer(container);
            doc->GetView()->RefreshTitle();
        }
        CheckActiveProjectChange(doc->GetProject());
        s_InDisplayDocument = false;
        return true;
    }
    
    bool undocked = (multiDocContainer->FindFrame() && (multiDocContainer->FindFrame() != GetMainFrame()));

    pxContainerTabWindow* tabWin = NULL;

	pxContainerWindow* container =
        (doc->IsTransient() || !doc->IsViewable()) ? multiDocContainer->GetTransientContainer() :
        multiDocContainer->AllocateContainer(doc, undocked ? false : multiDocContainer->GetMultipleDocumentMode(),
            & tabWin);

    // First undisplay the currently displayed document, if any.
    pxView* view = (pxView*) NULL;
    bool reuseOldView = false;

    if (container->GetView() && (container->GetView()->GetDocument() == doc))
    {
        s_InDisplayDocument = true;

        if (tabWin)
            multiDocContainer->GetNotebook()->AddPage(tabWin, _("(untitled)"), true);

        CheckActiveProjectChange(doc->GetProject());

        return true; // Document is already being viewed, so return
    }

    view = doc->CreateViewObject();

    if (view)
    {
        // Now let's reuse the view.
        
        pxView* cachedView = container->FindCachedView(view); // If type not in cache, adds to cache
        
        if (cachedView != view)
        {
            // We're using a different view from the one we created,
            // so we delete the original and use the cached one.
            delete view;
            view = cachedView;
            
            reuseOldView = true; // The windows are already created
        }
        else
            reuseOldView = false; // The windows need to be created
        
        // Undisplay the original view, if any, but not destroying the view.
        // If the old view is the same type as the new one, don't hide the
        // windows: we can avoid flicker.
        
        pxView* viewToUndisplay = container->GetView();
        if (view->GetDocument())
            viewToUndisplay = view;

        if (viewToUndisplay)
        {
            bool hideWindows = (viewToUndisplay->GetClassInfo() != view->GetClassInfo());

            if (!viewToUndisplay->SaveBeforeUndisplay(viewToUndisplay->GetDocument()))
            {
                s_InDisplayDocument = false;
                if (tabWin)
                    multiDocContainer->GetNotebook()->AddPage(tabWin, _("(untitled)"), true);
                return false;
            }

            int flags = pxUNDISPLAY_REUSE_VIEW;
            if (hideWindows)
                flags |= pxUNDISPLAY_HIDE_WINDOWS;
            
            if (!UndisplayDocument(viewToUndisplay->GetDocument(), multiDocContainer, flags))
            {
                s_InDisplayDocument = false;
                if (tabWin)
                    multiDocContainer->GetNotebook()->AddPage(tabWin, _("(untitled)"), true);
                return false;
            }
        }

        if (view)
        {
            wxASSERT(view->GetDocument() == NULL);
        }
        
        wxASSERT_MSG( (view != (pxView*) NULL), _T("pxView must not be NULL in DisplayDocument"));

        // TODO: should this be omitted for the root node?
        if (!GetViews().Member(view))
            AddView(view);

        if (pxGetProjectManager().GetRootNode() == doc)
        {
            SetRootView(view);
        }
        
        view->SetDocument(doc);
        doc->SetView(view);
        container->SetView(view);
        view->SetContainerWindow(container);
        
        // A view may have become undocked as a result of being displayed
        // in the given container
        if (undocked)
        {
            view->SetDocked(false);
            view->SetUndockedFrame(wxDynamicCast(container->FindFrame(), pxFrame));
        }
        
        // Create the windows for the view
        if (!reuseOldView || !view->GetWindow())
            view->CreateWindows(container);

#if 0 // def __WXDEBUG__        
        int chk = _heapchk();
        if (chk != _HEAPOK)
            wxLogDebug(_("Problem with the heap."));
#endif

        // Fill controls with content, etc.
        {
            wxBusyCursor busy;
            view->Activate();
        }
        
        wxString title(GetFrameTitle(doc));
        
        if (!view->GetDocked())
        {
            if (pxGetProjectManager().GetAutoSetFrameTitle())
                view->GetUndockedFrame()->SetTitle(title);
        }
        else
        {
            if (pxGetProjectManager().GetAutoSetFrameTitle())
                ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(title);
        }
      
        // TODO
#if !pxUSE_AUI_TABS
        if (!doc->IsTransient() && multiDocContainer->GetMultipleDocumentMode() && multiDocContainer->GetNavigationBar())
        {
            multiDocContainer->GetNavigationBar()->OnNewDocument(multiDocContainer->GetContainerWindowIndex(container));
        }
#endif

        //multiDocContainer->ShowContainer(container, true, true);
        multiDocContainer->OnChangeDocumentTitle(view->GetDocument());
    }
    
    if (selectItem)
    {
        // Update the tree selection
        if (childDoc)
        {
            GetNavigator()->SelectDocument(childDoc);
            GetNavigator()->EnsureDocumentVisible(childDoc);
        }
        else
        {
            GetNavigator()->SelectDocument(doc);
            GetNavigator()->EnsureDocumentVisible(doc);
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

        view->OnInitialSize();

        if (tabWin)
            multiDocContainer->GetNotebook()->AddPage(tabWin, _("(untitled)"), true);

        multiDocContainer->ShowContainer(container, true, true);
        multiDocContainer->Update();
    }
    else
    {
        if (tabWin)
            multiDocContainer->GetNotebook()->AddPage(tabWin, _("(untitled)"), true);
    }

    s_InDisplayDocument = false;

    if (view)
    {
        pxModuleList::Node *node;
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            node->GetData()->OnActivateView(view);
        }
    }

    CheckActiveProjectChange(doc->GetProject());

    return true;
}

/// Override to append to the frame title
void pxProjectManager::CheckActiveProjectChange(pxProject* project)
{
    if (pxGetProjectManager().GetLastActiveProject() != project)
    {
        pxModuleList::Node *node;
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            node->GetData()->OnChangeActiveProject(pxGetProjectManager().GetLastActiveProject(), project);
        }
        
        pxGetProjectManager().SetLastActiveProject(project);
    }
}
    
/// Override to append to the frame title
wxString pxProjectManager::GetFrameTitle(pxDocument* doc)
{
    if (doc)
    {
        wxString title;
        if (doc->GetProject())
        {
            wxString name(wxFileNameFromPath(doc->GetProject()->GetFilename()));
            FileUtilities::StripExtension(name);
            title += name;
            if (doc->GetProject()->IsIndexModified() /* && !doc->GetProject()->GetProjectStorage()->IsSingleFileBasedStorage() */)
                title += wxT(" *");
            title += wxT(" - ");
        }
        title += GetAppTitle();
        if (doc->GetParent() && !doc->GetProject()->GetProjectStorage()->IsSingleFileBasedStorage())
        {
            title += wxT(" - [");
            title += doc->GetEffectiveName();
            if (doc->IsModified())
                title += wxT(" *");
            title += wxT("]");
        }

        return title;
    }
    else
        return GetAppTitle();
}

/// Returns the container window of the currently active window.
pxContainerWindow* pxProjectManager::GetCurrentContainerWindow()
{
    pxMultiDocumentContainerWindow* win = GetCurrentMultiDocumentContainerWindow();
    if (win)
        return win->GetCurrentContainer();
    else
        return NULL;
}

/// Returns the multi-doc container window of the currently active window.
pxMultiDocumentContainerWindow* pxProjectManager::GetCurrentMultiDocumentContainerWindow()
{
    wxFrame* frame = GetCurrentFrame();
    if (frame)
        return GetMultiDocumentContainerWindowForFrame(frame);
    else
        return NULL;
}

/// Returns the multi-doc container window for the given wxFrame. Overridable if you're
/// using a different frame class.
pxMultiDocumentContainerWindow* pxProjectManager::GetMultiDocumentContainerWindowForFrame(wxFrame* frame)
{
    pxFrame* f = wxDynamicCast(frame, pxFrame);
    if (f)
        return f->GetMultiDocumentContainerWindow();
    else
        return NULL;
}

/// Returns the currently active frame.
/// Warning: this can sometimes hang on Mac if within an OnActivate handler.
wxFrame* pxProjectManager::GetCurrentFrame()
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

bool pxProjectManager::DisplayDocument(pxDocument* doc, bool selectItem, pxDocument* childDoc)
{
    wxFrame* frame = GetMainFrame();
    if (frame)
        return DisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame), selectItem, childDoc);
    else
        return false;
}

// Move the view and window to a new container.
bool pxProjectManager::MoveToContainer(pxDocument* doc, pxContainerWindow* fromContainer, pxContainerWindow* toContainer,
                                         int flags)
{
    pxView* view = doc->GetView();
    if (!view)
        return false;

    wxASSERT(view->GetWindow() != NULL);
    wxASSERT(toContainer != fromContainer);
    wxASSERT(view->GetContainerWindow() == fromContainer);
    wxASSERT(view->GetContainerWindow() != toContainer);

    if (!view->GetWindow())
        return false;

    wxASSERT(fromContainer == view->GetWindow()->GetParent());

    // End editing title, in case we're in the middle of editing
    view->EndEditTitle();

    view->GetWindow()->Show(false);
    
    fromContainer->GetViewCache().DeleteObject(view);
    fromContainer->SetView(NULL);
    fromContainer->UpdateContainerLabel();

    if (toContainer->GetView() && toContainer->GetView()->GetDocument())
    {
        // TODO: if we find a container with the same view class, we probably
        // ought to reuse the view since otherwise we'll keep creating windows
        // for the same kind of view even though it's intended to be
        // one view/container per document.
        int undisplayFlags = pxUNDISPLAY_HIDE_WINDOWS;
        UndisplayDocument(toContainer->GetView()->GetDocument(), toContainer->FindMultiDocContainer(), undisplayFlags);
    }

    toContainer->SetView(view);
    view->SetContainerWindow(toContainer);
    toContainer->GetViewCache().Append(view);
    view->GetWindow()->Reparent(toContainer);
    view->GetWindow()->Show(true);
    toContainer->UpdateContainerLabel();

    wxSizeEvent event;
    toContainer->OnSize(event);

    return true;
}

/// Returns true if a hidden view that refers to this container should be
/// reshown, so the container does not have to be hidden when there's a different
/// view closing.
bool pxProjectManager::RestoreAnyHiddenViewInThisContainer(pxView* closingView, pxContainerWindow* container, pxMultiDocumentContainerWindow* multiDocContainer)
{
    // Check there are no other views with this container
    wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
    while (node)
    {
        pxView* v = (pxView*) node->GetData();
        if (v != closingView && v->GetContainerWindow() == container)
        {
#ifdef __WXDEBUG__
            wxString otherViewName = v->GetName();
            wxString thisViewName = closingView->GetName();
            
            wxLogDebug(otherViewName);
#endif
            
            if (v->GetDocument())
            {
                v->ShowWindows(true);
                container->SetView(v);
                
                multiDocContainer->ShowContainer(container);
                v->RefreshTitle();
                
                // We won't destroy the container at this point
                
                return true;
            }
            else
            {
                if (v->GetWindow())
                {
                    v->DestroyWindows(container);
                    v->SetContainerWindow(NULL);
                }
                
                node = node->GetNext();
                
                // container->GetViewCache().DeleteObject(v);
                // delete v; // will be removed from sm_views implicitly
            }
        }
        else
            node = node->GetNext();
    }

    return false;
}

// Disassociate the document from the view, delete the windows, delete the view
bool pxProjectManager::UndisplayDocument(pxDocument* doc, pxMultiDocumentContainerWindow* multiDocContainer,
                                         int flags)
{
//    reuseView = true; // Always true?

    // Problem: if reuseView is false, we delete the view, even if it's
    // cached in the container. Why would we not reuse the view, though?
    // We always want to reuse views where possible; when destroying an undocked
    // frame, the windows and view will be destroyed naturally when the container
    // is destroyed.

    pxView* view = doc->GetView();
    if (!view)
        return false;

    // End editing title, in case we're in the middle of editing
    view->EndEditTitle();

	pxContainerWindow* container = view->GetContainerWindow();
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
        if (pxGetProjectManager().GetAutoSetFrameTitle())
            GetMainFrame()->SetTitle(GetFrameTitle(NULL));
    }

    int deactivateFlags = 0;
    if (flags & pxUNDISPLAY_HIDE_WINDOWS)
        deactivateFlags |= pxDEACTIVATE_HIDE_WINDOWS;
    if (flags & pxUNDISPLAY_FORCE)
        deactivateFlags |= pxDEACTIVATE_FORCE;
    if (flags & pxUNDISPLAY_KEEP_DATA)
        deactivateFlags |= pxDEACTIVATE_KEEP_DATA;

    if (!view->Deactivate(deactivateFlags))
        return false;

    // Free memory in the document, if necessary
    if ((flags & pxUNDISPLAY_KEEP_DATA) == 0)
        doc->Unload();

    if (GetRootNode() == doc)
        SetRootView((pxView*) NULL);    // TODO: should really be called from RemoveView

    RemoveView(view); // No longer known to the project manager

    view->SetDocument(NULL);
    doc->SetView(NULL);

    wxFrame* undockedFrame = NULL;
    if (!view->GetDocked())
        undockedFrame = view->GetUndockedFrame();

    container->SetView(NULL);

    // Check there are no other views with this container.
    // If there is at least one, then container->GetView() will
    // not be NULL and the following code won't close the container.
    RestoreAnyHiddenViewInThisContainer(view, container, multiDocContainer);

    // If in multi-document mode, the view has to be thoroughly
    // cleaned up since the windows can't be reused (the tab will be destroyed)
    // Problems:
    // (1) May have elected to reuse this view in DisplayDocument,
    // just before calling this code and destroying the same view.
    // (2) Only want to do this if non-transient.
    if ((flags & pxUNDISPLAY_REUSE_VIEW) == 0) // ||
        // (multiDocContainer->GetMultipleDocumentMode() && (container != multiDocContainer->GetTransientContainer())))
    {
        view->DestroyWindows(container);
        if (doc->GetProject())
        {
            view->SetDocument(doc); // Temporary set this back, so the project can still know
                                    // what document belongs to this view... (CodeDragon change)
            doc->GetProject()->RemoveView(view);
            view->SetDocument(NULL);
            doc->SetView(NULL);
        }
        else
            SetRootView((pxView*) NULL);

        container->GetViewCache().DeleteObject(view);
        delete view; // will be removed from sm_views implicitly
    }

    // Assume that each tab only ever has one view (only the transient tab has multiple
    // ones) so we can close the container, deleting the tab.
    if ((flags & pxUNDISPLAY_REUSE_VIEW) == 0 && multiDocContainer->GetMultipleDocumentMode() && (container != multiDocContainer->GetTransientContainer()) &&
         !container->GetView())
    {
        // Final check that we don't have dangling pointers in views
        wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
        while (node)
        {
            pxView* v = (pxView*) node->GetData();
            if (v != view && v->GetContainerWindow() == container)
            {
                wxASSERT(v->GetWindow() == NULL);
                v->SetContainerWindow(NULL);
            }
            
            node = node->GetNext();
        }

        multiDocContainer->CloseContainer(container, ((flags & pxUNDISPLAY_DESTROY_CONTAINER) != 0));
    }

    if (undockedFrame && (flags & pxUNDISPLAY_DESTROY_CONTAINER))
        undockedFrame->Destroy();

    return true;
}

// Show the document in the appropriate window: different from DisplayDocument
// since it has to work out the container by itself.
// Called by navigator selection event.
bool pxProjectManager::ShowDocument(pxDocument* doc, bool select, pxDocument* childDoc)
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
        doc->GetView()->GetUndockedFrame()->Iconize(false);

        // Have to have delayed raising (in idle time) since won't
        // work otherwise.
        doc->GetView()->GetUndockedFrame()->SetRaise(true);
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
bool pxProjectManager::Dock(pxDocument* doc)
{
    pxView* view = doc->GetView();
    if (view)
    {
        if (view->GetDocked())
            return true;

        wxFrame* undockedFrame = view->GetContainerWindow()->FindFrame();

        wxASSERT(undockedFrame != NULL);

        if (!view->BeforeDock())
            return false;

        if (undockedFrame)
        {
            if (undockedFrame->IsIconized())
                doc->SetUndockedWindowStatus(pxSHOW_STATUS_MINIMIZED);
            else if (undockedFrame->IsMaximized())
                doc->SetUndockedWindowStatus(pxSHOW_STATUS_MAXIMIZED);
            else
            {
                doc->SetUndockedWindowStatus(pxSHOW_STATUS_NORMAL);
                doc->SetUndockedRect(undockedFrame->GetRect());
            }

            if (doc->GetTemplate())
            {
                doc->GetTemplate()->SetUndockedRect(doc->GetUndockedRect());
                doc->GetTemplate()->SetUndockedWindowStatus(doc->GetUndockedWindowStatus());
            }

            pxMultiDocumentContainerWindow* multiDocContainer = GetMultiDocumentContainerWindowForFrame(GetMainFrame());
            
            pxContainerWindow* toContainer =
                (doc->IsTransient() || !doc->IsViewable()) ? multiDocContainer->GetTransientContainer() :
            multiDocContainer->AllocateContainer(doc, multiDocContainer->GetMultipleDocumentMode());

            MoveToContainer(doc, view->GetContainerWindow(), toContainer);

            view->SetDocked(true);
            undockedFrame->Destroy();

            DisplayDocument(doc, multiDocContainer);

            doc->GetView()->AfterDock();

            return true;
        }
    }

    return false;
}

bool pxProjectManager::Undock(pxDocument* doc, wxRect* rect)
{
    if (doc->GetView() && !doc->GetView()->GetDocked())
        return true; // Already undocked

    if (!doc->GetView())
        return false;

    if (!doc->GetView()->BeforeUndock())
        return false;

    wxRect* r = NULL;
    wxRect docRect = doc->GetUndockedRect();
    if (doc->GetTemplate())
    {
        if (docRect.GetPosition() == wxDefaultPosition)
            docRect.SetPosition(doc->GetTemplate()->GetUndockedRect().GetPosition());
        if (docRect.GetSize() == wxDefaultSize)
            docRect.SetSize(doc->GetTemplate()->GetUndockedRect().GetSize());
    }

    if (rect)
        r = rect;
    else
        r = & docRect;

    pxFrame* frame = CreateUndockedFrame(doc, r);
    if (!frame)
    {
        wxLogError(_T("CreateUndockedFrame returned NULL"));
        return false;
    }

    pxContainerWindow* fromContainer = doc->GetView()->GetContainerWindow();
    pxContainerWindow* toContainer = frame->GetMultiDocumentContainerWindow()->GetTransientContainer();

    MoveToContainer(doc, fromContainer, toContainer);

    if (fromContainer->FindMultiDocContainer()->GetTransientContainer() != fromContainer)
    {
        // Check there are no other views with this container.
        // If there is at least one, then container->GetView() will
        // not be NULL and the following code won't close the container.
        if (!RestoreAnyHiddenViewInThisContainer(doc->GetView(), fromContainer, frame->GetMultiDocumentContainerWindow()))
        {
            // 2020-07-11: always close redundant container. I think we #ifdefed too much code accidentally.
#ifdef __WXDEBUG__
            // Make sure that we didn't still have a view that's set to this
            // container window.
            wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
            while (node)
            {
                pxView* view = (pxView*) node->GetData();
                wxASSERT(view->GetContainerWindow() != fromContainer);
                node = node->GetNext();
            }
#endif
            fromContainer->FindMultiDocContainer()->CloseContainer(fromContainer);
        }
    }

    doc->GetView()->SetUndockedFrame(frame);
    doc->GetView()->SetDocked(false);

    wxString title(GetFrameTitle(doc));

    if (pxGetProjectManager().GetAutoSetFrameTitle())
        frame->SetTitle(title);

    frame->Show(true);

    DisplayDocument(doc, frame->GetMultiDocumentContainerWindow());

    doc->GetView()->AfterUndock();

    return true;
}

bool pxProjectManager::CanToggleDocking(pxView* view) const
{
    return (GetMultiDocumentMode() && view->GetClassInfo() != CLASSINFO(pxRootView) && view->CanUndock());
}

// For generating project names
wxString pxProjectManager::GetNewProjectName()
{
    wxString str;
    str.Printf(_T("project%d"), m_projectCounter);
    m_projectCounter ++;
    return str;
}

// Operations

// Delete all views
void pxProjectManager::ClearAllViews()
{
    wxObjectList::compatibility_iterator node = m_views.GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();

        wxFrame* frame = view->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        // Won't actually delete the view if it's cached by the container (usual)
        UndisplayDocument(view->GetDocument(), GetMultiDocumentContainerWindowForFrame(frame),
            pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS|pxUNDISPLAY_FORCE);

        if (m_views.Find(view) != NULL)
            RemoveView(view); // Just removes it from the view list

        node = next;
    }

    if (m_rootNode && m_rootView)
    {
        wxFrame* frame = m_rootView->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        UndisplayDocument(m_rootView->GetDocument(), GetMultiDocumentContainerWindowForFrame(frame), pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS|pxUNDISPLAY_FORCE);
    }
}

// Delete all documents
void pxProjectManager::ClearAllDocuments()
{
    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        project->ClearAllDocuments();
        node = node->GetNext();
    }
}

// Fills an array of projects.
int pxProjectManager::GetProjects(pxProjectPtrArray& projects)
{
    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        projects.Add(project);
        node = node->GetNext();
    }
    return (int) projects.GetCount();
}

bool pxProjectManager::DeleteDocument(pxDocument* doc)
{
    if (doc->GetView())
    {
        wxFrame* frame = doc->GetView()->GetContainerWindow()->FindFrame();

        wxASSERT(frame != NULL);

        // Undisplay document and delete the view
        if (!UndisplayDocument(doc, GetMultiDocumentContainerWindowForFrame(frame), pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS))
            return false;
    }

    // wxTreeItemId treeItem = doc->GetTreeItem();
    pxNavigatorItem* treeItem = doc->GetNavigatorItem();

    if (doc->GetProject())
        doc->GetProject()->SetAllModified(true);

    // Make sure we don't double-delete the item in pxDocument::DeleteDocument
    doc->SetNavigatorItem(NULL);

    if (!doc->DeleteDocument(pxDELETE_DOC_FORCE|pxDELETE_DOC_REMOVE_FILE))
        return false;

    if (treeItem)
    {
        treeItem->SetDocument(NULL);
        GetNavigator()->DeleteItem(treeItem);
    }

    return true;
}

// Initialize root document and clear the tree control except for the first entry
void pxProjectManager::InitializeRoot()
{
    GetNavigator()->DeleteAllItems();

    wxString projectsName = GetStandardTerminology(pxTERMINOLOGY_PROJECTS);
    projectsName[0] = wxToupper(projectsName[0]);
    
    // Has to be set here since root is created in projman constructor
    // and therefore overridden terminology doesn't work
    GetRootNode()->SetName(projectsName);
    GetRootNode()->SetNavigatorItem(NULL);
    AssociateDocument(GetRootNode(), (pxDocument*) NULL);
}

// Adjust the toolbars and any other controls according to the current
// document, usually in idle time. Calls AdjustUI for the current tool view.

// This will probably be done now by the content window
void pxProjectManager::AdjustUI()
{
}

/// Refreshes frame titles for all views.
void pxProjectManager::RefreshTitles()
{
    wxString oldTitle;
    if (GetMainFrame())
        oldTitle = GetMainFrame()->GetTitle();

    wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        view->RefreshTitle();

        node = node->GetNext();
    }

#if 0
    bool titleChanged = false;
    if (GetMainFrame())
        titleChanged = (oldTitle != GetMainFrame()->GetTitle());
#endif

    if (/* !titleChanged || */ (!GetSelectedDocument() && pxGetProjectManager().GetAutoSetFrameTitle() && GetMainFrame()))
    {
        GetMainFrame()->SetTitle(GetFrameTitle(NULL));
    }
#if 0
    pxDocument* selDocument = GetSelectedDocument();
    if (pxGetProjectManager().GetAutoSetFrameTitle() && GetMainFrame())
        GetMainFrame()->SetTitle(GetFrameTitle(selDocument));
#endif
}

#if 0
/// Refreshes the icon for the given document.
void pxProjectManager::RefreshDocumentIcon(pxDocument* doc)
{
    int image = FindIconIndex(doc->GetIconName());
    GetTreeCtrl()->SetItemImage(doc->GetTreeItem(), image, wxTreeItemIcon_Normal);
    GetTreeCtrl()->SetItemImage(doc->GetTreeItem(), image, wxTreeItemIcon_Selected);
}
#endif

bool pxProjectManager::EditTitle(pxContainerWindow* container)
{
    pxView* view = (pxView*) NULL;
    if (container)
        view = container->GetView();
    else
    {
        pxDocument* doc = GetSelectedDocument();
        if (doc)
            view = doc->GetView();
    }
    if (view)
    {
        view->EditTitle();
        return true;
    }
    return false;
}

bool pxProjectManager::EditTitle(pxMultiDocumentContainerWindow* container)
{
    if (container)
        return EditTitle(container->GetCurrentContainer());
    else
        return EditTitle((pxContainerWindow*) NULL);
}

pxDocument* pxProjectManager::NewDocument(wxWindow* dialogParent, pxMultiDocumentContainerWindow* multiDocContainer, pxProject* project, int flags)
{
    pxNewDocumentDialog dialog(dialogParent, project);
    if (dialog.ShowModal() == wxID_OK)
    {
        pxDocument* doc = dialog.CreateDocument(multiDocContainer, flags);
        return doc;
    }
    else
        return (pxDocument*) NULL;
}

pxDocument* pxProjectManager::NewDocument(wxClassInfo* type, pxMultiDocumentContainerWindow* multiDocContainer,
                                          const wxString& displayName, int flags, pxDocumentData* data, pxDocument* parent)
{
    return NewDocument(FindTemplateByInfo(type), multiDocContainer, displayName, flags, data, parent);
}

// Pass the type of note to create immediately
pxDocument* pxProjectManager::NewDocument(pxDocumentTemplate* docTemplate, pxMultiDocumentContainerWindow* multiDocContainer,
                                          const wxString& displayName, int flags, pxDocumentData* data, pxDocument* parentDoc)
{
    if (!CanCreateNewDocument())
        return (pxDocument*) NULL;

    wxString title = _("Untitled");
    pxDocument* selDoc = GetContextOrSelectedDocument();
    pxDocument* insertBefore = NULL;

    if (selDoc && !parentDoc)
    {
        if (selDoc->GetClassInfo() == CLASSINFO(pxProjectRootNode))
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
            insertBefore = selDoc->FindNextSibling();
        }
    }
    if (parentDoc)
        return CreateNewDocument(title, docTemplate, parentDoc, insertBefore, multiDocContainer, displayName, flags, data);
    else
        return (pxDocument*) NULL;
}


// Check if there's a valid parent or sibling
bool pxProjectManager::CanCreateNewDocument()
{
    if (GetProjects().GetCount() == 0)
        return false;

    pxDocument* selDoc = GetContextOrSelectedDocument();
    if (selDoc)
    {
        if (selDoc->GetProject() && selDoc->GetProject()->IsReadOnly())
            return false;

        if (selDoc->GetProject() && selDoc->GetProject()->GetProjectStorage()->IsSingleFileBasedStorage())
            return false;

        if (selDoc->GetClassInfo() == CLASSINFO(pxRootDocument))
            return false;
        else
            return true;
    }
    else
        return false;
}

// Determine the parent of a new note, with no other information than what's currently selected.
pxDocument* pxProjectManager::DetermineParentForNewNote() const
{
    if (GetProjects().GetCount() == 0)
        return (pxDocument*) NULL;

    pxDocument* selDoc = GetSelectedDocument();
    if (selDoc)
    {
        if (selDoc->IsFolder() || (selDoc->GetClassInfo() == CLASSINFO(pxProjectRootNode)))
            return selDoc;
        else if (selDoc->GetClassInfo() == CLASSINFO(pxRootDocument))
            return (pxDocument*) NULL;
        else
            return selDoc->GetParent(); // Current selection is sibling of new note
    }
    else
        return NULL;
}

bool pxProjectManager::PreviousDocument(pxMultiDocumentContainerWindow* multiDocContainer)
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (doc)
    {
        pxDocument* previous = FindPreviousDocument(doc);
        if (previous)
        {
            DisplayDocument(previous, multiDocContainer);
            return true;
        }
        else
            return false;
    }
    else
        return false;
}

bool pxProjectManager::NextDocument(pxMultiDocumentContainerWindow* multiDocContainer)
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (doc)
    {
        pxDocument* next = FindNextDocument(doc);
        if (next)
        {
            DisplayDocument(next, multiDocContainer);
            return true;
        }
        else
            return false;
    }
    else
        return false;
}

pxDocument* pxProjectManager::FindNextSibling(pxDocument* doc) const
{
    return doc->FindNextSibling();
}

pxDocument* pxProjectManager::FindFirstChild(pxDocument* doc) const
{
    if (doc->GetChildren().GetCount() > 0)
        return (pxDocument*) doc->GetChildren().GetFirst()->GetData();
    return (pxDocument*) NULL;
}

pxDocument* pxProjectManager::FindNextDocument(pxDocument* doc, pxDocument* inHierarchy) const
{
    /* To find the next document:
     * - find first child
     * - if none, find next sibling
     * - if none, go to parent, find next sibling
     * - TODO: call Next again if a node with no content
     */
    pxDocument* next = FindFirstChild(doc);
    if (!next)
    {
        pxDocument* doc1 = doc;
        while (doc1 && !next)
        {
            // If we're about to go outwith the named hierarchy, we've finished in this
            // hierarchy.
            if (doc1 == inHierarchy)
                return (pxDocument*) NULL;

            next = FindNextSibling(doc1);
            doc1 = doc1->GetParent();
        }
    }
    return next;
}

pxDocument* pxProjectManager::FindPreviousSibling(pxDocument* doc) const
{
    return doc->FindPreviousSibling();
}

pxDocument* pxProjectManager::FindLastChild(pxDocument* doc) const
{
    // Find the last child, possibly nested.
    if (doc->GetChildren().GetCount() > 0)
        return FindLastChild((pxDocument*) doc->GetChildren().GetLast()->GetData());
    else
        return doc;
}

pxDocument* pxProjectManager::FindPreviousDocument(pxDocument* doc, pxDocument* inHierarchy) const
{
    pxDocument* previous = FindPreviousSibling(doc);
    if (previous)
    {
        pxDocument* lastChild = FindLastChild(previous);
        if (lastChild)
            previous = lastChild;
    }
    else
    {
        previous = doc->GetParent();
        if (previous == inHierarchy)
            return NULL;
    }

    return previous;
}

bool pxProjectManager::DeleteDocument(pxMultiDocumentContainerWindow* multiDocContainer)
{
    pxDocument* doc = (pxDocument*) NULL;

    pxContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (container == (pxContainerWindow*) NULL)
    {
        doc = GetContextOrSelectedDocument();
    }
    else
    {
        doc = container->GetView()->GetDocument();
    }

#ifndef __WXDEBUG__
    if (doc->GetLocked())
        return false;
#endif

    if (doc && (!doc->IsKindOf(CLASSINFO(pxRootDocument))))
    {
        bool prompt = true;
        if (pxGetProjectManager().HasConfigEntry(wxT("Prompts/DeleteDocument")))
            prompt = pxGetProjectManager().GetConfigValueBool(wxT("Prompts/DeleteDocument"));

        if (prompt)
        {
            wxString msg;
            wxString name(doc->GetName());
#ifdef __WXDEBUG__
            msg.Printf(wxT("OVERRIDING LOCK IN DEBUG MODE\n\nAre you sure you wish to delete %s?"), name.c_str());
#else
            msg.Printf(_("Are you sure you wish to delete %s?"), name.c_str());
#endif
            if (MsgBox(msg, _("Delete Document"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()) == wxNO)
                return false;
        }
        return DeleteDocument(doc);
    }
    else
        return false;
}

pxProjectManager& pxGetProjectManager()
{
    return * pxProjectManager::sm_projectManager;
}

// Expand the given document to the given max. number of levels (-1 = any number)
bool pxProjectManager::ExpandDocument(pxDocument* doc, int noLevels)
{
    return GetNavigator()->ExpandDocument(doc, noLevels);
}

// Associate the given document and its children with the tree control
bool pxProjectManager::AssociateDocument(pxDocument* doc, pxDocument* parent)
{
    GetNavigator()->InsertDocument(doc, parent);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        AssociateDocument(child, doc);
        node = node->GetNext();
    }
    return true;
}

bool pxProjectManager::CollapseDocument(pxDocument* doc)
{
    // TODO
    //GetNavigator()->CollapseDocument(doc);
    return true;
}

// Insert document into tree control
void pxProjectManager::InsertDocument(pxDocument* doc, pxDocument* parent)
{
    GetNavigator()->InsertDocument(doc, parent);
}

pxDocument* pxProjectManager::GetSelectedDocument(int which) const
{
    return GetNavigator()->GetSelectedDocument(which);
}

// Returns a pointer to the currently active document, i.e. the focused tab, which
// is not the same as the current selection.
pxDocument* pxProjectManager::GetActiveDocument()
{
    pxContainerWindow* containerWindow = GetCurrentContainerWindow();
    if (containerWindow && containerWindow->GetView())
        return containerWindow->GetView()->GetDocument();
    else
        return GetSelectedDocument();
}

pxDocument* pxProjectManager::GetContextOrSelectedDocument(pxProject* project, int which) const
{
    if (m_contextDocument && project && project != m_contextDocument->GetProject())
        return GetSelectedDocument(which);
    else
        return m_contextDocument ? m_contextDocument : GetSelectedDocument(which);
}

bool pxProjectManager::TileBitmap(wxRect& rect, wxDC& dc, wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    int i, j;
    for (i = rect.x; i < rect.x + rect.width; i += w)
    {
        for (j = rect.y; j < rect.y + rect.height; j+= h)
            dc.DrawBitmap(bitmap, i, j);
    }
    return true;
}

bool pxProjectManager::CanPasteNewNote(pxMultiDocumentContainerWindow* multiDocContainer)
{
    if ((GetProjects().GetCount() > 0) &&
         GetContextOrSelectedDocument() &&
         GetContextOrSelectedDocument()->GetProject() &&
         !GetContextOrSelectedDocument()->GetProject()->IsReadOnly())
    {
        pxProjectTemplate* projectTemplate = GetContextOrSelectedDocument()->GetProject()->GetTemplate();
        if (!projectTemplate)
            return false;

        pxDocument* parentDoc = DetermineParentForNewNote() ;

        // Iterate through all document templates until we find
        // one which allows pasting from the clipboard.
        wxObjectList::compatibility_iterator node = projectTemplate->GetDocumentTemplates().GetFirst();
        while (node)
        {
            pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();

            if (t->CanPasteNewFromClipboard(parentDoc))
                return true;

            node = node->GetNext();
        }
    }
    return false;
}

pxDocument* pxProjectManager::PasteNewNote(pxMultiDocumentContainerWindow* multiDocContainer)
{
    pxDocument* parentDoc = DetermineParentForNewNote() ;
    if (!parentDoc)
    {
        MsgBox(_("Please select a document that will be the parent or sibling of the new document."), GetAppTitle());
        return NULL;
    }

    if (!parentDoc->GetProject())
        return NULL;

    pxProjectTemplate* projectTemplate = parentDoc->GetProject()->GetTemplate();
    if (!projectTemplate)
        return NULL;

    // Iterate through all document templates until we find
    // one which allows pasting from the clipboard.
    wxObjectList::compatibility_iterator node = projectTemplate->GetDocumentTemplates().GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();

        if (t->CanPasteNewFromClipboard(parentDoc))
        {
            pxDocument* doc = t->PasteNewFromClipboard(parentDoc);

            if (doc)
            {
                parentDoc->AddChild(doc);
                doc->SetProject(parentDoc->GetProject());

                if (doc->CreateNewDocument(pxNEW_DOCUMENT_PASTE|pxNEW_DOCUMENT_QUIET, NULL)) // Create new storage
                {
                    AssociateDocument(doc, parentDoc);

                    DisplayDocument(doc, multiDocContainer, true);

                    parentDoc->GetProject()->SetAllModified(true);
                    doc->Save(pxSAVE_QUIET);

                    if (pxGetProjectManager().GetProjectStructureUndo() && doc->GetProject()->GetCommandProcessor() && !pxProjectCommand::SuppressingUndo())
                    {
                        pxProjectCommand* cmd = new pxProjectCommand(_("New Document"),
                            new pxProjectCommandState(pxProjectCommandState::InsertFileState, doc->GetProject(), doc), true /* ignore first */);
                        doc->GetProject()->GetCommandProcessor()->Submit(cmd);
                    }

                    return doc;
                }
                else
                {
                    parentDoc->RemoveChild(doc);
                    delete doc;
                    return NULL;
                }
            }
        }

        node = node->GetNext();
    }

    return NULL;
}

// Create a new undocked frame, and any container window
pxFrame* pxProjectManager::CreateUndockedFrame(pxDocument* doc, wxRect* rect)
{
    wxPoint pos = wxDefaultPosition;
    wxSize sz = wxDefaultSize;
    int windowStatus = doc->GetUndockedWindowStatus();
    if (windowStatus == pxSHOW_STATUS_UNKNOWN && doc->GetTemplate())
        windowStatus = doc->GetTemplate()->GetUndockedWindowStatus();
    if (windowStatus == pxSHOW_STATUS_UNKNOWN)
        windowStatus = pxSHOW_STATUS_NORMAL;
    if (rect)
    {
        pos.x = rect->x;
        pos.y = rect->y;
        sz.x = rect->width;
        sz.y = rect->height;
    }

    pxFrame* frame = new pxFrame(NULL, -1,
        _("Undocked Frame"), pos, sz, wxDEFAULT_FRAME_STYLE);

    if (windowStatus == pxSHOW_STATUS_MAXIMIZED)
        frame->Maximize(true);
    else if (windowStatus == pxSHOW_STATUS_MINIMIZED)
        frame->Iconize(true);

    pxMultiDocumentContainerWindow* container = new pxMultiDocumentContainerWindow(false, frame, -1,
        wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);

    frame->SetMultiDocumentContainerWindow(container);

    if (wxTheApp->GetTopWindow() && wxTheApp->GetTopWindow()->IsKindOf(CLASSINFO(wxFrame)))
    {
        wxFrame* topFrame = (wxFrame*) wxTheApp->GetTopWindow();
        frame->SetIcon(topFrame->GetIcon());
    }
    frame->SetJustUndocked(true);

    CreateMenuBar(frame, true);
    CreateToolBar(frame, true);

    return frame;
}

/// Create the main frame. The position and size will be take
/// from GetMainWindowRect() which will have been read in from config,
/// or will take default values.
pxFrame* pxProjectManager::CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style)
{
    pxFrame* frame = new pxFrame(NULL, windowId, title,
        m_mainWindowRect.GetPosition(), m_mainWindowRect.GetSize(),
        style);
    frame->SetIcon(icon);

    switch (m_mainWindowStatus)
    {
    case pxSHOW_STATUS_MAXIMIZED:
        {
            frame->Maximize(true);
            break;
        }
    case pxSHOW_STATUS_MINIMIZED:
        {
            frame->Iconize(true);
            break;
        }
    default:
    case pxSHOW_STATUS_NORMAL:
        {
            break;
        }
    }

    return frame;
}

// Override to create an object derived from pxProject.
pxProject* pxProjectManager::CreateProject(const wxString& filename)
{
    wxString ext = FileUtilities::GetExtension(filename);
    pxProjectTemplate* templ = FindProjectTemplateByExtension(ext);
    if (!templ)
    {
        MsgBox(_("Sorry, this is an unrecognised project type."));
        return NULL;
    }

    pxProject* project = NULL;
    if (templ)
        project = templ->CreateProject();

    wxASSERT(project != NULL);

    if (!project)
        return NULL;

    if (!project)
        project = new pxProject;

    project->SetTemplate(templ);

    project->InitProject();

    if (!filename.IsEmpty())
    {
        // Create a new project storage object, by finding a handler for it
        // if possible.
        pxProjectStorageHandler* handler = pxProject::FindHandler(filename);
        if (handler)
            project->SetProjectStorage(handler->CreateProjectStorage(filename, project));
    }

    // If all else fails, use file storage method.
    if (!project->GetProjectStorage())
        project->SetProjectStorage(new pxProjectFileStorage);

    return project;
}

/// Override to create an object derived from pxRootDocument.
pxDocument* pxProjectManager::CreateRootNode()
{
    pxRootDocument* doc = new pxRootDocument();
    doc->SetTemplate(FindTemplateByInfo(doc->GetClassInfo()));
    return doc;
}

void pxProjectManager::AddGlobalDocumentTemplate(pxDocumentTemplate* templ)
{
    m_globalDocumentTemplates->AddTemplate(templ);
}

pxProject* pxProjectManager::GetSelectedProject() const
{
    if (GetContextOrSelectedDocument())
        return GetContextOrSelectedDocument()->GetProject();
    else
    {
        if (m_projects.GetCount() == 1)
            return (pxProject*) m_projects.GetFirst()->GetData();
    }
    return (pxProject*) NULL;
}

pxProject* pxProjectManager::GetActiveProject() const
{
    if (pxActiveProject::GetActiveProject())
        return pxActiveProject::GetActiveProject();
    else
        return GetSelectedProject();
}

bool pxProjectManager::CreateLock(pxProject* project, const wxString& filename)
{
    project->GetFileLockInfo().SetSessionId(project->GetFileLockInfo().GenerateSessionId());
    project->GetFileLockInfo().SetHostName(wxGetHostName());
    //project->GetFileLockInfo().SetUserName(wxGetUserName());
    project->GetFileLockInfo().SetSystemUserName(wxGetUserName());
    project->GetFileLockInfo().SetOperatingSystem(wxGetOsDescription());
    project->GetFileLockInfo().SetTimeOpened(wxDateTime::Now().Format());
    return project->GetFileLockInfo().SaveLockForFile(filename);
}

bool pxProjectManager::CloseLock(pxProject* project, const wxString& filename)
{
    // Check if the session id is the same. If not, another user has taken over.
    if (!project->GetFileLockInfo().GetSessionId().IsEmpty() && project->GetFileLockInfo().HasLock(filename))
    {
        wxFileLockInfo info;
        info.LoadLockForFile(filename);
        if (info.GetSessionId() == project->GetFileLockInfo().GetSessionId())
        {
            if (project->GetFileLockInfo().RemoveLockForFile(filename))
            {
                project->GetFileLockInfo().Clear();
            }
        }
    }
    return true;
}

// Returns true if can continue
bool pxProjectManager::CheckForLock(pxProject* newProject, const wxString& filename)
{
    if (!GetUseFileLocking())
        return true;

    bool openFile = true;
    if (wxFileLockInfo::HasLock(filename))
    {
        wxFileLockInfo fileLockInfo;
        if (!fileLockInfo.LoadLockForFile(filename))
        {
            wxLogError(_("Could not load file lock."));
            openFile = false;
        }

        wxString info;
        info << _("This file is currently locked.") << wxT("\n\n");
        info << _("File") << wxT(": ") << filename << wxT("\n");
        if (!fileLockInfo.GetUserName().IsEmpty())
            info << _("User") << wxT(": ") << fileLockInfo.GetUserName() << wxT("\n");
        if (!fileLockInfo.GetSystemUserName().IsEmpty())
            info << _("System user") << wxT(": ") << fileLockInfo.GetSystemUserName() << wxT("\n");
        info << _("Host") << wxT(": ") << fileLockInfo.GetHostName() << wxT("\n");
        info << _("Operating system") << wxT(": ") << DataUtilities::GetMoreHelpfulOSVersion(fileLockInfo.GetOperatingSystem()) << wxT("\n");
        info << _("Opened at") << wxT(": ") << fileLockInfo.GetTimeOpened() << wxT("\n\n");

        info << _("Do you want to break the lock and open the file anyway?") << wxT("\n");
        info << _("Note that you can open the file in read-only mode which does not require a lock.");

        int ans = MsgBox(info, GetAppTitle(), wxYES_NO|wxCANCEL|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        if (ans == wxYES)
        {
            if (!fileLockInfo.RemoveLockForFile(filename))
            {
                wxLogError(_("Could not remove file lock."));
                openFile = false;
            }
            else
            {
                newProject->GetFileLockInfo().Clear();                
                if (!CreateLock(newProject, filename))
                {
                    wxLogError(_("Could not create file lock."));
                    openFile = false;
                }
            }
        }
        else
        {
            openFile = false;
        }
    }
    else
    {
        if (!CreateLock(newProject, filename))
        {
            wxLogError(_("Could not create file lock."));
            openFile = false;
        }
    }
    return openFile;
}

pxProject* pxProjectManager::Open(const wxString& filename, bool replaceProject, bool readOnly)
{
    wxBusyCursor busy;

    if (IsProjectFilenameUsed(filename))
    {
        MsgBox(_("Sorry, this project is already in use.\nPlease choose another project."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return NULL;
    }

    if (replaceProject)
    {
        if (!SaveModifiedAll(false))
            return NULL;
        Close(true);
    }

    pxProject* newProject = CreateProject(filename);
    if (!newProject)
        return NULL;

    newProject->SetFilename(filename);

    newProject->SetReadOnly(readOnly);

    AddProject(newProject);

    bool openFile = true;

    pxProject::pxProjectFailureReason failureReason = pxProject::pxProjectFailure_Unknown;

    // Check for file locking
    if (!readOnly && GetUseFileLocking())
    {
        openFile = CheckForLock(newProject, filename);
    }

    if (!openFile)
        failureReason = pxProject::pxProjectFailure_Cancelled;

    if (openFile && newProject->OpenIndex(filename, failureReason))
    {
        GetFileHistory().AddFileToHistory(filename);

        if (GetAutoBackup())
        {
            AutoBackup(filename);
        }

        return newProject;
    }
    else
    {
        if (failureReason == pxProject::pxProjectFailure_Cancelled)
        {
            if (newProject)
                newProject->Close(true /* without saving */);
            return NULL;
        }
        else
        {
            if (failureReason == pxProject::pxProjectFailure_Unknown && TryRecoverFromBackup(newProject, filename, replaceProject, failureReason))
                return newProject;
            else
            {
                newProject->Close(true /* without saving */);
                if (failureReason != pxProject::pxProjectFailure_Cancelled)
                {
                    wxString msg(wxString::Format(_("Sorry, unable to open project %s.\nIt may be corrupt."), filename.c_str()));
                    if (failureReason == pxProject::pxProjectFailure_UnknownDocumentType)
                        msg = wxString::Format(_("Sorry, unable to open project %s.\nIt may have been created by a newer version of the application."), filename.c_str());
                    MsgBox(msg, GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                }
                return NULL;
            }
        }
    }
}

pxProject* pxProjectManager::Open(bool replaceProject)
{
    wxString wildcard;
    wxString projectFileTerm = GetStandardTerminology(pxTERMINOLOGY_PROJECT, true);
    wxString title(wxString::Format(_("Open %s File"), projectFileTerm.c_str()));
    
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->IsVisible())
        {
            wxString filter = t->GetFilter();
            if (!wildcard.IsEmpty())
                wildcard << wxT("|");
            wildcard << filter;
        }
        node = node->GetNext();
    }
    wxASSERT_MSG(!wildcard.IsEmpty(), wxT("No visible project templates in pxProjectManager::Open."));
    if (wildcard.IsEmpty())
    {
        return NULL;
    }
    
    wxFileDialog dialog(wxTheApp->GetTopWindow(), title, wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);
    if (dialog.ShowModal() == wxID_OK)
    {
        if (IsProjectFilenameUsed(dialog.GetPath()))
        {
            MsgBox(_("Sorry, this project is already in use.\nPlease choose another project."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return NULL;
        }

        wxString ext = FileUtilities::GetExtension(dialog.GetPath());
        if (!FindProjectTemplateByExtension(ext))
        {
            MsgBox(_("Sorry, this extension is not recognised."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return NULL;
        }
        
        return Open(dialog.GetPath(), replaceProject);
    }
    else
        return NULL;
}

bool pxProjectManager::SaveModifiedAll(bool force)
{
    return Save(force);
}

// Saves any modified files. If force is true,
// no prompting if the file has been modified.
bool pxProjectManager::Save(bool force)
{
    wxBusyCursor busy;

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();

        if (!project->IsReadOnly())
        {
            if (!project->SaveModified(!force))
                return false;
        }
        node = node->GetNext();
    }
    return true;
}

bool pxProjectManager::SaveAs()
{
    if (GetSelectedProject())
    {
        return GetSelectedProject()->SaveAs();
    }
    else
        return false;
}

bool pxProjectManager::CloseProject()
{
    wxBusyCursor busy;

    if (GetSelectedProject())
    {
        bool withoutSaving = false;
        if (GetSelectedProject()->IsReadOnly())
            withoutSaving = true;
        return GetSelectedProject()->Close(withoutSaving);
    }
    else
        return false;
}

// Create a backup filename from this filename
wxString pxProjectManager::GetAutoBackupFilename(const wxString& sourceFilename) const
{
    wxString filename = sourceFilename;
    FileUtilities::StripExtension(filename);
    wxString ext = FileUtilities::GetExtension(sourceFilename);

    //wxString newFilename = filename + wxT("_bak.") + ext;
    wxString newFilename = filename + wxT(".") + ext + wxT("bak");
    return newFilename;
}

bool pxProjectManager::AutoBackup(const wxString& sourceFilename, const wxString& destFilename, bool onlyIfProjectNewer)
{
    wxString dest(destFilename);
    if (dest.IsEmpty())
        dest = GetAutoBackupFilename(sourceFilename);

    // Can't copy if the folder is read-only
    if (FileUtilities::IsDirReadOnly(wxPathOnly(dest)))
        return false;

    if (wxFileExists(dest) && onlyIfProjectNewer)
    {
        // If the backup is at least as new as this project, then
        // don't backup
        wxDateTime timestampProject = wxFileName(sourceFilename).GetModificationTime();
        wxDateTime timestampBackup = wxFileName(dest).GetModificationTime();
        
        if (timestampProject.IsValid() && timestampBackup.IsValid())
        {
            if (timestampBackup.IsLaterThan(timestampProject) || timestampBackup.IsEqualTo(timestampProject))
            {
                return true;
            }
        }
    }

    wxBusyCursor busyCursor;
    wxString oldStatusLine;
    pxFrame* frame = wxDynamicCast(pxGetProjectManager().GetMainFrame(), pxFrame);
    if (pxGetProjectManager().GetMainFrame())
    {
        if (frame)
        {
            frame->GetStatusBarHelper().SetTransientMessage(_("Backing up project..."));
        }
        else
        {
            if (pxGetProjectManager().GetMainFrame()->GetStatusBar())
            {
                oldStatusLine = pxGetProjectManager().GetMainFrame()->GetStatusBar()->GetStatusText(0);
                pxGetProjectManager().GetMainFrame()->GetStatusBar()->SetStatusText(_("Backing up project..."));
            }
        }
        pxGetProjectManager().GetMainFrame()->Update();
    }

    wxString oldBackup;
    if (wxFileExists(dest))
    {
        if (FileUtilities::IsReadOnly(dest))
            return false;

        oldBackup = dest + wxT(".old");

        {
            wxLogNull nullLog;

            if (wxFileExists(oldBackup))
                wxRemoveFile(oldBackup);
            FileUtilities::RenameOrCopyFile(dest, oldBackup);

            if (wxFileExists(dest))
                wxRemoveFile(dest);
        }
    }

    bool success = true;

    if (!FileUtilities::CopyFile(sourceFilename, dest))
        success = false;

    if (success && !oldBackup.IsEmpty() && wxFileExists(oldBackup))
        wxRemoveFile(oldBackup);

    if (frame)
    {
        frame->GetStatusBarHelper().SetTransientMessage(wxEmptyString);
    }
    else
    {
        if (pxGetProjectManager().GetMainFrame() && pxGetProjectManager().GetMainFrame()->GetStatusBar())
        {
            pxGetProjectManager().GetMainFrame()->GetStatusBar()->SetStatusText(oldStatusLine);
        }
    }

    return success;
}

// Attempt to use an existing backup file to recover from a project file corruption
bool pxProjectManager::TryRecoverFromBackup(pxProject* project, const wxString& sourceFilename, bool replaceProject, pxProject::pxProjectFailureReason& failureReason)
{
    // The user may have cancelled opening a read-only file, and recovery is not
    // the right thing to do; besides, we wouldn't be able to copy over it anyway.
    if (FileUtilities::IsReadOnly(sourceFilename))
        return false;

    wxString backupFilename = GetAutoBackupFilename(sourceFilename);

    if (wxFileExists(backupFilename))
    {
        wxString msg = wxString::Format(_("A backup file is available. Would you like to recover using this file?\n\nThe old file will be given the suffix \".discarded\"."));
        int ans = MsgBox(msg, _("Project Recovery"), wxYES_NO|wxICON_QUESTION, GetMainFrame());
        if (ans == wxNO)
            return false;

        wxString oldFilename = sourceFilename + wxT(".discarded");

        if (!wxFileExists(oldFilename) || FileUtilities::IsReadOnly(oldFilename))
        {
            wxLogNull nullLog;
            FileUtilities::RenameOrCopyFile(sourceFilename, oldFilename);
        }

        while (true)
        {
            if (!FileUtilities::CopyFile(backupFilename, sourceFilename))
            {
                if (wxNO == MsgBox(wxString::Format(_("Could not write to %s.\n\nAnother application may be accessing it. Try again?"), sourceFilename.c_str()), _("Project Recovery"), wxYES_NO, GetMainFrame()))
                {
                    return false;
                }
            }
            else
                break;
        }

        // Make sure that the backup file doesn't get immediately written over
        // by touching it and making it the same date as the current project file.
        if (!FileUtilities::IsReadOnly(backupFilename))
            wxFileName(backupFilename).Touch();

        if (project->OpenIndex(sourceFilename, failureReason))
            return true;
        else
        {
            if (failureReason != pxProject::pxProjectFailure_Cancelled)
                MsgBox(_("Sorry, the backup file was not valid either. Please try to recover the project from any other backups you have made.\n\nPossible reasons for file corruption include:\n\n- Hardware failure\n\n- Failure to eject external drives properly\n\n- Power outages\n\n- Malware/misbehaving applications"), _("Project Recovery"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }
    }
    else
        return false;
}

bool pxProjectManager::New(bool replaceProject)
{
    wxString wildcard;
    wxString projectFileTerm = GetStandardTerminology(pxTERMINOLOGY_PROJECT, true);
    wxString title(wxString::Format(_("New %s File"), projectFileTerm.c_str()));
    
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->IsVisible())
        {
            wxString filter = t->GetFilter();
            if (!wildcard.IsEmpty())
                wildcard << wxT("|");
            wildcard << filter;
        }
        node = node->GetNext();
    }
    wxASSERT_MSG(!wildcard.IsEmpty(), wxT("No visible project templates in pxProjectManager::Open."));
    if (wildcard.IsEmpty())
    {
        return false;
    }

    wxFileDialog dialog(wxTheApp->GetTopWindow(), title, wxEmptyString, wxEmptyString,
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (dialog.ShowModal() == wxID_OK)
    {
        if (IsProjectFilenameUsed(dialog.GetPath()))
        {
            MsgBox(_("Sorry, this project is already in use.\nPlease choose another project name."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        wxString ext = FileUtilities::GetExtension(dialog.GetPath());
        if (!FindProjectTemplateByExtension(ext))
        {
            MsgBox(_("Sorry, this extension is not recognised."), GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        pxProject* newProject = New(dialog.GetPath());
        return newProject != NULL;
    }
    else
        return false;
}

pxProject* pxProjectManager::New(const wxString& filename, bool replaceProject)
{
    if (replaceProject)
    {
        if (!SaveModifiedAll(false))
            return NULL;
        Close(true);
    }

    pxProject* newProject = CreateProject(filename);
    if (newProject)
        AddProject(newProject);
    else
        return NULL;

#if 0
    // Give modules a chance to do something after the
    // project object has been created.
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectCreate(newProject);
    }
#endif

    wxString f(filename);
    // Can't do this, we may have multiple project extensions now.
#if 0
    wxStripExtension(f);
    f += wxT(".") + GetProjectExtension();
#endif

    if (!newProject->InitNewProject(f))
    {
        wxString title(pxGetProjectManager().GetAppTitle());
        wxString msg(wxString::Format(_("Sorry, could not create project %s.\n\nThe file may already be in use."), f.c_str()));
        pxGetProjectManager().MsgBox(msg, title, wxOK|wxICON_INFORMATION);

        newProject->SetAllModified(false);
        newProject->Close();
        return NULL;
    }
    else
    {
        return newProject;
    }
}

// Returns false only if the user vetoed the close.
// This function closes ALL projects.

bool pxProjectManager::Close(bool initRoot)
{
    // On wxGTK, can cause unexpected UI update events
    // wxBusyCursor busy;

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        
        bool withoutSaving = false;
        if (project->IsReadOnly())
            withoutSaving = true;

        if (!project->Close(withoutSaving))
            return false;
        node = next;
    }
    ClearClipboard();
    return true;
}

//// View operations
void pxProjectManager::AddView(pxView* view)
{
    wxASSERT_MSG( !m_views.Member(view), _T("View should not be in project manager already"));
    m_views.Append(view);
}

void pxProjectManager::RemoveView(pxView* view)
{
    m_views.DeleteObject(view);
}

void pxProjectManager::AddProject(pxProject* project)
{
    wxASSERT_MSG( (!m_projects.Member(project)), _T("Project already added!"));

    if (!m_projects.Member(project))
    {
        GetRootNode()->AddChild(project->GetProjectRootNode());
        m_projects.Append(project);
    }
}

void pxProjectManager::RemoveProject(pxProject* project)
{
    // Might deliberately not be a member, if loading the project
    // just to inspect it.
    //wxASSERT_MSG( (m_projects.Member(project)), _T("Project not a member."));

    if (project->GetProjectRootNode())
        GetRootNode()->RemoveChild(project->GetProjectRootNode());
    m_projects.DeleteObject(project);
}

/// Returns true if the project is found in the project manager.
bool pxProjectManager::ProjectExists(pxProject* project)
{
    return (m_projects.Find(project) != NULL);
}

// Check if this file is already being used for a loaded project
bool pxProjectManager::IsProjectFilenameUsed(const wxString& filename) const
{
    return FindProjectByFilename(filename) != NULL;
}

// Find the project by filename
pxProject* pxProjectManager::FindProjectByFilename(const wxString& filename) const
{
    wxString file(filename);
#ifdef __WXMSW__
    file.LowerCase();
#endif

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        wxString file2(project->GetFilename());
#ifdef __WXMSW__
        file2.LowerCase();
#endif
        if (file2 == file)
            return project;
        node = node->GetNext();
    }
    return NULL;
}

#if 0
/// Assign identifiers to all documents, so we can refer to them
void pxProjectManager::AssignIdentifiers()
{
    long id = 1;
    pxDocument* doc = GetRootNode();

    while (doc)
    {
        doc->SetId(id);
        doc = FindNextDocument(doc);
        id ++;
    }

}
#endif

/// Find a document by identifier
pxDocument* pxProjectManager::FindDocumentById(long id, pxDocument* root)
{
    if (!root)
        root = GetRootNode();
    pxDocument* doc = root;

    while (doc)
    {
        if (doc->GetId() == id)
            return doc;
        doc = FindNextDocument(doc, root);
    }

    return NULL;
}


// Search operations

bool pxProjectManager::Search(const wxString& searchString)
{
    if (!pxGetProjectManager().GetListCtrl())
        return false;

    // This is a really noddy implementation, to be improved.
    // TODO: search only the branch below the selection.
    // TODO: search content as well as title.
    // TODO: allow case-[in]sensitive search
    // TODO: allow regexp search

    wxBusyCursor busy;

    ClearSearchResults();

    pxDocument* doc = GetRootNode();
    pxDocument* searchInHierarchy = doc;

    bool searchUnderSelection = false;
    bool searchIgnoreCase = true;
    bool searchTitlesOnly = true;
    pxGetProjectManager().GetConfigValue(wxT("Search/SearchUnderSelection"), searchUnderSelection);
    pxGetProjectManager().GetConfigValue(wxT("Search/SearchIgnoreCase"), searchIgnoreCase);
    pxGetProjectManager().GetConfigValue(wxT("Search/SearchTitlesOnly"), searchTitlesOnly);

    if (searchUnderSelection && GetContextOrSelectedDocument())
    {
        searchInHierarchy = GetContextOrSelectedDocument();
        doc = searchInHierarchy;
    }

    bool findAll = false;
    if (searchString == _T("*"))
        findAll = true;

    wxString searchString1(searchString);

    if (searchIgnoreCase)
        searchString1.MakeLower();

    int searchFlags = pxSEARCH_TITLE;

    if (searchIgnoreCase)
        searchFlags |= pxSEARCH_CASE_INSENS;
    if (searchTitlesOnly)
        searchFlags |= pxSEARCH_TITLE_ONLY;

//    int i = 0;
    while (doc)
    {
        wxString name(doc->GetName());

        if (searchIgnoreCase)
            name.MakeLower();

        if (!doc->IsKindOf(CLASSINFO(pxRootDocument)))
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
                pxSearchData data(doc->GetName(), formattedDate, doc->GetParentPath(), doc->GetIconName(), doc);
                AddSearchItem(data);
                doc->SetListItem(GetListCtrl()->GetItemCount()-1);
            }
        }

        doc = FindNextDocument(doc, searchInHierarchy);
    }

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnSearch(searchString, searchFlags, this);
    }

    pxFrame* frame = wxDynamicCast(wxTheApp->GetTopWindow(), pxFrame);

    int n = m_searchResults.GetCount();
    if (n > 0)
    {
        SearchFirst(); // Display first found document, if any
        wxString str;
        if (n == 1)
            str.Printf(_("1 document found."));
        else
            str.Printf(_("%d documents found."), n);

        if (frame)
        {
            frame->GetStatusBarHelper().SetTransientMessage(str);
        }
    }
    else
    {
        if (frame)
        {
            frame->GetStatusBarHelper().SetTransientMessage(_("No documents found."));
        }
    }

    // Indicates that the search is complete.
    OnCompleteSearch();

    return (n > 0) ;
}

/// Can be called e.g. by pxModule::OnSearch
bool pxProjectManager::AddSearchItem(const pxSearchData& data)
{
    if (!GetListCtrl())
        return false;

    pxSearchData* newData = new pxSearchData(data);

    int i = GetListCtrl()->GetItemCount();

    wxListItem info;
    info.m_text = data.m_title;
    info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE | wxLIST_MASK_DATA;
    info.m_itemId = i;
    info.m_image = GetListCtrl()->GetNamedImageList().FindIconIndex(data.m_icon);
    info.m_data = (long) newData;
    
    /* long item = */ GetListCtrl()->InsertItem(info);

    m_searchResults.Append(newData);
    
    GetListCtrl()->SetItem(i, 1, data.m_date);
    GetListCtrl()->SetItem(i, 2, data.m_path);
    
    return true;
}

void pxProjectManager::OnCompleteSearch()
{
    // Implement something like this
#if 0
    bool searchShowReport = true; // Show the report after search
    pxGetProjectManager().GetConfigBool(wxT("SearchShowReport"), searchShowReport);

    if (searchShowReport)
    {
        pxGetApp().GetNotebookWindow()->SetSelection(1);
    }
#endif
}

bool pxProjectManager::DisplaySearchItem(const pxSearchData& data)
{
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (node->GetData()->DisplaySearchItem(data))
            return true;
    }

    pxDocument* doc = wxDynamicCast(data.m_object, pxDocument);

    if (doc)
    {
        DisplayDocument(doc, true);
        return true;
    }
    else
        return false;
}

bool pxProjectManager::SearchFirst()
{
    m_searchPosition = m_searchResults.GetFirst();

    if (m_searchPosition)
    {
        pxSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pxSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pxProjectManager::SearchLast()
{
    m_searchPosition = m_searchResults.GetLast();

    if (m_searchPosition)
    {
        pxSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pxSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pxProjectManager::SearchNext()
{
    if (m_searchPosition && m_searchPosition->GetNext())
    {
        m_searchPosition = m_searchPosition->GetNext();
    }
    if (m_searchPosition)
    {
        pxSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pxSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pxProjectManager::SearchPrevious()
{
    if (m_searchPosition && m_searchPosition->GetPrevious())
    {
        m_searchPosition = m_searchPosition->GetPrevious();
    }
    if (m_searchPosition)
    {
        pxSearchData* data = wxDynamicCast(m_searchPosition->GetData(), pxSearchData);
        if (data)
            return DisplaySearchItem(*data);
    }
    return false;
}

bool pxProjectManager::SearchOptions(wxWindow* parent)
{
    // Override to display search options
    return false;
}

bool pxProjectManager::CanSearch() const
{
    return (GetSelectedProject() != NULL);
}

bool pxProjectManager::CanSearchFirst() const
{
    return (m_searchResults.GetCount() > 0) ;
}

bool pxProjectManager::CanSearchLast() const
{
    return (m_searchResults.GetCount() > 0) ;
}

bool pxProjectManager::CanSearchNext() const
{
    return ((m_searchResults.GetCount() > 0) && m_searchPosition && m_searchPosition->GetNext()) ;
}

bool pxProjectManager::CanSearchPrevious() const
{
    return ((m_searchResults.GetCount() > 0) && m_searchPosition && m_searchPosition->GetPrevious()) ;
}

void pxProjectManager::RemoveFromSearchResults(wxObject* obj)
{
    if (!GetListCtrl())
        return;

    pxSearchData* data = NULL;
    wxObjectList::compatibility_iterator node = m_searchResults.GetFirst();
    while (node)
    {
        pxSearchData* d = (pxSearchData*) node->GetData();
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
        pxSearchData* itemData = (pxSearchData*) GetListCtrl()->GetItemData(i);
        if (itemData && itemData == data)
        {
            GetListCtrl()->DeleteItem(i);
            break;
        }
    }

    if (data)
    {
        pxDocument* doc = wxDynamicCast(data->m_object, pxDocument);
        if (doc)
            doc->SetListItem(-1);
    }

    delete data;
}

void pxProjectManager::ClearSearchResults()
{
    if (GetListCtrl())
    {
        // Remove all references to list items from documents
        long i = 0;
        for (i = 0; i < GetListCtrl()->GetItemCount(); i ++)
        {
            pxSearchData* data = (pxSearchData*) GetListCtrl()->GetItemData(i);
            if (data)
            {
                pxDocument* doc = wxDynamicCast(data->m_object, pxDocument);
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
// This is called from pxSearchReportCtrl::OnColClick.

int pxProjectManager::CompareItems(pxDocument* doc1, pxDocument* doc2, int col)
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
void pxProjectManager::SaveProjects()
{
    wxArrayString& stringList = GetProjectFiles();
    stringList.Clear();

    wxObjectList::compatibility_iterator node = m_projects.GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();
        wxString file(project->GetFilename());

        stringList.Add(file);

        node = node->GetNext();
    }
}

// Load last-loaded project file
bool pxProjectManager::LoadProjects()
{
    wxArrayString& stringList = GetProjectFiles();
    int n = stringList.GetCount();
    int i;
    for (i = 0; i < n; i++)
    {
        wxString name = stringList[i];
        if (wxFileExists(name))
        {
            Open(name, false);
        }
    }
    return (n > 0);
}

/// Load last project in the file history, returning false if
/// there were none.
bool pxProjectManager::LoadLastProject()
{
    if (m_fileHistory.GetCount() > 0)
    {
        if (wxFileExists(m_fileHistory.GetHistoryFile(0)))
            return Open(m_fileHistory.GetHistoryFile(0)) != NULL;
        else
            return false;
    }
    return false;
}

pxDocument* pxProjectManager::CreateNewDocument(const wxString& title, wxClassInfo* info,
    pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName,
    int flags, pxDocumentData* data)
{
    wxASSERT((parentDoc != NULL) && (parentDoc->GetProject() != NULL));

    return CreateNewDocument(title, FindTemplateByInfo(info, parentDoc->GetProject()), parentDoc, insertBefore, multiDocContainer, displayName, flags, data);
}

pxDocument* pxProjectManager::CreateNewDocument(const wxString& title, pxDocumentTemplate* docTemplate,
    pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName,
    int flags, pxDocumentData* data)
{
    pxDocument* doc = docTemplate->CreateDocumentForName(displayName);
    wxString errMsg;
    if (!docTemplate->CanCreateAsChild(parentDoc, doc, title, displayName, errMsg))
    {
        MsgBox(errMsg, _("Document Creation Problem"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
        delete doc;
        return NULL;
    }

    if (!doc)
        return (pxDocument*) NULL;

    doc->SetName(title);

    if (doc)
    {
        doc->SetProject(parentDoc->GetProject());
        parentDoc->AddChild(doc, insertBefore);
        if (!doc->CreateNewDocument(flags, data)) // Create new storage for document
        {
            delete doc;
            return NULL;
        }

        if (multiDocContainer)
        {
            // Don't try to add to navigator if the parent hasn't been asociated yet
            if (parentDoc->GetNavigatorItem())
            {
                AssociateDocument(doc, parentDoc);
                if ((flags & pxNEW_DOCUMENT_NO_DISPLAY) == 0)
                    DisplayDocument(doc, multiDocContainer, true);
            }
        }
        docTemplate->OnNewDocument(parentDoc, doc);
        doc->RefreshParentDisplay();

        if (pxGetProjectManager().GetProjectStructureUndo() && doc->GetProject()->GetCommandProcessor() && !pxProjectCommand::SuppressingUndo())
        {
            pxProjectCommand* cmd = new pxProjectCommand(_("New Document"),
                new pxProjectCommandState(pxProjectCommandState::InsertFileState, doc->GetProject(), doc), true /* ignore first */);
            doc->GetProject()->GetCommandProcessor()->Submit(cmd);
        }

        if (parentDoc->GetProject())
            parentDoc->GetProject()->SetAllModified(true);
    }
    return doc;
}

// Update the views in case the toolbar was (un)shown, etc.
void pxProjectManager::UpdateViewLayouts()
{
    bool show = true;
    pxGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);
    // wxObjectList::compatibility_iterator node = m_views.GetFirst();
    wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        pxContainerWindow* container = view->GetContainerWindow();
        if (container)
        {
            pxCONTAINERTOOLBARCLASS* toolbar = view->GetToolbar();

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

bool pxProjectManager::TreePasteBefore()
{
    if (!TreeCanPasteBefore())
        return false;

    return (NULL != PasteNote(GetContextOrSelectedDocument()->GetParent(), GetContextOrSelectedDocument()));
}

bool pxProjectManager::TreePasteAfter()
{
    if (!TreeCanPasteAfter())
        return false;

    pxDocument* nextDoc = FindNextSibling(GetContextOrSelectedDocument());
    return (NULL != PasteNote(GetContextOrSelectedDocument()->GetParent(), nextDoc));
}

bool pxProjectManager::TreePasteAsChild()
{
    if (!TreeCanPasteAsChild())
        return false;

    return (NULL != PasteNote(GetContextOrSelectedDocument(), NULL));
}

bool pxProjectManager::TreeMoveUnderHere()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    pxProject* project = doc->GetProject();
    if (!project)
        return false;

    pxMultipleDocumentSelectionDialog dialog(project->GetProjectRootNode(), pxGetProjectManager().GetMainFrame());
    dialog.SetLabel(_("Select the documents you wish to move."));
    if (dialog.ShowModal() == wxID_OK)
    {
        wxList& documentSelections = dialog.GetDocumentSelections();

        if (pxGetProjectManager().GetProjectStructureUndo() && project->GetCommandProcessor())
        {
            pxProjectCommand* cmd = new pxProjectCommand(_("Move Documents"));

            size_t i;
            for (i = 0; i < documentSelections.GetCount(); i++)
            {
                pxDocument* otherDoc = wxDynamicCast(documentSelections[i], pxDocument);
                if (doc != otherDoc && !doc->IsDescendant(otherDoc))
                {
                    if (otherDoc->IsModified())
                    {
                        otherDoc->SaveRecursively(pxSAVE_QUIET);
                    }

                    cmd->AddState(new pxProjectCommandState(pxProjectCommandState::Move, project, otherDoc, doc, NULL));
                }
            }

            project->GetCommandProcessor()->Submit(cmd);
        }
        else
        {
            // Preserve ID
            pxGetProjectManager().SetPasteInDrag(true);

            size_t i;
            for (i = 0; i < documentSelections.GetCount(); i++)
            {
                pxDocument* otherDoc = wxDynamicCast(documentSelections[i], pxDocument);
                if (doc != otherDoc && !doc->IsDescendant(otherDoc))
                {
                    if (otherDoc->IsModified())
                    {
                        if (!otherDoc->SaveRecursively(pxSAVE_QUIET))
                        {
                            pxGetProjectManager().SetPasteInDrag(false);
                            return false;
                        }
                    }
                    otherDoc->Cut();
                    if (pxGetProjectManager().GetTreeClipboard())
                    {
                        pxGetProjectManager().GetTreeClipboard()->Paste(doc, NULL);
                        SetTreeClipboard(NULL);
                        SetClipboardProject(NULL);
                    }
                }
            }

            pxGetProjectManager().SetPasteInDrag(false);
        }

        return true;
    }

    return false;
}

bool pxProjectManager::TreeSwapPrevious()
{
    if (!TreeCanSwapPrevious())
        return false;

    return false;
}

bool pxProjectManager::TreeSwapNext()
{
    if (!TreeCanSwapNext())
        return false;

    return false;
}

bool pxProjectManager::TreeCut()
{
    if (!TreeCanCut())
        return false;

    pxDocument* doc = GetContextOrSelectedDocument();
    return CutNote(doc);
}

bool pxProjectManager::TreeDelete()
{
    if (!TreeCanDelete())
        return false;

    pxDocument* doc = GetContextOrSelectedDocument();
    return DeleteNote(doc);
}

bool pxProjectManager::TreeCopy()
{
    if (!TreeCanCopy())
        return false;

    pxDocument* doc = GetContextOrSelectedDocument();
    return CopyNote(doc);
}

bool pxProjectManager::TreeRename()
{
    if (!TreeCanRename())
        return false;

    pxDocument* doc = GetContextOrSelectedDocument();
    return RenameDocument(doc);
}

bool pxProjectManager::TreeCloseProject()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (doc && doc->GetProject())
    {
        // Don't use a deleted document
        pxGetProjectManager().SetContextDocument(NULL);
        return doc->GetProject()->Close();
    }
    else
        return false;
}

bool pxProjectManager::TreeCanPasteBefore()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc || !doc->GetParent())
        return false;

    return CanPasteNote(doc->GetParent(), doc);
}

bool pxProjectManager::TreeCanPasteAfter()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    pxDocument* nextDoc = FindNextSibling(doc);
    if (!doc->GetParent())
        return false;

    return CanPasteNote(doc->GetParent(), nextDoc);
}

bool pxProjectManager::TreeCanPasteAsChild()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    return CanPasteNote(doc, NULL);
}

bool pxProjectManager::TreeCanMoveUnderHere()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    if (doc->GetClassInfo() == CLASSINFO(pxRootDocument) ||
        doc->GetClassInfo() == CLASSINFO(pxProjectRootNode) ||
        (doc->GetProject() && doc->GetProject()->IsReadOnly()))
        return false;
    return true;
}

bool pxProjectManager::TreeCanSwapPrevious()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    // ???
    return false;
}

bool pxProjectManager::TreeCanSwapNext()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    if (!doc)
        return false;

    // ???
    return false;
}

bool pxProjectManager::TreeCanCut()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    return CanCutNote(doc);
}

bool pxProjectManager::TreeCanDelete()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    return CanDeleteNote(doc);
}

bool pxProjectManager::TreeCanCopy()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    return CanCopyNote(doc);
}

bool pxProjectManager::TreeCanRename()
{
    pxDocument* doc = GetContextOrSelectedDocument();
    return CanRenameDocument(doc);
}

///// Tree clipboard operations

// Cut document (remove from hierarchy and store in clipboard)
bool pxProjectManager::CutNote(pxDocument* doc)
{
    return doc->Cut();
}

// Delete document (remove from hierarchy)
bool pxProjectManager::DeleteNote(pxDocument* doc)
{
    return doc->Delete();
}

// Copy document (store in clipboard)
bool pxProjectManager::CopyNote(pxDocument* doc)
{
    return doc->Copy();
}

// Rename document
bool pxProjectManager::RenameDocument(pxDocument* doc)
{
    if (CanRenameDocument(doc))
    {
        wxString title = doc->GetName();
        wxString ans = wxGetTextFromUser(_("Please enter a new title."), _("Rename document"),
            title);
        if (!ans.IsEmpty() && title != ans)
        {
            doc->OnChangeTitle(ans);
        }
        return true;
    }
    else
        return false;
}

// Paste contents of tree clipboard at the specified position.
pxDocument* pxProjectManager::PasteNote(pxDocument* parent, pxDocument* insertAt)
{
    if (CanPasteNote(parent, insertAt))
    {
        // If pasting in drag, we want to use the same object so the id remains the same.
        if (GetPasteInDrag())
        {
            pxDocument* doc = m_treeClipboard;
            if (!GetPasteInDrag())
                doc->SetCreationDate(wxDateTime::Now());

            // TODO: shouldn't we adapt to new project, espec. ids?
            doc->SetProject(parent->GetProject());
            //doc->SaveRecursively(pxSAVE_QUIET);
            m_treeClipboard->Paste(parent, insertAt);
            doc->SaveRecursively(pxSAVE_QUIET);
            parent->GetProject()->GetProjectStorage()->UnscheduleObjectForDeletion(this, parent->GetProject(), doc);

            SetTreeClipboard(NULL);
            SetClipboardProject(NULL);

            ShowDocument(doc, true);

            return doc;
        }
        else
        {
            pxDocument* newDoc = m_treeClipboard->DeepClone(parent->GetProject());
            if (newDoc)
            {
                if (!GetPasteInDrag())
                    newDoc->SetCreationDate(wxDateTime::Now());
                newDoc->SetProject(parent->GetProject());

                // Problem: we don't have parent yet. Try saving after paste.
                //newDoc->SaveRecursively(pxSAVE_QUIET);
                newDoc->Paste(parent, insertAt);
                newDoc->SaveRecursively(pxSAVE_QUIET);
                parent->GetProject()->GetProjectStorage()->UnscheduleObjectForDeletion(this, parent->GetProject(), newDoc);

                ShowDocument(newDoc, true);

                return newDoc;
            }
        }
    }
    return NULL;
}

// Can we paste a note at this position in the tree?
bool pxProjectManager::CanPasteNote(pxDocument* parent, pxDocument* insertAt)
{
    // TODO:
    // if we do paste into another project, we must copy/move files to new location
    // (eventually extend it to copy notes).

    if (!m_treeClipboard)
        return false;

    return m_treeClipboard->CanPaste(parent, insertAt);
}

// Can we cut a note at this position?
bool pxProjectManager::CanCutNote(pxDocument* doc)
{
    return (doc && doc->CanCut());
}

// Can we delete a note at this position?
bool pxProjectManager::CanDeleteNote(pxDocument* doc)
{
    return (doc && doc->CanDelete());
}

// Can we copy a note at this position?
bool pxProjectManager::CanCopyNote(pxDocument* doc)
{
    return (doc && doc->CanCopy());
}

// Can we rename this document?
bool pxProjectManager::CanRenameDocument(pxDocument* doc)
{
    return (doc && !(doc->GetProject() && doc->GetProject()->IsReadOnly()) && doc->GetParent() && !doc->GetLocked() /* && doc->GetView() != NULL */);
}

// Clear the clipboard
void pxProjectManager::ClearClipboard()
{
    if (m_treeClipboard)
    {
        wxASSERT_MSG( (m_treeClipboard->GetParent() == (pxDocument*) NULL), _T("Parent must be NULL when clearing clipboard!") );

        m_treeClipboard->DeleteDocument();
        m_treeClipboard = (pxDocument*) NULL;
        m_clipboardProject = (pxProject*) NULL;
    }
}

// Clear the clipboard if the contents are associated with
// this project
void pxProjectManager::ClearClipboardIfFromProject(pxProject* project)
{
    if (project == m_clipboardProject)
    {
        ClearClipboard();
    }
}

/// Set the internal clipboard
void pxProjectManager::SetClipboard(pxDocument* doc)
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
bool pxProjectManager::CanImport() const
{
    pxDocument* doc = GetSelectedDocument();
    if (!doc)
        return false;

    // View can be NULL, surely?
//    wxASSERT_MSG( (doc->GetView() != NULL), _T("View can't be NULL in CanImport"));

    if (!doc->GetView())
        return false;

    return doc->GetView()->CanImport();
}

// Ask the selected view to do an import operation
bool pxProjectManager::Import(wxWindow* parent)
{
    if (CanImport())
    {
        return GetSelectedDocument()->GetView()->Import(parent);
    }
    else
        return false;
}

// Explore the project folder using Windows Explorer
bool pxProjectManager::CanExplore()
{
#ifdef __WXMSW__
    pxProject* project = GetSelectedProject();
    return (project != NULL);
#else
    return false;
#endif
    return true;
}

bool pxProjectManager::Explore()
{
#ifdef __WXMSW__
    pxProject* project = GetSelectedProject();
    if (project == NULL)
        return false;
    wxString path(project->GetFilename());
    if (path != wxEmptyString)
    {
        path = wxPathOnly(path);
        wxExecute(wxString(_T("explorer.exe ")) + path);
    }

#else
    MsgBox(_("Sorry, this feature only implemented under Windows."), GetAppTitle(), wxOK|wxICON_EXCLAMATION);
    return false;
#endif
    return true;
}

// View the project properties
bool pxProjectManager::CanViewProjectProperties()
{
    pxProject* project = GetSelectedProject();
    if (!project)
        return false;
    return project->CanViewProjectProperties();
}

bool pxProjectManager::ViewProjectProperties(wxWindow* parent)
{
    pxProject* project = GetSelectedProject();
    if (project == NULL || !project->CanViewProjectProperties())
        return false;

    return project->ViewProjectProperties(parent);
}

// Export the project as HTML
bool pxProjectManager::CanExportHTML()
{
    pxProject* project = GetSelectedProject();
    return (project != NULL);
}

bool pxProjectManager::ExportHTML()
{
    pxProject* project = GetSelectedProject();
    if (project == NULL)
        return false;

    return project->ExportHTML();
}

/// Creates the document context menu.
wxMenu* pxProjectManager::CreateDocumentContextMenu(pxDocument* doc)
{
    return doc->CreateMenu();
}

/// Can we sort children?
bool pxProjectManager::CanSortChildren() const
{
    pxDocument* selDocument = GetContextOrSelectedDocument();
    return (selDocument && selDocument->IsFolder() && GetSelectedProject());
}

/// Sort children
void pxProjectManager::SortChildren(bool alphabetical)
{
    pxDocument* selDocument = GetContextOrSelectedDocument();
    if (selDocument && selDocument->IsFolder() && GetSelectedProject())
    {
        // Works better if the parent folder is selected, otherwise selection will keep
        // changing and documents will be viewed unnecessary
        if (selDocument != GetSelectedDocument())
            ShowDocument(selDocument, true);

        GetSelectedProject()->SortByTitle(selDocument, true /* sort folders */, alphabetical);
    }
}

/*
 * View an HTML file: Windows only at present
 */

void pxProjectManager::ViewHTMLFile(const wxString& url)
{
    pxViewHTMLFile(url);
}

//// Document template operations
void pxProjectManager::AddTemplate(pxDocumentTemplate* docTemplate)
{
    // By default, add to first project template, if found.
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    if (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        t->AddTemplate(docTemplate);
    }
    else
        wxLogError(_("You need to add at least one project template."));
}

pxDocumentTemplate* pxProjectManager::FindTemplateByInfo(wxClassInfo* docInfo, pxProject* project)
{
    if (project && project->GetTemplate())
    {
        pxDocumentTemplate* t = project->GetTemplate()->FindTemplateByInfo(docInfo);
        if (t)
            return t;
        else if (m_globalDocumentTemplates)
            return m_globalDocumentTemplates->FindTemplateByInfo(docInfo);
    }
    else if (m_globalDocumentTemplates)
    {
        pxDocumentTemplate* t = m_globalDocumentTemplates->FindTemplateByInfo(docInfo);
        if (t)
            return t;
    }

    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        pxDocumentTemplate* docTempl = t->FindTemplateByInfo(docInfo);
        if (docTempl)
            return docTempl;
        node = node->GetNext();
    }
    return NULL;
}

pxDocumentTemplate* pxProjectManager::FindTemplateByType(const wxString& typeName, pxProject* project)
{
    if (project)
    {
        pxDocumentTemplate* t = project->GetTemplate()->FindTemplateByType(typeName);
        if (t)
            return t;
        else if (m_globalDocumentTemplates)
            return m_globalDocumentTemplates->FindTemplateByType(typeName);
    }
    else if (m_globalDocumentTemplates)
    {
        pxDocumentTemplate* t = m_globalDocumentTemplates->FindTemplateByType(typeName);
        if (t)
            return t;
    }

    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        pxDocumentTemplate* docTempl = t->FindTemplateByType(typeName);
        if (docTempl)
            return docTempl;
        node = node->GetNext();
    }
    return NULL;
}

pxDocumentTemplate* pxProjectManager::FindTemplateByExtension(const wxString& ext, pxProject* project)
{
    if (project)
    {
        pxDocumentTemplate* t = project->GetTemplate()->FindTemplateByExtension(ext);
        if (t)
            return t;
        else if (m_globalDocumentTemplates)
            return m_globalDocumentTemplates->FindTemplateByExtension(ext);
    }
    else if (m_globalDocumentTemplates)
    {
        pxDocumentTemplate* t = m_globalDocumentTemplates->FindTemplateByExtension(ext);
        if (t)
            return t;
    }

    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        pxDocumentTemplate* docTempl = t->FindTemplateByExtension(ext);
        if (docTempl)
            return docTempl;
        node = node->GetNext();
    }
    return NULL;
}

pxDocumentTemplate* pxProjectManager::FindTemplateByDisplayName(const wxString& displayName, pxProject* project)
{
    if (project)
    {
        pxDocumentTemplate* t = project->GetTemplate()->FindTemplateByDisplayName(displayName);
        if (t)
            return t;
        else if (m_globalDocumentTemplates)
            return m_globalDocumentTemplates->FindTemplateByDisplayName(displayName);
    }
    else if (m_globalDocumentTemplates)
    {
        pxDocumentTemplate* t = m_globalDocumentTemplates->FindTemplateByDisplayName(displayName);
        if (t)
            return t;
    }

    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        pxDocumentTemplate* docTempl = t->FindTemplateByDisplayName(displayName);
        if (docTempl)
            return docTempl;
        node = node->GetNext();
    }
    return NULL;
}

//// Project template operations
pxProjectTemplate* pxProjectManager::AddProjectTemplate(pxProjectTemplate* projectTemplate)
{
    m_projectTemplates.Append(projectTemplate);
    return projectTemplate;
}

pxProjectTemplate* pxProjectManager::FindProjectTemplateByInfo(wxClassInfo* projectInfo)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->GetProjectInfo() == projectInfo)
            return t;

        node = node->GetNext();
    }
    return NULL;
}

pxProjectTemplate* pxProjectManager::FindProjectTemplateByType(const wxString& typeName)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->GetTypeName() == typeName)
            return t;

        node = node->GetNext();
    }
    return NULL;
}

pxProjectTemplate* pxProjectManager::FindProjectTemplateByExtension(const wxString& ext)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->GetExtensions().Index(ext.Lower()) != wxNOT_FOUND)
            return t;
        node = node->GetNext();
    }
    return NULL;
}

pxProjectTemplate* pxProjectManager::FindProjectTemplateByDisplayName(const wxString& displayName)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        if (t->GetDisplayName() == displayName)
            return t;
        node = node->GetNext();
    }
    return NULL;
}

void pxProjectManager::ClearTemplates()
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        delete t;
        node = node->GetNext();
    }
    m_projectTemplates.Clear();

    delete m_globalDocumentTemplates;
    m_globalDocumentTemplates = NULL;
}

void pxProjectManager::AddIcon(const wxString& name, const wxIcon& icon)
{
    //m_imageListManager.AddIcon(name, icon);
    wxBitmap bitmap;
    bitmap.CopyFromIcon(icon);
    wxASSERT(bitmap.IsOk());

    if (bitmap.IsOk())
        AddIcon(name, bitmap);
}

void pxProjectManager::AddIcon(const wxString& name, const wxBitmap& bitmap)
{
    m_imageStore.AddBitmap(name, bitmap);
}

void pxProjectManager::AddIcon(const wxBitmapPack& bundle)
{
    m_imageStore.Add(bundle);
}

#if 0
// Returns the image list used for storing small images.
wxImageList* pxProjectManager::GetImageList(const wxSize& sz)
{
    return m_imageListManager.FindOrCreateImageList(sz);
}
#endif

// Finds the index in the image list, from the given icon name.
// This function will normally only be used internally by the framework.

#if 0
int pxProjectManager::FindIconIndex(const wxString& name, const wxSize& sz)
{
    return m_imageListManager.FindOrCreateIconIndex(name, sz);
}
#endif

// Gets the bitmap.
wxBitmap pxProjectManager::FindBitmap(const wxString& name, const wxSize& sz)
{
    return m_imageStore.GetBitmap(name, sz);
}

// Gets the icon.
wxIcon pxProjectManager::FindIcon(const wxString& name, const wxSize& sz)
{
    return m_imageStore.GetIcon(name, sz);
    //return m_imageListManager.FindOrCreateIcon(name, sz);
}

// Override to provide user customization
bool pxProjectManager::GetConfigValue(const wxString& name, wxVariant& value)
{
    return false;
}

bool pxProjectManager::GetConfigValue(const wxString& name, bool& value)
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
            return true;
        }
        else
            return false;
    }
}

bool pxProjectManager::GetConfigValue(const wxString& name, wxString& value)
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
            return true;
        }
        else
            return false;
    }
}

bool pxProjectManager::GetConfigValue(const wxString& name, long& value)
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
            return true;
        }
        else
            return false;
    }
}

bool pxProjectManager::GetConfigValue(const wxString& name, int& value)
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
            return true;
        }
        else
            return false;
    }
}

wxVariant pxProjectManager::GetConfigValueVariant(const wxString& name, const wxVariant& defaultValue)
{
    wxVariant val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

bool pxProjectManager::GetConfigValueBool(const wxString& name, bool defaultValue)
{
    bool val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

wxString pxProjectManager::GetConfigValueString(const wxString& name, const wxString& defaultValue)
{
    wxString val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

long pxProjectManager::GetConfigValueLong(const wxString& name, long defaultValue)
{
    long val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

int pxProjectManager::GetConfigValueInt(const wxString& name, int defaultValue)
{
    int val;
    if (GetConfigValue(name, val))
        return val;
    else
        return defaultValue;
}

bool pxProjectManager::SetConfigValue(const wxString& name, bool value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return false;
}

bool pxProjectManager::SetConfigValue(const wxString& name, const wxString& value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return false;
}

bool pxProjectManager::SetConfigValue(const wxString& name, long value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return false;
}

bool pxProjectManager::SetConfigValue(const wxString& name, int value)
{
    if (GetConfig())
    {
        return GetConfig()->Write(name, value);
    }
    else
        return false;
}

bool pxProjectManager::HasConfigEntry(const wxString& name)
{
    if (GetConfig())
        return GetConfig()->HasEntry(name);
    else
        return false;
}

void pxProjectManager::SetMultiDocumentMode(bool mode)
{
    m_multiDocumentMode = mode;

    wxFrame* topFrame = GetMainFrame();
    if (topFrame && GetMultiDocumentContainerWindowForFrame(topFrame))
        GetMultiDocumentContainerWindowForFrame(topFrame)->SetMultipleDocumentMode(mode);    
}

/// Saves config; first the project manager's internal data,
/// then each module's.
bool pxProjectManager::SaveConfig(wxConfigBase& config)
{
    // wxLogDebug(wxT("Saving frame size %d, %d"), m_mainWindowRect.GetSize().x, m_mainWindowRect.GetSize().y);

    config.Write(wxT("Windows/MainWindowX"), (long) m_mainWindowRect.x);
    config.Write(wxT("Windows/MainWindowY"), (long) m_mainWindowRect.y);
    config.Write(wxT("Windows/MainWindowWidth"), (long) m_mainWindowRect.width);
    config.Write(wxT("Windows/MainWindowHeight"), (long) m_mainWindowRect.height);

#if 0
    if (IsLogging())
    {
        wxLogMessage(wxT("Recording main window size (%d, %d) (%d x %d)"), m_mainWindowRect.x, m_mainWindowRect.y,
            m_mainWindowRect.width, m_mainWindowRect.height);
        wxLog::FlushActive();
    }
#endif

    config.Write(wxT("Windows/MainWindowStatus"), (long) m_mainWindowStatus);
    config.Write(wxT("Windows/WorkspaceSplitterSize"), (long) m_projectWorkspaceSplitterSize);
    config.Write(wxT("Windows/TopLevelSplitterSize"), (long) m_topLevelSplitterSize);
    config.Write(wxT("View/MultiDocumentMode"), m_multiDocumentMode);

    config.Write(wxT("FindReplace/FindText"), m_findData.GetFindString());    
    config.Write(wxT("FindReplace/ReplaceText"), m_findData.GetReplaceString());
    config.Write(wxT("FindReplace/FindReplaceFlags"), m_findData.GetFlags());

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->SaveConfig(config);
    }

    SaveTemplateSettings(config);

    return true;
}

bool pxProjectManager::SaveConfig()
{
    wxConfigBase *pConfig = GetConfig();
    if (pConfig )
        return SaveConfig(*pConfig );

    return false;
}

/// Loads config; first the project manager's internal data,
/// then each module's.
bool pxProjectManager::LoadConfig(wxConfigBase& config)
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
                sz.x = (int) (displaySz.x * 0.94);
                sz.y = (int) (displaySz.y * 0.94);
                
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
        SetConfigValue(wxT("FindReplace/WrapFind"), true);
        SetConfigValue(wxT("FindReplace/DocWrapFind"), false);
        SetConfigValue(wxT("FindReplace/DocWrapReplace"), false);
    }

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->LoadConfig(config);
    }

    LoadTemplateSettings(config);

    m_autoSaveRegistry.LoadRegistry(config);

    return true;
}

bool pxProjectManager::LoadConfig()
{
    wxConfigBase *pConfig = GetConfig();
    if (pConfig )
        return LoadConfig(*pConfig );

    return false;
}

// Load config for template settings
bool pxProjectManager::LoadTemplateSettings(wxConfigBase& config)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        t->LoadConfig(config);
        node = node->GetNext();
    }
    if (m_globalDocumentTemplates)
        m_globalDocumentTemplates->LoadConfig(config);

    return true;
}

// Load config for template settings
bool pxProjectManager::SaveTemplateSettings(wxConfigBase& config)
{
    wxObjectList::compatibility_iterator node = m_projectTemplates.GetFirst();
    while (node)
    {
        pxProjectTemplate* t = (pxProjectTemplate*) node->GetData();
        t->SaveConfig(config);
        node = node->GetNext();
    }
    if (m_globalDocumentTemplates)
        m_globalDocumentTemplates->SaveConfig(config);

    return true;
}

/// Override to customize fonts
wxFont pxProjectManager::GetStandardFont(int id)
{
    switch (id)
    {
    case pxFONT_MULTILINE_TEXT:
        return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    case pxFONT_TITLE:
        return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    }
    return wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
}

/// Override to customize colours
wxColour pxProjectManager::GetStandardColour(int id)
{
    switch (id)
    {
    case pxCOLOUR_TITLEBAR:
        return GetDocumentTitleColour();
    case pxCOLOUR_BACKGROUND:
        return wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
    default:
        break;
    }
    return wxColour();
}

/// Refreshes the appearance for visible document(s)
void pxProjectManager::RefreshAppearance()
{
    // get all shown views
#if 1
    wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
    //wxObjectList::compatibility_iterator node = m_views.GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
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
wxString pxProjectManager::GetStandardTerminology(int id, bool capitalizeFirst)
{
    wxString str;
    switch (id)
    {
    case pxTERMINOLOGY_PROJECTS:
        str = _("projects");
        break;
    case pxTERMINOLOGY_PROJECT:
        str = _("project");
        break;
    case pxTERMINOLOGY_DOCUMENTS:
        str = _("documents");
        break;
    case pxTERMINOLOGY_DOCUMENT:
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
wxString pxProjectManager::GetHTMLIconName(const wxString& artId)
{
    if (artId == pxART_FOLDER_ICON_ID)
        return wxT("folder.gif");
    else if (artId == pxART_IMAGE_ICON_ID)
        return wxT("image.gif");
    else if (artId == pxART_TEXT_ICON_ID)
        return wxT("text.gif");
    else if (artId == pxART_URL_ICON_ID)
        return wxT("url.gif");
    else if (artId == pxART_PROJECT_ICON_ID)
        return wxT("project.gif");
    else if (artId == pxART_SHORTCUT_ICON_ID)
        return wxT("shortcut.gif");
    else
        return wxT("none.gif");
}

/// Clears the file history.
void pxProjectManager::ClearFileHistory()
{
    while (GetFileHistory().GetCount() > 0)
        GetFileHistory().RemoveFileFromHistory(0);
}

/// Handle save failure for a document
pxSaveFailureHandlingType pxProjectManager::OnDocumentSaveFailure(pxDocument* doc, const wxString& filename)
{
    wxWindow* parent = GetMainFrame();
    if (doc->GetView() && doc->GetView()->GetContainerWindow())
        parent = wxGetTopLevelParent(doc->GetView()->GetContainerWindow());

    wxString msg(wxString::Format(_("Could not save %s.\nReturn (Yes), continue anyway (No), or cancel this operation (Cancel)?"), filename.c_str()));
    int ans = MsgBox(msg, _("Saving Problem"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxCANCEL)
        return pxSaveFailureCancel;
    else if (ans == wxYES)
        return pxSaveFailureRetry;
    else
        return pxSaveFailureContinue;
}

/// Handle save failure for a project
pxSaveFailureHandlingType pxProjectManager::OnProjectSaveFailure(pxProject* WXUNUSED(project), const wxString& filename)
{
    wxWindow* parent = GetMainFrame();

    wxString msg(wxString::Format(_("Could not save %s.\nReturn (Yes), continue anyway (No), or cancel this operation (Cancel)?"), filename.c_str()));
    int ans = MsgBox(msg, _("Saving Problem"), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
    if (ans == wxCANCEL)
        return pxSaveFailureCancel;
    else if (ans == wxYES)
        return pxSaveFailureRetry;
    else
        return pxSaveFailureContinue;
}

// Message box that closes splash screen if necessary
int pxProjectManager::MsgBox(const wxString& message, const wxString& caption, long style, wxWindow *parent, int x, int y)
{
    return wxMessageBox(message, caption, style, parent, x, y);
}

// Launch file or document. This is the default implementation, and will need
// overriding for realistic behaviour.
int pxProjectManager::ExecuteFile(const wxString& location, wxWindow* parentWindow)
{
    return wxExecute(location);
}

// Sets the tab context menu
void pxProjectManager::SetTabContextMenu(wxMenu* menu)
{
    if (m_tabContextMenu != menu)
        delete m_tabContextMenu;
    m_tabContextMenu = menu;
}

// Do auto-save
bool pxProjectManager::AutoSave()
{
    if (GetAutoSave() && (wxGetLocalTime() > (GetLastTryAutoSaveTime() + pxGetProjectManager().GetAutoSaveInterval()*60)))
    {
        // If there will be a change, first save the current state
        wxList projects;
        wxObjectList::compatibility_iterator node = m_projects.GetFirst();
        while (node)
        {
            pxProject* project = (pxProject*) node->GetData();
            if (project->IsModified() && project->GetProjectStorage() && project->GetProjectStorage()->CanAutoSaveProjects(this))
            {
                projects.Append(project);
            }
            node = node->GetNext();
        }
        SetLastTryAutoSaveTime(wxGetLocalTime());
        if (projects.GetCount() > 0)
        {
#if 0
            wxBusyCursor busy;
            if (GetMainFrame() && GetMainFrame()->GetStatusBar())
                GetMainFrame()->GetStatusBar()->PushStatusText(_("Auto-saving..."));
#endif

            node = projects.GetFirst();
            while (node)
            {
                pxProject* project = (pxProject*) node->GetData();
                project->GetProjectStorage()->AutoSaveProject(this, project);                    
                
                node = node->GetNext();
            }

            m_autoSaveRegistry.SaveRegistry();
#if 0
            if (GetMainFrame() && GetMainFrame()->GetStatusBar())
                GetMainFrame()->GetStatusBar()->PopStatusText();
#endif
        }

        return true;
    }
    else
        return false;
}

// Do auto-save recovery if required
bool pxProjectManager::CheckAutoSaveRecover()
{
    if (m_autoSaveRegistry.GetCount() > 0)
    {
        // Make a copy, since items may be deleted in loop
        pxAutoSaveRegistry registry(m_autoSaveRegistry);
        size_t i;
        for (i = 0; i < registry.GetCount(); i++)
        {
            const pxAutoSaveItem& item = registry.GetItem(i);

            wxList::compatibility_iterator node = pxProject::GetHandlers().GetFirst();
            while (node)
            {
                pxProjectStorageHandler *handler = (pxProjectStorageHandler*)node->GetData();
                if (handler->CanRecoverProject(item.m_originalFilename))
                {
                    handler->RecoverProject(this, item, m_autoSaveRegistry);
                    break;
                }
                
                node = node->GetNext();
            }
        }

        m_autoSaveRegistry.Clear();
        m_autoSaveRegistry.SaveRegistry(* GetConfig());

        return true;
    }
    else
        return false;
}

// Clear auto-save
bool pxProjectManager::ClearAutoSave()
{
    m_autoSaveRegistry.Clear();
    if (GetConfig())
        m_autoSaveRegistry.SaveRegistry(* GetConfig());

    return true;
}

// Do temporarily-edited file recovery if required
bool pxProjectManager::CheckRecoverRelocatedFiles()
{
    if (m_autoSaveRegistry.GetRelocatedCount() > 0)
    {
        // Make a copy, since items may be deleted in loop
        pxAutoSaveRegistry registry(m_autoSaveRegistry);
        size_t i;
        for (i = 0; i < registry.GetRelocatedCount(); i++)
        {
            const pxAutoSaveItem& item = registry.GetRelocatedItem(i);

            wxList::compatibility_iterator node = pxProject::GetHandlers().GetFirst();
            while (node)
            {
                pxProjectStorageHandler *handler = (pxProjectStorageHandler*)node->GetData();
                if (handler->CanRecoverProject(item.m_originalFilename))
                {
                    handler->RecoverRelocatedProject(this, item, m_autoSaveRegistry);
                    break;
                }
                
                node = node->GetNext();
            }
        }

        m_autoSaveRegistry.ClearRelocated();
        m_autoSaveRegistry.SaveRegistry(* GetConfig());

        return true;
    }
    else
        return false;
}


// Sets the navigator object responsible for managing project
// navigation (whether tree, menus etc.)
void pxProjectManager::SetNavigator(pxProjectNavigator* navigator)
{
    if (m_projectNavigator && (navigator != m_projectNavigator))
        delete m_projectNavigator;

    m_projectNavigator = navigator;
}

// Called when the navigator window is touched, i.e. clicking on the item.
void pxProjectManager::OnTouchNavigator(wxEvent& event)
{
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnTouchNavigator(event);
    }
}

// Gets the document that will be the parent of this document, called by New Document dialog.
// If this returns NULL and forceParentCreation is false, the dialog will be non-committal about
// what parent will be used. If forceParentCreation is true, this function must return a parent
// or the creation will be cancelled.
pxDocument* pxProjectManager::GetNewDocumentParent(wxClassInfo* info, bool createAsChild, bool forceParentCreation, wxString& parentName)
{
    pxDocument* parentDoc = (pxDocument*) NULL;
    pxDocument* selDoc = pxGetProjectManager().GetContextOrSelectedDocument();
    if (selDoc)
    {
        // Don't create as a child of a project root (doesn't make sense)
        if (createAsChild || selDoc->IsKindOf(CLASSINFO(pxProjectRootNode)))
            parentDoc = selDoc;
        else
            parentDoc = selDoc->GetParent();
    }
    if (!parentDoc && pxGetProjectManager().GetSelectedProject())
        parentDoc = pxGetProjectManager().GetSelectedProject()->GetProjectRootNode();
    return parentDoc;
}

/// Returns the tag manager for the given project
wxTagManager* pxProjectManager::GetTagManager(pxProject* project)
{
    return & project->GetTagManager();
}

pxProject* pxActiveProject::sm_activeProject = NULL;

pxActiveProject::pxActiveProject(pxProject* project)
{
    m_previousProject = sm_activeProject;
    sm_activeProject = project;
}

pxActiveProject::~pxActiveProject()
{
    sm_activeProject = m_previousProject;
}
