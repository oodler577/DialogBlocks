/////////////////////////////////////////////////////////////////////////////
// Name:        installation.cpp
// Purpose:     Installation utilities
// Author:      Julian Smart
// Modified by:
// Created:     28/10/2007 18:44:15
// RCS-ID:
// Copyright:   (c) Anthemion Software Ltd.
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/zstream.h"
#include "wx/tarstrm.h"
#include "wx/fileconf.h"
#include "wx/progdlg.h"
#include "wx/tokenzr.h"
#include "wx/txtstrm.h"
#include "wx/busyinfo.h"
#include "wx/ptr_scpd.h"
#include "wx/filename.h"

#include "internet/download.h"
#include "update/installation.h"
#include "update/downloadselectiondlg.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"

wxDECLARE_SCOPED_PTR(wxZipEntry, wxZipEntryPtr__)
wxDEFINE_SCOPED_PTR (wxZipEntry, wxZipEntryPtr__)

IMPLEMENT_DYNAMIC_CLASS( wxInstallation, wxObject )

wxInstallation::wxInstallation()
{
    Init();
}

void wxInstallation::Init()
{
}

/// Find all distributions in a folder.
/// It returns an array of full archive names, and an array of temporary filenames
/// containing the extracted version.inf files.
bool wxInstallation::FindDistributionsInFolder(const wxString& folder, wxArrayString& archives, wxArrayString& infFilenames,
                                               const wxString& archiveWildcard, const wxArrayString& possibleIndexLocations)
{
    wxDir dir;

    wxArrayString files;
    dir.GetAllFiles(folder, & files, archiveWildcard, wxDIR_FILES);
    if (files.GetCount() > 0)
    {
        size_t i;
        for (i = 0; i < files.GetCount(); i ++)
        {
            wxString infFilename = FileUtilities::GetTempDirectory() + wxFILE_SEP_PATH;
            infFilename += wxString::Format(wxT("version_%d.inf"), i+1);

            wxString archive = /* folder + wxFILE_SEP_PATH + */ files[i];
            // If a inf file associated with it, we know we've found a distribution.
            if (wxFileExists(archive + wxT(".inf")))
            {
                if (wxCopyFile(archive + wxT(".inf"), infFilename))
                {
                    archives.Add(archive);
                    infFilenames.Add(infFilename);
                }
            }
            else
            {
                //  Extract from zip file
                wxFFileInputStream inputStr(archive);
                if (inputStr.Ok())
                {
                    size_t j;
                    for (j = 0; j < possibleIndexLocations.GetCount(); j++)
                    {
                        wxZipInputStream zipStr(inputStr);

                        wxString infName = possibleIndexLocations[j];
                        wxZipEntry* zipEntry = FindEntry(zipStr, infName);
                        if (zipEntry)
                        {
                            if (CopyEntryToFile(zipStr, infFilename, zipEntry))
                            {
                                archives.Add(archive);
                                infFilenames.Add(infFilename);
                            }
                            break;
                        }
                    }
                }
            }
        }
        return (archives.GetCount() > 0);
    }
    else
        return false;
}

