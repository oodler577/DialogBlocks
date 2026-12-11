/////////////////////////////////////////////////////////////////////////////
// Name:        wbdataexchangeclassmanager.h
// Purpose:     Class manipulation for data exchange class
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-29
// RCS-ID:      $Id: wbdataexchangeclassmanager.h,v 1.3 2007/07/12 01:04:42 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBDATAEXCHANGECLASSMANAGER_H_
#define _WB_WBDATAEXCHANGECLASSMANAGER_H_

#include "wbclassmanager.h"

class wbProxy;
class wbSourceFile;

#define wbDATA_EXCHANGE_CLASS_NAME                  wxT("Data class name")
#define wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME     wxT("Data class implementation filename")
#define wbDATA_EXCHANGE_HEADER_FILENAME             wxT("Data class header filename")
#define wbDATA_EXCHANGE_MANAGER_WINDOW              wxT("Data class manager window")
#define wbDATA_EXCHANGE_DATA_SOURCE                 wxT("Data source")


/*!
 * wbDataExchangeClassManager
 */

class wbDataExchangeClassManager: public wbClassManager
{
public:
    /// Constructors and destructors
    wbDataExchangeClassManager(wbProxy* proxy);
    ~wbDataExchangeClassManager();

// Operations

    /// Initialisation
    void Init();

    /// Create implementation
    virtual bool CreateImplementationFile();

    /// Create header
    virtual bool CreateHeaderFile();

    /// Regenerate implementation (fill in comment blocks)
    virtual bool RegenerateImplementationFile();

    /// Regenerate header (fill in comment blocks)
    virtual bool RegenerateHeaderFile();

    /// Generate equality operator content
    wxString GenerateEqualityOperatorContent();

    /// Generate copy function operator content
    wxString GenerateCopyFunctionContent();

    /// Generate init function operator content
    wxString GenerateInitFunctionContent();

    /// Generate member function declarations
    wxString GenerateMemberFunctionDeclarations();

    /// Generate member variable declarations
    wxString GenerateMemberVariableDeclarations();

    /// Generate includes for implementation file
    wxString GenerateImplementationIncludes();

#if 0
    /// Insert the given function into the class declaration
    bool InsertMemberFunctionIntoDeclaration(wbSourceFile& headerFile, const wxString& functionDeclaration, const wxString& comment,
                                             const wxString& returnType, const wxString& functionName);
#endif

    /// Insert the given function into the class declaration
    bool InsertTransferDataFunctions();

    /// Rename class
    bool RenameClass(const wxString& oldClass, const wxString& newClass);

// Accessors

    /// Set/get proxy
    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProxy() const { return m_proxy; }

protected:
    wbProxy*    m_proxy;
};

#endif
    // _WB_WBDATAEXCHANGECLASSMANAGER_H_

