/////////////////////////////////////////////////////////////////////////////
// Name:        anthemionutils.cpp
// Purpose:     General-purpose utility classes and functions
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id: anthemionutils.cpp,v 1.19 2008/01/25 14:25:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "anthemionutilsprec.h"

#include "wx/utils.h"
#include "wx/file.h"
#include "wx/ffile.h"
#include "wx/log.h"
#include "wx/confbase.h"
#include "wx/tokenzr.h"
#include "wx/stdpaths.h"
#include "wx/wfstream.h"
#include "wx/dir.h"
#include "wx/docview.h"
#include "wx/mdi.h"
#include "wx/filename.h"
#include "wx/notebook.h"
#include "wx/filefn.h"
#include "wx/zipstrm.h"
#include "wx/zstream.h"
#include "wx/tarstrm.h"
#include "wx/progdlg.h"

#include "anthemionutils.h"

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#include "wx/msw/private.h"
#endif

#ifdef __WXMAC__
#include "wx/mac/private.h"
#ifndef __DARWIN__
#include "InternetConfig.h"
#endif
#endif

#ifdef __UNIX__
// For access
#include <unistd.h>
#include  <sys/stat.h>
#include <ctype.h>
#endif

#if 0
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

/// Are the two files identical in content?
bool AnthemionFileUtilities::FilesEqual(const wxString& filename1, const wxString& filename2)
{
    wxFile file1, file2;

    {
        wxLogNull logNull;
        if (!file1.Open(filename1))
            return false;
        
        if (!file2.Open(filename2))
            return false;
    }

    size_t size1 = (size_t) file1.Length();
    size_t size2 = (size_t) file2.Length();

    if (size1 != size2)
        return false;

    static char buf1[1024];
    static char buf2[1024];
    size_t bytesLeft = size1;

    while (bytesLeft > 0)
    {
        size_t bytesToRead = wxMin((size_t) 1024, bytesLeft);

        file1.Read((void*) buf1, bytesToRead);
        file2.Read((void*) buf2, bytesToRead);

        if (strncmp(buf1, buf2, bytesToRead) != 0)
            return false;

        bytesLeft -= bytesToRead;
    }

    return true;
}

/// Rename first file to second file, copying and deleting original file if
/// the rename didn't work.
bool AnthemionFileUtilities::RenameOrCopyFile(const wxString& filename1, const wxString& filename2)
{
    if (wxFileExists(filename2))
        wxRemoveFile(filename2);

    if (!wxRenameFile(filename1, filename2))
    {
        if (!CopyFile(filename1, filename2))
        {
            wxString msg;
            msg.Printf(_("Could not rename %s to %s."), (const wxChar*) filename1, (const wxChar*) filename2);
            wxLogError(msg);
            return false;
        }
        else
            wxRemoveFile(filename1);
    }

    return true;
}

bool AnthemionFileUtilities::SplitPath(const wxString& fullpath,
                           wxString *pstrPath,
                           wxString *pstrName,
                           wxString *pstrExt,
                           wxPathFormat format)
{
    wxFileName::SplitPath(fullpath, pstrPath, pstrName, pstrExt, format);

    if (pstrExt)
    {
        if (pstrExt->Find(wxT("\"")) != wxNOT_FOUND ||
            pstrExt->Find(wxT(" ")) != wxNOT_FOUND ||
            pstrExt->Find(wxT("-")) != wxNOT_FOUND)
        {
            *pstrExt = wxEmptyString;
        }
    }

    return true;
}

/// Get temporary directory
wxString AnthemionFileUtilities::GetTempDirectory()
{

    wxString dir;
#if defined(__WXMAC__) && !defined(__DARWIN__)
    dir = wxMacFindFolder(  (short) kOnSystemDisk, kTemporaryFolderType, kCreateFolder ) ;
#elif defined(__WXMSW__)
    if ( !::GetTempPath(MAX_PATH, wxStringBuffer(dir, MAX_PATH + 1)) )
    {
        wxLogLastError(_T("GetTempPath"));
    }
    else
    {
        if (dir.Length() > 1 && dir.Last() == wxT('\\'))
        {
            dir = dir.Left(dir.Length() - 1);
        }

        // Make sure it's in long-name form
#ifdef __WXMSW__
        wxFileName dirFilename(dir, wxEmptyString);
        dirFilename.Normalize(wxPATH_NORM_LONG);
        dir = dirFilename.GetPath();
#endif
    }
#else
    dir = wxGetenv(_T("TMP"));
    if ( dir.empty() )
    {
        dir = wxGetenv(_T("TEMP"));
    }
#endif
    if ( dir.empty() )
    {
        // default
#ifdef __DOS__
        dir = _T(".");
#else
        dir = _T("/tmp");
#endif
    }
    return dir;
}

/// Get suitable download directory
wxString AnthemionFileUtilities::GetDownloadDirectory()
{
    // TODO
    return GetDocumentDirectory();
}

// Get a suitable directory for putting documents by default
wxString AnthemionFileUtilities::GetDocumentDirectory()
{
    wxString docDir;
#ifdef __WXMSW__
    wxStandardPaths stdPaths;
    docDir = stdPaths.GetDocumentsDir();
    if (!docDir.IsEmpty())
        return docDir;

    docDir = wxGetenv(wxT("USERPROFILE"));
    if (!docDir.IsEmpty())
    {
        wxString d(docDir + wxT("\\Documents"));
        if (wxDirExists(d))
            docDir = d;
        else
        {
            d = docDir + wxT("\\My Documents");
            if (wxDirExists(d))
                docDir = d;
        }
    }
#endif

#if defined(__UNIX__) && !defined(__WXMAC__)
    if (docDir.IsEmpty() && !wxDirExists(wxGetHomeDir() + wxT("/My Documents")) && !wxDirExists(wxGetHomeDir() + wxT("/Documents")))
    {
        wxStandardPaths stdPaths;
        wxString stdDocDir = stdPaths.GetDocumentsDir();
        if (stdDocDir != wxGetHomeDir())
            docDir = stdDocDir;
    }
#endif

    if (docDir.IsEmpty())
    {
        docDir = wxGetHomeDir() + wxT("/My Documents");
        if (DirExists(docDir))
        {
            // Do nothing
        }
        else
        {
            docDir = wxGetHomeDir() + wxT("/Documents");
            if (DirExists(docDir))
            {
                // Do nothing
            }
            else
            {
                if (!DirExists(docDir)) // use DirExists in case it's a symbol link
                    if (!wxMkdir(docDir))
                        docDir = wxGetHomeDir();
            }
        }
    }
    return docDir;
}

/// Does an extra test in case there's a symbolic link that looks like a file
bool AnthemionFileUtilities::DirExists(const wxString& str)
{
#ifdef __WXMAC__
    return wxDirExists(str) || wxFileExists(str);
#else
    return wxDirExists(str);
#endif
}

/// Get the application data directory for the current user
wxString AnthemionFileUtilities::GetUserAppDataDirectory(const wxString& appName)
{
    wxUnusedVar(appName);

    wxStandardPaths paths;
    wxString dataDir = paths.GetUserDataDir();
    if (dataDir.IsEmpty())
        dataDir = GetDocumentDirectory();

#if defined(__WXMAC__)
    dataDir = wxMacFindFolder(  (short) kUserDomain, kApplicationSupportFolderType, kDontCreateFolder ) ;
    dataDir += wxTheApp->GetAppName();
#elif defined(__UNIX__)
    // Avoid conflict with the dotfile used for general config data
    dataDir += wxT("Data");
    dataDir.Replace(wxT(" "), wxT(""));
    dataDir.Replace(wxT("'"), wxT(""));
#endif

    if (!wxDirExists(dataDir))
        wxMkdir(dataDir);

    return dataDir;
}

/// Change the Unix file mode
bool AnthemionFileUtilities::Chmod(const wxString& path, int mode, bool addMode)
{
#ifdef __UNIX__
    int m = mode;
    if (addMode)
    {
        m |= GetFileMode(path);
    }
    if ( chmod( (const char*) path.fn_str(), mode) == -1 )
    {
        wxLogSysError(_("Failed to set file permission for %s"), path.c_str());
        return false;
    }
#else
    wxUnusedVar(path);
    wxUnusedVar(mode);
    wxUnusedVar(addMode);
#endif
    return true;
}

/// Find the given file under the a path and change its mode
bool AnthemionFileUtilities::FindAndChmod(const wxString& searchPath, const wxString& filename, int mode, bool addMode)
{
    bool success = false;
    wxArrayString files;
    wxDir::GetAllFiles(searchPath, & files);
    size_t i;
    for (i = 0; i < files.GetCount(); i++)
    {
        wxString fullPath(files[i]);
        // wxPrintf(wxT("%s\n"), fullPath.c_str());
        if (wxFileNameFromPath(fullPath) == filename && wxFileExists(fullPath))
        {
            if (Chmod(fullPath, mode, addMode))
                success = true;
        }
    }
    return success;
}


/// Get the Unix file mode. If path is empty, get the default mode for a new file.
int AnthemionFileUtilities::GetFileMode(const wxString& path)
{
#ifdef __UNIX__
    // the temp file should have the same permissions as the original one
    mode_t mode;

    wxStructStat st;
    if ( !path.IsEmpty() && stat( (const char*) path.fn_str(), &st) == 0 )
    {
        mode = st.st_mode;
    }
    else
    {
        // file probably didn't exist, just give it the default mode _using_
        // user's umask (new files creation should respect umask)
        mode_t mask = umask(0777);
        mode = 0666 & ~mask;
        umask(mask); // sets the default create mode for the current process. See http://en.wikipedia.org/wiki/Umask
    }

    return mode;

#else
    wxUnusedVar(path);

    return 0;
#endif
}


/// Make sure the folder exists, otherwise create recursively.
bool AnthemionFileUtilities::MkDirRecursively(const wxString& path)
{
    if (wxDirExists(path))
        return true;

    wxString p;

    wxStringTokenizer tkz(path, wxT("/\\"));
    p = tkz.GetNextToken();

    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();

        p += wxFILE_SEP_PATH + token;
        if (!wxDirExists(p))
        {
            if (!wxMkdir(p))
                return false;
        }
    }
    return true;
}

