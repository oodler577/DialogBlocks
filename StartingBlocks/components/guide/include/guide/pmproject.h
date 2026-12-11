/////////////////////////////////////////////////////////////////////////////
// Name:        pmproject.h
// Purpose:     UI framework project classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmproject.h,v 1.3 2007/11/15 06:53:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMPROJECT_H_
#define _PM_PMPROJECT_H_

#include "guide/pmsymbols.h"
#include "guide/pmdocview.h"
#include "guide/pmutils.h"

class WXDLLEXPORT wxDataOutputStream;
class WXDLLEXPORT wxDataInputStream;
class WXDLLEXPORT wxFileOutputStream;
class WXDLLEXPORT wxConfigBase;
class WXDLLEXPORT wxTextOutputStreamEx;

class WXDLLIMPEXP_XML wxXmlNode;

// File type
#define pmPROJECT_TYPE_BINARY           0x01
#define pmPROJECT_TYPE_XML              0x02
#define pmPROJECT_TYPE_NOFILE           0x04
#define pmPROJECT_TYPE_UNRECOGNISED     0x00

// File implementation
#define pmPROJECT_IMPLEMENTATION_UNKNOWN    0x00
#define pmPROJECT_IMPLEMENTATION_XML_OLD    0x01
#define pmPROJECT_IMPLEMENTATION_XML_NEW    0x02

/*!
 * Store client data for each project
 */

class pmProjectClientData: public wxObject
{
public:
    pmProjectClientData(wxObject* data, wxClassInfo* clientClass)
    { m_clientData = data; m_clientClass = clientClass; }
    ~pmProjectClientData() { delete m_clientData; }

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

class pmView;
class pmDocument;
class pmProjectClientDataStore: public wxObject
{
public:
    pmProjectClientDataStore() {}
    ~pmProjectClientDataStore() { Clear(); }

    /// Clear all the data
    void Clear();

    /// Get the data for the class info, if any
    wxObject* GetClientData(wxClassInfo* info) const;

    /// Get the data for the class info, if any
    pmProjectClientData* GetClientDataInternal(wxClassInfo* info) const;

    /// Set the data for the class info
    void SetClientData(wxClassInfo* info, wxObject* clientData) ;

    /// Destroy the data for the class info
    void DestroyClientData(wxClassInfo* info);

private:
    wxList  m_projectClientData;
};

/*!
 * pmProject defines data and behaviour for a single project
 * (there can be several active in a session)
 */

class pmProject: public wxObject
{

DECLARE_CLASS(pmProject)
public:

    /// Constructor. If addToManager is TRUE, the
    /// project will be added to the manager's list.
    /// If you're just temporarily loading a project
    /// to preview it, you don't want to do that.
    pmProject(bool addToManager = TRUE);
    ~pmProject();

// Operations

    virtual void AddView(pmView* view);
    virtual void RemoveView(pmView* view);

    /// Delete all documents
    virtual void ClearAllDocuments();

    /// Delete all project data
    virtual void ClearAllData();

    /// Delete all tool views for this project
    virtual void ClearAllViews();

    virtual bool SaveIndex(const wxString& filename);
    // DoSaveIndex doesn't have any GUI elements and simply
    // writes to the given file without changing modified status,
    // so it can be used by e.g. auto-save
    virtual bool DoSaveIndex(const wxString& filename, bool suppressHandlers = false, bool forceNoBackup = false);

#if !pmUSE_NEW_XML_IO
    virtual bool SaveIndex(wxConfigBase &cfg);
    virtual bool SaveIndex(pmDocument* doc, wxConfigBase &cfg, int& counter);
#endif

    /// Binary alternatives
    virtual bool SaveIndex(wxOutputStream& stream, wxDataOutputStream& dataStream) ;
    virtual bool SaveIndex(pmDocument* doc, wxOutputStream& stream, wxDataOutputStream& dataStream) ;

    virtual bool OpenIndex(const wxString& filename);
    virtual bool OpenIndex(wxConfigBase &cfg);
    virtual bool OpenIndex(wxList &docList, wxHashTable &docHash, wxConfigBase &cfg);

#if pmUSE_NEW_XML_IO
    /// XML functions, not using config
    virtual bool OpenIndexXML(const wxString& filename);
    virtual bool SaveIndexXML(const wxString& filename);

