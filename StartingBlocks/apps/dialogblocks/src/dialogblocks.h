/////////////////////////////////////////////////////////////////////////////
// Name:        dialogblocks.h
// Purpose:     DialogBlocks main app class
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-20
// RCS-ID:      $Id: dialogblocks.h,v 1.21 2008/01/25 14:25:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _DIALOGBLOCKS_H_
#define _DIALOGBLOCKS_H_

#include <wx/docview.h>
#include <wx/help.h>
#include <wx/html/helpctrl.h>
#include <wx/timer.h>
#include <wx/process.h>

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/pmframe.h"
#include "datautils/appresources.h"
#include "shareware/shareware.h"
#include "symbols.h"
#include "codeeditor.h"
#include "anthemionutils.h"
#include "wbcustomcontrol.h"
#include "wbelementdescriptions.h"

#if wbUSE_CUSTOM_COMMANDS
#include "wbcustomcommand.h"
#endif

#if wbUSE_INTEGRITY_CHECKER
#include "wbintegritychecker.h"
#endif

#if wbUSE_DEFAULTS_PAGE
#include "propertystore.h"
#endif

#if wbUSE_SNIPPETS
#include "snippets.h"
#endif

#if !defined(__WXMAC__) || wxCHECK_VERSION(2,9,0)
#define wbUSE_EVENT_LOOP 1
#else
#define wbUSE_EVENT_LOOP 0
#endif


#include "toolbarcust/toolbarcust.h"

class wbCodeEditorCtrl;

#ifndef __WXMAC__
class wxEventLoop;
#endif

#if wbUSE_BUILT_IN_HELP
class wxHtmlHelpWindow;
class wxHtmlHelpController;
#endif

#if wbUSE_CONFIGURATION
#include "wbconfig.h"
class wbPipedProcess;
#endif

#if wbUSE_SUPPORT_BROWSER
class wbSupportBrowserWindow;
#endif
class wbSupportHtmlWindow;

#if wbUSE_ELEMENT_CHOOSER_PANEL
class wbElementSelectionPanel;
#endif

class wxSingleInstanceChecker;
class wbOutputWindow;
class wbFrame;

// Override a few project management functions
class wbProjectManager: public pmProjectManager
{
public:
    wbProjectManager() {}

    virtual wxString GetFrameTitle(pmDocument* doc);

    /// Allows the application to process online help invocation.
    /// Return TRUE if you process with the string.
    virtual bool OnHelp(const wxString& helpString, wxWindow* modalParent) ;

    /// Creates the document context menu.
    virtual wxMenu* CreateDocumentContextMenu(pmDocument* doc);

    /// Create a custom frame.
    virtual pmFrame* CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style = wxDEFAULT_FRAME_STYLE);

    /// Create a new undocked frame, and any container window
    virtual pmFrame* CreateUndockedFrame(wxRect* rect);

	/// Creates the toolbar.
	virtual bool CreateToolBar(wxFrame* parent, bool undockedFrame);

    /// Override to create an output window.
	virtual wxWindow* CreateOutputWindow(wxFrame* frame, wxWindow* parent);

    /// Launch file or document.
    virtual int ExecuteFile(const wxString& location, wxWindow* parentWindow);
};

#if wbUSE_IPC
class wbServer;
#endif

// Define a new application
class wbApp: public wxApp
{
    friend class pmMainFrame;
    friend class pmProjectManager;
public:
    wbApp();
    ~wbApp();

// Operations
    bool OnInit(void);
    int OnExit(void);

    // Copy samples
    bool CopyApplicationData();

#if wbUSE_DEBUGREPORT
    virtual void OnFatalException();

    /// Generate a debug report
    void GenerateReport();
#endif

    // Add the document templates for this application
    void AddTemplates();

    // Update the DialogBlocks file association (Windows only)
    bool RegisterDialogBlocksAssociation(const wxString& programLocation);

#ifdef __WXMAC__
    virtual void MacOpenFile(const wxString& filename);
    virtual void MacPrintFile(const wxString& filename);
    virtual void MacNewFile();
#endif

    //// Accessors
    wxString GetAppDir() const { return m_appDir; }

    /// Prepend the current app program directory to the name
    wxString GetFullAppPath(const wxString& filename) const;

    /// Accessors
    pmProjectManager& GetProjectManager() { return * m_projectManager; }

