/////////////////////////////////////////////////////////////////////////////
// Name:        mimetypedb.h
// Purpose:     MIME type database
// Author:      Julian Smart
// Modified by:
// Created:     2010-11-30
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef __MIMETYPEDB_H__
#define __MIMETYPEDB_H__

#include "wx/dynarray.h"

/*!
 * Information about a single extension
 */

class wxMimeTypeItem: public wxObject
{
public:
    wxMimeTypeItem() { Init(); }
    wxMimeTypeItem(const wxMimeTypeItem& info) { Copy(info); }

    void Init();
    void Copy(const wxMimeTypeItem& info);
    void operator=(const wxMimeTypeItem& info) { Copy(info); }

    wxString GetExtension() const { return m_extension; }
    void SetExtension(const wxString& ext) { m_extension = ext; }

    wxString GetMimeType() const { return m_mimeType; }
    void SetMimeType(const wxString& type) { m_mimeType = type; }

    wxString GetCategory() const { return m_category; }
    void SetCategory(const wxString& category) { m_category = category; }

    wxString            m_extension;
    wxString            m_mimeType;
    wxString            m_category;
};

WX_DECLARE_OBJARRAY(wxMimeTypeItem, wxMimeTypeItemArray);

/*!
 * A database of mime types
 */

class wxMimeTypeDB: public wxObject
{
public:
    wxMimeTypeDB() { Init(); }
    ~wxMimeTypeDB() { gs_MimeTypeDB = NULL; }
    wxMimeTypeDB(const wxMimeTypeDB& manager) { Copy(manager); }

    void Init();
    void Copy(const wxMimeTypeDB& manager);
    void operator=(const wxMimeTypeDB& manager) { Copy(manager); }

    const wxMimeTypeItemArray& GetMimeTypes() const { return m_mimeTypes; }
    wxMimeTypeItemArray& GetMimeTypes() { return m_mimeTypes; }

    /// Finds the mime type item by mime type
    virtual wxMimeTypeItem* FindMimeType(const wxString& name);

    /// Finds the mime type for the given extension
    virtual wxMimeTypeItem* FindMimeTypeForExtension(const wxString& name);

    /// Adds a mime type
    virtual void AddMimeType(const wxMimeTypeItem& fileType);
    virtual void AddMimeType(const wxString& ext, const wxString& mimeType, const wxString& category);

    /// Deletes a mime type
    virtual bool DeleteFileType(int i);

    /// Save
    virtual bool Save(const wxString& filename);

    /// Load
    virtual bool Load(const wxString& filename);

    /// Clear
    virtual void Clear();

    /// Initialize with defaults
    void InitDefaults();

    /// Get all mime types
    void GetMimeTypeStrings(wxArrayString& strings);

    const wxString& GetFilename() const { return m_filename; }
    void SetFilename(const wxString& filename) { m_filename = filename; }

    static wxMimeTypeDB* Get() { return gs_MimeTypeDB; }

public:
    wxMimeTypeItemArray m_mimeTypes;
    wxString            m_filename;
    static wxMimeTypeDB* gs_MimeTypeDB;
};

#endif
    // __MIMETYPEDB_H__
