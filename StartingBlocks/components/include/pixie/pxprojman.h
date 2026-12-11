/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojman.h
// Purpose:     Document/project management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxprojman.h,v 1.16 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

/*!

  \mainpage Pixie: a hierarchical project management library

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

#include "wx/imaglist.h"
#include "wx/splitter.h"
#include "wx/datetime.h"
#include "wx/docview.h"
#include "wx/fdrepdlg.h"
#include "wx/toolbar.h"

#if pxUSE_AUI
#include "wx/aui/aui.h"
#endif

#include "pixie/pxsymbols.h"
#include "pixie/pxworkspace.h"
#include "pixie/pxdocview.h"
#include "pixie/pxnavigator.h"
#include "pixie/pxautosave.h"
#include "pixie/pxproject.h"

#include "uiutils/namedimagelist.h"

class pxProjectTemplate;
class pxContainerWindow;
class pxFrame;
class pxProject;
class pxDocumentTemplate;
class WXDLLEXPORT wxHtmlEasyPrinting;
class WXDLLEXPORT wxVariant;
class WXDLLEXPORT wxNotebook;

class wxUITheme;

class pxSearchReportCtrl;
class pxFrame;
class pxWelcomeWindow;
class pxSearchContainerWindow;
class wxTagManager;

// For pxProjectManager::GetSelectedDocument()
#define pxSELECTED_PARENT_DOCUMENT_ONLY 1
#define pxSELECTED_DOCUMENT_OR_CHILD 2

// UI elements to include (bitlist elements)
#define pxUI_PROJECT_TAB              1
#define pxUI_SEARCH_TAB               2
#define pxUI_WORKSPACETABS_LEFT       4
#define pxUI_WORKSPACETABS_RIGHT      8
#define pxUI_WORKSPACETABS_TOP        16
#define pxUI_WORKSPACETABS_BOTTOM     32
#define pxUI_CLIENT_AREA_NOTEBOOK     64
#define pxUI_OUTPUT_WINDOW            128

// File I/O style
#define pxFILE_IO_ASCII             1
#define pxFILE_IO_BINARY            2

// Event processing style, used to try different algorithms to debug event problems
#define pxEVENT_PROCESSEVENT_OLD    1
#define pxEVENT_PROCESSEVENT_NEW    2

// Appearance ids, for getting standard fonts, colours
// etc.

#define pxFONT_MULTILINE_TEXT       1
#define pxFONT_TITLE                2

#define pxCOLOUR_TITLEBAR           3
#define pxCOLOUR_BACKGROUND         4

// What projects are called
#define pxTERMINOLOGY_PROJECTS      5
#define pxTERMINOLOGY_PROJECT       6
#define pxTERMINOLOGY_DOCUMENTS     7
#define pxTERMINOLOGY_DOCUMENT      8

// Title styles
#define pxTITLE_STYLE_SHADOW                0x0001
#define pxTITLE_STYLE_CENTRE                0x0002
#define pxTITLE_STYLE_LEFT                  0x0004
#define pxTITLE_STYLE_BORDERS               0x0008
#define pxTITLE_STYLE_BOLD                  0x0010
#define pxTITLE_STYLE_NO_BACKGROUND_COLOUR  0x0020

// Export/printing styles

// Targetting internal HTML viewer
#define pxEXPORT_HTML_INTERNAL              0x0001

// Targetting fully-featured web browser
#define pxEXPORT_HTML_EXTERNAL              0x0002

// Don't export a separate heading for each page
#define pxEXPORT_HTML_NO_HEADING            0x0004

// Don't export a separate heading for text documents, which may have own heading
#define pxEXPORT_HTML_NO_TEXT_DOC_HEADING   0x0008

// Match all tags, otherwise match against any of the tags
#define pxEXPORT_MATCH_ALL_TAGS             0x0010

/*!
 * Data for search
 */

class pxSearchData: public wxObject
{
public:
    DECLARE_CLASS(pxSearchData)

    pxSearchData(const wxString& title, const wxString& date, const wxString& path, const wxString& icon, wxObject* obj)
    {
        Assign(title, date, path, icon, obj);
    }

    pxSearchData(const pxSearchData& data)
    {
        Copy(data);
    }

    void operator =(const pxSearchData& data)
    {
        Copy(data);
    }

    void Copy(const pxSearchData& data)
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
 * pxProjectManager: manages projects. There is one project loaded at a time,
 * and one filename associated with a project (though in theory some tools may decide
 * to write separate files for certain data).
 */

class pxProjectManager: public wxObject
{
public:
    pxProjectManager();
    ~pxProjectManager();

//// Accessors
    static pxProjectManager* Get() { return sm_projectManager; }

    /// Returns the list of projects.
    inline wxList& GetProjects() const { return (wxList&) m_projects; }

    /// Fills an array of projects.
    int GetProjects(pxProjectPtrArray& projects);

    /// Returns a string list of all currently-loaded project filenames.
    wxArrayString& GetProjectFiles() { return m_projectFiles; }

    /// Returns the file history.
    wxFileHistory& GetFileHistory() { return m_fileHistory; }

    /// Clears the file history.
    void ClearFileHistory() ;

    /// Returns the persistent config object
    wxConfigBase* GetConfig() { return m_config; }

