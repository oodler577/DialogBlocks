/////////////////////////////////////////////////////////////////////////////
// Name:        pxdocview.h
// Purpose:     Document and view classes management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdocview.h,v 1.8 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMDOCVIEW_H_
#define _PM_PMDOCVIEW_H_

#include "wx/datetime.h"
#include "wx/variant.h"
#include "wx/dynarray.h"
#include "wx/cmdproc.h"

#include "pixie/pxsymbols.h"

WX_DECLARE_OBJARRAY(wxVariant, pxVariantArray);

class WXDLLEXPORT wxOutputStream;
class WXDLLEXPORT wxInputStream;
class WXDLLEXPORT wxTextOutputStream;
class WXDLLEXPORT wxDataOutputStream;

class pxView;
class pxNodeDocument;
class pxContainerWindow;
class pxMultiDocumentContainerWindow;
class pxFrame;
class pxProject;
class pxStorageContext;
class pxCustomObject;
class pxNavigatorItem;
class pxDocumentTemplate;
class pxThumbnailBundle;
class pxHeaderWindow;
class pxDocumentLocation;
class wxRichTextStyleSheet;
class pxContainerTabWindow;

/// Types of pasting
typedef enum
{
    pxPASTE_BEFORE,
    pxPASTE_AFTER,
    pxPASTE_AS_CHILD,
    pxPASTE_DONT_CARE
} pxPasteType;

/// Flags for searching
#define pxSEARCH_CASE_INSENS    1
#define pxSEARCH_TITLE          2
#define pxSEARCH_CONTENT        4
#define pxSEARCH_WHOLE_WORD     8
#define pxSEARCH_TITLE_ONLY    16

/// Flags for deleting documents
#define pxDELETE_DOC_FORCE      1
#define pxDELETE_DOC_REMOVE_FILE 2

// New document creation flags
#define pxNEW_DOCUMENT_NORMAL       0x01
#define pxNEW_DOCUMENT_QUIET        0x02
#define pxNEW_DOCUMENT_PROMPT_TITLE 0x04
#define pxNEW_DOCUMENT_PASTE        0x08
#define pxNEW_DOCUMENT_NO_DISPLAY   0x10

/// Flags for title mode
#define pxTITLE_MODE_NONE       0
#define pxTITLE_MODE_READONLY   1

/// Flags for Detach
#define pxDETACH_NONE           0
#define pxDETACH_KEEP_DATA      1

// UndisplayDocument flags
#define pxUNDISPLAY_REUSE_VIEW              0x0001
#define pxUNDISPLAY_DESTROY_CONTAINER       0x0002
#define pxUNDISPLAY_HIDE_WINDOWS            0x0004
#define pxUNDISPLAY_FORCE                   0x0008
#define pxUNDISPLAY_KEEP_DATA               0x0010

#define pxUNDISPLAY_DEFAULTS pxUNDISPLAY_REUSE_VIEW|pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS

/**
    @class pxDocumentData

    An abstract class for specifying data to pass to a document
    on initialisation.

  **/

class pxDocumentData: public wxObject
{
    DECLARE_CLASS(pxDocumentData)
public:
    pxDocumentData() {}
};

/*!
 * pxDocument is a document associated with a particular node.
 * Any pxDocument may have children.
 */

class pxDocument: public wxObject
{
DECLARE_CLASS(pxDocument)

public:
    /// Constructor.
    pxDocument(const wxString& name = wxEmptyString);

    /// Destructor
    ~pxDocument();

// Operations

    /// Initialize a new document
    virtual bool CreateNewDocument(int flags, pxDocumentData* data);

