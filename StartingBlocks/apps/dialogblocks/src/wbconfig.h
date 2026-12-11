/////////////////////////////////////////////////////////////////////////////
// Name:        wbconfig.h
// Purpose:     Configuration for generating makefiles, etc.
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-17
// RCS-ID:      $Id: wbconfig.h,v 1.17 2007/09/05 18:29:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_CONFIG_H_
#define _WB_CONFIG_H_

#include "guide/pmdocview.h"
#include "guide/pmroot.h"
#include "propertyeditor/propertyeditor.h"

#define wbCONFIG_PROPERTIES_DEBUG       1
#define wbCONFIG_PROPERTIES_RELEASE     2

// Version format
#define wbVERSION_FORMAT_XY         1
#define wbVERSION_FORMAT_X_DOT_Y    2
#define wbVERSION_FORMAT_XYZ        3

/*!
 * wbConfigDataDocument
 */

class wbConfigDataDocument: public pmDataDocument
{
DECLARE_DYNAMIC_CLASS(wbConfigDataDocument)
public:
    wbConfigDataDocument(const wxString& name = wxEmptyString);

    /// Clone the document.
    virtual pmDocument* Clone() { wbConfigDataDocument* doc = new wbConfigDataDocument; doc->CopyObject(*this); return doc; }

    /// Helper for Clone
    void CopyObject(const wbConfigDataDocument& doc)
    {
        pmDataDocument::CopyObject(doc);
        m_properties = doc.m_properties;
        m_templateName = doc.m_templateName;
    }

    /// Get properties
    wbProperties& GetProperties() { return m_properties; }

    /// Set string property
    void SetProperty(const wxString& name, const wxString& value);

    /// Get string property
    wxString GetProperty(const wxString& name) const;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    virtual bool EnumerateAttributes(pmVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    /// If you don't recognise the attribute, pass it to the base function.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Store name of template so can find it to do e.g. makefile
    /// generation.

    void SetTemplateName(const wxString& templateName) { m_templateName = templateName; }
    wxString GetTemplateName() const { return m_templateName ; }

    /// If the configuration is 'dirty', its makefile needs to be regenerated
    void SetDirty(bool dirty = true) { m_dirty = dirty; }
    bool GetDirty() const { return m_dirty; }

    /// Is this configuration enabled for makefile generation?
    bool IsEnabled() const { return m_properties.FindPropertyValueBool(wxT("Enable makefile generation")); }

    const wxDateTime& GetMakefileLastWritten() const { return m_makefileLastWritten; }
    void SetMakefileLastWritten(const wxDateTime& date) { m_makefileLastWritten = date; }

protected:

    wbProperties        m_properties;
    wxString            m_templateName;
    bool                m_dirty;
    wxDateTime          m_makefileLastWritten;
};

/*!
 * Template to determine some behaviour for wbConfigDataDocument objects.
 */

class wbConfigDataTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(wbConfigDataTemplate)

public:
    wbConfigDataTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplate();

// Operations

    /// Creates the document from class info.
    virtual pmDocument* CreateDocument();

    /// Create an RC file if not found, return RC file created relative to project
    virtual wxString CreateRCIfNecessary(pmProject* project, const wxString& programName, const wxString& rcFilename1 = wxEmptyString);