    /// Set the global config object.
    /// If deleteConfig is true, m_config will be deleted
    /// when the project manager is destroyed.
    void SetConfig(wxConfigBase* config, bool deleteConfig = true)
    {
        m_config = config; m_deleteConfig = deleteConfig;
    }

    /// Returns the internal clipboard as a project hierarchy fragment.
    pxDocument* GetTreeClipboard() const { return m_treeClipboard; }
    void SetTreeClipboard(pxDocument* doc) { m_treeClipboard = doc; }

    /// Returns the project that contains the clipboard content.
    pxProject* GetClipboardProject() const { return m_clipboardProject; }
    void SetClipboardProject(pxProject* project) { m_clipboardProject = project; }

    /// Returns the container window of the currently active window.
    pxContainerWindow* GetCurrentContainerWindow() ;

    /// Returns the multi-doc container window of the currently active window.
    pxMultiDocumentContainerWindow* GetCurrentMultiDocumentContainerWindow() ;

    /// Returns the multi-doc container window for the given wxFrame. Overridable if you're
    /// using a different frame class.
    virtual pxMultiDocumentContainerWindow* GetMultiDocumentContainerWindowForFrame(wxFrame* frame) ;

    /// Returns the currently active frame.
    wxFrame* GetCurrentFrame() ;

    /// Sets the container window of the currently active window.
//    inline void SetCurrentContainerWindow(pxContainerWindow* win) { m_currentContainerWindow = win; }

    /// Returns a list of the view objects currently known about.
    inline wxList& GetViews() const { return (wxList&) m_views; }

    /// Returns a pointer to the currently selected document in the
    /// tree, or NULL.
    virtual pxDocument* GetSelectedDocument(int which = pxSELECTED_DOCUMENT_OR_CHILD) const;

    /// Returns a pointer to the currently active document, i.e. the focused tab, which
    /// is not the same as the current selection.
    virtual pxDocument* GetActiveDocument();

    /// Returns a pointer to the context document, i.e. the document under the context menu.
    virtual pxDocument* GetContextDocument() const { return m_contextDocument; }

    /// Returns a pointer to the context or selected document. If a project is supplied,
    /// the selected document must be in the given project.
    virtual pxDocument* GetContextOrSelectedDocument(pxProject* project = NULL, int which = pxSELECTED_DOCUMENT_OR_CHILD) const;

    /// Sets a pointer to the context document, i.e. the document under the context menu.
    virtual void SetContextDocument(pxDocument* doc) { m_contextDocument = doc; }

    /// Returns a pointer to the currently selected project in the
    /// tree, or NULL. A project can be selected by virtue of a
    /// child document being selected.
    virtual pxProject* GetSelectedProject() const;

    /// Returns a pointer to the selected project or if provided,
    /// a temporarily active project, e.g. for the sake of saving
    /// a project when objects in the project don't otherwise have
    /// access to the project they belong to.
    /// See also the pxActiveProject class.
    virtual pxProject* GetActiveProject() const;

    /// Sets the root document
    void SetRootNode(pxDocument* rootNode) { m_rootNode = rootNode; }

    /// Returns the root document
    pxDocument* GetRootNode() const { return m_rootNode; }

    /// Returns the effective root document - the document to show
    /// if no projects are showing.
    virtual pxDocument* GetEffectiveRootNode() const { return GetRootNode(); }

    /// Sets the root view.
    void SetRootView(pxView* view) { m_rootView = view; }

    /// Gets the root view.
    pxView* GetRootView() const { return m_rootView; }

    /// Generates a new project name.
    wxString GetNewProjectName() ;

    /// Returns the image list used for storing small images.
    //wxImageList* GetImageList(const wxSize& sz = wxDefaultSize);

    /// Returns the image list manager
    //wxImageListManager& GetImageListManager() { return m_imageListManager; }
    wxBitmapPackStore GetImageStore() { return m_imageStore; }

    /// Returns the list of project templates.
    wxList& GetProjectTemplates() { return m_projectTemplates; }
    const wxList& GetProjectTemplates() const { return m_projectTemplates; }

    /// Returns the list of global document templates, such as the root node template
    pxProjectTemplate* GetGlobalDocumentTemplates() const { return m_globalDocumentTemplates; }
    void AddGlobalDocumentTemplate(pxDocumentTemplate* templ);

    /// Returns a pointer to the list control used for displaying search matches.
    pxSearchReportCtrl* GetListCtrl() const { return m_listCtrl; }

    /// Sets the list control used for displaying search matches.
    void SetListCtrl(pxSearchReportCtrl* reportCtrl) { m_listCtrl = reportCtrl; }
    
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
    pxWorkspace* GetWorkspaceWindow() const { return m_workspaceWindow; }

    /// Sets the window used for the workspace (project and other views)
    void SetWorkspaceWindow(pxWorkspace* win) { m_workspaceWindow = win; }

    /// Returns the notebook used for the workspace (project and other views)
//    wxNotebook* GetWorkspaceNotebookWindow() const { return m_workspaceWindow->GetNotebook(); }
    
    /// Returns a pointer to the welcome window which can display a logo.
    pxWelcomeWindow* GetWelcomeWindow() const { return m_welcomeWindow; }

    /// Sets the welcome window which can display a logo.
    void SetWelcomeWindow(pxWelcomeWindow* win) { m_welcomeWindow = win; }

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