    /// Add image resources for this application
    void AddResources();

    /// Get binary resources management object
    /// A helper for managing a binary file of resources
    wxAppResources& GetAppResources() { return m_appResources; }

    /// A helper for managing shareware registration
    wxShareware& GetShareware() { return m_shareware; }

    /// Show the registration dialog
    bool Register() ;

    /// Set up the features and editions info (see features.h, features.cpp)
    void InitFeatures();

    /// Shows help using normal help controller or
    /// modal help controller if modalParent is non-NULL
    void ShowHelp(const wxString& topic, wxWindow* modalParent = NULL);

    /// Whether the help topics should be translated (i.e., do we have a translated help file?)
    bool GetTranslateHelp() const { return m_translateHelp; }
        
    /// Whether the help should be translated
    void SetTranslateHelp(bool translateHelp) { m_translateHelp = translateHelp; }
        
    // Help controller
    wxHelpControllerBase& GetHelpController() { return *m_helpController; }
    void ClearHelpController() { delete m_helpController; m_helpController = NULL; }

    /// Show settings dialog.
    bool ShowSettings(const wxString& page = wxEmptyString, wxWindow* parent = NULL);

    /// Regenerate code and individual XRC files
    bool RegenerateCode(bool merge);

    /// Regenerate code and individual XRC files
    bool RegenerateCode(pmDocument* doc, bool merge);

    /// Regenerate code and individual XRC files
    bool RegenerateProjectXRC();

    /// Open an XRC or project file
    bool OpenProjectFile(const wxString& filename);

    /// Open an XRC or project file, with prompting
    bool OpenProjectFile();

    /// Check if auto-save recovery is necessary
    bool CheckAutoSaveRecovery();

#if wbUSE_BUILT_IN_HELP
    wxHtmlHelpWindow* GetReferenceWindow() const { return m_embeddedHelpWindow; }
    wxHtmlHelpController* GetReferenceHelpController() const { return m_embeddedHelpController; }
    void InitReference();
    bool ReferenceInitialised() const ;
#endif

    /// Code editor style settings
    wbEditorSettings& GetEditorSettings() { return m_editorSettings; }

#if wbUSE_CUSTOM_CONTROLS
    wbCustomControlDefinitions& GetCustomControlDefinitions() { return m_customControlDefinitions; }
    const wxString& GetCustomControlDefinitionsFilename() const { return m_customControlDefinitionsFilename; }
    void SetCustomControlDefinitionsFilename(const wxString& filename) { m_customControlDefinitionsFilename = filename; }
#endif

#if wbUSE_CUSTOM_COMMANDS
    wbCustomCommandDefinitions& GetCustomCommandDefinitions() { return m_customCommandDefinitions; }
    const wxString& GetCustomCommandDefinitionsFilename() const { return m_customCommandDefinitionsFilename; }
    void SetCustomCommandDefinitionsFilename(const wxString& filename) { m_customCommandDefinitionsFilename = filename; }

    wbCustomCommandEvents& GetCustomCommandEvents() { return m_customCommandEvents; }
#endif

    /// Gets the default elements database
    wbElementDescriptions& GetElementDescriptions() { return m_elementDescriptions; }

#if wbUSE_CONFIGURATION
    wbPaths& GetPaths() { return m_paths; }
    wbTasks& GetTasks() { return m_tasks; }

    /// Set/get process pointer
    void SetProcess(wbPipedProcess* process) { m_process = process; }
    wbPipedProcess* GetProcess() const { return m_process ; }

    /// Set/ged PID
    void SetPID(long pid) { m_pid = pid; }
    long GetPID() const { return m_pid; }

    /// Execute asynchronous command, outputting to output window
    bool Execute(const wxString& cmd, int buildCmd = 0, const wxString& buildConfig = wxEmptyString);

    /// Idle wake-up timer
    void OnTimer(wxTimerEvent& event);

    /// Handle any pending input, in idle time
    bool HandleProcessInput();

    /// Is a process running?
    bool IsProcessRunning() { return m_process != NULL; }

    /// Kill the current process
    bool KillCurrentProcess(bool interactive = false) ;

    /// Set/get aborting flag
    bool GetAborting() const { return m_aborting; }
    void SetAborting(bool aborting) { m_aborting = aborting; }

