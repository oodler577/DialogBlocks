/////////////////////////////////////////////////////////////////////////////
// Name:        pmdocview.h
// Purpose:     Document and view classes management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmdocview.h,v 1.8 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMDOCVIEW_H_
#define _PM_PMDOCVIEW_H_

#include "wx/treectrl.h"
#include "wx/imaglist.h"
#include "wx/datetime.h"
#include "wx/variant.h"
#include "wx/dynarray.h"

#include "guide/pmsymbols.h"
#include "uiutils/besttoolbar.h"

WX_DECLARE_OBJARRAY(wxVariant, pmVariantArray);

class WXDLLEXPORT wxOutputStream;
class WXDLLEXPORT wxTextOutputStream;
class WXDLLEXPORT wxDataOutputStream;

class pmView;
class pmNodeDocument;
class pmTreeCtrl;
class pmContainerWindow;
class pmMultiDocumentContainerWindow;
class pmFrame;
class pmProject;

/// Types of pasting
typedef enum
{
    pmPASTE_BEFORE,
    pmPASTE_AFTER,
    pmPASTE_AS_CHILD,
    pmPASTE_DONT_CARE
} pmPasteType;

/// Flags for searching
#define pmSEARCH_CASE_INSENS    1
#define pmSEARCH_TITLE          2
#define pmSEARCH_CONTENT        4
#define pmSEARCH_WHOLE_WORD     8
#define pmSEARCH_TITLE_ONLY    16

/// Flags for deleting documents
#define pmDELETE_DOC_FORCE      1
#define pmDELETE_DOC_REMOVE_FILE 2

/// Flags for title mode
#define pmTITLE_MODE_NONE       0
#define pmTITLE_MODE_READONLY   1

/*!
 * pmDocument is a document associated with a particular node.
 * Any pmDocument may have children.
 */

class pmDocument: public wxObject
{
DECLARE_CLASS(pmDocument)

public:
    /// Constructor.
    pmDocument(const wxString& name = wxEmptyString);

    /// Destructor
    ~pmDocument();

// Operations

    /// Initialize a new document
    virtual bool CreateNewDocument() { return TRUE; }

    /// Remove from disk.
    virtual bool RemoveFile() { return TRUE; }

    /// Delete a document (but not file on disk unless pmDELETE_DOC_REMOVE_FILE is set).
    virtual bool DeleteDocument(int flags = pmDELETE_DOC_FORCE);

    /// Save document to file, if necessary.
    virtual bool Save() { return TRUE; };

    /// Save to new folder. The project has a new folder
    /// at this point.
    virtual bool SaveAs(const wxString& oldFolder, const wxString& newFolder);

    /// Load document from file, if necessary.
    virtual bool Load() { return TRUE; };

    /// Clone the document (optional).
    virtual pmDocument* Clone() { return NULL; }

    /// Clone the whole hierarchy
    virtual pmDocument* DeepClone() ;

    /// Copy the information in the document.
    /// Can be called by other Copy implementations.
    void CopyObject(const pmDocument& doc) ;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    virtual bool EnumerateAttributes(pmVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    /// It can be useful to store attributes associated with
    /// a document in the index file, so the document file itself
    /// can remain a text file (for example).
    /// If you don't recognise the attribute, pass it to the base function.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Write a document to HTML.
    virtual bool WriteHTMLFile(const wxString& filename);

    /// Search a document, returning an integer >=0 if the string was found.
    /// Eventually the return value, and searchFrom, will be used to allow
    /// the UI to pinpoint where the string is in the document.
    /// Note that the document cannot rely on it having a view at this point.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags) { return -1; };

    /// Create the menu that appears when the user right-clicks on the project tree.
    /// The default menu is fairly generic. This is called from pmDocumentTemplate
    /// to give flexibility in where we override it.
    virtual wxMenu* CreateMenu() ;

    /// Returns TRUE if this document can be cut.
    virtual bool CanCut() ;

    /// Returns TRUE if this document can be copied.
    virtual bool CanCopy() ;

    /// Returns TRUE if this document can be deleted.
    virtual bool CanDelete() ;

    /// Returns TRUE if this document can be pasted
    /// as a child of parent, and in front of insertAt (or appended to the
    /// end of parent's children if insertAt is NULL).
    virtual bool CanPaste(pmDocument* parent, pmDocument* insertAt) ;

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* WXUNUSED(childDoc)) { return IsFolder() ? pmPASTE_AS_CHILD : pmPASTE_BEFORE; }

