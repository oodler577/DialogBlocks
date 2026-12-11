/////////////////////////////////////////////////////////////////////////////
// Name:        pxobjectstore.h
// Purpose:     SQLite-based storage for document and project data management
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-21
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXOBJECTSTORE_SQL_H_
#define _PX_PXOBJECTSTORE_SQL_H_

#include "wxsqlite3/wxsqlite3.h"

// Needed?
#define pxPIXIE_OBJECTSTORE_FORMAT_VERSION 1.0

/**
   @class pxObjectStore
 
   This class manages binary objects within a SQLite database.
   This object doesn't own the database pointer; we assume that the database
   is opened and closed separately.

   pxObjectStore is used by pxProjectSQLStorage to manage overall project
   data, but can also be used by individual document implementations
   to manage further custom data, such as pages in a notebook.
 */

class pxObjectStore: public wxObject
{
    DECLARE_DYNAMIC_CLASS(pxObjectStore)
public:
    pxObjectStore(wxSQLite3Database* db = NULL);
    ~pxObjectStore();

    /// Insert a row into the database
    bool InsertRow(const wxString& tableName, const wxString& id, const wxString& parentId, const wxString& dataType,
        const wxString& title, const unsigned char* blob, int blobSize);

    /// Insert a row - just Id and Data (for use outside of Pixie)
    bool InsertRow(const wxString& tableName, const wxString& id, const unsigned char* blob, int blobSize);

    /// Update a row in the database
    bool UpdateRow(const wxString& tableName, const wxString& id, const wxString& parentId,
        const wxString& dataType, const wxString& title, const unsigned char* blob, int blobSize, bool updateBlob = true);

    /// Write the blob
    bool WriteBlob(const wxString& tableName, const wxString& id, const wxString& colName, const unsigned char* blob, int blobSize);

    /// Deletes the document object by key, if it exists
    bool DeleteObject(const wxString& tableName, const wxString& id);

    /// Returns the row id for the given table/main id
    wxsqlite_int64 FindRowId(const wxString& tableName, const wxString& id);

    /// Returns true if the row exists, false otherwise.
    bool RowExists(const wxString& tableName, const wxString& id, wxsqlite_int64* rid = NULL);

    /// Does this table exists?
    bool HasTable(const wxString& tableName) const;

    /// Returns true if the table contains at least one row
    bool TableContainsData(const wxString& tableName) const;

    /// Finds the ids that belong to the given parent id
    bool GetChildren(const wxString& tableName, const wxString& parentId, wxArrayString& ids);

    /// Sets the database pointer. The object does not own this pointer.
    void SetDB(wxSQLite3Database* db) { m_db = db; }

    /// Gets the database pointer. The object does not own this pointer.
    wxSQLite3Database* GetDB() const { return m_db; }

    // Compacts the database.
    bool Vacuum();

protected:

    wxSQLite3Database*  m_db;
};

#endif
  // _PX_PXOBJECTSTORE_SQL_H_