/// Gets information about latest distributions on web
bool wxInstallation::FindDistributionsOnWeb(const wxString& webSite, const wxString& distributionsIndex,
                                            const wxString& validExtensions, wxDistributionArray& distributions,
                                            wxWindow* parentWindow)
{
    wxWindowDisabler disableWindows;

    if (!parentWindow)
        parentWindow = wxTheApp->GetTopWindow();

    wxBusyInfo busyInfo(_("Checking web site for updates..."), parentWindow);

    wxString indexFile = webSite + wxT("/") + distributionsIndex;
    wxString destination = FileUtilities::GetTempDirectory() + wxT("/") + distributionsIndex;

    // Download results as a file:
    if (DownloadFileQuietly(indexFile, destination, parentWindow) && wxFileExists(destination))
    {
        wxArrayString distributionFiles;

        {
            wxFileConfig config(wxEmptyString, wxEmptyString, destination, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
            config.SetPath(wxT("Distributions"));

            long idx;
            wxString key;
            if (config.GetFirstEntry(key, idx))
            {
                do
                {
                    wxString value;
                    if (config.Read(key, & value))
                    {
                        if (validExtensions.Find(FileUtilities::GetExtension(value)) != wxNOT_FOUND)
                            distributionFiles.Add(value);
                    }
                }
                while (config.GetNextEntry(key, idx));
            }
        }

        // Download the .inf file for each distribution
        size_t i;
        for (i = 0; i < distributionFiles.GetCount(); i++)
        {
            wxString archive = distributionFiles[i];
            wxString archiveURL = webSite + wxT("/") + archive;
            wxString archiveInfURL = archiveURL + wxT(".inf");
            wxString destinationInf = FileUtilities::GetTempDirectory() + wxT("/") + archive + wxT(".inf");
            //wxPrintf(wxT("Looking for config %s\n"), destinationInf.c_str());
            if (DownloadFileQuietly(archiveInfURL, destinationInf, parentWindow) && wxFileExists(destinationInf))
            {
                //wxPrintf(wxT("Downloaded config %s\n"), destinationInf.c_str());
                wxDistribution dist;
                if (dist.ReadFromConfigFile(destinationInf))
                {
                    //wxPrintf(wxT("Read config %s\n"), destinationInf.c_str());
                    dist.m_archiveLocation = archiveURL;
                    distributions.Add(dist);
                }

                wxRemoveFile(destinationInf);
            }
        }

        wxRemoveFile(destination);

        return true;
    }
    else
        return false;
}

/// Clean config or other files
bool wxInstallation::CleanUpFilenames(wxArrayString& filenames)
{
    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxRemoveFile(filenames[i]);
    }

    return true;
}

/// Get the zip entry for the given filename
wxZipEntry* wxInstallation::FindEntry(wxZipInputStream& stream, const wxString& filename)
{
    wxZipEntry* zipEntry = NULL;
    while (true)
    {
        if (zipEntry)
        {
            delete zipEntry;
        }
        zipEntry = stream.GetNextEntry();
        if (!zipEntry)
            break;
        else
        {
            wxString zipFile = zipEntry->GetInternalName();
            if (zipFile == filename)
                return zipEntry;
        }
    }
    return NULL;
}

/// Copy a fixed size of data from an input stream to an output stream,
/// using a buffer to speed it up.
bool wxInstallation::BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size)
{
    return FileUtilities::BufferedCopy(inStream, outStream, size);
}

/// Copy stream to new file
bool wxInstallation::CopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size)
{
    return FileUtilities::CopyStreamToFile(stream, filename, size);
}

/// Copy entry to new file
bool wxInstallation::CopyEntryToFile(wxZipInputStream& stream, const wxString& filename, wxZipEntry* entry)
{
    stream.OpenEntry(*entry);

    return CopyStreamToFile(stream, filename, stream.GetSize());
}