/// Remove dir recursively
bool AnthemionFileUtilities::RemoveDirRecursively(const wxString& path)
{
    // First get any directories, and recursively remove them.
    wxArrayString dirs;
        
    {
        wxString d;
        wxDir dir;
        if (!dir.Open(path))
            return false;
        
        bool success = dir.GetFirst(& d, wxT("*"), wxDIR_DIRS);
        while (success)
        {
            wxString s = AnthemionFileUtilities::AppendPaths(path, d);
            dirs.Add(s);
            
            success = dir.GetNext(& d);
        }
    }

    size_t i;
    for (i = 0; i < dirs.GetCount(); i++)
    {
        wxString d = dirs[i];
        if (wxDirExists(d) && d != wxT(".") && d != wxT(".."))
        {
            RemoveDirRecursively(d);
        }
    }

    wxArrayString paths;
    wxDir::GetAllFiles(path, & paths, wxEmptyString, wxDIR_FILES);
    for (i = 0; i < paths.GetCount(); i++)
    {
        wxString p = paths[i];
        wxRemoveFile(p);
    }

    wxRmdir(path);

    return true;
}

/// Already catered for by wxDir::FindAllFiles

#if 0
/// Find matching file(s) recursively
bool AnthemionFileUtilities::FindMatchingFiles(const wxString& path, const wxString& spec, wxArrayString& matchingFiles)
{
    // First get any directories, and recursively remove them.
    wxArrayString dirs;
        
    {
        wxString d;
        wxDir dir;
        if (!dir.Open(path))
            return false;
        
        bool success = dir.GetFirst(& d, wxT("*"), wxDIR_DIRS);
        while (success)
        {
            wxString s = AnthemionFileUtilities::AppendPaths(path, d);
            dirs.Add(s);
            
            success = dir.GetNext(& d);
        }
    }

    size_t i;
    for (i = 0; i < dirs.GetCount(); i++)
    {
        wxString d = dirs[i];
        if (wxDirExists(d) && d != wxT(".") && d != wxT(".."))
        {
            FindMatchingFiles(d, spec, matchingFiles);
        }
    }

    wxArrayString paths;
    wxDir::GetAllFiles(path, & paths, spec, wxDIR_FILES);
    for (i = 0; i < paths.GetCount(); i++)
    {
        wxString p = paths[i];
        matchingFiles.Add(p);
    }

    return true;
}
#endif

/// Remove trailing separator
bool AnthemionFileUtilities::RemoveTrailingSeparator(wxString& filename)
{
    if (filename.Length() > 0 && (filename[filename.Length()-1] == wxT('/') || filename[filename.Length()-1] == wxT('\\')))
    {
        filename = filename.Mid(0, filename.Length()-1);
    }
    return true;
}

/// Does the filename have this extension?
bool AnthemionFileUtilities::HasExtension(const wxString& filename, const wxString& ext)
{
    wxString file, name, ext2;
    wxSplitPath(filename, & file, & name, & ext2);
    return (ext2.Lower() == ext.Lower());
}

/// Gets the extension
wxString AnthemionFileUtilities::GetExtension(const wxString& filename)
{
    wxString file, name, ext;
    wxSplitPath(filename, & file, & name, & ext);
    return ext;
}

/// Ensure extension is present
void AnthemionFileUtilities::EnsureExtension(wxString& path, const wxString& requiredExt)
{
    if (path.IsEmpty())
        return;

    wxString ext = GetExtension(path);
    ext.MakeLower();
    if (ext.IsEmpty() || ext != requiredExt)
    {
        StripExtension(path);
        path += wxT(".");
        path += requiredExt;
    }
}

/// Intelligent strip extension: don't strip before a separator,
/// and don't strip if the 'extension' is different from the passed extension
/// that we expect - can be comma-separated list.
bool AnthemionFileUtilities::StripExtension(wxString& path, const wxString& validExtensions)
{
    wxString p, name, ext;
    wxSplitPath(path, &p, &name, &ext);

    if (!validExtensions.IsEmpty() && !ext.IsEmpty() && validExtensions.Find(ext) == wxNOT_FOUND)
        return false;
    else if (!ext.IsEmpty())
    {
        path = path.Left(path.Length() - ext.Length() - 1);
        return true;
    }
    else
        return false;
}


#if defined(__WXMSW__) && !defined(__WXWINCE__)
#include <shlobj.h>

// CreateLink - uses the Shell's IShellLink and IPersistFile interfaces 
//              to create and store a shortcut to the specified object. 
//
// Returns the result of calling the member functions of the interfaces. 
//
// Parameters:
// lpszPathObj  - address of a buffer containing the path of the object. 
// lpszPathLink - address of a buffer containing the path where the 
//                Shell link is to be stored. 
// lpszDesc     - address of a buffer containing the description of the 
//                Shell link. 

bool AnthemionFileUtilities::CreateShortcut(const wxString& path, const wxString& pathLink, const wxString descr) 
{ 
    HRESULT hres; 
    IShellLink* psl; 
 
    // Get a pointer to the IShellLink interface. 
    hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, 
                            IID_IShellLink, (LPVOID*)&psl); 
    if (SUCCEEDED(hres)) 
    { 
        IPersistFile* ppf; 
 
        // Set the path to the shortcut target and add the description. 
        psl->SetPath(path); 
        psl->SetDescription(descr); 
 
        // Query IShellLink for the IPersistFile interface for saving the 
        // shortcut in persistent storage. 
        hres = psl->QueryInterface(IID_IPersistFile, (LPVOID*)&ppf); 
 
        if (SUCCEEDED(hres)) 
        { 
            WCHAR wsz[MAX_PATH]; 
 
            // Ensure that the string is Unicode. 
            MultiByteToWideChar(CP_ACP, 0, pathLink.mb_str(), -1, wsz, MAX_PATH); 
			
            // Add code here to check return value from MultiByteWideChar 
            // for success.
 
            // Save the link by calling IPersistFile::Save. 
            hres = ppf->Save(wsz, TRUE); 
            ppf->Release(); 
        } 
        psl->Release(); 
    } 
    return SUCCEEDED(hres); 
}

/*
http://codeguru.earthweb.com/shell/gettingshortcuts.shtml

I saw Michael Taupitz's idea of creating Links (shortcuts) and I
realized that there are many times when we stumble across a link
in command prompt mode and we have no idea what this .lnk file points to.

Here's a function I wrote which returns the Target and Arguments of a .lnk
file in a wxString. Hope you find it helpful.
*/

wxString AnthemionFileUtilities::GetShortcutTarget(const wxString& LinkFileName)
{
	HRESULT hres;
	
	wxString Link, Temp = LinkFileName;
	Temp.MakeLower();
	if (Temp.Find(wxT(".lnk"))==-1)           //Check if the name ends with .lnk
		Link = LinkFileName + wxT(".lnk");   //if not, append it
	else
		Link = LinkFileName;

	wxString Info;
	Info.Empty();
	
	IShellLink* psl;

	//Create the ShellLink object
	hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
				IID_IShellLink, (LPVOID*) &psl);
	
	if (SUCCEEDED(hres))
	{
		IPersistFile* ppf;
		//Bind the ShellLink object to the Persistent File
		hres = psl->QueryInterface( IID_IPersistFile, (LPVOID *) &ppf);
		if (SUCCEEDED(hres))
		{
			WORD wsz[MAX_PATH];
			//Get a UNICODE wide string wsz from the Link path
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, Link.mb_str(), -1, wsz,
                MAX_PATH);
			
			//Read the link into the persistent file
			hres = ppf->Load(wsz, 0);
			
			if (SUCCEEDED(hres))
			{
				//Read the target information from the link object
				//UNC paths are supported (SLGP_UNCPRIORITY)

                wxChar buf[1024];
				psl->GetPath(buf, 1024, NULL, 				             
                    SLGP_UNCPRIORITY);
				Info = wxString(buf);

				//Read the arguments from the link object
				psl->GetArguments(buf, 1024);
                wxString args(buf);
                if (!args.IsEmpty())
                {
				    Info += wxT(" ");
                    Info += args;
                }
			}
		}
	}
	psl->Release();
	//Return the Target and the Argument as a wxString
	return Info;
}
#endif

/// Is read-only?
bool AnthemionFileUtilities::IsReadOnly(const wxString& filename)
{
    if (!wxFileExists(filename))
        return FALSE;

#ifdef __WXWINCE__
    DWORD attr = GetFileAttributes(filename);
    return (attr & FILE_ATTRIBUTE_READONLY) != 0;
#else
    int result = wxAccess(filename, 02);
    return (result != 0);
#endif
}

/// Is this an absolute path? Works for filenames using
/// foreign OS conventions.
bool AnthemionFileUtilities::IsAbsolutePath(const wxString& path)
{
    if (path.IsEmpty())
       return false;

    wxString p(path);
#ifdef __UNIX__
    // Make a DOS absolute path into a Unix-ish path
    if (p[1u] == wxT(':'))
    {
        p = wxT("/") + p.Mid(2);
    }
    p.Replace(wxT("\\"), wxT("/"));
#endif
#ifdef __WXMSW__
    p.Replace(wxT("/"), wxT("\\"));
#endif
    return wxIsAbsolutePath(p);
}

/// Makes an absolute path relative if is under relativeToPath
wxString AnthemionFileUtilities::MakeRelative(const wxString& path, const wxString& relativeToPath)
{
    if (path.IsEmpty())
        return path;

    wxString p(path);
#ifdef __UNIX__
    p.Replace(wxT("\\"), wxT("/"));
#elif defined(__WXMSW__)
    p.Replace(wxT("/"), wxT("\\"));
#endif
    if (!IsAbsolutePath(p))
        return p;

    wxString relativeToPath2(relativeToPath);
#ifdef __UNIX__
    relativeToPath2.Replace(wxT("\\"), wxT("/"));
#elif defined(__WXMSW__)
    relativeToPath2.Replace(wxT("/"), wxT("\\"));
#endif

    size_t pathLen = p.Length();
    size_t relativeToPathLen = relativeToPath2.Length();
    if (relativeToPathLen < pathLen &&
#ifdef __WXMSW__
        p.Left(relativeToPathLen).CmpNoCase(relativeToPath) == 0
#else
        p.Left(relativeToPathLen) == relativeToPath
#endif
        )
    {
        wxString str = p.Mid(relativeToPathLen);
        if (!str.IsEmpty() && str[0u] == wxFILE_SEP_PATH)
            str = str.Mid(1);
        return str;
    }
    return p;
}

