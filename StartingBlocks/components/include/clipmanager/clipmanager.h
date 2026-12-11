/////////////////////////////////////////////////////////////////////////////
// Name:        clipmanager.h
// Purpose:     Media (etc.) clips implementation
// Author:      Julian Smart
// Modified by:
// Created:     2015-02-01
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef __CLIPMANAGER_H__
#define __CLIPMANAGER_H__

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "thumbnail/thumbnailctrl.h"

class wxOutputStream;
class wxDataOutputStream;
class wxDataInputStreamEx;
class wxInputStream;
class wxDataInputStream;
class wxSQLite3Database;
class wxClipLibraryCollection;
class wxClipLibrary;
class wxClipObjectEntry;
class wxClipboard;
class wxFixedSearchCtrl;
class wxFileHistory;

// Stores the information relating to a single collection, library or clip relative to a particular
// collection source
class wxClipIdentifier
{
public:
    wxClipIdentifier(const wxClipIdentifier& id) { Init(); Copy(id); }
    wxClipIdentifier(int c = -1, int l = -1, int clip = -1) { m_collection = c; m_library = l; m_clipId = clip; }

    void Init() { m_collection = -1; m_library = -1; m_clipId = -1; }
    void Copy(const wxClipIdentifier& id) { m_collection = id.m_collection; m_library = id.m_library; m_clipId = id.m_clipId; }
    void operator=(const wxClipIdentifier& id) { Copy(id); }

    int m_collection, m_library, m_clipId;
};

WX_DECLARE_OBJARRAY(wxClipIdentifier, wxClipIdentifierArray);

/** @class wxClipLibraryPreferences
    Stores global preferences.
 */

class wxClipLibraryPreferences
{
public:
    wxClipLibraryPreferences() { Init(); }

    wxClipLibraryPreferences(const wxClipLibraryPreferences& preferences) { Init(); Copy(preferences); }
    ~wxClipLibraryPreferences();

    void Init();
    void Copy(const wxClipLibraryPreferences& preferences);
    bool operator ==(const wxClipLibraryPreferences& preferences) const;

    const wxSize& GetThumbnailSize() const { return m_thumbnailSize; }
    void SetThumbnailSize(const wxSize& sz) { m_thumbnailSize = sz; }

    /// Get the thumbnail size adjusted for DPI
    wxSize GetAdjustedThumbnailSize(wxWindow* win) const;

    int GetThumbnailSizeSmall() const { return m_thumbnailSizeSmall; }
    int GetThumbnailSizeMedium() const { return m_thumbnailSizeMedium; }
    int GetThumbnailSizeLarge() const { return m_thumbnailSizeLarge; }

    const wxColour& GetViewColour() const { return m_viewColour; }
    void SetViewColour(const wxColour& colour) { m_viewColour = colour; }

    wxFileHistory* GetFileHistory() const { return m_fileHistory; }

    wxSize          m_thumbnailSize;
    wxColour        m_viewColour;
    wxFileHistory*  m_fileHistory;

    int             m_thumbnailSizeSmall;
    int             m_thumbnailSizeMedium;
    int             m_thumbnailSizeLarge;
};

/**
    @class wxClipDataObject

    Implements the base for the data for a clip object.
  */

class wxClipDataObject: public wxObject
{
    DECLARE_CLASS(wxClipDataObject)
public:
    wxClipDataObject() { Init(); }
    wxClipDataObject(const wxClipDataObject& obj) { Init(); Copy(obj); }
    virtual ~wxClipDataObject() {}

    void Init() { m_id = -1; }
    void Copy(const wxClipDataObject& obj);

    virtual wxClipDataObject* Clone() const = 0;

    virtual bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const = 0;
    virtual bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream) = 0;

    virtual wxImage CreateThumbnail(const wxSize& sz, double& dpiScale) = 0;

    long GetId() const { return m_id; }
    void SetId(long id) { m_id = id; }

public:
    long        m_id;
};

/**
    @class wxClipObjectHandler

    A base class for handlers that can manipulate particular kinds of clip object.
 
 */

class wxClipObjectHandler: public wxEvtHandler
{
public:
    wxClipObjectHandler(const wxString& name) { m_name = name; }
    ~wxClipObjectHandler() {}

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    /// Can the handler this type?
    virtual bool CanHandle(const wxString& type) = 0;

    /// Create a blank data object for the type
    virtual wxClipDataObject* CreateDataObject(const wxString& type) = 0;

    /// Can this type be pasted from the clipboard?
    virtual bool CanPaste(wxClipboard* clipboard) const = 0;

    /// Paste from the clipboard into a clip object
    virtual wxClipDataObject* Paste(wxClipboard* clipboard, wxString& type) = 0;

