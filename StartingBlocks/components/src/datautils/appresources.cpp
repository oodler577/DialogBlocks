/////////////////////////////////////////////////////////////////////////////
// Name:        appresources.cpp
// Purpose:     Binary/text application resources helper class
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-22
// RCS-ID:      $Id: appresources.cpp,v 1.4 2007/06/17 19:50:04 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/image.h"
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#include "wx/fs_zip.h"
#include "wx/wfstream.h"
#include "wx/filename.h"
#include "wx/txtstrm.h"

#include "datautils/appresources.h"
#include "uiutils/uiutils.h"

static const wxString g_unixPathString(wxT("/"));
static const wxString g_nativePathString(wxFILE_SEP_PATH);

// Returns the file URL for a native path
static wxString wxNativePathToURL( const wxString& path ) 
{
#if wxCHECK_VERSION(2, 5, 0)
    return wxFileSystem::FileNameToURL(path);
#else
    wxString url = path ;
#ifdef __WXMSW__
	// unc notation
	if ( url.Find(wxT("\\\\")) == 0 ) 
	{
		url = url.Mid(2) ;
	}
	else
#endif
	{
//      url = wxT("/") + url ;
	}
	url.Replace(g_nativePathString, g_unixPathString) ;
	url = wxT("file://") + url ;
	return url ;
#endif
}

/*!
 * wxAppResources defines functionality for loading bitmap,
 * text and other resources in a zip file.
 */

IMPLEMENT_CLASS(wxAppResources, wxObject)

// Constructor.
wxAppResources::wxAppResources()
{
    m_fileSystem = NULL;
}

// Destructor.
wxAppResources::~wxAppResources()
{
    delete m_fileSystem;
    m_fileSystem = NULL;
}

// Initialises resources, creating a file system object.
bool wxAppResources::Init(const wxString& appDir, const wxString& resourcesFilename)
{
    m_appDir = appDir;
    m_resourcesFilename = resourcesFilename;
    m_fileSystem = new wxFileSystem;
    
    // Required for advanced HTML help
#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    static bool s_addedZipHandler = false;
    if (!s_addedZipHandler)
    {
        wxFileSystem::AddHandler(new wxZipFSHandler);
        s_addedZipHandler = true;
    }
#endif

    return true;
}

// Returns the resources filename.
wxString wxAppResources::GetAppResourcesFilename() const
{
    if (wxFileName(m_resourcesFilename).IsAbsolute())
        return m_resourcesFilename;
    else
        return GetFullAppPath(m_resourcesFilename);
}

// Returns the resources archive URL
wxString wxAppResources::GetAppResourcesURL() const
{
    return wxFileSystem::FileNameToURL(GetAppResourcesFilename());
}

// Prepend the current app program directory to the name
wxString wxAppResources::GetFullAppPath(const wxString& filename) const
{
    wxString path(GetAppDir());
    if (path.Last() != wxFILE_SEP_PATH && filename[0] != wxFILE_SEP_PATH)
        path += wxFILE_SEP_PATH;
    path += filename;
    
    return path;
}

// Get the full URL name for a file in the resources archive
wxString wxAppResources::GetFullResourceName(const wxString& filename)
{
    wxString archive(GetAppResourcesFilename());
    wxString archiveURL(wxNativePathToURL(archive));
    wxString resourceURL = archiveURL + wxT("#zip:") + filename;
    return resourceURL;
}

// Load bitmap resources from zip resource file or disk
bool wxAppResources::LoadBitmapResource(wxBitmap& bitmap, const wxString& filename, int bitmapType, bool addToMemoryFS)
{
    wxString resourceURL = GetFullResourceName(filename);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        
        wxImage image(* stream, (wxBitmapType) bitmapType);
        bitmap = wxBitmap(image);
        
        delete file;
    }
