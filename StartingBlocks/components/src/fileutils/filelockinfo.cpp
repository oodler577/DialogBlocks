/////////////////////////////////////////////////////////////////////////////
// Name:        filelockinfo.cpp
// Purpose:     wxFileLockInfo class for helping with file locking
// Author:      Julian Smart
// Modified by:
// Created:     2018-07-29
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/utils.h"
#include "wx/file.h"
#include "wx/ffile.h"
#include "wx/log.h"
#include "wx/xml/xml.h"

#include "fileutils/filelockinfo.h"
#include "datautils/datautils.h"

void wxFileLockInfo::Init()
{
}

void wxFileLockInfo::Copy(const wxFileLockInfo& info)
{
    m_sessionId = info.m_sessionId;
    m_userName = info.m_userName;
    m_systemUserName = info.m_systemUserName;
    m_hostName = info.m_hostName;
    m_operatingSystem = info.m_operatingSystem;
    m_timeOpened = info.m_timeOpened;
}

void wxFileLockInfo::Clear()
{
    m_sessionId = wxEmptyString;
    m_userName = wxEmptyString;
    m_systemUserName = wxEmptyString;
    m_hostName = wxEmptyString;
    m_operatingSystem = wxEmptyString;
    m_timeOpened = wxEmptyString;
}

bool wxFileLockInfo::operator==(const wxFileLockInfo& info) const
{
    return (
        m_sessionId == info.m_sessionId &&
        m_userName == info.m_userName &&
        m_systemUserName == info.m_systemUserName &&
        m_hostName == info.m_hostName &&
        m_operatingSystem == info.m_operatingSystem &&
        m_timeOpened == info.m_timeOpened
        );
}

// Create a lock using the information in this object
bool wxFileLockInfo::CreateLock(const wxString& filename, const wxString& lockExtension)
{
    wxString lockFilename = filename + wxT(".") + lockExtension;
    m_sessionId = GenerateSessionId();
    return SaveLock(lockFilename);
}

// Load the lock file info
bool wxFileLockInfo::LoadLock(const wxString& lockFilename)
{
    if (wxFileExists(lockFilename))
    {
        wxXmlDocument* xmlDoc = new wxXmlDocument;
        if (xmlDoc->Load(lockFilename))
        {
            if (xmlDoc->GetRoot()->GetName() != wxT("lock"))
            {
                delete xmlDoc;
                return false;
            }
            
            m_sessionId = xmlDoc->GetRoot()->GetAttribute(wxT("sessionid"), wxEmptyString);
            m_userName = xmlDoc->GetRoot()->GetAttribute(wxT("username"), wxEmptyString);
            m_systemUserName = xmlDoc->GetRoot()->GetAttribute(wxT("systemusername"), wxEmptyString);
            m_hostName = xmlDoc->GetRoot()->GetAttribute(wxT("hostname"), wxEmptyString);
            m_operatingSystem = xmlDoc->GetRoot()->GetAttribute(wxT("os"), wxEmptyString);
            m_timeOpened = xmlDoc->GetRoot()->GetAttribute(wxT("time"), wxEmptyString);
            
            delete xmlDoc;
            return true;
        }
        else
            return false;
    }
    return false;
}

bool wxFileLockInfo::LoadLockForFile(const wxString& filename, const wxString& lockExtension)
{
    return LoadLock(filename + wxT(".") + lockExtension);
}

// Save the lock file info
bool wxFileLockInfo::SaveLock(const wxString& lockFilename) const
{
    if (wxFileExists(lockFilename))
        wxRemoveFile(lockFilename);
        
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    wxXmlNode* rootNode = new wxXmlNode(wxXML_ELEMENT_NODE, wxT("lock"));
    xmlDoc->SetRoot(rootNode);
    rootNode->AddAttribute(wxT("sessionid"), m_sessionId);
    if (!m_userName.IsEmpty())
        rootNode->AddAttribute(wxT("username"), m_userName);
    if (!m_systemUserName.IsEmpty())
        rootNode->AddAttribute(wxT("systemusername"), m_systemUserName);
    rootNode->AddAttribute(wxT("hostname"), m_hostName);
    rootNode->AddAttribute(wxT("os"), m_operatingSystem);
    rootNode->AddAttribute(wxT("time"), m_timeOpened);
    
    bool success = xmlDoc->Save(lockFilename);
    delete xmlDoc;
    return success;
}

bool wxFileLockInfo::SaveLockForFile(const wxString& filename, const wxString& lockExtension) const
{
    return SaveLock(filename + wxT(".") + lockExtension);
}

// Remove the lock file
bool wxFileLockInfo::RemoveLockForFile(const wxString& filename, const wxString& lockExtension) const
{
    return RemoveLock(filename + wxT(".") + lockExtension);
}

bool wxFileLockInfo::RemoveLock(const wxString& lockFilename) const
{
    return wxRemoveFile(lockFilename);
}    

// Does this file have a lock? Use a standard lock filename if none given
bool wxFileLockInfo::HasLock(const wxString& filename, const wxString& lockExtension)
{
    wxString lockFilename = filename + wxT(".") + lockExtension;
    return wxFileExists(lockFilename);
}

// Generate a probably-unique session id
wxString wxFileLockInfo::GenerateSessionId()
{
    return DataUtilities::GenerateUUID();
}

// Get the actual lock filename
wxString wxFileLockInfo::GetLockFilename(const wxString& filename, const wxString& lockExtension)
{
    return filename + wxT(".") + lockExtension;
}