    /// Shows a new document prompt according to flags. By default,
    /// calls storage class function to implement this so it's
    /// centralised.
    virtual bool NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data);

    /// Delete a document (but not file on disk unless pxDELETE_DOC_REMOVE_FILE is set).
    virtual bool DeleteDocument(int flags = pxDELETE_DOC_FORCE);

    /// Remove the file from disk
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save(int flags = pxSAVE_NORMAL);

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& WXUNUSED(stream)) { return false; }

    /// Save custom objects to stream: only used when serializing to an external file.
    /// Only return false if the operation failed.
    virtual bool SaveCustomObjectsToStream(wxOutputStream& WXUNUSED(stream)) { return true; }

    /// Load document from file, if necessary.
    virtual bool Load();

    /// Unload the data from the document, to free up memory.
    virtual bool Unload() { return true; }

    /// Notify application before load occurred.
    virtual void BeforeLoad() {}

    /// Notify application after load occurred.
    virtual void AfterLoad() {}

    /// Notify application before save occurred.
    virtual void BeforeSave() {}

    /// Notify application after save occurred.
    virtual void AfterSave() {}

    /// Load from stream
    virtual bool LoadStream(wxInputStream& WXUNUSED(stream)) { return false; }

    /// Load custom objects from stream: only used when serializing from an external file.
    /// Only return false if this operation failed.
    virtual bool LoadCustomObjectsFromStream(wxInputStream& WXUNUSED(stream)) { return true; }

    /// Should we save or load this from disk? (Might just use index information.)
    virtual bool ShouldSave() const { return true; }

    /// Return one of pxALWAYS_PROMPT_TO_SAVE, pxNEVER_PROMPT_TO_SAVE, pxDEFAULT_PPROMPT_TO_SAVE.
    /// Calls the template function by default, to allow specification for a class of documents.
    virtual int GetPromptToSaveCapability() const;

    /// Returns if we need to prompt if modified (taking into account template setting)
    virtual bool MustPromptToSave() const;

    /// Recursive save
    virtual bool SaveRecursively(int flags);

    /// Returns true if this document has savable custom data (one or more separate objects).
    virtual bool HasCustomData() const { return false; }

    /// Returns true if this id is a child of this document (possibly recently deleted). This
    /// is used for example to determine whether custom data of a particular document should be purged from
    /// the database.
    virtual bool IsCustomDataChild(const wxString& id) const { return false; }

    /// Save custom data, if any
    virtual bool SaveCustomData(const pxStorageContext& WXUNUSED(context)) { return false; }

    /// Clone the document (optional).
    virtual pxDocument* Clone(pxProject* WXUNUSED(project)) { return NULL; }

    /// Clone the document to memory (optional). Must be implemented if the data is usually project-dependent.
    virtual pxDocument* CloneToMemory(pxProject* project) { return Clone(project); }

    /// Clone the whole hierarchy
    virtual pxDocument* DeepClone(pxProject* project) ;

    /// Clone the whole hierarchy to memory
    virtual pxDocument* DeepCloneToMemory(pxProject* project) ;

    /// Save the document to memory (RAM or disk) to allow it to exist
    /// independently of the project data file.
    /// This allows a document to be stored for Undo without cloning
    /// the whole document. The document should store state for knowing it's
    /// memory-based.
    virtual bool SaveToMemory(pxProject* project) { return true; }
    virtual bool SaveToMemoryRecursive(pxProject* project);
    virtual bool RestoreFromMemory(pxProject* project) { return true; }
    virtual bool RestoreFromMemoryRecursive(pxProject* project);

    /// Copy the information in the document.
    /// Can be called by other Copy implementations.
    void CopyObject(const pxDocument& doc) ;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    virtual bool EnumerateAttributes(pxVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    /// If you don't recognise the attribute, pass it to the base function.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Write a document to HTML.
    virtual bool WriteHTMLFile(const wxString& filename, wxRichTextStyleSheet* styleSheet);

    /// Search a document, returning an integer >=0 if the string was found.
    /// Eventually the return value, and searchFrom, will be used to allow
    /// the UI to pinpoint where the string is in the document.
    /// Note that the document cannot rely on it having a view at this point.
    virtual long SearchContent(const wxString& WXUNUSED(str), long WXUNUSED(searchFrom), int WXUNUSED(flags)) { return -1; };

    /// Create the menu that appears when the user right-clicks on the project tree.
    /// The default menu is fairly generic. This is called from pxDocumentTemplate
    /// to give flexibility in where we override it.
    virtual wxMenu* CreateMenu() ;

    /// Returns true if this document can be cut.
    virtual bool CanCut() ;

    /// Returns true if this document can be copied.
    virtual bool CanCopy() ;

    /// Returns true if this document can be deleted.
    virtual bool CanDelete() ;

    /// Returns true if this document can be printed.
    virtual bool CanPrint() { return true; }

    /// Returns true if this document can be pasted
    /// as a child of parent, and in front of insertAt (or appended to the
    /// end of parent's children if insertAt is NULL).
    virtual bool CanPaste(pxDocument* parent, pxDocument* insertAt) ;

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return IsFolder() ? pxPASTE_AS_CHILD : pxPASTE_BEFORE; }

    /// Returns true if the cut operation succeeded.
    virtual bool Cut() ;

    /// Returns true if the copy to clipboard operation succeeded.
    virtual bool Copy() ;

    /// Returns true if the deletion operation succeeded
    virtual bool Delete() ;

    /// Returns true if the paste operation succeeded.
    virtual bool Paste(pxDocument* parent, pxDocument* insertAt) ;

    /// Responds to a custom item drag (to a regular or custom item)
    virtual bool OnEndCustomItemDrag(pxNavigatorItem* WXUNUSED(sourceItem), pxNavigatorItem* WXUNUSED(targetItem)) { return false; }

    /// Can we provide preview HTML code? Mostly useful
    /// for image documents.
    virtual bool ProvidesPreview() const { return false; }

    /// Provide preview HTML code (to be inserted inside
    /// e.g. a table)
    /// OBSOLETE
    virtual wxString GetPreviewHTML(const wxString& WXUNUSED(anchor)) { return wxEmptyString; }

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);
    
    /// Performs the title change without needing to call OnChangeTitle
    /// which may be intercepted to implement Undo.
    virtual bool DoChangeTitle(const wxString& title);
    
    /// Update navigator and search list labels for a name change
    virtual void UpdateDocumentLabels();

    /// Can we show properties for this document?
    virtual bool CanShowProperties() const { return false; }

    /// Returns true if this document can create a thumbnail bitmap.
    virtual bool CanCreateThumbnail() const { return false; }

    /// Creates and saves a thumbnail on request e.g. by a folder.
    /// The document doesn't have to respond to it, but it's helpful
    /// if it does. It should save the thumbnail as well as return it
    /// to the caller.
    virtual bool UpdateThumbnail(pxThumbnailBundle& WXUNUSED(bundle)) { return false; }

    /// Called by the document if the thumbnail is likely to need 
    /// refreshing; causes CreateThumbnail to be called.
    virtual bool DirtyThumbnail();

    /// Save thumbnail
    virtual bool SaveThumbnail(const pxThumbnailBundle& bundle);

    /// Get thumbnail, if any
    virtual bool GetThumbnail(pxThumbnailBundle& bundle);

    /// Overridden by the folder document to retrieve a thumbnail,
    /// and called by the child whenever the thumbnail changed.
    virtual void UpdateChildThumbnail(pxDocument* WXUNUSED(child)) { }

    /// Overridden by the folder document to show thumbnails again, e.g.
    /// if a child was inserted or deleted.
    virtual void RefreshThumbnails(bool WXUNUSED(updateView) = true) { }

    /// Called by a child to update the parent display and thumbnails, if any
    /// If full is false, the full update may be done in idle time, depending
    /// on implementation.
    virtual void RefreshParentDisplay(bool full = false);

    /// Gets any command processor implemented by the document type
    virtual wxCommandProcessor* GetCommandProcessor() const { return NULL; }

    /// Do we support tag editing, if tag mode is on project-wide?
    virtual bool SupportsTags() const { return false; }

    /// Is an object that supplies tags, active? For example there might be no
    /// page active in a paged document.
    virtual bool IsTagSupplierActive() const { return SupportsTags(); }

    /// Gets the optional tags for the document
    const wxArrayString& GetTags() const { return m_tags; }
    wxArrayString& GetTags() { return m_tags; }

    /// Sets the optional tags for the document
    void SetTags(const wxArrayString& tags) { m_tags = tags; }

    /// Get the tags for whatever sub-document is currently showing.
    /// By default, they are the same as the document tags.
    virtual wxArrayString GetActiveTags() { return GetTags(); }

    /// Does this document match the given tags? If the document is multi-page, it
    /// should return true if any sub-pages match.
    virtual bool MatchesTags(const wxArrayString& tags, int exportFlags);

    /// Set the tags for whatever sub-document is currently showing.
    /// By default, they are the same as the document tags.
    virtual void SetActiveTags(const wxArrayString& tags) { SetTags(tags); SetModified(true); }

