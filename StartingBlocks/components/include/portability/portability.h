/////////////////////////////////////////////////////////////////////////////
// Name:        portability.h
// Purpose:     Portability class
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-30
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PORTABILITY_H_
#define _PORTABILITY_H_

/*!
 * Portability utilities
 */

class wxPortability
{
public:
    wxPortability() { Init(); }
    wxPortability(const wxPortability& port) { Copy(port); }

    void Init();

    void Copy(const wxPortability& port);
    void operator= (const wxPortability& port) { Copy(port); }

    /// Detect whether we should be running in portable mode.
    /// appDir is initialised with the program directory,
    /// and may be changed to the directory where support files should be found.
    /// Returns false if the user decides to terminate the program
    /// prematurely.
    /// May remove the startup.cnf file if the user decided to restore
    /// the app to non-portable mode.
    bool DetectPortableMode(wxString& appDir);

    /// Write startup.cnf 'bootstrapping' file, which specifies the location of the actual settings file
    bool WriteStartupSettingsFile(const wxString& filename, const wxString& configLocation, const wxString& appSupportFilesLocation,
                                  bool runningFromExternalDrive, const wxString& externalDrive);

    /// Set/get local settings mode where all app settings are stored
    /// in the app installation directory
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


    bool                    m_runningOnExternalDrive;
    bool                    m_localSettingsMode; // Take settings from external drive, whether or not we're running from it
    wxString                m_localSettingsLocation;
    wxString                m_externalDrive; // current notion of external storage

};

#endif
 // _PORTABILITY_H_