    /// true if we use a separate folder for the data files.
    /// If false, data files will be created in the
    /// same folder as the project file.
    void SetSeparateDataFolder(bool separateFolder) { m_useSeparateDataFolder = separateFolder; }

    /// true if we use a separate folder for the data files.
    /// If false, data files will be created in the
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

    /// Returns true if we should create a notebook in the client area.
    bool CreateClientAreaNotebook() const { return m_createClientAreaNotebook; }

    /// Pass true if we should create a notebook in the client area.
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

    /// Tags to be used to filter document set when exporting or printing
    const wxArrayString& GetExportTags() const { return m_exportTags; }
    void SetExportTags(const wxArrayString& tags) { m_exportTags = tags; }

    /// Can we restrict tabs to the given number? -1 means no restriction.
    int GetMaxTabs() const { return m_maxTabs; }
    void SetMaxTabs(int n) { m_maxTabs = n; }

    /// Do we have icons on document tabs?
    void SetDocumentIcons(bool b) { m_documentIcons = b; }
    virtual bool GetDocumentIcons() const { return m_documentIcons; }

    /// Can we undo project tree operations?
    void SetProjectStructureUndo(bool b) { m_projectStructureUndo = b; }
    bool GetProjectStructureUndo() const { return m_projectStructureUndo; }

    /// Should we prompt to save all modified documents when closing a modified project?
    /// Old behaviour: no, only if some document classes are set up to prompt.
    /// New, better behaviour: yes, show a list of documents to be saved, whenever project and documents have been modified.
    void SetPromptForAllModifiedDocumentsOnClose(bool b) { m_promptForAllModifiedDocumentsOnClose = b; }
    bool GetPromptForAllModifiedDocumentsOnClose() const { return m_promptForAllModifiedDocumentsOnClose; }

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

    /// Load config for template settings
    virtual bool LoadTemplateSettings(wxConfigBase& config);

    /// Load config for template settings
    virtual bool SaveTemplateSettings(wxConfigBase& config);

    /// Initialize root document and clear the tree control except for the first entry
    virtual void InitializeRoot();

    /// Set the optionally-themed dock art for the frame manager
    virtual void SetDockArt();

    /// Returns the main frame, as set by the app, otherwise the top level window
    virtual wxFrame* GetMainFrame()  const;
    void SetMainFrame(wxFrame* frame) { m_mainFrame = frame; }

    /// Create the main frame. The position and size will be take
    /// from GetMainWindowRect() which will have been read in from config,
    /// or will take default values.
    virtual pxFrame* CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style = wxDEFAULT_FRAME_STYLE);

    /// Create the main UI elements for the main frame.
    virtual bool CreateMainFrameElements(pxFrame* parent, int uiStyle = pxUI_PROJECT_TAB|pxUI_SEARCH_TAB);

    /// Queries the modules to add permanent items to the menubar.
    virtual bool CreateMenuBar(wxFrame* parent, bool undockedFrame);

    /// Queries the modules to add permanent items to the toolbar.
    virtual bool CreateToolBar(wxFrame* parent, bool undockedFrame);

    /// Override to create an output window. By default, a text control is created.
    virtual wxWindow* CreateOutputWindow(wxFrame* frame, wxWindow* parent);

    /// Create and add a document of the given type with the given title, parent
    /// and initial container
    virtual pxDocument* CreateNewDocument(const wxString& title, wxClassInfo* info,
        pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_NORMAL, pxDocumentData* data = NULL);

    /// Without insertBefore parameter
    virtual pxDocument* CreateNewDocument(const wxString& title, wxClassInfo* info,
        pxDocument* parentDoc, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_NORMAL, pxDocumentData* data = NULL)
    {
        return CreateNewDocument(title, info, parentDoc, NULL, multiDocContainer, displayName, flags, data);
    }

    /// Create and add a document of the given type with the given title, parent
    /// and initial container
    virtual pxDocument* CreateNewDocument(const wxString& title, pxDocumentTemplate* docTemplate,
        pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_NORMAL, pxDocumentData* data = NULL);

    /// Without insertBefore parameter
    virtual pxDocument* CreateNewDocument(const wxString& title, pxDocumentTemplate* docTemplate,
        pxDocument* parentDoc, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_NORMAL, pxDocumentData* data = NULL)
    {
        return CreateNewDocument(title, docTemplate, parentDoc, NULL, multiDocContainer, displayName, flags, data);
    }

    /// Deletes the given document.
    virtual bool DeleteDocument(pxDocument* doc);

	// Gets the document that will be the parent of this document, called by New Document dialog.
	// If this returns NULL and forceParentCreation is false, the dialog will be non-committal about
	// what parent will be used. If forceParentCreation is true, this function must return a parent
	// or the creation will be cancelled.
	virtual pxDocument* GetNewDocumentParent(wxClassInfo* info, bool createAsChild, bool forceParentCreation, wxString& parentName);

    /// Adds a temporary file to be cleaned up on exit.
    void AddTemporaryFile(const wxString& string);

    /// Gets the array of temporary files
    const wxArrayString& GetTemporaryFiles() const { return m_tempFiles; }

    /// Removes temporary files.
    void DeleteTemporaryFiles();

    /// Clears the temporary files list
    void ClearTemporaryFiles();