// Helpers (mostly internal use)

    /// Make sure this document is not being displayed.
    bool HideDocument(int undisplayFlags = pxUNDISPLAY_DEFAULTS);

    /// Link this document to the parent. Normally this just
    /// calls AddChild, but there may be other linking
    /// behaviour specific to documents, in which case the
    /// function should be overridden and the base function called.
    virtual bool Link(pxDocument* parent, pxDocument* insertAt = NULL);

    /// Unlink this document from its parent. Normally this just
    /// calls RemoveChild, but there may be other unlinking
    /// behaviour specific to documents, in which case the
    /// function should be overridden and the base function called.
    virtual bool Unlink();

    /// Detach a document and its children from any view and any particular project
    /// (e.g. during a cut operation)
    virtual bool Detach(int detachFlags = 0);

    /// Recursive helper function for Detach().
    virtual bool DoDetach(int detachFlags = 0);

    /// Attach a document and its children
    /// (e.g. during a paste operation).
    virtual bool Attach(pxDocument* parent, pxDocument* insertAt, pxProject* project, int flags = 0);

    /// Recursive helper function for Attach().
    virtual bool DoAttach(pxProject* project, int flags = 0);

    /// Remove all disk file for this document and its children.
    /// Actually we add the filenames to the original project's delete list,
    /// since we don't wish to delete the files if we fail to save the project.
    void PurgeFiles(pxProject* project);

    /// Update the tree icon and title.
    void UpdateTreeItem();

    /// Try to copy the original file to the current file,
    /// during a paste operation.
    virtual bool CopyOriginalFile();

// Child operations

    /// Adds a child.
    virtual void AddChild(pxDocument* doc, pxDocument* insertAt = NULL);

    /// Removes a child.
    virtual void RemoveChild(pxDocument* doc) { m_children.DeleteObject(doc); doc->SetParent((pxDocument*) NULL); }

    /// Is this document descendant of doc?
    virtual bool IsDescendant(pxDocument* doc) const;

    /// Returns the first ancestor document that is independently viewable
    virtual const pxDocument* GetViewableDocument() const;
    virtual pxDocument* GetViewableDocument();

    /// Deletes all children.
    virtual void DeleteChildren(int flags = pxDELETE_DOC_FORCE);

    /// Find child by unique ID
    virtual pxDocument* FindChildByUniqueId(const wxString& id) const;

    /// Creates a suitable view object for this document.
    virtual pxView* CreateViewObject() const;

    /// Generates HTML header for this document.
    virtual bool GenerateHTMLHeader(wxTextOutputStream& stream);

    /// Generates HTML footer for this document.
    virtual bool GenerateHTMLFooter(wxTextOutputStream& stream);

    /// Generates the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    /// If localFile is true, we can link any embedded images to the actual file in
    /// the project.
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = false) = 0;

    /// Sort children by name
    virtual bool SortChildren();

    /// Allocate new id for data objects owned by the document. This is only
    /// unique for this document, and the id must be loaded and saved explicitly.
    virtual long AllocateNewDataId();

