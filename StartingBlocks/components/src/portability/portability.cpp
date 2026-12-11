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

#include "pch/pch.h"

#include "wx/utils.h"
#include "wx/filename.h"
#include "wx/fileconf.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#include "fileutils/fileutils.h"
#include "portability/portability.h"
#include "portability/driveselectiondlg.h"

void wxPortability::Init()
{
    m_runningOnExternalDrive = false;
    m_localSettingsMode = false;
}

void wxPortability::Copy(const wxPortability& port)
{
    m_runningOnExternalDrive = port.m_runningOnExternalDrive;
    m_localSettingsMode = port.m_localSettingsMode;
    m_localSettingsLocation = port.m_localSettingsLocation;
    m_externalDrive = port.m_externalDrive;
}

/// Detect whether we should be running in portable mode.
/// appDir is initialised with the program directory,
/// and may be changed to the directory where support files should be found.
/// Returns false if the user decides to terminate the program
/// prematurely.
/// May remove the startup.cnf file if the user decided to restore
/// the app to non-portable mode.
bool wxPortability::DetectPortableMode(wxString& appDir)
{
    // Try reading startup.cnf for important initial settings
    wxString initialSettings = appDir + wxFILE_SEP_PATH + wxT("startup.cnf");
    if (wxFileExists(initialSettings))
    {
        wxString actualConfigLocation;
        wxString drive;
        wxString appSupportFilesLocation;

        {
            wxFileConfig initialConfig(wxEmptyString, wxEmptyString, initialSettings, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

            initialConfig.Read(wxT("Settings/ConfigLocation"), & actualConfigLocation);

            // For resetting m_appDir to a known path containing associated files
            initialConfig.Read(wxT("Settings/AppSupportFilesDir"), & appSupportFilesLocation);

            initialConfig.Read(wxT("Settings/RunningFromExternalDrive"), & m_runningOnExternalDrive);
            initialConfig.Read(wxT("Settings/ExternalDrive"), & m_externalDrive);

            // For PortableApps.com compatibility, we'd have an entry like this:
            // ConfigLocation=%APPDIR%/../Data
            actualConfigLocation.Replace(wxT("%APPDIR%"), appDir);
            appSupportFilesLocation.Replace(wxT("%APPDIR%"), appDir);

            if (wxIsAbsolutePath(actualConfigLocation))
            {
                wxFileName fname(actualConfigLocation);
                fname.Normalize();
                actualConfigLocation = fname.GetFullPath();
            }

            if (wxIsAbsolutePath(appSupportFilesLocation))
            {
                wxFileName fname(appSupportFilesLocation);
                fname.Normalize();
                appSupportFilesLocation = fname.GetFullPath();

                appDir = appSupportFilesLocation;
                SetLocalSettingsLocation(appDir + wxFILE_SEP_PATH + wxT("settings.cnf"));
            }
        }

        // Find the external drive to use
        if (m_runningOnExternalDrive)
        {
            /// Try to get a volume (drive) from the filename, return true if successful.
            if (FileUtilities::GetVolumeFromFilename(initialSettings, drive))
            {
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
            else if (appDir.Find(wxT("/Applications/")) != wxNOT_FOUND)
            {
                drive = appDir.Left(appDir.Find(wxT("/Applications/")));
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
            else
            {
                wxDriveSelectionDialog dlg(m_externalDrive, NULL);
                dlg.SetCanIgnoreDrive(false);
                int ans = dlg.ShowModal();

                if (ans == wxID_CANCEL)
                {
                    return false;
                }
                else
                {
                    drive = dlg.GetDrive();
                    SetExternalDrive(drive);
                    SetLocalSettingsMode(true);
                }
            }
        }
        else
        {
            // Also, if drive not found, give user an option to remove local startup.cnf to restore
            // the app back to normal use.
            if (drive.IsEmpty())
            {
                wxDriveSelectionDialog dlg(m_externalDrive, NULL);
                int ans = dlg.ShowModal();

                if (ans == wxID_CANCEL)
                {
                    return false;
                }

                if (ans == wxDriveSelectionDialog::ID_DRIVESELECTIONDIALOG_NOTREQUIRED)
                {
                    wxRemoveFile(initialSettings);

                    SetLocalSettingsMode(false);
                    SetExternalDrive(wxEmptyString);
                    actualConfigLocation = wxEmptyString;
                }
                else
                {
                    drive = dlg.GetDrive();
                    SetExternalDrive(drive);
                    SetLocalSettingsMode(true);
                }
            }
            else
            {
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
        }

        if (!actualConfigLocation.IsEmpty())
        {
            if (!wxIsAbsolutePath(actualConfigLocation) && !drive.IsEmpty())
            {
                actualConfigLocation = FileUtilities::AppendPaths(drive, actualConfigLocation);
            }

            if (!wxDirExists(wxPathOnly(actualConfigLocation)))
                FileUtilities::MkDirRecursively(wxPathOnly(actualConfigLocation));

            SetLocalSettingsLocation(actualConfigLocation);
        }
    }

    return true;
}

/// Write startup.cnf 'bootstrapping' file, which specifies the location of the actual settings file
bool wxPortability::WriteStartupSettingsFile(const wxString& filename, const wxString& configLocation, const wxString& appSupportFilesLocation,
                                             bool runningFromExternalDrive, const wxString& externalDrive)
{
    wxLogNull logNull;
    wxFileOutputStream stream(filename);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream);
        textStream << wxT("[Settings]\n");

        textStream << wxT("ConfigLocation=") << configLocation << wxT("\n");

        if (!appSupportFilesLocation.IsEmpty())
            textStream << wxT("AppSupportFilesDir=") << appSupportFilesLocation << wxT("\n");

        textStream << wxT("RunningFromExternalDrive=");
        if (runningFromExternalDrive)
            textStream << wxT("1");
        else
            textStream << wxT("0");
        textStream << wxT("\n");
        if (!externalDrive.IsEmpty())
            textStream << wxT("ExternalDrive=") << externalDrive << wxT("\n");

        return true;
    }
    else
        return false;
}
