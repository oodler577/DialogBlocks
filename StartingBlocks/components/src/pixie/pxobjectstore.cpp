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

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wxsqlite3/wxsqlite3.h"
#include "wxsqlite3/sqlite3.h"

#include "pixie/pxobjectstore.h"

static wxString UTF8toWxString(const char* localValue)
{
#if wxUSE_UNICODE
  return wxString(localValue, wxConvUTF8);
#else
  return wxString(wxConvUTF8.cMB2WC(localValue), *wxConvCurrent);
#endif
}

IMPLEMENT_DYNAMIC_CLASS(pxObjectStore, wxObject)

pxObjectStore::pxObjectStore(wxSQLite3Database* db)
{
    m_db = db;
}

pxObjectStore::~pxObjectStore()
{
}

// Deletes the document object by key, if it exists
bool pxObjectStore::DeleteObject(const wxString& tableName, const wxString& id)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    if (RowExists(tableName, id))
    {
        try
        {
            wxString sql;
            sql << wxT("DELETE FROM ") << tableName << wxT(" WHERE Id = '") << id << wxT("';");
            int ret = m_db->ExecuteUpdate(sql);
            return ret != SQLITE_OK;
        }
        catch (wxSQLite3Exception& e)
        {
            wxLogError(wxT("pxObjectStore::DeleteDocumentObject - ") + e.GetMessage());
            return false;
        }
    }
    else
        return false;
}

// Does this table exists?
bool pxObjectStore::HasTable(const wxString& tableName) const
{
    wxString sql;    
    sql << wxT("SELECT RowId FROM '") << tableName << wxT("';") ;

    try
    {
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(sql);
        return true;
    }
    catch (wxSQLite3Exception& e)
    {
        if ((e.GetErrorCode() == SQLITE_NOTFOUND) || (e.GetErrorCode() == SQLITE_ERROR))
            return false;
        else
        {
            wxLogError(wxT("pxObjectStore::HasTable - ") + e.GetMessage());
            return false;
        }
    }

    return true;
}


// Insert a row
bool pxObjectStore::InsertRow(const wxString& tableName, const wxString& id, const wxString& parentId, const wxString& dataType,
               const wxString& title, const unsigned char* blob, int blobSize)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    unsigned char nullBlob[1];
    nullBlob[0] = 0;

    unsigned char* b = (unsigned char*) blob;
    if (!b && blobSize == 0)
        b = nullBlob;

    wxString sql(wxT("INSERT INTO "));
    sql << tableName << wxT("(Id, ParentId, DataType, Title, Data) VALUES(?, ?, ?, ?, ?);");

    wxCharBuffer strTableName = wxConvUTF8.cWC2MB(tableName.wc_str(*wxConvCurrent));
    wxCharBuffer strId = wxConvUTF8.cWC2MB(id.wc_str(*wxConvCurrent));
    wxCharBuffer strParentId = wxConvUTF8.cWC2MB(parentId.wc_str(*wxConvCurrent));
    wxCharBuffer strDataType = wxConvUTF8.cWC2MB(dataType.wc_str(*wxConvCurrent));
    wxCharBuffer strTitle = wxConvUTF8.cWC2MB(title.wc_str(*wxConvCurrent));
    wxCharBuffer strSQL = wxConvUTF8.cWC2MB(sql.wc_str(*wxConvCurrent));

    sqlite3_stmt *pStmt;
    int rc;

    try
    {
        
        do {
            // Borrowing from http://shellbt.wordpress.com/2009/07/14/sqlite3-blob-cecia-ucaauua/
            // Compile the INSERT statement into a virtual machine.
            rc = sqlite3_prepare((sqlite3*) m_db->GetDatabaseHandle(), strSQL, -1, &pStmt, 0);
            
            if (rc!=SQLITE_OK)
            {
                wxString errMsg = UTF8toWxString(sqlite3_errmsg((sqlite3*) m_db->GetDatabaseHandle()));
                wxLogError(wxT("pxObjectStore::InsertRow - ") + errMsg);
                return false;
            }
            
            /* Bind the key and value data for the new table entry to SQL variables
            ** (the ? characters in the sql statement) in the compiled INSERT
            ** statement.
            **
            ** NOTE: variables are numbered from left to right from 1 upwards.
            ** Passing 0 as the second parameter of an sqlite3_bind_XXX() function
            ** is an error.
            */
            sqlite3_bind_text(pStmt, 1, strId, -1, SQLITE_STATIC);
            sqlite3_bind_text(pStmt, 2, strParentId, -1, SQLITE_STATIC);
            sqlite3_bind_text(pStmt, 3, strDataType, -1, SQLITE_STATIC);
            sqlite3_bind_text(pStmt, 4, strTitle, -1, SQLITE_STATIC);
            sqlite3_bind_blob(pStmt, 5, b, blobSize, SQLITE_STATIC);
            
            /* Call sqlite3_step() to run the virtual machine. Since the SQL being
            ** executed is not a SELECT statement, we assume no data will be returned.
            */
            rc = sqlite3_step(pStmt);
            assert( rc!=SQLITE_ROW );
            
            /* Finalize the virtual machine. This releases all memory and other
            ** resources allocated by the sqlite3_prepare() call above.
            */
            rc = sqlite3_finalize(pStmt);
            
            /* If sqlite3_finalize() returned SQLITE_SCHEMA, then try to execute
            ** the statement again.
            */
        } while( rc==SQLITE_SCHEMA );
        
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::InsertRow - ") + e.GetMessage());
        return false;
    }
    
    return (rc == SQLITE_OK);
}