/// Unarchive to the given folder
bool wxInstallation::UnzipTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog)
{
    int i = 0;
    wxFFileInputStream inputStr(archive);
    if (inputStr.Ok())
    {
        wxZipInputStream zipStr(inputStr);
        if (!zipStr.IsOk())
            return false;
#if 1
        // Using scoped pointers instead of deleting, in case it makes any difference.
        // Also ensures the last entry is deleted.
        wxZipEntryPtr__ entryPtr;

        while (zipStr.IsOk())
        {
            entryPtr.reset(zipStr.GetNextEntry());
            wxZipEntry* zipEntry = entryPtr.get();
            if (!zipEntry)
                break;
            else if (!zipEntry->IsDir())
            {
                wxString zipFile = zipEntry->GetInternalName();

                if (progressDialog)
                {
                    wxString msg(wxString::Format(_("Writing %s"), zipFile.c_str()));
                    if (!progressDialog->Update(i, msg))
                    {
                        // Aborting on user request
                        return false;
                    }
                }

                // Extract to destination

                wxString destFilename = destinationFolder + wxFILE_SEP_PATH + zipFile;
                zipStr.OpenEntry(*zipEntry);

                // TODO: for Unix, will need to make binaries executable.
                // May also be permission issues.

                wxString path = wxPathOnly(destFilename);
                if (!wxDirExists(path))
                    FileUtilities::MkDirRecursively(path);

                if (!CopyStreamToFile(zipStr, destFilename, zipStr.GetSize()))
                {
                    return false;
                }
            }
            i ++;
        }
#else
        wxZipEntry* zipEntry = NULL;
        while (zipStr.IsOk())
        {
            if (zipEntry)
            {
                delete zipEntry;
            }
            zipEntry = zipStr.GetNextEntry();
            if (!zipEntry)
                break;
            else if (!zipEntry->IsDir())
            {
                wxString zipFile = zipEntry->GetInternalName();

                if (progressDialog)
                {
                    wxString msg(wxString::Format(_("Writing %s"), zipFile.c_str()));
                    if (!progressDialog->Update(i, msg))
                    {
                        // Aborting on user request
                        delete zipEntry;
                        return false;
                    }
                }

                // Extract to destination

                wxString destFilename = destinationFolder + wxFILE_SEP_PATH + zipFile;
                zipStr.OpenEntry(*zipEntry);

                // TODO: for Unix, will need to make binaries executable.
                // May also be permission issues.

                wxString path = wxPathOnly(destFilename);
                if (!wxDirExists(path))
                    FileUtilities::MkDirRecursively(path);

                if (!CopyStreamToFile(zipStr, destFilename, zipStr.GetSize()))
                {
                    delete zipEntry;
                    return false;
                }
            }
            i ++;
        }
#endif
    }

    return true;
}

/// Get the number of entries in the zip file
int wxInstallation::GetZipEntryCount(const wxString& filename)
{
    wxFFileInputStream inputStr(filename);
    if (inputStr.Ok())
    {
        wxZipInputStream zipStr(inputStr);
        return zipStr.GetTotalEntries();
    }
    else
        return 0;
}

/// Unarchive to the given folder, optionally notifying the progress dialog
bool wxInstallation::GUnzipTo(const wxString& archive, const wxString& destinationFile)
{
    wxFFileInputStream inputStream(archive);
    wxZlibInputStream zStream(inputStream);
    wxFFileOutputStream outputStream(destinationFile);

    return FileUtilities::BufferedCopy(zStream, outputStream);
}

/// Unarchive to the given folder, optionally notifying the progress dialog
bool wxInstallation::UntarTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog)
{
    int i = 0;
    wxFFileInputStream inputStr(archive);
    if (inputStr.Ok())
    {
        wxTarInputStream tarStr(inputStr);

        wxTarEntry* tarEntry = NULL;
        while (true)
        {
            if (tarEntry)
            {
                delete tarEntry;
            }
            tarEntry = tarStr.GetNextEntry();
            if (!tarEntry)
                break;
            else
            {
                if (tarEntry->GetTypeFlag() == wxTAR_REGTYPE)
                {
                    wxString tarFile = tarEntry->GetInternalName();


                    if (progressDialog)
                    {
                        wxString msg(wxString::Format(_("Writing %s"), tarFile.c_str()));
                        if (!progressDialog->Update(i, msg))
                        {
                            // Aborting on user request
                            delete tarEntry;
                            return false;
                        }
                    }

                    // Extract to destination

                    wxString destFilename = destinationFolder + wxFILE_SEP_PATH + tarFile;
                    tarStr.OpenEntry(*tarEntry);

                    wxString path = wxPathOnly(destFilename);
                    if (!wxDirExists(path))
                        FileUtilities::MkDirRecursively(path);

                    if (!CopyStreamToFile(tarStr, destFilename, tarStr.GetSize()))
                    {
                        delete tarEntry;
                        return false;
                    }
                    else
                    {
#ifdef __UNIX__
                        FileUtilities::Chmod(destFilename, tarEntry->GetMode());
#endif
                    }
                }

                i ++;
            }
        }
    }

    return true;
}

