/////////////////////////////////////////////////////////////////////////////
// Name:        pmprojman.h
// Purpose:     Document/project management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmprojman.h,v 1.16 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

/*!

  \mainpage GuIDE: a hierarchical project management library

  \section intro Introduction

  GuIDE is a bit like the standard document/view framework,
  in that it gives an application an easy way to work with
  documents and views, taking care of much of the housework.<P>

  GuIDE is geared towards the kinds of applications that
  consist of a hierarchy of files. It will take care of writing
  the index file and managing views, and supports dockable views
  whereby the user can drag on the titlebar of a view and
  pull it into its own frame.<P>

  The supplied tree control supports copy, cut, paste and drag operations.
  There is also support for searching
  (but not yet find and replace, which is important to implement).
  The results of a search are displayed a wxListCtrl, which is normally
  a tab on the main frame, next to the tree control.

  \section using Using GuIDE

  For now, please see samples/demo.

 */

#ifndef _PM_PMPROJMAN_H_
#define _PM_PMPROJMAN_H_

#include "wx/treectrl.h"
#include "wx/imaglist.h"
#include "wx/splitter.h"
#include "wx/datetime.h"
#include "wx/docview.h"
#include "wx/fdrepdlg.h"
#include "wx/toolbar.h"

#if pmUSE_AUI
#include "wx/aui/aui.h"
#endif

#include "guide/pmsymbols.h"
#include "guide/pmworkspace.h"
#include "guide/pmdocview.h"

class pmTreeCtrl;
class pmContainerWindow;
class pmFrame;
class pmProject;
class pmDocumentTemplate;
class WXDLLEXPORT wxHtmlEasyPrinting;
class WXDLLEXPORT wxVariant;
class WXDLLEXPORT wxNotebook;

class pmTreeCtrl;
class pmSearchReportCtrl;
class pmFrame;
class pmWelcomeWindow;
class pmSearchContainerWindow;
class wxUITheme;

// For pmProjectManager::GetSelectedDocument()
#define pmSELECTED_PARENT_DOCUMENT_ONLY 1
#define pmSELECTED_DOCUMENT_OR_CHILD 2

// UI elements to include (bitlist elements)
#define pmUI_PROJECT_TAB              1
#define pmUI_SEARCH_TAB               2
#define pmUI_WORKSPACETABS_LEFT       4
#define pmUI_WORKSPACETABS_RIGHT      8
#define pmUI_WORKSPACETABS_TOP        16
#define pmUI_WORKSPACETABS_BOTTOM     32
#define pmUI_CLIENT_AREA_NOTEBOOK     64
#define pmUI_OUTPUT_WINDOW            128

// File I/O style
#define pmFILE_IO_ASCII             1
#define pmFILE_IO_BINARY            2

// Event processing style, used to try different algorithms to debug event problems
#define pmEVENT_PROCESSEVENT_OLD    1
#define pmEVENT_PROCESSEVENT_NEW    2

// Appearance ids, for getting standard fonts, colours
// etc.

#define pmFONT_MULTILINE_TEXT       1
#define pmFONT_TITLE                2

#define pmCOLOUR_TITLEBAR           3
#define pmCOLOUR_BACKGROUND         4

// What projects are called
#define pmTERMINOLOGY_PROJECTS      5
#define pmTERMINOLOGY_PROJECT       6
#define pmTERMINOLOGY_DOCUMENTS     7
#define pmTERMINOLOGY_DOCUMENT      8

// New document creation flags
#define pmNEW_DOCUMENT_QUIET        0
#define pmNEW_DOCUMENT_PROMPT_TITLE 1

// Title styles
#define pmTITLE_STYLE_SHADOW                0x0001
#define pmTITLE_STYLE_CENTRE                0x0002
#define pmTITLE_STYLE_LEFT                  0x0004
#define pmTITLE_STYLE_BORDERS               0x0008
#define pmTITLE_STYLE_BOLD                  0x0010
#define pmTITLE_STYLE_NO_BACKGROUND_COLOUR  0x0020

// Export/printing styles

// Targetting internal HTML viewer
#define pmEXPORT_HTML_INTERNAL              0x0001

// Targetting fully-featured web browser
#define pmEXPORT_HTML_EXTERNAL              0x0002

/*!
 * Data for search
 */

class pmSearchData: public wxObject
{
public:
    DECLARE_CLASS(pmSearchData)

    pmSearchData(const wxString& title, const wxString& date, const wxString& path, const wxString& icon, wxObject* obj)
    {
        Assign(title, date, path, icon, obj);
    }

    pmSearchData(const pmSearchData& data)
    {
        Copy(data);
    }

    void operator =(const pmSearchData& data)
    {
        Copy(data);
    }

    void Copy(const pmSearchData& data)
    {
        m_title = data.m_title; m_date = data.m_date; m_path = data.m_path; m_icon = data.m_icon; m_object = data.m_object;
    }

    void Assign(const wxString& title, const wxString& date, const wxString& path, const wxString& icon, wxObject* obj)
    {
        m_title = title; m_date = date; m_path = path; m_icon = icon; m_object = obj;
    }

    wxString    m_title;
    wxString    m_date;
    wxString    m_path;
    wxString    m_icon;
    wxObject*   m_object;
};