    /// Returns TRUE if the cut operation succeeded.
    virtual bool Cut() ;

    /// Returns TRUE if the copy to clipboard operation succeeded.
    virtual bool Copy() ;

    /// Returns TRUE if the deletion operation succeeded
    virtual bool Delete() ;

    /// Returns TRUE if the paste operation succeeded.
    virtual bool Paste(pmDocument* parent, pmDocument* insertAt) ;

    /// Can we provide preview HTML code? Mostly useful
    /// for image documents.
    virtual bool ProvidesPreview() const { return FALSE; }

    /// Provide preview HTML code (to be inserted inside
    /// e.g. a table)
    virtual wxString GetPreviewHTML(const wxString& WXUNUSED(anchor)) { return wxEmptyString; }

// Helpers (mostly internal use)

    /// Make sure this document is not being displayed.
    void HideDocument();

    /// Link this document to the parent. Normally this just
    /// calls AddChild, but there may be other linking
    /// behaviour specific to documents, in which case the
    /// function should be overridden and the base function called.
    virtual bool Link(pmDocument* parent, pmDocument* insertAt = NULL);

    /// Unlink this document from its parent. Normally this just
    /// calls RemoveChild, but there may be other unlinking
    /// behaviour specific to documents, in which case the
    /// function should be overridden and the base function called.
    virtual bool Unlink();

    /// Detach a document and its children from any view and any particular project
    /// (e.g. during a cut operation)
    virtual bool Detach();

    /// Recursive helper function for Detach().
    virtual bool DoDetach();

    /// Attach a document and its children
    /// (e.g. during a paste operation).
    virtual bool Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags = 0);

    /// Recursive helper function for Attach().
    virtual bool DoAttach(pmProject* project, int flags = 0);

    /// Remove all disk file for this document and its children.
    /// Actually we add the filenames to the original project's delete list,
    /// since we don't wish to delete the files if we fail to save the project.
    void PurgeFiles(pmProject* project);

    /// Update the tree icon and title.
    void UpdateTreeItem();

    /// Try to copy the original file to the current file,
    /// during a paste operation.
    virtual bool CopyOriginalFile();

// Child operations

    /// Adds a child.
    virtual void AddChild(pmDocument* doc, pmDocument* insertAt = NULL);

    /// Removes a child.
    virtual void RemoveChild(pmDocument* doc) { m_children.DeleteObject(doc); doc->SetParent((pmDocument*) NULL); }

    /// Is this document descendant of doc?
    virtual bool IsDescendant(pmDocument* doc) const;

    /// Returns the first ancestor document that is independently viewable
    virtual const pmDocument* GetViewableDocument() const;
    virtual pmDocument* GetViewableDocument();

    /// Deletes all children.
    virtual void DeleteChildren(int flags = pmDELETE_DOC_FORCE);

    /// Creates a suitable view object for this document.
    virtual pmView* CreateViewObject() const;

    /// Generates HTML header for this document.
    virtual bool GenerateHTMLHeader(wxTextOutputStream& stream);

    /// Generates HTML footer for this document.
    virtual bool GenerateHTMLFooter(wxTextOutputStream& stream);

    /// Generates the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    /// If localFile is TRUE, we can link any embedded images to the actual file in
    /// the project.
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE) = 0;

    /// Sort children by name
    virtual bool SortChildren();