    /// Set/get build command
    int GetBuildCommand() const { return m_buildCmd; }
    void SetBuildCommand(int buildCmd) { m_buildCmd = buildCmd; }

    /// Set/get build configuration being built
    wxString GetBuildConfiguration() const { return m_buildConfig; }
    void SetBuildConfiguration(const wxString& buildConfig) { m_buildConfig = buildConfig; }

    /// Set/get project being built
    pmProject* GetBuildProject() const { return m_buildProject; }
    void SetBuildProject(pmProject* buildProject) { m_buildProject = buildProject; }

    /// Called on process termination
    void OnProcessTerminate();

    /// Returns the main frame
    pmFrame* GetMainFrame() { return (pmFrame*) GetTopWindow(); }

#if wbUSE_STC_FOR_OUTPUT_WINDOW
    wbCodeEditorCtrl* GetOutputLogWindow();
#else
    /// Returns the text control used for writing process output
    wxTextCtrl* GetOutputLogWindow();
#endif

    /// Returns the output window
    wbOutputWindow* GetOutputWindow();
#endif

#if wbUSE_SUPPORT_BROWSER
    wbSupportBrowserWindow* GetSupportBrowserWindow() { return m_supportBrowserWindow; }
#endif
    wbSupportHtmlWindow* GetSupportHtmlWindow() { return m_supportHtmlWindow; }

#if wbUSE_ELEMENT_CHOOSER_PANEL
    wbElementSelectionPanel* GetElementSelectorPanel() { return m_elementSelectorPanel; }
#endif

    /// Register a process with the application, and start
    /// idle timer if necessary
    bool RegisterProcess(wxProcess* process);

    /// UnregisterProcess
    bool UnregisterProcess(wxProcess* process);

    /// Are there processes?
    bool HasProcesses() { return m_processes.GetCount() > 0; }

#if wbUSE_EVENT_LOOP
    /// Register event loop so we can continue when the process terminates
    bool RegisterEventLoop(wxEventLoop* eventLoop, int timeout);
#endif

    /// Get the languages that are available to DialogBlocks
    wxArrayString& GetLanguages() { return m_languages; }

    /// Get the locale
    wxLocale& GetLocale() { return m_locale; }

    /// Get the full directory where a resource may be contained,
    /// for the current language.
    wxString GetLocalizedAppDir();

    /// Add the given filename to the localized app dir. if checkExists
    /// is true, will use the app path if this file is not found.
    wxString GetLocalizedFile(const wxString& filename, bool checkExists = true);

    /// Get auto-save object
    AnthemionAutoSave&  GetAutoSave() { return m_autoSave; }

    /// Get the single-instance checker object
    wxSingleInstanceChecker* GetSingleInstanceChecker() const { return m_singleInstanceChecker; }

#if pmUSE_AUI
    wxString GetDefaultPerspective() const { return m_defaultPerspective; }
#endif

#if wbUSE_INTEGRITY_CHECKER
    wbIntegrityChecker& GetIntegrityChecker() { return m_integrityChecker; }
#endif

#if wbUSE_DEFAULTS_PAGE
    wbPropertyStore& GetDefaultProperties() { return m_defaultProperties; }
    /// Initialise global defaults
    void InitialiseDefaultSettings();

    /// Save global defaults
    void SaveDefaultSettings();
#endif
#if wbUSE_SNIPPETS
    wbSnippets& GetSnippets() { return m_snippets; }
    void InitializeSnippets();
#endif

    /// Toolbar customization
    wxToolBarCustomisationManager& GetToolBarCustomisationManager() { return m_toolBarCustomisationManager; }
    void FillToolBarCustomisationManager();

    /// (Re)create toolbar for given frame
    bool RecreateToolBar(wbFrame* frame);

    /// Set/get local settings mode where all app settings are stored
    /// in the app installation directory
    bool IsNonInteractive() const { return m_nonInteractive; }

    bool GetLocalSettingsMode() const { return m_localSettingsMode; }
    void SetLocalSettingsMode(bool b) { m_localSettingsMode = b; }

    /// The config settings name. If relative, will be relative to the external drive
    wxString GetLocalSettingsLocation() const { return m_localSettingsLocation; }
    void SetLocalSettingsLocation(const wxString& location) { m_localSettingsLocation = location; }

