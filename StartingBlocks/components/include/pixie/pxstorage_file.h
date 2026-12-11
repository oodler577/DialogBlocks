/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage_file.h
// Purpose:     File storage for project data management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXSTORAGE_FILE_H_
#define _PX_PXSTORAGE_FILE_H_

#include "pixie/pxproject.h"
#include "pixie/pxstorage.h"

/**
   @class pxProjectFileStorage
 
   Storage using files.
 */

class pxProjectFileStorage: public pxProjectStorage
{
    DECLARE_DYNAMIC_CLASS(pxProjectFileStorage)
public:
    pxProjectFileStorage() {}

    virtual pxProjectStorage* Clone();

    /// Is this using file-based storage of documents? We may wish to change the behaviour,
    /// for example to reduce file proliferation.
    virtual bool IsFileBasedStorage() const { return true; }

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

    /// Implement testing for custom object existence
    virtual bool CustomObjectExists(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Gets an appropriate load, save or auto-save context
    virtual pxStorageContext GetStorageContext(pxProject* project, pxStorageContextType contextType = pxStorageContextLoad) const;

    /// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
    virtual bool GetChildren(pxProject* project, pxDocument* parent, wxArrayString& ids);

    /// Implement deleting a custom object immediately
    virtual bool DeleteCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context);

    /// Supports thumbnails?
    virtual bool SupportsThumbnails(pxProjectManager* manager, pxProject* project);

    /// Gets a thumbnail bundle for the given document
    virtual bool GetThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, pxThumbnailBundle& bundle, int flags);

    /// Stores a thumbnail bundle for the given document
    virtual bool StoreThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, const pxThumbnailBundle& bundle, int flags);

// IMPLEMENTATION

    /// Save documents in new location
    bool SaveDocumentsAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder);
    bool SaveAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder);

    /// Save the project index
    bool SaveIndex(pxProject* project, const wxString& filename);
    bool DoSaveIndex(pxProject* project, const wxString& filename, bool suppressHandlers = false, bool forceNoBackup = false);

    // Save document to file
    bool DoSaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, const wxString& filename);

    bool SaveIndexXML(pxProject* project, const wxString& filename);
    bool ReadIndexXML(pxProject* project, const wxString& filename);

    /// Returns the file type (XML, binary, ...)
    int GetFileType(const wxString& filename, int* implementation = NULL);

};

/**
   @class pxProjectFileStorageHandler
 
   Creates a suitable storage handler for using the file system to store objects.
 */

class pxProjectFileStorageHandler: public pxProjectStorageHandler
{
    DECLARE_DYNAMIC_CLASS(pxProjectFileStorageHandler)
public:
    pxProjectFileStorageHandler(const wxString& ext): pxProjectStorageHandler(ext) {}
    pxProjectFileStorageHandler(const wxArrayString& extensions = wxArrayString()): pxProjectStorageHandler(extensions) {}

    /// Returns a new project storage object for this project file.
    virtual pxProjectStorage* CreateProjectStorage(const wxString& filename, pxProject* project);

    /// Can we recover a project with this file name? (Not this specific one,
    /// any of this type.)
    virtual bool CanRecoverProject(const wxString& WXUNUSED(filename)) { return false; }

    /// Recover this project (or revert to previous document) and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverProject(pxProjectManager* WXUNUSED(manager), const pxAutoSaveItem& WXUNUSED(item), pxAutoSaveRegistry& WXUNUSED(registry)) { return false; }

    /// Recover this project that was being edited in a temporary file, and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverRelocatedProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry) { return false; }
};

#endif
  // _PX_PXSTORAGE_FILE_H_

