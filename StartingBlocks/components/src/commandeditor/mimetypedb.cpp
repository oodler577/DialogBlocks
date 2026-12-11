/////////////////////////////////////////////////////////////////////////////
// Name:        mimetypedb.cpp
// Purpose:     MIME type database
// Author:      Julian Smart
// Modified by:
// Created:     2010-11-30
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/mimetype.h"
#include "wx/filename.h"
#include "wx/fileconf.h"

#include "commandeditor/mimetypedb.h"

WX_DEFINE_OBJARRAY(wxMimeTypeItemArray)

void wxMimeTypeItem::Init()
{
}

void wxMimeTypeItem::Copy(const wxMimeTypeItem& info)
{
    m_extension = info.m_extension;
    m_mimeType = info.m_mimeType;
    m_category = info.m_category;
}

wxMimeTypeDB* wxMimeTypeDB::gs_MimeTypeDB = NULL;

void wxMimeTypeDB::Init()
{
    gs_MimeTypeDB = this;
}

void wxMimeTypeDB::Copy(const wxMimeTypeDB& db)
{
    m_mimeTypes = db.m_mimeTypes;
    m_filename = db.m_filename;
}

wxMimeTypeItem* wxMimeTypeDB::FindMimeType(const wxString& name)
{
    if (name.IsEmpty())
        return NULL;

    wxString name1(name.Lower());

    size_t i;
    for (i = 0; i < m_mimeTypes.GetCount(); i++)
    {
        if (m_mimeTypes[i].m_mimeType.Lower() == name1)
            return & m_mimeTypes[i];
    }
    return NULL;
}

wxMimeTypeItem* wxMimeTypeDB::FindMimeTypeForExtension(const wxString& name)
{
    if (name.IsEmpty())
        return NULL;

    wxString name1(name.Lower());

    size_t i;
    for (i = 0; i < m_mimeTypes.GetCount(); i++)
    {
        if (m_mimeTypes[i].m_extension.Lower() == name1)
            return & m_mimeTypes[i];
    }
    return NULL;
}

void wxMimeTypeDB::AddMimeType(const wxMimeTypeItem& item)
{
    m_mimeTypes.Add(item);
}

void wxMimeTypeDB::AddMimeType(const wxString& ext, const wxString& mimeType, const wxString& category)
{
    wxMimeTypeItem item;
    item.SetExtension(ext);
    item.SetMimeType(mimeType);
    item.SetCategory(category);
    m_mimeTypes.Add(item);
}

bool wxMimeTypeDB::DeleteFileType(int i)
{
    m_mimeTypes.RemoveAt(i);
    return true;
}

bool wxMimeTypeDB::Save(const wxString& filename)
{
    if (wxFileExists(filename))
        wxRemoveFile(filename);

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    size_t i;
    for (i = 0; i < m_mimeTypes.GetCount(); i++)
    {
        const wxMimeTypeItem& item = m_mimeTypes[i];

        config.Write(wxT("/") + item.m_extension + wxT("/MimeType"), item.m_mimeType);
        config.Write(wxT("/") + item.m_extension + wxT("/Category"), item.m_category);
    }

    return true;
}

bool wxMimeTypeDB::Load(const wxString& filename)
{
    if (wxFileExists(filename))
    {
        Clear();
        InitDefaults();
        wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

        long index;
        wxString groupName;
        if (config.GetFirstGroup(groupName, index))
        {
            do
            {
                wxMimeTypeItem item;

                // There may be a default already initialised - override it
                wxMimeTypeItem* existingItem = FindMimeTypeForExtension(groupName);

                item.SetExtension(groupName);
                config.SetPath(wxT("/") + groupName);
            
                config.Read(wxT("MimeType"), & item.m_mimeType);
                config.Read(wxT("Category"), & item.m_category);

                if (existingItem)
                    *(existingItem) = item;
                else
                    m_mimeTypes.Add(item);

                config.SetPath(wxT("/"));
            }
            while (config.GetNextGroup(groupName, index));
        }

        return true;
    }
        
    else
        return false;
}

// Clear
void wxMimeTypeDB::Clear()
{
    m_mimeTypes.Clear();
}

// Get all mime types
void wxMimeTypeDB::GetMimeTypeStrings(wxArrayString& strings)
{
    size_t i;
    for (i = 0; i < m_mimeTypes.GetCount(); i++)
    {
        if (strings.Index(m_mimeTypes[i].GetMimeType()) == wxNOT_FOUND)
            strings.Add(m_mimeTypes[i].GetMimeType());
    }
}

