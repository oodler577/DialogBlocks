/////////////////////////////////////////////////////////////////////////////
// Name:        wbmodule.h
// Purpose:     DialogBlocks module class declarations
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-20
// RCS-ID:      $Id: wbmodule.h,v 1.47 2007/11/05 12:51:01 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBMODULE_H_
#define _WBMODULE_H_

#include "wx/docview.h"
#include "wx/help.h"
#include "wx/hashmap.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"

#include "symbols.h"

// wxLongToLongHashMap is implemented in wxGrid in 2.5.1
#if wxCHECK_VERSION(2, 5, 1) && !wxCHECK_VERSION(2, 5, 2)
#include "wx/grid.h"
#endif

class pmImageNoteDocument;
class wbDialogDocument;
class wbDialogView;
class wbProxy;
class wbWindowProxy;
class wbAppProxy;
class wbCodeEditorCtrl;

#if wbUSE_CONFIGURATION
class wbConfigDataDocument;
class wbConfigDataTemplate;
#endif

enum wbOutputWindowType {
    wbOutputWindowNone,
    wbOutputWindowLog,
    wbOutputWindowErrors,
    wbOutputWindowDebug,
    wbOutputWindowAnalyze,
} ;

enum wbElementCreationMode {
    wbElementCreateAuto,
    wbElementCreateAfter,
    wbElementCreateBefore,
    wbElementCreateAsChild
};

/*!
 * Identifiers for templates
 */

// Note: these symbols correspond to the choice control indexes in wbtemplatesettingspage.cpp,
// so should not be changed.
#define wbTEMPLATE_CPP_HEADER_COMMENT                   0
#define wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT           1
#define wbTEMPLATE_CPP_SYMBOLS_FILE_COMMENT             2
#define wbTEMPLATE_CPP_HEADER_PREAMBLE                  3
#define wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE          4
#define wbTEMPLATE_CPP_FUNCTION_DECLARATION_COMMENT     5
#define wbTEMPLATE_CPP_FUNCTION_IMPLEMENTATION_COMMENT  6

/*
 * Identifiers for intrusive code comment type
 */

// At top of file
#define wbDIALOGBLOCKS_COMMENT_HEADER           1

// Inside code e.g. CreateControls
#define wbDIALOGBLOCKS_COMMENT_CODE             2

/*
 * Options for Regenerate function
 */

#define wbREGENERATE_CPP                0x01
#define wbREGENERATE_INDIVIDUAL_XRC     0x02
#define wbREGENERATE_PROJECT_XRC        0x04
#define wbREGENERATE_MAKEFILES          0x08
#define wbREGENERATE_FULL_REGENERATE    0x10
#define wbREGENERATE_ALL_PROJECTS       0x20
#define wbREGENERATE_INTERACTIVE        0x40

/*
    Image mode
 */

enum {
    wbIMAGE_MODE_LOAD_IMAGE_AT_RUNTIME,
    wbIMAGE_MODE_CONVERT_TO_XPM,
    wbIMAGE_MODE_CONVERT_TO_DATA
};


/*!
 * Client data for our dialog module.
 */

class wbDialogModuleClientData: public wxObject
{
    DECLARE_CLASS(wbDialogModuleClientData)

    friend class wbDialogModule;

    /// Returns the root of the dialogs hierarchy.
    pmDocument* GetDialogsRootNode() { return m_rootDialogsDocument; }

    /// Returns the root of the bitmaps hierarchy.
    pmDocument* GetBitmapsRootNode() { return m_rootBitmapsDocument; }

#if wbUSE_SOURCEEDITOR
    /// Returns the root of the sources hierarchy.
    pmDocument* GetSourcesRootNode() { return m_rootSourcesDocument; }
#endif

#if wbUSE_RESOURCES_FOLDER
    /// Returns the root of the resources hierarchy.
    pmDocument* GetResourcesRootNode() { return m_rootResourcesDocument; }
#endif

    /// Returns the current platform for previewing/editing
    const wxString& GetPlatform() const { return m_platform; }
    void SetPlatform(const wxString& platform) { m_platform = platform; }

    /// Returns the target wxWidgets version
    const wxString& GetTargetVersion() const { return m_targetVersion; }

    /// Sets the target wxWidgets version
    void SetTargetVersion(const wxString& ver) { m_targetVersion = ver; }

    /// Returns the source encoding
    const wxString& GetSourceEncoding() const { return m_sourceEncoding; }

    /// Sets the source encoding
    void SetSourceEncoding(const wxString& encoding) { m_sourceEncoding = encoding; }

    /// Returns the project encoding
    const wxString& GetProjectEncoding() const { return m_projectEncoding; }

    /// Sets the project encoding
    void SetProjectEncoding(const wxString& encoding) { m_projectEncoding = encoding; }

    /// Returns the XRC encoding
    const wxString& GetXRCEncoding() const { return m_xrcEncoding; }

    /// Sets the XRC encoding
    void SetXRCEncoding(const wxString& encoding) { m_xrcEncoding = encoding; }

    /// Note whether we're auto-saving
    void SetAutoSaving(bool autoSaving) { m_autoSaving = autoSaving; }
    bool GetAutoSaving() const { return m_autoSaving; }

    /// The application kind, e.g. standard app or iPhone app.
    /// This determines the palette that is chosen, among other things.
    const wxString& GetAppKind() const { return m_appKind; }
    void SetAppKind(const wxString& appKind) { m_appKind = appKind; }

    // If true, won't translate sizer borders and spacer sizes in Dialog units mode
    bool GetSizerPixelCompatibility() const { return m_sizerPixelCompatibility; }
    void SetSizerPixelCompatibility(bool b) { m_sizerPixelCompatibility = b; }

public:
    /// Constructor.
    wbDialogModuleClientData();
    ~wbDialogModuleClientData() {};

    wxString    m_xrcFilename;
    // bool        m_convertImagesToXPM; // obsolete - now uses m_imageMode
    int         m_imageMode; // see enum above for possible values
    bool        m_inlineImages;

    bool        m_generateCPPForXRC; // obsolete, replaced by m_workingMode
    wbWorkingModeType   m_workingMode;

    bool        m_useHelpForTooltips;
    bool        m_translateStrings;
    bool        m_makeUnicodeStrings; // make source-friendly Unicode strings
    // Put strings in separate include file
    bool        m_extractStrings;
    // Create, or import new dialogs using dialog units
    bool        m_useDialogUnits;
    bool        m_useTwoStepConstruction;
    // Use enums for control ids instead of #defines
    bool        m_useEnums;
    bool        m_generateForXRCEd;
    bool        m_generateVirtualEventHandlers;
    // If true, won't translate sizer borders and spacer sizes in Dialog units mode
    bool        m_sizerPixelCompatibility;

    wxString    m_userName;
    wxString    m_copyright;
    wxString    m_resourcePrefix;
    wxString    m_platform; // e.g. __WXGTK__
    wxString    m_targetVersion;
    wxString    m_appKind; // what kind of app, e.g. standard or iPhone

    // Templates
    wxString    m_cppHeaderComment;
    wxString    m_cppImplementationComment;
    wxString    m_cppSymbolsFileComment;
    wxString    m_cppHeaderPreamble;
    wxString    m_cppImplementationPreamble;
    wxString    m_cppFunctionDeclarationComment;
    wxString    m_cppFunctionImplementationComment;

