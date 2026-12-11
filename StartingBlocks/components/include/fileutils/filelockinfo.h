/////////////////////////////////////////////////////////////////////////////
// Name:        filelockinfo.h
// Purpose:     wxFileLockInfo class for helping with file locking
// Author:      Julian Smart
// Modified by:
// Created:     2018-07-29
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _FILELOCKINFO_H_
#define _FILELOCKINFO_H_

/**
    @class wxFileLockInfo

    A class to help manage simple file locking.

*/

class wxFileLockInfo
{
public:
    // Some constants for how the user may respond to file lock situations
    enum { User_None, User_OpenReplacingLock, User_OpenReadOnly, User_Open, User_Retry, User_Cancel };

    wxFileLockInfo() { Init(); }
    wxFileLockInfo(const wxFileLockInfo& info) { Copy(info); }
    
    void Init();
    void Copy(const wxFileLockInfo& info);
    void Clear();
    void operator=(const wxFileLockInfo& info) { Copy(info); }
    bool operator==(const wxFileLockInfo& info) const;
    
    /// Create a lock using the information in this object
    bool CreateLock(const wxString& filename, const wxString& lockExtension = wxT("lock"));
    
    /// Load the lock file info
    bool LoadLockForFile(const wxString& filename, const wxString& lockExtension = wxT("lock"));
    bool LoadLock(const wxString& lockFilename);
    
    /// Save the lock file info
    bool SaveLockForFile(const wxString& filename, const wxString& lockExtension = wxT("lock")) const;
    bool SaveLock(const wxString& lockFilename) const;
    
    /// Remove the lock file
    bool RemoveLockForFile(const wxString& filename, const wxString& lockExtension = wxT("lock")) const;
    bool RemoveLock(const wxString& lockFilename) const;
    
    /// Does this file have a lock? Use a standard lock filename if none given
    static bool HasLock(const wxString& filename, const wxString& lockExtension = wxT("lock"));

    /// Get the actual lock filename
    static wxString GetLockFilename(const wxString& filename, const wxString& lockExtension = wxT("lock"));
    
    /// Generate a probably-unique session id
    static wxString GenerateSessionId();
    
    const wxString& GetSessionId() const { return m_sessionId; }
    void SetSessionId(const wxString& id) { m_sessionId = id; }
    
    const wxString& GetUserName() const { return m_userName; }
    void SetUserName(const wxString& name) { m_userName = name; }
    
    const wxString& GetSystemUserName() const { return m_systemUserName; }
    void SetSystemUserName(const wxString& name) { m_systemUserName = name; }
    
    const wxString& GetHostName() const { return m_hostName; }
    void SetHostName(const wxString& name) { m_hostName = name; }
    
    const wxString& GetOperatingSystem() const { return m_operatingSystem; }
    void SetOperatingSystem(const wxString& os) { m_operatingSystem = os; }
    
    const wxString& GetTimeOpened() const { return m_timeOpened; }
    void SetTimeOpened(const wxString& t) { m_timeOpened = t; }
    
    wxString    m_sessionId;
    wxString    m_userName;
    wxString    m_systemUserName;
    wxString    m_hostName;
    wxString    m_operatingSystem;
    wxString    m_timeOpened;
};

#endif
 // _FILELOCKINFO_H_