    /// Returns file relative to project folder
    wxString FindOrCreateRCFile(pmProject* project);

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG);
    bool PopulatePropertiesHighLevel(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG);
    bool PopulatePropertiesLowLevel(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG);

    /// Import global or project defaults, for example if the user generally specifies a path for
    /// wx-config.
    bool ApplyDefaultProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG);

    /// (Re)generate the makefile for the given list of configurations
    virtual bool GenerateMakefile(pmProject* WXUNUSED(project), wxList& WXUNUSED(configs), const wxString& WXUNUSED(filename)) { return false; }

    /// Get the command for building the project
    virtual wxString GetBuildCommand(pmProject* project, wbConfigDataDocument* doc, bool alsoClean = false);

    /// Get the command for cleaning the project
    virtual wxString GetCleanCommand(pmProject* project, wbConfigDataDocument* doc);

    /// Get the command for running the project
    virtual wxString GetRunCommand(pmProject* project, wbConfigDataDocument* doc);

    /// Get the command for building and/or cleaning the framework
    virtual wxString GetBuildFrameworkCommand(pmProject* project, wbConfigDataDocument* doc, bool doBuild = true, bool doClean = false);

    /// Get the command for running the debugger
    virtual wxString GetDebugCommand(pmProject* WXUNUSED(project), wbConfigDataDocument* WXUNUSED(doc)) { return wxEmptyString; }

    /// Finds all C++ files to include in project
    virtual bool GetCPPFiles(pmProject* project, wxList& cppDocuments, pmDocument* doc = NULL);

    /// Finds all C++ header files to include in project
    virtual bool GetHeaderFiles(pmProject* project, wxList& headerDocuments, pmDocument* doc = NULL);

    /// Returns a suggested makefile name for project or framework
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxEmptyString; }

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxEmptyString; }

    /// Returns extra paths that the template may need
    virtual wxArrayString GetExtraCompilerPathVariableNames() const { return wxArrayString(); }

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Does further pre-build checking: can include error dialogs
    virtual bool CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* WXUNUSED(project), wbConfigDataDocument* WXUNUSED(doc), wxString& WXUNUSED(diagnostics)) { return true; }

    /// Checks that wxWidgets setup.h settings are consistent with the configuration.
    /// Returns false if the whole build operation should be cancelled.
    /// savedSettings is true if changed settings were saved, false otherwise.
    virtual bool CheckSettingsConsistent(pmProject* project, wbConfigDataDocument* doc, bool& savedSettings);

    /// Recognise a compiler warning, return true if it is one.
    /// If it's a continuation of a previous warning, it will return
    /// true but trueWarning will be false.
    virtual bool RecogniseWarning(const wxString& WXUNUSED(line), bool& WXUNUSED(trueWarning)) { return false; }

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& WXUNUSED(line), bool& WXUNUSED(trueError)) { return false; }

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& WXUNUSED(line), wxString& WXUNUSED(sourceFile), int& WXUNUSED(lineNo), int& WXUNUSED(column)) { return false; }

    /// Sets any extra environment variables, returning the old values to reset later.
    virtual bool SetExtraEnvironmentVariables(wxList& WXUNUSED(configs), wxArrayString& WXUNUSED(oldNames), wxArrayString& WXUNUSED(oldValues)) { return false; }

    /// Restores any extra environment variables
    virtual bool RestoreExtraEnvironmentVariables(const wxArrayString& oldNames, const wxArrayString& oldValues);

    /// Suggests a path
    virtual wxString SuggestCompilerPath() { return wxEmptyString; }

    /// Returns the lib path under %WXWIN%/lib where things are built, with CFG appended if present
    virtual wxString GetCPUSuffix(wbConfigDataDocument* doc);

    /// Returns the lib path under %WXWIN%/lib where things are built, with CFG appended if present
    virtual wxString GetLibDirectoryNameWithCFG(bool isShared, wbConfigDataDocument* doc);

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(isShared)) { return wxEmptyString; }

    /// Returns the setup.h file under the lib dir, or the main one
    virtual wxString GetSetupFilename(wbConfigDataDocument* doc, bool underLib = true) ;

    /// Returns the version.h file
    virtual wxString GetVersionFilename(wbConfigDataDocument* doc) ;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    virtual bool GetVisibleCPPFiles(pmProject* project, wxArrayString& cppFiles);

    /// Finds all visible C++ header filenames (in the future, we might have a property to hide it from compilation)
    virtual bool GetVisibleHeaderFiles(pmProject* project, wxArrayString& headerFiles);

    /// Finds .rc file to include in project
    virtual pmDocument* GetRCFile(pmProject* project, pmDocument* doc = NULL);

    /// Returns the list of available compiler/config templates.
    static wxList& GetConfigTemplates() { return m_configTemplates; }

    /// Returns the list of available compiler/config templates.
    static wbConfigDataTemplate* FindTemplate(const wxString& name) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Get the names of advanced libs we should be including
    wxArrayString GetAdvancedLibs(wbConfigDataDocument* doc);

    /// Substitute property names in the string
    /// If expandMakefileVars is true, also expand $(WXWIN) and other vars.
    wxString DoVariableSubstitutions(wbConfigDataDocument* doc, const wxString& value, bool expandMakefileVars = false);

    /// *FULLY* expand all variables: both %AUTO% and other variables.
    /// If expandMakefileVars is true, also expand $(WXWIN) and other vars.
    wxString GetExpandedVariable(wbConfigDataDocument* doc, const wxString& name, bool expandMakefileVars = false);

    /// *FULLY* expand variables in the given *VALUE*
    /// If expandMakefileVars is true, also expand $(WXWIN) and other vars.
    wxString GetExpandedValue(wbConfigDataDocument* doc, const wxString& value, bool expandMakefileVars = false);

    /// Gets a suitable configuration name for use in makefiles, from the configuration name in the doc.
    virtual wxString GetConfigurationName(wbConfigDataDocument* doc);

    /// Gets a suitable object directory name for use in makefiles, from the configuration name in the doc.
    /// Removes spaces and other special characters.
    virtual wxString GetObjectDirName(wbConfigDataDocument* doc);

    /// Split the string into space-separated parts
    wxString SplitString(const wxString& str, const wxString& prefix, bool quoteFilenames = true) const;

    /// Split the string into space-separated parts, appending the suffix
    wxString SplitStringSuffix(const wxString& str, const wxString& suffix) const;

    /// Get the first two numbers of the version, e.g. 25 from 2.5.1
    wxString GetVersionPrefix(const wxString& strVersion, int format = wbVERSION_FORMAT_XY) const;

    /// Get the version as a number e.g. 25, 28
    int GetMajorVersion(wbConfigDataDocument* doc);

    /// Get the minor version as a number e.g. 1 for 2.9.1
    int GetMinorVersion(wbConfigDataDocument* doc);

    /// Is it 2.5 or greater?
    bool IsVersion25(wbConfigDataDocument* doc) ;

    /// Is it 2.9 or greater?
    bool IsVersion29(wbConfigDataDocument* doc) ;

    /// Is it the given version or greater?
    bool IsVersion(wbConfigDataDocument* doc, int ver);

    /// Is it the given version or greater?
    bool IsVersion(wbConfigDataDocument* doc, int ver1, int ver2, int ver3);

    /// Is it shared?
    bool IsShared(wbConfigDataDocument* doc) ;

    /// Normalize the toolkit name (strip slashes etc.)
    wxString NormalizeToolkit(const wxString& toolkit, bool makeLower = false) const;

    /// Finds the full path containing one of the files in orderedFiles, ordered by preference.
    wxString FindPathContainingFile(const wxArrayString& orderedFiles, const wxString& path);

    /// Description of this compiler template
    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    /// Get full description, including interesting paths and commands.
    virtual wxString GetFullDescription(wbConfigDataDocument* doc);

    // Find absolute filename for the headerFile included in (absolute) sourceFile, given that include files may be
    // relative to workingDir.
    virtual wxString FindHeaderInIncludes(const wxString& projectFolder, const wxString& workingDir, const wxString& sourceFile, const wxString& headerFile, const wxArrayString& includes);

    /// Generate dependencies for given file
    virtual bool GenerateDependencies(pmProject* project, wxArrayString& dependencies, const wxString& filename, const wxString& workingDir, const wxArrayString& includes);

    /// Return the generated dependencies as a space-separated string
    virtual wxString FormatDependencies(pmProject* project, wbConfigDataDocument* doc, const wxString& filename, bool forwardSlashes, const wxString& makeFilename);

    /// Add the suffix of the source file to the root supplied, to
    /// create e.g. $*.cpp
    virtual wxString AddSourceSuffix(const wxString& root, const wxString& sourceFile);

    /// Add subordinate WIN32 libs to lib
    void AddWin32Components(wbConfigDataDocument* doc, wxString& lib, bool unixFormat);

    /// Makes the given source filename (which may be relative to the project path)
    /// relative to the given path
    virtual wxString MakeRelativeTo(pmProject* project, const wxString& sourceFilename, const wxString& makeFilename);

    /// Returns an absolute path containing the makefile
    virtual wxString GetAbsoluteMakefilePath(pmProject* project, wbConfigDataDocument* doc) ;

    /// Shows the settings dialog
    virtual bool ShowSettings(const wxString& settingsPage = wxT("Paths")) ;

    /// Write the string to the given makefile, replacing only part in comments if present.
    virtual bool WriteMakefile(pmProject* project, const wxString& filename, const wxString& content, const wxString& encoding = wxEmptyString,
        const wxString& commentStart = wxT("### Begin DialogBlocks"),
        const wxString& commentEnd = wxT("### End DialogBlocks"));

    /// Get the first doc in the list
    virtual wbConfigDataDocument* GetFirstConfigDoc(const wxList& configs);

    /// Returns true if at least one configuration was enabled.
    bool IsEnabled(const wxList& configs) const;

    /// Gets the first enabled configuration as the default configuration
    wbConfigDataDocument* GetDefaultConfiguration(const wxList& configs) const;

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors, const wxList& configs);
#endif