    /// Adds a view to the system.
    virtual void AddView(pxView* view);

    /// Removes a view from the system.
    virtual void RemoveView(pxView* view);

    //// Adds a document template.
    virtual void AddTemplate(pxDocumentTemplate* docTemplate);

    //// Finds a document template by RTTI.
    virtual pxDocumentTemplate* FindTemplateByInfo(wxClassInfo* docInfo, pxProject* project = NULL);

    //// Finds a document template by type name.
    virtual pxDocumentTemplate* FindTemplateByType(const wxString& typeName, pxProject* project = NULL);

    //// Finds a document template by extension.
    virtual pxDocumentTemplate* FindTemplateByExtension(const wxString& ext, pxProject* project = NULL);

    //// Finds a document template by display name.
    virtual pxDocumentTemplate* FindTemplateByDisplayName(const wxString& displayName, pxProject* project = NULL);

    //// Adds a project template.
    virtual pxProjectTemplate* AddProjectTemplate(pxProjectTemplate* projectTemplate);

    //// Finds a project template by RTTI.
    virtual pxProjectTemplate* FindProjectTemplateByInfo(wxClassInfo* docInfo);

    //// Finds a project template by type name.
    virtual pxProjectTemplate* FindProjectTemplateByType(const wxString& typeName);

    //// Finds a project template by extension.
    virtual pxProjectTemplate* FindProjectTemplateByExtension(const wxString& ext);

    //// Finds a project template by display name.
    virtual pxProjectTemplate* FindProjectTemplateByDisplayName(const wxString& displayName);

    //// Deletes all project templates.
    virtual void ClearTemplates();

    /// Check if this file is already being used for a loaded project
    virtual bool IsProjectFilenameUsed(const wxString& filename) const;

    /// Find the project by filename
    virtual pxProject* FindProjectByFilename(const wxString& filename) const;

    /// Should a temporary file be used for editing instead of the actual path?
    /// By default, no, but an implementation may wish to edit in a different
    /// location (e.g. to avoid Google Drive/DropBox corruption)
    virtual bool GetTemporaryEditingFile(const wxString& WXUNUSED(filename), wxString& WXUNUSED(tempFilename)) { return false; }

    /// If editing in a temporary location, should we sync back to the original folder on auto-save?
    virtual bool GetTemporaryEditingSyncOnAutoSave() { return false; }

    /// If editing in a temporary location, should we sync back to the original folder when we save the index file?
    virtual bool GetTemporaryEditingSyncOnSaveProject() { return false; }

    /// Adds a project.
    virtual void AddProject(pxProject* project);

    /// Removes a project.
    virtual void RemoveProject(pxProject* project);

    /// Returns true if the project is found in the project manager.
    virtual bool ProjectExists(pxProject* project);

    /// Save list of projects to app string list
    virtual void SaveProjects();

    /// Load last-opened projects, returning false if
    /// there were none.
    virtual bool LoadProjects();

    /// Load last project in the file history, returning false if
    /// there were none.
    virtual bool LoadLastProject();

    /// Expand the given document to the given max. number of levels (-1 = any number)
    virtual bool ExpandDocument(pxDocument* doc, int noLevels = 1);

    /// Associate the given document and its children with the tree control
    virtual bool AssociateDocument(pxDocument* doc, pxDocument* parent);

    virtual bool CollapseDocument(pxDocument* doc);

    /// Insert document into tree control
    virtual void InsertDocument(pxDocument* doc, pxDocument* parent);

    /// Delete all documents
    virtual void ClearAllDocuments();

    /// Delete all tool views
    virtual void ClearAllViews();

    /// Refreshes frame titles for all views.
    virtual void RefreshTitles();

    /// Refreshes the icon for the given document.
    // virtual void RefreshDocumentIcon(pxDocument* doc);

    /// Refreshes the appearance for visible document(s)
    virtual void RefreshAppearance();

    /// Allows the application to process online help invocation.
    /// Return true if you process with the string.
    /// If modalParent is not NULL, the help should be shown from
    /// this modal window.
    virtual bool OnHelp(const wxString& WXUNUSED(helpString), wxWindow* WXUNUSED(modalParent)) { return false; }

    /// Allows the application to process HTML link clicks.
    /// Return true if you processed it, false otherwise
    virtual bool OnLinkClicked(const wxString& WXUNUSED(url)) { return false; }

    /// Called when the navigator window is touched, i.e. clicking on the item.
    virtual void OnTouchNavigator(wxEvent& event);

    /// Called to filter a title that the user edited. By default does nothing.
    virtual wxString FilterEditedTitle(const wxString& title) { return title; }

    /// Creates the document context menu.
    virtual wxMenu* CreateDocumentContextMenu(pxDocument* doc);

    /// Associate the document with a new view, create the windows etc.
    virtual bool DisplayDocument(pxDocument* doc, pxMultiDocumentContainerWindow* multiDocContainer, bool selectItem = true, pxDocument* childDoc = NULL);

    /// Associate the document with a new view, create the windows etc.
    virtual bool DisplayDocument(pxDocument* doc, bool selectItem = true, pxDocument* childDoc = NULL);