    // Resource filenames: the files containing misc. resources
    // such as menus
    wxString    m_resourceHeader;
    wxString    m_resourceImplementation;
    wxString    m_resourceClassName;

    // List of filenames for include files to search for identifiers
    wxString    m_externalSymbolFilenames;

    // Application class
    bool        m_generateAppClass;
    wxString    m_appClassName;
    wxString    m_appClassHeader;
    wxString    m_appClassImplementation;

    // Last configuration
    wxString    m_configuration;

    // Encoding for source files
    wxString    m_sourceEncoding;

    // Encoding for XRC files
    wxString    m_xrcEncoding;

    // Encoding for project files
    wxString    m_projectEncoding;

    // Text file type for files in project
    int         m_textFileType;

    // Number of spaces per indent
    int         m_indentSize;

    // Use tabs for indents/tabs in code generation?
    bool        m_useTabs;

    // The whitespace right after the function return type
    wxString    m_whiteSpaceAfterReturnType;

    // Zip filename for resources
    wxString    m_resourceArchive;
    bool        m_useResourceArchive;

    // Filename for generated C++ file
    wxString    m_resourceCPP;
    bool        m_useResourceCPP;

    bool        m_archiveXrcFiles;
    bool        m_archiveImageFiles;
    bool        m_archiveAllImageFiles;

    // Retain relative paths in XRC and zip files (the default)
    bool        m_xrcRetainRelativePaths;

    // Generate <id> tags for each element
    bool        m_xrcGenerateIdTags;

    // Use Name for name instead of Id name
    bool        m_xrcUseNameProperty;

    // Generate XRC per element even when there is no XRC filename
    bool        m_alwaysGenerateXRC;

    // Use "Id name" to generate unique Name in C++ code
    bool        m_useIdNameForName;

    // Are we auto-saving? If so, make sure we don't change focus.
    // This is not persistant.
    bool        m_autoSaving;

    pmDocument* m_rootDialogsDocument;
    pmDocument* m_rootBitmapsDocument;
#if wbUSE_SOURCEEDITOR
    pmDocument* m_rootSourcesDocument;
#endif
#if wbUSE_RESOURCES_FOLDER
    pmDocument* m_rootResourcesDocument;
#endif
};

// String id name to integer usage count
WX_DECLARE_STRING_HASH_MAP(long, wbProxyElementIdNameHashMap);

#if !wxCHECK_VERSION(2, 5, 0)
// Integer id value to integer usage count
WX_DECLARE_HASH_MAP( long, long, wxIntegerHash, wxIntegerEqual, wxLongToLongHashMap);
#endif

/*!
 * The module representing the dialog editing functionality.
 */

class wbDialogModule: public pmModule
{
DECLARE_DYNAMIC_CLASS(wbDialogModule)

public:
    /// Constructor.
    wbDialogModule();

    /// Destructor.
    ~wbDialogModule() {};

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

    /// Called just after the project has been read, e.g. to do
    /// final initialisation such as linking structures.
//    virtual bool ProjectPostLoad(pmProject* project);

    // Called just after a new project object has been created.
    // If this function returns FALSE, the creation is vetoed.
    // This function is called for both new project creation and
    // when a project is opened.
    virtual bool OnProjectCreate(pmProject* project) ;

    // Called just before the project is closed.
    virtual bool OnProjectClosePre(pmProject* project);

    // Called just after the project is closed.
    virtual bool OnProjectClosePost(pmProject* project);

    // Called just before the project is opened. If
    // it returns FALSE, the open is vetoed.
    virtual bool OnProjectOpenPre(pmProject* project, const wxString& filename);

    // Called after the project has been opened, but before
    // it has been displayed.
    virtual bool OnProjectOpenPost(pmProject* project, const wxString& filename) ;

    // Called just before a new project has been created.
    virtual bool OnProjectNewPre(pmProject* project, const wxString& filename) ;

    // Called after the project has been opened and displayed.
    virtual bool OnProjectOpenPostDisplay(pmProject* project, const wxString& filename);

	// Called before the project is saved.
	virtual bool OnProjectSavePre(pmProject* project, const wxString& filename);

    // Called after the project is saved.
    virtual bool OnProjectSavePost(pmProject* project, const wxString& filename) ;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    virtual bool ProjectEnumerateAttributes(pmProject* project, pmVariantArray& attributes) ;

    /// Recognise an attribute read from the index file.
    virtual bool ProjectRecogniseAttribute(pmProject* project, const wxVariant& attribute) ;

    // Allows app to make file writeable, e.g. by using version control. If returns
    // true, no more modules are send OnFileReadOnly
    virtual bool OnFileReadOnly(pmProject* project, const wxString& filename);

// Helpers

    /// Link up the proxy objects, recursively.
    void LinkProxies(pmDocument* doc);

    /// Sets the dialog editor splitter size
    void SetEditorSplitterSize(int sz) { m_editorSplitterSize = sz; }

    /// Gets the dialog editor editor splitter size
    int GetEditorSplitterSize() const { return m_editorSplitterSize; }

    /// Sets the property editor splitter size
    void SetPropertyEditorSplitterSize(int sz) { m_propertyEditorSplitterSize = sz; }

    /// Gets the property editor splitter size
    int GetPropertyEditorSplitterSize() const { return m_propertyEditorSplitterSize; }

    /// Sets the property editor window size
    void SetPropertyEditorWindowSize(int sz) { m_propertyEditorWindowSize = sz; }

    /// Gets the property editor window size
    int GetPropertyEditorWindowSize() const { return m_propertyEditorWindowSize; }

    /// Exports the XRC file for all resources.
    void ExportXRC(pmProject* project, bool prompt);

    /// Returns the dialog module client data for the specified
    // or selected project.
    wbDialogModuleClientData* GetProjectClientData(pmProject* project = NULL);

    /// Add special folders: Help Files and Resources
    bool CreateSpecialDocuments(pmProject* project);

    /// Reset special folders: Help Files and Resources
    bool ResetSpecialDocuments(pmProject* project);

    /// Imports a single image into the project.
    pmImageNoteDocument* ImportImage(const wxString& filename, pmProject* project, bool createImageCopy = true, const wxString& imageRelativePath = wxEmptyString);

    /// Imports arbitrary file into the project (chooses which
    /// to create)
    pmDocument* ImportFile(const wxString& filename, pmProject* project) ;

    /// Adds a single source document; filename must already exist.
    bool AddSourceFile(pmProject* project, const wxString& filename, pmDocument* parentDoc, bool displayDoc, bool ifNotExists = false);

    // Adds a single shortcut document; filename must already exist.
    bool AddShortcutDocument(pmProject* project, const wxString& filename, pmDocument* parentDoc, bool displayDoc, bool ifNotExists = false);

    /// Run Setup Wizard
    void RunSetupWizard(wxWindow* parent);

    /// Is this a makefile?
    bool IsMakefile(const wxString& filename) const;

    /// Create an RC file if not found
    bool CreateDefaultRCFileIfNecessary(pmProject* project, const wxString& rcFilename);

    /// Find the default RC filename
    wxString GetDefaultRCFilename(pmProject* project, const wxString& programName);

    /// Create a new top-level dialog/frame/whatever.
    void NewDialog(int windowType);

    /// Finds the document with the given name (title) under this document
    pmDocument* FindDocument(pmProject* project, const wxString& name, pmDocument* doc);

