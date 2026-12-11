/////////////////////////////////////////////////////////////////////////////
// Name:        pxproject.h
// Purpose:     UI framework project classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxproject.h,v 1.3 2007/11/15 06:53:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMPROJECT_H_
#define _PM_PMPROJECT_H_

#include "wx/dynarray.h"

#include "pixie/pxsymbols.h"
#include "pixie/pxdocview.h"
#include "pixie/pxutils.h"
#include "wx/cmdproc.h"

#include "uiutils/tags.h"
#include "fileutils/filelockinfo.h"

class WXDLLEXPORT wxDataOutputStream;
class WXDLLEXPORT wxDataInputStream;
class WXDLLEXPORT wxFileOutputStream;
class WXDLLEXPORT wxConfigBase;
class WXDLLEXPORT wxTextOutputStreamEx;

class pxProjectManager;
class pxProjectTemplate;
class pxProjectStorage;
class pxProjectStorageHandler;

class WXDLLIMPEXP_XML wxXmlNode;

// File type
#define pxPROJECT_TYPE_BINARY           0x01
#define pxPROJECT_TYPE_XML              0x02
#define pxPROJECT_TYPE_NOFILE           0x04
#define pxPROJECT_TYPE_UNRECOGNISED     0x00

// File implementation
#define pxPROJECT_IMPLEMENTATION_UNKNOWN    0x00
#define pxPROJECT_IMPLEMENTATION_XML_OLD    0x01
#define pxPROJECT_IMPLEMENTATION_XML_NEW    0x02

/*!
 * Store client data for each project
 */

class pxProjectClientData: public wxObject
{
public:
    pxProjectClientData(wxObject* data, wxClassInfo* clientClass)
    { m_clientData = data; m_clientClass = clientClass; }
    ~pxProjectClientData() { delete m_clientData; }

    wxObject* GetClientData() const { return m_clientData; }
    void SetClientData(wxObject* clientData) { m_clientData = clientData; }

    wxClassInfo* GetClientClass() const { return m_clientClass; }

private:
    wxObject*       m_clientData;
    wxClassInfo*    m_clientClass;
};

/*!
 * A store for all a project's client data
 */

class pxView;
class pxDocument;
class pxProjectClientDataStore: public wxObject
{
public:
    pxProjectClientDataStore() {}
    ~pxProjectClientDataStore() { Clear(); }

    /// Clear all the data
    void Clear();

    /// Get the data for the class info, if any
    wxObject* GetClientData(wxClassInfo* info) const;

    /// Get the data for the class info, if any
    pxProjectClientData* GetClientDataInternal(wxClassInfo* info) const;

    /// Set the data for the class info
    void SetClientData(wxClassInfo* info, wxObject* clientData) ;

    /// Destroy the data for the class info
    void DestroyClientData(wxClassInfo* info);

private:
    wxList  m_projectClientData;
};

/*!
 * pxProject defines data and behaviour for a single project
 * (there can be several active in a session)
 */

class pxProject: public wxObject
{
DECLARE_DYNAMIC_CLASS(pxProject)
public:
    enum pxProjectFailureReason {
        pxProjectFailure_Unknown,
        pxProjectFailure_Cancelled,
        pxProjectFailure_UnknownDocumentType,
        pxProjectFailure_BadMetaData
    };

    /// Constructor. If addToManager is true, the
    /// project will be added to the manager's list.
    /// If you're just temporarily loading a project
    /// to preview it, you don't want to do that.
    pxProject(/* bool addToManager = true */);
    ~pxProject();

    /// Post-creation initialisation
    virtual void InitProject();

// Operations

    virtual void AddView(pxView* view);
    virtual void RemoveView(pxView* view);

    /// Delete all documents
    virtual void ClearAllDocuments();

    /// Delete all project data
    virtual void ClearAllData();

    /// Delete all tool views for this project
    virtual void ClearAllViews();

    //virtual bool SaveIndex(const wxString& filename);

