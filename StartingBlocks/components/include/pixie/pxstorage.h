/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage.h
// Purpose:     Storage base class
// Author:      Julian Smart
// Modified by:
// Created:     2010-01-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXSTORAGE_H_
#define _PX_PXSTORAGE_H_

#include "pixie/pxsymbols.h"
#include "pixie/pxutils.h"
#include "pixie/pxthumbnail.h"
#include "pixie/pxproject.h"

class pxProjectManager;
class pxProject;
class pxProjectTemplate;
class wxOutputStream;
class wxInputStream;
class pxAutoSaveItem;
class pxAutoSaveRegistry;

/**
   @class pxProjectStorage
 
   Store client data for each project
 */

class pxProjectStorage: public wxObject
{
    DECLARE_CLASS(pxProjectStorage)
public:
    pxProjectStorage() {}

    /// Clone
    virtual pxProjectStorage* Clone() = 0;

    /// Is this using file-based storage of documents? We may wish to change the behaviour,
    /// for example to reduce file proliferation.
    virtual bool IsFileBasedStorage() const = 0;

    /// Is this using single-file-based storage of documents, with no separate index file?
    virtual bool IsSingleFileBasedStorage() const { return false; }

    /// Initialises data for new project.
    virtual bool NewProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxDocumentData* data) = 0;

    /// Loads the project.
    virtual bool OpenProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxProject::pxProjectFailureReason& failureReason) = 0;

    /// Cleans up the project.
    virtual bool CleanUpProject(pxProjectManager* manager, pxProject* project) = 0;

    /// Saves the project.
    virtual bool SaveProject(pxProjectManager* manager, pxProject* project, int flags) = 0;

    /// Save project if it has been modified, prompting if prompt is true.
    virtual bool SaveProjectIfModified(pxProjectManager* manager, pxProject* project, bool prompt) = 0;

    /// Cancel index changes for this project (e.g. when closing without saving)
    virtual bool CancelProjectIndexChanges(pxProjectManager* manager, pxProject* project) = 0;

    /// Saves the project to a new file.
    virtual bool SaveProjectAs(pxProjectManager* manager, pxProject* project) = 0;

    /// Can we auto-save projects?
    virtual bool CanAutoSaveProjects(pxProjectManager* WXUNUSED(manager)) { return false; }

    /// Auto-save project
    virtual bool AutoSaveProject(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project)) { return false; }

    /// Loads a single document.
    virtual pxDocument* OpenDocument(pxProjectManager* manager, pxProject* project, const wxString& name) = 0;

    /// Reads a single document.
    virtual bool ReadDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Saves a single document.
    virtual bool SaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags) = 0;

    /// Initializes a brand new document
    virtual bool InitializeNewDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags, pxDocumentData* data) = 0;

    /// Prompts for new data for the document, depending on the flags.
    virtual bool NewDocumentPrompt(pxProjectManager* manager, pxProject* project, pxDocument* doc, wxWindow* parent, int flags, pxDocumentData* data);

    /// Adds the underlying new object that was added, in case it needs
    /// to be deleted.
    virtual bool RecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Removes the underlying object from the add list.
    virtual bool UnrecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Schedules the underlying object for deletion (not done until
    /// the project is saved in case the user wants to revert changes).
    /// For file storage, it schedules the filename for deletion.
    virtual bool ScheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Unschedules the underlying object for deletion. That is, if the object
    /// was scheduled for deletion, removes it from the list.
    virtual bool UnscheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Purge all to-delete objects from the database, or just the children of the given document.
    virtual bool PurgeDeletingObjects(pxProject* project, pxDocument* childrenOnly = NULL) = 0;

    /// Returns a unique string identifier for the object - may be a file name, or string
    /// based on the id.
    virtual wxString GetUniqueIdentifier(pxProjectManager* manager, pxProject* project, pxDocument* doc) = 0;

    /// Implement loading a custom object
    virtual bool LoadCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context) = 0;

    /// Implement saving a custom object
    virtual bool SaveCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context) = 0;

    /// Implement deleting a custom object immediately
    virtual bool DeleteCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context) = 0;

    /// Implement testing for custom object existence
    virtual bool CustomObjectExists(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context) = 0;

    /// Gets an appropriate load, save or auto-save context
    virtual pxStorageContext GetStorageContext(pxProject* project, pxStorageContextType contextType = pxStorageContextLoad) const = 0;

    /// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
    virtual bool GetChildren(pxProject* project, pxDocument* parent, wxArrayString& ids) = 0;

    /// Supports thumbnails?
    virtual bool SupportsThumbnails(pxProjectManager* manager, pxProject* project) = 0;

    /// Gets a thumbnail bundle for the given document
    virtual bool GetThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, pxThumbnailBundle& bundle, int flags) = 0;

    /// Stores a thumbnail bundle for the given document
    virtual bool StoreThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, const pxThumbnailBundle& bundle, int flags) = 0;

// OPTIONAL

    /// Renames file when title changed
    virtual bool RenameOnTitleChange(pxView* WXUNUSED(view), const wxString& WXUNUSED(title)) { return false; }

    /// Compact the project file
    virtual bool Compact(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project)) { return false; }

    /// Save project memo data - small amount of perhaps UI state data.
    /// This data can loaded by code in the OpenProject function, so there is no separate
    /// function for it. On the other hand, memo data saving is done both at
    /// project save time and project close time.
    virtual bool SaveMemoData(pxProject* WXUNUSED(project)) { return false; }

};

/**
   @class pxProjectStorageHandler
 
   Creates a suitable storage handler for a particular kind of project.
 */

class pxProjectStorageHandler: public wxObject
{
    DECLARE_CLASS(pxProjectStorageHandler)
public:
    pxProjectStorageHandler(const wxString& ext) { m_extensions.Add(ext); }
    pxProjectStorageHandler(const wxArrayString& extensions = wxArrayString()) { m_extensions = extensions; }

    /// Returns true if this handler knows how to handle the given project.
    /// Default implementation checks extension.
    virtual bool HandlesProject(const wxString& filename);
    
    /// Returns a new project storage object for this project file.
    virtual pxProjectStorage* CreateProjectStorage(const wxString& filename, pxProject* project) = 0;

    /// Can we recover a project with this file name? (Not this specific one,
    /// any of this type.)
    virtual bool CanRecoverProject(const wxString& filename) = 0;

    /// Recover this project (or revert to previous document) and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry) = 0;

    /// Recover this project that was being edited in a temporary file, and remove from registry.
    /// Either way, this project should be loaded.
    virtual bool RecoverRelocatedProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry) = 0;

protected:

    wxArrayString m_extensions;
};

#endif
  // _PX_PXSTORAGE_H_