/// Makes a relative path absolute
wxString AnthemionFileUtilities::MakeAbsolute(const wxString& path, const wxString& appPath)
{
    wxString p(path);
#ifdef __UNIX__
    p.Replace(wxT("\\"), wxT("/"));
#elif defined(__WXMSW__)
    p.Replace(wxT("/"), wxT("\\"));
#endif

    if (p.IsEmpty())
        return p;

    if (IsAbsolutePath(p))
        return p;
    return appPath + wxFILE_SEP_PATH + p;
}

/// Explores the given folder, under Windows only
bool AnthemionFileUtilities::ExploreFolder(const wxString& folder)
{
#ifdef __WXMSW__
    if (folder != wxEmptyString)
    {
        wxExecute(wxString(_T("explorer.exe \"")) + folder + wxT("\""));
    }

#elif defined(__WXMAC__)
    wxString cmd(wxT("open \""));
    cmd += folder;
    cmd += wxT("\"");

    wxExecute(cmd);
#else
    wxArrayString fileManagers;

    wxString customFileManager(wxGetenv(_T("FILEMANAGER")));
    if (!customFileManager.IsEmpty())
        fileManagers.Add(customFileManager);

    fileManagers.Add(wxT("dolphin"));               // KDE 4
    fileManagers.Add(wxT("nautilus"));              // Gnome
    fileManagers.Add(wxT("XandrosFileManager"));    // Asus Eee PC
    fileManagers.Add(wxT("konqueror"));             // KDE 3
    fileManagers.Add(wxT("thunar"));                // Xfce/Linpus

    wxString p;

    size_t i;
    for (i = 0; i < fileManagers.GetCount(); i++)
    {
        p = FindInPath(fileManagers[i]);
        if (!p.IsEmpty())
            break;
    }

    if (p.IsEmpty())
    {
        wxMessageBox(_("Cannot find a file manager to use - please set the FILEMANAGER environment variable."), _("Explore Folder"), wxOK|wxICON_EXCLAMATION);
        return false;
    }

    wxExecute(p + wxT(" \"") + folder + wxT("\""));
#endif
    return true;
}

/// Append paths without duplicating separator
wxString AnthemionFileUtilities::AppendPaths(const wxString& p1, const wxString& p2, const wxString& sep)
{
    wxString path = p1;

    if (p1.Last() != wxT('\\') && p1.Last() != wxT('/') && p2[0] != wxT('\\') && p2[0] != wxT('/'))
        path += sep;

    path += p2;

    return path;
}

/// Does the drive exist?
bool AnthemionFileUtilities::DriveExists(const wxString& drive)
{
    wxString d(drive);
#ifdef __WXMSW__
    if (drive.Last() != wxT('\\') && drive.Last() != wxT('/'))
        d += wxT("\\");
#endif
    return wxDirExists(d);
}

#ifdef __WXGTK__
// Get only the paths under path, and don't recurse
static void AnthemionFileUtilitiesGetDirs(const wxString& path, wxArrayString& paths)
{
    wxDir dir;
    if (dir.Open(path))
    {
        wxString filename;
        bool cont = dir.GetFirst(& filename, wxT("*"), wxDIR_DIRS);
        while (cont)
        {
            wxString p = path + wxFILE_SEP_PATH + filename;
            // wxPrintf(wxT("%s\n"), p.c_str());
            paths.Add(p);
            cont = dir.GetNext(& filename);
        }
    }
}
#endif

/// Get available drives, optionally only the removable ones
bool AnthemionFileUtilities::GetAvailableDrives(wxArrayString& paths, wxArrayString& names, bool removableOnly)
{
#ifdef __WXGTK__
    wxArrayString p;

    // Enumerate drives in mount directory
    wxDir dir;
    if (wxDirExists(wxT("/media")))
        AnthemionFileUtilitiesGetDirs(wxT("/media"), p);

    if (wxDirExists(wxT("/mnt")))
        AnthemionFileUtilitiesGetDirs(wxT("/mnt"), p);

    names.Clear();
    size_t i;
    for (i = 0; i < p.GetCount(); i++)
    {
        // Filter out non-removeable drives
        if (!removableOnly || (/* p[i].Find(wxT("floppy")) == wxNOT_FOUND && */ p[i].Find(wxT("cdrom")) == wxNOT_FOUND))
        {
            paths.Add(p[i]);
            names.Add(p[i]);
        }
    }
#else
    // From dirctrlg.cpp
    extern size_t wxGetAvailableDrives(wxArrayString &paths, wxArrayString &names, wxArrayInt &icon_ids);

    wxArrayString paths1, names1;
    wxArrayInt iconIds;

    wxGetAvailableDrives(paths1, names1, iconIds);

    size_t i;
    for (i = 0; i < paths1.GetCount(); i++)
    {
#ifdef __WXMSW__
        if (!removableOnly || (::GetDriveType(paths1[i]) == DRIVE_REMOVABLE))
#endif
#ifdef __WXMAC__
        // Don't include root path if we're just looking at removeable drives
        if (!removableOnly || (paths1[i] != wxT("/")))
#endif
        {
            paths.Add(paths1[i]);
            names.Add(names1[i]);
        }
    }
#endif
    return true;
}

/// Try to get a volume (drive) from the filename, return true if successful.
bool AnthemionFileUtilities::GetVolumeFromFilename(const wxString& filename, wxString& volume)
{
#ifdef __WXMSW__
    volume = wxFileName(filename).GetVolume();

    if (volume.Length() == 1)
        volume += wxT(":");

    return !volume.IsEmpty();
#else
    // TODO: what to do in the case of Linux and Mac?
    // See: http://gentoo-wiki.com/HOWTO_USB_Mass_Storage_Device

    // Try matching first part of the filename 

    wxArrayString drives, names;
    GetAvailableDrives(drives, names);

    // Find the largest volume that matches
    wxString lastVol;

    size_t i;
    for (i = 0; i < drives.GetCount(); i++)
    {
        wxString substr(filename.Left(drives[i].Length()));
        if (substr != wxT("/") && substr == drives[i])
        {
            if (lastVol.IsEmpty() || substr.Length() > lastVol.Length())
            {
                volume = drives[i];
                lastVol = volume;
            }
        }
    }
    return volume.Length() > 0;
#endif
}

/// Split volume and filename from path. Returns false if we can't (e.g. wasn't a removeable volume)
bool AnthemionFileUtilities::SplitVolume(const wxString& path, wxString& filename, wxString& volume)
{
#ifdef __WXMSW__
    wxFileName::SplitVolume(path, & volume, & filename);
    if (volume.Length() == 1)
        volume += wxT(":");
    return true;
#else
    if (GetVolumeFromFilename(path, volume))
    {
        filename = path.Mid(volume.Length());
        if (filename.Length() > 0 && filename[0] == wxT('/'))
            filename = filename.Mid(1);
        return true;
    }
    else
        return false;
#endif
}

/// Find the file substituting this volume. Tests existence first.
bool AnthemionFileUtilities::GetFilenameSubstitutingVolume(const wxString& filename, wxString& newFilename, const wxString& newVolume, const wxString& oldVolume,
                                                           bool isFilename)
{
    // wxPrintf(wxT("GetFilenameSubstitutingVolume: file = %s, newVolume = %s, oldVolume = %s\n"), filename.c_str(), newVolume.c_str(), oldVolume.c_str());
    if (filename.IsEmpty() || !IsAbsolutePath(filename))
    {
        // wxPrintf(wxT("Filename was empty or not absolute path.\n"));
        return false;
    }

    if (!oldVolume.IsEmpty() && !newVolume.IsEmpty())
    {
#if 1 // def __WXMSW__
        if (oldVolume.Length() != 1 /* don't accept "/" */ && filename.Left(oldVolume.Length()).Lower() == oldVolume.Lower())
#else
        if (oldVolume.Length() != 1 /* don't accept "/" */ && filename.Left(oldVolume.Length()) == oldVolume)
#endif
        {
            wxString fname = filename.Mid(oldVolume.Length());
            if (fname[0] == wxT('\\') || fname[0] == wxT('/'))
                fname = fname.Mid(1);

            newFilename = AppendPaths(newVolume, fname);
#ifdef __WXMSW__
            newFilename.Replace(wxT("/"), wxT("\\"));
#else
            newFilename.Replace(wxT("\\"), wxT("/"));
#endif
            if ((isFilename && wxFileExists(newFilename)) || (!isFilename && wxDirExists(newFilename)))
            {
                // wxPrintf(wxT("Matched - %s\n"), newFilename.c_str());
                return true;
            }
            else
            {
                // wxPrintf(wxT("Did not match - %s\n"), newFilename.c_str());
                return false;
            }
        }
    }

#if 0
    //  Fallback, e.g. if we don't have an old volume
    wxString filenameWithoutVolume, existingVolume;
    if (!newVolume.IsEmpty() && SplitVolume(filename, filenameWithoutVolume, existingVolume))
    {
        newFilename = AppendPaths(newVolume, filenameWithoutVolume);
#ifdef __WXMSW__
        newFilename.Replace(wxT("/"), wxT("\\"));
#else
        newFilename.Replace(wxT("\\"), wxT("/"));
#endif
        if (wxFileExists(newFilename))
            return true;
    }
#endif

    return false;
}