// Insert a row - just Id and Data (for use outside of Pixie)
bool pxObjectStore::InsertRow(const wxString& tableName, const wxString& id, const unsigned char* blob, int blobSize)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    unsigned char nullBlob[1];
    nullBlob[0] = 0;

    unsigned char* b = (unsigned char*) blob;
    if (!b && blobSize == 0)
        b = nullBlob;

    wxString sql(wxT("INSERT INTO "));
    sql << tableName << wxT("(Id, Data) VALUES(?, ?);");

    wxCharBuffer strTableName = wxConvUTF8.cWC2MB(tableName.wc_str(*wxConvCurrent));
    wxCharBuffer strId = wxConvUTF8.cWC2MB(id.wc_str(*wxConvCurrent));
    wxCharBuffer strSQL = wxConvUTF8.cWC2MB(sql.wc_str(*wxConvCurrent));

    sqlite3_stmt *pStmt;
    int rc;

    try
    {
        
        do {
            // Borrowing from http://shellbt.wordpress.com/2009/07/14/sqlite3-blob-cecia-ucaauua/
            // Compile the INSERT statement into a virtual machine.
            rc = sqlite3_prepare((sqlite3*) m_db->GetDatabaseHandle(), strSQL, -1, &pStmt, 0);
            
            if (rc!=SQLITE_OK)
            {
                wxString errMsg = UTF8toWxString(sqlite3_errmsg((sqlite3*) m_db->GetDatabaseHandle()));
                wxLogError(wxT("pxObjectStore::InsertRow - ") + errMsg);
                return false;
            }
            
            /* Bind the key and value data for the new table entry to SQL variables
            ** (the ? characters in the sql statement) in the compiled INSERT
            ** statement.
            **
            ** NOTE: variables are numbered from left to right from 1 upwards.
            ** Passing 0 as the second parameter of an sqlite3_bind_XXX() function
            ** is an error.
            */
            sqlite3_bind_text(pStmt, 1, strId, -1, SQLITE_STATIC);
            sqlite3_bind_blob(pStmt, 2, b, blobSize, SQLITE_STATIC);
            
            /* Call sqlite3_step() to run the virtual machine. Since the SQL being
            ** executed is not a SELECT statement, we assume no data will be returned.
            */
            rc = sqlite3_step(pStmt);
            assert( rc!=SQLITE_ROW );
            
            /* Finalize the virtual machine. This releases all memory and other
            ** resources allocated by the sqlite3_prepare() call above.
            */
            rc = sqlite3_finalize(pStmt);
            
            /* If sqlite3_finalize() returned SQLITE_SCHEMA, then try to execute
            ** the statement again.
            */
        } while( rc==SQLITE_SCHEMA );
        
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::InsertRow - ") + e.GetMessage());
        return false;
    }
    
    return (rc == SQLITE_OK);
}