protected:
    static wxList m_configTemplates;
    wxString m_description;
};

/*!
 * MinGW template
 */

class wbConfigDataTemplateMinGW: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateMinGW)

public:
    wbConfigDataTemplateMinGW(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateMinGW();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxT("makefile.gcc"); }

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("MINGWDIR"); }

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;
};

/*!
 * gcc (Configure) template
 */

class wbConfigDataTemplateGCC: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateGCC)

public:
    wbConfigDataTemplateGCC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateGCC();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// Import global or project defaults, for example if the user generally specifies a path for
    /// wx-config.
    bool ApplyDefaultProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG);

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false);

    /// Returns the lib path under %WXWIN%/lib where things are built.
    /// For configure, this is empty
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(isShared)) { return wxEmptyString; }
#ifdef __WXMSW__
    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("MINGWDIR"); }
#else
    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("GCC"); }
#endif
    /// Gets a suitable object directory name, with CFG value appended if present.
    virtual wxString GetObjectDirName(wbConfigDataDocument* doc);

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Does further pre-build checking: can include error dialogs
    virtual bool CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;

    /// Get the command for building and/or cleaning the framework
    virtual wxString GetBuildFrameworkCommand(pmProject* project, wbConfigDataDocument* doc, bool doBuild = true, bool doClean = false);

    /// Returns the setup.h file under the lib dir, or the main one.
    virtual wxString GetSetupFilename(wbConfigDataDocument* doc, bool underLib = true);

