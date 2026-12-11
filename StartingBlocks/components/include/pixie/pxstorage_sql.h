/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage_sql.h
// Purpose:     SQLite storage for project data management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXSTORAGE_SQL_H_
#define _PX_PXSTORAGE_SQL_H_

#include "pixie/pxproject.h"
#include "pixie/pxstorage.h"
#include "wxsqlite3/wxsqlite3.h"

#define pxPIXIE_SQL_FORMAT_VERSION 1.0

/**
   @class pxSQLMetaData
 
   A class holding important variables stored in the database,
   such as auto-save data.
 */

class pxSQLMetaData
{
public:
    pxSQLMetaData() { Init(); }
    pxSQLMetaData(const pxSQLMetaData& metaData);

    void Copy(const pxSQLMetaData& metaData);

    void operator=(const pxSQLMetaData& metaData);

    void Init();

    bool StringToArray(const wxString& str, wxArrayString& arr) const;
    bool ArrayToString(const wxArrayString& arr, wxString& str) const;

    bool IsValid() const { return m_valid; }

    float       m_dbFormatVersion;
    bool        m_hasAutoSave;
    bool        m_valid;
    wxString    m_lastSaveTime;
    wxString    m_lastAutoSaveTime;
    wxArrayString  m_addedObjects;
    wxArrayString  m_deletedObjects;
};

/**
   @class pxProjectSQLStorage
 
   Storage using SQLite.
 */

class pxProjectSQLStorage: public pxProjectStorage
{
    DECLARE_DYNAMIC_CLASS(pxProjectSQLStorage)
public:
    pxProjectSQLStorage();
    ~pxProjectSQLStorage();

    virtual pxProjectStorage* Clone();

     /// Is this using file-based storage of documents? We may wish to change the behaviour,
    /// for example to reduce file proliferation.
    virtual bool IsFileBasedStorage() const { return false; }

   /// Initialises data for new project.
    virtual bool NewProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxDocumentData* data);

    /// Loads the project.
    virtual bool OpenProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxProject::pxProjectFailureReason& failureReason);

    /// Cleans up the project.
    virtual bool CleanUpProject(pxProjectManager* manager, pxProject* project);

    /// Saves the project.
    virtual bool SaveProject(pxProjectManager* manager, pxProject* project, int flags);

    /// Save project if it has been modified, prompting if prompt is true.
    virtual bool SaveProjectIfModified(pxProjectManager* manager, pxProject* project, bool prompt);

    /// Saves the project to a new file.
    virtual bool SaveProjectAs(pxProjectManager* manager, pxProject* project);

    /// Can we auto-save projects?
    virtual bool CanAutoSaveProjects(pxProjectManager* WXUNUSED(manager)) { return true; }

    /// Auto-save project
    virtual bool AutoSaveProject(pxProjectManager* manager, pxProject* project);

    /// Cancel index changes for this project (e.g. when closing without saving)
    virtual bool CancelProjectIndexChanges(pxProjectManager* manager, pxProject* project);

    /// Loads a single document.
    virtual pxDocument* OpenDocument(pxProjectManager* manager, pxProject* project, const wxString& name);

    /// Reads a single document.
    virtual bool ReadDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Saves a single document.
    virtual bool SaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags);

    /// Initializes new document
    virtual bool InitializeNewDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags, pxDocumentData* data);

    /// Adds the underlying new object that was added, in case it needs
    /// to be deleted.
    virtual bool RecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Removes the underlying object from the add list.
    virtual bool UnrecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Schedules the underlying object for deletion (not done until
    /// the project is saved in case the user wants to revert changed).
    /// For file storage, it schedules the filename for deletion.
    virtual bool ScheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Unschedules the underlying object for deletion. That is, if the object
    /// was scheduled for deletion, removes it from the list.
    virtual bool UnscheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Purge all to-delete objects from the database, or just the children of the given document.
    virtual bool PurgeDeletingObjects(pxProject* project, pxDocument* childrenOnly = NULL);

    /// Renames file when title changed
    virtual bool RenameOnTitleChange(pxView* view, const wxString& title);

    /// Returns a unique string identifier for the object - may be a file name, or string
    /// based on the id.
    virtual wxString GetUniqueIdentifier(pxProjectManager* manager, pxProject* project, pxDocument* doc);

    /// Implement loading a custom object
    virtual bool LoadCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Implement saving a custom object
    virtual bool SaveCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Implement deleting a custom object immediately
    virtual bool DeleteCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Implement testing for custom object existence
    virtual bool CustomObjectExists(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Gets an appropriate load, save or auto-save context
    virtual pxStorageContext GetStorageContext(pxProject* project, pxStorageContextType contextType = pxStorageContextLoad) const;

    /// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
    virtual bool GetChildren(pxProject* project, pxDocument* parent, wxArrayString& ids);

    /// Supports thumbnails?
    virtual bool SupportsThumbnails(pxProjectManager* manager, pxProject* project);

    /// Gets a thumbnail bundle for the given document
    virtual bool GetThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, pxThumbnailBundle& bundle, int flags);

    /// Stores a thumbnail bundle for the given document
    virtual bool StoreThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, const pxThumbnailBundle& bundle, int flags);

    /// Compact the project file
    virtual bool Compact(pxProjectManager* manager, pxProject* project);

    /// Save project memo data
    virtual bool SaveMemoData(pxProject* project);