// Update a row
bool pxObjectStore::UpdateRow(const wxString& tableName, const wxString& id, const wxString& parentId,
               const wxString& dataType, const wxString& title, const unsigned char* blob, int blobSize, bool updateBlob)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    unsigned char nullBlob[1];
    nullBlob[0] = 0;

    unsigned char* b = (unsigned char*) blob;
    if (!b && blobSize == 0)
        b = nullBlob;

    wxString sql;
    sql << wxT("UPDATE '") << tableName << wxT("' SET ParentId = ?, Title = ?, DataType = ?");
    if (updateBlob)
        sql << wxT(", Data = ?");
    sql << wxT(" WHERE Id = '") << id << wxT("';");

    wxCharBuffer strParentId = wxConvUTF8.cWC2MB(parentId.wc_str(*wxConvCurrent));
    wxCharBuffer strDataType = wxConvUTF8.cWC2MB(dataType.wc_str(*wxConvCurrent));
    wxCharBuffer strTitle = wxConvUTF8.cWC2MB(title.wc_str(*wxConvCurrent));
    wxCharBuffer strSQL = wxConvUTF8.cWC2MB(sql.wc_str(*wxConvCurrent));

    sqlite3_stmt *pStmt;
    int rc;

    try
    {    
        do {
            // Borrowing from http://shellbt.wordpress.com/2009/07/14/sqlite3-blob-cecia-ucaauua/
            // Compile the INSERT statement into a virtual machine.
            rc = sqlite3_prepare((sqlite3*) m_db->GetDatabaseHandle(), strSQL, -1, &pStmt, 0);
            
            if (rc!=SQLITE_OK)
            {
                wxString errMsg = UTF8toWxString(sqlite3_errmsg((sqlite3*) m_db->GetDatabaseHandle()));
                wxLogError(wxString(wxT("pxObjectStore::UpdateRow - ")) + errMsg);
                return false;
            }
            
            /* Bind the key and value data for the new table entry to SQL variables
            ** (the ? characters in the sql statement) in the compiled INSERT
            ** statement.
            **
            ** NOTE: variables are numbered from left to right from 1 upwards.
            ** Passing 0 as the second parameter of an sqlite3_bind_XXX() function
            ** is an error.
            */
            sqlite3_bind_text(pStmt, 1, strParentId, -1, SQLITE_STATIC);
            sqlite3_bind_text(pStmt, 2, strTitle, -1, SQLITE_STATIC);
            sqlite3_bind_text(pStmt, 3, strDataType, -1, SQLITE_STATIC);

            if (updateBlob)
                sqlite3_bind_blob(pStmt, 4, b, blobSize, SQLITE_STATIC);
            
            /* Call sqlite3_step() to run the virtual machine. Since the SQL being
            ** executed is not a SELECT statement, we assume no data will be returned.
            */
            rc = sqlite3_step(pStmt);
            assert( rc!=SQLITE_ROW );
            
            /* Finalize the virtual machine. This releases all memory and other
            ** resources allocated by the sqlite3_prepare() call above.
            */
            rc = sqlite3_finalize(pStmt);
            
            /* If sqlite3_finalize() returned SQLITE_SCHEMA, then try to execute
            ** the statement again.
            */
        } while( rc==SQLITE_SCHEMA );
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::UpdateRow - ") + e.GetMessage());
        return false;
    }
    
    return (rc == SQLITE_OK);
}