    /// Set/get the current external drive
    void SetExternalDrive(const wxString& drive) { m_externalDrive = drive; }
    const wxString& GetExternalDrive() const { return m_externalDrive; }

    /// Are we running on an external drive?
    bool GetRunningFromExternalDrive() const { return m_runningOnExternalDrive; }
    void SetRunningFromExternalDrive(bool b) { m_runningOnExternalDrive = b; }

    /// On exit, run this setup program if necessary (Windows only).
    const wxString& GetSetupToRunOnExit() const { return m_setupToRunOnExit; }
    void SetSetupToRunOnExit(const wxString& setupFile) { m_setupToRunOnExit = setupFile; }

    // Get the name for config files
    wxString GetConfigAppName() { return wxT("DialogBlocks"); }

protected:
    wxString                    m_setupToRunOnExit;

    wxString                    m_appDir;
    bool                        m_nonInteractive;

    wxLocale                    m_locale;

    // Project manager
    wbProjectManager*           m_projectManager;

    // A helper for managing a binary file of resources
    wxAppResources              m_appResources;

    // A helper for managing shareware registration issues
    wxShareware                 m_shareware;

    /// The help controller for the app's help.
    wxHelpControllerBase*       m_helpController;

    /// Code editor style settings
    wbEditorSettings            m_editorSettings;

#if wbUSE_INTEGRITY_CHECKER
    wbIntegrityChecker          m_integrityChecker;
#endif

#if wbUSE_CUSTOM_CONTROLS
    wbCustomControlDefinitions  m_customControlDefinitions;
public:
    wxString                    m_customControlDefinitionsFilename;
protected:
#endif

#if wbUSE_CUSTOM_COMMANDS
    wbCustomCommandDefinitions  m_customCommandDefinitions;
    wbCustomCommandEvents       m_customCommandEvents;
public:
    wxString                    m_customCommandDefinitionsFilename;
protected:
#endif

    // List of processes that DB knows about
    wxList                      m_processes;

    /// The default elements database
    wbElementDescriptions       m_elementDescriptions;

#if wbUSE_CONFIGURATION
    wbPaths                     m_paths;
    wbPipedProcess*             m_process;
    long                        m_pid;
    int                         m_buildCmd; // E.g. wbID_BUILD_PROJECT
    bool                        m_aborting;
    int                         m_errorCountLastTask; // the number of errors from the last task
    wxString                    m_buildConfig; // configuration being built
    pmProject*                  m_buildProject; // project involved in build
    wbTasks                     m_tasks;

public:
    wxTimer                     m_wakeUpTimer;
protected:
#endif

#if wbUSE_SUPPORT_BROWSER
    wbSupportBrowserWindow*     m_supportBrowserWindow;
#endif
    // A fall-back in case the browser is not supported, or unwanted
    wbSupportHtmlWindow*        m_supportHtmlWindow;

#if wbUSE_ELEMENT_CHOOSER_PANEL
    wbElementSelectionPanel*    m_elementSelectorPanel;
#endif

#if wbUSE_IPC
    wbServer*                   m_server;
#endif

#if wbUSE_BUILT_IN_HELP
    wxHtmlHelpWindow*         m_embeddedHelpWindow;
    wxHtmlHelpController*     m_embeddedHelpController;
#endif

#if wbUSE_EVENT_LOOP
    wxEventLoop*                m_customEventLoop;
    int                         m_customEventLoopTimeout; // in seconds
    int                         m_customEventLoopStart; // in seconds
#endif

    wxArrayString               m_languages;

    bool                        m_translateHelp;

    AnthemionAutoSave           m_autoSave;

    wxSingleInstanceChecker*    m_singleInstanceChecker;

#if pmUSE_AUI
    wxString                    m_defaultPerspective;
#endif

#if wbUSE_DEFAULTS_PAGE
    wbPropertyStore             m_defaultProperties;
#endif

#if wbUSE_SNIPPETS
    wbSnippets                  m_snippets;
#endif

    bool                        m_localSettingsMode;
    wxString                    m_localSettingsLocation;
    wxString                    m_externalDrive; // current notion of external storage
    bool                        m_runningOnExternalDrive;

    wxToolBarCustomisationManager m_toolBarCustomisationManager;

DECLARE_EVENT_TABLE()
};

DECLARE_APP(wbApp)

/*!
 * The module representing the main functionality of this
 * application.
 */

