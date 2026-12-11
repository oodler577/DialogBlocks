/////////////////////////////////////////////////////////////////////////////
// Name:        wbclassmanager.h
// Purpose:     Class manipulation
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-29
// RCS-ID:      $Id: wbclassmanager.h,v 1.2 2007/07/12 01:04:42 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBCLASSMANAGER_H_
#define _WB_WBCLASSMANAGER_H_

class pmProject;
class wbProxy;
class wbSourceFile;
class wbFunctionInfo;

/*!
 * wbClassManager
 */

class wbClassManager: public wxObject
{
public:
    /// Constructors and destructors
    wbClassManager(const wxString& className = wxEmptyString, const wxString& baseClassName = wxEmptyString, pmProject* project = NULL,
                    const wxString& implementationFilename = wxEmptyString, const wxString& headerFilename = wxEmptyString);
    ~wbClassManager();


// Operations

    /// Initialisation
    void Init();

    /// Create implementation
    virtual bool CreateImplementationFile() = 0;

    /// Create header
    virtual bool CreateHeaderFile() = 0;

    /// Regenerate implementation (fill in comment blocks)
    virtual bool RegenerateImplementationFile() = 0;

    /// Regenerate header (fill in comment blocks)
    virtual bool RegenerateHeaderFile() = 0;

    /// Does the implementation file exist?
    virtual bool ImplementationExists() const;

    /// Does the header file exist?
    virtual bool HeaderExists() const;

    /// Delete the files and source after prompting
    virtual bool DeleteFiles(wxWindow* parent, bool prompt = true);

    /// Add source files to Sources if necessary
    virtual bool CheckAddToSources();

// Accessors

    /// Set/get code style (e.g. C++ or other)
    void SetCodeStyle(int codeStyle) { m_codeStyle = codeStyle; }
    int GetCodeStyle() const { return m_codeStyle; }

    /// Set/get current project
    void SetProject(pmProject* project) { m_project = project; }
    pmProject* GetProject() const { return m_project; }

    /// Set/get filenames (full path)
    void SetImplementationFilename(const wxString& filename) { m_implementationFilename = filename; }
    const wxString& GetImplementationFilename() const { return m_implementationFilename; }
    void SetHeaderFilename(const wxString& filename) { m_headerFilename = filename; }
    const wxString& GetHeaderFilename() const { return m_headerFilename; }

    /// Set/get filenames (relative)
    void SetImplementationFilenameRelative(const wxString& filename) { m_implementationFilenameRelative = filename; }
    const wxString& GetImplementationFilenameRelative() const { return m_implementationFilenameRelative; }
    void SetHeaderFilenameRelative(const wxString& filename) { m_headerFilenameRelative = filename; }
    const wxString& GetHeaderFilenameRelative() const { return m_headerFilenameRelative; }

    /// Set/get class name
    void SetClassName(const wxString& className) { m_className = className; }
    const wxString& GetClassName() const { return m_className; }

    /// Set/get base class name
    void SetBaseClassName(const wxString& className) { m_baseClassName = className; }
    const wxString& GetBaseClassName() const { return m_baseClassName; }

protected:
    int         m_codeStyle;

    // Absolute filenames
    wxString    m_implementationFilename;
    wxString    m_headerFilename;

    // Relative filenames
    wxString    m_implementationFilenameRelative;
    wxString    m_headerFilenameRelative;

    wxString    m_className;
    wxString    m_baseClassName;
    pmProject*  m_project;
};

/*!
 * wbElementClassManager: knows how to manipulate element classes (with associated proxy)
 */

class wbElementClassManager: public wbClassManager
{
public:
    /// Constructors and destructors
    wbElementClassManager(wbProxy* proxy);
    ~wbElementClassManager();

// Operations

    /// Initialisation
    void Init();

    /// Create implementation
    virtual bool CreateImplementationFile() { return false; }

    /// Create header
    virtual bool CreateHeaderFile() { return false; }

    /// Regenerate implementation (fill in comment blocks)
    virtual bool RegenerateImplementationFile() { return false; }

    /// Regenerate header (fill in comment blocks)
    virtual bool RegenerateHeaderFile() { return false; }

    /// Insert the given function into the class and implementation
    bool InsertFunction(const wbFunctionInfo& info);

    /// Insert the given function into the class declaration
    bool InsertMemberFunctionIntoDeclaration(wbSourceFile& headerFile, const wbFunctionInfo& functionInfo);
    bool InsertMemberFunctionIntoDeclaration(const wbFunctionInfo& functionInfo);

    /// Insert the given function into the class implementation
    bool InsertMemberFunctionIntoImplementation(wbSourceFile& sourceFile, const wbFunctionInfo& functionInfo);
    bool InsertMemberFunctionIntoImplementation(const wbFunctionInfo& functionInfo);

    /// Initialise and read the source file object
    bool ReadSourceFile(wbSourceFile& sourceFile, const wxString& filename);

// Accessors

    /// Set/get current proxy
    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProject() const { return m_proxy; }

protected:
    wbProxy*    m_proxy;
};

#endif
    // _WB_WBCLASSMANAGER_H_