/*!
 * pmProjectManager: manages projects. There is one project loaded at a time,
 * and one filename associated with a project (though in theory some tools may decide
 * to write separate files for certain data).
 */

class pmProjectManager: public wxObject
{
public:
    pmProjectManager();
    ~pmProjectManager();

//// Accessors

    /// Returns the list of projects.
    inline wxList& GetProjects() const { return (wxList&) m_projects; }

    /// Returns a string list of all currently-loaded project filenames.
    wxArrayString& GetProjectFiles() { return m_projectFiles; }

    /// Returns the file history.
    wxFileHistory& GetFileHistory() { return m_fileHistory; }

    /// Clears the file history.
    void ClearFileHistory() ;

    /// Returns the persistent config object
    wxConfigBase* GetConfig() { return m_config; }

    /// Set the global config object.
    /// If deleteConfig is TRUE, m_config will be deleted
    /// when the project manager is destroyed.
    void SetConfig(wxConfigBase* config, bool deleteConfig = TRUE)
    {
        m_config = config; m_deleteConfig = deleteConfig;
    }

    /// Returns the internal clipboard as a project hierarchy fragment.
    inline pmDocument* GetTreeClipboard() const { return m_treeClipboard; }

    /// Returns the project that contains the clipboard content.
    inline pmProject* GetClipboardProject() const { return m_clipboardProject; }

    /// Returns the container window of the currently active window.
    pmContainerWindow* GetCurrentContainerWindow() ;

    /// Returns the multi-doc container window of the currently active window.
    pmMultiDocumentContainerWindow* GetCurrentMultiDocumentContainerWindow() ;

    /// Returns the multi-doc container window for the given wxFrame. Overridable if you're
    /// using a different frame class.
    virtual pmMultiDocumentContainerWindow* GetMultiDocumentContainerWindowForFrame(wxFrame* frame) ;

    /// Returns the currently active frame.
    wxFrame* GetCurrentFrame() ;

    /// Sets the container window of the currently active window.
//    inline void SetCurrentContainerWindow(pmContainerWindow* win) { m_currentContainerWindow = win; }

    /// Returns a list of the view objects currently known about.
    inline wxList& GetViews() const { return (wxList&) m_views; }

    /// Returns a pointer to the currently selected document in the
    /// tree, or NULL.
    virtual pmDocument* GetSelectedDocument(int which = pmSELECTED_DOCUMENT_OR_CHILD) const;

    /// Returns a pointer to the currently selected project in the
    /// tree, or NULL. A project can be selected by virtue of a
    /// child document being selected.
    virtual pmProject* GetSelectedProject() const;

    /// Sets the root document
    void SetRootNode(pmDocument* rootNode) { m_rootNode = rootNode; }

    /// Returns the root document
    pmDocument* GetRootNode() const { return m_rootNode; }

    /// Sets the root view.
    void SetRootView(pmView* view) { m_rootView = view; }

    /// Gets the root view.
    pmView* GetRootView() const { return m_rootView; }

    /// Generates a new project name.
    wxString GetNewProjectName() ;

    /// Returns the image list used for storing small images.
    wxImageList& GetImageList() const { return (wxImageList&) m_imageList; }

    /// Returns the list of document templates.
    wxList& GetDocumentTemplates() const { return (wxList&) m_documentTemplates; }

    /// Returns a pointer to the tree control used for viewing documents.
    pmTreeCtrl* GetTreeCtrl() const { return m_treeCtrl; }

    /// Sets the tree control used for viewing documents.
    void SetTreeCtrl(pmTreeCtrl* treeCtrl) { m_treeCtrl = treeCtrl; }

    /// Returns a pointer to the list control used for displaying search matches.
    pmSearchReportCtrl* GetListCtrl() const { return m_listCtrl; }

    /// Sets the list control used for displaying search matches.
    void SetListCtrl(pmSearchReportCtrl* reportCtrl) { m_listCtrl = reportCtrl; }
    
    /// Returns the splitter window usually used for dividing the project
    /// tree from the document container window.
    wxSplitterWindow* GetSplitterWindow() const { return GetDocumentWorkspaceSplitterWindow(); }
    wxSplitterWindow* GetDocumentWorkspaceSplitterWindow() const { return m_splitterWindow; }

    /// Sets the splitter window usually used for dividing the project
    /// tree from the document container window.
    void SetSplitterWindow(wxSplitterWindow* win) { SetDocumentWorkspaceSplitterWindow(win); }
    void SetDocumentWorkspaceSplitterWindow(wxSplitterWindow* win) { m_splitterWindow = win; }
    
    /// Sets the top-level splitter window used to divide the main windows from the
    /// output window
    /// tree from the document container window.
    void SetTopLevelSplitterWindow(wxSplitterWindow* win) { m_topLevelSplitterWindow = win; }
    wxSplitterWindow* GetTopLevelSplitterWindow() const { return m_topLevelSplitterWindow ; }

    /// Gets the output window
    wxWindow* GetOutputWindow() const { return m_outputWindow; }
    
    /// Returns the window used for the workspace (project and other views)
    pmWorkspace* GetWorkspaceWindow() const { return m_workspaceWindow; }

    /// Sets the window used for the workspace (project and other views)
    void SetWorkspaceWindow(pmWorkspace* win) { m_workspaceWindow = win; }