/// Load file history with volume substitution if file not found
void AnthemionFileUtilities::FileHistoryLoadWithVolumeSubstitution(wxFileHistory& fileHistory, wxConfigBase& config, const wxString& newVolume, const wxString& oldVolume)
{
    wxArrayString files;

    int i = 0;
    wxString buf;
    buf.Printf(wxT("file%d"), (int)i+1);
    wxString historyFile;
    while ((i < fileHistory.GetMaxFiles()) && config.Read(buf, &historyFile) && (!historyFile.empty()))
    {
        if (!wxFileExists(historyFile))
        {
            wxString filename2;
            if (GetFilenameSubstitutingVolume(historyFile, filename2, newVolume, oldVolume))
            {
                // fileHistory.AddFileToHistory(filename2);
                files.Insert(filename2, 0);

                // Make sure the new filename is reflected in the config file, so it matches
                // the external drive we will save on exit.
                config.Write(buf, filename2);
            }
        }
        else
            files.Insert(historyFile, 0);
            // fileHistory.AddFileToHistory(historyFile);

        i ++;
        buf.Printf(wxT("file%d"), (int)i+1);
        historyFile = wxEmptyString;
    }

    for (i = 0; i < (int) files.GetCount(); i++)
    {
        wxString f(files[i]);
        fileHistory.AddFileToHistory(f);
    }
}

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool AnthemionFileUtilities::BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size)
{
    static unsigned char buf[1024];
    size_t bytesLeft = size;

    while (bytesLeft > 0)
    {
        size_t bytesToRead = wxMin((size_t) 1024, bytesLeft);

        inStream.Read((void*) buf, bytesToRead);
        outStream.Write((void*) buf, bytesToRead);

        bytesLeft -= bytesToRead;
    }

    return TRUE;
}

/// Copy data from an input stream to an output stream, using a buffer to speed it up.
/// This version doesn't need a size.
bool AnthemionFileUtilities::BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream)
{
    static unsigned char buf[1024];

    while (!inStream.Eof())
    {
        inStream.Read((void*) buf, 1024);
        int lastRead = inStream.LastRead();
        if (lastRead > 0)
            outStream.Write((void*) buf, lastRead);
    }

    return TRUE;
}

// Copy file to stream
bool AnthemionFileUtilities::CopyFileToStream(wxOutputStream& stream, const wxString& filename)
{
    wxFile file;
    if (!file.Open(filename))
        return FALSE;

    size_t size = (size_t) file.Length();
    file.Close();

    wxFileInputStream inStream(filename);
    if (!inStream.Ok())
        return FALSE;

    return BufferedCopy(inStream, stream, size);
}

// Copy stream to new file
bool AnthemionFileUtilities::CopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size)
{
    wxFileOutputStream outStream(filename);
    if (!outStream.Ok())
        return FALSE;

    return BufferedCopy(stream, outStream, size);
}

// translate the filenames before passing them to OS functions
#define OS_FILENAME(s) (s.fn_str())

// Replacement for wxWidgets function that fails if can't set permissions
bool AnthemionFileUtilities::CopyFile(const wxString& file1, const wxString& file2, int flags)
{
    bool overwrite = (flags & wxANTHEMION_COPYFILE_OVERWRITE) != 0;
    bool ignorePermissions = (flags & wxANTHEMION_COPYFILE_IGNORE_PERMISSIONS) != 0;
    wxUnusedVar(ignorePermissions);

#if defined(__WIN32__) && !defined(__WXMICROWIN__)
    // CopyFile() copies file attributes and modification time too, so use it
    // instead of our code if available
    //
    // NB: 3rd parameter is bFailIfExists i.e. the inverse of overwrite
    if ( !::CopyFile(file1, file2, !overwrite) )
    {
        wxLogSysError(_("Failed to copy the file '%s' to '%s'"),
                      file1.c_str(), file2.c_str());

        return false;
    }
#elif defined(__OS2__)
    if ( ::DosCopy((PSZ)file1.c_str(), (PSZ)file2.c_str(), overwrite ? DCPY_EXISTING : 0) != 0 )
        return false;
#elif defined(__PALMOS__)
    // TODO with http://www.palmos.com/dev/support/docs/protein_books/Memory_Databases_Files/
    return false;
#elif wxUSE_FILE // !Win32

    wxStructStat fbuf;

    // get permissions of file1
    bool permissionsSucceeded = (wxStat( file1.c_str(), &fbuf) == 0);

    if ( !ignorePermissions && !permissionsSucceeded)
    {
        // the file probably doesn't exist or we haven't the rights to read
        // from it anyhow
        wxLogSysError(_("Impossible to get permissions for file '%s'"),
                      file1.c_str());
        return false;
    }

    // open file1 for reading
    wxFile fileIn(file1, wxFile::read);
    if ( !fileIn.IsOpened() )
        return false;

    // remove file2, if it exists. This is needed for creating
    // file2 with the correct permissions in the next step
    if ( wxFileExists(file2)  && (!overwrite || !wxRemoveFile(file2)))
    {
        wxLogSysError(_("Impossible to overwrite the file '%s'"),
                      file2.c_str());
        return false;
    }

    // reset the umask as we want to create the file with exactly the same
    // permissions as the original one
    wxCHANGE_UMASK(0);

    // create file2 with the same permissions than file1 and open it for
    // writing

    wxFile fileOut;
    if ( !fileOut.Create(file2, overwrite, fbuf.st_mode & 0777) )
        return false;

    // copy contents of file1 to file2
    char buf[4096];
    size_t count;
    for ( ;; )
    {
        count = fileIn.Read(buf, WXSIZEOF(buf));
        if ( fileIn.Error() )
            return false;

        // end of file?
        if ( !count )
            break;

        if ( fileOut.Write(buf, count) < count )
            return false;
    }

    // we can expect fileIn to be closed successfully, but we should ensure
    // that fileOut was closed as some write errors (disk full) might not be
    // detected before doing this
    if ( !fileIn.Close() || !fileOut.Close() )
        return false;

#if !defined(__VISAGECPP__) && !defined(__WXMAC__) || defined(__UNIX__)
    // no chmod in VA.  Should be some permission API for HPFS386 partitions
    // however
    bool changedPermissions = false;
    if (permissionsSucceeded)
        changedPermissions = (chmod(OS_FILENAME(file2), fbuf.st_mode) == 0 );

    if (!changedPermissions && !ignorePermissions)
    {
        wxLogSysError(_("Impossible to set permissions for the file '%s'"),
            file2.c_str());
        return false;
    }
#endif // OS/2 || Mac

#else // !Win32 && ! wxUSE_FILE

    // impossible to simulate with wxWidgets API
    wxUnusedVar(file1);
    wxUnusedVar(file2);
    wxUnusedVar(overwrite);
    return false;

#endif // __WXMSW__ && __WIN32__

    return true;
}

/// Copy files in sourceDir to destDir
bool AnthemionFileUtilities::CopyDir(const wxString& sourceDir, const wxString& destDir, bool ifNotExists, const wxString& wildcard, int dirFlags)
{
    if (!wxDirExists(destDir))
        wxMkdir(destDir);

    bool success = true;

    if (wxDirExists(sourceDir))
    {
        wxDir dir;

        // First just get the files
        wxArrayString sourceFiles;
        dir.GetAllFiles(sourceDir, & sourceFiles, wildcard, dirFlags & ~wxDIR_DIRS);

        size_t i;
        for (i = 0; i < sourceFiles.GetCount(); i++)
        {
            wxString sourceFilename = sourceFiles[i];
            wxString destFilename = destDir + wxFILE_SEP_PATH + wxFileNameFromPath(sourceFilename);

            if (!ifNotExists || !wxFileExists(destFilename))
            {
                if (dirFlags & wxDIR_DIRS)
                {
                    // Make dest dir if necessary
                    wxString p(wxPathOnly(destFilename));
                    if (!wxDirExists(p))
                        MkDirRecursively(p);
                }

                if (!CopyFile(sourceFilename, destFilename))
                    success = false;
            }
        }

        // Now recurse
        if (dirFlags & wxDIR_DIRS)
        {
            wxArrayString sourceDirs;
            wxDir dirs;

            wxString dirName;
            if (dirs.Open(sourceDir))
            {
                bool cont = dirs.GetFirst(&dirName, wxT("*"), dirFlags & ~wxDIR_FILES);
                while ( cont )
                {
                    sourceDirs.Add(dirName);

                    cont = dirs.GetNext(&dirName);
                }
            }
            
            for (i = 0; i < sourceDirs.GetCount(); i++)
            {
                wxString newSourceDir = sourceDir + wxFILE_SEP_PATH + sourceDirs[i];
                wxString newDestDir = destDir + wxFILE_SEP_PATH + sourceDirs[i];

                success = CopyDir(newSourceDir, newDestDir, ifNotExists, wildcard, dirFlags);
            }            
        }
    }

    return success;
}

// Copy temp filename to target filename prompting if the rename/copy failed.
// If backupFilename was non-empty, it will first be deleted before the copy if it
// exists, and the old targetFilename will be copied to backupFilename before
// targetFilename is overwritten.
bool AnthemionFileUtilities::SafelyCopyFile(const wxString& tempFilename, const wxString& targetFilename, const wxString& backupFilename, bool leaveBackup, wxWindow* parent)
{
    // Remove the old .bak file
    if (!backupFilename.IsEmpty() && wxFileExists(backupFilename))
        wxRemoveFile(backupFilename);
    
    // Copy the old file to the .bak.
    // Don't prompt about backing up even if an error occurs: it's not
    // too important and it may confuse the user.

    if (leaveBackup)
    {
        if (wxFileExists(targetFilename))
        {
            if (!wxRenameFile(targetFilename, backupFilename))
            {
                CopyFile(targetFilename, backupFilename);
                wxRemoveFile(targetFilename);
            }
        }
    }
    else
    {
        wxRemoveFile(targetFilename);
    }
    
    // Finally, copy the temporary file to the proper filename
    if (!wxRenameFile(tempFilename, targetFilename))
    {
        while (true)
        {
            if (CopyFile(tempFilename, targetFilename))
            {
                wxRemoveFile(tempFilename);
                return true;
            }
            else
            {
                wxString msg(wxString::Format(_("Sorry, could not write to %s.\nTry again?"), targetFilename.c_str()));
                wxString title(_("File Saving"));
                if (!parent)
                    parent = wxTheApp->GetTopWindow();                

                if (wxNO == wxMessageBox(msg, title, wxYES_NO|wxICON_QUESTION, parent))
                    return false;
            }
        }
    }
    
    return true;    
}

