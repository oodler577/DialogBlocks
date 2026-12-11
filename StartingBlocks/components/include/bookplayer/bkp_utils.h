/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_utils.h
// Purpose:     Book player framework - utilities for archives and more
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_UTILS_H_
#define _BKP_UTILS_H_

/*!
 * Includes
 */

#include "wx/dir.h"

/*!
 * Styles and types
 */

enum
{
	// overwrite the destination file if it exists
	wxBKP_COPYFILE_OVERWRITE = 1,

	// don't fail if the permissions of the destination file can't be
	// set (after successful copy)
	wxBKP_COPYFILE_IGNORE_PERMISSIONS = 2
};

/*!
 * Forward declarations
 */

class wxInputStream;
class wxOutputStream;
class wxFileHistory;
class wxFileOutputStream;
class wxConfigBase;
class wxZipEntry;
class wxZipInputStream;
class wxProgressDialog;

/**
    @class wxBKPFileUtilities
 */

class wxBKPFileUtilities
{    
public:
// Constructors

    wxBKPFileUtilities() {}

// Operations

    /// Append paths without duplicating separator;
    static wxString AppendPaths(const wxString& p1, const wxString& p2, const wxString& sep = wxFILE_SEP_PATH);
    
    /// Make sure the folder exists, otherwise create recursively.
    static bool MkDirRecursively(const wxString& path);

    /// Remove dir recursively
    static bool RemoveDirRecursively(const wxString& path);

    /// Change the Unix file mode
    static bool Chmod(const wxString& path, int mode, bool addMode = false);

    /// Get the Unix file mode. If path is empty, get the default mode for a new file.
    static int GetFileMode(const wxString& path);

    /// Find the given file under the a path and change its mode
    static bool FindAndChmod(const wxString& searchPath, const wxString& filename, int mode, bool addMode = false);

    /// Copy files in sourceDir to destDir
    static bool CopyDir(const wxString& sourceDir, const wxString& destDir, bool ifNotExists = true, const wxString& wildcard = wxT("*"), int dirFlags = wxDIR_FILES);

    // Replacement for wxWidgets function that fails if can't set permissions
    static bool CopyFile(const wxString& file1, const wxString& file2, int flags = wxBKP_COPYFILE_OVERWRITE | wxBKP_COPYFILE_IGNORE_PERMISSIONS);

    /// Copy a fixed size of data from an input stream to an output stream,
    /// using a buffer to speed it up.
    static bool BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size);
    
    /// Copy data from an input stream to an output stream, using a buffer to speed it up.
    /// This version doesn't need a size.
    static bool BufferedCopy(wxInputStream& inStream, wxOutputStream& outStream);
    
    /// Copy file to stream
    static bool CopyFileToStream(wxOutputStream& stream, const wxString& filename);
    
    /// Copy stream to new file
    static bool CopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size);

};

/**
    @class wxBKPArchiveUtilities
 */

class wxBKPArchiveUtilities
{    
public:
// Constructors

    wxBKPArchiveUtilities() {}

// Operations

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

};

/**
    @class wxBKPUIUtilities
 */

class wxBKPUIUtilities
{    
public:
// Constructors

    wxBKPUIUtilities() {}

// Operations

    // Get a reasonable themed border style
    static wxBorder GetSuitableThemedBorderStyle();

};

#endif
    // _BKP_UTILS_H_