    /// Returns the notebook used for the workspace (project and other views)
//    wxNotebook* GetWorkspaceNotebookWindow() const { return m_workspaceWindow->GetNotebook(); }
    
    /// Returns a pointer to the welcome window which can display a logo.
    pmWelcomeWindow* GetWelcomeWindow() const { return m_welcomeWindow; }

    /// Sets the welcome window which can display a logo.
    void SetWelcomeWindow(pmWelcomeWindow* win) { m_welcomeWindow = win; }

    /// Get the data object used by the find replace dialog(s)
    wxFindReplaceData &GetFindReplaceData() { return m_findData; }

//// Misc accessors for customising UI

    /// Returns the application title.
    virtual wxString GetAppTitle() const { return m_appTitle; }

    /// Sets the application title.
    void SetAppTitle(const wxString& title) { m_appTitle = title; }

    /// Returns the application start-up path.
    /// Note: this should be set by the user application either by calling 
    ///       SetAppTitle() or by providing the path to Initialize().
    virtual wxString GetAppDir() const { return m_appDir; }

    /// Sets the application start-up path.
    void SetAppDir(const wxString& appDir) { m_appDir = appDir; }

    /// Returns the home page of this application
    virtual wxString GetAppURL() const { return m_appURL; }

    /// Sets the home page of this application
    void SetAppURL(const wxString& url) { m_appURL = url; }

    /// Returns the application icon.
    virtual wxIcon GetAppIcon() const { return m_appIcon; }

    /// Returns the application icon.
    void SetAppIcon(const wxIcon& icon) { m_appIcon = icon; }

    /// Returns the project extension.
    virtual wxString GetProjectExtension() const { return m_projectExtension; }

    /// Sets the project extension.
    void SetProjectExtension(const wxString& ext) { m_projectExtension = ext; }

    /// Sets the header background bitmap (possibly obsolete).
    void SetHeaderBackground(wxBitmap& bitmap) { m_headerBackground = bitmap; }

    /// Returns the header background bitmap (possibly obsolete).
    inline wxBitmap& GetHeaderBackground() const { return (wxBitmap&) m_headerBackground; }

    /// Sets the logo bitmap for when a document view is not being displayed.
    void SetLogoBitmap(wxBitmap& bitmap) { m_logoBitmap = bitmap; }

    /// Returns the logo bitmap for when a document view is not being displayed.
    inline wxBitmap& GetLogoBitmap() const { return (wxBitmap&) m_logoBitmap; }

    /// Sets the resource prefix when constructing e.g. images in HTML
    void SetResourcePrefix(const wxString& resourcePrefix) { m_resourcePrefix = resourcePrefix; }

    /// Returns the logo bitmap for when a document view is not being displayed.
    const wxString& GetResourcePrefix() const { return m_resourcePrefix; }

    /// Sets the preview size, for previews shown in folders
    void SetPreviewSize(const wxSize& sz) { m_previewSize = sz; }

    /// Returns the preview size, for previews shown in folders.
    const wxSize& GetPreviewSize() const { return m_previewSize; }

    /// Returns the HTML printing object.
    wxHtmlEasyPrinting* GetHTMLPrinting() const { return m_htmlPrinting; }

    /// Sets the HTML printing object.
    void SetHTMLPrinting(wxHtmlEasyPrinting* p) { m_htmlPrinting = p; }

    /// TRUE if we use a separate folder for the data files.
    /// If FALSE, data files will be created in the
    /// same folder as the project file.
    void SetSeparateDataFolder(bool separateFolder) { m_useSeparateDataFolder = separateFolder; }

    /// TRUE if we use a separate folder for the data files.
    /// If FALSE, data files will be created in the
    /// same folder as the project file.
    bool GetSeparateDataFolder() const { return m_useSeparateDataFolder ; }

    /// Are we in multi-document mode?
    bool GetMultiDocumentMode() const { return m_multiDocumentMode; }

    /// Sets multi-document mode.
   void SetMultiDocumentMode(bool mode) ;

    /// Sets the current main window rect
    void SetMainWindowRect(const wxRect& rect) { m_mainWindowRect = rect; }

    /// Gets the current main window rect
    const wxRect& GetMainWindowRect() const { return m_mainWindowRect; }

    /// Sets the initial main window rect
    void SetInitialMainWindowRect(const wxRect& rect) { m_initialMainWindowRect = rect; }

    /// Gets the initial main window rect
    const wxRect& GetInitialMainWindowRect() const { return m_initialMainWindowRect; }

    /// Sets the default main window status
    void SetMainWindowStatus(int status) { m_mainWindowStatus = status; }

    /// Gets the default main window status
    int GetMainWindowStatus() const { return m_mainWindowStatus; }

    /// Sets the workspace splitter size
    void SetProjectWorkspaceSplitterSize(int sz) { m_projectWorkspaceSplitterSize = sz; }

    /// Gets the workspace splitter size
    int GetProjectWorkspaceSplitterSize() const { return m_projectWorkspaceSplitterSize; }

    /// Sets the top-level splitter size
    void SetTopLevelSplitterSize(int sz) { m_topLevelSplitterSize = sz; }

    /// Gets the top-level splitter size
    int GetTopLevelSplitterSize() const { return m_topLevelSplitterSize; }