// Accessors
    /// Indicate that this document has been modified (or reset the flag).
    virtual void SetModified(bool mod);

    /// Returns true if the document has been modified.
    bool IsModified() const { return m_modified; }

    /// Is the document currently loaded?
    void SetLoaded(bool loaded) { m_loaded = loaded; }

    /// Is the document currently loaded?
    bool IsLoaded() const { return m_loaded; }

    /// Handle load failure, possibly resetting content.
    /// If it returns false, the document could not
    /// be reset and the document cannot be loaded.
    /// By default, the document is saved quietly.
    virtual bool HandleLoadFailure();

    /// Is this child displayed?
    virtual bool IsDisplayed();

    /// Is this document visually a folder?
    /// (all documents can contain children, but
    /// some documents are ostensibly more folder-like)
    virtual bool IsFolder() const { return false; }

    /// Is this document transient? A transient document
    /// should not be displayed in a view tab.
    virtual bool IsTransient() const;

    /// Should this have its own tab?
    virtual bool HasUniqueTab() const;

    /// Set to be transient.
    //virtual void SetTransient(bool transient) { m_transient = transient; }

    /// Is it viewable in its own window, or is it dependent on its first
    /// viewable ancestor document?
    virtual void SetViewable(bool viewable) { m_viewable = viewable; }

    /// Is it viewable in its own window, or is it dependent on its first
    /// viewable ancestor document?
    virtual bool IsViewable() const { return m_viewable ; }

    /// Mode for title behaviour. Especially pxTITLE_MODE_READONLY
    virtual void SetTitleMode(int flags) { m_titleMode = flags; }
    virtual int GetTitleMode() const { return m_titleMode; }

    /// Gets the icon name for the document. The icon name will be found in the
    /// icon mapping, to find the index of a particular icon to use in the tree controls.
    /// See pxProjectManager::AddIcon.
    virtual wxString GetIconName() const { return m_iconName; }

    /// Sets the icon name for the document.
    void SetIconName(const wxString& name) { m_iconName = name; }

    /// Gets the status icon name for the document. The status icon name will be found in the
    /// icon mapping, to find the index of a particular icon to use in the tree controls
    /// if the status icon is defined.
    /// See pxProjectManager::AddIcon.
    virtual wxString GetStatusIconName() const { return m_statusIconName; }

    /// Sets the icon name for the document.
    void SetStatusIconName(const wxString& name) { m_statusIconName = name; }

    /// 6-character hex foreground colour
    const wxString& GetTextColour() const { return m_textColour; }
    void SetTextColour(const wxString& col) { m_textColour = col; }

    /// 6-character hex background colour
    const wxString& GetTextBackgroundColour() const { return m_textBackgroundColour; }
    void SetTextBackgroundColour(const wxString& col) { m_textBackgroundColour = col; }

    /// Returns the name (title) of the document.
    virtual wxString GetName() const { return m_name; }

    /// Set the name (title) of the document.
    void SetName(const wxString& name, bool force = false) 
    { 
        if (m_name != name)
            InternalSetName(name, force);        
    }

    /// Change the name making sure we update the navigator even if we have no view
    virtual void ChangeName(const wxString& name, bool force = false);

    /// Returns the type name of the document.
    const wxString& GetTypeName() const { return m_typeName; }

    /// Sets the type name of the document.
    void SetTypeName(const wxString& name) { m_typeName = name; }

    /// Returns the document or project name, as appropriate.
    wxString GetEffectiveName() const;

    /// Help that calls pxProjectManager::GetHTMLIconName
    wxString GetHTMLIconName(const wxString& id) const;

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output.
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_NO_ICON_ID); }

    /// Returns the view associated with the document, or NULL.
    pxView* GetView() const { return m_view; }

    /// Associates the view the document.
    void SetView(pxView* view) { m_view = view; }

    /// Sets the navigator item for this document.
    void SetNavigatorItem(pxNavigatorItem* item) { m_navigatorItem = item; }

    /// Returns the navgator item for this document.
    pxNavigatorItem* GetNavigatorItem() const { return m_navigatorItem; }

    /// Sets the search list control id.
    void SetListItem(long WXUNUSED(id)) { /* m_listItem = id; */ }

    /// Gets the search list control id.
    long GetListItem() const ;

    /// Returns a list of the child documents.
    wxList& GetChildren() { return (wxList&) m_children; }

    /// Sets the parent document.
    void SetParent(pxDocument* parent) { m_parent = parent; }

    /// Returns the parent document.
    pxDocument* GetParent() const { return m_parent; }

    /// Sets the parent id
    void SetParentId(long parentId) { m_parentId = parentId; }

    /// Returns the parent id
    long GetParentId() const { return m_parentId; }

    /// Returns the previous sibling, or NULL.
    pxDocument* FindPreviousSibling() const;

    /// Returns the next sibling, or NULL.
    pxDocument* FindNextSibling() const;

    /// Sets the filename relative to the project folder.
    void SetFilename(const wxString& filename)
    {
        //wxASSERT_MSG( (!wxIsAbsolutePath(filename)), _("Filename should be relative in GetFilename"));
        if (m_filename != filename)
            InternalSetFilename(filename);
    }

    /// Returns the filename relative to the project folder.
    wxString GetFilename() const
    {
        //wxASSERT_MSG( (!wxIsAbsolutePath(m_filename)), _T("Filename should be relative in GetFilename"));
        return m_filename;
    }

    /// Sets the absolute original filename
    void SetOriginalFilename(const wxString& filename)
    {
        m_originalFilename = filename;
    }

    /// Returns the absolute original filename
    wxString GetOriginalFilename() const { return m_originalFilename; }

    /// Returns the full filename, including the project folder.
    wxString GetFullPath() const;

    /// Sets the project for the document.
    void SetProject(pxProject* project) { m_project = project; }

    /// Returns the project for the document.
    pxProject* GetProject() const { return m_project; }

    /// Constuct a string representing the 'path' of this note (i.e. the slash-separated
    /// titles of ancestor notes).
    virtual wxString GetParentPath() const ;

    /// Returns the creation date of the document.
    wxDateTime& GetCreationDate() const { return (wxDateTime&) m_created; }

    /// Sets the creation date of the document.
    void SetCreationDate(const wxDateTime& date) { m_created = date; }

    /// Time last saved (including for auto-save).
    /// This is not saved to file, it's only for the purposes of
    /// optimizing auto-save.
    void SetTimeLastSaved(long t) { m_timeLastSaved = t; }
    long GetTimeLastSaved() const { return m_timeLastSaved; }

    /// Time last modified
    void SetTimeLastModified(long t) { m_timeLastModified = t; }
    long GetTimeLastModified() const { return m_timeLastModified; }

    /// Returns true if this document is locked (no user editing or deletion).
    bool GetLocked() const { return m_locked; }

    /// Sets the locked status for this document (no user editing or deletion).
    void SetLocked(bool locked) { m_locked = locked; }

    /// Sets the id, for file I/O purposes.
    void SetId(long id) { m_id = id; }

    /// Returns the id, for file I/O purposes.
    long GetId() const { return m_id; }

    /// Indicate if this view should try to use file name as title.
    virtual void SetUseFileNameAsTitle(bool filenameAsTitle = true);

    /// Indicate if this view should try to use file name as title, 
    /// override to force a document specific setting
    virtual bool GetUseFileNameAsTitle() const;

    /// Override to schedule other objects for deletion
    virtual void ScheduleForDeletion();

    /// Override to unschedule other objects for deletion
    virtual void UnscheduleForDeletion();

    /// If true (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    bool GetOwnsFile() const { return m_ownsFile; }

    /// If true (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    void SetOwnsFile(bool owns) { m_ownsFile = owns; }

    /// Gets default extension for creating new files, if using files
    const wxString& GetDefaultExtension() const { return m_defaultExtension; }

    /// Sets default extension for creating new files, if using files
    void SetDefaultExtension(const wxString& ext) { m_defaultExtension = ext; }

    /// Get template
    virtual pxDocumentTemplate* GetTemplate() const;

    /// Set template
    void SetTemplate(pxDocumentTemplate* templ) { m_documentTemplate = templ; }

    /// Position and size of undocked document
    const wxRect& GetUndockedRect() const { return m_undockedRect; }
    void SetUndockedRect(const wxRect& rect) { m_undockedRect = rect; }

    /// Window status of undocked document
    int GetUndockedWindowStatus() const { return m_undockedWindowStatus; }
    void SetUndockedWindowStatus(int status) { m_undockedWindowStatus = status; }