    // DoSaveIndex doesn't have any GUI elements and simply
    // writes to the given file without changing modified status,
    // so it can be used by e.g. auto-save
    //virtual bool DoSaveIndex(const wxString& filename, bool suppressHandlers = false, bool forceNoBackup = false);

    /// Binary alternatives
    virtual bool SaveIndex(wxOutputStream& stream, wxDataOutputStream& dataStream) ;
    virtual bool SaveIndex(pxDocument* doc, wxOutputStream& stream, wxDataOutputStream& dataStream) ;

    virtual bool OpenIndex(const wxString& filename, pxProjectFailureReason& failureReason);

    /// XML functions, not using config
    virtual bool ReadIndexXML(wxInputStream& stream);
    virtual bool SaveIndexXML(wxOutputStream& stream);

    /// Compact the project
    virtual bool Compact(wxULongLong& beforeSize, wxULongLong& afterSize);

    bool WriteXMLProjectAttributes(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, int level);
    bool WriteXMLDocuments(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, pxDocument* doc, int level);
    bool WriteXMLAttribute(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, const wxVariant& variant, int level);
    bool ReadXMLProjectAttributes(wxXmlNode* node);
    bool ReadXMLDocuments(wxXmlNode* node, pxDocument* parent, bool isData);
    bool ReadXMLAttribute(wxXmlNode* node, wxVariant& variant);

    bool HasParam(wxXmlNode* node, const wxString& param);
    wxXmlNode *GetParamNode(wxXmlNode* node, const wxString& param);
    wxString GetNodeContent(wxXmlNode *node);
    wxString GetParamValue(wxXmlNode *node, const wxString& param);
    wxString GetText(wxXmlNode *node, const wxString& param = wxEmptyString, bool translate = false);