    /// Sets the colour used for rendering the document titles
    void SetDocumentTitleColour(const wxColour& colour) { m_documentTitleColour = colour; }

    /// Gets the colour used for rendering the document titles
    const wxColour& GetDocumentTitleColour() const { return m_documentTitleColour; }

    /// Returns TRUE if we should create a notebook in the client area.
    bool CreateClientAreaNotebook() const { return m_createClientAreaNotebook; }

    /// Pass TRUE if we should create a notebook in the client area.
    void CreateClientAreaNotebook(bool createNotebook) { m_createClientAreaNotebook = createNotebook; }

    /// How we save/load (primary method)
    void SetIOMethod(long method) { m_ioMethod = method; }

    /// How we save/load (primary method)
    long GetIOMethod() const { return m_ioMethod ; }

    /// Whether we can dock/undock
    void SetDockingAllowed(bool allowed) { m_dockingAllowed = allowed; }
    bool GetDockingAllowed() const { return m_dockingAllowed; }

    /// Export/print flags
    void SetExportFlags(int flags) { m_exportFlags = flags; }
    int GetExportFlags() const { return m_exportFlags; }

//// Operations

    /// Initialize the project manager
    virtual bool Initialize(const wxString& appDir = wxEmptyString);

    /// Does final clean-up, e.g. removing modules
    virtual void Cleanup();

    /// Saves config; first the project manager's internal data,
    /// then each module's.
    virtual bool SaveConfig(wxConfigBase& config);
    /// Same as above, but using the config from GetConfig().
    bool SaveConfig();

    /// Loads config; first the project manager's internal data,
    /// then each module's.
    virtual bool LoadConfig(wxConfigBase& config);
    /// Same as above, but using the config from GetConfig().
    bool LoadConfig();

    /// Initialize root document and clear the tree control except for the first entry
    virtual void InitializeRoot();

    /// Returns the main frame, as set by the app, otherwise the top level window
    virtual wxFrame* GetMainFrame()  const;
    void SetMainFrame(wxFrame* frame) { m_mainFrame = frame; }

