/////////////////////////////////////////////////////////////////////////////
// Name:        dbinstallation.cpp
// Purpose:     Installation utilities for DialogBlocks
// Author:      Julian Smart
// Modified by: 
// Created:     28/10/2007 18:44:15
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/fileconf.h"
#include "wx/progdlg.h"

#include "dbinstallation.h"
#include "anthemionutils.h"

IMPLEMENT_DYNAMIC_CLASS( dbInstallation, wxInstallation )

dbInstallation::dbInstallation()
{
    Init();
}

void dbInstallation::Init()
{
}

/// Find all W.C. distributions in a folder.
/// It returns an array of full archive names, and an array of temporary filenames
/// containing the extracted version.inf files.
bool dbInstallation::FindDistributionsInFolderDB(const wxString& folder, wxArrayString& archives, wxArrayString& infFilenames)
{
    wxString archiveWildcard = wxT("*.zip");
    wxArrayString possibleNames;
    possibleNames.Add(wxT("version.inf"));
    possibleNames.Add(wxT("DialogBlocks/version.inf"));
    possibleNames.Add(wxT("DialogBlocks.app/Contents/MacOS/version.inf"));
    possibleNames.Add(wxT("Contents/MacOS/version.inf"));

    return FindDistributionsInFolder(folder, archives, infFilenames, archiveWildcard, possibleNames);
}

/// Checks for updates and downloads them, if necessary. Returns true if should exit.
bool dbInstallation::CheckForUpdatesDB(wxDistribution& downloadedDist, wxWindow* parent)
{
    long versionNumber = long(dbVERSION_NUMBER * 100);
    wxString webSite = wxT("http://www.dialogblocks.com");
    wxString indexFile = wxString::Format(wxT("distributions_v%d.inf"), (int) dbVERSION_NUMBER_MAJOR);
    wxString extensions = wxT("exe;tar.gz;dmg;deb;rpm");

    int testing = 0;
    pmGetProjectManager().GetConfig()->Read(wxT("General/TestingUpdate"), & testing);
    if (testing != 0)
        versionNumber = 0;

    return CheckForUpdates(versionNumber, webSite, indexFile, extensions, downloadedDist, parent);
}