    /// Disassociate the document from the view, and delete the windows and the view if not reusing them
    virtual bool UndisplayDocument(pxDocument* doc, pxMultiDocumentContainerWindow* multiDocContainer,
        int flags = pxUNDISPLAY_DEFAULTS);

    /// Returns true if a hidden view that refers to this container should be
    /// reshown, so the container does not have to be hidden when there's a different
    /// view closing.
    virtual bool RestoreAnyHiddenViewInThisContainer(pxView* closingView, pxContainerWindow* container, pxMultiDocumentContainerWindow* multiDocContainer);

    /// Show the document in the main container, or show the undocked frame.
    /// If childDoc is non-NULL, it indicates that an unviewable child document
    /// is being displayed.
    virtual bool ShowDocument(pxDocument* doc, bool select, pxDocument* childDoc = NULL);

    /// Move the view and window to a new container.
    virtual bool MoveToContainer(pxDocument* doc, pxContainerWindow* fromContainer, pxContainerWindow* toContainer,
                                         int flags = 0);

    /// Dock a document, which may or may not already be displayed.
    virtual bool Dock(pxDocument* doc);

    /// Undock a document, which may or may not already be displayed.
    virtual bool Undock(pxDocument* doc, wxRect* rect = (wxRect*) NULL);

    /// Returns true if we can dock/undock this view.
    virtual bool CanToggleDocking(pxView* view) const;

    /// Adjust the toolbars and any other controls according to the current
    /// document, usually in idle time. Calls AdjustUI for the current tool view.
    virtual void AdjustUI();

    /// Update the views in case the toolbar was (un)shown, etc.
    virtual void UpdateViewLayouts();

    /// Print/preview from the given document.
    virtual bool PrintOrPreviewDocument(pxDocument* doc, bool doPrint, bool recurse, int exportFlags = pxEXPORT_HTML_INTERNAL, wxArrayInt* ids = NULL, wxRichTextStyleSheet* styleSheet = NULL);

    /// Helper for print/preview.
    virtual bool DoPrintOrPreviewDocument(pxDocument* doc, wxTextOutputStream& stream, bool recurse, wxArrayInt* ids = NULL, wxRichTextStyleSheet* styleSheet = NULL);

    ///// Tree clipboard operations

    /// Cut document (remove from hierarchy and store in clipboard)
    virtual bool CutNote(pxDocument* doc);

    /// Delete document (remove from hierarchy)
    virtual bool DeleteNote(pxDocument* doc);

    /// Copy document (store in clipboard)
    virtual bool CopyNote(pxDocument* doc);

    /// Rename document
    virtual bool RenameDocument(pxDocument* doc);

    /// Paste contents of tree clipboard at the specified position,
    /// returning the document that was pasted.
    virtual pxDocument* PasteNote(pxDocument* parent, pxDocument* insertAt);

    /// Can we paste a note at this position?
    virtual bool CanPasteNote(pxDocument* parent, pxDocument* insertAt);

    /// Set a flag to say whether the past is part of a drag operation.
    /// This flag can be queried to see whether the pasted object
    /// should be transformed (e.g. given unique IDs).
    void SetPasteInDrag(bool pasteInDrag) { m_pasteInDrag = pasteInDrag; }

    /// This flag can be queried to see whether the pasted object
    /// should be transformed (e.g. given unique IDs).
    bool GetPasteInDrag() const { return m_pasteInDrag ; }

    /// Can we cut a note at this position?
    virtual bool CanCutNote(pxDocument* doc);

    /// Can we delete a note at this position?
    virtual bool CanDeleteNote(pxDocument* doc);

    /// Can we copy a note at this position?
    virtual bool CanCopyNote(pxDocument* doc);

    /// Can we rename this document?
    virtual bool CanRenameDocument(pxDocument* doc);

    /// Can we print or preview this document?
    virtual bool CanPrint(pxDocument* doc) { return doc->CanPrint(); }

    /// Clear the internal clipboard
    virtual void ClearClipboard();

    /// Can we sort children?
    virtual bool CanSortChildren() const;

    /// Sort children
    virtual void SortChildren(bool alphabetical = true);

    /// Clear the clipboard if the contents are associated with
    /// this project
    virtual void ClearClipboardIfFromProject(pxProject* project);

    /// Set the internal clipboard
    virtual void SetClipboard(pxDocument* doc);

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

#if 0
    /// Assign identifiers to all documents, so we can refer to them
    virtual void AssignIdentifiers();
#endif

    /// Find a document by identifier
    virtual pxDocument* FindDocumentById(long id, pxDocument* root = NULL);

    /// Handle save failure for a document
    virtual pxSaveFailureHandlingType OnDocumentSaveFailure(pxDocument* doc, const wxString& filename); 

    /// Handle save failure for a project
    virtual pxSaveFailureHandlingType OnProjectSaveFailure(pxProject* project, const wxString& filename); 

    ///// Project file operations

    virtual pxProject* Open(const wxString& filename, bool replaceProject = true, bool readOnly = false);
    virtual pxProject* Open(bool replaceProject = true) ;

    // If force is true, save without prompting.
    virtual bool Save(bool force = false) ;

    // A shorthand for Save(true)
    virtual bool SaveModifiedAll(bool force = true) ;