    /// Finds the document with the given relative filename under this document
    pmDocument* FindDocumentByFilename(pmProject* project, const wxString& filename, pmDocument* doc);

    /// Finds the dialog document associated with Classname[/identifier]
    wbDialogDocument* FindDialogDocument(pmProject* project, const wxString& className,
        const wxString& identifier, pmDocument* doc);

    /// Finds all top-level elements
    void FindTopLevelDocuments(pmProject* project, wxList& docs, pmDocument* doc = NULL);

    /// Finds a suitable document for adding a new element to
    wbDialogDocument* FindSuitableParentDocument();

    /// Creates a proxy for the given id
    wbProxy* CreateProxyForId(int id, wbDialogDocument* doc);

    /// Create a new element
    wbProxy* CreateProxy(int id, wbElementCreationMode creationMode = wbElementCreateAuto, bool takeEditorValues = true);

    /// Show or hide the project outline window
    void ShowProjectOutlineWindow(bool show);

    /// Show or hide the output window
    void ShowOutputWindow(bool show, wbOutputWindowType windowType = wbOutputWindowNone);

    /// Find window id for all dialog documents in current project, 
    wbProxy* FindWindowById(pmProject* project, int id, pmDocument* doc = NULL, wbProxy* exceptThis = NULL);

    /// Find window id name for all dialog documents in current project, 
    wbProxy* FindWindowByIdName(pmProject* project, const wxString& name, pmDocument* doc = NULL);

    /// Find window by class name for all dialog documents in current project, 
    wbProxy* FindWindowByClassName(pmProject* project, const wxString& name, pmDocument* doc = NULL);

    /// Find all the unique identifier names in all elements in the project
    void FindAllIdentifiers(wxArrayString& identifiers, wbProxy* proxy, bool topLevelWindowsOnly = false);

    /// Populate hashmaps for identifier names and values
    void FillIdentifierTables(pmProject* project, pmDocument* doc = NULL);
    void FillIdentifierTables(pmProject* project, wbProxy* proxy);

    /// Clear hashmaps for identifier names and values
    void ClearIdentifierTables();

    /// Add the identifier name
    void AddIdentifierName(const wxString& idName);

    /// Add the identifier value
    void AddIdentifierValue(long idValue);

    /// Check if this id name exists already
    bool IsIdentifierNameTaken(const wxString& candidateIdName, const wxString& existingIdName);

    /// Check if this filename was already taken, returning true if so.
    bool FilenameWasUsed(pmProject* project, const wxString& filename, wbProxy* ignoreThis, wxString& msg, pmDocument* doc = NULL);

    /// Check if this id value exists already
    bool IsIdentifierValueTaken(long candidateIdValue, long existingIdValue);

    /// Get the number of times this value has been used
    int GetIdentifierValueUsageCount(long idValue);

    /// Get the number of times this name has been used
    int GetIdentifierNameUsageCount(const wxString& idName);

    /// Instantiate a comment template and return the result
    wxString InstantiateTemplate(int templateType, wbProxy* proxy, pmProject* project, const wxString& body = wxEmptyString);
    wxString InstantiateTemplate(int templateType, const wxString& headerFilename, const wxString& sourceFilename,
                                             const wxString& symbolsFilename, pmProject* project, const wxString& body = wxEmptyString);

    /// Generate suitable additional comment when not registered
    wxString GenerateIntrusiveCodeComment(int type);

    /// Read external symbols in so we don't redefine existing symbols
    void ReadExternalSymbols(pmProject* project);

    /// Import images
    bool ImportImages(pmDocument* parentDoc);

    /// Make makefile dirty (regenerate on next build)
    void SetMakefileDirty(pmProject* project, wbConfigDataDocument* config, bool dirty, bool setForAllRelatedConfigs = false) ;

    /// Is makefile dirty? (regenerate on next build)
    bool GetMakefileDirty(pmProject* project, wbConfigDataDocument* config) ;

    /// Check for miscellaneous project problems such as no main window,
    /// prompting user. If returns false, cancel the current operation.
    bool CheckForProjectProblems(pmProject* project) ;

    /// Mark the application object dirty if the given proxy is the main
    /// main window and therefore affects the app.
    bool MakeAppDirtyIfNecessary(pmProject* project, wbProxy* windowProxy);

    /// Check if source files need reloading
    bool CheckFilesUpdated(pmDocument* exceptThis = NULL, const wxString& filename = wxEmptyString, bool suppressPromptForThisFile = false);

    /// Check if the project loaded successfully, e.g. contains proxy objects for all elements.
    bool CheckProjectIntegrity(pmProject* project, pmDocument* doc = NULL);

    /// Delete elements that are inconsistent
    bool DeleteInconsistentElements(pmProject* project, pmDocument* doc = NULL);

    /// Gets the application kind for the selected project
    wxString GetApplicationKindForProject(pmProject* project = NULL);

// Resource-related functionality

    /// Generate the full resource CPP file, with specific
    /// reference to proxy (this may go...)
    wxString GenerateResourceCPP(wbProxy* proxy);

    /// Generate the full resource H file, with specific
    /// reference to proxy (this may go...)
    wxString GenerateResourceH(wbProxy* proxy);

    /// Find all the resources (non-window elements) in this project
    void FindAllResources(wxList& list);
    void FindAllResources(wxList& list, pmDocument* parent);

    /// Generate the resource class declaration
    wxString GenerateResourceClassDeclaration(const wxString& resourceClassName);

    /// Get the (full) resource header filename, or a relative path if arg is false
    wxString GetResourceHeaderFilename(bool makeAbsolute = true) ;

    /// Get the (full) resource cpp filename, or a relative path if arg is false
    wxString GetResourceImplementationFilename(bool makeAbsolute = true) ;

    /// Get the (full) XRC filename, or a relative path if arg is false
    wxString GetGlobalXRCFilename(pmProject* project, bool makeAbsolute = true) ;

    /// Get the (full) C++ filename containing XRC resources, or a relative path if arg is false
    wxString GetGlobalXRCGeneratedCPPFilename(pmProject* project, bool makeAbsolute = true) ;

    /// Make relative to the project
    wxString MakeRelativeTo(pmProject* project, const wxString& filename) const;

    /// Generate the symbol include file for resources,
    /// if any (if Extract Strings is on)
    void GenerateSymbolFile(pmProject* project);

    /// Create a zip resource archive if the project settings warrant it.
    /// If force is true, then don't try to guess whether it should be rebuilt.
    bool CreateZipResourceArchive(pmProject* project, bool force = false);

    /// Get all the files that should be in the project, and their archive names
    bool GetZipArchiveFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, pmDocument* doc = NULL);

    /// Get all the images in the project
    bool GetZipArchiveAllImageFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, wbDialogModuleClientData* clientData, pmDocument* doc = NULL);

    /// Get the (full) archive filename, or a relative path if arg is false
    wxString GetZipArchiveFilename(pmProject* project, bool makeAbsolute = true) ;

#if wbUSE_RESOURCES_FOLDER
    bool GetResourceFolderFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, wbDialogModuleClientData* clientData, pmDocument* doc = NULL);
#endif

    /// Create a C++ file containing XRC resources if the project settings warrant it.
    /// If force is true, then don't try to guess whether it should be rebuilt.
    bool CreateCPPFileContainingXRC(pmProject* project, bool force = false);

    /// Get all the XRC files in the project, for input to generation of C++ files
    bool GetXRCFiles(pmProject* project, wxArrayString& filenames, pmDocument* doc = NULL);