private:
    /// Internal version of SetModified(), this version is called by SetModified()
    /// but only when realy needed.
    void InternalSetModified(bool mod);
    /// Internal version of SetFilename(), this version is called by SetFilename()
    /// but only when realy needed.
    void InternalSetFilename(const wxString& filename);
    /// Internal version of SetName(), this version is called by SetName()
    /// but only when realy needed.
    void InternalSetName(const wxString& name, bool force);

protected:

    bool            m_modified;
    bool            m_loaded;
    wxString        m_name;
    wxString        m_typeName;
    wxString        m_iconName; /// The name of the icon as defined in the icon mapping
    wxString        m_statusIconName; /// The name of the status icon as defined in the icon mapping - overrides the main icon
    wxString        m_textColour; // 6-character hex foreground colour
    wxString        m_textBackgroundColour; // 6-character hex background colour
    wxString        m_filename; /// Relative filename of doc (if any)
    wxString        m_originalFilename; /// Absolute filename of source object, to copy
                                        //// data from during a paste operation.
    pxView*         m_view;

    pxNavigatorItem* m_navigatorItem;

    /// Current search list control item associated with this document (or -1 if none).
    /// long            m_listItem;

    /// Children of this node
    wxList          m_children;

    /// Parent
    pxDocument*     m_parent;

    /// Which project does it belong to?
    pxProject*      m_project;

    wxDateTime      m_created;

    /// Time last saved (including for auto-save).
    /// This is not saved to file, it's only for the purposes of
    /// optimizing auto-save.
    long            m_timeLastSaved;

    /// Time last modified.
    /// This is not saved to file, it's only for the purposes of
    /// optimizing auto-save.
    long            m_timeLastModified;

    /// Flags to determine title editability
    int             m_titleMode;

    /// This document's id (used for streaming)
    long            m_id;

    long            m_currentDataId;

    /// Parent id (used for streaming)
    long            m_parentId;

    /// If locked, the user can't delete this document
    bool            m_locked;

    /// If true, the document shouldn't have its own tab.
    //bool            m_transient;

    /// If true (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    bool            m_ownsFile;

    /// If true, the document can be displayed in its own window.
    /// If false, it depends on the first viewable ancestor window.
    bool            m_viewable;

    /// Default extension for creating new files, if using files
    wxString        m_defaultExtension;

    /// Template
    pxDocumentTemplate* m_documentTemplate;

    /// Position and size of undocked document
    wxRect          m_undockedRect;

    /// Undocked window status (minimized, maximized, normal)
    int             m_undockedWindowStatus;

    /// Stores the optional tags for the document
    wxArrayString   m_tags;
};