    virtual bool SaveAs() ;
    virtual bool New(bool replaceProject = true) ;
    virtual pxProject* New(const wxString& filename, bool replaceProject = true) ;
    virtual bool CloseProject();
    virtual bool Close(bool initRoot = true) ;
    virtual bool Print() ;
    virtual bool CanPrint() const;
    virtual bool PrintPreview() ;
    virtual bool PageSetup() ;
    virtual bool EditTitle(pxContainerWindow* container) ;
    virtual bool EditTitle(pxMultiDocumentContainerWindow* container) ;

    /// Lock functionality that can be overridden
    virtual bool CreateLock(pxProject* project, const wxString& filename);
    virtual bool CloseLock(pxProject* project, const wxString& filename);
    virtual bool CheckForLock(pxProject* project, const wxString& filename);

    ///// Tree editing operations

    virtual bool TreePasteBefore();
    virtual bool TreePasteAfter();
    virtual bool TreePasteAsChild();
    virtual bool TreeMoveUnderHere();
    virtual bool TreeSwapPrevious();
    virtual bool TreeSwapNext();
    virtual bool TreeCut();
    virtual bool TreeCopy();
    virtual bool TreeDelete();
    virtual bool TreeRename();
    virtual bool TreeCloseProject();

    virtual bool TreeCanPasteBefore();
    virtual bool TreeCanPasteAfter();
    virtual bool TreeCanPasteAsChild();
    virtual bool TreeCanMoveUnderHere();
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
    virtual bool DisplaySearchItem(const pxSearchData& data);

    virtual bool CanSearch() const;
    virtual bool CanSearchFirst() const;
    virtual bool CanSearchLast() const;
    virtual bool CanSearchNext() const;
    virtual bool CanSearchPrevious() const;

    virtual bool SearchOptions(wxWindow* parent);
    virtual wxList& GetSearchResults() { return m_searchResults; }
    virtual wxList::compatibility_iterator GetSearchPosition() const { return m_searchPosition; }
    virtual void SetSearchPosition(wxList::compatibility_iterator node) { m_searchPosition = node; }
    virtual void RemoveFromSearchResults(wxObject* doc);
    virtual void ClearSearchResults();

    /// Can be called e.g. by pxModule::OnSearch
    virtual bool AddSearchItem(const pxSearchData& data);

    ///// View/document operations

    /// Prompt user for the type of note
    virtual pxDocument* NewDocument(wxWindow* dialogParent, pxMultiDocumentContainerWindow* multiDocContainer, pxProject* project, int flags = pxNEW_DOCUMENT_NORMAL);

    /// Pass the type of note to create immediately
    virtual pxDocument* NewDocument(wxClassInfo* type, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_QUIET, pxDocumentData* data = NULL, pxDocument* parent = NULL);
    virtual pxDocument* NewDocument(pxDocumentTemplate* docTemplate, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName = wxEmptyString, int flags = pxNEW_DOCUMENT_QUIET, pxDocumentData* data = NULL, pxDocument* parent = NULL);

    /// Check if there's a valid parent or sibling
    virtual bool CanCreateNewDocument();

    /// Determine the parent of a new note, with no other information than what's
    /// currently selected.
    virtual pxDocument* DetermineParentForNewNote() const;

    virtual bool PreviousDocument(pxMultiDocumentContainerWindow* multiDocContainer);
    virtual bool NextDocument(pxMultiDocumentContainerWindow* multiDocContainer);
    virtual bool DeleteDocument(pxMultiDocumentContainerWindow* multiDocContainer);
    /// Create a new note from the clipboard
    virtual bool CanPasteNewNote(pxMultiDocumentContainerWindow* multiDocContainer);
    virtual pxDocument* PasteNewNote(pxMultiDocumentContainerWindow* multiDocContainer);

    ///// Icon functions
    /// Add an icon and associated name.
    /// This adds an image to the wxImageList (used by tree controls) and
    /// also to the name -> image list index mapping, so the tree control
    /// can use an icon name given by the document to find the actual
    /// icon index. For example, the following line added to the application's OnInit
    /// function will associate the icon name "TopLevel" with a tree icon:
    //
    /// pxGetProjectManager().AddIcon("TopLevel", wxIcon("tree"));
    //
    /// The document constructor sets its icon name to "TopLevel",
    /// and so the project manager knows what icon to use when the tree item
    /// is created.
    virtual void            AddIcon(const wxString& name, const wxIcon& icon);
    virtual void            AddIcon(const wxString& name, const wxBitmap& bitmap);
    virtual void            AddIcon(const wxBitmapPack& bundle);

    /// Finds the index in the image list, from the given icon name.
    /// This function will normally only be used internally by the framework.
    // NO: now use named list lists
    //virtual int             FindIconIndex(const wxString& name, const wxSize& sz = wxDefaultSize);
    //virtual int             FindBitmapIndex(const wxString& name, const wxSize& sz = wxDefaultSize);

    /// Gets the icon from the list.
    virtual wxIcon          FindIcon(const wxString& name, const wxSize& sz = wxDefaultSize);
    virtual wxBitmap        FindBitmap(const wxString& name, const wxSize& sz = wxDefaultSize);

    ///// Helpers

    /// Message box - can be overridden
    virtual int MsgBox(const wxString& message,
                             const wxString& caption = wxMessageBoxCaptionStr,
                             long style = wxOK | wxCENTRE,
                             wxWindow *parent = NULL,
                             int x = wxDefaultCoord, int y = wxDefaultCoord);