#endif

    if (!bitmap.Ok())
    {
        wxLogError(wxT("Failed to load bitmap from resources: %s"), resourceURL.c_str());
    }

    if (!bitmap.Ok() && wxFileExists(GetFullAppPath(filename)))
        bitmap.LoadFile(GetFullAppPath(filename), (wxBitmapType) bitmapType);

    if (bitmap.Ok() && addToMemoryFS)
        wxMemoryFSHandler::AddFile(filename, bitmap, (wxBitmapType) bitmapType);

    return bitmap.Ok();
}

// Load bitmap resources from zip resource file or disk, with scaling.
// On Mac, may load @2x file. On other platforms, scales bitmap.
bool wxAppResources::LoadBitmapResourceWithScaling(wxBitmap& bitmap, const wxString& filename, int bitmapType, double rescaleIfAbove, bool addToMemoryFS)
{
    wxString resourceURL = GetFullResourceName(filename);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB

#if wxCHECK_VERSION(3,1,0)
    if (HiDPI::GetBitmapScale(NULL) > 1.0)
    {
        wxString resourceURLx2;

        if (resourceURL.Find(wxT('.')) != wxNOT_FOUND)
        {
            wxString before = resourceURL.BeforeLast(wxT('.'));
            wxString after = resourceURL.AfterLast(wxT('.'));

            resourceURLx2 = before + wxT("@2x") + wxT(".") + after;

            wxFSFile* file = m_fileSystem->OpenFile(resourceURLx2);
            if (file)
            {
                wxInputStream* stream = file->GetStream();

                wxImage image(* stream, (wxBitmapType) bitmapType);
                bitmap = wxBitmap(image, -1, 2.0);

                delete file;
            }
        }
    }
#endif

    if (!bitmap.IsOk())
    {
        wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
        if (file)
        {
            wxInputStream* stream = file->GetStream();

            wxImage image(* stream, (wxBitmapType) bitmapType);

            if (HiDPI::GetContentScaleFactorXY(NULL) > rescaleIfAbove)
                image.Rescale(HiDPI::Scale(image.GetWidth(), NULL), HiDPI::Scale(image.GetHeight(), NULL), wxIMAGE_QUALITY_HIGH);

            bitmap = wxBitmap(image);

            delete file;
        }
    }
#endif

    if (!bitmap.Ok())
    {
        wxLogError(wxT("Failed to load bitmap from resources: %s"), resourceURL.c_str());
    }

    if (!bitmap.Ok() && wxFileExists(GetFullAppPath(filename)))
        bitmap.LoadFile(GetFullAppPath(filename), (wxBitmapType) bitmapType);

    if (bitmap.Ok() && addToMemoryFS)
        wxMemoryFSHandler::AddFile(filename, bitmap, (wxBitmapType) bitmapType);

    return bitmap.Ok();
}

// Load icon resources from zip resource file or disk
bool wxAppResources::LoadIconResource(wxIcon& icon, const wxString& filename, int bitmapType, bool addToMemoryFS)
{
    wxString resourceURL = GetFullResourceName(filename);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        
        wxImage image(* stream, (wxBitmapType) bitmapType);
        icon.CopyFromBitmap(wxBitmap(image));
        
        delete file;
    }
#endif

    if (!icon.Ok() && wxFileExists(GetFullAppPath(filename)))
    {
        icon.LoadFile(GetFullAppPath(filename), (wxBitmapType) bitmapType);
    }

    if (icon.Ok() && addToMemoryFS)
        wxMemoryFSHandler::AddFile(filename, icon, (wxBitmapType) bitmapType);

    return icon.Ok();
}

// Load image resources from zip resource file or disk
bool wxAppResources::LoadImageResource(wxImage& image, const wxString& filename, int bitmapType, bool addToMemoryFS)
{
    wxString resourceURL = GetFullResourceName(filename);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        
        image.LoadFile(* stream, (wxBitmapType) bitmapType);
        
        delete file;
    }
#endif

    if (!image.Ok() && wxFileExists(GetFullAppPath(filename)))
        image.LoadFile(GetFullAppPath(filename), (wxBitmapType) bitmapType);

    if (image.Ok() && addToMemoryFS)
        wxMemoryFSHandler::AddFile(filename, image, (wxBitmapType) bitmapType);

    return image.Ok();
}