    /// Create the main frame. The position and size will be take
    /// from GetMainWindowRect() which will have been read in from config,
    /// or will take default values.
    virtual pmFrame* CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style = wxDEFAULT_FRAME_STYLE);

    /// Create the main UI elements for the main frame.
    virtual bool CreateMainFrameElements(pmFrame* parent, int uiStyle = pmUI_PROJECT_TAB|pmUI_SEARCH_TAB);

    /// Queries the modules to add permanent items to the menubar.
    virtual bool CreateMenuBar(wxFrame* parent, bool undockedFrame);

    /// Queries the modules to add permanent items to the toolbar.
    virtual bool CreateToolBar(wxFrame* parent, bool undockedFrame);

    /// Override to create an output window. By default, a text control is created.
    virtual wxWindow* CreateOutputWindow(wxFrame* frame, wxWindow* parent);

    /// Create and add a document of the given type with the given title, parent
    /// and initial container
    virtual pmDocument* CreateNewDocument(const wxString& title, wxClassInfo* info,
        pmDocument* parentDoc, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString);

    /// Create and add a document of the given type with the given title, parent
    /// and initial container
    virtual pmDocument* CreateNewDocument(const wxString& title, pmDocumentTemplate* docTemplate,
        pmDocument* parentDoc, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString);

    /// Deletes the given document.
    virtual bool DeleteDocument(pmDocument* doc);

    /// Adds a temporary file to be cleaned up on exit.
    void AddTemporaryFile(const wxString& string);

    /// Gets the array of temporary files
    const wxArrayString& GetTemporaryFiles() const { return m_tempFiles; }

    /// Removes temporary files.
    void DeleteTemporaryFiles();

    /// Clears the temporary files list
    void ClearTemporaryFiles();

    /// Adds a view to the system.
    virtual void AddView(pmView* view);

    /// Removes a view from the system.
    virtual void RemoveView(pmView* view);

    //// Adds a document template.
    virtual void AddTemplate(pmDocumentTemplate* docTemplate);

    //// Finds a document template by RTTI.
    virtual pmDocumentTemplate* FindTemplateByInfo(wxClassInfo* docInfo);

    //// Finds a document template by type name.
    virtual pmDocumentTemplate* FindTemplateByType(const wxString& typeName);

    //// Finds a document template by extension.
    virtual pmDocumentTemplate* FindTemplateByExtension(const wxString& ext);

    //// Finds a document template by display name.
    virtual pmDocumentTemplate* FindTemplateByDisplayName(const wxString& displayName);

    //// Deletes all templates.
    virtual void ClearTemplates();

    /// Check if this file is already being used for a loaded project
    virtual bool IsProjectFilenameUsed(const wxString& filename) const;

    /// Adds a project.
    virtual void AddProject(pmProject* project);

    /// Removes a project.
    virtual void RemoveProject(pmProject* project);

    /// Returns true if the project is found in the project manager.
    virtual bool ProjectExists(pmProject* project);

    /// Save list of projects to app string list
    virtual void SaveProjects();

    /// Load last-opened projects, returning FALSE if
    /// there were none.
    virtual bool LoadProjects();

    /// Load last project in the file history, returning FALSE if
    /// there were none.
    virtual bool LoadLastProject();

    /// Expand the given document to the given max. number of levels (-1 = any number)
    virtual bool ExpandDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, int noLevels = 1);

    /// Associate the given document and its children with the tree control
    virtual bool AssociateDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, pmDocument* parent);

    /// Associate the given document and its children with the tree control
    virtual bool AssociateDocument(pmDocument* doc, pmDocument* parent);

    virtual bool CollapseDocument(pmTreeCtrl* treeCtrl, pmDocument* doc);

    virtual bool CollapseDocument(pmDocument* doc);

    /// Insert document into tree control
    virtual void InsertDocument(pmTreeCtrl* treeCtrl, pmDocument* doc, pmDocument* parent);

    /// Delete all documents
    virtual void ClearAllDocuments();

    /// Delete all tool views
    virtual void ClearAllViews();

    /// Refreshes frame titles for all views.
    virtual void RefreshTitles();

    /// Refreshes the icon for the given document.
    virtual void RefreshDocumentIcon(pmDocument* doc);

    /// Refreshes the appearance for visible document(s)
    virtual void RefreshAppearance();

    /// Allows the application to process online help invocation.
    /// Return TRUE if you process with the string.
    /// If modalParent is not NULL, the help should be shown from
    /// this modal window.
    virtual bool OnHelp(const wxString& helpString, wxWindow* WXUNUSED(modalParent)) { return FALSE; }

    /// Allows the application to process HTML link clicks.
    /// Return true if you processed it, false otherwise
    virtual bool OnLinkClicked(const wxString& url) { return FALSE; }

    /// Creates the document context menu.
    virtual wxMenu* CreateDocumentContextMenu(pmDocument* doc);

    /// Associate the document with a new view, create the windows etc.
    virtual bool DisplayDocument(pmDocument* doc, pmMultiDocumentContainerWindow* multiDocContainer, bool selectItem = TRUE, pmDocument* childDoc = NULL);

    /// Associate the document with a new view, create the windows etc.
    virtual bool DisplayDocument(pmDocument* doc, bool selectItem = TRUE, pmDocument* childDoc = NULL);

    /// Disassociate the document from the view, and delete the windows and the view if not reusing them
    virtual bool UndisplayDocument(pmDocument* doc, pmMultiDocumentContainerWindow* multiDocContainer, bool reuseView = FALSE,
        bool destroyUndockedFrame = TRUE, bool hideWindows = TRUE);

    /// Show the document in the main container, or show the undocked frame.
    /// If childDoc is non-NULL, it indicates that an unviewable child document
    /// is being displayed.
    virtual bool ShowDocument(pmDocument* doc, bool select, pmDocument* childDoc = NULL);

    /// Dock a document, which may or may not already be displayed.
    virtual void Dock(pmDocument* doc);

    /// Undock a document, which may or may not already be displayed.
    virtual void Undock(pmDocument* doc, wxRect* rect = (wxRect*) NULL);

    /// Returns TRUE if we can dock/undock this view.
    virtual bool CanToggleDocking(pmView* view) const;

    /// Adjust the toolbars and any other controls according to the current
    /// document, usually in idle time. Calls AdjustUI for the current tool view.
    virtual void AdjustUI();

    /// Update the views in case the toolbar was (un)shown, etc.
    virtual void UpdateViewLayouts();

    /// Print/preview from the given document.
    virtual bool PrintOrPreviewDocument(pmDocument* doc, bool doPrint, bool recurse, int exportFlags = pmEXPORT_HTML_INTERNAL, wxArrayInt* ids = NULL);

    /// Helper for print/preview.
    virtual bool DoPrintOrPreviewDocument(pmDocument* doc, wxTextOutputStream& stream, bool recurse, wxArrayInt* ids = NULL);

    ///// Tree clipboard operations

    /// Cut document (remove from hierarchy and store in clipboard)
    virtual bool CutNote(pmDocument* doc);

    /// Delete document (remove from hierarchy)
    virtual bool DeleteNote(pmDocument* doc);

    /// Copy document (store in clipboard)
    virtual bool CopyNote(pmDocument* doc);

    /// Rename document
    virtual bool RenameDocument(pmDocument* doc);

    /// Paste contents of tree clipboard at the specified position,
    /// returning the document that was pasted.
    virtual pmDocument* PasteNote(pmDocument* parent, pmDocument* insertAt);

    /// Can we paste a note at this position?
    virtual bool CanPasteNote(pmDocument* parent, pmDocument* insertAt);

    /// Set a flag to say whether the past is part of a drag operation.
    /// This flag can be queried to see whether the pasted object
    /// should be transformed (e.g. given unique IDs).
    void SetPasteInDrag(bool pasteInDrag) { m_pasteInDrag = pasteInDrag; }

    /// This flag can be queried to see whether the pasted object
    /// should be transformed (e.g. given unique IDs).
    bool GetPasteInDrag() const { return m_pasteInDrag ; }

    /// Can we cut a note at this position?
    virtual bool CanCutNote(pmDocument* doc);

    /// Can we delete a note at this position?
    virtual bool CanDeleteNote(pmDocument* doc);

    /// Can we copy a note at this position?
    virtual bool CanCopyNote(pmDocument* doc);

    /// Can we rename this document?
    virtual bool CanRenameDocument(pmDocument* doc);

    /// Clear the internal clipboard
    virtual void ClearClipboard();

    /// Can we sort children?
    virtual bool CanSortChildren() const;

    /// Sort children
    virtual void SortChildren();

    /// Clear the clipboard if the contents are associated with
    /// this project
    virtual void ClearClipboardIfFromProject(pmProject* project);

    /// Set the internal clipboard
    virtual void SetClipboard(pmDocument* doc);

    //// Import operations

    /// Can we import into the currently selected document?
    virtual bool CanImport() const;

    /// Ask the selected view to do an import operation
    virtual bool Import(wxWindow* parent) ;

    /// Explore the project folder using Windows Explorer
    virtual bool CanExplore();
    virtual bool Explore();

    /// Can we view the project properties?
    virtual bool CanViewProjectProperties();

    /// View the project properties
    virtual bool ViewProjectProperties(wxWindow* parent);

    /// Can we export the project as HTML
    virtual bool CanExportHTML();

    /// Export the project as HTML
    virtual bool ExportHTML();

    /// Get the icon resource name for the given art id
    virtual wxString GetHTMLIconName(const wxString& artId);

    /// Assign identifiers to all documents, so we can refer to them
    virtual void AssignIdentifiers();

    /// Find a document by identifier
    virtual pmDocument* FindDocumentById(long id);

    /// Handle save failure for a document
    virtual pmSaveFailureHandlingType OnDocumentSaveFailure(pmDocument* doc, const wxString& filename); 

    /// Handle save failure for a project
    virtual pmSaveFailureHandlingType OnProjectSaveFailure(pmProject* project, const wxString& filename); 

    ///// Project file operations

    virtual pmProject* Open(const wxString& filename, bool replaceProject = TRUE);
    virtual pmProject* Open(bool replaceProject = TRUE) ;

    // If force is TRUE, save without prompting.
    virtual bool Save(bool force = FALSE) ;

    // A shorthand for Save(TRUE)
    virtual bool SaveModifiedAll() ;

    virtual bool SaveAs() ;
    virtual bool New(bool replaceProject = TRUE) ;
    virtual pmProject* New(const wxString& filename, bool replaceProject = TRUE) ;
    virtual bool CloseProject();
    virtual bool Close(bool initRoot = TRUE) ;
    virtual bool Print() ;
    virtual bool CanPrint() const;
    virtual bool PrintPreview() ;
    virtual bool PageSetup() ;
    virtual bool EditTitle(pmContainerWindow* container) ;
    virtual bool EditTitle(pmMultiDocumentContainerWindow* container) ;

    ///// Tree editing operations

    virtual bool TreePasteBefore();
    virtual bool TreePasteAfter();
    virtual bool TreePasteAsChild();
    virtual bool TreeSwapPrevious();
    virtual bool TreeSwapNext();
    virtual bool TreeCut();
    virtual bool TreeCopy();
    virtual bool TreeDelete();
    virtual bool TreeRename();

    virtual bool TreeCanPasteBefore();
    virtual bool TreeCanPasteAfter();
    virtual bool TreeCanPasteAsChild();
    virtual bool TreeCanSwapPrevious();
    virtual bool TreeCanSwapNext();
    virtual bool TreeCanCut();
    virtual bool TreeCanCopy();
    virtual bool TreeCanDelete();
    virtual bool TreeCanRename();

    ///// Search operations

    virtual bool Search(const wxString& searchString);
    virtual bool SearchFirst();
    virtual bool SearchLast();
    virtual bool SearchNext();
    virtual bool SearchPrevious();
    virtual bool DisplaySearchItem(const pmSearchData& data);

    virtual bool CanSearch() const;
    virtual bool CanSearchFirst() const;
    virtual bool CanSearchLast() const;
    virtual bool CanSearchNext() const;
    virtual bool CanSearchPrevious() const;

    virtual bool SearchOptions(wxWindow* parent);
    virtual wxList& GetSearchResults() { return m_searchResults; }
    virtual wxNode* GetSearchPosition() const { return m_searchPosition; }
    virtual void SetSearchPosition(wxNode* node) { m_searchPosition = node; }
    virtual void RemoveFromSearchResults(wxObject* doc);
    virtual void ClearSearchResults();

    /// Can be called e.g. by pmModule::OnSearch
    virtual bool AddSearchItem(const pmSearchData& data);

    ///// View/document operations

    /// Prompt user for the type of note
    virtual pmDocument* NewDocument(wxWindow* dialogParent, pmMultiDocumentContainerWindow* multiDocContainer);

    /// Pass the type of note to create immediately
    virtual pmDocument* NewDocument(wxClassInfo* type, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pmNEW_DOCUMENT_QUIET);
    virtual pmDocument* NewDocument(pmDocumentTemplate* docTemplate, pmMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pmNEW_DOCUMENT_QUIET);

    /// Check if there's a valid parent or sibling
    virtual bool CanCreateNewDocument();

    /// Determine the parent of a new note, with no other information than what's
    /// currently selected.
    virtual pmDocument* DetermineParentForNewNote() const;

    virtual bool PreviousDocument(pmMultiDocumentContainerWindow* multiDocContainer);
    virtual bool NextDocument(pmMultiDocumentContainerWindow* multiDocContainer);
    virtual bool DeleteDocument(pmMultiDocumentContainerWindow* multiDocContainer);
    /// Create a new note from the clipboard
    virtual bool CanPasteNewNote(pmMultiDocumentContainerWindow* multiDocContainer);
    virtual pmDocument* PasteNewNote(pmMultiDocumentContainerWindow* multiDocContainer);

    ///// Icon functions
    /// Add an icon and associated name.
    /// This adds an image to the wxImageList (used by tree controls) and
    /// also to the name -> image list index mapping, so the tree control
    /// can use an icon name given by the document to find the actual
    /// icon index. For example, the following line added to the application's OnInit
    /// function will associate the icon name "TopLevel" with a tree icon:
    //
    /// pmGetProjectManager().AddIcon("TopLevel", wxIcon("tree"));
    //
    /// The document constructor sets its icon name to "TopLevel",
    /// and so the project manager knows what icon to use when the tree item
    /// is created.
    virtual void            AddIcon(const wxString& name, const wxIcon& icon);

    /// Finds the index in the image list, from the given icon name.
    /// This function will normally only be used internally by the framework.
    virtual int             FindIconIndex(const wxString& name) const;

    ///// Helpers

    /// Message box - can be overridden
    virtual int MsgBox(const wxString& message,
                             const wxString& caption = wxMessageBoxCaptionStr,
                             long style = wxOK | wxCENTRE,
                             wxWindow *parent = NULL,
                             int x = wxDefaultCoord, int y = wxDefaultCoord);

    /// Launch file or document.
    virtual int ExecuteFile(const wxString& location, wxWindow* parentWindow);

    /// Create a new undocked frame. Override this.
    virtual pmFrame* CreateUndockedFrame(wxRect* rect = (wxRect*) NULL);

    /// Override to create an object derived from pmProject.
    virtual pmProject* CreateProject();

    /// Override to create an object derived from pmRootDocument.
    virtual pmDocument* CreateRootNode();

    /// Override to provide user customization
    /// New: semantics now changed so it simply uses
    /// the internal wxConfig object.
    virtual bool GetConfigValue(const wxString& name, wxVariant& value);
    bool GetConfigValue(const wxString& name, bool& value);
    bool GetConfigValue(const wxString& name, wxString& value);
    bool GetConfigValue(const wxString& name, long& value);
    bool GetConfigValue(const wxString& name, int& value);

    wxVariant GetConfigValueVariant(const wxString& name, const wxVariant& defaultValue = wxVariant());
    bool GetConfigValueBool(const wxString& name, bool defaultValue = false);
    wxString GetConfigValueString(const wxString& name, const wxString& defaultValue = wxEmptyString);
    long GetConfigValueLong(const wxString& name, long defaultValue = 0);
    int GetConfigValueInt(const wxString& name, int defaultValue = 0);

    bool SetConfigValue(const wxString& name, bool value);
    bool SetConfigValue(const wxString& name, const wxString& value);
    bool SetConfigValue(const wxString& name, long value);
    bool SetConfigValue(const wxString& name, int value);

    /// Override to append to the frame title
    virtual wxString GetFrameTitle(pmDocument* doc);

    /// Override to e.g. show search page when done
    virtual void OnCompleteSearch();

    /// Override to customize fonts
    virtual wxFont GetStandardFont(int id);

    /// Override to customize colours
    virtual wxColour GetStandardColour(int id);

    /// Override to customize terminology
    virtual wxString GetStandardTerminology(int id, bool capitalizeFirst = false);

    /// Override to intercept changes of project focus, e.g. to
    /// display different project-specific information in the main window.
    virtual void OnSelProject(pmProject* newProject) {};

    virtual pmDocument* FindNextDocument(pmDocument* doc, pmDocument* inHierarchy = (pmDocument*) NULL) const;
    virtual pmDocument* FindNextSibling(pmDocument* doc) const;
    virtual pmDocument* FindFirstChild(pmDocument* doc) const;

    virtual pmDocument* FindPreviousDocument(pmDocument* doc) const;
    virtual pmDocument* FindPreviousSibling(pmDocument* doc) const;
    virtual pmDocument* FindLastChild(pmDocument* doc) const;

    /// Compare two items, according to the column type.
    /// The return value is a negative number if the first item should precede
    /// the second item, a positive number of the second item should precede the
    /// first, or zero if the two items are equivalent.
    /// This is called from pmSearchReportCtrl::OnColClick.

    virtual int CompareItems(pmDocument* doc1, pmDocument* doc2, int col);

    virtual bool TileBitmap(wxRect& rect, wxDC& dc, wxBitmap& bitmap);

    /// View an HTML file (currently Windows only)
    virtual void ViewHTMLFile(const wxString& url);

    /// Global flag to indicate that the file name should be
    /// used as the title.
    void SetUseFileNameAsTitle(bool filenameAsTitle) { m_useFilenameAsTitle = filenameAsTitle; }
    bool GetUseFileNameAsTitle() const { return m_useFilenameAsTitle; }

    /// Variations on ProcessEvent algorithm
    static void SetProcessEventStyle(int style) { sm_processEventStyle = style; }
    static int GetProcessEventStyle() { return sm_processEventStyle; }

    /// Document title style
    int GetTitleStyle() const { return m_titleStyle; }
    void SetTitleStyle(int style) { m_titleStyle = style; }

    /// By default, we automatically set the frame title, but we may not always want to do that.
    bool GetAutoSetFrameTitle() { return m_autoSetFrameTitle; }
    void SetAutoSetFrameTitle(bool setTitle) { m_autoSetFrameTitle = setTitle; }

    void Test();