// App-related functionality
#if 0
    /// Get the (full) app header filename
    // PROBABLY OBSOLETE
    wxString GetAppHeaderFilename() ;

    /// Get the (full) app cpp filename
    // PROBABLY OBSOLETE
    wxString GetAppImplementationFilename() ;
#endif

    /// Construct a filename given a class name    
    wxString GetFilenameForClassName(const wxString& className, const wxString& extension);

    /// Suggest some names for the application class
    void GetSuggestedAppObjectNames(const wxString& projectName, wxString& appClassName, wxString& appCPPName, wxString& appHName);

    /// Find the app proxy for this project, if it exists
    wbAppProxy* FindAppProxy(pmProject* project);

    /// Find the main window by looking at the app proxy
    wbWindowProxy* FindMainWindow(pmProject* project);

// Help system functionality

    /// Invoke the appropriate framework help for the currently edited element
    bool InvokeClassHelp();

    /// Get the currently selected wxSTC window, if any
    wbCodeEditorCtrl* GetSelectedCodeEditorCtrl();

    /// Get the selected text in the currently selected wxSTC window, if any
    wxString GetSelectedCodeEditorText();

// Compiler configuration functionality

#if wbUSE_CONFIGURATION
    /// Find the root configuration document, if any
    pmDocument* FindRootConfigurationDocument(pmProject* project);

    /// Add initial configurations if there are no existing configurations
    void AddInitialConfigurations(pmProject* project);

    /// Find configuration for name
    pmDocument* FindConfiguration(pmProject* project, const wxString& name);

    /// Get list of all configurations
    bool GetConfigurations(pmProject* project, wxList& configs);

    /// Get list of all configurations for the given compiler, that are pertinent to the given
    /// makefile.
    bool GetConfigurations(pmProject* project, wxList& configs, const wxString& compilerName, bool enabledOnly = false, const wxString& makefile = wxEmptyString, wbConfigDataTemplate* templ = NULL);

    /// Get list of all supported compilers
    bool GetCompilers(wxArrayString& compilers);

    /// Finds all C++ files to include in project
    bool GetCPPFiles(pmProject* project, wxList& cppDocuments, pmDocument* doc = NULL);

    /// Finds all C++ header files to include in project
    bool GetHeaderFiles(pmProject* project, wxList& headerDocuments, pmDocument* doc = NULL);

    /// Gets the files that don't have a corresponding document object, such
    /// as the resources file
    bool GetExtraSourceFiles(pmProject* project, wxArrayString& sourceFiles, bool fullPath = true);

    /// Get current configuration for selected project
    wbConfigDataDocument* GetSelectedConfiguration(pmProject* project = NULL);

    /// Get current configuration name for selected project
    wxString GetSelectedConfigurationName(pmProject* project);

    /// Update the configuration selector drop-down list on the toolbar
    void UpdateConfigSelector(pmProject* project = NULL);

    /// Sets the current configuration and causes it to be reflected on the
    /// toolbar
    void SetConfiguration(pmProject* project, const wxString& configName);

    /// Check/prompt for compiler path for this compiler, returning false
    /// if it didn't check out.
    bool CheckCompilerPath(const wxString& compilerName, wbConfigDataDocument* doc);

    /// Generate the makefile for the selected project and configuration
    bool GenerateMakefile();

    /// Save project file if necessary (selected configuration is a project, not just a makefile)
    bool SaveProjectFilesIfNecessary(pmProject* currentProject);

    /// Generate the makefile for the given project and configuration
    bool GenerateMakefile(pmProject* currentProject, wbConfigDataDocument* doc, wxList& configs);

    /// Generate all makefiles for the current project
    bool GenerateAllMakefiles(pmProject* currentProject);

    /// Build the project
    bool BuildProject(bool cleanFirst = false);

    /// Run the project
    bool RunProject(bool buildFirst = false);

    /// Build and run the project
    bool BuildAndRunProject();

    /// Clean the project
    bool CleanProject();

    /// Build and/or clean the framework
    bool BuildFramework(bool doBuild = true, bool doClean = false);

    /// Debug the current project
    bool DebugProject();

    /// Invoke external debugger
    bool InvokeExternalDebugger(wbConfigDataTemplate* templ, wbConfigDataDocument* doc);

    /// Stop the current process
    bool StopProcess();

    /// Count errors and warnings
    bool CountErrorsAndWarnings(const wxArrayString& lines, int& errors, int& warnings, pmProject* project, const wxString& buildConfig);

    /// Go to the source line indicated by the current error/warning
    bool GotoSourceLine(const wxString& line, pmProject* project, const wxString& buildConfig);

    /// Show the given source file
    bool ShowSourceFile(pmProject* project, const wxString& sourceFile, int lineNo, int col);
    bool ShowSourceFile(wbDialogDocument* doc, const wxString& filename, int lineNo, int col);

    /// Save all unsaved files in the project
    bool SaveAllSourceFiles(pmProject* project);

    /// Save this document and its children
    bool SaveDocumentSourceFiles(pmDocument* doc);
#endif

    /// Regenerate the C++, XRC and makefiles
    void Regenerate(int flags);

    /// Returns the 'current' pane's name as used in wxSwitcherDialog
    wxString GetCurrentPaneName();

    /// Returns the file type for the given project (raw, unresolved)
    wbTextFileType GetTextFileType(pmProject* project);

    wbDialogView* GetProxyView(wbDialogDocument* doc);

    static wbDialogModuleClientData* GetClientData(pmProject* project);

// Event handlers

    /// This will replace most of the other individual functions eventually
    void OnNewControl(wxCommandEvent& event);

    void OnNewCustomControl(wxCommandEvent& event);

    /// Invoke the data exchange setup wizard
    void OnDataExchangeTask(wxCommandEvent& event);
    void OnUpdateDataExchangeTask(wxUpdateUIEvent& event);
    wxString DoDataExchangeTask(wbProxy* proxy, const wxString dataClassName, bool updateProperties);

    void OnNewWizard(wxCommandEvent& event);

    void OnNewApp(wxCommandEvent& event);
    void OnUpdateNewApp(wxUpdateUIEvent& event);

    void OnClassHelp(wxCommandEvent& event);
    void OnUpdateClassHelp(wxUpdateUIEvent& event);

    /// Toggle for describe element/describe property
    void OnDescribeElement(wxCommandEvent& event);
    void OnUpdateDescribeElement(wxUpdateUIEvent& event);

    void OnRefreshLayout(wxCommandEvent& event);
    void OnUpdateRefreshLayout(wxUpdateUIEvent& event);

    void OnRegenerateAll(wxCommandEvent& event);
    void OnUpdateRegenerateAll(wxUpdateUIEvent& event);

    void OnAddSourceFiles(wxCommandEvent& event);
    void OnUpdateAddSourceFiles(wxUpdateUIEvent& event);

    void OnAddResourceFiles(wxCommandEvent& event);
    void OnUpdateAddResourceFiles(wxUpdateUIEvent& event);

    void OnSortItems(wxCommandEvent& event);

    void OnAddImageFiles(wxCommandEvent& event);
    void OnUpdateAddImageFiles(wxUpdateUIEvent& event);

    void OnAddElement(wxCommandEvent& event);
    void OnUpdateAddElement(wxUpdateUIEvent& event);

    void OnReplaceElement(wxCommandEvent& event);
    void OnUpdateReplaceElement(wxUpdateUIEvent& event);