/// Copy to the given folder, optionally notifying the progress dialog.
/// relativeTo is the folder to be substracted from each file to determine the relative path for the destination file.
bool wxInstallation::CopyTo(const wxString& relativeTo, const wxArrayString& files, const wxString& destinationFolder, wxProgressDialog* progressDialog)
{
    size_t i;
    for (i = 0; i < files.GetCount(); i++)
    {
        wxString sourceFile = files[i];

        wxFileName fname(sourceFile);
        fname.MakeRelativeTo(relativeTo);
        wxString relativeFile = fname.GetFullPath();

        wxString destFilename = destinationFolder + wxFILE_SEP_PATH + relativeFile;

        wxString path = wxPathOnly(destFilename);

        if (progressDialog)
        {
            wxString msg(wxString::Format(_("Writing %s"), relativeFile.c_str()));
            if (!progressDialog->Update(i, msg))
            {
                // Aborting on user request
                return false;
            }
        }

        if (!wxDirExists(path))
            FileUtilities::MkDirRecursively(path);

        if (!wxCopyFile(sourceFile, destFilename))
            return false;
    }

    return true;
}


/// Write a Windows auto-run file
bool wxInstallation::WriteWindowsAutoRunFile(const wxString& filename, const wxString& executable, const wxString& icon, const wxString& label)
{
    wxFileOutputStream stream(filename);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream);
        textStream << wxT("[autorun]\n");

        if (!executable.IsEmpty())
            textStream << wxT("open=") << executable << wxT("\n");

        if (!icon.IsEmpty())
            textStream<< wxT("icon=") << icon << wxT("\n");

        if (!label.IsEmpty())
            textStream<< wxT("label=") << label << wxT("\n");
        return true;
    }
    else
        return false;
}

/// Write startup.cnf 'bootstrapping' file, which specifies the location of the actual settings file
bool wxInstallation::WriteStartupSettingsFile(const wxString& filename, const wxString& configLocation, bool runningFromExternalDrive, const wxString& externalDrive)
{
    wxLogNull logNull;
    wxFileOutputStream stream(filename);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream);
        textStream << wxT("[Settings]\n");
        textStream << wxT("ConfigLocation=") << configLocation << wxT("\n");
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

/// Create Unix runner script
bool wxInstallation::CreateRunnerScript(const wxString& scriptPath, const wxString& executablePath,
                                        const wxString& appName, const wxString& envName)
{
    {
        wxString path = wxPathOnly(scriptPath);
        if (!wxDirExists(path))
            FileUtilities::MkDirRecursively(path);

        wxFFileOutputStream stream(scriptPath);
        wxTextOutputStream textStream(stream);

        textStream << wxT("#!/bin/sh\n");
        textStream << wxT("# A script to run ") << appName << wxT("\n");
        textStream << wxT("export ") << envName << wxT("=") << wxPathOnly(executablePath) << wxT("\n");
        textStream << wxT("$") << envName << wxT("/") << wxFileNameFromPath(executablePath) << wxT(" $*\n");
    }

#ifdef __UNIX__
    int mode = (wxS_IXUSR | wxS_IXGRP) | FileUtilities::GetFileMode(wxEmptyString);
    FileUtilities::Chmod(scriptPath, mode);
#endif

    return wxFileExists(scriptPath);
}