WX_DEFINE_ARRAY_PTR(pxDocument*, pxDocumentPtrArray);

/*!
 * pxView represents a particular tool, such as Text Notes or Folder.
 * It manages the organisation of and navigation through the documents
 * associated with this tool.
 *
 * Some of the tool document management is performed by pxView, and
 * some must be implemented in derived classes.
 *
 */

#define pxDEACTIVATE_HIDE_WINDOWS   0x01
#define pxDEACTIVATE_FORCE          0x02
#define pxDEACTIVATE_KEEP_DATA      0x04

class pxView: public wxEvtHandler
{
DECLARE_CLASS(pxView)
DECLARE_EVENT_TABLE()
public:
   pxView(const wxString& name = wxEmptyString);
   ~pxView();

// Operations

    /// Activate the view, filling out the navigation controls and content window as required.
    virtual bool Activate() = 0;

    /// Deactivate the view.
    virtual bool Deactivate(int flags);

    /// Called before undisplay document. If this function returns false,
    /// the new document is not displayed.
    virtual bool SaveBeforeUndisplay(pxDocument* WXUNUSED(doc)) { return true; }

    /// Called when a child document is shown.
    virtual void ShowChildDocument(pxDocument* WXUNUSED(childDoc)) {}

    /// Shows the document at the current location
    virtual bool ShowAtLocation(const pxDocumentLocation& location) { return true; }

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pxDocument* WXUNUSED(doc)) { return true; }

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pxDocument* WXUNUSED(doc)) { return true; }

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pxContainerWindow* container) = 0;

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pxContainerWindow* container) = 0;

    /// Show or hide the windows
    virtual bool ShowWindows(bool show);

    /// Called after selection of the document
    virtual void PostDocumentSelection() {}

    /// Set the focus to the main content window
    virtual bool SetFocus() = 0;

    /// Finish any editing so that it's safe to change the underlying data
    virtual bool FinishEditing() = 0;

    /// Shows the tag menu
    virtual bool ShowTagMenu();

    /// Refreshes the tags from the document
    virtual bool DisplayTags(bool refresh = true);

    /// Called when a tag is added, e.g. from tag strip
    virtual bool OnAddTag(const wxString& tag);

    /// Called when a tag is removed, e.g. from tag strip
    virtual bool OnRemoveTag(const wxString& tag);

    /// Called when tags are set, e.g. from tag edit dialog
    virtual bool OnSetTags(const wxArrayString& tags);

    /// Called when tags are cleared
    virtual bool OnClearTags();

    /// Refreshes the frame title.
    virtual void RefreshTitle();

    //// Called when the header needs refreshing, e.g. if the title changed.
    virtual void RefreshHeader();

    /// Gets the header window
    virtual pxHeaderWindow* GetHeaderWindow();

    /// Set the header text possibly in a view-specific way
    virtual void SetHeaderText(pxHeaderWindow* window);

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance() ;

    /// Overridden by the folder to refresh its display and/or thumbnails.
    /// If full is false, the full update will be done in idle time, depending
    /// on implementation.
    virtual void UpdateDisplay(bool WXUNUSED(full) = true) {}

    /// Start editing the title
    virtual void EditTitle();

    /// Stop editing the title
    virtual void EndEditTitle();

    /// Called after the Activate, after the container has been sized initially
    virtual void OnInitialSize() {}

    /// Called when SetModified is called on the document and there is a corresponding view
    virtual void OnModify(bool WXUNUSED(mod)) {}

    /// Dock or undock the view
    virtual bool Dock();
    virtual bool Undock();

    /// Called before the view is docked, to allow
    /// closing of windows that are parented on the
    /// undocked frame. Cancels the dock if it returns false.
    virtual bool BeforeDock() { return true; }

    /// Called after the view is docked.
    virtual bool AfterDock() { return true; }

    /// Called before the view is undocked, to allow
    /// closing of windows that are parented on the
    /// main frame. Cancels the undock if it returns false;
    virtual bool BeforeUndock() { return true; }

    /// Called after the view is undocked.
    virtual bool AfterUndock() { return true; }

    /// Can this be undocked?
    virtual bool CanUndock() { return true; }

    /// Can this view import files?
    virtual bool CanImport() const { return false; }

    /// Import, prompting for a file to import. This is a view operation rather than a document
    /// operation, since it involves UI.
    virtual bool Import(wxWindow* WXUNUSED(parent)) { return false; }

    /// Show the properties for this view/document.
    virtual bool ShowProperties(wxWindow* WXUNUSED(window)) { return false; }

    /// Called before closing a tab manually, which will probably destroy windows.
    /// If it returns false, the tab close is vetoed.
    virtual bool OnCloseContainer() { return true; }

    /// Called when closing all tabs to decide whether this also should be
    /// closed automatically.
    virtual bool CanCloseAutomatically() { return true; }

    /// Enable the control
    void OnUpdateEnable(wxUpdateUIEvent& event) { event.Enable(true); }

    /// Disable the control
    void OnUpdateDisable(wxUpdateUIEvent& event) { event.Enable(false); }

    /// React to tag menu event
    void OnShowTagMenu(wxCommandEvent& event);
    void OnUpdateShowTagMenu(wxUpdateUIEvent& event);

    /// Clicked on a tag in the menu
    void OnTagMenuCommand(wxCommandEvent& event);

    /// Clicked on the tag clear command
    void OnTagClear(wxCommandEvent& event);

    /// Clicked on the tag edit command
    void OnTagEdit(wxCommandEvent& event);