    /// Binary alternatives
    virtual bool ReadIndexBinary(wxInputStream& stream) ;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    virtual bool EnumerateAttributes(pxVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Save only if modifed. If prompt is true, ask user first.
    virtual bool SaveModified(bool prompt = true);

    /// Save the project file.
    virtual bool Save(int flags = pxSAVE_NORMAL);

    /// Save the project file as a new file.
    virtual bool SaveAs();

    /// Do we save project data (in addition to project attributes)?
    virtual bool CanSaveProjectData() const { return false; }

    /// Save optional project data (in addition to project attributes)
    virtual bool SaveProjectData(wxOutputStream& WXUNUSED(stream)) { return false; }

    /// Load optional project data (in addition to project attributes)
    virtual bool LoadProjectData(wxInputStream& WXUNUSED(stream)) { return false; }

    /// Do we save project memo data? This is an optional small amount of info for
    /// recording e.g. the last document open, window placement, etc.
    virtual bool CanSaveMemoData() const { return false; }

    /// Does the memo data need saving?
    virtual bool MemoDataChanged() const { return false; }

    /// Save optional project memo data. This is an optional small amount of info for
    /// recording e.g. the last document open, window placement, etc.
    virtual bool SaveMemoData(wxOutputStream& WXUNUSED(stream)) { return false; }

    /// Load optional memo data. This is an optional small amount of info for
    /// recording e.g. the last document open, window placement, etc.
    virtual bool LoadMemoData(wxInputStream& WXUNUSED(stream)) { return false; }

    /// Save the memo data now - usually it will be done automatically after saving
    /// the index.
    virtual bool SaveMemoDataNow();

    /// Returns false if the user cancelled the whole operation.
    /// Otherwise, sets documents' modified status according to
    /// user response.
    /// This will only be needed when closing the project
    /// without already saving, since pressing Ctrl+S would
    /// save quietly anyway.
    virtual bool PromptToSave();

    /// Close the project.
    virtual bool Close(bool withoutSaving = false);

    /// Clean up and make project index unmodified
    virtual bool CancelProjectIndexChanges();

    /// Export the project as HTML.
    virtual bool ExportHTML();

    /// Save document content. If force, save unmodified documents,
    /// otherwise just save any modified documents.
    virtual bool SaveDocuments(int flags = pxSAVE_NORMAL);
    virtual bool SaveDocuments(pxDocument* doc, int flags = pxSAVE_NORMAL);

    /// Resave - mark all as dirty and save them again
    virtual bool ResaveAll();
    virtual bool ResaveAll(pxDocument* doc);

    /// Clean the project (delete unnecessary files)
    virtual bool Clean(const wxArrayString& exceptionExtensions, wxWindow* parent = NULL);
    virtual bool Clean(wxWindow* parent = NULL);

    /// View project properties
    virtual bool ViewProjectProperties(wxWindow* parent);

    /// Can view project properties?
    virtual bool CanViewProjectProperties() const { return true; }

    /// Called when the project is first created: the default
    /// implementation does nothing.
    virtual void OnNewProject() {};

    /// Called to initialize a new project and display
    /// it. Calls OnNewProject.
    virtual bool InitNewProject(const wxString& filename, pxDocumentData* data = NULL);

    /// Called to display the project in the tree when first
    /// loaded.
    virtual bool DisplayProject();

    /// Called whenever a document is deleted, to give the project
    /// a chance to clean up any dangling pointers.
    virtual void OnDeleteDocument(pxDocument* WXUNUSED(doc)) {};

    /// Called whenever the project structure is modified, via Do/Undo commands
    virtual void OnModifyStructure() {}

    /// Find the document for the given filename
    virtual pxDocument* FindDocumentForFilename(const wxString& filename);
    virtual pxDocument* FindDocumentForFilename(pxDocument* doc, const wxString& filename);

    /// Find the document with the given title
    virtual pxDocument* FindDocumentForTitle(const wxString& title, bool recurse = true);
    virtual pxDocument* FindDocumentForTitle(int level, pxDocument* doc, const wxString& title, bool recurse = true);

    /// Find the document with the given id
    virtual pxDocument* FindDocumentForId(long id);

    /// Find modified documents
    virtual bool FindModifiedDocuments(pxDocumentPtrArray& docs, bool onlyRequiringPrompt = true);

    /// Add the files as children of the given document, creating new notes as
    /// appropriate.
    virtual bool AddFilesToDocument(pxDocument* doc, const wxArrayString& files);

    /// Recover these files as documents
    virtual bool RecoverFiles(const wxArrayString& files);

    /// Add to add list
    virtual void AppendToAddList(const wxString& filename);

    /// Remove from the add list.
    virtual void RemoveFromAddList(const wxString& filename);

    /// Add to delete list
    virtual void AppendToDeleteList(const wxString& filename);

    /// Remove from the list, e.g. because we explicitly
    /// added the same file as we deleted previously.
    virtual void RemoveFromDeleteList(const wxString& filename);

    /// Purge all to-delete objects from the database, or just the children of the given document.
    virtual bool PurgeDeletingObjects(pxDocument* childrenOnly = NULL);

    /// Clear add list
    virtual void ClearAddList();

    /// Clear delete list
    virtual void ClearDeleteList();

    /// Remove files added in this session (called if closed without
    /// saving the project file)
    virtual void RemoveAddedFiles();

    /// Actually delete files deleted in this session (called when project
    /// is saved)
    virtual void RemoveDeletedFiles();

    /// Add special initialisation when project is first created.
    virtual bool CreateSpecialDocuments();

    /// Refresh the project title shown in the tree.
    virtual void RefreshProjectTitle();

    /// Allow the specific project class to veto project opening if the file
    /// versions don't check out, e.g. if opening a 'future' file.
    /// Returns true to continue with the open operation
    virtual bool PerformVersionCheck() { return true; }

    /// Fills an array of document ids to give a document ordering
    virtual void GetDocumentOrdering(wxArrayInt& arr);

#if 0
    /// Generate unique identifiers for all documents
    virtual void AssignUniqueIdentifiers();
    virtual void AssignUniqueIdentifiers(pxDocument* doc, int& id);
#endif

// Accessors

    /// Sets the project filename.
    virtual void SetFilename(const wxString& f) { m_filename = f; }

    /// Returns the project filename.
    virtual const wxString& GetFilename() const { return m_filename; }

    /// Sets the project temporary editing filename, if any
    void SetTempFilename(const wxString& f) { m_tempFilename = f; }

    /// Returns the project temporary editing filename, if any.
    const wxString& GetTempFilename() const { return m_tempFilename; }

    /// Sets the project title.
    virtual void SetTitle(const wxString& title) { m_title = title; }

    /// Returns the project title.
    virtual const wxString& GetTitle() const { return m_title; }

    /// Sets the project author.
    virtual void SetAuthor(const wxString& author) { m_author = author; }

    /// Returns the project author.
    virtual const wxString& GetAuthor() const { return m_author; }
    wxString* GetAuthorPtr() { return & m_author; }

    /// Sets the project description.
    virtual void SetDescription(const wxString& descr) { m_description = descr; }

    /// Returns the project description.
    virtual const wxString& GetDescription() const { return m_description; }
    wxString* GetDescriptionPtr() { return & m_description; }

    /// Get name, using the title if there is one, or by stripping
    /// extension and path from the filename.
    virtual wxString GetProjectName() const;

    virtual pxDocument* GetProjectRootNode() const { return m_projectRootNode; }
    virtual void SetProjectRootNode(pxDocument* node) { m_projectRootNode = node; }

    virtual pxDocument* GetDataRootNode() const { return m_dataRootNode; }
    virtual void SetDataRootNode(pxDocument* node) { m_dataRootNode = node; }

    /// Was the project named?
    virtual bool IsProjectNamed() const { return m_projectNamed; }

    /// Set the is-named flag.
    virtual void SetProjectNamed(bool named) { m_projectNamed = named; }

    /// Is project modified?
    virtual bool IsModified() const { return (IsIndexModified() || IsContentModified()); }

    /// Is project index modified?
    virtual bool IsIndexModified() const;

    /// Is project content modified?
    virtual bool IsContentModified() const { return m_contentModified; }

    /// Sets the index modified flag.
    virtual void SetIndexModified(bool mod, bool refreshTitles = false);

    /// Sets the content modified flag.
    virtual void SetContentModified(bool mod, bool refreshTitles = false);

    /// Sets the index and content modified flags.
    virtual void SetAllModified(bool mod, bool refreshTitles = false);

    /// Sets the content modified flag to false if no
    /// content is currently modified - useful if we
    /// just saved an individual document and we might
    /// need to reset the modified flag.
    virtual bool CheckResetContentModified();

    /// Is this using single-file-based storage of documents, with no separate index file?
    virtual bool IsSingleFileBasedStorage() const;

    /// Is the project closing?
    virtual bool IsClosing() const { return m_isClosing; }

    /// Sets the project is-closing flag.
    virtual void SetClosing(bool closing) { m_isClosing = closing; }

    /// Is this file to be deleted when the project closes?
    virtual bool ToBeDeleted(const wxString& filename) const;

    /// Get the current HTML note filename
    virtual wxString GetCurrentHTMLFilename() const { return m_currentHTMLNoteFilename; }
    virtual void SetCurrentHTMLFilename(const wxString& filename) { m_currentHTMLNoteFilename = filename; }

    /// Gets the current file format (XML or binary)
    virtual int GetFileFormat() const { return m_fileFormat; }

    /// Sets the file format (XML or binary)
    virtual void SetFileFormat(int fileFormat) { m_fileFormat = fileFormat; }

    /// Gets the current XML file encoding
    virtual const wxString& GetXmlEncoding() const { return m_xmlEncoding; }

    /// Sets the file format (XML or binary)
    virtual void SetXmlEncoding(const wxString& encoding) { m_xmlEncoding = encoding; }

    /// Gets an appropriate load, save or auto-save context
    virtual pxStorageContext GetStorageContext(pxStorageContextType contextType = pxStorageContextLoad) const;

    /// Returns the file handlers
    static wxList& GetHandlers() { return sm_handlers; }

    /// Adds a handler to the end
    static void AddHandler(pxProjectStorageHandler *handler);

    /// Inserts a handler at the front
    static void InsertHandler(pxProjectStorageHandler *handler);

    /// Removes a handler
    static bool RemoveHandler(pxProjectStorageHandler *handler);

    /// Finds a handler by filename
    static pxProjectStorageHandler *FindHandler(const wxString& filename);
    
    /// Gets the delete list.
    wxArrayString& GetDeleteList() { return m_deleteList; }
    const wxArrayString& GetDeleteList() const { return m_deleteList; }

    /// Gets the add list.
    wxArrayString& GetAddList() { return m_addList; }
    const wxArrayString& GetAddList() const { return m_addList; }

    /// Set time last auto-saved
    void SetLastAutoSavedTime(long t) { m_lastAutoSaved = t; }

    /// Get time last auto-saved
    long GetLastAutoSavedTime() const { return m_lastAutoSaved; }

    /// Set time last modified
    void SetLastModified(long t) { m_lastModified = t; }

    /// Get time last modified
    long GetLastModified() const { return m_lastModified; }

    /// Get the template for this project.
    virtual pxProjectTemplate* GetTemplate() const;

    /// Set the template for this project.
    virtual void SetTemplate(pxProjectTemplate* templ) { m_projectTemplate = templ; }

    /// The tag manager for this project
    const wxTagManager& GetTagManager() const { return m_tagManager; }
    wxTagManager& GetTagManager() { return m_tagManager; }

    /// Is this project read-only? This value is not stored.
    bool IsReadOnly() const { return m_readOnly; }
    virtual void SetReadOnly(bool readOnly);

    /// Whether this project is frozen - e.g. when loading a project for examination only,
    /// don't try to display it.
    bool IsFrozen() const { return m_frozen > 0; }

    /// Freeze - don't display anything until Thaw called.
    void Freeze() { m_frozen ++; }

    /// Thaw
    void Thaw() { m_frozen --; }

// Helpers

    /// Override to create an object derived from pxProjectRootNode.
    virtual pxDocument* CreateRootNode();

    /// Override to create an object derived from pxDataDocument
    virtual pxDocument* CreateDataRootNode();

    /// The full folder path in which documents can be placed
    virtual wxString GetProjectFolder() const;

    /// The full path of a note filename, with folder path prepended
    virtual wxString GetFullPath(const wxString& filename) const;

    /// HTML path
    virtual wxString GetHTMLPath() const { return m_htmlPath; }
    virtual void SetHTMLPath(const wxString& path) { m_htmlPath = path; }

    /// Generate a suitable filename for a document
    virtual wxString GenerateDocumentFilename(const wxString& root, const wxString& ext);

    /// Generate a suitable HTML filename for a file
    virtual wxString GenerateHTMLFilename(const wxString& root, const wxString& ext);

    /// Generate id strings e.g. "0001"
    virtual wxString GenerateDocumentId();

    /// Generate id strings e.g. "0001"
    virtual wxString GenerateHTMLId();

    virtual void ResetHTMLId() { m_currentHTMLId = 0; }

    virtual bool ExportHTMLOutputIndex(const wxString& filename);
    virtual bool ExportHTMLOutputToolbarHeader(wxTextOutputStream& stream);
    virtual bool ExportHTMLOutputToolbarFooter(wxTextOutputStream& stream);
    virtual bool ExportHTMLOutputFrontPage(const wxString& filename);
    virtual void ExportHTMLGenerateNotes(pxDocument* doc, wxTextOutputStream& toolbarStream,
                                        const wxString& path);

    /// Count the number of documents in this project
    virtual int GetCount();
    virtual void CountDocuments(pxDocument* doc, int& count);

    /// Sort by title
    virtual bool SortByTitle(pxDocument* parentDoc, bool includeFolders, bool alphabetical = true);

    /// Clean up storage handlers
    static void CleanUpHandlers();

    /// Allocate new id
    long AllocateNewId() { m_currentId ++; return m_currentId; }

    /// Create a document given a type stored in the index file.
    /// Override this if you wish to modify how documents are created.
    virtual pxDocument* CreateDocumentFromType(const wxString& docTypeName);

    /// Set the symbol used to identify the binary project file
    void AddIdentifierSymbol(const wxString& symbol) { m_identifierSymbols.Add(symbol); }

    /// Get the symbols used to identify the binary project file
    const wxArrayString& GetIdentifierSymbols() const { return m_identifierSymbols; }

    /// Set the symbols used to identify the binary project file
    void SetIdentifierSymbols(const wxArrayString& symbols) { m_identifierSymbols = symbols; }

/// Client data access for modules

    /// Get client data
    wxObject* GetClientData(wxClassInfo* info) const { return m_clientDataStore.GetClientData(info); }

    /// Set the data for the class info
    void SetClientData(wxClassInfo* info, wxObject* clientData) { m_clientDataStore.SetClientData(info, clientData); }

    /// Destroy the data for the class info
    void DestroyClientData(wxClassInfo* info) { m_clientDataStore.DestroyClientData(info); }

    /// Storage method
    pxProjectStorage* GetProjectStorage() const { return m_projectStorage; }
    void SetProjectStorage(pxProjectStorage* storage);

    /// Make a suitable name from a filename
    static wxString MakeNameFromFileName(const wxString& filename, bool stripExt = true);

    /// Get the timestamp at time of copy
    const wxDateTime& GetFileTimeStampWhenCopied() { return m_fileTimeStampWhenCopied; }
    void SetFileTimeStampWhenCopied(const wxDateTime& dt) { m_fileTimeStampWhenCopied = dt; }

    /// If using file locking, helps implement locking
    const wxFileLockInfo& GetFileLockInfo() const { return m_fileLockInfo; }
    wxFileLockInfo& GetFileLockInfo() { return m_fileLockInfo; }

        /// Note of when the project file was last written,
    /// which is different from the data being modified.
    const wxDateTime& GetProjectFileLastWritten() const { return m_projectFileLastWritten; }
    void SetProjectFileLastWritten(const wxDateTime& date) { m_projectFileLastWritten = date; }

    /// Set to true when the project file was just written,
    /// and will be reset when the application has dealt with
    /// this information e.g. by updating the project's 'last written' data.
    bool GetProjectFileWritten() const { return m_projectFileWritten; }
    void SetProjectFileWritten(bool b) { m_projectFileWritten = b; }

    /// Command processor for project tree level undo/redo
    wxCommandProcessor* GetCommandProcessor() const { return m_commandProcessor; }

    virtual wxCommandProcessor* CreateCommandProcessor();

    /// Notify that the project index, or a document, has been written
    virtual void NotifyFileWritten();

    /// Called after combined save of project and/or documents
    virtual void NotifyCombinedSave() {}

    /// If is > 0, we are only temporarily opening the project and we shouldn't
    /// do UI initialisations that assume the project is displayed in the main UI.
    static void BeginTemporarilyOpening() { sm_temporarilyOpening ++; }
    static void EndTemporarilyOpening() { sm_temporarilyOpening --; }
    static bool IsTemporarilyOpening() { return (sm_temporarilyOpening > 0); }

protected:
    /// The project filename.
    wxString        m_filename;

    /// The project temporary filename, if editing in a different location
    wxString        m_tempFilename;

    /// The project title.
    wxString        m_title;

    /// The project author.
    wxString        m_author;

    /// File format (XML or binary)
    int             m_fileFormat;

    /// Valid strings identifying the project
    wxArrayString   m_identifierSymbols;

    /// Encoding for XML files
    wxString        m_xmlEncoding;

    /// The project description.
    wxString        m_description;

    /// Path used when generating HTML
    wxString        m_htmlPath;

    /// The root node for this project
    pxDocument*     m_projectRootNode;

    /// The root node for hidden data associated with this project.
    pxDocument*     m_dataRootNode;

    /// Index modified flag
    bool            m_indexModified;

    /// Content modified flag
    bool            m_contentModified;

    /// Was the project explicitly named?
    bool            m_projectNamed;

    /// Add list: the filenames that were added during this session, since the last save.
    /// If the project is closed without being saved, these files must be
    /// removed.
    wxArrayString   m_addList;

    /// Delete list: the filenames that were deleted during this session, since the last save.
    /// When the project is saved, these files must be removed (files are not deleted immediately).
    wxArrayString   m_deleteList;

    /// Whether this project is closing (if so, don't keep displaying the selection)
    bool            m_isClosing;

    /// Whether this project is frozen - e.g. when loading a project for examination only,
    /// don't try to display it.
    int             m_frozen;

    /// Current id for new document filenames
    long            m_currentId;

    /// Current id for HTML filenames
    long            m_currentHTMLId;

    /// The current name being used for generate an HTML file from
    /// a note.
    wxString        m_currentHTMLNoteFilename;

    /// Client data store, so modules can store
    /// their own data with a project.
    pxProjectClientDataStore    m_clientDataStore;

    long                m_lastAutoSaved;
    long                m_lastModified;

    /// Note of when the project file was last written,
    /// which is different from the data being modified.
    wxDateTime          m_projectFileLastWritten;

    /// Set to true when the project file was just written,
    /// and will be reset when the application has dealt with
    /// this information e.g. by updating the project's 'last written' data.
    bool                m_projectFileWritten;

    /// Storage method
    pxProjectStorage*   m_projectStorage;

    /// The project template
    pxProjectTemplate*  m_projectTemplate;

    /// Storage handlers
    static wxList           sm_handlers;

    /// The tag manager for this project
    wxTagManager            m_tagManager;

    /// Is this project read-only? This value is not stored.
    bool                    m_readOnly;

    /// The timestamp of the original copy in e.g. a Dropbox folder.
    /// This value is not stored, but is used to check if the original
    /// file has been modified.
    wxDateTime              m_fileTimeStampWhenCopied;

    /// If using file locking, helps implement locking
    wxFileLockInfo          m_fileLockInfo;

    /// Command processor for project tree level undo/redo
    wxCommandProcessor*     m_commandProcessor;

    /// If is > 0, we are only temporarily opening the project and we shouldn't
    /// do UI initialisations that assume the project is displayed in the main UI.
    static int              sm_temporarilyOpening;
};

// A convenience class for indicating that projects are only temporarily being opened
// (no need to update main UI)
class pxTemporarilyOpening
{
public:
    pxTemporarilyOpening() { pxProject::BeginTemporarilyOpening(); }
    ~pxTemporarilyOpening() { pxProject::EndTemporarilyOpening(); }
    static bool IsTemporarilyOpening() { return pxProject::IsTemporarilyOpening(); }
};

WX_DEFINE_ARRAY_PTR(pxProject*, pxProjectPtrArray);

class pxProjectCommand;
class pxProjectCommandStateBase: public wxObject
{
    DECLARE_CLASS(pxProjectCommandStateBase)
public:
    pxProjectCommandStateBase(int cmd = -1, bool ignoreFirst = false) { m_cmd = cmd; m_ignoreFirst = ignoreFirst; }
    virtual ~pxProjectCommandStateBase() {}