/// Helpers

    /// Get path used under lib dir for include files,
    /// e.g. msw-ansi-debug-static-2.5
    wxString GetLibIncludeDir(wbConfigDataDocument* doc);

    // Pass root of library name, e.g. richtext
    wxString GetLibraryName(const wxString& libName, wbConfigDataDocument* doc);
};

/*!
 * gcc/Cygwin (Configure) template
 */

class wbConfigDataTemplateCygwin: public wbConfigDataTemplateGCC
{
DECLARE_CLASS(wbConfigDataTemplateCygwin)

public:
    wbConfigDataTemplateCygwin(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateCygwin();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// Does further pre-build checking: can include error dialogs
    virtual bool CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("CYGWINDIR"); }
};

/*!
 * BCC template
 */

class wbConfigDataTemplateBCC: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateBCC)

public:
    wbConfigDataTemplateBCC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateBCC();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxT("makefile.bcc"); }

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("BCCDIR"); }

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;
};

/*!
 * VC template
 */

class wbConfigDataTemplateVC: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateVC)

public:
    wbConfigDataTemplateVC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateVC();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxT("makefile.vc"); }

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc));

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;

public:
    /// For searching paths under different versions of VC++ compiler installation

    /// All possible bin directories under the main directory
    wxArrayString m_binDirs;

    /// All possible include directories under the main directory
    wxArrayString m_includeDirs;

    /// All possible lib directories under the main directory
    wxArrayString m_libDirs;
};

/*!
 * VC Project template
 */

class wbConfigDataTemplateVCProject: public wbConfigDataTemplateVC
{
DECLARE_CLASS(wbConfigDataTemplateVCProject)

public:
    wbConfigDataTemplateVCProject(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateVCProject();

// Operations

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename) ;

    virtual bool GenerateMakefileVC6(pmProject* project, wxList& configs, const wxString& filename) ;
    virtual bool GenerateMakefileVC7(pmProject* project, wxList& configs, const wxString& filename) ;
    virtual bool GenerateMakefileVC8(pmProject* project, wxList& configs, const wxString& filename) ;
    virtual bool GenerateMakefileVC10(pmProject* project, wxList& configs, const wxString& filename) ;

