/////////////////////////////////////////////////////////////////////////////
// Name:        appresources.h
// Purpose:     Binary/text application resources helper class
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-22
// RCS-ID:      $Id: appresources.h,v 1.2 2007/01/16 01:49:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef __WX_APPRESOURCES_H_
#define __WX_APPRESOURCES_H_

class WXDLLEXPORT wxFileSystem;

/*!
 * wxAppResources defines functionality for loading bitmap,
 * text and other resources in a zip file.
 */

class wxAppResources: public wxObject
{
    DECLARE_CLASS(wxAppResources)
public:

    // Constructor.
    wxAppResources();

    // Destructor.
    ~wxAppResources();

    // Initialises resources, creating a file system object.
    bool Init(const wxString& appDir, const wxString& resourcesFilename);

// Accessors

    // Set the application directory.
    void SetAppDir(const wxString& appDir ) { m_appDir = appDir; }

    // Returns the application directory.
    wxString GetAppDir() const { return m_appDir; }

    // Prepend the current app program directory to the name
    wxString GetFullAppPath(const wxString& filename) const;

    // Returns the resources archive filename.
    wxString GetAppResourcesFilename() const ;

    // Returns the resources archive URL
    wxString GetAppResourcesURL() const ;

    // Returns the resources filename.
    void SetAppResourcesFilename(const wxString& filename) { m_resourcesFilename = filename; }

    // Get the full URL name for a file in the resources archive
    wxString GetFullResourceName(const wxString& filename);

// Operations

    // Load bitmap resources from zip resource file or disk
    virtual bool LoadBitmapResource(wxBitmap& bitmap, const wxString& filename, int bitmapType, bool addToMemoryFS = FALSE);

    // Load bitmap resources from zip resource file or disk, with scaling.
    // On Mac, may load @2x file. On other platforms, scales bitmap.
    virtual bool LoadBitmapResourceWithScaling(wxBitmap& bitmap, const wxString& filename, int bitmapType, double rescaleIfAbove = 1.25, bool addToMemoryFS = FALSE);

    // Load image resources from zip resource file or disk
    virtual bool LoadIconResource(wxIcon& icon, const wxString& filename, int bitmapType, bool addToMemoryFS = FALSE);

    // Load image resources from zip resource file or disk
    virtual bool LoadImageResource(wxImage& image, const wxString& filename, int bitmapType, bool addToMemoryFS = FALSE);

    // Load resources from zip resource file or disk
    virtual bool LoadTextResource(wxString& text, const wxString& filename, bool addToMemoryFS = FALSE);

    // Copy a text file from the zip file into a real file
    virtual bool CopyTextResourceToFile(const wxString& filenameInZip, const wxString& filenameOnDisk);

    // Get a text resource from the memory filesystem
    virtual bool GetMemoryTextResource(const wxString& filename, wxString& text);

    // Read an array of lines from a text file in the resource archive
    virtual bool GetArray(const wxString& filename, wxArrayString& arr);

    wxFileSystem* GetFileSystem() const { return m_fileSystem; }

protected:
    wxString    m_appDir;
    wxString    m_resourcesFilename;

    /// File system object, for accessing files within .bin file
    wxFileSystem*           m_fileSystem;
};

#endif
 // __WX_APPRESOURCES_H_