#if wbUSE_LARGE_TOOLBAR_BUTTONS
    /// New element toolbar button
    void OnNewElement(wxCommandEvent& event);
    void OnUpdateNewElement(wxUpdateUIEvent& event);
#endif

    void OnRestoreDefaultPerspective(wxCommandEvent& event);

    void OnCheckForUpdates(wxCommandEvent& event);
    void OnSupport(wxCommandEvent& event);

#if wbUSE_FRAME_EDITOR
    void OnNewMenuBar(wxCommandEvent& event);
    void OnNewMenu(wxCommandEvent& event);
    void OnNewMenuItem(wxCommandEvent& event);
    void OnNewSubmenu(wxCommandEvent& event);
    void OnNewMenuSeparator(wxCommandEvent& event);
   
    void OnUpdateNewMenuBar(wxUpdateUIEvent& event);
    void OnUpdateNewMenu(wxUpdateUIEvent& event);
    void OnUpdateNewMenuItem(wxUpdateUIEvent& event);
    void OnUpdateNewSubmenu(wxUpdateUIEvent& event);
    void OnUpdateNewMenuSeparator(wxUpdateUIEvent& event);
#endif
    
#if wbUSE_TOOLBAR
    void OnNewToolBar(wxCommandEvent& event);
    void OnNewToolButton(wxCommandEvent& event);
    void OnNewChoiceTool(wxCommandEvent& event);
    void OnNewComboBoxTool(wxCommandEvent& event);
    void OnNewTextCtrlTool(wxCommandEvent& event);
    void OnNewSpinCtrlTool(wxCommandEvent& event);
    void OnNewToolSeparator(wxCommandEvent& event);
   
    void OnUpdateNewToolBar(wxUpdateUIEvent& event);
    void OnUpdateNewTool(wxUpdateUIEvent& event);
#endif

#if wbUSE_AUI_TOOLBAR
    void OnNewAuiToolBar(wxCommandEvent& event);
    void OnUpdateNewAuiToolBar(wxUpdateUIEvent& event);
#endif

#if wbUSE_STATUSBAR
    void OnNewStatusBar(wxCommandEvent& event);   
    void OnUpdateNewStatusBar(wxUpdateUIEvent& event);
#endif
#if wbUSE_STDDIALOGBUTTONSIZER
    void OnNewStdDialogButtonSizer(wxCommandEvent& event);   
    void OnUpdateNewStdDialogButtonSizer(wxUpdateUIEvent& event);
#endif
#if wbUSE_PROPERTYSHEETDIALOG
    void OnNewPropertySheetDialog(wxCommandEvent& event);   
    void OnUpdateNewPropertySheetDialog(wxUpdateUIEvent& event);
#endif
#if wbUSE_MEDIACTRL
    void OnNewMediaCtrl(wxCommandEvent& event);   
    void OnUpdateNewMediaCtrl(wxUpdateUIEvent& event);
#endif
    
    void OnNewBoxSizerVertical(wxCommandEvent& event);
    void OnNewBoxSizerHorizontal(wxCommandEvent& event);
    void OnNewStaticBoxSizerVertical(wxCommandEvent& event);
    void OnNewStaticBoxSizerHorizontal(wxCommandEvent& event);
    void OnNewGridSizer(wxCommandEvent& event);
    void OnNewFlexGridSizer(wxCommandEvent& event);
    void OnNewSpacer(wxCommandEvent& event);
    void OnNewGridBagSizer(wxCommandEvent& event);

    void OnDeleteElement(wxCommandEvent& event);
    void OnNewDocument(wxCommandEvent& event);
    void OnUpdateNewDocument(wxUpdateUIEvent& event);
    void OnNewTextNote(wxCommandEvent& event);
    void OnNewDialog(wxCommandEvent& event);
    void OnNewTopLevelPanel(wxCommandEvent& event);
    void OnNewFrame(wxCommandEvent& event);
    void OnNewStandaloneMenu(wxCommandEvent& event);
    void OnNewStandaloneMenuBar(wxCommandEvent& event);

    void OnNewFolder(wxCommandEvent& event);
    void OnNewBitmap(wxCommandEvent& event);
//    void OnPasteNewNote(wxCommandEvent& event);

    void OnUpdateDisable(wxUpdateUIEvent& event);
    void OnUpdateNewControl(wxUpdateUIEvent& event);
    void OnUpdateNewSizer(wxUpdateUIEvent& event);
    void OnUpdateDeleteElement(wxUpdateUIEvent& event);
    void OnUpdateNewTextNote(wxUpdateUIEvent& event);
    void OnUpdateNewFolder(wxUpdateUIEvent& event);
    void OnUpdateNewDialog(wxUpdateUIEvent& event);
    void OnUpdateNewFrame(wxUpdateUIEvent& event);
    void OnUpdateNewWizard(wxUpdateUIEvent& event);
    void OnUpdateNewBitmap(wxUpdateUIEvent& event);
    void OnUpdateNewStandaloneMenu(wxUpdateUIEvent& event);
    void OnUpdateNewStandaloneMenuBar(wxUpdateUIEvent& event);
    void OnUpdatePasteNewNote(wxUpdateUIEvent& event);

    void OnAlignLeft(wxCommandEvent& event);
    void OnAlignRight(wxCommandEvent& event);
    void OnAlignCentreHorizontally(wxCommandEvent& event);
    void OnAlignStretchHorizontally(wxCommandEvent& event);
    void OnAlignTop(wxCommandEvent& event);
    void OnAlignBottom(wxCommandEvent& event);
    void OnAlignCentreVertically(wxCommandEvent& event);
    void OnAlignStretchVertically(wxCommandEvent& event);
    void OnStretchFactor(wxCommandEvent& event);

    void OnUpdateAlignLeft(wxUpdateUIEvent& event);
    void OnUpdateAlignRight(wxUpdateUIEvent& event);
    void OnUpdateAlignCentreHorizontally(wxUpdateUIEvent& event);
    void OnUpdateAlignStretchHorizontally(wxUpdateUIEvent& event);
    void OnUpdateAlignTop(wxUpdateUIEvent& event);
    void OnUpdateAlignBottom(wxUpdateUIEvent& event);
    void OnUpdateAlignCentreVertically(wxUpdateUIEvent& event);
    void OnUpdateAlignStretchVertically(wxUpdateUIEvent& event);
    void OnUpdateStretchFactor(wxUpdateUIEvent& event);

    void OnBorderLeft(wxCommandEvent& event);
    void OnBorderRight(wxCommandEvent& event);
    void OnBorderTop(wxCommandEvent& event);
    void OnBorderBottom(wxCommandEvent& event);

    void OnUpdateBorderLeft(wxUpdateUIEvent& event);
    void OnUpdateBorderRight(wxUpdateUIEvent& event);
    void OnUpdateBorderTop(wxUpdateUIEvent& event);
    void OnUpdateBorderBottom(wxUpdateUIEvent& event);

    void OnTestDialog(wxCommandEvent& event);
    void OnTestResizeableDialog(wxCommandEvent& event);
    void OnUpdateTestDialog(wxUpdateUIEvent& event);

    void OnOpenXRC(wxCommandEvent& event);
    void OnExportXRC(wxCommandEvent& event);
    void OnExportXRCNoPrompt(wxCommandEvent& event);
    void OnImportXRC(wxCommandEvent& event);
    void OnImportRC(wxCommandEvent& event);
    void OnTestXRC(wxCommandEvent& event);

    void OnUpdateOpenXRC(wxUpdateUIEvent& event);
    void OnUpdateExportXRC(wxUpdateUIEvent& event);
    void OnUpdateImportXRC(wxUpdateUIEvent& event);
    void OnUpdateImportRC(wxUpdateUIEvent& event);
    void OnUpdateTestXRC(wxUpdateUIEvent& event);

    void OnProperties(wxCommandEvent& event);
    void OnUpdateProperties(wxUpdateUIEvent& event);

    void OnImportImages(wxCommandEvent& event);
    void OnUpdateImportImages(wxUpdateUIEvent& event);

    void OnPasteNewImage(wxCommandEvent& event);
    void OnUpdatePasteNewImage(wxUpdateUIEvent& event);

    void OnShowDialogEditor(wxCommandEvent& event);
    void OnShowCodeEditorH(wxCommandEvent& event);
    void OnShowCodeEditorCPP(wxCommandEvent& event);
    void OnShowCodeEditorXRC(wxCommandEvent& event);

    void OnUpdateIfDialogDocSelected(wxUpdateUIEvent& event);

    void OnShowDescriptionWindow(wxCommandEvent& event);
    void OnUpdateShowDescriptionWindow(wxUpdateUIEvent& event);

    void OnShowProjectOutlineWindow(wxCommandEvent& event);
    void OnUpdateShowProjectOutlineWindow(wxUpdateUIEvent& event);

    void OnShowSizers(wxCommandEvent& event);
    void OnUpdateShowSizers(wxUpdateUIEvent& event);

    void OnShowOutputWindow(wxCommandEvent& event);
    void OnUpdateShowOutputWindow(wxUpdateUIEvent& event);

    void OnChangePlatform(wxCommandEvent& event);
    void OnUpdateChangePlatform(wxUpdateUIEvent& event);