    bool WriteXMLProjectAttributes(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, int level);
    bool WriteXMLDocuments(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, pmDocument* doc, int level);
    bool WriteXMLAttribute(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, const wxVariant& variant, int level);
    bool ReadXMLProjectAttributes(wxXmlNode* node);
    bool ReadXMLDocuments(wxXmlNode* node, pmDocument* parent, bool isData);
    bool ReadXMLAttribute(wxXmlNode* node, wxVariant& variant);

    bool HasParam(wxXmlNode* node, const wxString& param);
    wxXmlNode *GetParamNode(wxXmlNode* node, const wxString& param);
    wxString GetNodeContent(wxXmlNode *node);
    wxString GetParamValue(wxXmlNode *node, const wxString& param);
    wxString GetText(wxXmlNode *node, const wxString& param = wxEmptyString, bool translate = false);
#endif

    /// Returns the file type (XML, binary, ...)
    virtual int GetFileType(const wxString& filename, int* implementation = NULL);

    /// Binary alternatives
    virtual bool OpenIndex(wxInputStream& stream, pmDataInputStream& dataStream) ;

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    virtual bool EnumerateAttributes(pmVariantArray& attributes);

    /// Recognise an attribute read from the index file.
    virtual bool RecogniseAttribute(const wxVariant& attribute);

    /// Save only if modifed. If prompt is TRUE, ask user first.
    virtual bool SaveModified(bool prompt = TRUE);

    /// Save the project file.
    virtual bool Save();

    /// Save the project file as a new file.
    virtual bool SaveAs();

    /// Close the project.
    virtual bool Close();

    /// Export the project as HTML.
    virtual bool ExportHTML();

    /// Save document content. If force, save unmodified documents,
    /// otherwise just save any modified documents.
    virtual bool SaveDocuments(bool force = FALSE);
    virtual bool SaveDocuments(pmDocument* doc, bool force = FALSE);

    /// Save documents in new location
    virtual bool SaveDocumentsAs(pmDocument* doc, const wxString& oldFolder, const wxString& newFolder);

    /// Clean the project (delete unnecessary files)
    virtual bool Clean(const wxArrayString& exceptionExtensions, wxWindow* parent = NULL);
    virtual bool Clean(wxWindow* parent = NULL);

    /// Called when the project is first created: the default
    /// implementation does nothing.
    virtual void OnNewProject() {};

    /// Called to initialize a new project and display
    /// it. Calls OnNewProject.
    virtual bool InitNewProject(const wxString& filename);

    /// Called to display the project in the tree when first
    /// loaded.
    virtual bool DisplayProject();

    /// Called whenever a document is deleted, to give the project
    /// a chance to clean up any dangling pointers.
    virtual void OnDeleteDocument(pmDocument* doc) {};

    /// Find the document for the given filename
    virtual pmDocument* FindDocumentForFilename(const wxString& filename);
    virtual pmDocument* FindDocumentForFilename(pmDocument* doc, const wxString& filename);

    /// Find the document with the given title
    virtual pmDocument* FindDocumentForTitle(const wxString& filename, bool recurse = TRUE);
    virtual pmDocument* FindDocumentForTitle(int level, pmDocument* doc, const wxString& filename, bool recurse = TRUE);

    /// Add the files as children of the given document, creating new notes as
    /// appropriate.
    virtual bool AddFilesToDocument(pmDocument* doc, const wxArrayString& files);

    /// Recover these files as documents
    virtual bool RecoverFiles(const wxArrayString& files);

    /// Add to add list
    virtual void AppendToAddList(const wxString& filename);

    /// Add to delete list
    virtual void AppendToDeleteList(const wxString& filename);

    /// Remove from the list, e.g. because we explicitly
    /// added the same file as we deleted previously.
    virtual void RemoveFromDeleteList(const wxString& filename);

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

    /// Generate unique identifiers for all documents
    virtual void AssignUniqueIdentifiers();
    virtual void AssignUniqueIdentifiers(pmDocument* doc, int& id);

// Accessors

    /// Sets the project filename.
    virtual void SetFilename(const wxString& f) { m_filename = f; }

    /// Returns the project filename.
    virtual const wxString& GetFilename() const { return m_filename; }

    /// Sets the project title.
    virtual void SetTitle(const wxString& title) { m_title = title; }

    /// Returns the project title.
    virtual const wxString& GetTitle() const { return m_title; }

    /// Sets the project author.
    virtual void SetAuthor(const wxString& author) { m_author = author; }