/// Install the found distribution.
bool dbInstallation::InstallDistribution(wxDistribution& downloadedDist, wxWindow* parent)
{
#ifdef __WXMSW__
    wxString msg;
    msg << downloadedDist.m_name << _(" was downloaded to ") << downloadedDist.m_archiveLocation << wxT(".\n");
    msg << _("The application will now quit, saving files if necessary, and the upgrade will start.\n\n");
    msg << _("Please make a note of the above location so that if there is a problem with the update,\nyou can manually install it.\n\nContinue with the upgrade?");

    if (wxCANCEL == wxMessageBox(msg, wxTheApp->GetAppName(), wxOK|wxCANCEL|wxICON_INFORMATION, parent))
        return false;

    return true;

#elif defined(__WXMAC__)
    wxString msg;
    msg << downloadedDist.m_name << _(" was downloaded to ") << downloadedDist.m_archiveLocation << wxT(".\n");
    msg << _("The application will now quit, saving files if necessary, and the upgrade will be unpackaged for you to\ncopy to an appropriate location.\n\n");
    msg << _("Please make a note of the above location so that if there is a problem with the update,\nyou can manually install it.\n\nContinue with the upgrade?");

    if (wxCANCEL == wxMessageBox(msg, wxTheApp->GetAppName(), wxOK|wxCANCEL|wxICON_INFORMATION, parent))
        return false;

    if (AnthemionFileUtilities::GetExtension(downloadedDist.m_archiveLocation) == wxT("dmg"))
    {
        // wxExecute(downloadedDist.m_archiveLocation);

        return true;
    }
    else
        return false;

#elif defined(__WXGTK__)

    if (AnthemionFileUtilities::GetExtension(downloadedDist.m_archiveLocation) == wxT("deb") && wxFileExists(downloadedDist.m_archiveLocation))
    {
        // sudo dpkg -i file.deb
        wxString msg;
        msg << downloadedDist.m_name << _(" was downloaded to ") << downloadedDist.m_archiveLocation << wxT(".\n\n");
        msg << _("Please quit the program and use your system's package manager to complete the installation,\nfor example by right clicking on the .deb and selecting Install.\n\n");
        msg << _("Or, you can use these commands from a terminal window:") << wxT("\n\n");
        msg << wxT("  cd ") << wxPathOnly(downloadedDist.m_archiveLocation) << wxT("\n");
        msg << wxT("  sudo dpkg -i ") << wxFileNameFromPath(downloadedDist.m_archiveLocation) << wxT("\n");
        
        wxMessageBox(msg, wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, parent);
        return false; // Don't quit app, user can do it
    }
    else if (AnthemionFileUtilities::GetExtension(downloadedDist.m_archiveLocation) == wxT("rpm") && wxFileExists(downloadedDist.m_archiveLocation))
    {
        wxString msg;
        msg << downloadedDist.m_name << _(" was downloaded to ") << downloadedDist.m_archiveLocation << wxT(".\n");
        msg << _("Please quit the program and use your system's package manager to complete the installation,\nfor example by right clicking on the .rpm and selecting Install.\n\n");
        msg << _("Or, you can use these commands from a terminal window:") << wxT("\n\n");
        msg << wxT("  cd ") << wxPathOnly(downloadedDist.m_archiveLocation) << wxT("\n");
        msg << wxT("  sudo rpm -i ") << wxFileNameFromPath(downloadedDist.m_archiveLocation) << wxT("\n\n");
        msg << _("On Fedora:") << wxT("\n\n");
        msg << wxT("  sudo yum update --nogpgcheck ") << wxFileNameFromPath(downloadedDist.m_archiveLocation) << wxT("\n");
        
        wxMessageBox(msg, wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, parent);
        return false; // Don't quit app, user can do it
    }
    else if (AnthemionFileUtilities::GetExtension(downloadedDist.m_archiveLocation) == wxT("gz") && wxFileExists(downloadedDist.m_archiveLocation))
    {
        int ans = wxMessageBox(_("Install locally, into your home directory?"), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);
        if (ans == wxCANCEL)
            return false;

        if (ans == wxYES)
        {
        /* There are 5 steps.
        1) Decompress main tarball.
        2) Untar main tarball.
        3) Decompress data tarball.
        4) Untar data tarball into destination directory.
        5) Create scripts.
            */
            
            // For now, assume we're unarchiving into the user's home directory
            wxString installDir = wxGetHomeDir() + wxFILE_SEP_PATH + wxT("DialogBlocks-");
            installDir << downloadedDist.m_version;

            wxString runnerScript;
            //if (wxDirExists(wxGetHomeDir() + wxT("/bin")))
            //    runnerScript = wxGetHomeDir() + wxT("/bin/dialogblocks");
            //else
            runnerScript = wxGetHomeDir() + wxT("/dialogblocks");

            int noSteps = 5;
            
            int currentStep = 0;

            wxString initialMsg = _("Installing ") + wxTheApp->GetAppName() + _(" into ") + installDir;

            {
                wxProgressDialog progressDialog(_("Installing ") + wxTheApp->GetAppName(), initialMsg, noSteps, parent, wxPD_AUTO_HIDE|wxPD_APP_MODAL);
                
                progressDialog.Update(currentStep, _("Decompressing main archive..."));
                currentStep ++;
                
                // Unarchive to temporary directory so we can copy contents
                wxString tempDir = AnthemionFileUtilities::GetTempDirectory();
                
                wxString tarball = downloadedDist.m_archiveLocation;
                wxStripExtension(tarball);
                
                {
                    wxBusyCursor busy;
                    if (!GUnzipTo(downloadedDist.m_archiveLocation, tarball))
                        return false;
                    
                    progressDialog.Update(currentStep, _("Extracting main archive..."));
                    currentStep ++;
                    
                    if (!UntarTo(tarball, tempDir))
                        return false;
                    
                    // Now we have WritersCafeData.tar.gz and installwc
                    wxString compressedDataTarball = tempDir + wxFILE_SEP_PATH + wxT("DialogBlocksData.tar.gz");
                    
                    wxString dataTarball = compressedDataTarball;
                    wxStripExtension(dataTarball);
                    
                    progressDialog.Update(currentStep, _("Decompressing data archive..."));
                    currentStep ++;
                    
                    if (!GUnzipTo(compressedDataTarball, dataTarball))
                        return false;
                    
                    wxMkdir(installDir);
                    
                    progressDialog.Update(currentStep, _("Extracting data archive..."));
                    currentStep ++;
                    
                    if (!UntarTo(dataTarball, installDir))
                        return false;
                    
                    // Now remove temporary files
                    wxRemoveFile(dataTarball);
                    wxRemoveFile(tempDir + wxFILE_SEP_PATH + wxT("installdb"));
                    
                    progressDialog.Update(currentStep, _("Creating scripts..."));
                    currentStep ++;
                    
                    // Create runner script
                    
                    wxString executablePath = installDir + wxT("/dialogblocks");
                    wxString appName = downloadedDist.m_name;
                    wxString envName = wxT("DIALOGBLOCKSDIR");
                    
                    wxInstallation::CreateRunnerScript(runnerScript, executablePath, appName, envName);
                    
                    // Create desktop entry file
                    wxString entryFile = wxGetHomeDir() + wxT("/Desktop/DialogBlocks-");
                    entryFile << downloadedDist.m_version << wxT(".desktop");
                    
                    wxString iconPath = installDir + wxT("/appicons/dialogblocks32x32.png");
                    
                    wxInstallation::CreateDesktopEntryFile(entryFile, executablePath, iconPath, appName);
                }
            }
            wxString msg;
            msg.Printf(_("The update was installed into %s.\nThe new runner script is %s.\n\nClose the application now?"), installDir.c_str(), runnerScript.c_str());
            int ans = wxMessageBox(msg, wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, parent);
            return (ans == wxYES);
        }
        else
        {
            wxString msg;
            msg << downloadedDist.m_name << _(" was downloaded to ") << downloadedDist.m_archiveLocation << wxT(".\n");
            msg << _("Please unarchive it and run the installdb script, for example:\n\n");
            msg << wxT("  cd ") << wxPathOnly(downloadedDist.m_archiveLocation) << wxT("\n");
            msg << wxT("  tar xvfz ") << wxFileNameFromPath(downloadedDist.m_archiveLocation) << wxT("\n");
            msg << wxT("  ./installdb ") << wxFileNameFromPath(downloadedDist.m_archiveLocation) << wxT("\n\n");
            msg << _("To install the software system-wide, run installwc with sudo or as root.");
            
            wxMessageBox(msg, wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, parent);

            return false; // Don't quit app, user can do it
        }
    }

    return false;
#endif

}