    virtual bool Do(pxProjectCommand* cmd) = 0;
    virtual bool Undo(pxProjectCommand* cmd) = 0;

    int GetCmd() const { return m_cmd; }
    void SetCmd(int cmd) { m_cmd = cmd; }

    bool GetIgnoreFirst() const { return m_ignoreFirst; }
    void SetIgnoreFirst(bool ignoreFirst) { m_ignoreFirst = ignoreFirst; }

    int     m_cmd;
    bool    m_ignoreFirst;
};

WX_DEFINE_ARRAY_PTR(pxProjectCommandStateBase*, pxProjectCommandStateBaseArray);

/**
    @class pxProjectCommand

    Implements a command to do/undo/redo project structure operations.
*/

class pxProjectCommand: public wxCommand
{
public:
    /**
        Constructor for one action.
    */
    pxProjectCommand(const wxString& name, bool ignoreFirst = false);
    pxProjectCommand(const wxString& name, pxProjectCommandStateBase* state, bool ignoreFirst = false);
    ~pxProjectCommand() { DeleteStates(); }

    void Init() { m_ignoreFirst = false; }

    //virtual bool Submit(wxCommand *command, bool storeIt = true);

    /**
        Performs the command.
    */
    virtual bool Do();

    /**
        Undoes the command.
    */
    virtual bool Undo();

