/////////////////////////////////////////////////////////////////////////////
// Name:        installation.h
// Purpose:     Installation utilities
// Author:      Julian Smart
// Modified by: 
// Created:     28/10/2007 18:44:15
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_INSTALLATION_H_
#define _ANTHEMION_INSTALLATION_H_

class wxFileConfig;
class wxProgressDialog;
class wxDistribution;
class wxDistributionArray;
class wxZipEntry;
class wxZipInputStream;

/*!
 * wxInstallation class declaration
 */

class wxInstallation: public wxObject
{    
    DECLARE_DYNAMIC_CLASS( wxInstallation )

public:
    /// Constructors
    wxInstallation();

    /// Initialises member variables
    void Init();

    /// Find all distributions in a folder.
    /// It returns an array of full archive names, and an array of temporary filenames
    /// containing the extracted version.inf files.
    static bool FindDistributionsInFolder(const wxString& folder, wxArrayString& archives, wxArrayString& infFilenames,
                                          const wxString& archiveWildcard, const wxArrayString& possibleIndexLocations);

    /// Gets information about latest distributions on web
    static bool FindDistributionsOnWeb(const wxString& webSite, const wxString& distributionsIndex,
                                            const wxString& validExtensions, wxDistributionArray& distributions,
                                            wxWindow* parentWindow = NULL);

    /// Clean config or other files
    static bool CleanUpFilenames(wxArrayString& filenames);

    /// Get the zip entry for the given filename
    static wxZipEntry* FindEntry(wxZipInputStream& stream, const wxString& filename);

    /// Copy a fixed size of data from an input stream to an output stream,
    /// using a buffer to speed it up.
    static bool BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size);

    /// Copy stream to new file
    static bool CopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size);

    /// Copy entry to new file
    static bool CopyEntryToFile(wxZipInputStream& stream, const wxString& filename, wxZipEntry* entry);

    /// Unarchive to the given folder, optionally notifying the progress dialog
    static bool UnzipTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog = NULL);

    /// Unarchive to the given file
    static bool GUnzipTo(const wxString& archive, const wxString& destinationFile);

    /// Unarchive to the given folder, optionally notifying the progress dialog
    static bool UntarTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog = NULL);

    /// Copy to the given folder, optionally notifying the progress dialog.
    /// relativeTo is the folder to be substracted from each file to determine the relative path for the destination file.
    static bool CopyTo(const wxString& relativeTo, const wxArrayString& files, const wxString& destinationFolder, wxProgressDialog* progressDialog = NULL);

    /// Get the number of entries in the zip file
    static int GetZipEntryCount(const wxString& filename);

    /// Write a Windows auto-run file
    static bool WriteWindowsAutoRunFile(const wxString& filename, const wxString& executable, const wxString& icon = wxEmptyString, const wxString& label = wxEmptyString);

    /// Write startup.cnf 'bootstrapping' file, which specifies the location of the actual settings file
    static bool WriteStartupSettingsFile(const wxString& filename, const wxString& configLocation, bool runningFromExternalDrive, const wxString& externalDrive = wxEmptyString);

    /// Downloads a given URL to a local file asychronously, showing a dialog.
    /// The function returns only when the file has downloaded or an error happened.
    static bool DownloadFile(const wxString& url, const wxString& destination, wxWindow* parentWindow, const wxString& msg = _("Downloading File"));

    /// Downloads a given URL to a local file asychronously, showing no dialog.
    /// The function returns only when the file has downloaded or an error happened.
    static bool DownloadFileQuietly(const wxString& url, const wxString& destination, wxWindow* parentWindow, const wxString& msg = _("Downloading File"));

    /// Checks for updates and downloads them, if necessary. Returns true if found and downloaded a distribution.
    /// currentVersionInt is a number such as 159 (for 1.59)
    static bool CheckForUpdates(long currentVersionInt, const wxString& webSite, const wxString& indexFile, const wxString& distributionExtensions, wxDistribution& downloadedDist, wxWindow* parent);

    /// Create Unix runner script
    static bool CreateRunnerScript(const wxString& scriptPath, const wxString& executablePath,
                                   const wxString& appName, const wxString& envName);

    /// Create Unix entry file
    static bool CreateDesktopEntryFile(const wxString& entryPath, const wxString& executablePath, const wxString& iconPath, const wxString& appName);
};

/*!
 * Stores information about a particular distribution
 */

#define wxDIST_PRODUCT      0x0001
#define wxDIST_PLATFORM     0x0002
#define wxDIST_VARIANT      0x0004
#define wxDIST_BUILD_DATE   0x0008
#define wxDIST_NAME         0x0010
#define wxDIST_BITS         0x0020
#define wxDIST_UNICODE      0x0040
#define wxDIST_VERSION      0x0080
#define wxDIST_PACKAGE      0x0100

#define wxDIST_DEFAULT (wxDIST_NAME|wxDIST_BITS|wxDIST_VARIANT)

class wxDistribution: public wxObject
{
public:

    wxDistribution(const wxDistribution& dist) { Copy(dist); }

    wxDistribution() { Init(); }

    void Copy(const wxDistribution& dist);

    void operator= (const wxDistribution& dist) { Copy(dist); }
    bool operator== (const wxDistribution& dist) const;

    void Init();

    bool ReadFromConfigFile(wxFileConfig& config, const wxString& path = wxT("Info"));
    bool ReadFromConfigFile(const wxString& filename, const wxString& path = wxT("Info"));

    wxString MakeName(int flags = wxDIST_DEFAULT) const;

    wxString    m_product;
    wxString    m_name;
    wxString    m_version;
    wxString    m_platform;
    wxString    m_variant;
    wxString    m_description;
    wxString    m_buildDate;
    wxString    m_releaseNotesUrl;
    int         m_bits;
    bool        m_unicode;

    // Separate from the actual distribution data: where to find the archives
    wxString    m_archiveLocation;
};

WX_DECLARE_OBJARRAY(wxDistribution, wxDistributionArray);

#endif
    // _ANTHEMION_INSTALLATION_H_
