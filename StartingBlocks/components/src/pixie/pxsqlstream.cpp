/////////////////////////////////////////////////////////////////////////////
// Name:        pxsqlstream.cpp
// Purpose:     SQLite stream classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxsqlstream.h"
#include "wxsqlite3/sqlite3.h"

static wxString UTF8toWxString(const char* localValue)
{
#if wxUSE_UNICODE
  return wxString(localValue, wxConvUTF8);
#else
  return wxString(wxConvUTF8.cMB2WC(localValue), *wxConvCurrent);
#endif
}

wxSQLBlobInputStream::wxSQLBlobInputStream(wxSQLite3Database* db, const wxString& tableName,
                                           const wxString& columnName,
                                           wxsqlite_int64 rowId)
{
    Init();

    m_db = db;
    m_tableName = tableName;
    m_columnName = columnName;
    m_rowId = rowId;

    Open();
}

wxSQLBlobInputStream::~wxSQLBlobInputStream()
{
    Close();
}

bool wxSQLBlobInputStream::Open()
{
    wxCharBuffer strColumnName = wxConvUTF8.cWC2MB(m_columnName.wc_str(*wxConvCurrent));
    const char* localColumnName = strColumnName;
    wxCharBuffer strTableName = wxConvUTF8.cWC2MB(m_tableName.wc_str(*wxConvCurrent));
    const char* localTableName = strTableName;

    const char* localDbName = NULL; // can be NULL, or MAIN or TEMP
    int flags = 0; // read-only

    sqlite3_blob* blobHandle;

    int rc = sqlite3_blob_open((sqlite3*) m_db->GetDatabaseHandle(), localDbName, localTableName, localColumnName, m_rowId, flags, &blobHandle);
    if (rc != SQLITE_OK)
    {
        wxString errMsg = UTF8toWxString(sqlite3_errmsg((sqlite3*) m_db->GetDatabaseHandle()));
        wxLogError(errMsg);
        m_lasterror = wxSTREAM_EOF;
        return false;
    }
    else
    {
        m_blobHandle = (void*) blobHandle;
        m_len = sqlite3_blob_bytes(blobHandle);
        m_pos = 0;
        return true;
    }
}

bool wxSQLBlobInputStream::Close()
{
    if (m_blobHandle)
    {
        sqlite3_blob_close((sqlite3_blob*) m_blobHandle);
        m_blobHandle = NULL;
    }

    return true;
}

void wxSQLBlobInputStream::Init()
{
    m_len = 0;   
    m_pos = 0;    
    m_db = NULL;
    m_rowId = 0;
    m_blobHandle = NULL;
}

wxFileOffset wxSQLBlobInputStream::OnSysSeek(wxFileOffset ofs, wxSeekMode mode)
{
    // Doesn't support seeking
    wxASSERT(false);
    return wxInvalidOffset;
}

wxFileOffset wxSQLBlobInputStream::OnSysTell() const
{
    return wx_static_cast(wxFileOffset, m_pos);
}

size_t wxSQLBlobInputStream::OnSysRead(void *buffer, size_t size)
{
    if (!m_blobHandle)
        return 0;

    const size_t sizeMax = m_len - m_pos;

    if ( size >= sizeMax )
    {
        if ( sizeMax == 0 )
        {
            m_lasterror = wxSTREAM_EOF;
            return 0;
        }

        size = sizeMax;
    }

    int res = sqlite3_blob_read((sqlite3_blob*) m_blobHandle, buffer, size, m_pos);
    if (res == SQLITE_OK)
    {
        m_pos += size;
        return size;
    }
    else
    {
        m_lasterror = wxSTREAM_EOF;
        return 0;
    }
}