// Accessors
    /// Set/Get the view's window
    void SetWindow(wxWindow* win) { m_window = win; }
    wxWindow* GetWindow() const { return m_window; }

    /// Set/Get the view's toolbar
    void SetToolbar(pxCONTAINERTOOLBARCLASS* toolbar) { m_toolBar = toolbar; }
    pxCONTAINERTOOLBARCLASS* GetToolbar() const { return m_toolBar; }

    /// Set/Get the view's container window
    void SetContainerWindow(pxContainerWindow* win) { m_containerWindow = win; }
    pxContainerWindow* GetContainerWindow() const { return m_containerWindow; }

    /// Get the multidocument container window
    pxMultiDocumentContainerWindow* GetMultiDocumentContainerWindow() ;

    /// Get the pxContainerTabWindow
    pxContainerTabWindow* GetContainerTabWindow() const;

    /// Is the tab sticky?
    bool IsSticky() const;

    /// Set the tab as sticky
    void SetSticky(bool b);

    /// The name of the tool (suitable for displaying to the user)
    virtual wxString GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    pxDocument* GetDocument() const { return m_document; }
    void SetDocument(pxDocument* doc) { m_document = doc; }

    bool GetDocked() const { return m_docked; }
    void SetDocked(bool docked) { m_docked = docked; }

    pxFrame* GetUndockedFrame() const { return m_undockedFrame; }
    void SetUndockedFrame(pxFrame* frame) { m_undockedFrame = frame; }

    // Get the undocked or main frame associated with the view.
    wxFrame* GetFrame() const ;

    // Get list all views
    static wxList& GetViews() { return sm_views; }

protected:
    wxString            m_name;
    pxDocument*         m_document;
    wxWindow*           m_window; /// main content window
    pxCONTAINERTOOLBARCLASS* m_toolBar; /// content-specific toolbar
    pxContainerWindow*  m_containerWindow; /// Container window for this view
    bool                m_docked;
    pxFrame*            m_undockedFrame; /// Frame used to display view if undocked
    static wxList       sm_views;
};

/**
    @class pxStorageContext

    A class specifying where/how to store obejcts, for example
    a particular database table.

  **/

enum pxStorageContextType { pxStorageContextLoad, pxStorageContextSave, pxStorageContextAutoSave };

class pxStorageContext: public wxObject
{
public:
    pxStorageContext(pxProject* project = NULL, const wxString& location = wxEmptyString) { m_project = project; m_location = location; }
    pxStorageContext(const pxStorageContext& context) { Copy(context); }

    void Copy(const pxStorageContext& context) { m_project = context.m_project; m_location = context.m_location; }
    pxStorageContext* Clone() { return new pxStorageContext(*this); }

    /// Set location, e.g. table or folder depending on storage method
    void SetLocation(const wxString& location) { m_location = location; }

    /// Get location, e.g. table or folder depending on storage method
    const wxString& GetLocation() const { return m_location; }

    /// Set project
    void SetProject(pxProject* project) { m_project = project; }

    /// Get project
    pxProject* GetProject() const { return m_project; }

    bool IsOK() const { return !m_location.IsEmpty(); }

protected:

    pxProject*  m_project;
    wxString    m_location; // e.g. table or folder
};