// Load resources from zip resource file or disk
bool wxAppResources::LoadTextResource(wxString& text, const wxString& filename, bool addToMemoryFS)
{
    bool success = FALSE;

    wxString resourceURL = GetFullResourceName(filename);

#ifdef __WXDEBUG__
    //    wxLogDebug(wxString::Format(wxT("Resource: %s#zip:%s"), archiveURL.c_str(), filename.c_str()));
#endif

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        size_t sz = stream->GetSize();
        char* buf = new char[sz + 1];
        stream->Read((void*) buf, sz);
        buf[sz] = 0;

        text = wxString(buf, wxConvUTF8);
        if (text.IsEmpty())
            text = wxString(buf, wxConvISO8859_1);
        // text = wxString::FromAscii(buf);

        delete[] buf;

        success = TRUE;
        
        delete file;
    }
#endif

    if (!success && wxFileExists(GetFullAppPath(filename)))
    {
        wxFileInputStream stream(GetFullAppPath(filename));
        size_t sz = stream.GetSize();
        char* buf = new char[sz + 1];
        stream.Read((void*) buf, sz);
        buf[sz] = 0;

        text = wxString(buf, wxConvUTF8);
        //text = wxString::FromAscii(buf);

        delete[] buf;

        success = TRUE;
    }

    if (success && addToMemoryFS)
        wxMemoryFSHandler::AddFile(filename, text);

    return success;
}

// Copy a text file from the zip file into a real file
bool wxAppResources::CopyTextResourceToFile(const wxString& filenameInZip, const wxString& filenameOnDisk)
{
    bool success = FALSE;

    wxString resourceURL = GetFullResourceName(filenameInZip);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        size_t size = stream->GetSize();

        char* buf = new char[size];
        buf[0] = 0;
        stream->Read((void*) buf, size);

        wxFileOutputStream outputStream(filenameOnDisk);
        if (outputStream.Ok())
        {
            outputStream.Write(buf, size);

            success = TRUE;
        }
        
        delete file;
    }
#endif

    return success;
}

// Get a text resource from the memory filesystem
bool wxAppResources::GetMemoryTextResource(const wxString& WXUNUSED(filename), wxString& WXUNUSED(text))
{
#if 0
    wxString s(wxString(wxT("memory:")) + filename);
    wxFSFile* file = GetFileSystem()->OpenFile(s);
    if (file)
    {
        wxInputStream* stream = file->GetStream();

        char* buf = text.GetWriteBuf(stream->GetSize() + 1);
        stream->Read((void*) buf, stream->GetSize());
        buf[stream->GetSize()] = 0;
        text.UngetWriteBuf();

        delete file;
        return TRUE;
    }
    else
#endif
        return FALSE;
}

// Read an array of lines from a text file in the resource archive
bool wxAppResources::GetArray(const wxString& filename, wxArrayString& arr)
{
    arr.Clear();

    wxString resourceURL = GetFullResourceName(filename);

#if wxUSE_STREAMS && wxUSE_ZIPSTREAM && wxUSE_ZLIB
    wxFSFile* file = m_fileSystem->OpenFile(resourceURL);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        wxTextInputStream textInput(* stream, wxT("\t"), wxConvUTF8);
        
        wxString line;
        while (!stream->Eof())
        {
            line = textInput.ReadLine();
            if (!line.IsEmpty())
            {
                arr.Add(line);
            }
        }
        
        delete file;

        return true;
    }
    else
        return false;
#endif


#if 0
    wxFFileInputStream inputStr(wxGetApp().GetAppResourcesFilename());
    
    if (!inputStr.Ok())
        return false;
    
    wxZipInputStream zipStr(inputStr);
    
    wxZipEntry* entry = FindEntry(zipStr, filename));
    if (entry)
    {
        ReadArray(zipStr, entry, & arr);
        delete entry;

        return true;
    }
    else
        return true;
#endif
}