#if wbUSE_CONFIGURATION
    void OnChangeConfiguration(wxCommandEvent& event);
    void OnUpdateChangeConfiguration(wxUpdateUIEvent& event);

    void OnShowConfigurations(wxCommandEvent& event);
    void OnUpdateShowConfigurations(wxUpdateUIEvent& event);

    void OnGenerateMakefile(wxCommandEvent& event);
    void OnUpdateGenerateMakefile(wxUpdateUIEvent& event);

    void OnBuildProject(wxCommandEvent& event);
    void OnUpdateBuildProject(wxUpdateUIEvent& event);

    void OnRebuildProject(wxCommandEvent& event);
    void OnUpdateRebuildProject(wxUpdateUIEvent& event);

    void OnRunProject(wxCommandEvent& event);
    void OnUpdateRunProject(wxUpdateUIEvent& event);

    void OnBuildAndRunProject(wxCommandEvent& event);
    void OnUpdateBuildAndRunProject(wxUpdateUIEvent& event);

    void OnCleanProject(wxCommandEvent& event);
    void OnUpdateCleanProject(wxUpdateUIEvent& event);

    void OnBuildFramework(wxCommandEvent& event);
    void OnUpdateBuildFramework(wxUpdateUIEvent& event);

    void OnCleanFramework(wxCommandEvent& event);
    void OnUpdateCleanFramework(wxUpdateUIEvent& event);

    void OnDebugProject(wxCommandEvent& event);
    void OnUpdateDebugProject(wxUpdateUIEvent& event);

    void OnStopProcess(wxCommandEvent& event);
    void OnUpdateStopProcess(wxUpdateUIEvent& event);

    void OnShowSourceFile(wxCommandEvent& event);
    void OnUpdateShowSourceFile(wxUpdateUIEvent& event);
#endif

    void OnSetupWizard(wxCommandEvent& event);

    void OnShowSwitcher(wxCommandEvent& event);

    void OnAnalyze(wxCommandEvent& event);
    void OnUpdateAnalyze(wxUpdateUIEvent& event);

    void OnInsertFunction(wxCommandEvent& event);
    void OnUpdateInsertFunction(wxUpdateUIEvent& event);

#if wbUSE_CUSTOM_COMMANDS
    void OnContextCustomCommand(wxCommandEvent& event);
    void OnToolsCustomCommand(wxCommandEvent& event);
    void OnEditCustomCommands(wxCommandEvent& event);
#endif

DECLARE_EVENT_TABLE()

protected:
    int m_editorSplitterSize;
    int m_propertyEditorSplitterSize;
    int m_propertyEditorWindowSize;

    /// Hash maps of elements to speed up identifier search
    static wbProxyElementIdNameHashMap  sm_elementIdNameHashMap;
    static wxLongToLongHashMap          sm_elementIdValueHashMap;

    /// Last updated project, so we know when the project changed.
    pmProject* m_lastProjectForConfig;

    /// New element menu
    wxMenu* m_newElementMenu;
};

#define wbID_NEW_BUTTON                     1300
#define wbID_NEW_BITMAP_BUTTON              1301
#define wbID_NEW_COMBOBOX                   1302
#define wbID_NEW_CHOICE                     1303
#define wbID_NEW_LISTBOX                    1304
#define wbID_NEW_LISTCTRL                   1305
#define wbID_NEW_TREECTRL                   1306
#define wbID_NEW_SPINBUTTON                 1307
#define wbID_NEW_SPINCTRL                   1308
#define wbID_NEW_NOTEBOOK                   1309
#define wbID_NEW_TEXTCTRL_SINGLE            1310
#define wbID_NEW_TEXTCTRL_MULTIPLE          1311
#define wbID_NEW_STATIC_TEXT                1312
#define wbID_NEW_STATIC_BITMAP              1313
#define wbID_NEW_STATIC_BOX                 1314
#define wbID_NEW_STATIC_LINE_HORIZ          1315
#define wbID_NEW_STATIC_LINE_VERT           1316
#define wbID_NEW_RADIOBUTTON                1317
#define wbID_NEW_RADIOBOX                   1318
#define wbID_NEW_CHECKBOX                   1319
#define wbID_NEW_GAUGE                      1320
#define wbID_NEW_SLIDER                     1321
#define wbID_NEW_PANEL                      1322
#define wbID_NEW_GRID                       1323
#define wbID_NEW_SCROLLED_WINDOW            1324
#define wbID_NEW_SPLITTER_WINDOW            1325
#define wbID_NEW_SPACER                     1326
#define wbID_NEW_FOREIGN                    1327
#define wbID_NEW_CHECKLISTBOX               1328
#define wbID_NEW_CONTEXT_HELP_BUTTON        1329
#define wbID_NEW_HTML_WINDOW                1330
#define wbID_NEW_SCROLLBAR                  1331
#define wbID_NEW_DIRCTRL                    1332
#define wbID_NEW_CALENDARCTRL               1333
#define wbID_NEW_WIZARD                     1334
#define wbID_NEW_WIZARD_PAGE                1335
#define wbID_NEW_FRAME                      1336
#define wbID_NEW_TOGGLEBUTTON               1337
#define wbID_NEW_STANDALONE_MENU            1338
#define wbID_NEW_STANDALONE_MENUBAR         1339
#define wbID_NEW_APP                        1340
#define wbID_NEW_SASH_WINDOW                1341
#define wbID_NEW_DATEPICKERCTRL             1342
#define wbID_NEW_LISTBOOK                   1343
#define wbID_NEW_MEDIACTRL                  1344
#define wbID_NEW_PROPERTYSHEETDIALOG        1345
#define wbID_NEW_STDDIALOGBUTTONSIZER       1346
#define wbID_NEW_SASH_LAYOUT_WINDOW         1347
#define wbID_NEW_CHOICEBOOK                 1348
#define wbID_NEW_TREEBOOK					1349
#define wbID_NEW_GLCANVAS                   1350
#define wbID_NEW_AUINOTEBOOK                1351
#define wbID_NEW_TOP_LEVEL_CLASS            1352