// Accessors
    /// Indicate that this document has been modified (or reset the flag).
    inline void SetModified(bool mod) 
    { 
        if (m_modified != mod)
            InternalSetModified(mod);
    }

    /// Returns TRUE if the document has been modified.
    inline bool IsModified() const { return m_modified; }

    /// Is the document currently loaded?
    inline void SetLoaded(bool loaded) { m_loaded = loaded; }

    /// Is the document currently loaded?
    inline bool IsLoaded() const { return m_loaded; }

    /// Is this child displayed?
    virtual bool IsDisplayed();

    /// Is this document visually a folder?
    /// (all documents can contain children, but
    /// some documents are ostensibly more folder-like)
    virtual bool IsFolder() { return FALSE; }

    /// Is this document transient? A transient document
    /// should not be displayed in a view tab.
    virtual bool IsTransient() const { return m_transient; }

    /// Set to be transient.
    virtual void SetTransient(bool transient) { m_transient = transient; }

    /// Is it viewable in its own window, or is it dependent on its first
    /// viewable ancestor document?
    virtual void SetViewable(bool viewable) { m_viewable = viewable; }

    /// Is it viewable in its own window, or is it dependent on its first
    /// viewable ancestor document?
    virtual bool IsViewable() const { return m_viewable ; }

    /// Mode for title behaviour. Especially pmTITLE_MODE_READONLY
    virtual void SetTitleMode(int flags) { m_titleMode = flags; }
    virtual int GetTitleMode() const { return m_titleMode; }

    /// Gets the icon name for the document. The icon name will be found in the
    /// icon mapping, to find the index of a particular icon to use in the tree controls.
    /// See pmProjectManager::AddIcon.
    virtual wxString GetIconName() const { return m_iconName; }

    /// Sets the icon name for the document.
    void SetIconName(const wxString& name) { m_iconName = name; }

    /// Returns the name (title) of the document.
    inline const wxString& GetName() const { return m_name; }

    /// Set the name (title) of the document.
    inline void SetName(const wxString& name, bool force = FALSE) 
    { 
        if (m_name != name)
            InternalSetName(name, force);        
    }

    /// Returns the type name of the document.
    inline const wxString& GetTypeName() const { return m_typeName; }

    /// Sets the type name of the document.
    inline void SetTypeName(const wxString& name) { m_typeName = name; }

    /// Returns the document or project name, as appropriate.
    wxString GetEffectiveName() const;

    /// Help that calls pmProjectManager::GetHTMLIconName
    wxString GetHTMLIconName(const wxString& id) const;

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output.
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_NO_ICON_ID); }

    /// Returns the view associated with the document, or NULL.
    inline pmView* GetView() const { return m_view; }

    /// Associates the view the document.
    inline void SetView(pmView* view) { m_view = view; }

    /// Sets the tree id for this document.
    inline void SetTreeItem(wxTreeItemId id) { m_treeItem = id; }

    /// Returns the tree id for this document.
    inline wxTreeItemId GetTreeItem() const { return m_treeItem; }

    /// Sets the search list control id.
    void SetListItem(long id) { /* m_listItem = id; */ }

    /// Gets the search list control id.
    long GetListItem() const ;

    /// Returns a list of the child documents.
    inline wxList& GetChildren() { return (wxList&) m_children; }

    /// Sets the parent document.
    inline void SetParent(pmDocument* parent) { m_parent = parent; }

    /// Returns the parent document.
    inline pmDocument* GetParent() const { return m_parent; }

    /// Sets the parent id
    inline void SetParentId(long parentId) { m_parentId = parentId; }

    /// Returns the parent id
    inline long GetParentId() const { return m_parentId; }

    /// Returns the previous sibling, or NULL.
    pmDocument* FindPreviousSibling() const;

    /// Returns the next sibling, or NULL.
    pmDocument* FindNextSibling() const;

    /// Sets the filename relative to the project folder.
    inline void SetFilename(const wxString& filename)
    {
        //wxASSERT_MSG( (!wxIsAbsolutePath(filename)), _("Filename should be relative in GetFilename"));
        if (m_filename != filename)
            InternalSetFilename(filename);
    }

    /// Returns the filename relative to the project folder.
    inline wxString GetFilename() const
    {
        //wxASSERT_MSG( (!wxIsAbsolutePath(m_filename)), _T("Filename should be relative in GetFilename"));
        return m_filename;
    }

    /// Sets the absolute original filename
    inline void SetOriginalFilename(const wxString& filename)
    {
        m_originalFilename = filename;
    }

    /// Returns the absolute original filename
    inline wxString GetOriginalFilename() const { return m_originalFilename; }

    /// Returns the full filename, including the project folder.
    wxString GetFullPath() const;

    /// Sets the project for the document.
    inline void SetProject(pmProject* project) { m_project = project; }

    /// Returns the project for the document.
    inline pmProject* GetProject() const { return m_project; }

    /// Constuct a string representing the 'path' of this note (i.e. the slash-separated
    /// titles of ancestor notes).
    virtual wxString GetParentPath() const ;

    /// Returns the creation date of the document.
    inline wxDateTime& GetCreationDate() const { return (wxDateTime&) m_created; }

    /// Sets the creation date of the document.
    inline void SetCreationDate(const wxDateTime& date) { m_created = date; }

    /// Returns TRUE if this document is locked (no user editing or deletion).
    inline bool GetLocked() const { return m_locked; }

    /// Sets the locked status for this document (no user editing or deletion).
    inline void SetLocked(bool locked) { m_locked = locked; }

    /// Sets the id, for file I/O purposes.
    void SetId(long id) { m_id = id; }

    /// Returns the id, for file I/O purposes.
    long GetId() const { return m_id; }

    /// Indicate if this view should try to use file name as title.
    virtual void SetUseFileNameAsTitle(bool filenameAsTitle = TRUE);

    /// Indicate if this view should try to use file name as title, 
    /// override to force a document specific setting
    virtual bool GetUseFileNameAsTitle() const;

    /// If TRUE (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    bool GetOwnsFile() const { return m_ownsFile; }

    /// If TRUE (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    void SetOwnsFile(bool owns) { m_ownsFile = owns; }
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
    wxString        m_filename; /// Relative filename of doc (if any)
    wxString        m_originalFilename; /// Absolute filename of source object, to copy
                                        //// data from during a paste operation.
    pmView*         m_view;

    /// Current tree item associated with this document (or -1 if none).
    wxTreeItemId    m_treeItem;

    /// Current search list control item associated with this document (or -1 if none).
    /// long            m_listItem;

    /// Children of this node
    wxList          m_children;

    /// Parent
    pmDocument*     m_parent;

    /// Which project does it belong to?
    pmProject*      m_project;

    wxDateTime      m_created;

    /// Flags to determine title editability
    int             m_titleMode;

    /// This document's id (used for streaming)
    long            m_id;

    /// Parent id (used for streaming)
    long            m_parentId;

    /// If locked, the user can't delete this document
    bool            m_locked;

    /// If TRUE, the document shouldn't have its own tab.
    bool            m_transient;

    /// If TRUE (default), the document 'owns' the file
    /// and schedules the file for deletion when RemoveFile is called.
    bool            m_ownsFile;

    /// If TRUE, the document can be displayed in its own window.
    /// If FALSE, it depends on the first viewable ancestor window.
    bool            m_viewable;

    /// If TRUE, will use the filename as the title.