// Create stream, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the stream:
// it will have been deleted.
bool AnthemionFileUtilities::SafelyCreateFileOutputStream(wxFileOutputStream** stream, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        wxLogNull logNull;
        *stream = new wxFileOutputStream(filename);
        if ((*stream)->Ok())
            return true;

        delete (*stream);
        (*stream) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
bool AnthemionFileUtilities::SafelyCreateFile(wxFFile** file, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        *file = new wxFFile(filename, wxT("w"));
        if ((*file)->IsOpened())
            return true;

        delete (*file);
        (*file) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
bool AnthemionFileUtilities::SafelyCreateFile(wxFile** file, const wxString& filename, wxWindow* parent, const wxString& msg, const wxString& title)
{
    wxString msg1(msg);
    wxString title1(title);

    if (msg1.IsEmpty())
        msg1 = _("Sorry, could not write to %s.\nTry again?");
    if (title1.IsEmpty())
        title1 = _("File Saving Problem");

    if (!parent)
        parent = wxTheApp->GetTopWindow();

    while (true)
    {
        *file = new wxFile(filename, wxFile::write);
        if ((*file)->IsOpened())
            return true;

        delete (*file);
        (*file) = NULL;

        if (wxNO == wxMessageBox(wxString::Format(msg1, filename.c_str()), title1, wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    return false;
}

/// Find the encoding of an HTML file
wxString AnthemionFileUtilities::FindHtmlEncoding(const wxString& filename)
{
    wxFFile file(filename);
    if (file.IsOpened())
    {
        const int len = 400;
        char buf[len+1];
        buf[file.Read(buf, len)] = 0;

        wxString str = wxString::FromAscii(buf);
        wxString encoding;
        wxString toFind(wxT("charset="));

        int pos = str.Find(toFind);
        if (pos != -1)
        {
            size_t i = pos + toFind.Length();
            while (i < str.Length() && str[i] != wxT('"') && str[i] != wxT(' ') && str[i] != wxT(';'))
            {
                encoding += str[i];
                i ++;
            }
            return encoding;
        }

    }
    return wxEmptyString;
}

/// Convert to a valid filename (assumes no path separators in filename)
wxString AnthemionFileUtilities::MakeValidFilename(const wxString& filename, bool allowSpaces)
{
    wxString str(filename);
    str.Replace(wxT("\\"), wxEmptyString);
    str.Replace(wxT("/"), wxEmptyString);
    str.Replace(wxT("/"), wxEmptyString);
    if (!allowSpaces)
        str.Replace(wxT(" "), wxEmptyString);
    str.Replace(wxT("\""), wxEmptyString);
    str.Replace(wxT("'"), wxEmptyString);
    str.Replace(wxT(","), wxEmptyString);
    str.Replace(wxT("("), wxEmptyString);
    str.Replace(wxT(")"), wxEmptyString);
    str.Replace(wxT("*"), wxEmptyString);
    str.Replace(wxT("?"), wxEmptyString);
    str.Replace(wxT("%"), wxEmptyString);
    str.Replace(wxT("$"), wxEmptyString);
    str.Replace(wxT("!"), wxEmptyString);
    str.Replace(wxT("{"), wxEmptyString);
    str.Replace(wxT("}"), wxEmptyString);
    str.Replace(wxT("["), wxEmptyString);
    str.Replace(wxT("]"), wxEmptyString);
    str.Replace(wxT("+"), wxEmptyString);
    str.Replace(wxT("~"), wxEmptyString);
    str.Replace(wxT("#"), wxEmptyString);
    str.Replace(wxT(":"), wxEmptyString);
    str.Replace(wxT(";"), wxEmptyString);
    str.Replace(wxT("@"), wxEmptyString);
    str.Replace(wxT("<"), wxEmptyString);
    str.Replace(wxT(">"), wxEmptyString);
    str.Replace(wxT("|"), wxEmptyString);
    str.Replace(wxT("&"), wxEmptyString);
    str.Replace(wxT("^"), wxEmptyString);
    // Not good on Linux/64-bit compiler
#if 0 
    str.Replace(wxT("£"), wxEmptyString);
    str.Replace(wxT("¬"), wxEmptyString);
#endif
    str.Replace(wxT("`"), wxEmptyString);
    str.Replace(wxT("^"), wxEmptyString);

    return str;
}

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif
 
static int myfgetc(FILE *f, bool zeroTerminated)
{
	int c = fgetc(f);
	if (c == EOF && zeroTerminated)
	{
		return 0;
	}
	return c;
}

// Converts a file to C++ data 
// From: http://wiki.wxwidgets.org/Embedding_PNG_Images
// By Sandro Sigala <sandro@sigala.it> 
bool AnthemionFileUtilities::ConvertFileToCData(const wxString& ifname, const wxString& ofname, bool useConst, bool zeroTerminated)
{
	FILE *ifile, *ofile;
	ifile = fopen(ifname.mb_str(), "rb");
	if (ifile == NULL)
	{
		return false;
	}
	ofile = fopen(ofname.mb_str(), "wb");
	if (ofile == NULL)
	{
        fclose(ifile);
		return false;
	}
    char ifnameBuf[PATH_MAX];
    strcpy(ifnameBuf, ifname.mb_str());

	char buf[PATH_MAX], *p;
	const char *cp;
	if ((cp = strrchr(ifnameBuf, '/')) != NULL)
	{
		++cp;
	} else {
		if ((cp = strrchr(ifnameBuf, '\\')) != NULL)
			++cp;
		else
			cp = ifnameBuf;
	}
	strcpy(buf, cp);
	for (p = buf; *p != '\0'; ++p)
	{
		if (!isalnum(*p))
			*p = '_';
	}
	fprintf(ofile, "static %sunsigned char %s[] = {\n", useConst ? "const " : "", buf);
	int c, col = 1;
	while ((c = myfgetc(ifile, zeroTerminated)) != EOF)
	{
		if (col >= 78 - 6)
		{
			fputc('\n', ofile);
			col = 1;
		}
		fprintf(ofile, "0x%.2x, ", c);
		col += 6;
	}
	fprintf(ofile, "\n};\n");
 
	fclose(ifile);
	fclose(ofile);

    return true;
}
 
/*!
 * Archive utilities
 */

/// Get the zip entry for the given filename
wxZipEntry* AnthemionArchiveUtilities::FindEntry(wxZipInputStream& stream, const wxString& filename)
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
bool AnthemionArchiveUtilities::BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size)
{
    return AnthemionFileUtilities::BufferedCopy(inStream, outStream, size);
}

/// Copy stream to new file
bool AnthemionArchiveUtilities::CopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size)
{
    return AnthemionFileUtilities::CopyStreamToFile(stream, filename, size);
}

/// Copy entry to new file
bool AnthemionArchiveUtilities::CopyEntryToFile(wxZipInputStream& stream, const wxString& filename, wxZipEntry* entry)
{
    stream.OpenEntry(*entry);

    return CopyStreamToFile(stream, filename, stream.GetSize());
}

/// Unarchive to the given folder
bool AnthemionArchiveUtilities::UnzipTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog)
{
    int i = 0;
    wxFFileInputStream inputStr(archive);
    if (inputStr.Ok())
    {
        wxZipInputStream zipStr(inputStr);

        wxZipEntry* zipEntry = NULL;
        while (true)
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
                    AnthemionFileUtilities::MkDirRecursively(path);

                if (!CopyStreamToFile(zipStr, destFilename, zipStr.GetSize()))
                {
                    delete zipEntry;
                    return false;
                }

            }
            i ++;
        }
    }

    return true;
}

/// Get the number of entries in the zip file
int AnthemionArchiveUtilities::GetZipEntryCount(const wxString& filename)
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
bool AnthemionArchiveUtilities::GUnzipTo(const wxString& archive, const wxString& destinationFile)
{
    wxFFileInputStream inputStream(archive);
    wxZlibInputStream zStream(inputStream);
    wxFFileOutputStream outputStream(destinationFile);

    return AnthemionFileUtilities::BufferedCopy(zStream, outputStream);
}

/// Unarchive to the given folder, optionally notifying the progress dialog
bool AnthemionArchiveUtilities::UntarTo(const wxString& archive, const wxString& destinationFolder, wxProgressDialog* progressDialog)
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
                        AnthemionFileUtilities::MkDirRecursively(path);

                    if (!CopyStreamToFile(tarStr, destFilename, tarStr.GetSize()))
                    {
                        delete tarEntry;
                        return false;
                    }
                    else
                    {
#ifdef __UNIX__
                        AnthemionFileUtilities::Chmod(destFilename, tarEntry->GetMode());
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
bool AnthemionArchiveUtilities::CopyTo(const wxString& relativeTo, const wxArrayString& files, const wxString& destinationFolder, wxProgressDialog* progressDialog)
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
            AnthemionFileUtilities::MkDirRecursively(path);

        if (!wxCopyFile(sourceFile, destFilename))
            return false;
    }

    return true;
}


// Make a function key accelerator on Mac and other platforms
wxString AnthemionUI::MakeAccelerator(const wxString& label, const wxString& generalAcc, const wxString& macAcc)
{
#ifdef __WXMAC__
    wxString str = label;
    if (!macAcc.IsEmpty())
        str += wxT("\t") + macAcc;
#else
    wxUnusedVar(macAcc);
    wxString str = label;
    if (!generalAcc.IsEmpty())
        str += wxT("\t") + generalAcc;
#endif
    return str;
}

/// Interpret command line as an array
wxArrayString AnthemionFileUtilities::SplitCommand(const wxString& command)
{
    wxArrayString args;

    if (command.empty())
        return args;

    int argc = 0;
    wxString argument;
    const wxChar *cptr = command.c_str();
    wxChar quotechar = wxT('\0'); // is arg quoted?
    bool escaped = false;

    // split the command line in arguments
    do
    {
        argument = wxEmptyString;
        quotechar = wxT('\0');

        // eat leading whitespace:
        while ( wxIsspace(*cptr) )
            cptr++;

        if ( *cptr == wxT('\'') || *cptr == wxT('"') )
            quotechar = *cptr++;

        do
        {
            if ( *cptr == wxT('\\') && ! escaped )
            {
                escaped = true;
                cptr++;
                continue;
            }

            // all other characters:
            argument += *cptr++;
            escaped = false;

            // have we reached the end of the argument?
            if ( (*cptr == quotechar && ! escaped)
                 || (quotechar == wxT('\0') && wxIsspace(*cptr))
                 || *cptr == wxT('\0') )
            {
                args.Add(argument);
                argc++;

                // if not at end of buffer, swallow last character:
                if(*cptr)
                    cptr++;

                break; // done with this one, start over
            }
        } while(*cptr);
    } while(*cptr);

    return args;
}    