    /// Get the command for building the project
    virtual wxString GetBuildCommand(pmProject* project, wbConfigDataDocument* doc, bool alsoClean = false);

    /// Get the command for cleaning the project
    virtual wxString GetCleanCommand(pmProject* project, wbConfigDataDocument* doc);

    /// Get the command for running the debugger
    virtual wxString GetDebugCommand(pmProject* project, wbConfigDataDocument* doc);

    /// Does further pre-build checking: can include error dialogs
    virtual bool CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* doc, bool forFramework = false) ;

    /// Gets a suitable configuration name for use in makefiles, from the configuration name in the doc.
    virtual wxString GetConfigurationName(wbConfigDataDocument* doc);

    /// Add custom properties
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags);

    /// Sets any extra environment variables, returning the old values to reset later.
    virtual bool SetExtraEnvironmentVariables(wxList& configs, wxArrayString& oldNames, wxArrayString& oldValues);

    /// Get the compiler version string given a list of configs
    wxString GetCompilerVersion(wxList& configs);

    /// Get the compiler version number given a list of configs
    double GetCompilerVersionNumber(wxList& configs);

    /// Returns extra paths that the template may need
    virtual wxArrayString GetExtraCompilerPathVariableNames() const;

    /// Convert option value to suitable form for VCProj file
    wxString ConvertToXML(const wxString& text);

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors, const wxList& configs);
#endif

public:
};

/*!
 * Digital Mars C++ template
 */

class wbConfigDataTemplateDMC: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateDMC)

public:
    wbConfigDataTemplateDMC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateDMC();

// Operations

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxT("makefile.dmc"); }

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("DMCDIR"); }

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;
};

/*!
 * Watcom C++ template
 */

class wbConfigDataTemplateWatcom: public wbConfigDataTemplate
{
DECLARE_CLASS(wbConfigDataTemplateWatcom)

public:
    wbConfigDataTemplateWatcom(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbConfigDataTemplateWatcom();

// Operations   

    /// Override this for each kind of compiler.
    virtual bool PopulateProperties(wbConfigDataDocument* doc, int configFlags = wbCONFIG_PROPERTIES_DEBUG) ;

    /// (Re)generate the makefile
    virtual bool GenerateMakefile(pmProject* project, wxList& list, const wxString& filename) ;

    /// Dynamically expand the %AUTO% variable in the given string.
    virtual bool ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue) ;

    /// Returns a suggested makefile name
    virtual wxString GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework) = false) { return wxT("makefile.wat"); }

    /// Returns the lib path under %WXWIN%/lib where things are built
    virtual wxString GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared);

    /// Returns a name for the Paths list for storing the root directory.
    virtual wxString GetCompilerPathVariableName(wbConfigDataDocument* WXUNUSED(doc)) { return wxT("WATCOM"); }

    /// Checks the path
    virtual bool CheckCompilerPath(const wxString& path, wxString& errMsg) ;

    /// Checks that wxWidgets is built for this configuration.
    virtual bool CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics) ;

    /// Recognise a compiler warning, return true if it is one
    virtual bool RecogniseWarning(const wxString& line, bool& trueWarning) ;

    /// Recognise a compiler error, return true if it is one
    virtual bool RecogniseError(const wxString& line, bool& trueError) ;

    /// Parse the given compiler output line
    virtual bool ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column) ;
};


/*!
 * The data for the property editor.
 */

class wbConfigPropertyEditorData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wbConfigPropertyEditorData)

    wbConfigPropertyEditorData();
    ~wbConfigPropertyEditorData();

/// Overrideables

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    /// Get the background colour for the named property.
    virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    /// Transfer properties from document to this data
    void TransferFromDocument(wbConfigDataDocument* doc);

    /// Transfer properties from data to this document
    void TransferToDocument(wbConfigDataDocument* doc);

    /// Set doc
    void SetDocument(wbConfigDataDocument* doc);

    /// Set/get config names to apply property to
    void SetConfigs(const wxArrayString& configs) { m_configs = configs; }
    const wxArrayString& GetConfigs() const { return m_configs; }

    /// Get all the other documents to update
    void GetConfigsToModify(wxList& configs);