//    bool            m_useFileNameAsTitle;
};

/*!
 * pmView represents a particular tool, such as Text Notes or Folder.
 * It manages the organisation of and navigation through the documents
 * associated with this tool.
 *
 * Some of the tool document management is performed by pmView, and
 * some must be implemented in derived classes.
 *
 */

class pmView: public wxEvtHandler
{
DECLARE_CLASS(pmView)
public:
   pmView(const wxString& name = wxEmptyString);
   ~pmView();

// Operations

    /// Activate the view, filling out the navigation controls and content window as required.
    virtual bool Activate() = 0;

    /// Deactivate the view.
    virtual bool Deactivate(bool hideWindows) = 0;

    /// Called before undisplay document. If this function returns false,
    /// the new document is not displayed.
    virtual bool SaveBeforeUndisplay(pmDocument* WXUNUSED(doc)) { return true; }

    /// Called when a child document is shown.
    virtual void ShowChildDocument(pmDocument* childDoc) {}

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc) { return TRUE; }

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc) { return TRUE; }

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container) = 0;

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container) = 0;

    /// Set the focus to the main content window
    virtual bool SetFocus() = 0;

    /// Called by e.g. the title edit control when editing is done.
    /// This function changes the title in the document, view, and tree control.
    virtual bool OnChangeTitle(const wxString& title);

    /// Refreshes the frame title.
    virtual void RefreshTitle();

    //// Called when the header needs refreshing, e.g. if the title changed.
    virtual void RefreshHeader();

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance() ;

    /// Start editing the title
    virtual void EditTitle();

    /// Stop editing the title
    virtual void EndEditTitle();

    /// Dock or undock the view
    virtual bool Dock();
    virtual bool Undock();

    /// Can this view import files?
    virtual bool CanImport() const { return FALSE; }

    /// Import, prompting for a file to import. This is a view operation rather than a document
    /// operation, since it involves UI.
    virtual bool Import(wxWindow* parent) { return FALSE; }

    /// Show the properties for this view/document.
    virtual bool ShowProperties(wxWindow* WXUNUSED(window)) { return FALSE; }

    /// Can we show properties for this view/document?
    virtual bool CanShowProperties() const { return FALSE; }