/// Find file/command on path, or empty string if not found
wxString AnthemionFileUtilities::FindInPath(const wxString& cmd)
{
    wxPathList pathList;
    pathList.AddEnvList(wxT("PATH"));
    wxString fullPath = pathList.FindValidPath(cmd);
    return fullPath;
}

// Helper for stCreateAcceleratorTableForMenuBar
void AnthemionUI::AddAccelerators(wxList& accelEntries, wxMenu* menu)
{
    size_t i;
    for (i = 0; i < menu->GetMenuItems().GetCount(); i++)
    {
        wxMenuItem* item = (wxMenuItem*) menu->GetMenuItems().Item(i)->GetData();
        if (item->GetSubMenu())
        {
            AddAccelerators(accelEntries, item->GetSubMenu());
        }
        else if (!item->GetItemLabel().IsEmpty())
        {
            wxAcceleratorEntry* entry = wxAcceleratorEntry::Create(item->GetItemLabel());
            if (entry)
            {
                int flags = entry->GetFlags();

                // Interpret wxACCEL_CTRL as wxACCEL_CMD on Mac
#ifdef __WXMAC__
                if (flags & wxACCEL_CTRL)
                {
                    flags &= ~wxACCEL_CTRL;
                    flags |= wxACCEL_CMD;
                }
#endif
                entry->Set(flags, entry->GetKeyCode(), item->GetId());
                accelEntries.Append((wxObject*) entry);
            }
        }
    }
}

// Create an accelerator table consisting of all the accelerators
// from the menubar in the given menus
wxAcceleratorTable AnthemionUI::CreateAcceleratorTableForMenuBar(wxMenuBar* menuBar, const wxArrayString& menus)
{
    wxList accelEntries;

    size_t i;
    for (i = 0; i < menus.GetCount(); i++)
    {
        wxString menuTitle = menus[i];
        int idx = menuBar->FindMenu(menuTitle);
        if (idx == -1)
            idx = menuBar->FindMenu(wxGetTranslation(menuTitle));
        wxMenu* menu = idx == -1 ? NULL : menuBar->GetMenu(idx);
        if (!menu)
        {
#ifdef __WXDEBUG__
            wxLogError(wxT("No menu for %s"), menuTitle.c_str());
#endif
        }
        else
        {
            AddAccelerators(accelEntries, menu);
        }
    }

    size_t n = accelEntries.GetCount();

    if (n == 0)
        return wxAcceleratorTable();

    wxAcceleratorEntry* entries = new wxAcceleratorEntry[n];

    for (i = 0; i < accelEntries.GetCount(); i++)
    {
        wxAcceleratorEntry* entry = (wxAcceleratorEntry*) accelEntries.Item(i)->GetData();
        entries[i] = (*entry);
        delete entry;
        
    }

    wxAcceleratorTable table(n, entries);
    delete[] entries;

    return table;
}

/// Create an accelerator table consisting of all the accelerators
/// the given menu
wxAcceleratorTable AnthemionUI::CreateAcceleratorTableForMenu(wxMenu* menu)
{
    wxList accelEntries;

    AddAccelerators(accelEntries, menu);

    size_t n = accelEntries.GetCount();

    if (n == 0)
        return wxAcceleratorTable();

    wxAcceleratorEntry* entries = new wxAcceleratorEntry[n];

    size_t i;
    for (i = 0; i < accelEntries.GetCount(); i++)
    {
        wxAcceleratorEntry* entry = (wxAcceleratorEntry*) accelEntries.Item(i)->GetData();
        entries[i] = (*entry);
        delete entry;
        
    }

    wxAcceleratorTable table(n, entries);
    delete[] entries;

    return table;
}

// wxChildWindowFromPoint
//
// This is a routine derived from wxFindWindowAtPoint (the unexported variant thereof).
// It finds the child window of a window passed as a parameter, which contains the point
// passed in. It fill find the deepest such child window. If no child window contains the
// point passed in, it will return a pointer to the window itself, unless that also
// does not contain the point in question, in which case it will return NULL.
// The "hidden" flag determines whether or not it should examine windows which are
// hidden (i.e. for which IsShown() is false). The routine can be passed a depth
// to recurse to, negative depth being infinite recursion, zero meaning do not look at
// child windows, and positive meaning a limited depth.
//
// Inputs:
//   wxWindow * win       The window to examine, plus children thereof
//   const wxPoint& pt    The coordinate, in screen coords
//   bool hidden          Flag, true to examine hidden windows as well (defaults to true)
//   int depth            Depth of recursion; zero to not recurse, positive for that number
//                        of levels, negative for infinite recursion (defaults to 1)
// Returns:
//   wxWindow *           Pointer to the deepest window searched containing pt, or NULL

wxWindow* AnthemionUI::ChildWindowFromPoint(wxWindow* win, const wxPoint& pt, bool hidden /* =true */, int depth /* =-1 */)
{
    bool shown = win->IsShown();

    if (win->IsKindOf(CLASSINFO(wxMDIChildFrame)))
    {
        wxWindow * pParent=win;
        // Look for a wxMDIParentFrame
        while ((pParent = /*assignment*/ pParent->GetParent()) && !(pParent->IsKindOf(CLASSINFO(wxMDIParentFrame)))) {}
        if (pParent)
        {
            // If this isn't the active child, then treat it as if it was hidden.
            if (((wxMDIParentFrame *)pParent)->GetActiveChild() != win)
                shown=FALSE;
        }
    }

    if (!(hidden || shown))
        return NULL;

    // Hack for wxNotebook case: at least in wxGTK, all pages
    // claim to be shown, so we must only deal with the selected one.
#if wxUSE_NOTEBOOK
    // If depth is >0, we want to descend as we have more searching to do. If depth
    // is negative, that means descend to infinite depth. So don't descend if depth
    // is exactly zero
    if (depth && (win->IsKindOf(CLASSINFO(wxNotebook))))
    {
      wxNotebook* nb = (wxNotebook*) win;
      int sel = nb->GetSelection();
      if (sel >= 0)
      {
        wxWindow* child = nb->GetPage(sel);
        wxWindow* foundWin = ChildWindowFromPoint(child, pt, hidden, (depth<0)?depth:depth-1);
        if (foundWin)
           return foundWin;
      }
    }
#endif

    // If depth is >0, we want to descend as we have more searching to do. If depth
    // is negative, that means descend to infinite depth. So don't descend if depth
    // is exactly zero
    if (depth)
    {
        wxWindowList::compatibility_iterator node = win->GetChildren().GetLast();
        while (node)
        {
            wxWindow* child = node->GetData();
            wxWindow* foundWin = ChildWindowFromPoint(child, pt, hidden, (depth<0)?depth:depth-1);
            if (foundWin)
              return foundWin;
            node = node->GetPrevious();
        }
    }

    wxPoint pos = win->GetPosition();
    wxSize sz = win->GetSize();
    if (win->GetParent() && !win->IsTopLevel()) // Do not translate coords in TLWs as they are already screen coords
    {
        pos = win->GetParent()->ClientToScreen(pos);
    }

    wxRect rect(pos, sz);
    if (rect.Contains(pt))
        return win;
    else
        return NULL;
}

// The same routine again but without the window hint

wxWindow* AnthemionUI::ChildWindowFromPoint(const wxPoint& pt, bool hidden /* =true */, int depth /* =-1 */)
{
    // Go backwards through the list since windows
    // on top are likely to have been appended most
    // recently.
    wxWindowList::compatibility_iterator node = wxTopLevelWindows.GetLast();
    while (node)
    {
        wxWindow* win = node->GetData();
        wxWindow* found = AnthemionUI::ChildWindowFromPoint(win, pt, hidden, depth);
        if (found)
            return found;
        node = node->GetPrevious();
    }
    return NULL;
}

/// Get an appropriate control border style
wxBorder AnthemionUI::GetControlBorderStyle()
{
#if wxCHECK_VERSION(2,9,0)
    return wxBORDER_THEME;
#else
#ifdef __WXMSW__
#if defined(__POCKETPC__) || defined(__SMARTPHONE__)
    return wxBORDER_SIMPLE;
#elif wxUSE_UXTHEME
    if (wxUxThemeEngine::GetIfActive())
        return wxBORDER_THEME;
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
#endif
}

#define ADD_ENCODING(a, b) arr.Add(b);