/// Create Unix entry file
bool wxInstallation::CreateDesktopEntryFile(const wxString& entryPath, const wxString& executablePath, const wxString& iconPath,
                                            const wxString& appName)
{
    {
        wxString path = wxPathOnly(entryPath);
        if (!wxDirExists(path))
            FileUtilities::MkDirRecursively(path);

        wxFFileOutputStream stream(entryPath);
        wxTextOutputStream textStream(stream);

        textStream << wxT("[Desktop Entry]\n");
        textStream << wxT("Encoding=UTF-8\n");
        textStream << wxT("Version=1.0\n");
        textStream << wxT("Type=Application\n");
        textStream << wxT("Terminal=false\n");
        textStream << wxT("Exec=") << executablePath << wxT("\n");
        textStream << wxT("Icon=") << iconPath << wxT("\n");
        textStream << wxT("Name=") << appName << wxT("\n");
    }

#ifdef __UNIX__
    int mode = FileUtilities::GetFileMode(wxEmptyString);
    FileUtilities::Chmod(entryPath, mode);
#endif

    return wxFileExists(entryPath);
}

/// Downloads a given URL to a local file asychronously, showing a dialog.
/// The function returns only when the file has downloaded or an error happened.
bool wxInstallation::DownloadFile(const wxString& url, const wxString& destination, wxWindow* parentWindow, const wxString& msg)
{
#ifdef __WXDEBUG__
    if (wxFileExists(destination))
        return true;
#endif

    if (!parentWindow)
        parentWindow = wxTheApp->GetTopWindow();

    wxFileOutputStream stream(destination);
    wxDownloadDialog dlg;
    if (!dlg.Create(url, &stream, msg, wxEmptyString,
        parentWindow))
        return false;

    if (dlg.ShowModal() == wxDRF_FAILED)
    {
        // wxLogError(_("Sorry, could not download '%s'."), url.c_str());
        return false;
    }

    if (dlg.GetReturnCode() == wxDRF_USER_ABORTED)
        return false;

    return true;
}

/// Downloads a given URL to a local file asychronously, showing a dialog.
/// The function returns only when the file has downloaded or an error happened.
bool wxInstallation::DownloadFileQuietly(const wxString& url, const wxString& destination, wxWindow* parentWindow, const wxString& msg)
{
    if (!parentWindow)
        parentWindow = wxTheApp->GetTopWindow();

    wxFileOutputStream stream(destination);
    wxDownloadQuietly dlg;
    if (!dlg.Create(url, &stream, msg, wxEmptyString,
        parentWindow))
        return false;

    if (dlg.FakeShowModal() == wxDRF_FAILED)
    {
        // wxLogError(_("Sorry, could not download '%s'."), url.c_str());
        return false;
    }

    if (dlg.GetReturnCode() == wxDRF_USER_ABORTED)
        return false;

    return true;
}

