/////////////////////////////////////////////////////////////////////////////
// Name:        pxsqlstream.h
// Purpose:     SQLite stream classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXSQLSTREAM_H_
#define _PX_PXSQLSTREAM_H_

#include "wx/stream.h"
#include "wxsqlite3/wxsqlite3.h"

/**
   @class wxSQLBlobInputStream
 
   Input stream for a blob
 */

class wxSQLBlobInputStream: public wxInputStream
{
public:
    wxSQLBlobInputStream(wxSQLite3Database* db, const wxString& tableName, const wxString& colName,
        wxsqlite_int64 rowId);
    ~wxSQLBlobInputStream();

protected:
    bool Open();
    bool Close();
    void Init();

    virtual wxFileOffset OnSysSeek(wxFileOffset ofs, wxSeekMode mode);
    virtual wxFileOffset OnSysTell() const;
    virtual size_t OnSysRead(void *buffer, size_t size);
    virtual wxFileOffset GetLength() const { return (wxFileOffset) m_len; }

private:
    // length of the blob we're reading from
    size_t m_len;

    // position in the stream in bytes, *not* in chars
    size_t m_pos;

    wxSQLite3Database*  m_db;
    wxString            m_tableName;
    wxString            m_columnName;
    wxsqlite_int64      m_rowId;
    void*               m_blobHandle;

    DECLARE_NO_COPY_CLASS(wxSQLBlobInputStream)
};

#endif
  // _PX_PXSQLSTREAM_H_