    pxProjectCommandStateBaseArray& GetStates() { return m_states; }
    const pxProjectCommandStateBaseArray& GetStates() const { return m_states; }

    void AddState(pxProjectCommandStateBase* state) { m_states.Add(state); }

    bool GetIgnoreFirst() const { return m_ignoreFirst; }
    void SetIgnoreFirst(bool b) { m_ignoreFirst = b; }

    void DeleteStates();

    // Sets the command name, which surprisingly is not in wxWidgets API.
    void SetCommandName(const wxString& name);

    static void BeginSuppressUndo();
    static void EndSuppressUndo();
    static bool SuppressingUndo();

protected:
    bool                            m_ignoreFirst;
    static int                      sm_suppressUndoCount;
    pxProjectCommandStateBaseArray  m_states;
};

// Use scope to determine Undo suppression
class pxProjectCommandUndoSuppressor
{
public:
    pxProjectCommandUndoSuppressor(bool suppress = true)
    {
        m_suppress = suppress;
        if (m_suppress)
            pxProjectCommand::BeginSuppressUndo();
    }
    ~pxProjectCommandUndoSuppressor()
    {
        if (m_suppress)
            pxProjectCommand::EndSuppressUndo();
    }
    bool m_suppress;
};

/**
    @class pxProjectCommandState

    Implements a state for an undo/redo command.
*/

class pxProjectCommandState: public pxProjectCommandStateBase
{
    DECLARE_CLASS(pxProjectCommandStateBase)
public:
    enum { Unknown, Insert, Delete, Move, ApplyFileState, InsertFileState, DeleteFileState };

    /**
        Constructor for one action.
    */
    pxProjectCommandState() { Init(); }
    pxProjectCommandState(int cmd, pxProject* project, pxDocument* document, bool ignoreFirst = false);
    pxProjectCommandState(int cmd, pxProject* project, pxDocument* document, pxDocument* parent, pxDocument* sibling, bool ignoreFirst = false);
    ~pxProjectCommandState();

    void Init();

    /// Do
    virtual bool Do(pxProjectCommand* cmd);

    /// Undo
    virtual bool Undo(pxProjectCommand* cmd);

    /// The file used for a serialised version of the document if storing as a file.
    const wxString& GetStorageFile() const { return m_storageFile; }
    void SetStorageFile(const wxString& filename) { m_storageFile = filename; }

protected:
    bool                        m_ignoreFirst;
    bool                        m_documentIsActive; // If active (being used), don't delete.
    pxProject*                  m_project;
    pxDocument*                 m_document;
    long                        m_documentId;
    long                        m_parentDocumentId;
    long                        m_nextDocumentId;
    long                        m_parentDocumentIdTarget;
    long                        m_nextDocumentIdTarget;
    wxString                    m_storageFile;
};

#endif
  // _PM_PMPROJECT_H_