/// Checks for updates and downloads them, if necessary. Returns true if should exit.
bool wxInstallation::CheckForUpdates(long currentVersionInt, const wxString& webSite, const wxString& indexFile, const wxString& distributionExtensions, wxDistribution& downloadedDist, wxWindow* parent)
{
    wxDistributionArray distributions;

    if (!FindDistributionsOnWeb(webSite, indexFile, distributionExtensions, distributions, parent))
    {
        wxMessageBox(_("Sorry, could not download the index of distributions."), wxGetTranslation(wxTheApp->GetAppName()), wxICON_EXCLAMATION|wxOK, parent);
        return false;
    }

    if (distributions.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, could not find any updates to download."), wxGetTranslation(wxTheApp->GetAppName()), wxICON_EXCLAMATION|wxOK, parent);
        return false;
    }

    // Find a suitable distribution for this platform
    wxArrayInt indices;

    int majorVersion = 0, minorVersion = 0;
    wxOperatingSystemId versionId = wxGetOsVersion(& majorVersion, & minorVersion);

    size_t i;
    for (i = 0; i < distributions.GetCount(); i++)
    {
        wxDistribution& dist = distributions[i];
        const wxString& platform = dist.m_platform;
        double versionNumber = DataUtilities::LocaleIndependentStringToDouble(dist.m_version);

        // Version comparison can succeed erroneously for some reason, so use integer comparison.
        // Note that the problem can happen ONLY in release mode, so can escape our attention easily
        // See: http://www.learncpp.com/cpp-tutorial/35-relational-operators-comparisons/

        long versionNumberInt = long((versionNumber * 100) + 0.5);

#if 0
        wxMessageBox(wxString::Format(wxT("Found version is %ld, current version is %ld"), versionNumberInt, currentVersionInt));
#endif
        if (versionNumberInt > currentVersionInt)
        {
#ifdef __WXMSW__

            if (platform == wxT("Windows"))
            {
                if (versionId == wxOS_WINDOWS_9X)
                {
                    if (!dist.m_unicode)
                    {
                        indices.Add(i);
                    }
                }
                else
                {
                    if (dist.m_unicode)
                    {
                        indices.Add(i);
                    }
                }
            }

#elif defined(__WXMAC__)

            wxUnusedVar(versionId);
            if (platform.Find(wxT("Mac")) != wxNOT_FOUND)
            {
                indices.Add(i);
            }

#elif defined(__WXGTK__)
            // wxPrintf(wxT("Looking at %s\n"), platform.c_str()));

            if (versionId == wxOS_UNIX_SOLARIS && (platform.Find(wxT("Solaris")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_LINUX && (platform.Find(wxT("Linux")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_FREEBSD && (platform.Find(wxT("FreeBSD")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_NETBSD && (platform.Find(wxT("NetBSD")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_OPENBSD && (platform.Find(wxT("OpenBSD")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_AIX && (platform.Find(wxT("AIX")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }
            else if (versionId == wxOS_UNIX_HPUX && (platform.Find(wxT("HP/UX")) != wxNOT_FOUND))
            {
                indices.Add(i);
            }

#endif
        }
    }

    if (indices.GetCount() == 0)
    {
        wxMessageBox(_("There are currently no upgrades available."), wxGetTranslation(wxTheApp->GetAppName()), wxICON_EXCLAMATION|wxOK, parent);
        return false;

    }
    else
    {
        // Select a download

        wxDistributionArray applicableDistributions;
        size_t i;
        for (i = 0; i < indices.GetCount(); i++)
            applicableDistributions.Add(distributions[indices[i]]);

        wxDownloadSelectionDialog selectionDialog(& applicableDistributions, parent);
        if (selectionDialog.ShowModal() == wxID_OK && selectionDialog.GetSelection() != wxNOT_FOUND)
        {
            downloadedDist = applicableDistributions[selectionDialog.GetSelection()];
        }
        else
            return false;

        // Now download the file

        wxString downloadedFile = FileUtilities::GetTempDirectory() + wxFILE_SEP_PATH + wxFileNameFromPath(downloadedDist.m_archiveLocation);

        if (DownloadFile(downloadedDist.m_archiveLocation, downloadedFile, parent))
        {
            // Change the m_archiveLocation to the location of the downloaded distribution.
            downloadedDist.m_archiveLocation = downloadedFile;

            return true;
        }
        else
            return false;
    }

    return false;
}

/*!
 * Stores information about a particular distribution
 */

void wxDistribution::Init()
{
    m_bits = 32;
    m_unicode = true;
}

void wxDistribution::Copy(const wxDistribution& dist)
{
    m_bits = dist.m_bits;
    m_unicode = dist.m_unicode;
    m_name = dist.m_name;
    m_product = dist.m_product;
    m_platform = dist.m_platform;
    m_version = dist.m_version;
    m_variant = dist.m_variant;
    m_description = dist.m_description;
    m_buildDate = dist.m_buildDate;
    m_archiveLocation = dist.m_archiveLocation;
    m_releaseNotesUrl = dist.m_releaseNotesUrl;
}

bool wxDistribution::operator== (const wxDistribution& dist) const
{
    return (m_bits == dist.m_bits && m_unicode == dist.m_unicode && m_name == dist.m_name && m_product == dist.m_product &&
        m_platform == dist.m_platform && m_version == dist.m_version && m_description == dist.m_description &&
        m_buildDate == dist.m_buildDate && m_archiveLocation == dist.m_archiveLocation &&
        m_releaseNotesUrl == dist.m_releaseNotesUrl);
}

bool wxDistribution::ReadFromConfigFile(wxFileConfig& config, const wxString& path)
{
    if (!config.Read(path + wxT("/Name"),& m_name))
        return false;

    config.Read(path + wxT("/Product"),& m_product);
    config.Read(path + wxT("/Version"),& m_version);

    config.Read(path + wxT("/Platform"),& m_platform);
    config.Read(path + wxT("/Variant"),& m_variant);

    int intUnicode = 0;
    config.Read(path + wxT("/Unicode"),& intUnicode);
    m_unicode = (intUnicode != 0);

    config.Read(path + wxT("/BuildDate"),& m_buildDate);
    config.Read(path + wxT("/Description"),& m_description);
    config.Read(path + wxT("/Bits"),& m_bits);

    config.Read(path + wxT("/Location"),& m_archiveLocation);

    config.Read(path + wxT("/ReleaseNotesUrl"),& m_releaseNotesUrl);

    return true;
}

bool wxDistribution::ReadFromConfigFile(const wxString& filename, const wxString& path)
{
    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return ReadFromConfigFile(config, path);
}

static void wxDistAddText(wxString& s, const wxString& text)
{
    if (!text.IsEmpty())
    {
        if (!s.IsEmpty())
            s << wxT(" ");
        s << text;
    }
}

wxString wxDistribution::MakeName(int flags) const
{
    wxString name;

    if (flags & wxDIST_NAME)
        wxDistAddText(name, m_name);

    if (flags & wxDIST_PACKAGE)
    {
        wxString packageName;
        wxString fname, ext, p;
        wxFileName::SplitPath(m_archiveLocation, & p, & fname, & ext);
        ext = ext.Lower();

        if (ext == wxT("exe"))
            packageName = wxT("Setup");
        else if (ext == wxT("zip"))
            packageName = wxT("Zip");
        else if (ext == wxT("gz"))
            packageName = wxT("Tarball");
        else if (ext == wxT("rpm"))
            packageName = wxT("RPM Package");
        else if (ext == wxT("deb"))
            packageName = wxT("Debian Package");
        else if (ext == wxT("dmg"))
            packageName = wxT("Disk Image");

        if (!packageName.IsEmpty())
            wxDistAddText(name, packageName);
    }

    if (flags & wxDIST_PLATFORM)
        wxDistAddText(name, wxString(_("for")) + wxT(" ") + m_platform);

    if (flags & wxDIST_BITS)
    {
        wxString bits;
        if (m_bits == 32)
            bits = wxT("32-bit");
        else if (m_bits == 64)
            bits = wxT("64-bit");
        if (!bits.IsEmpty())
            wxDistAddText(name, bits);
    }

    if (flags & wxDIST_UNICODE)
    {
        wxString text;
        if (m_unicode)
            text << _("Unicode");
        else
            text << _("Ansi");

        wxDistAddText(name, text);
    }

    if (flags & wxDIST_VARIANT)
    {
        //wxPrintf(wxT("%s: wxDIST_VARIANT; m_variant = %s\n"), m_name.c_str(), m_variant.c_str());
        if (!m_variant.IsEmpty())
            wxDistAddText(name, m_variant);
    }

    if (flags & wxDIST_BUILD_DATE)
    {
        if (!m_buildDate.IsEmpty())
            wxDistAddText(name, wxString(_("built")) + m_buildDate);
    }

    return name;
}

#include "wx/arrimpl.cpp"
WX_DEFINE_OBJARRAY(wxDistributionArray);