class wbAppModule: public pmModule
{
DECLARE_DYNAMIC_CLASS(wbAppModule)

public:
    /// Constructor.
    wbAppModule();

    /// Destructor.
    ~wbAppModule() {};

// Operations

    /// Initialise config settings
//    void InitConfig(wxConfigBase& config);

// Overridables

    /// Called on IDE startup, before the main window has been created.
    virtual bool OnInit() ;

    /// Called on IDE startup, after the main window has been created.
    /// You can add your windows to the main window here, such as
    /// extra pages in the workspace window, or extra console tabs.
    /// Add main menubar/toolbar items in the specific functions below.
    virtual bool OnInitUI() ;

 	/// Called just before program termination, but only if OnInit()
    /// succeeded.
    virtual void OnExit() ;

    /// Called to add zero or more pages to the settings dialog.
    /// TODO: some way of specifying applying changes to views.
    virtual bool AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent);

	/// Read config settings
	virtual bool LoadConfig(wxConfigBase& config) ;

	/// Write config settings
    virtual bool SaveConfig(wxConfigBase& config) ;

    /// Called to add permanent (document-independent) menu items to
    /// the menubar for the main window or undocked window.
    virtual bool AddPermanentMenuItems(wxMenuBar* menuBar, bool undocked) ;

    /// Called to add permanent (document-independent) tools to
    /// the main toolbar for the main window or undocked window.
    virtual bool AddPermanentToolBarItems(wxToolBar* toolBar, bool undocked) ;

    // Called just before the frame is closed. Return false vetoes
    // the frame/app close.
    virtual bool OnCloseMainWindow() ;

    /// Shows the registration dialog
    bool Register();

#if 0
    /// Implements SaveAs
    bool SaveAs(pmProject* project);
    bool SaveAs(pmProject* project, pmDocument* doc, const wxString& oldFolder, const wxString& newFolder);
#endif

    /// Create a new project.
    void NewProject();

// Event handlers

    void OnAbout(wxCommandEvent& event);
    void OnActivate(wxActivateEvent& event);
    void OnOpen(wxCommandEvent& event);
    void OnSave(wxCommandEvent& event);
    void OnNew(wxCommandEvent& event);
//    void OnSaveAs(wxCommandEvent& event);
//    void OnUpdateSaveAs(wxUpdateUIEvent& event);
    void OnRecentFile(wxCommandEvent& event);
    void OnSettings(wxCommandEvent& event);
    void OnUpdateSettings(wxUpdateUIEvent& event);

    void OnRegister(wxCommandEvent& event);
    void OnUpdateRegister(wxUpdateUIEvent& event);

    void OnChooseEdition(wxCommandEvent& event);
    void OnDescribeEditions(wxCommandEvent& event);

    void OnVisitWebSite(wxCommandEvent& event);
    void OnContextHelp(wxCommandEvent& event);
    void OnHelp(wxCommandEvent& event);

    void OnCopy(wxCommandEvent& event);
    void OnCut(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnPastePreservingIdentifiers(wxCommandEvent& event);

    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);

#if pmUSE_AUI
    /// Allow DnD between panes
    void OnAllowNotebookDnD(wxAuiNotebookEvent& evt);

    /// Notebook close
    void OnNotebookClose(wxAuiNotebookEvent& evt);
#endif

DECLARE_EVENT_TABLE()

};

#if 0
/*!
 * A general settings page.
 */

class wbGeneralSettingsPage: public pmSettingsPage
{
DECLARE_CLASS(wbGeneralSettingsPage)
  public:
    wbGeneralSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    void CreateControls();
    virtual bool TransferDataFromWindow();

    void OnRefreshFileAssociation(wxCommandEvent& event);

protected:

    DECLARE_EVENT_TABLE()
};
#endif

/*!
 * A custom frame class
 */

class wbFrame: public pmFrame
{
DECLARE_CLASS(wbFrame)
  public:
    wbFrame(wxFrame *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style);

// Accessors

// Event handling

    /// Handles an idle event.
    void OnIdle(wxIdleEvent& event);

    /// Handles an activation event.
    void OnActivate(wxActivateEvent& event);