    /// Launch file or document.
    virtual int ExecuteFile(const wxString& location, wxWindow* parentWindow);

    /// Create a new undocked frame for the given document (only). Override this.
    virtual pxFrame* CreateUndockedFrame(pxDocument* doc, wxRect* rect = NULL);

    /// Override to create an object derived from pxProject.
    /// If filename is not empty, use it to set the project's
    /// storage method (pxProjectFileStorage), possibly by calling
    /// pxProject::FindHandler and then pxProjectStorageHandler::CreateProjectStorage.
    virtual pxProject* CreateProject(const wxString& filename);

    /// Override to create an object derived from pxRootDocument.
    virtual pxDocument* CreateRootNode();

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
    bool HasConfigEntry(const wxString& name);

    /// Override to append to the frame title
    virtual wxString GetFrameTitle(pxDocument* doc);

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
    virtual void OnSelProject(pxProject* WXUNUSED(newProject)) {};

    virtual pxDocument* FindNextDocument(pxDocument* doc, pxDocument* inHierarchy = (pxDocument*) NULL) const;
    virtual pxDocument* FindNextSibling(pxDocument* doc) const;
    virtual pxDocument* FindFirstChild(pxDocument* doc) const;

    virtual pxDocument* FindPreviousDocument(pxDocument* doc, pxDocument* inHierarchy = (pxDocument*) NULL) const;
    virtual pxDocument* FindPreviousSibling(pxDocument* doc) const;
    virtual pxDocument* FindLastChild(pxDocument* doc) const;

    /// Compare two items, according to the column type.
    /// The return value is a negative number if the first item should precede
    /// the second item, a positive number of the second item should precede the
    /// first, or zero if the two items are equivalent.
    /// This is called from pxSearchReportCtrl::OnColClick.

    virtual int CompareItems(pxDocument* doc1, pxDocument* doc2, int col);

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

    /// Whether to present a tag UI
    virtual bool SupportsTags(pxProject* WXUNUSED(project)) { return false; }

    /// Returns the tag manager for the given project
    virtual wxTagManager* GetTagManager(pxProject* project);

    void Test();

#if pxUSE_AUI
    wxAuiManager& GetAuiManager() { return m_auiFrameManager; }
#endif

    /// Optional UI theme for unifying custom AUI tab art
    wxUITheme* GetUITheme() const { return m_uiTheme; }
    void SetUITheme(wxUITheme* theme) { m_uiTheme = theme; }

    /// Returns the tab context menu
    wxMenu* GetTabContextMenu() const { return m_tabContextMenu; }

    /// Sets the tab context menu
    void SetTabContextMenu(wxMenu* menu);

    /// Set whether to auto-save
    void SetAutoSave(bool autoSave) { m_autoSave = autoSave; }

    /// Returns true if projects will be auto-saved
    bool GetAutoSave() const { return m_autoSave; }

    /// Set auto-save interval in minutes
    void SetAutoSaveInterval(int mins) { m_autoSaveInterval = mins;  }

    /// Get auto-save interval in minutes
    int GetAutoSaveInterval() const { return m_autoSaveInterval;  }

    /// Set time last we tried to auto-save
    void SetLastTryAutoSaveTime(long t) { m_lastTryAutoSaveTime = t; }

    /// Get time last we tried to auto-save
    long GetLastTryAutoSaveTime() const { return m_lastTryAutoSaveTime; }


    /// Do auto-save
    virtual bool AutoSave();

    /// Do auto-save recovery if required
    virtual bool CheckAutoSaveRecover();

    /// Clear auto-save
    virtual bool ClearAutoSave();

    /// Do temporarily-edited file recovery if required
    virtual bool CheckRecoverRelocatedFiles();

    /// Get/set auto-backup flag
    bool GetAutoBackup() const { return m_autoBackup; }
    void SetAutoBackup(bool autoBackup) { m_autoBackup = autoBackup; }

    /// Do an auto-backup, basically a copy of sourceFilename.
    virtual bool AutoBackup(const wxString& sourceFilename, const wxString& destFilename = wxEmptyString, bool onlyIfProjectNewer = true);

    /// Attempt to use an existing backup file to recover from a project file corruption
    virtual bool TryRecoverFromBackup(pxProject* project, const wxString& sourceFilename, bool replaceProject, pxProject::pxProjectFailureReason& failureReason);

    /// Create a backup filename from this filename
    virtual wxString GetAutoBackupFilename(const wxString& sourceFilename) const;

    /// Returns the navigator object responsible for managing project
    /// navigation (whether tree, menus etc.)
    pxProjectNavigator* GetNavigator() const { return m_projectNavigator; }

    /// Sets the navigator object responsible for managing project
    /// navigation (whether tree, menus etc.)
    void SetNavigator(pxProjectNavigator* navigator);

    /// Set/get thumbnail size
    void SetThumbnailSize(const wxSize& sz) { m_thumbnailSize = sz; }
    wxSize GetThumbnailSize() const { return m_thumbnailSize; }

    /// Gets the auto-save registry
    pxAutoSaveRegistry& GetAutoSaveRegistry() { return m_autoSaveRegistry; }
    const pxAutoSaveRegistry& GetAutoSaveRegistry() const { return m_autoSaveRegistry; }