    /// Returns the project author.
    virtual const wxString& GetAuthor() const { return m_author; }

    /// Sets the project description.
    virtual void SetDescription(const wxString& descr) { m_description = descr; }

    /// Returns the project description.
    virtual const wxString& GetDescription() const { return m_description; }

    /// Get name, using the title if there is one, or by stripping
    /// extension and path from the filename.
    virtual wxString GetProjectName() const;

    virtual pmDocument* GetProjectRootNode() const { return m_projectRootNode; }
    virtual void SetProjectRootNode(pmDocument* node) { m_projectRootNode = node; }

    virtual pmDocument* GetDataRootNode() const { return m_dataRootNode; }
    virtual void SetDataRootNode(pmDocument* node) { m_dataRootNode = node; }

    /// Was the project named?
    virtual inline bool IsProjectNamed() const { return m_projectNamed; }

    /// Set the is-named flag.
    virtual inline void SetProjectNamed(bool named) { m_projectNamed = named; }

    /// Is project modified?
    virtual inline bool IsModified() const { return m_modified; }

    /// Sets the general is-modified flag.
    virtual inline void SetModified(bool mod) { m_modified = mod; }

    /// Is the project closing?
    virtual inline bool IsClosing() const { return m_isClosing; }

    /// Sets the project is-closing flag.
    virtual inline void SetClosing(bool closing) { m_isClosing = closing; }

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

// Helpers

    /// Override to create an object derived from pmProjectRootNode.
    virtual pmDocument* CreateRootNode();

    /// Override to create an object derived from pmDataDocument
    virtual pmDocument* CreateDataRootNode();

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
    virtual void ExportHTMLGenerateNotes(pmDocument* doc, wxTextOutputStream& toolbarStream,
                                        const wxString& path);

    /// Count the number of documents in this project
    virtual int GetCount();
    virtual void CountDocuments(pmDocument* doc, int& count);

    /// Get wxConfig to use for loading and saving project files.
    virtual wxConfigBase *CreatProjectConfig(const wxString& filename);

#if pmSUPPORT_OLD_FORMAT
    /// Convert Old style project files into the new config based project files.
    /// This function is only intended to provide some kind of
    /// backwards compatibility with the old binary project file format.
    bool ConvertOldProjectFile(const wxString& oldfilename, const wxString& newfilename);
#endif

    /// Sort by title
    virtual bool SortByTitle(pmDocument* parentDoc, bool includeFolders);

/// Client data access for modules

    /// Get client data
    wxObject* GetClientData(wxClassInfo* info) const { return m_clientDataStore.GetClientData(info); }

    /// Set the data for the class info
    void SetClientData(wxClassInfo* info, wxObject* clientData) { m_clientDataStore.SetClientData(info, clientData); }

    /// Destroy the data for the class info
    void DestroyClientData(wxClassInfo* info) { m_clientDataStore.DestroyClientData(info); }

protected:
    /// The project filename.
    wxString        m_filename;

    /// The project title.
    wxString        m_title;

    /// The project author.
    wxString        m_author;

    /// File format (XML or binary)
    int             m_fileFormat;

    /// Encoding for XML files
    wxString        m_xmlEncoding;

    /// The project description.
    wxString        m_description;

    /// Path used when generating HTML
    wxString        m_htmlPath;

    /// The root node for this project
    pmDocument*     m_projectRootNode;

    /// The root node for hidden data associated with this project.
    pmDocument*     m_dataRootNode;

    /// General is-modified flag
    bool            m_modified;

    /// Was the project explicitly named?
    bool            m_projectNamed;

    /// Add list: the filenames that were added during this session, since the last save.
    /// If the project is closed without being saved, these files must be
    /// removed.
    wxStringList    m_addList;

    /// Delete list: the filenames that were deleted during this session, since the last save.
    /// When the project is saved, these files must be removed (files are not deleted immediately).
    wxStringList    m_deleteList;

    /// Whether this project is closing (if so, don't keep displaying the selection)
    bool            m_isClosing;

    /// Current id for new document filenames
    long            m_currentId;

    /// Current id for HTML filenames
    long            m_currentHTMLId;

    /// The current name being used for generate an HTML file from
    /// a note.
    wxString        m_currentHTMLNoteFilename;

    /// Client data store, so modules can store
    /// their own data with a project.
    pmProjectClientDataStore    m_clientDataStore;
};

#endif
  // _PM_PMPROJECT_H_