// Initialize with defaults
void wxMimeTypeDB::InitDefaults()
{
    Clear();

    AddMimeType(wxT("mp3"), wxT("audio/mpeg"), wxT("Audio"));
    AddMimeType(wxT("wma"), wxT("audio/x-ms-wma"), wxT("Audio"));
    AddMimeType(wxT("ogg"), wxT("audio/ogg"), wxT("Audio"));
    AddMimeType(wxT("wav"), wxT("audio/vnd.wave"), wxT("Audio"));
    AddMimeType(wxT("aiff"), wxT("audio/x-aiff"), wxT("Audio"));
    AddMimeType(wxT("aac"), wxT("audio/aac"), wxT("Audio"));
    AddMimeType(wxT("m4a"), wxT("audio/m4a"), wxT("Audio"));
    AddMimeType(wxT("mp4"), wxT("audio/mp4"), wxT("Video")); // Video or audio?
    AddMimeType(wxT("webm"), wxT("video/webm"), wxT("Video"));

    // Also use application/vnd.ms-opentype for TTF since otherwise EpubCheck 3 complains for Epub = 3
    AddMimeType(wxT("ttf"), wxT("application/vnd.ms-opentype"), wxT("Font"));
    AddMimeType(wxT("otf"), wxT("application/vnd.ms-opentype"), wxT("Font"));
    AddMimeType(wxT("woff"), wxT("application/font-woff"), wxT("Font"));
    AddMimeType(wxT("woff2"), wxT("application/font-woff2"), wxT("Font"));

    // Newer versions of font media types: see https://en.wikipedia.org/wiki/Web_Open_Font_Format
    AddMimeType(wxT("ttf"), wxT("font/ttf"), wxT("Font"));
    AddMimeType(wxT("otf"), wxT("font/otf"), wxT("Font"));
    AddMimeType(wxT("woff"), wxT("font/woff"), wxT("Font"));
    AddMimeType(wxT("woff2"), wxT("font/woff2"), wxT("Font"));

    AddMimeType(wxT("txt"), wxT("text/plain"), wxT("Book"));
    AddMimeType(wxT("text"), wxT("text/plain"), wxT("Book"));
    AddMimeType(wxT("markdown"), wxT("text/markdown"), wxT("Book"));
    AddMimeType(wxT("md"), wxT("text/markdown"), wxT("Book"));
    AddMimeType(wxT("mdown"), wxT("text/markdown"), wxT("Book"));
    AddMimeType(wxT("mkdn"), wxT("text/markdown"), wxT("Book"));
    AddMimeType(wxT("mdtext"), wxT("text/markdown"), wxT("Book"));
    AddMimeType(wxT("pdf"), wxT("application/pdf"), wxT("Book"));

    AddMimeType(wxT("zip"), wxT("application/zip"), wxT("Other"));
    AddMimeType(wxT("textpack"), wxT("application/zip"), wxT("Other"));

    AddMimeType(wxT("htm"), wxT("text/html"), wxT("Source"));
    AddMimeType(wxT("html"), wxT("text/html"), wxT("Source"));
    AddMimeType(wxT("xhtml"), wxT("application/xhtml+xml"), wxT("Source"));
    AddMimeType(wxT("xml"), wxT("text/xml"), wxT("Source"));
    AddMimeType(wxT("js"), wxT("application/x-javascript"), wxT("Source"));
    AddMimeType(wxT("javascript"), wxT("application/x-javascript"), wxT("Source"));
    AddMimeType(wxT("css"), wxT("text/css"), wxT("Source"));
    AddMimeType(wxT("smil"), wxT("application/smil+xml"), wxT("Source"));
    AddMimeType(wxT("pls"), wxT("application/pls+xml"), wxT("Source"));
    AddMimeType(wxT("ssml"), wxT("application/ssml+xml"), wxT("Source"));
    AddMimeType(wxT("sapi"), wxT("application/sapi+xml"), wxT("Source"));
    AddMimeType(wxT("vtt"), wxT("text/vtt"), wxT("Source"));

    AddMimeType(wxT("jpg"), wxT("image/jpeg"), wxT("Image"));
    AddMimeType(wxT("jpeg"), wxT("image/jpg"), wxT("Image"));
    AddMimeType(wxT("png"), wxT("image/png"), wxT("Image"));
    AddMimeType(wxT("gif"), wxT("image/gif"), wxT("Image"));
    AddMimeType(wxT("svg"), wxT("image/svg+xml"), wxT("Image"));
    AddMimeType(wxT("tiff"), wxT("image/tiff"), wxT("Image"));
    AddMimeType(wxT("tif"), wxT("image/tiff"), wxT("Image"));
    AddMimeType(wxT("bmp"), wxT("image/bmp"), wxT("Image"));
    AddMimeType(wxT("xpm"), wxT("image/x-xpixmap"), wxT("Image"));

    AddMimeType(wxT("mpg"), wxT("video/mpeg"), wxT("Video"));
    AddMimeType(wxT("mpeg"), wxT("video/mpeg"), wxT("Video"));
    AddMimeType(wxT("mp4"), wxT("video/mp4"), wxT("Video")); // Both video and audio
    //AddMimeType(wxT("m4v"), wxT("video/m4v"), wxT("Video"));
    AddMimeType(wxT("m4v"), wxT("video/mpeg4"), wxT("Video"));
    AddMimeType(wxT("mov"), wxT("video/quicktime"), wxT("Video"));
    AddMimeType(wxT("wmv"), wxT("video/x-ms-wmv"), wxT("Video"));
    AddMimeType(wxT("avi"), wxT("video/x-msvideo"), wxT("Video"));
}