    /// The last selected/activated project
    pxProject* GetLastActiveProject() const { return m_lastActiveProject; }
    void SetLastActiveProject(pxProject* project) { m_lastActiveProject = project; }

    /// Are we closing a project? If so, the application can avoid doing certain things.
    bool IsProjectClosing() const { return m_projectClosing; }
    void SetProjectClosing(bool b) { m_projectClosing = b; }

    /// Check whether active project needs to be notified.
    void CheckActiveProjectChange(pxProject* project);

    /// Are we logging to a file? Then OK to use wxLogMessage.
    bool IsLogging() const { return m_logging; }
    void SetLogging(bool b) { m_logging = b; }

    /// Whether to keep documents in memory even if they don't have a view,
    /// when using pxDocumentLoader class. By default this is @false.
    bool GetKeepDocumentsInMemory() const { return m_keepDocumentsInMemory; }
    void SetKeepDocumentsInMemory(bool b) { m_keepDocumentsInMemory = b; }

    /// Whether we're implementing file locking
    bool GetUseFileLocking() const { return m_useFileLocking; }
    void SetUseFileLocking(bool b) { m_useFileLocking = b; }

protected:
    /// The root node
    pxDocument*         m_rootNode;

    /// The document under the context menu
    pxDocument*         m_contextDocument;

    /// For labelling unnamed projects
    int                 m_projectCounter;

    /// List of opened projects
    wxList              m_projects;

    /// Current container window
//    pxContainerWindow*  m_currentContainerWindow;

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
    pxView*             m_rootView;

    /// Images for tree and list controls, etc.
    //wxImageList         m_imageList;

    /// List of documents in search result set
    wxList              m_searchResults;

    /// Current document in search result set
    wxList::compatibility_iterator m_searchPosition;

    /// Clipboard buffer (can contain a note or hierarchy of notes)
    pxDocument*         m_treeClipboard;

    /// The project that contains the clipboard content
    pxProject*          m_clipboardProject;

    /// The last selected/activated project
    pxProject*          m_lastActiveProject;

    /// Currently active views. Normally there aren't many
    /// (just the visible documents)
    wxList              m_views;

    /// Project templates
    wxList              m_projectTemplates;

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
    //wxHashTable         m_imageListMapping;
    //wxImageListManager  m_imageListManager;
    wxBitmapPackStore m_imageStore;

    /// Windows

    /// Workspace/Document splitter
    wxSplitterWindow*   m_splitterWindow;
    /// Main windows/output window splitter
    wxSplitterWindow*   m_topLevelSplitterWindow;
    pxWelcomeWindow*    m_welcomeWindow;
    pxSearchReportCtrl* m_listCtrl;
	pxWorkspace*		m_workspaceWindow;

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

    /// true if we use a separate folder for the data files.
    /// If false, data files will be created in the
    /// same folder as the project file.
    bool                m_useSeparateDataFolder;

	/// true if we allow multiple documents per frame.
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

    /// Maximum number of tabs to display. -1 for no restriction.
    int                 m_maxTabs;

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

    bool                m_promptForAllModifiedDocumentsOnClose;

    /// Algorithm used for processing events
    static int          sm_processEventStyle;

#if pxUSE_AUI
    wxAuiManager        m_auiFrameManager;
#endif

    wxFrame*            m_mainFrame;

    /// Title style
    int                 m_titleStyle;

    bool                m_dockingAllowed;

    bool                m_autoSetFrameTitle;

    int                 m_exportFlags;

    // Tags to be used to filter document set when exporting or printing
    wxArrayString       m_exportTags;

    wxMenu*             m_tabContextMenu;

    // Auto-save
    bool                m_autoSave;
    int                 m_autoSaveInterval; // Interval in minutes
    long                m_lastTryAutoSaveTime;

    // Auto-backup
    bool                m_autoBackup;

    pxProjectNavigator* m_projectNavigator;

    pxProjectTemplate*  m_globalDocumentTemplates;

    wxSize              m_thumbnailSize;

    pxAutoSaveRegistry  m_autoSaveRegistry;

    wxUITheme*          m_uiTheme;

    bool                m_projectClosing;

    bool                m_logging;

    bool                m_keepDocumentsInMemory;

    // Whether we're implementing file locking
    bool                m_useFileLocking;

    bool                m_projectStructureUndo;

    bool                m_documentIcons;

public:
    static pxProjectManager* sm_projectManager;

private:
    DECLARE_DYNAMIC_CLASS(pxProjectManager)
};

extern pxProjectManager& pxGetProjectManager() ;

// A class to use to ensure the toolbar is sized to the full frame width
// when used with AUI
class pxToolBar: public wxToolBar
{
    DECLARE_CLASS(pxToolBar)
public:
    pxToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxTB_HORIZONTAL|wxNO_BORDER):
      wxToolBar(parent, id, pos, sz, style)
    {
    }

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);
};

// Create on the stack to indicate that a specific project should be used,
// and not just the selected project.
class pxActiveProject
{
public:
    pxActiveProject(pxProject* project);
    ~pxActiveProject();

    static pxProject* GetActiveProject() { return sm_activeProject; }

    static pxProject* sm_activeProject;
    pxProject* m_previousProject;
};

#endif
    // _PM_PMPROJMAN_H_