protected:
    wbConfigDataDocument*   m_document;
    wxArrayString           m_configs;
};

/*!
 * Class for manipulating paths
 */

class wbPaths: public wxObject
{
public:
    DECLARE_CLASS(wbPaths)

    wbPaths();
    wbPaths(const wbPaths& paths) { Copy(paths); }
    ~wbPaths();

    /// Clear paths
    void Clear();

    /// Init paths
    void Init();

    /// Copy paths
    void Copy(const wbPaths& paths);

    /// Assignment operator
    void operator= (const wbPaths& paths) { Copy(paths); }

    /// Equality operator
    bool operator== (const wbPaths& paths) ;

    /// Add path
    bool AddPath(const wxString& name, const wxString& value);

    /// Remove path
    bool RemovePath(const wxString& name);

    /// Set path
    bool SetPath(const wxString& name, const wxString& value);

    /// Has path
    bool HasPath(const wxString& name);

    /// Save paths
    bool Save(wxConfigBase& config);

    /// Load paths
    bool Load(wxConfigBase& config);

    /// Get count
    size_t GetCount() const { return m_names.GetCount(); }

    /// Get name
    wxString GetName(size_t i) const { return m_names[i]; }

    /// Get value
    wxString GetValue(size_t i) const { return m_values[i]; }

    /// Get path for name
    wxString GetPath(const wxString& name) const ;

    /// Get path value ptr for name
    wxString* GetPathPtr(const wxString& name) const;

    /// Helper
    void AddPathFromEnvironment(const wxString& name, bool notIfNameExists = true);

    /// Sort paths
    bool Sort();

private:
    wxArrayString   m_names;
    wxArrayString   m_values;
};

/*!
 * The data for the paths property editor.
 */

class wbPathsPropertyEditorData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wbPathsPropertyEditorData)

    wbPathsPropertyEditorData();
    ~wbPathsPropertyEditorData();

/// Overrideables

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    /// Get the background colour for the named property.
    // virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    /// Transfer properties from document to this data
    void TransferFromPaths(wbPaths& paths);

    /// Transfer properties from data to this document
    void TransferToPaths(wbPaths& paths);

protected:
};

#if 0
_("Compiler Information")
#endif

#define ID_COMPILER_INFO_DIALOG 5000
#define SYMBOL_WBCONFIGINFODIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WBCONFIGINFODIALOG_TITLE _("Compiler Information")
#define SYMBOL_WBCONFIGINFODIALOG_IDNAME ID_COMPILER_INFO_DIALOG
#define SYMBOL_WBCONFIGINFODIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBCONFIGINFODIALOG_POSITION wxDefaultPosition
#define ID_COMPILER_INFO_LABEL 5001
#define ID_COMPILER_INFO_HTMLWINDOW 5002

/*!
 * wbConfigInfoDialog class declaration
 */

class wbConfigInfoDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbConfigInfoDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbConfigInfoDialog( );
    wbConfigInfoDialog( wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wxWindow* parent, wxWindowID id = SYMBOL_WBCONFIGINFODIALOG_IDNAME, const wxString& caption = SYMBOL_WBCONFIGINFODIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCONFIGINFODIALOG_POSITION, const wxSize& size = SYMBOL_WBCONFIGINFODIALOG_SIZE, long style = SYMBOL_WBCONFIGINFODIALOG_STYLE );

    /// Creation
    bool Create( wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wxWindow* parent, wxWindowID id = SYMBOL_WBCONFIGINFODIALOG_IDNAME, const wxString& caption = SYMBOL_WBCONFIGINFODIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCONFIGINFODIALOG_POSITION, const wxSize& size = SYMBOL_WBCONFIGINFODIALOG_SIZE, long style = SYMBOL_WBCONFIGINFODIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Should we show tooltips?
    static bool ShowToolTips();

    wbConfigDataTemplate* m_templ;
    wbConfigDataDocument* m_doc;
};

/*!
 * A wbConfigPermutation holds a particular combination of settings to be
 * applied to the default configuration. Used in wbStandardConfigurationsDialog,
 * to present a number of standard configurations to the user (e.g. Debug, Release)
 */