// IMPLEMENTATION
    /// Save documents in new location
    bool SaveDocumentsAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder);
    bool SaveAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder);

    /// Save the project index
    bool SaveIndex(pxProject* project);
    bool DoSaveIndex(pxProject* project, const wxString& tableName = wxT("ProjectIndex"), bool suppressHandlers = false, bool forceNoBackup = false);

    /// Clear auto-save data
    bool ClearAutoSaveData(pxProject* project);

    /// Recover from auto-save
    bool RecoverFromAutoSaveData(pxProject* project);

    /// Copy auto-saved index to regular index
    bool RestoreAutoSaveIndex();

    /// Copy auto-saved documents to regular data store
    bool RestoreAutoSaveDocuments();

    /// Save document to file
    bool DoSaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, const wxString& tableName = wxT("ProjectObjects"), int flags = 0);

    /// Returns the key for storing/retrieving the document.
    wxString GetDocumentKey(pxDocument* doc) const;

    /// Returns the key for storing/retrieving the document.
    wxString GetDocumentKey(long id) const;

    /// Copies from temporary file to original file if required
    bool CopyFromTemporaryFileIfNecessary(pxProject* project, bool deleteProject);

// LOW-LEVEL DB FUNCTIONS

    /// Initialise a new database
    bool InitialiseDatabase(pxProject* project, const wxString& filename);

    /// Create ProjectVariables (metadata) table
    bool CreateMetaDataTable(pxProject* project);

    /// Load meta data
    bool LoadMetaData(pxProject* project, pxSQLMetaData& metaData);

    /// Save meta data
    bool SaveMetaData(pxProject* project, const pxSQLMetaData& metaData);

    /// Fill meta data with current info
    bool FillMetaData(pxProject* project, pxSQLMetaData& metaData, bool forAutoSave);

    /// Insert a row into the database
    bool InsertRow(const wxString& tableName, const wxString& id, const wxString& parentId, const wxString& dataType,
        const wxString& title, const unsigned char* blob, int blobSize);

    /// Update a row in the database
    bool UpdateRow(const wxString& tableName, const wxString& id, const wxString& parentId,
        const wxString& dataType, const wxString& title, const unsigned char* blob, int blobSize, bool updateBlob = true);

    /// Deletes the document object by key, if it exists
    bool DeleteDocumentObject(const wxString& tableName, const wxString& id);

    /// Returns the row id for the given table/main id
    wxsqlite_int64 FindRowId(const wxString& tableName, const wxString& id);

    /// Returns true if the row exists, false otherwise.
    bool RowExists(const wxString& tableName, const wxString& id, wxsqlite_int64* rid = NULL);

#if 0
    /// Get the non-blob values from the row of an index or document table
    bool GetDataRecordInfo(const wxString& tableName, wxString* id, wxString* dataType, wxString* title);
#endif

    /// Does this table exists?
    bool HasTable(const wxString& tableName) const;

    wxSQLite3Database* GetDB() const { return m_db; }

protected:

    wxSQLite3Database*  m_db;
    pxSQLMetaData       m_metaData;
};

/**
   @class pxProjectSQLStorageHandler
 
   Creates a suitable storage handler for using file the file system to store object.
 */

class pxProjectSQLStorageHandler: public pxProjectStorageHandler
{
    DECLARE_DYNAMIC_CLASS(pxProjectSQLStorageHandler)
public:
    pxProjectSQLStorageHandler(const wxString& ext): pxProjectStorageHandler(ext) {}
    pxProjectSQLStorageHandler(const wxArrayString& extensions = wxArrayString()): pxProjectStorageHandler(extensions) {}

    /// Returns a new project storage object for this project file.
    virtual pxProjectStorage* CreateProjectStorage(const wxString& filename, pxProject* project);

    /// Can we recover a project with this file name? (Not this specific one,
    /// any of this type.)
    virtual bool CanRecoverProject(const wxString& filename) { return HandlesProject(filename); }

    /// Recover this project (or revert to previous document) and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry);

    /// Recover this project that was being edited in a temporary file, and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverRelocatedProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry);
};

#endif
  // _PX_PXSTORAGE_SQL_H_