    /// Can this object be copied to the clipboard?
    virtual bool CanCopy(const wxString& type, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const = 0;

    /// Copy this object to the clipboard
    virtual bool Copy(const wxString& type, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const = 0;

    /// Inserts the clip into the editor
    virtual bool InsertClipIntoEditor(wxWindow* editor, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const { return false; }

    /// Creates a clip from the editor, returning the object or NULL.
    virtual wxClipDataObject* CreateClipFromEditor(wxWindow* editor, wxString& type) const { return NULL; }

    /// Can we insert the clip into the editor?
    virtual bool CanInsertClipIntoEditor(wxWindow* editor, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const { return false; }

    /// Can we create a clip from the editor?
    virtual bool CanCreateClipFromEditor(wxWindow* editor) const { return false; }

    /// Generate HTML details from the clip object to show in the clip properties dialog.
    virtual wxString GenerateInfo(wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const { return wxEmptyString; }

    /// Generate a default label for the clip.
    virtual wxString GetDefaultLabel(wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const { return wxEmptyString; }

    wxString    m_name;
};

/**
    @class wxClipObjectEntry

    Implements the index entry for a clip object. It has a pointer to the data object, if loaded.
  */

class wxClipObjectEntry
{
public:
    wxClipObjectEntry() { Init(); }
    wxClipObjectEntry(const wxClipObjectEntry& obj) { Init(); Copy(obj); }
    virtual ~wxClipObjectEntry();

    bool operator==(const wxClipObjectEntry& obj) const;
    
    virtual wxClipObjectEntry* Clone(const wxClipObjectEntry& obj) const { return new wxClipObjectEntry(obj); }

    void Init();

    void Copy(const wxClipObjectEntry& obj);
    void operator=(const wxClipObjectEntry& obj) { Copy(obj); }

    void ResetDataObject();

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream);

    /// Find text in name, details etc.
    bool FindText(const wxString& text) const;

    /// Override to render into a thumbnail
    //virtual bool Draw(wxDC& dc, const wxRect& rect) = 0;

    void SetLabel(const wxString& label) { m_label = label; }
    const wxString& GetLabel() const { return m_label; }

    void SetType(const wxString& type) { m_type = type; }
    const wxString& GetType() const { return m_type; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetInfo(const wxString& info) { m_info = info; }
    const wxString& GetInfo() const { return m_info; }

    void SetTags(const wxString& tags) { m_tags = tags; }
    const wxString& GetTags() const { return m_tags; }

    void SetAuthor(const wxString& author) { m_author = author; }
    const wxString& GetAuthor() const { return m_author; }

    const wxImage& GetThumbnail() const { return m_thumbnail; }
    wxImage& GetThumbnail() { return m_thumbnail; }
    void SetThumbnail(const wxImage& image) { m_thumbnail = image; }

    // The original thumbnail size, which may not be the actual one
    const wxSize& GetRequestedThumbnailSize() const { return m_requestedThumbnailSize; }
    void SetRequestedThumbnailSize(const wxSize& sz) { m_requestedThumbnailSize = sz; }

    // whether the thumbnail is at e.g. 2x normal
    double GetDPIScale() const { return m_dpiScale; }
    void SetDPIScale(double scale) { m_dpiScale = scale; }

    long GetId() const { return m_id; }
    void SetId(long id) { m_id = id; }

    wxClipDataObject* GetDataObject() const { return m_dataObject; }
    void SetDataObject(wxClipDataObject* obj) { m_dataObject = obj; }

public:
    wxString    m_label;
    wxString    m_type;
    wxString    m_description;
    wxString    m_info; // HTML string
    wxString    m_tags;
    wxString    m_author;
    wxImage     m_thumbnail;
    wxSize      m_requestedThumbnailSize; // The original thumbnail size, which may not be the actual one
    double      m_dpiScale; // whether the thumbnail is at e.g. 2x normal
    long        m_id;
    wxClipDataObject*   m_dataObject;
};

WX_DECLARE_OBJARRAY(wxClipObjectEntry, wxClipObjectEntryArray);

/** @class wxClipLibrary
    Stores and manipulates an array of clip objects.
 */

class wxClipLibrary
{
public:
    wxClipLibrary() { Init(); }

    wxClipLibrary(const wxClipLibrary& clips) { Copy(clips); }
    ~wxClipLibrary();

    void Init();
    void Copy(const wxClipLibrary& clips);
    void operator=(const wxClipLibrary& clips) { Copy(clips); }

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream);

    static int CmpFunc(wxClipObjectEntry** obj1, wxClipObjectEntry** obj2);

    void Sort();

    int FindByName(const wxString& name) const;
    int FindById(long id) const;

    void AddClipObject(wxClipObjectEntry* obj);
    void RemoveClipObject(int idx);
    void Clear();
    bool Merge(const wxClipLibrary& clips);

    /// Allocate clip object id
    void AllocateObjectId(wxClipObjectEntry& entry);

    wxClipObjectEntryArray& GetClips() { return m_clips; }
    const wxClipObjectEntryArray& GetClips() const { return m_clips; }
    size_t GetCount() const { return m_clips.GetCount(); }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetTags() const { return m_tags; }
    void SetTags(const wxString& tags) { m_tags = tags; }
    
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    long GetId() const { return m_id; }
    void SetId(long id) { m_id = id; }

public:
    wxClipObjectEntryArray m_clips;
    
    wxString            m_name;
    wxString            m_tags;
    wxString            m_description;
    long                m_id;
};

WX_DECLARE_OBJARRAY(wxClipLibrary, wxClipLibraryArray);

/**
    @class wxClipLibraryCollection

    A collection of libraries, whose data stored in a database.
 */

class wxClipLibraryCollection: public wxObject
{
    DECLARE_CLASS(wxClipLibraryCollection)
public:
    wxClipLibraryCollection() { Init(); }
    wxClipLibraryCollection(const wxClipLibraryCollection& collection) { Copy(collection); }
    ~wxClipLibraryCollection();

    void Init();
    void Copy(const wxClipLibraryCollection& collection);
    void operator=(const wxClipLibraryCollection& collection) { Copy(collection); }
    
    // Save and Load deal with indexes of clips, but actual data is stored in a database table.
    /// Save
    virtual bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    //virtual bool Save(const wxString& filename);

    /// Load
    virtual bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream);
    //virtual bool Load(const wxString& filename);

    /// Finds a library by name
    virtual wxClipLibrary* FindLibraryByName(const wxString& name) const;

    /// Returns the database
    virtual wxSQLite3Database* GetDB() const = 0;

    /// Returns a default library name
    virtual wxString GetDefaultLibraryName() const { return wxT("Default Library"); }

    /// Is this database open?
    virtual bool IsOpen() const;

    /// Create suitable tables
    virtual bool CreateTables();

    /// Do suitable tables exist?
    virtual bool HasTables() const;

    /// Create the database if necessary, for example if a global file database
    virtual bool CreateDatabase();

    /// Close the database if necessary, for example if a global file database
    virtual bool CloseDatabase() { return true; }

    /// Read the collection index from the database
    virtual bool LoadCollection();

    /// Save the collection index to the database
    virtual bool SaveCollection();

    /// Read the library from the database
    virtual bool LoadLibrary(wxClipLibrary& library);

    /// Read the library from the database if necessary
    virtual bool LoadLibraryIfNecessary(wxClipLibrary& library);

    /// Save the library to the database
    virtual bool SaveLibrary(wxClipLibrary& library);

    /// Delete a library from the database
    virtual bool DeleteLibrary(const wxClipLibrary& library, bool deleteAllItems = true);

    /// Read the object from the database
    virtual bool LoadClipObject(wxClipLibrary& library, wxClipObjectEntry& entry);

    /// Save the library to the database
    virtual bool SaveClipObject(wxClipLibrary& library, wxClipObjectEntry& entry);

    /// Delete a clip object from the database
    virtual bool DeleteClipObject(const wxClipLibrary& library, const wxClipObjectEntry& entry);

    /// Save clips to a file (not a database), returning the number of clips saved.
    static int SaveToBinaryFile(const wxString& filename, const wxClipLibrary& library, const wxClipIdentifierArray& ids);

    /// Load clips from a file (not a database), returning the number of clips loaded.
    static int LoadFromBinaryFile(const wxString& filename, wxClipLibrary& library, wxArrayInt& newClipIds);

    /// Save libraries to an export file (not a database).
    virtual bool ExportLibraries(const wxArrayInt& libraries, const wxString& filename);

    /// Load libraries from a file (not a database).
    virtual int ImportLibraries(const wxString& filename);

    /// Create an underlying data object for a type
    virtual wxClipDataObject* CreateDataObject(const wxString& typeName);

    /// Compact
    virtual bool Compact() { return false; }

    /// Can we compact this collection?
    virtual bool CanCompact() const { return false; }

    /// Clear
    virtual void Clear() { m_libraries.Clear(); }

    /// Allocate library id
    void AllocateLibraryId(wxClipLibrary& library);

    wxClipLibraryArray& GetLibraries() { return m_libraries; }
    const wxClipLibraryArray& GetLibraries() const { return m_libraries; }

    virtual wxString GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// Returns the object handlers
    static wxList& GetHandlers() { return sm_handlers; }

    /// Adds a handler to the end
    static void AddHandler(wxClipObjectHandler* handler);

    /// Inserts a handler at the front
    static void InsertHandler(wxClipObjectHandler* handler);

    /// Removes a handler
    static bool RemoveHandler(const wxString& name);

    /// Finds a handler by name
    static wxClipObjectHandler *FindHandler(const wxString& name);

    /// Finds a handler by type
    static wxClipObjectHandler *FindHandlerByType(const wxString& type);

    /// Clean up handlers
    static void CleanUpHandlers();

    /// Initialise the standard handlers
    static void InitStandardHandlers();

    /// Gets preferences
    static wxClipLibraryPreferences& GetPreferences() { return sm_preferences; }
    static void SetPreferences(const wxClipLibraryPreferences& preferences) { sm_preferences = preferences; }

    /// Gets a scaled thumbnail size for creating 2x images (Mac only)
    static wxSize GetScaledThumbnailSize(const wxSize& sz, wxWindow* win);

public:
    wxClipLibraryArray  m_libraries;
    wxString            m_name;

    /// Command handlers
    static wxList           sm_handlers;
    static wxClipLibraryPreferences sm_preferences;
};

/**
    @class wxClipLibraryCollectionFile

    A global clip library collection that uses its own file.
 */

class wxClipLibraryCollectionFile: public wxClipLibraryCollection
{
    DECLARE_CLASS(wxClipLibraryCollectionFile)
public:
    wxClipLibraryCollectionFile() { Init(); }
    wxClipLibraryCollectionFile(const wxClipLibraryCollectionFile& collection) { Copy(collection); }
    ~wxClipLibraryCollectionFile();

    void Init();
    void Copy(const wxClipLibraryCollectionFile& collection);
    void operator=(const wxClipLibraryCollectionFile& collection) { Copy(collection); }

    /// Returns the database
    virtual wxSQLite3Database* GetDB() const { return m_db; }

    /// Create the database if necessary, for example if a global file database
    virtual bool CreateDatabase();

    /// Close the database if necessary, for example if a global file database
    virtual bool CloseDatabase();

    const wxString& GetFilename() const { return m_filename; }
    void SetFilename(const wxString& filename) { m_filename = filename; }

    /// Get the name
    virtual wxString GetName() const;

    /// Compact
    virtual bool Compact();

    /// Can we compact this collection?
    virtual bool CanCompact() const;

public:
    wxString            m_filename;
    wxSQLite3Database*  m_db;
};

/**
    @class wxClipLibraryCollectionSource

    Defines the source of one or more collections, to provide a consistent API
    to a UI that doesn't have specific knowledge of where application stores its
    clip library collections.

    A UI may present one collection at a time. So it will gather all collections,
    and display the category name of the current one, allowing switching between
    categories and therefore clip collections.
  */

class wxClipLibraryCollectionSource
{
public:
    wxClipLibraryCollectionSource() { Init(); }
    virtual ~wxClipLibraryCollectionSource() {}

    void Init() { m_editor = NULL; }

    /// Returns the number of collections currently supported.
    virtual int GetClipCollectionCount() const = 0;

    /// Can return NULL, if a particular source is not available. Collection will be blank.
    virtual wxClipLibraryCollection* GetClipCollection(int n) const = 0;

    /// Can return NULL, if a particular library is not available.
    virtual wxClipLibrary* GetClipLibrary(wxClipLibraryCollection* collection, int library) const;

    /// Returns a display name for the given category, for example "Global" or "Project"
    virtual wxString GetClipCollectionCategory(int n) const = 0;

    /// Is this collection read-only?
    virtual bool IsReadOnly(int n) const = 0;

    /// Get an associated editor.
    virtual wxWindow* GetEditor() { return m_editor; }

    /// Sets an associated editor.
    virtual void SetEditor(wxWindow* editor) { m_editor = editor; }

    /// Creates a collection, called from a UI. The application should then refresh the
    /// UI to take into account the changed environment.
    /// The function may show further dialogs. Returns the collection index if created,
    /// or -1 if not.
    virtual int CreateCollection(wxWindow* parent) = 0;

    /// Opens an existing collection with GUI if no file name specified, return the collection id if opened or -1 if not.
    virtual int OpenCollection(wxWindow* parent, const wxString& filename = wxEmptyString) = 0;

    /// Creates a new library in the given collection, returning the library index if created or -1 if cancelled.
    virtual int CreateLibrary(wxWindow* parent, int collection) const = 0;

    /// Deletes the library in the given collection, returning true if deleted or false 1 if cancelled.
    virtual bool DeleteLibrary(wxWindow* parent, int collection, int library) const = 0;

    /// Edits the library name and maybe other properties.
    virtual bool EditLibrary(wxWindow* parent, int collection, int library) const = 0;

    /// Creates a new clip, returning the clip id.
    virtual long CreateClip(wxWindow* parent, int collection, int library) const = 0;

    /// Edits or views the properties for a new clip, returning true if successful.
    virtual bool EditClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Can we edit or view this clip?
    virtual bool CanEditClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Deletes the clip, returning true if successful.
    virtual bool DeleteClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Can we delete this clip?
    virtual bool CanDeleteClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Copies the clip to the clipboard, returning true if successful.
    virtual bool CopyClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Pastes a clip from the clipboard, returning the clip id if true, -1 otherwise.
    virtual long PasteClip(wxWindow* parent, int collection, int library) const = 0;

    /// Can we copy the clip to the clipboard?
    virtual bool CanCopyClip(wxWindow* parent, int collection, int library, long clipId) const = 0;

    /// Can we paste the clip from the clipboard?
    virtual bool CanPasteClip(wxWindow* parent, int collection, int library) const = 0;

    /// Inserts the clip into the editor
    virtual bool InsertClipIntoEditor(wxWindow* parent, wxWindow* editor, int collection, int library, long clipId) const = 0;

    /// Creates a clip from the editor, returning the clip id if true, -1 otherwise.
    virtual long CreateClipFromEditor(wxWindow* parent, wxWindow* editor, int collection, int library) const = 0;

    /// Can we insert the clip into the editor?
    virtual bool CanInsertClipIntoEditor(wxWindow* parent, wxWindow* editor, int collection, int library, long clipId) const = 0;

    /// Can we create a clip from the editor?
    virtual bool CanCreateClipFromEditor(wxWindow* parent, wxWindow* editor, int collection, int library) const = 0;

// Utility functions

    /// Get a pointer to the clip entry
    wxClipObjectEntry* GetClipEntry(int collection, int library, long clipId) const;

    /// Pastes, or creates a clip from the editor, returning the clip id if true, -1 otherwise.
    virtual long DoCreateClip(wxWindow* parent, wxWindow* editor, int collection, int library, bool fromEditor) const;

    /// Adds a clip data object to the library.
    static long AddNewClip(wxClipLibraryCollection* collection, wxClipLibrary* library,
        wxClipObjectEntry& entry, wxClipDataObject* obj, const wxString& type,
        wxClipObjectHandler* handler, wxWindow* parent, bool showPropertiesDialog = true);

public:

    wxWindow* m_editor;
};

/**
    @class wxClipLibraryCollectionSourceStandard

    Defines default methods for some of this API, for various operations on a collection.
    A derived class need only provide methods for getting the source of the collections.
  */

class wxClipLibraryCollectionSourceStandard: public wxClipLibraryCollectionSource
{
public:
    wxClipLibraryCollectionSourceStandard() { Init(); }
    virtual ~wxClipLibraryCollectionSourceStandard() {}

    void Init() { }

    /// Creates a new library in the given collection, returning the library index if created or -1 if cancelled.
    virtual int CreateLibrary(wxWindow* parent, int collection) const;

    /// Deletes the library in the given collection, returning true if deleted or false 1 if cancelled.
    virtual bool DeleteLibrary(wxWindow* parent, int collection, int library) const;

    /// Edits the library name and maybe other properties.
    virtual bool EditLibrary(wxWindow* parent, int collection, int library) const;

    /// Creates a new clip, returning the clip id.
    virtual long CreateClip(wxWindow* parent, int collection, int library) const;

    /// Edits or views the properties for a new clip, returning true if successful.
    virtual bool EditClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Can we edit or view this clip?
    virtual bool CanEditClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Deletes the clip, returning true if successful.
    virtual bool DeleteClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Can we delete this clip?
    virtual bool CanDeleteClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Copies the clip to the clipboard, returning true if successful.
    virtual bool CopyClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Pastes a clip from the clipboard, returning the clip id if true, -1 otherwise.
    virtual long PasteClip(wxWindow* parent, int collection, int library) const;

    /// Can we copy the clip to the clipboard?
    virtual bool CanCopyClip(wxWindow* parent, int collection, int library, long clipId) const;

    /// Can we paste the clip from the clipboard?
    virtual bool CanPasteClip(wxWindow* parent, int collection, int library) const;

    /// Inserts the clip into the editor
    virtual bool InsertClipIntoEditor(wxWindow* parent, wxWindow* editor, int collection, int library, long clipId) const;

    /// Creates a clip from the editor, returning the clip id if true, -1 otherwise.
    virtual long CreateClipFromEditor(wxWindow* parent, wxWindow* editor, int collection, int library) const;

    /// Can we insert the clip into the editor?
    virtual bool CanInsertClipIntoEditor(wxWindow* parent, wxWindow* editor, int collection, int library, long clipId) const;

    /// Can we create a clip from the editor?
    virtual bool CanCreateClipFromEditor(wxWindow* parent, wxWindow* editor, int collection, int library) const;

public:
};

/**
    @class wxClipLibraryCollectionSourceFile

    A source that only uses a wxClipLibraryCollectionFile. In some applications,
    we might need more (sourcing collections from other locations) but this
    provides a simple way to test functionality.
  */

class wxClipLibraryCollectionSourceFile: public wxClipLibraryCollectionSourceStandard
{
public:
    wxClipLibraryCollectionSourceFile(wxClipLibraryCollectionFile* c = NULL) { Init(); m_collection = c; }
    virtual ~wxClipLibraryCollectionSourceFile() {}

    void Init() { m_collection = NULL; m_readOnly = false; }

    /// Returns the number of collections currently supported.
    virtual int GetClipCollectionCount() const;

    /// Can return NULL, if a particular source is not available. Collection will be blank.
    virtual wxClipLibraryCollection* GetClipCollection(int n) const;

    /// Returns a display name for the given category, for example "Global" or "Project"
    virtual wxString GetClipCollectionCategory(int n) const;

    /// Is this collection read-only?
    virtual bool IsReadOnly(int n) const;

    /// Creates a collection, called from a UI. The application should then refresh the
    /// UI to take into account the changed environment.
    /// The function may show further dialogs. Returns the collection index if created,
    /// or -1 if not.
    virtual int CreateCollection(wxWindow* parent);

    /// Opens an existing collection with GUI if no file name specified, return the collection id if opened or -1 if not.
    virtual int OpenCollection(wxWindow* parent, const wxString& filename = wxEmptyString);

public:
    wxClipLibraryCollectionFile* GetCollection() const { return m_collection; }
    void SetCollection(wxClipLibraryCollectionFile* c) { m_collection = c; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    wxClipLibraryCollectionFile*    m_collection;
    bool                            m_readOnly;
};

// ***************************************
// Some commonly needed data objects
// ***************************************

/**
    @class wxImageClipDataObject

    An image.
  */

class wxImageClipDataObject: public wxClipDataObject
{
    DECLARE_CLASS(wxImageClipDataObject)
public:
    wxImageClipDataObject() { Init(); }
    wxImageClipDataObject(const wxImageClipDataObject& obj): wxClipDataObject(obj) { Init(); Copy(obj); }
    virtual ~wxImageClipDataObject() {}

    void Init() { }
    void Copy(const wxImageClipDataObject& obj);

    virtual wxClipDataObject* Clone() const { return new wxImageClipDataObject(*this); }

    virtual bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    virtual bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream);

    virtual wxImage CreateThumbnail(const wxSize& sz, double& dpiScale);

    void SetImage(const wxImage& image) { m_image = image; }
    wxImage& GetImage() { return m_image; }
    const wxImage& GetImage() const { return m_image; }

    wxRichTextImageBlock& GetImageBlock() { return m_imageBlock; }
    const wxRichTextImageBlock& GetImageBlock() const { return m_imageBlock; }
    void SetImageBlock(const wxRichTextImageBlock& block) { m_imageBlock = block; }

public:

    wxImage                 m_image;
    wxRichTextImageBlock    m_imageBlock;
};

/**
    @class wxClipObjectHandlerImage

    A handler for image objects.
 
 */

class wxClipObjectHandlerImage: public wxClipObjectHandler
{
public:
    wxClipObjectHandlerImage(const wxString& name = wxT("image")): wxClipObjectHandler(name) {}

    /// Can the handler this type?
    virtual bool CanHandle(const wxString& type);

    /// Create a blank data object for the type
    virtual wxClipDataObject* CreateDataObject(const wxString& type);

    /// Can this type be pasted from the clipboard?
    virtual bool CanPaste(wxClipboard* clipboard) const;

    /// Paste from the clipboard into a clip object
    virtual wxClipDataObject* Paste(wxClipboard* clipboard, wxString& type);

    /// Can this object be copied to the clipboard?
    virtual bool CanCopy(const wxString& type, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const;

    /// Copy this object to the clipboard
    virtual bool Copy(const wxString& type, wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const;

    /// Generate HTML details from the clip object to show in the clip properties dialog
    virtual wxString GenerateInfo(wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const;

    /// Generate a default label for the clip.
    virtual wxString GetDefaultLabel(wxClipLibraryCollection& collection, wxClipLibrary& library, wxClipObjectEntry& entry) const { return wxT("Image"); }

    /// Allow PNG copying to be switched off to avoid potential Word crash
    static bool GetCopyPNGToClipboard() { return sm_copyPNGToClipboard; }
    static void SetCopyPNGToClipboard(bool b) { sm_copyPNGToClipboard = b; }

    static bool sm_copyPNGToClipboard;
};

/**
    @class wxClipLibraryThumbnailCtrl

    A thumbnail control for the clip collection window.
    An id associates the thumbnail item to the clip item.
 
 */

class wxClipLibraryThumbnailItem: public wxImageThumbnailItem
{
    DECLARE_CLASS(wxClipLibraryThumbnailItem)
public:
// Constructors

    wxClipLibraryThumbnailItem(long clipId = -1):
        wxImageThumbnailItem() { m_clipId = clipId; }

    long GetClipId() const { return m_clipId; }
    void SetClipId(long id) { m_clipId = id; }

public:

    long    m_clipId;
};

/**
    @class wxClipLibraryThumbnailCtrl

    A thumbnail control for the clip collection window.
 
 */

class wxClipLibraryThumbnailCtrl: public wxThumbnailCtrl
{    
    DECLARE_CLASS( wxClipLibraryThumbnailCtrl )
    DECLARE_EVENT_TABLE()

public:
// Constructors

    wxClipLibraryThumbnailCtrl();
    wxClipLibraryThumbnailCtrl(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL);

    void Init();

    /// Returns the clip id of the selected clip
    long GetClipSelection();

    /// Returns the clip ids of the selected clips
    wxArrayInt GetClipSelections();

    /// Finds the thumbnail control index for the given clip id
    int FindThumbnailForClip(long id);

    void OnContextMenu(wxContextMenuEvent& event);
    void OnChar(wxKeyEvent& event);
};

/**
    @class wxClipLibraryCollectionWindow

    A container with the thumbnail control and controls to select the current library.
 
 */

class wxClipLibraryCollectionWindow: public wxPanel
{    
    DECLARE_CLASS( wxClipLibraryCollectionWindow )
    DECLARE_EVENT_TABLE()

public:
// Constructors

    wxClipLibraryCollectionWindow();
    wxClipLibraryCollectionWindow(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTAB_TRAVERSAL);

    void Init();
    void CreateControls();
    void PopulateCollections();
    void PopulateLibraries(int collection, int selLibrary = -1);
    void PopulateThumbnails(int collection, int library);
    void RefreshLibrary(long selectId = -1);
    void RefreshAll(long selectId = -1);
    bool DoRefreshLibrary(long selectId = -1);

    virtual bool NewLibrary();
    virtual bool DeleteLibrary();
    virtual bool EditLibrary();

    virtual bool NewCollection();
    virtual bool OpenCollection();

    virtual bool CanNewLibrary();
    virtual bool CanEditLibrary();
    virtual bool CanDeleteLibrary();

    virtual bool NewClip();
    virtual bool DeleteClip();
    virtual bool PasteClip();
    virtual bool CopyClip();
    virtual bool EditClip();

    virtual bool CanNewClip();
    virtual bool CanDeleteClip();
    virtual bool CanPasteClip();
    virtual bool CanCopyClip();
    virtual bool CanEditClip();

    virtual bool InsertClipIntoEditor();
    virtual bool CreateClipFromEditor();

    virtual bool CanInsertClipIntoEditor();
    virtual bool CanCreateClipFromEditor();

    virtual bool CopyClipsFromLibrary();
    virtual bool CanCopyClipsFromLibrary();

    virtual bool CanExportLibrary();
    virtual bool ExportLibrary();

    virtual bool CanImportLibrary();
    virtual bool ImportLibrary();

    virtual bool CanExportCollection();
    virtual bool ExportCollection();

    virtual bool CanCompactCollection();
    virtual bool CompactCollection();

    virtual bool CanRenameLibrary();
    virtual bool RenameLibrary();

    /// Shows the context menu
    virtual void ShowMenu();

    /// Creates the context menu
    virtual wxMenu* CreateContextMenu();

    wxClipLibraryThumbnailCtrl* GetThumbnailCtrl() const { return m_thumbnailCtrl; }

    // Non-owned pointer to a collection source, implemented per application
    // to supply the collections and libraries.
    wxClipLibraryCollectionSource* GetCollectionSource() const { return m_collectionSource; }
    void SetCollectionSource(wxClipLibraryCollectionSource* source) { m_collectionSource = source; }

    int GetCurrentCollection() const { return m_currentCollection; }
    void SetCurrentCollection(int c) { m_currentCollection = c; }

    int GetCurrentLibrary() const { return m_currentLibrary; }
    void SetCurrentLibrary(int l) { m_currentLibrary = l; }

    void OnCliplibraryCollectionSelected( wxCommandEvent& event );
    void OnCliplibraryLibrarySelected( wxCommandEvent& event );
    void OnCliplibraryMenuClick( wxCommandEvent& event );
    void OnCliplibrarySearchctrlTextUpdated( wxCommandEvent& event );
    void OnCliplibrarySearchctrlEnter( wxCommandEvent& event );

    void OnClipNewLibrary(wxCommandEvent& event);
    void OnClipDeleteLibrary(wxCommandEvent& event);
    void OnClipEditLibrary(wxCommandEvent& event);
    void OnRecentFile(wxCommandEvent& event);
    void OnRenameLibrary(wxCommandEvent& event);

    void OnClipNewCollection(wxCommandEvent& event);
    void OnClipOpenCollection(wxCommandEvent& event);

    void OnClipNewClip(wxCommandEvent& event);
    void OnClipPasteClip(wxCommandEvent& event);
    void OnClipCopyClip(wxCommandEvent& event);
    void OnClipEditClip(wxCommandEvent& event);
    void OnClipDeleteClip(wxCommandEvent& event);
    void OnClipCopyFromLibrary(wxCommandEvent& event);

    void OnUpdateClipNewLibrary(wxUpdateUIEvent& event);
    void OnUpdateClipDeleteLibrary(wxUpdateUIEvent& event);
    void OnUpdateClipEditLibrary(wxUpdateUIEvent& event);
    void OnUpdateRenameLibrary(wxUpdateUIEvent& event);

    void OnUpdateClipNewCollection(wxUpdateUIEvent& event);
    void OnUpdateClipOpenCollection(wxUpdateUIEvent& event);
    void OnUpdateClipCopyFromLibrary(wxUpdateUIEvent& event);

    void OnUpdateClipNewClip(wxUpdateUIEvent& event);
    void OnUpdateClipPasteClip(wxUpdateUIEvent& event);
    void OnUpdateClipCopyClip(wxUpdateUIEvent& event);
    void OnUpdateClipEditClip(wxUpdateUIEvent& event);
    void OnUpdateClipDeleteClip(wxUpdateUIEvent& event);

    void OnInsertClipIntoEditor(wxCommandEvent& event);
    void OnCreateClipFromEditor(wxCommandEvent& event);

    void OnUpdateInsertClipIntoEditor(wxUpdateUIEvent& event);
    void OnUpdateCreateClipFromEditor(wxUpdateUIEvent& event);

    void OnSmallThumbnails(wxCommandEvent& event);
    void OnMediumThumbnails(wxCommandEvent& event);
    void OnLargeThumbnails(wxCommandEvent& event);

    void OnUpdateSmallThumbnails(wxUpdateUIEvent& event);
    void OnUpdateMediumThumbnails(wxUpdateUIEvent& event);
    void OnUpdateLargeThumbnails(wxUpdateUIEvent& event);

    void OnLeftDClick(wxThumbnailEvent& event);
    void OnEnter(wxThumbnailEvent& event);

    void OnImportLibrary(wxCommandEvent& event);
    void OnUpdateImportLibrary(wxUpdateUIEvent& event);

    void OnExportLibrary(wxCommandEvent& event);
    void OnUpdateExportLibrary(wxUpdateUIEvent& event);

    void OnExportCollection(wxCommandEvent& event);
    void OnUpdateExportCollection(wxUpdateUIEvent& event);

    void OnCompactCollection(wxCommandEvent& event);
    void OnUpdateCompactCollection(wxUpdateUIEvent& event);

    bool GetUseBitmapMenuButton() const { return m_useBitmapMenuButton; }
    void SetUseBitmapMenuButton(bool b) { m_useBitmapMenuButton = b; }

    // Copy clips from clipIds to the destination library.
    virtual bool CopyClipsToLibrary(wxClipLibraryCollectionSource* sourceCollectionSource,
                            wxClipIdentifierArray& clipIds, wxClipLibraryCollection* destCollection, wxClipLibrary* destLibrary,
                            bool refreshEach, wxWindow* parent);

    wxClipLibraryThumbnailCtrl* m_thumbnailCtrl;
    wxComboBox*                 m_collectionSelectionCtrl;
    wxComboBox*                 m_librarySelectionCtrl;
    wxWindow*                   m_menuButton;
    wxFixedSearchCtrl*          m_searchCtrl;
    wxStaticText*               m_numberCtrl;
    bool                        m_ignoreUpdates;
    bool                        m_useBitmapMenuButton;
    int                         m_currentCollection;
    int                         m_currentLibrary;

    // Non-owned pointer to a collection source, implemented per application
    // to supply the collections and libraries.
    wxClipLibraryCollectionSource*  m_collectionSource;

    /// Control identifiers
    enum {
        ID_CLIPLIBRARYCOLLECTIONWINDOW = 20500,
        ID_CLIPLIBRARY_COLLECTION = 20501,
        ID_CLIPLIBRARY_LIBRARY = 20502,
        ID_CLIPLIBRARY_MENU = 20503,
        ID_CLIPLIBRARY_CONTENT = 20504,
        ID_CLIPLIBRARY_SEARCHCTRL = 20505
    };

    /// Menu commands
    enum {
        ID_CLIPLIBRARY_MENU_NEW_LIBRARY = 20600,
        ID_CLIPLIBRARY_MENU_DELETE_LIBRARY = 20601,
        ID_CLIPLIBRARY_MENU_EDIT_LIBRARY = 20602,

        ID_CLIPLIBRARY_MENU_NEW_COLLECTION = 20603,
        ID_CLIPLIBRARY_MENU_OPEN_COLLECTION = 20604,

        ID_CLIPLIBRARY_MENU_NEW_CLIP = 20605,
        ID_CLIPLIBRARY_MENU_PASTE_CLIP = 20606,
        ID_CLIPLIBRARY_MENU_COPY_CLIP = 20607,
        ID_CLIPLIBRARY_MENU_DELETE_CLIP = 20608,
        ID_CLIPLIBRARY_MENU_EDIT_CLIP = 20609,
        ID_CLIPLIBRARY_MENU_COPY_CLIPS_FROM = 20610,

        ID_CLIPLIBRARY_MENU_INSERT_CLIP_INTO_EDITOR = 20611,
        ID_CLIPLIBRARY_MENU_CREATE_CLIP_FROM_EDITOR = 20612,

        ID_CLIPLIBRARY_MENU_SMALL_THUMBNAILS = 20613,
        ID_CLIPLIBRARY_MENU_MEDIUM_THUMBNAILS = 20614,
        ID_CLIPLIBRARY_MENU_LARGE_THUMBNAILS = 20615,

        // Imports from flat jcl (Jutoh Clip Library) file
        ID_CLIPLIBRARY_MENU_IMPORT_LIBRARY = 20616,
        // Exports to flat jcl (Jutoh Clip Library) file suitable for importing
        ID_CLIPLIBRARY_MENU_EXPORT_LIBRARY = 20617,
        ID_CLIPLIBRARY_MENU_RENAME_LIBRARY = 20618,

        // Creates a collection file with the current library
        ID_CLIPLIBRARY_MENU_EXPORT_COLLECTION = 20619,
        ID_CLIPLIBRARY_MENU_COMPACT_COLLECTION = 20620,

        //ID_CLIPLIBRARY_MENU_SAVE_CLIPS = 20619,
        //ID_CLIPLIBRARY_MENU_LOAD_CLIPS = 20620,

        ID_CLIPLIBRARY_MENU_RECENT_FILES_BASE = 20650
    };
};

#endif
    // __CLIPMANAGER_H__