/**
    @class pxCustomObject

    An abstract class for specifying custom objects that can be
    stored using the current project storage method.

  **/

class pxCustomObject: public wxObject
{
    DECLARE_CLASS(pxCustomObject)
public:
    pxCustomObject(pxDocument* parentDoc) { m_parentDoc = parentDoc; }

    virtual bool Load(const pxStorageContext& context);
    virtual bool Save(const pxStorageContext& context);
    virtual bool Delete(const pxStorageContext& context);
    virtual bool Exists(const pxStorageContext& context);

    /// Called as a side-effect of Save
    virtual bool SaveStream(wxOutputStream& stream) = 0;

    /// Called as a side-effect of Load
    virtual bool LoadStream(wxInputStream& stream) = 0;

    /// Get the Id value
    virtual wxString GetId() const = 0;

    /// Get the DataType value
    virtual wxString GetDataType() const = 0;

    /// Get the Title value
    virtual wxString GetTitle() const = 0;

    /// Set modified
    virtual void SetModified(bool mod) = 0;

    /// Get modified
    virtual bool GetModified() const = 0;

    /// Set loaded
    virtual void SetLoaded(bool loaded) = 0;

    /// Get modified
    virtual bool GetLoaded() const = 0;

    /// Get parent document
    pxDocument* GetParentDocument() const { return m_parentDoc; }

    /// Set parent document
    void SetParentDocument(pxDocument* doc) { m_parentDoc = doc; }

    /// Get the children of a document
    static bool GetChildren(pxDocument* doc, wxArrayString& ids);

protected:
    pxDocument* m_parentDoc;
};

/**
    @class pxDocumentLoader

    A helper class to unload documents if necessary after some work on them,
    but not unloading if the user has chosen to keep all documents in memory
    or if the document is currently being viewed.
    
  */
    
class pxDocumentLoader
{
public:
    pxDocumentLoader(pxDocument* doc, bool persist = true);
    ~pxDocumentLoader();
    
    void SetDocument(pxDocument* doc) { m_doc = doc; }
    pxDocument* GetDocument() const { return m_doc; }

    /// Will this document be unloaded in the destructor?
    bool ShouldUnload() const;
    
    pxDocument* m_doc;
    bool        m_wasLoaded;
    bool        m_persist; // don't unload
};

/**
    @class pxKeepDocumentsInMemory

    A helper class to ensure documents are not unloaded during the lifetime of the
    object.
    
  */
    
class pxKeepDocumentsInMemory
{
public:
    /// If unloadAfter is true, only unload documents if we allow documents to be unloaded globally.
    pxKeepDocumentsInMemory(bool unloadAfter = true);
    ~pxKeepDocumentsInMemory();

    void UnloadAll();
    void UnloadAll(pxDocument* doc);
    
    static bool sm_oldKeepSetting;
    static int sm_usageCount;
    static bool sm_unloadAfter;
};

/**
    @class pxCompression

    A helper class to forbid compression to be used in case we are storing multiple
    objects in a file (compression can only be used once per file).
    
  */
    
class pxCompression
{
public:
    enum { Mode_DontCare, Mode_DontUse, Mode_Use };

    /// If unloadAfter is true, only unload documents if we allow documents to be unloaded globally.
    pxCompression(int compressionMode = Mode_DontUse);
    ~pxCompression();

    static bool DontUse() { return (sm_usageCount > 0 && sm_mode == Mode_DontUse); }
    static bool DoUse() { return (sm_usageCount > 0 && sm_mode == Mode_Use); }
    static bool DontCare() { return ((sm_usageCount == 0) || (sm_usageCount > 0 && sm_mode == Mode_DontCare)); }

    static int sm_usageCount;
    static int sm_mode;
};

/**
    @class pxTitleChangeCommand

    Implements a command to change the title of a document.
*/

class pxTitleChangeCommand: public wxCommand
{
public:
    pxTitleChangeCommand(const wxString& name, const wxString& title, pxDocument* doc);

    /**
        Performs the command.
    */
    virtual bool Do();

    /**
        Undoes the command.
    */
    virtual bool Undo();

    //const wxString& GetDocumentTitle() const { return m_documentTitle; }
    //void SetDocumentTitle(const wxString& title) { m_documentTitle = title; }

protected:

    wxString    m_documentTitle;
    pxDocument* m_document;
};

// Stores the location to identify a start or end point in navigating between points
class pxDocumentLocation
{
public:
    pxDocumentLocation() { Init(); }
    pxDocumentLocation(const pxDocumentLocation& location) { Copy(location); }

    void Init();
    void Copy(const pxDocumentLocation& location);
    void operator=(const pxDocumentLocation& location) { Copy(location); }
    bool operator==(const pxDocumentLocation& location) const;

    bool IsValid() const { return m_docId != -1; }

    long                    m_docId;
    long                    m_objectId; // Object number within a document
    wxString                m_address; // E.g. container within an object
    long                    m_position; // Position within a container
    wxString                m_bookmark; // Optional bookmark
    wxString                m_name; // Identifying text such as chapter
};

#endif
    // _PM_PMDOCVIEW_H_