// Write the blob.
bool pxObjectStore::WriteBlob(const wxString& tableName, const wxString& id, const wxString& colName, const unsigned char* blob, int blobSize)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    unsigned char nullBlob[1];
    nullBlob[0] = 0;

    unsigned char* b = (unsigned char*) blob;
    if (!b && blobSize == 0)
        b = nullBlob;

    wxString sql;
    sql << wxT("UPDATE '") << tableName << wxT("' SET ") << colName << wxT(" = ?");
    sql << wxT(" WHERE Id = '") << id << wxT("';");

    wxCharBuffer strSQL = wxConvUTF8.cWC2MB(sql.wc_str(*wxConvCurrent));

    sqlite3_stmt *pStmt;
    int rc;

    try
    {    
        do {
            // Borrowing from http://shellbt.wordpress.com/2009/07/14/sqlite3-blob-cecia-ucaauua/
            // Compile the INSERT statement into a virtual machine.
            rc = sqlite3_prepare((sqlite3*) m_db->GetDatabaseHandle(), strSQL, -1, &pStmt, 0);
            
            if (rc!=SQLITE_OK)
            {
                wxString errMsg = UTF8toWxString(sqlite3_errmsg((sqlite3*) m_db->GetDatabaseHandle()));
                wxLogError(wxString(wxT("pxObjectStore::WriteBlob - ")) + errMsg);
                return false;
            }
            
            /* Bind the key and value data for the new table entry to SQL variables
            ** (the ? characters in the sql statement) in the compiled INSERT
            ** statement.
            **
            ** NOTE: variables are numbered from left to right from 1 upwards.
            ** Passing 0 as the second parameter of an sqlite3_bind_XXX() function
            ** is an error.
            */
            sqlite3_bind_blob(pStmt, 1, b, blobSize, SQLITE_STATIC);
            
            /* Call sqlite3_step() to run the virtual machine. Since the SQL being
            ** executed is not a SELECT statement, we assume no data will be returned.
            */
            rc = sqlite3_step(pStmt);
            assert( rc!=SQLITE_ROW );
            
            /* Finalize the virtual machine. This releases all memory and other
            ** resources allocated by the sqlite3_prepare() call above.
            */
            rc = sqlite3_finalize(pStmt);
            
            /* If sqlite3_finalize() returned SQLITE_SCHEMA, then try to execute
            ** the statement again.
            */
        } while( rc==SQLITE_SCHEMA );
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::WriteBlob - ") + e.GetMessage());
        return false;
    }
    
    return (rc == SQLITE_OK);
}

/// Returns the row id for the given table/main id
wxsqlite_int64 pxObjectStore::FindRowId(const wxString& tableName, const wxString& id)
{
    wxsqlite_int64 rid = 0;
    if (RowExists(tableName, id, & rid))
        return rid;
    else
        return 0;
}

// Returns true if the row exists, false otherwise.
bool pxObjectStore::RowExists(const wxString& tableName, const wxString& id, wxsqlite_int64* rid)
{
    if (rid)
        *rid = 0;

    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    wxString sql;    
    sql << wxT("SELECT rowid FROM '") << tableName << wxT("' WHERE Id = \"") << id << wxT("\";") ;

    try
    {
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(sql);
        if (resultSet.NextRow())
        {
            wxLongLong rowId = resultSet.GetInt64(0);
            if (rid)
                *rid = rowId.GetValue();
            return true;
        }
        else
            return false;
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::RowExists - ") + e.GetMessage());
        return false;
    }
}

// Returns true if the table contains at least one row
bool pxObjectStore::TableContainsData(const wxString& tableName) const
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    wxString sql;    
    sql << wxT("SELECT rowid FROM '") << tableName << wxT("' ;") ;

    try
    {
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(sql);
        return resultSet.NextRow();
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::TableContainsData - ") + e.GetMessage());
        return false;
    }
}

// Finds the ids that belong to the given parent id
bool pxObjectStore::GetChildren(const wxString& tableName, const wxString& parentId, wxArrayString& ids)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    wxString sql;    
    sql << wxT("SELECT Id FROM '") << tableName << wxT("' WHERE ParentId = '") << parentId << wxT("';") ;

    try
    {
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(sql);
        while (resultSet.NextRow())
        {
            wxString id = resultSet.GetString(0);
            ids.Add(id);
        }
        return true;
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::FindChildren - ") + e.GetMessage());
        return false;
    }
}

// Compacts the database.
bool pxObjectStore::Vacuum()
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    try
    {
        wxString sql;
        sql << wxT("VACUUM;");
        int ret = m_db->ExecuteUpdate(sql);
        // Seems to work OK even if returned 0
        wxUnusedVar(ret);
        return true;
        // return ret != SQLITE_OK;
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxObjectStore::Vacuum - ") + e.GetMessage());
        return false;
    }
    
}