    /// A chance to veto closing
    bool DoCloseWindow();

#if pmUSE_AUI
    /// Receive notification that a tab selection changed
    void OnClientAreaTabChanged(wxAuiNotebookEvent& event);
#else
    /// Receive notification that a tab selection changed
    void OnClientAreaTabChanged(wxNotebookEvent& event);
#endif

    void OnShowFullScreen(wxCommandEvent& event);
    void OnUpdateShowFullScreen(wxUpdateUIEvent& event);
    void OnToggleStatusBar(wxCommandEvent& event);
    void OnUpdateToggleStatusBar(wxUpdateUIEvent& event);
    void OnToggleToolBar(wxCommandEvent& event);
    void OnUpdateToggleToolBar(wxUpdateUIEvent& event);
    void OnCustomizeToolBars(wxCommandEvent& event);
    void OnCustomiseThisToolBar(wxCommandEvent& event);

    void RecreateStatusBar();

    /// Show the toolbar customisation dialog
    void ShowToolBarCustomisation(const wxString& toolBarName = wxEmptyString, wxWindow* parentWindow = NULL);

DECLARE_EVENT_TABLE()

protected:
};

/*!
 * An output window class
 */

class wxListCtrl;
class wxListEvent;
#if wbUSE_INTEGRATED_DEBUGGER
class wbDebuggerWindow;
#endif
#if wbUSE_INTEGRITY_CHECKER
class wbIntegrityCheckerPanel;
#endif

#if pmUSE_AUI
class wbOutputWindow: public wxAuiNotebook
#else
class wbOutputWindow: public wxPanel
#endif
{
DECLARE_CLASS(wbOutputWindow)
  public:
    wbOutputWindow(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

// Accessors
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    wbCodeEditorCtrl*
#else
    wxTextCtrl*
#endif
        GetLogWindow() const { return m_logWindow; }
    wxListCtrl* GetErrorWindow() const { return m_errorWindow; }
#if wbUSE_INTEGRATED_DEBUGGER
    wbDebuggerWindow* GetDebuggerWindow() const { return m_debuggerWindow; }
#endif
#if wbUSE_INTEGRITY_CHECKER
    wbIntegrityCheckerPanel* GetCheckerWindow() const { return m_checkerWindow; }
#endif

// Operations

    /// Adds errors and warnings from the given list of output lines
    bool AddErrors(const wxArrayString& lines, int noErrors, int noWarnings, pmProject* project, const wxString& buildConfig);

    /// Adds errors and warnings for one line
    bool AddErrorsLine(const wxString& line);

    /// *** LOG WINDOW FUNCTIONS ***

    /// Adds a line to the output window (appends newline)
    void AddLine(const wxString& line, bool appendNewline = true);

    /// Clears output log, and errors and warnings.
    void ClearLog();

    /// Shows the log window
    void ShowLogWindow();

    /// Gets the number of lines in the log window
    size_t GetLogLineCount() ;

    /// Gets the given line in the log window
    wxString GetLogLineText(size_t i) ;

    /// Gets the line of text at the current caret position
    wxString GetLineAtCaret();

    /// *** OTHER FUNCTIONS ***

    /// Clears output log, and errors and warnings.
    void Clear();

    /// Clears errors and warnings.
    void ClearErrors();

    /// Shows the errors window
    void ShowErrorWindow();

#if wbUSE_INTEGRATED_DEBUGGER
    /// Shows the debug window
    void ShowDebugWindow();
#endif
#if wbUSE_INTEGRITY_CHECKER
    void ShowCheckerWindow();
#endif
    void ShowAnalysisWindow();

#ifdef __WXDEBUG__
    // set the window size and/or position
    // For debugging purposes
    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);
#endif

// Event handling

    /// Handles a click on an error item
    void OnErrorClick(wxListEvent& event);

DECLARE_EVENT_TABLE()

protected:
#if !pmUSE_AUI
    wxNotebook* m_notebook;
#endif
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    wbCodeEditorCtrl* m_logWindow;
#else
    wxTextCtrl* m_logWindow;
#endif
#if wbUSE_INTEGRATED_DEBUGGER
    wbDebuggerWindow* m_debuggerWindow;
#endif
#if wbUSE_INTEGRITY_CHECKER
    wbIntegrityCheckerPanel* m_checkerWindow;
#endif
        
    wxListCtrl* m_errorWindow;
    wxColour    m_warningColour;
    wxColour    m_errorColour;
};

