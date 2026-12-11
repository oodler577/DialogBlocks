/////////////////////////////////////////////////////////////////////////////
// Name:        pmxmlconfig.h
// Purpose:     XML wxConfig class.
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-01-27
// RCS-ID:      $Id: pmxmlconfig.h,v 1.2 2007/11/07 08:01:13 anthemion Exp $
// Copyright:   (c) Hans Van Leemputten
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMXMLCONFIG_H_
#define _PM_PMXMLCONFIG_H_

#include "wx/confbase.h"

#include "guide/pmhtmlparser.h"

/*!
 * pmXMLHelperParser is the actual XML parser used by in the pmXMLConfig class.
 */

class pmXMLHelperParser : public pmSimpleHtmlParser
{
public:
    /// Overwrite to fit XML language.
    virtual bool IsCloseTagNeeded(const wxString &name);
};


/*!
 * pmXMLConfig is a wxConfig class loading and storing the config information 
 * in a XML type file.
 * For more info on how to use it see wxWindows wxConfig documentation.
 */

class pmXMLConfig : public wxConfigBase
{
public:
    // Constructor
    pmXMLConfig(const wxString& appName = wxEmptyString,
                const wxString& vendorName = wxEmptyString,
                const wxString& localFilename = wxEmptyString,
                const wxString& globalFilename = wxEmptyString);
    
#if wxUSE_STREAMS
    // Constructor that takes an input stream.
    pmXMLConfig(wxInputStream &inStream);
#endif // wxUSE_STREAMS
    
    // Destructor will save unsaved data
    virtual ~pmXMLConfig();

    void Init();
   
    // implement inherited pure virtual functions
    virtual void SetPath(const wxString& strPath);
    virtual const wxString& GetPath() const { return m_strPath; }
   
    virtual bool GetFirstGroup(wxString& str, long& lIndex) const;
    virtual bool GetNextGroup (wxString& str, long& lIndex) const;
    virtual bool GetFirstEntry(wxString& str, long& lIndex) const;
    virtual bool GetNextEntry (wxString& str, long& lIndex) const;
    
    virtual size_t GetNumberOfEntries(bool bRecursive = FALSE) const;
    virtual size_t GetNumberOfGroups(bool bRecursive = FALSE) const;
    
    virtual bool HasGroup(const wxString& strName) const;
    virtual bool HasEntry(const wxString& strName) const;
    
    virtual bool Flush(bool bCurrentOnly = FALSE);
    
    virtual bool RenameEntry(const wxString& oldName, const wxString& newName);
    virtual bool RenameGroup(const wxString& oldName, const wxString& newName);
    
    virtual bool DeleteEntry(const wxString& key, bool bGroupIfEmptyAlso = TRUE);
    virtual bool DeleteGroup(const wxString& szKey);
    virtual bool DeleteAll();

    virtual wxConfigBase::EntryType GetEntryType(const wxString& name) const;

private:
    // Internal XML read and Write functions.
    bool DoRead(const wxString& key, wxString &Str, wxConfigBase::EntryType &type) const;
    bool DoWrite(const wxString& key, const wxString& szValue, const wxConfigBase::EntryType &type);

protected:
    // Implement all inherited read functions.
    virtual bool DoReadString(const wxString& key, wxString *pStr) const;
    virtual bool DoReadLong(const wxString& key, long *pl) const;
    virtual bool DoReadInt(const wxString& key, int *pi) const;
    virtual bool DoReadDouble(const wxString& key, double* val) const;
    virtual bool DoReadBool(const wxString& key, bool* val) const;

    // Implement all inherited write functions.
    virtual bool DoWriteString(const wxString& key, const wxString& szValue);
    virtual bool DoWriteLong(const wxString& key, long lValue);
    virtual bool DoWriteInt(const wxString& key, int value);
    virtual bool DoWriteDouble(const wxString& key, double value);
    virtual bool DoWriteBool(const wxString& key, bool value);

#if wxCHECK_VERSION(2,9,0)
#if wxUSE_BASE64
    virtual bool DoReadBinary(const wxString& WXUNUSED(key), wxMemoryBuffer* WXUNUSED(buf)) const { return false; }
    virtual bool DoWriteBinary(const wxString& WXUNUSED(key), const wxMemoryBuffer& WXUNUSED(buf)) { return false; }
#endif // wxUSE_BASE64
#endif
   
    // the same as SetPath("/")
    void SetRootPath();

protected:
    wxString                 m_strLocalFile;    // local  file name passed to ctor

    wxString                 m_strPath;         // current path (not '/' terminated)
    mutable pmSimpleHtmlTag *m_pCurrentPathTag; // Pointer to the current tag m_strPath 
                                                // is referring to.

    pmXMLHelperParser        m_XMLParser;       // Simple XML parser.

    bool                     m_bHasChanged;     // Internal state flag to know if we need 
                                                // to flush to a file on destruction.
private:
    DECLARE_NO_COPY_CLASS(pmXMLConfig)
};

#endif /* _PM_PMXMLCONFIG_H_ */