#define wbID_NEW_COLOURPICKERCTRL           1700
#define wbID_NEW_FONTPICKERCTRL             1701
#define wbID_NEW_FILEPICKERCTRL             1702
#define wbID_NEW_DIRPICKERCTRL              1703
#define wbID_NEW_RICHTEXTCTRL               1704
#define wbID_NEW_TOOLBOOK                   1705
#define wbID_NEW_HTMLLISTBOX                1706
#define wbID_NEW_SIMPLEHTMLLISTBOX          1707
#define wbID_NEW_ANIMATIONCTRL              1708
#define wbID_NEW_COLLAPSIBLEPANE            1709
#define wbID_NEW_COMBOCTRL                  1710
#define wbID_NEW_OWNERDRAWNCOMBOBOX         1711
#define wbID_NEW_BITMAPCOMBOBOX             1712
#define wbID_NEW_HYPERLINKCTRL              1713
#define wbID_NEW_VLISTBOX                   1714
#define wbID_NEW_VSCROLLEDWINDOW            1715
#define wbID_NEW_STYLEDTEXTCTRL             1716
#define wbID_NEW_HTMLHELPWINDOW             1717
#define wbID_NEW_SEARCHCTRL                 1718

#define wbID_NEW_SIZER_BOX_HORIZ            1359
#define wbID_NEW_SIZER_BOX_VERT             1360
#define wbID_NEW_SIZER_STATICBOX_HORIZ      1361
#define wbID_NEW_SIZER_STATICBOX_VERT       1362
#define wbID_NEW_SIZER_GRID                 1363
#define wbID_NEW_SIZER_FLEX                 1364
#define wbID_NEW_SIZER_NOTEBOOK             1365
#define wbID_NEW_SIZER_GRID_BAG             1366

#define wbID_TEST_DIALOG                    1370
#define wbID_TEST_RESIZEABLE_DIALOG         1371
#define wbID_TEST_XRC                       1372

#define wbID_NEW_CONTROL                    1375
#define wbID_NEW_SIZER                      1376
#define wbID_NEW_STATIC                     1377
#define wbID_NEW_WINDOW                     1378
#define wbID_NEW_CUSTOM_CONTROL             1379
#define wbID_NEW_PICKER                     1380
#define wbID_NEW_BOOK                       1381
#define wbID_NEW_ADVANCED                   1382
#define wbID_NEW_BUTTON_ELEMENT             1393
#define wbID_NEW_FIELD_ELEMENT              1394
#define wbID_NEW_LIST_ELEMENT               1395
#define wbID_NEW_RANGE_ELEMENT              1396

// Tasks

#define wbID_TASK_DATA_EXCHANGE             1650
#define wbID_TASK_ANALYZE                   1651
#define wbID_TASK_INSERT_FUNCTION           1652

#define wbID_NEW_CUSTOM_CONTROL_START       2000
#define wbID_NEW_CUSTOM_CONTROL_END         2200

#define wbID_DELETE_ELEMENT                 1750

#define wbID_DOC_NEW_NOTE_TEXT              1383
#define wbID_DOC_NEW_IMAGE                  1384
#define wbID_DOC_NEW_NOTE_URL               1385
#define wbID_DOC_NEW_NOTE_FOLDER            1386
#define wbID_DOC_NEW_DIALOG                 1387
#define wbID_PASTE_NO_ID_CHANGE             1388
#define wbID_REFRESH_LAYOUT                 1389
#define wbID_DOC_NEW_PANEL                  1390

#define wbID_REGENERATE_ALL                 1391

#define wbID_RESTORE_DEFAULT_PERSPECTIVE    1392

#define wbID_SHOW_SWITCHER_DIALOG           1399

// Toolbar alignment ids
#define wbID_ALIGN_LEFT                     1400
#define wbID_ALIGN_RIGHT                    1401
#define wbID_ALIGN_TOP                      1402
#define wbID_ALIGN_BOTTOM                   1403
#define wbID_ALIGN_CENTRE_VERT              1404
#define wbID_ALIGN_CENTRE_HORIZ             1405
#define wbID_ALIGN_STRETCH_VERT             1406
#define wbID_ALIGN_STRETCH_HORIZ            1407
#define wbID_BORDER_LEFT                    1408
#define wbID_BORDER_RIGHT                   1409
#define wbID_BORDER_TOP                     1410
#define wbID_BORDER_BOTTOM                  1411
#define wbID_STRETCH_FACTOR                 1412

#define wbID_INSERT_CONTROL                 1440
#define wbID_INSERT_STATIC_CONTROL          1441
#define wbID_INSERT_SIZER                   1442
#define wbID_INSERT_WINDOW                  1443
#define wbID_INSERT_MENUBAR_ELEMENT         1444
#define wbID_INSERT_TOOLBAR_ELEMENT         1445
#define wbID_INSERT_CUSTOM_CONTROL          1446
#define wbID_INSERT_PICKER                  1504
#define wbID_INSERT_BOOK                    1505
#define wbID_INSERT_ADVANCED                1506
#define wbID_INSERT_AUITOOLBAR_ELEMENT      1507

#define wbID_PLATFORM_SELECTOR              1447
#define wbID_CONFIG_SELECTOR                1448

#define wbID_CHECK_FOR_UPDATES              1449
#define wbID_SUPPORT                        1450

#define wbID_OPEN_XRC                       1251
#define wbID_EXPORT_XRC                     1252
#define wbID_IMPORT_XRC                     1253
#define wbID_EXPORT_XRC_NO_PROMPT           1254
#define wbID_DOC_PROPERTIES                 1255
#define wbID_IMPORT_BITMAPS                 1256
#define wbID_PASTE_IMAGE                    1257
#define wbID_IMPORT_RC                      1258
#define wbID_NEW_ELEMENT                    1259

#define wbID_ADD_SOURCE_FILES               1260
#define wbID_ADD_IMAGE_FILES                1261
#define wbID_ADD_ELEMENT                    1262
#define wbID_REPLACE_ELEMENT                1263
#define wbID_ADD_RESOURCE_FILES             1264

#define wbID_REGISTER                       1500
#define wbID_VISIT_WEBSITE                  1501
#define wbID_CHOOSE_EDITION                 1502
#define wbID_DESCRIBE_EDITIONS              1503

#define wbID_SHOW_DIALOG_EDITOR             1510
#define wbID_SHOW_CODE_EDITOR_H             1511
#define wbID_SHOW_CODE_EDITOR_CPP           1512
#define wbID_SHOW_CODE_EDITOR_XRC           1513
#define wbID_SHOW_DESCRIPTION_WINDOW        1514
#define wbID_SHOW_PROJECT_OUTLINE           1515
#define wbID_SHOW_OUTPUT_WINDOW             1516
#define wbID_SHOW_SIZERS                    1517