class wbConfigPermutation: public wxObject
{
public:
    wbConfigPermutation(const wxString& name, const wxString& descr) { m_name = name; m_description = descr; }

    /// Get name
    const wxString& GetName() const { return m_name; }

    /// Get description
    const wxString& GetDescription() const { return m_description; }

    /// Get settings
    wbProperties& GetSettings() { return m_settings; }

    /// Add a setting
    void AddSetting(const wxString& name, const wxString& value) { m_settings.SetProperty(name, value); }

    /// Apply permutation to the give config
    void ApplyToConfiguration(wbConfigDataDocument* doc);

protected:
    wxString    m_name;
    wxString    m_description;
    wbProperties m_settings; // To be applied to the new configuration
};

/*!
 * wbConfigPermutations holds a number of permutations
 */

class wbConfigPermutations: public wxObject
{
public:
    wbConfigPermutations() {}
    ~wbConfigPermutations() { Clear(); }

    void Clear() { m_permutations.DeleteContents(true); m_permutations.Clear(); m_permutations.DeleteContents(false); }

    /// Add standard permutations to the given list
    void InitPermutations();

    /// Get permutations
    wxList& GetPermutations() { return m_permutations; }

    /// Get number of permutations
    size_t GetCount() { return m_permutations.GetCount(); }

    /// Add permutation
    void AddPermutation(wbConfigPermutation* perm) { m_permutations.Append(perm); }

    /// Get permutation
    wbConfigPermutation* GetPermutation(size_t i) { return (wbConfigPermutation*) m_permutations.Item(i)->GetData(); }

    /// Find permutation
    wbConfigPermutation* FindPermutation(const wxString& name) ;

protected:
    wxList m_permutations;
};

/*!
 * wbTask describes a task to be done after the current process has finished.
 */

#define wbTASK_RUN_PROJECT      1
#define wbTASK_BUILD_PROJECT    2

class wbTask: public wxObject
{
DECLARE_CLASS(wbTask)
public:
    wbTask(const wxString& name, int taskId, pmProject* project) { m_name = name; m_task = taskId; m_project = project; }

    /// Set/get name
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    bool RunTask();

protected:

    wxString            m_name;
    pmProject*          m_project;
    int                 m_task;
};

/*!
 * wbTasks keeps track of a list of tasks to be done, e.g.
 * run a project after compiling.
 */

class wbTasks: public wxObject
{
DECLARE_CLASS(wbTasks)
public:
    wbTasks() {}
    ~wbTasks() { Clear(); }

    /// Clear all tasks
    void Clear() { m_tasks.DeleteContents(true); m_tasks.Clear(); m_tasks.DeleteContents(false); }

    /// Add a task
    void AddTask(wbTask* task);

    /// Execute and then remove task
    bool DoNextTask();

    /// Any more tasks pending?
    bool MoreTasks();

protected:

    wxList  m_tasks;

};

/*!
 * wbSetupChecker allows DialogBlocks to check or change wxWidgets setup.h
 * settings.
 */

class WXDLLEXPORT wxTextFile;

class wbSetupChecker: public wxObject
{
DECLARE_CLASS(wbSetupChecker)
public:
    wbSetupChecker() { Init(); }
    wbSetupChecker(const wxString& filename) { Init(); LoadFile(filename); }
    ~wbSetupChecker() { Clear(); }

    void Init();

    /// Clear
    void Clear();

    /// Load file
    bool LoadFile(const wxString& filename);

    /// Save changes if necessary
    bool SaveFile();

    /// Check/change single setting
    bool CheckSetting(const wxString& configName, const wxString& setupName, int value, bool changeSetting = false);

    /// Check config settings, changing if change is true. Returns true
    /// if something needs changing.
    bool CheckSettings(wbConfigDataDocument* doc, wxString& msg, bool changeSettings = false);

    /// Add mapping between config name and #define name
    void AddSettingName(const wxString& configName, const wxString& setupName, const wxString& trueValue = wxT("Yes"));

protected:

    wxTextFile*     m_textFile;
    wxString        m_filename;
    bool            m_changed;

    // Define name in setup.h
    wxArrayString   m_setupSettingNames;

    // Names as found in config
    wxArrayString   m_configSettingNames;