/// Gets character set names
bool AnthemionUI::GetCharacterSetNames(wxArrayString& arr)
{
    ADD_ENCODING(_T("Unicode UTF-8"),                   _T("utf-8"))
    ADD_ENCODING(_T("ISO Latin 1 (West European)"),     _T("iso-8859-1"))
    ADD_ENCODING(_T("ISO Latin 2 (East European)"),     _T("iso-8859-2"))
    ADD_ENCODING(_T("ISO Latin 3 (South European)"),    _T("iso-8859-3"))
    ADD_ENCODING(_T("ISO Latin 4 (North European)"),    _T("iso-8859-4"))
    ADD_ENCODING(_T("ISO Cyrillic"),                    _T("iso-8859-5"))
    ADD_ENCODING(_T("ISO Arabic"),                      _T("iso-8859-6"))
    ADD_ENCODING(_T("ISO Greek"),                       _T("iso-8859-7"))
    ADD_ENCODING(_T("ISO Hebrew"),                      _T("iso-8859-8"))
    ADD_ENCODING(_T("ISO Latin 5 (Turkish)"),           _T("iso-8859-9"))
    ADD_ENCODING(_T("ISO Latin 6 (Nordic)"),            _T("iso-8859-10"))
    ADD_ENCODING(_T("ISO Thai"),                        _T("iso-8859-11"))
    ADD_ENCODING(_T("ISO Latin 7 (Baltic)"),            _T("iso-8859-13"))
    ADD_ENCODING(_T("ISO Latin 8 (Celtic)"),            _T("iso-8859-14"))
    ADD_ENCODING(_T("ISO Latin 9"),                     _T("iso-8859-15"))

    ADD_ENCODING(_T("Windows 437 (Original)"),          _T("windows-437"))
    ADD_ENCODING(_T("Windows 850 (Latin 1)"),           _T("windows-850"))
    ADD_ENCODING(_T("Windows 852 (Latin 2)"),           _T("windows-852"))
    ADD_ENCODING(_T("Windows 855 (Cyrillic)"),          _T("windows-855"))
    ADD_ENCODING(_T("Windows 856 (Cyrillic)"),          _T("windows-856"))
    ADD_ENCODING(_T("Windows 874 (Thai)"),              _T("windows-874"))
    ADD_ENCODING(_T("Windows 932 (Japanese)"),          _T("windows-932"))
    ADD_ENCODING(_T("Windows 936 (Simplified Chinese)"),_T("windows-936"))
    ADD_ENCODING(_T("Windows 949 (Korean)"),            _T("windows-949"))
    ADD_ENCODING(_T("Windows 950 (Traditional Chinese)"),_T("windows-950"))

    ADD_ENCODING(_T("Windows 1250 (East European)"),    _T("windows-1250"))
    ADD_ENCODING(_T("Windows 1251 (Cyrillic)"),         _T("windows-1251"))
    ADD_ENCODING(_T("Windows 1252 (West European)"),    _T("windows-1252"))
    ADD_ENCODING(_T("Windows 1253 (Greek)"),            _T("windows-1253"))
    ADD_ENCODING(_T("Windows 1254 (Turkish)"),          _T("windows-1254"))
    ADD_ENCODING(_T("Windows 1255 (Hebrew)"),           _T("windows-1255"))
    ADD_ENCODING(_T("Windows 1256 (Arabic)"),           _T("windows-1256"))
    ADD_ENCODING(_T("Windows 1257 (Baltic)"),           _T("windows-1257"))
    ADD_ENCODING(_T("Windows 1258 (Vietnamese)"),       _T("windows-1258"))

    ADD_ENCODING(_T("US ASCII"),                        _T("us-ascii"))

    ADD_ENCODING(_T("KOI8 (Russian)"),                  _T("koi8-r"))
    ADD_ENCODING(_T("KOI8 (Ukrainian)"),                _T("koi8-r-u")) // ?

    return true;
}

/*!
 * File auto-saving and recovery
 */

/// Write auto-save information to the config. This tells a later invocation of the program
/// that an auto-save file exists.
bool AnthemionAutoSave::RecordAutoSaveInfo(const wxString& group, wxConfigBase& config, const wxString& filename, const wxString& autoSaveFilename)
{
    config.SetPath(group);

    // First see if there's already a section for this file.
    wxString key = FindEntry(config, filename);

    if (key.IsEmpty())
    {
        int i = 0;
        do
        {
            key.Printf(wxT("AutoSave%d"), i);
            i ++;
        } while (config.Exists(key));
    }

    wxString autoSaveF(autoSaveFilename);
    if (autoSaveF.IsEmpty())
        autoSaveF = GetAutoSaveFileName(filename);

    wxString value = filename + wxT("|") + autoSaveF;

    config.Write(key, value);

    config.SetPath(wxT(".."));

    return true;
}

/// Clear auto-save for this file.
bool AnthemionAutoSave::ClearAutoSaveInfo(const wxString& group, wxConfigBase& config, const wxString& filename)
{
    config.SetPath(group);

    // First see if there's already a section for this file.
    wxString key = FindEntry(config, filename);
    if (!key.IsEmpty() && config.Exists(key))
        config.DeleteEntry(key, false /* don't delete group */);

    config.SetPath(wxT(".."));

    return true;
}

/// Clear all auto-save info
bool AnthemionAutoSave::ClearAllAutoSaveInfo(const wxString& group, wxConfigBase& config)
{
    return config.DeleteGroup(group);
}

/// Get the auto-save file for this file
wxString AnthemionAutoSave::GetAutoSaveFileName(const wxString& filename) const
{
    // wxString tempDir = AnthemionFileUtilities::GetTempDir();

    wxString path, name, ext;
    wxSplitPath(filename, & path, & name, & ext);

    wxString autoSaveName(path + wxFILE_SEP_PATH + name + wxT("-autosave"));
    autoSaveName += wxT(".") + ext;


    return autoSaveName;
}

/// Are there any files that need to be recovered?
bool AnthemionAutoSave::GetAutoSaveFilesToRecover(const wxString& group, wxConfigBase& config, wxArrayString& filenames, wxArrayString& autoSaveFilenames)
{
    config.SetPath(group);

    filenames.Clear();
    autoSaveFilenames.Clear();

    long index;
    wxString key;
    wxString entryName;
    if (config.GetFirstEntry(entryName, index))
    {
        do
        {
            wxString filenamePair;
            config.Read(entryName, & filenamePair);

            wxString actualFilename = filenamePair.BeforeFirst(wxT('|'));
            wxString autoSaveFilename = filenamePair.AfterLast(wxT('|'));

            filenames.Add(actualFilename);
            autoSaveFilenames.Add(autoSaveFilename);

        } while (config.GetNextEntry(entryName, index));
    }

    config.SetPath(wxT(".."));
    return filenames.GetCount() > 0;
}

/// Set last saved to now
void AnthemionAutoSave::RecordLastSaved()
{
    m_lastSaved = wxGetLocalTime();
}

/// Is it time to auto-save
bool AnthemionAutoSave::ShouldAutoSave(long autoSaveInterval) const
{
    if (autoSaveInterval > 0 && (wxGetLocalTime() > (m_lastSaved + autoSaveInterval*60)))
        return true;
    else
        return false;
}

/// Find entry for filename
wxString AnthemionAutoSave::FindEntry(wxConfigBase& config, const wxString& filename)
{
    long index;
    wxString key;
    wxString entryName;
    if (config.GetFirstEntry(entryName, index))
    {
        do
        {
            wxString filenamePair;
            config.Read(entryName, & filenamePair);

            wxString actualFilename = filenamePair.BeforeFirst(wxT('|'));
            wxString autoSaveFilename = filenamePair.AfterLast(wxT('|'));

            if (filename == actualFilename)
            {
                key = entryName;
                break;
            }
        } while (config.GetNextEntry(entryName, index));
    }
    return key;
}

void wbParseVersion(const wxString& version, long& major, long& minor, long& release)
{
    wxString s = version;
    wxString majorStr = s.BeforeFirst(wxT('.'));
    s = s.AfterFirst(wxT('.'));

    wxString minorStr = s.BeforeFirst(wxT('.'));
    wxString releaseStr = s.AfterFirst(wxT('.'));

    if (majorStr == wxT("x"))
        major = 0;
    else
        major = wxAtoi(majorStr);

    if (minorStr == wxT("x"))
        minor = 0;
    else
        minor = wxAtoi(minorStr);

    if (releaseStr == wxT("x"))
        release = 0;
    else
        release = wxAtoi(releaseStr);
}

// Check that version1 > version2
bool wbVersionGt(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return (major1 > major2 ||
    (major1 == major2 && minor1 > minor2) ||
    (major1 == major2 && minor1 == minor2 && release1 > release2)) ;
}

bool wbVersionGt(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionGt(major1, minor1, release1, major2, minor2, release2);
}

// Check that version1 == version2
bool wbVersionEq(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return (major1 == major2 && minor1 == minor2 && release1 == release2) ;
}

bool wbVersionEq(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionEq(major1, minor1, release1, major2, minor2, release2);
}

// Check that version1 >= version2
bool wbVersionGe(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return wbVersionGt(major1, minor1, release1, major2, minor2, release2) ||
           wbVersionEq(major1, minor1, release1, major2, minor2, release2);
}

bool wbVersionGe(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionGe(major1, minor1, release1, major2, minor2, release2);
}

bool wbVersionAny(const wxString& version)
{
    return version.IsEmpty() || version == wxT("<Any>") ;
}