// Accessors
    /// Set/Get the view's window
    inline void SetWindow(wxWindow* win) { m_window = win; }
    inline wxWindow* GetWindow() const { return m_window; }

    /// Set/Get the view's toolbar
    inline void SetToolbar(wxBestToolBar* toolbar) { m_toolBar = toolbar; }
    inline wxBestToolBar* GetToolbar() const { return m_toolBar; }

    /// Set/Get the view's container window
    inline void SetContainerWindow(pmContainerWindow* win) { m_containerWindow = win; }
    inline pmContainerWindow* GetContainerWindow() const { return m_containerWindow; }

    pmMultiDocumentContainerWindow* GetMultiDocumentContainerWindow() ;

    /// The name of the tool (suitable for displaying to the user)
    inline wxString GetName() const { return m_name; }
    inline void SetName(const wxString& name) { m_name = name; }

    inline pmDocument* GetDocument() const { return m_document; }
    inline void SetDocument(pmDocument* doc) { m_document = doc; }

    inline bool GetDocked() const { return m_docked; }
    inline void SetDocked(bool docked) { m_docked = docked; }

    inline pmFrame* GetUndockedFrame() const { return m_undockedFrame; }
    inline void SetUndockedFrame(pmFrame* frame) { m_undockedFrame = frame; }

    // Get the undocked or main frame associated with the view.
    wxFrame* GetFrame() const ;

    // Get list all views
    static wxList& GetViews() { return sm_views; }

protected:
    wxString            m_name;
    pmDocument*         m_document;
    wxWindow*           m_window; /// main content window
    wxBestToolBar*      m_toolBar; /// content-specific toolbar
    pmContainerWindow*  m_containerWindow; /// Container window for this view
    bool                m_docked;
    pmFrame*            m_undockedFrame; /// Frame used to display view if undocked
    static wxList       sm_views;
};

#if 0

/*!
 * A plain node without any content, just a title.
 */

class pmNodeDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmNodeDocument)

public:
    pmNodeDocument(const wxString& name = wxEmptyString);
    ~pmNodeDocument() {};

    virtual pmDocument* Clone()
    {
        pmNodeDocument* doc = new pmNodeDocument(GetName());
        doc->CopyObject(*this);
        return doc;
    }

    /// There is no separate view for a node.
    pmView* CreateViewObject() const { return (pmView*) NULL; }

    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE) { return FALSE; };
};
#endif

int pmCompareVariants(wxVariant** item1, wxVariant** item2);

#endif
    // _PM_PMDOCVIEW_H_