    // Optional config value - if not empty, setting is 1 if equal to this
    wxArrayString   m_configSettingValues;
};

/*!
 * wbVersionChecker allows DialogBlocks to check the wxWidgets version against
 * the given configuration.
 */

class wbDialogModuleClientData;

class wbVersionChecker: public wxObject
{
DECLARE_CLASS(wbVersionChecker)
public:
    wbVersionChecker() { Init(); }
    wbVersionChecker(const wxString& versionFilename) { Init(); ReadVersion(versionFilename); }
    ~wbVersionChecker() { Clear(); }

    void Init();

    /// Clear
    void Clear();

    /// Read version
    bool ReadVersion(const wxString& filename);

    /// Check version against configuration. If couldn't find version, silently fails. If
    /// the user cancelled the build, returns false.
    bool CheckVersion(wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wbDialogModuleClientData* clientData, bool& versionsMatched);

    /// Changes the configuration or global version setting to match the found version
    bool ChangeVersion(wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wbDialogModuleClientData* clientData, bool changeConfigVersion);

    /// Could we read version.h?
    bool Ok() const { return m_ok; }

    /// Get the found version
    wxString GetVersion() const { return m_actualVersion; }

protected:

    wxString        m_actualVersion;
    bool            m_ok; // could read version
    int             m_majorVersion;
    int             m_minorVersion;
    int             m_releaseNumber;
    int             m_subreleaseNumber;
};

/*!
 * wbToolDetector helps DialogBlocks find tools such as VC++.
 * All VC+ version/path information is in here, but some logic
 * is still in individual configuration functions to detect particular
 * paths of the different versions. Some of this could still be teased out
 * and put in here, probably.
 */

class wbToolDetector: public wxObject
{
DECLARE_CLASS(wbToolDetector)
public:
    wbToolDetector() { Init(); }

    void Init() {}

    /// Find VC++ installation directory
    static wxString FindVCInstallationDirectory(int* compilerVersion);

    /// Find VC++ installation directory
    static wxString FindVCInstallationDirectoryForVersion(int compilerVersion);

    /// Find all VC++ installation directories available on this system. The first array is the most up-to-date version of the compiler.
    static bool FindVCInstallationDirectories(wxArrayInt& versions, wxArrayString& pathNames, wxArrayString& folders);

    /// Get VC++ version combo values
    static wxArrayString GetVCVersionComboValues();

    /// E.g. 15 to 150
    static wxString VCVersionToConfigPropertyValue(int idx);

    /// Get VC config versions (e.g. 10) and corresponding MSVC...DIR paths
    static void GetVCConfigVersionsAndPaths(wxArrayString& compilerVersions, wxArrayString& compilerLocations);

    /// Combo index to normalised version, e.g. 0 -> 60
    static int VCComboIndexToVersion(int idx);

    /// Convert integer VS compiler version to string, e.g. 71 -> Version 7.1 (2003)
    static wxString VCVersionIntToString(int compilerVersion);

    /// Get the versioned VC++ folder under VS 2017+.
    static wxString GetVCVersionedFolder(const wxString& path, wxArrayString* allFolders = NULL);

    /// Get the versioned platform SDK folder.
    static wxString GetPlatformVersionedFolder(const wxString& path, wxArrayString* allFolders = NULL);

    /// Check VC++ installation directory
    /// Not implemented.
    static bool CheckVCInstallationDirectory(const wxString& path, wxWindow* parent = NULL);

    /// Find Platform SDK installation directory. ver may be -1 or the version of VS of interest,
    /// e.g. 140 for 14.0 (VS 2015)
    static wxString FindPlatformSDKInstallationDirectory(int ver, wxArrayString* allFolders = NULL);

    /// Find VC++ installation directory
    static wxString FindMSBuildToolsDirectory(const wxString& compilerInstallPath);

    /// Find MinGW installation directory
    static wxString FindMinGWInstallationDirectory();

    /// Find OpenWatcom installation directory
    static wxString FindWatcomInstallationDirectory();

    /// Find wxWidgets installation directory
    static wxString FindWXInstallationDirectory();

    /// Get wxWidgets versions for the UI
    static wxArrayString GetWXVersions();

protected:
};

#endif
    // _WB_CONFIG_H_