bool wbCheckSystemFontName(const wxString& systemFont, int* fontIdentifier)
{
    int id = -1;
    if (systemFont == wxT("wxSYS_OEM_FIXED_FONT"))
    {
        id = wxSYS_OEM_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_ANSI_FIXED_FONT"))
    {
        id = wxSYS_ANSI_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_ANSI_FIXED_FONT"))
    {
        id = wxSYS_ANSI_FIXED_FONT;
    }
    else if (systemFont == wxT("wxSYS_SYSTEM_FONT"))
    {
        id = wxSYS_SYSTEM_FONT;
    }
    else if (systemFont == wxT("wxSYS_DEVICE_DEFAULT_FONT"))
    {
        id = wxSYS_DEVICE_DEFAULT_FONT;
    }
    else if (systemFont == wxT("wxSYS_DEFAULT_GUI_FONT"))
    {
        id = wxSYS_DEFAULT_GUI_FONT;
    }
    if (fontIdentifier)
        (*fontIdentifier) = id;

    return (id != -1);
}

wxFont wbSystemFontNameToFont(const wxString& systemFont)
{
    int id;
    if (wbCheckSystemFontName(systemFont, & id))
    {
        return wxSystemSettings::GetFont((wxSystemFont) id);
    }
    else
        return wxFont();
}

// Convert font to font spec:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontToFontSpec(const wxFont& font, wxString& fontSpec)
{
    fontSpec = wxEmptyString;
    if (!font.Ok())
        return FALSE;

    wxString strFamily = font.GetFamilyString();
    wxString strStyle = font.GetStyleString();
    wxString strWeight = font.GetWeightString();
    wxString strUnderline = font.GetUnderlined() ? wxT("true") : wxT("false") ;
    wxString strFacename = font.GetFaceName();

    fontSpec.Printf(wxT("%d, %s, %s, %s, %s, %s"),
                font.GetPointSize(), (const wxChar*) strFamily,
                (const wxChar*) strStyle, (const wxChar*) strWeight,
                (const wxChar*) strUnderline, (const wxChar*) strFacename);

    return TRUE;
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& fontSpec, wxFont& font)
{
    int pointSize = 10;
    int fontFamily = wxSWISS;
    int fontStyle = wxNORMAL;
    int fontWeight = wxNORMAL;
    bool fontUnderlined = FALSE;
    wxString fontFacename = wxT("");
    wxString systemFont;

    if (fontSpec.IsEmpty())
        return FALSE;

    wbFontSpecToFont(fontSpec, pointSize, fontFamily, fontStyle, fontWeight,
                     fontUnderlined, fontFacename, systemFont);

    if (pointSize <= 0)
        pointSize = 10;

    font = * wxTheFontList->FindOrCreateFont(pointSize, fontFamily, fontStyle,
        fontWeight, fontUnderlined, fontFacename);

    return font.Ok();
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& wholeFontSpec,
                     int& pointSize, int& fontFamily, int& fontStyle, int& fontWeight,
                     bool& fontUnderlined, wxString& fontFacename, wxString& systemFont)
{
    pointSize = 10;
    fontFamily = wxSWISS;
    fontStyle = wxNORMAL;
    fontWeight = wxNORMAL;
    fontUnderlined = FALSE;
    fontFacename = wxT("");

    if (wholeFontSpec.IsEmpty())
        return FALSE;

    wxFont* baselineFont = (wxFont*) wxNORMAL_FONT;
    wxFont baselineSystemFont;

    // See if there's a standard font name, e.g. wxSYS_DEFAULT_GUI_FONT
    // prefixing the font spec
    wxString fontSpec = wholeFontSpec;

    // No commas but non-empty string: must be a font spec.
    if (fontSpec.Length() > 0 && fontSpec.Find(wxT(",")) == wxNOT_FOUND && fontSpec.Find(wxT(":")) == wxNOT_FOUND)
    {
        if (wbCheckSystemFontName(fontSpec))
        {
            systemFont = fontSpec;
            baselineSystemFont = wbSystemFontNameToFont(systemFont);

            pointSize = baselineSystemFont.GetPointSize();
            fontFamily = baselineSystemFont.GetFamily();
            fontStyle = baselineSystemFont.GetStyle();
            fontWeight = baselineSystemFont.GetWeight();
            fontUnderlined = baselineSystemFont.GetUnderlined();
            fontFacename = baselineSystemFont.GetFaceName();

            return true;
        }
        else
        {
            // Maybe it's just a point size
            int ptSz = wxAtoi(fontSpec);
            if (ptSz == -1 || ptSz > 0)
            {
                pointSize = ptSz;
                return true;
            }
            else
                return false;
        }
    }

    if (fontSpec.Find(wxT(":")) != wxNOT_FOUND)
    {
        systemFont = fontSpec.BeforeFirst(wxT(':'));

        if (!wbCheckSystemFontName(systemFont))
        {
            baselineSystemFont = wbSystemFontNameToFont(systemFont);
            baselineFont = & baselineSystemFont;
            systemFont = wxEmptyString;
        }

        fontSpec = fontSpec.AfterFirst(wxT(':'));
    }

    wxStringTokenizer tkz(fontSpec, wxT(","));
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("default"))
            pointSize = baselineFont->GetPointSize();
        // Relative
        else if (!systemFont.IsEmpty() && !token.IsEmpty() && token[0] == wxT('*'))
        {
            token = token.Mid(1);

            // In case we have e.g. German locale
            double value = 1.0;
            if (!token.ToDouble(&value))
            {
                token.Replace(wxT("."), wxT(","));
                token.ToDouble(&value);
            }
            pointSize = int(baselineFont->GetPointSize() * value);
        }
        else
            pointSize = wxAtoi(token);
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxSWISS"))
            fontFamily = wxSWISS;
        else if (token == wxT("wxDECORATIVE"))
            fontFamily = wxDECORATIVE;
        else if (token == wxT("wxROMAN"))
            fontFamily = wxROMAN;
        else if (token == wxT("wxSCRIPT"))
            fontFamily = wxSCRIPT;
        else if (token == wxT("wxMODERN"))
            fontFamily = wxMODERN;
        else if (token == wxT("default"))
            fontFamily = baselineFont->GetFamily();
        else
            fontFamily = wxDEFAULT;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxSLANT"))
            fontStyle = wxSLANT;
        else if (token == wxT("wxITALIC"))
            fontStyle = wxITALIC;
        else
            fontStyle = wxNORMAL;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token == wxT("wxLIGHT"))
            fontWeight = wxLIGHT;
        else if (token == wxT("wxBOLD"))
            fontWeight = wxBOLD;
        else if (token == wxT("default"))
            fontWeight = baselineFont->GetWeight();
        else
            fontWeight = wxNORMAL;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        token.MakeLower();
        if (token == wxT("default"))
            fontUnderlined = baselineFont->GetUnderlined();
        else if (token == wxT("true") || token == wxT("yes"))
            fontUnderlined = TRUE;
        else
            fontUnderlined = FALSE;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        if (token.IsEmpty())
            fontFacename = wxEmptyString;
        else if (token == wxT("default"))
            fontFacename = baselineFont->GetFaceName();
        else
            fontFacename = token;
    }
    return TRUE;
}

// Convert font spec to font:
// pointSize, Family, Style, Weight, Underline, Facename
bool wbFontSpecToFont(const wxString& wholeFontSpec,
                     wxString& pointSizeStr, wxString& fontFamily, wxString& fontStyle, wxString& fontWeight,
                     wxString& fontUnderlinedStr, wxString& fontFacename, wxString& systemFont)
{
    bool fontUnderlined = false;
    fontFamily = wxT("wxSWISS");
    fontStyle = wxT("wxNORMAL");
    fontWeight = wxT("wxNORMAL");
    fontUnderlined = FALSE;
    fontFacename = wxT("");

    // See if there's a standard font name, e.g. wxSYS_DEFAULT_GUI_FONT
    // prefixing the font spec
    wxString fontSpec = wholeFontSpec;

    // No commas but non-empty string: must be a font spec.
    if (fontSpec.Length() > 0 && fontSpec.Find(wxT(",")) == wxNOT_FOUND && fontSpec.Find(wxT(":")) == wxNOT_FOUND)
    {
        if (wbCheckSystemFontName(fontSpec))
        {
            systemFont = fontSpec;
            pointSizeStr = fontFamily = fontStyle = fontWeight = fontUnderlinedStr = fontFacename = wxT("default");
            return true;
        }
        else
        {
            // Maybe it's just a point size
            int ptSz = wxAtoi(fontSpec);
            if (ptSz == -1 || ptSz > 0)
            {
                pointSizeStr = fontSpec;
                return true;
            }
            else
                return false;
        }
    }

    if (fontSpec.IsEmpty())
        return false;

    if (fontSpec.Find(wxT(":")) != wxNOT_FOUND)
    {
        systemFont = fontSpec.BeforeFirst(wxT(':'));
        if (!wbCheckSystemFontName(systemFont))
            systemFont = wxEmptyString;
        fontSpec = fontSpec.AfterFirst(wxT(':'));
    }

    wxStringTokenizer tkz(fontSpec, wxT(","));
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        pointSizeStr = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontFamily = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontStyle = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontWeight = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        token.MakeLower();
        fontUnderlinedStr = token;
    }
    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        token.Trim(TRUE);
        token.Trim(FALSE);
        fontFacename = token;
    }
    return TRUE;
}


// Generate wxFont construction code for the given font spec
wxString wbFontSpecToCode(const wxString& fontStr)
{
    wxString str;

    if (!fontStr.IsEmpty())
    {
        wxString pointSizeStr;
        wxString underlinedStr;
        wxString fontFamily = wxT("wxDEFAULT");
        wxString fontStyle = wxT("wxNORMAL");
        wxString fontWeight = wxT("wxNORMAL");
        wxString fontFace ;
        wxString systemFont;

        wxString baselineFontName = wxT("wxNORMAL_FONT->");

        wbFontSpecToFont(fontStr, pointSizeStr, fontFamily, fontStyle, fontWeight, underlinedStr, fontFace, systemFont);

        if (!systemFont.IsEmpty())
            baselineFontName = wxString(wxT("wxSystemSettings::GetFont(")) + systemFont + wxT(").");

        if (fontFamily == wxT("default"))
            fontFamily = baselineFontName + wxT("GetFamily()");
        if (fontStyle == wxT("default"))
            fontStyle = baselineFontName + wxT("GetStyle()");
        if (fontWeight == wxT("default"))
            fontWeight = baselineFontName + wxT("GetWeight()");
        if (fontFace == wxT("default"))
            fontFace = baselineFontName + wxT("GetFaceName()");
        else
            fontFace = wxT("wxT(\"") + fontFace + wxT("\")");

        wxString pointSizeText;

        pointSizeStr.Trim(true);
        pointSizeStr.Trim(false);

        if (pointSizeStr == wxT("default") || pointSizeStr == wxT("0"))
            pointSizeText = baselineFontName + wxT("GetPointSize()");
        // Relative (if system font is not empty)
        else if (!systemFont.IsEmpty() && !pointSizeStr.IsEmpty() && pointSizeStr[0] == wxT('*'))
        {
            pointSizeStr = pointSizeStr.Mid(1);
            pointSizeText = wxString(wxT("int(")) + baselineFontName + wxT("GetPointSize()*") + pointSizeStr + wxT(")");
        }
        else
            pointSizeText = pointSizeStr;

        // Not sure why this should happen, but apparently it sometimes does
        if (pointSizeText.IsEmpty())
            pointSizeText = wxT("-1");

        str << wxT("wxFont(") ;
        str << pointSizeText << wxT(", ") << fontFamily << wxT(", ") << fontStyle << wxT(", ");
        str << fontWeight << wxT(", ");

        if (underlinedStr == wxT("default"))
            str << baselineFontName + wxT("GetUnderlined(), ");
        else if (underlinedStr.Lower() == wxT("yes") || underlinedStr.Lower() == wxT("true") || underlinedStr.Lower() == wxT("1"))
            str << wxT("true, ");
        else
            str << wxT("false, ");
        str << fontFace ;
        str << wxT(")");
    }
    else
        str = wxT("wxFont()");
    return str;
}

/*!
 * Data utilities
 */

/// Remove duplicates from array, sorting in the process
bool AnthemionDataUtilities::Dedupe(wxArrayString& arr)
{
    arr.Sort();
    size_t i;
    int count = arr.GetCount();
    int originalCount = count;
    for (i = 0; i < (size_t) count; i++)
    {
        if (i > 0 && arr[i] == arr[i-1])
        {
            arr.RemoveAt(i);
            i --;
            count --;
        }
    }

    return count != originalCount;
}