#define wbID_DIALOG_EDITOR_SPLITTER         1800
#define wbID_PROPERTY_EDITOR_SPLITTER       1801

#define wbID_DESCRIBE_ELEMENT               1802

#define wbID_SHOW_FULLSCREEN                1803
#define wbID_TOGGLE_STATUSBAR               1804
#define wbID_TOGGLE_TOOLBAR                 1805
#define wbID_CUSTOMIZE_TOOLBARS             1806

// Context menu command to sort children of current folder
#define wbID_SORT_ITEMS                     1807

// Build menu
#define wbID_CREATE_MAKEFILE                1850
#define wbID_BUILD_PROJECT                  1851
#define wbID_REBUILD_PROJECT                1852
#define wbID_CLEAN_PROJECT                  1853
#define wbID_SHOW_CONFIGURATIONS            1854
#define wbID_RUN_PROJECT                    1855

#define wbID_BUILD_FRAMEWORK                1856
#define wbID_CLEAN_FRAMEWORK                1857
#define wbID_STOP_PROCESS                   1858
#define wbID_GOTO_SOURCE_LINE               1859
#define wbID_BUILD_AND_RUN_PROJECT          1860

#define wbID_DEBUG_PROJECT                  1861

#define wbROOT_DIALOGS_NAME wxT("Windows")
#define wbROOT_BITMAPS_NAME wxT("Images")
#define wbROOT_SOURCES_NAME wxT("Sources")
#define wbROOT_RESOURCES_NAME wxT("Resources")

#define wbID_GETTING_STARTED_WIZARD         1862

// Menubars, toolbars, statusbars

#define wbID_NEW_TOOLBAR                    1600
#define wbID_NEW_MENUBAR                    1601
#define wbID_NEW_STATUSBAR                  1602
#define wbID_NEW_AUI_TOOLBAR                1603

#define wbID_NEW_TOOL_BUTTON                1610
//#define wbID_NEW_TOOL_TOGGLEBUTTON          1611
#define wbID_NEW_TOOL_SEPARATOR             1612
#define wbID_NEW_TOOL_CHOICE                1613
#define wbID_NEW_TOOL_COMBOBOX              1614
#define wbID_NEW_TOOL_TEXTCTRL              1615
#define wbID_NEW_TOOL_SPINCTRL              1616
#define wbID_NEW_TOOL_MENU                  1617

#define wbID_NEW_MENU                       1620
#define wbID_NEW_MENU_ITEM                  1621
#define wbID_NEW_SUBMENU                    1622
#define wbID_NEW_MENU_SEPARATOR             1623
#define wbID_NEW_MENU_MENU                  1624

#define wbID_NEW_STATUS_FIELD               1630
#define wbID_NEW_STATUS_MENU                1631

#define wbID_CLASS_HELP                     1640

// Context menu commands for items
#define wbID_CONTEXT_MENU_COPY              1550
#define wbID_CONTEXT_MENU_PASTE             1551
#define wbID_CONTEXT_MENU_CUT               1552
#define wbID_CONTEXT_MENU_DELETE            1553
#define wbID_CONTEXT_MENU_MOVE              1554
#define wbID_CONTEXT_MENU_SPAN_X_INC        1555
#define wbID_CONTEXT_MENU_SPAN_X_DEC        1556
#define wbID_CONTEXT_MENU_SPAN_Y_INC        1557
#define wbID_CONTEXT_MENU_SPAN_Y_DEC        1558
#define wbID_CONTEXT_MENU_INSERT_COLUMN     1559
#define wbID_CONTEXT_MENU_INSERT_ROW        1560
#define wbID_CONTEXT_MENU_DELETE_COLUMN     1561
#define wbID_CONTEXT_MENU_DELETE_ROW        1562
#define wbID_CONTEXT_MENU_INSERT_ELEMENT    1563

#define wbID_CONTEXT_MENU_INSERT_CELL_IN_ROW 1564
#define wbID_CONTEXT_MENU_INSERT_CELL_IN_COL 1565
#define wbID_CONTEXT_MENU_DELETE_CELL_IN_ROW 1566
#define wbID_CONTEXT_MENU_DELETE_CELL_IN_COL 1567

#define wbID_CONTEXT_MENU_INSERT_SUBMENU    1568
#define wbID_CONTEXT_MENU_DELETE_SUBMENU    1569

#define wbID_INSERT_SNIPPET                 1570

#define wbID_CONTENT_MENU_CUSTOM_FIRST      1900
#define wbID_CONTENT_MENU_CUSTOM_LAST       1950

#define wbID_TOOLS_MENU_CUSTOM_FIRST        1951
#define wbID_TOOLS_MENU_CUSTOM_LAST         1998
#define wbID_EDIT_CUSTOM_COMMANDS           1999

#define ID_TOOL_PALETTE_CONTEXT_MENU_ADD            1760
#define ID_TOOL_PALETTE_CONTEXT_MENU_ADD_BEFORE     1761
#define ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AFTER      1762
#define ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AS_CHILD   1764
#define ID_TOOL_PALETTE_CONTEXT_MENU_DESCRIBE       1765

// iPhone IDs

#define wbID_NEW_IPHONE_BUTTON                     1810
#define wbID_NEW_IPHONE_BITMAP_BUTTON              1811
#define wbID_NEW_IPHONE_COMBOBOX                   1812
#define wbID_NEW_IPHONE_CHOICE                     1813
#define wbID_NEW_IPHONE_LISTBOX                    1814
#define wbID_NEW_IPHONE_LISTCTRL                   1815
#define wbID_NEW_IPHONE_TREECTRL                   1816
#define wbID_NEW_IPHONE_SPINBUTTON                 1817
#define wbID_NEW_IPHONE_SPINCTRL                   1818
#define wbID_NEW_IPHONE_NOTEBOOK                   1819
#define wbID_NEW_IPHONE_TEXTCTRL_SINGLE            1820
#define wbID_NEW_IPHONE_TEXTCTRL_MULTIPLE          1821
#define wbID_NEW_IPHONE_STATIC_TEXT                1822
#define wbID_NEW_IPHONE_STATIC_BITMAP              1823
#define wbID_NEW_IPHONE_STATIC_BOX                 1824
#define wbID_NEW_IPHONE_STATIC_LINE_HORIZ          1825
#define wbID_NEW_IPHONE_STATIC_LINE_VERT           1826
#define wbID_NEW_IPHONE_CHECKBOX                   1827
#define wbID_NEW_IPHONE_GAUGE                      1828
#define wbID_NEW_IPHONE_SLIDER                     1829
#define wbID_NEW_IPHONE_PANEL                      1830
#define wbID_NEW_IPHONE_SCROLLED_WINDOW            1831
#define wbID_NEW_IPHONE_SPLITTER_WINDOW            1832
#define wbID_NEW_IPHONE_CHECKLISTBOX               1833
#define wbID_NEW_IPHONE_SCROLLBAR                  1834
#define wbID_NEW_IPHONE_FRAME                      1835
#define wbID_NEW_IPHONE_TOGGLEBUTTON               1836
#define wbID_NEW_IPHONE_APP                        1837

#endif
  // _WBMODULE_H_