#if pmUSE_AUI
    wxAuiManager& GetAuiManager() { return m_auiFrameManager; }
#endif

    /// Optional UI theme for unifying custom AUI tab art
    wxUITheme* GetUITheme() const { return m_uiTheme; }
    void SetUITheme(wxUITheme* theme) { m_uiTheme = theme; }

    /// Set the optionally-themed dock art for the frame manager
    virtual void SetDockArt();

protected:
    pmDocument*         m_rootNode; /// The root node

    /// For labelling unnamed projects
    int                 m_projectCounter;

    /// List of opened projects
    wxList              m_projects;

    /// Current container window
//    pmContainerWindow*  m_currentContainerWindow;

    /// Background bitmap for the header control
    wxBitmap            m_headerBackground;

    /// Logo bitmap
    wxBitmap            m_logoBitmap;

    /// Resource prefix to use when constructing
    /// HTML, e.g. myapp.bin:#zip:
    wxString            m_resourcePrefix;

    /// Preview size
    wxSize              m_previewSize;

    /// The view at the root node
    pmView*             m_rootView;

    /// Images for tree and list controls, etc.
    wxImageList         m_imageList;

    /// List of documents in search result set
    wxList              m_searchResults;

    /// Current document in search result set
    wxNode*             m_searchPosition;

    /// Clipboard buffer (can contain a note or hierarchy of notes)
    pmDocument*         m_treeClipboard;

    /// The project that contains the clipboard content
    pmProject*          m_clipboardProject;

    /// Currently active views. Normally there aren't many
    /// (just the visible documents)
    wxList              m_views;

    /// Document templates
    wxList              m_documentTemplates;

    /// The title that appears on the title bar
    wxString            m_appTitle;

    /// Project file extension, e.g. "squ"
    wxString            m_projectExtension;

    /// Application icon
    wxIcon              m_appIcon;

    /// Application home page URL
    wxString            m_appURL;

    /// Application startup directory
    wxString            m_appDir;

    /// Maps a node name to index in the image list
    wxHashTable         m_imageListMapping;

    /// Windows

    /// Workspace/Document splitter
    wxSplitterWindow*   m_splitterWindow;
    /// Main windows/output window splitter
    wxSplitterWindow*   m_topLevelSplitterWindow;
    pmWelcomeWindow*    m_welcomeWindow;
    pmTreeCtrl*         m_treeCtrl;
    pmSearchReportCtrl* m_listCtrl;
	pmWorkspace*		m_workspaceWindow;

    /// Multipurpose output window
    wxWindow*           m_outputWindow;

    /// Temporary HTML files used for printing. Delete them
    /// when app exits.
    wxArrayString       m_tempFiles;

    /// Controls printing
    wxHtmlEasyPrinting* m_htmlPrinting;

    /// File history
    wxFileHistory       m_fileHistory;

    /// Saved list of project filenames
    wxArrayString       m_projectFiles;

    /// TRUE if we use a separate folder for the data files.
    /// If FALSE, data files will be created in the
    /// same folder as the project file.
    bool                m_useSeparateDataFolder;

	/// TRUE if we allow multiple documents per frame.
	bool				m_multiDocumentMode;

    /// Main window position and size, for config reading/writing
    wxRect              m_mainWindowRect;

    /// Initial main window position and size, for config reading/writing
    wxRect              m_initialMainWindowRect;

    /// Main window status (maximized, minimized, normal)
    int                 m_mainWindowStatus;

    /// Project workspace splitter size
    int                 m_projectWorkspaceSplitterSize;

    /// Main window/output window splitter size
    int                 m_topLevelSplitterSize;

    /// Config settings dialog used by all modules.
    wxConfigBase*       m_config;
    bool                m_deleteConfig;

    bool                m_useFilenameAsTitle;

    /// Find/Replace data object.
    wxFindReplaceData   m_findData;

    /// Document title colour
    wxColour            m_documentTitleColour;

    bool                m_createClientAreaNotebook;

    /// How we load/save
    long                m_ioMethod;

    /// Is the current paste operation part of a drag?
    bool                m_pasteInDrag;

    /// Algorithm used for processing events
    static int          sm_processEventStyle;

#if pmUSE_AUI
    wxAuiManager        m_auiFrameManager;
#endif

    wxUITheme*          m_uiTheme;

    wxFrame*            m_mainFrame;

    /// Title style
    int                 m_titleStyle;

    bool                m_dockingAllowed;

    bool                m_autoSetFrameTitle;

    int                 m_exportFlags;

public:
    static pmProjectManager* sm_projectManager;

private:
    DECLARE_DYNAMIC_CLASS(pmProjectManager)
};

extern pmProjectManager& pmGetProjectManager() ;

// A class to use to ensure the toolbar is sized to the full frame width
// when used with AUI
class pmToolBar: public wxToolBar
{
    DECLARE_CLASS(pmToolBar)
public:
    pmToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxTB_HORIZONTAL|wxNO_BORDER):
      wxToolBar(parent, id, pos, sz, style)
    {
    }

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);
};

#endif
    // _PM_PMPROJMAN_H_