/*! Base class for a piped process
 */

class wbPipedProcessBase : public wxProcess
{
    DECLARE_CLASS(wbPipedProcessBase)
public:
    wbPipedProcessBase(wxWindow* win): wxProcess(win, wxPROCESS_REDIRECT) {}

    virtual bool HasInput() = 0;
};

#if wbUSE_IPC
#include <wx/ipc.h>

class wbConnection : public wxConnection
{
public:
    wbConnection();
    ~wbConnection();

    bool OnExecute(const wxString& topic, wxChar*data, int size, wxIPCFormat format);
    wxChar *OnRequest(const wxString& topic, const wxString& item, int *size, wxIPCFormat format);
    bool OnPoke(const wxString& topic, const wxString& item, wxChar *data, int size, wxIPCFormat format);
    bool OnStartAdvise(const wxString& topic, const wxString& item);

private:
};

class wbServer: public wxServer
{
public:
    wxConnectionBase *OnAcceptConnection(const wxString& topic);
};

class wbClient: public wxClient
{
public:
    wbClient() {};
    wxConnectionBase *OnMakeConnection() { return new wbConnection; }
};

#endif


// Convert a colour to a 6-digit hex hering
wxString pmColourToHexString(const wxColour& col);

#if 0

#define ID_GENERAL_SETTINGS_SPLASH_SCREEN         2200
#define ID_GENERAL_SETTINGS_USE_IMAGE_PREVIEWS    2201
#define ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT    2202
#define ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG   2203
#define ID_GENERAL_SETTINGS_FANCY_TITLES          2221
#define ID_GENERAL_SETTINGS_SHOW_TASKBAR_ICON     2222
#define ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS 2226
#define ID_GENERAL_SETTINGS_EDITOR_FONT           2227
#define ID_GENERAL_SETTINGS_FONT_VERY_SMALL       2204
#define ID_GENERAL_SETTINGS_FONT_SMALL            2205
#define ID_GENERAL_SETTINGS_FONT_NORMAL           2206
#define ID_GENERAL_SETTINGS_FONT_LARGE            2207
#define ID_GENERAL_SETTINGS_FONT_VERY_LARGE       2208
#define ID_GENERAL_SETTINGS_SHOW_TOOLTIPS         2209
#define ID_GENERAL_SETTINGS_USE_DIALOG_UNITS      2210
#define ID_GENERAL_SETTINGS_PROPERTY_EDITOR_POSITION 2211
#define ID_GENERAL_SETTINGS_SAVE_AS_XML           2212
#define ID_GENERAL_SETTINGS_EXPAND_ELEMENTS       2213
#define ID_GENERAL_SETTINGS_LEAVE_BACKUPS         2214
#define ID_GENERAL_SETTINGS_BUILD_FRAMEWORK_PROMPT 2215
#define ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIR    2216
#define ID_GENERAL_SETTINGS_RELOAD_FILE_PROMPT    2217
#define ID_GENERAL_SETTINGS_AUTO_FILE_RELOAD      2223

#define ID_GENERAL_SETTINGS_MISC_CHECKING_PROMPT  2218
#define ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD 2219
#define ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD 2220
#define ID_GENERAL_SETTINGS_LANGUAGE              2229
#define ID_GENERAL_SETTINGS_CLASSIC_TOOLBARS      2230
#define ID_GENERAL_SETTINGS_TABBED_PROPERTY_EDITOR 2231
#define ID_GENERAL_SETTINGS_COMPACT_PALETTE       2232

#define ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE    2303
#define ID_GENERAL_SETTINGS_COLOUR_PROPERTIES     2304

#define ID_GENERAL_SETTINGS_AUTOSAVE              2310
#define ID_GENERAL_SETTINGS_AUTOSAVE_MINS         2311
#define ID_GENERAL_SETTINGS_SUPPRESS_RECOVERY     2312
#define ID_GENERAL_SETTINGS_FILENAME_CASE         2313

#define ID_GENERAL_SETTINGS_UPDATE_FILE_ASSOCIATION 2314

#endif

#define ID_SEARCH_SETTINGS_IGNORE_CASE            2300
#define ID_SEARCH_SETTINGS_TITLES_ONLY            2301
#define ID_SEARCH_SETTINGS_UNDER_SELECTION        2302
#endif
  // _DIALOGBLOCKS_H_

