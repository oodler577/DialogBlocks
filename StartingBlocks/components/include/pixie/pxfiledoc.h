/////////////////////////////////////////////////////////////////////////////
// Name:        pxfiledoc.h
// Purpose:     Manages a file within the project file.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-08
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_FILEDOC_H_
#define _PX_FILEDOC_H_

#include "pixie/pxdoctemplate.h"

class pxFileDocumentDescriptionTextCtrl;
class pxFileDocumentTextCtrl;
class pxFileDocumentPanel;

class pxFileDocumentProperties
{
public:
    pxFileDocumentProperties() { Init(); }
    pxFileDocumentProperties(const pxFileDocumentProperties& properties) { Copy(properties); }
    virtual ~pxFileDocumentProperties() {}

    void Init() { m_dataSize = 0; }
    void Copy(const pxFileDocumentProperties& properties);
    void operator=(const pxFileDocumentProperties& properties) { Copy(properties); }
    bool operator==(const pxFileDocumentProperties& properties) const;

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }
    wxString* GetDescriptionPtr() { return & m_description; }

    void SetDataFilename(const wxString& filename) { m_dataFilename = filename; }
    const wxString& GetDataFilename() const { return m_dataFilename; }
    wxString* GetDataFilenamePtr() { return & m_dataFilename; }

    void SetObjectId(const wxString& id) { m_objectId = id; }
    const wxString& GetObjectId() const { return m_objectId; }
    wxString* GetObjectIdPtr() { return & m_objectId; }

    void SetDataSize(long sz) { m_dataSize = sz; }
    long GetDataSize() const { return m_dataSize; }

    void SetMIMEType(const wxString& type) { m_mimeType = type; }
    const wxString& GetMIMEType() const { return m_mimeType; }
    wxString* GetMIMETypePtr() { return & m_mimeType; }

    wxString    m_description;     // Description text
    wxString    m_objectId;        // The id - not seen by user, unique id for object
    wxString    m_dataFilename;
    wxString    m_mimeType;
    long        m_dataSize;
};

/*!
 * A base class for documents that need to manage files embedded in the project,
 * without needing to load that file when the document is opened (the file
 * may be far to large to keep in memory).
 */

class pxFileDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxFileDocument)
public:
    /// Constructor. 
    pxFileDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pxFileDocument();

    /// Clone the document
    virtual pxDocument* Clone(pxProject* project);

    /// Clone the document to memory (optional). Must be implemented if the data is usually project-dependent.
    virtual pxDocument* CloneToMemory(pxProject* project);

    /// Save the document to memory (RAM or disk) to allow it to exist
    /// independently of the project data file.
    /// This allows a document to be stored for Undo without cloning
    /// the whole document. The document should store state for knowing it's
    /// memory-based.
    virtual bool SaveToMemory(pxProject* project);
    virtual bool RestoreFromMemory(pxProject* project);

    /// Recursive helper function for Attach().
    virtual bool DoAttach(pxProject* project, int flags = 0);

    /// Init the document
    virtual bool CreateNewDocument(int flags, pxDocumentData* data);

    /// Shows a new document prompt.
    virtual bool NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data);

    /// Deletion from index
    virtual bool Delete();

    /// Create silently from given filename
    virtual bool CreateFromFile(const wxString& filename);

    /// Override to schedule other objects for deletion
    virtual void ScheduleForDeletion();

    /// Override to unschedule other objects for deletion
    virtual void UnscheduleForDeletion();

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Save custom objects to stream: only used when serializing to an external file
    virtual bool SaveCustomObjectsToStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Load custom objects from stream: only used when serializing from an external file
    virtual bool LoadCustomObjectsFromStream(wxInputStream& stream);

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

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return pxPASTE_BEFORE; }

    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

// New virtuals

    /// Copy file data to a different object
    virtual bool CopyData(pxFileDocument& dest);

    /// Copy file data to a different object, storing in memory.
    virtual bool CopyDataToMemory(pxFileDocument& dest);

    /// Get the initial media (MIME) type
    virtual wxString GetMediaTypeForFile(const wxString& WXUNUSED(filename)) { return wxEmptyString; }

    /// Get all known MIME type strings
    virtual void GetMediaTypeStrings(wxArrayString& WXUNUSED(strings)) { }

    /// Returns a unique id for the project, using document id and further allocated data id
    virtual wxString GenerateFileId();

    /// Extracts the data to a named file.
    virtual bool SaveToFile(const wxString& filename, pxProject* project);

    /// Loads the file into the project; the current object id
    /// should already have been set.
    virtual bool LoadFromFile(const wxString& filename, pxProject* project, bool intoMemory = false);

    /// Loads from the stream into the document.
    virtual bool LoadFromStream(wxInputStream& stream, pxProject* project);

// Accessors
    void SetDescription(const wxString& descr) { GetProperties()->m_description = descr; }
    const wxString& GetDescription() { return GetProperties()->m_description; }
    wxString* GetDescriptionPtr() { return & GetProperties()->m_description; }

    void SetDataFilename(const wxString& filename) { GetProperties()->m_dataFilename = filename; }
    const wxString& GetDataFilename() { return GetProperties()->m_dataFilename; }
    wxString* GetDataFilenamePtr() { return & GetProperties()->m_dataFilename; }

    void SetObjectId(const wxString& id) { GetProperties()->m_objectId = id; }
    const wxString& GetObjectId() { return GetProperties()->m_objectId; }
    wxString* GetObjectIdPtr() { return & GetProperties()->m_objectId; }

    void SetDataSize(long sz) { GetProperties()->m_dataSize = sz; }
    long GetDataSize() { return GetProperties()->m_dataSize; }

    void SetMIMEType(const wxString& type) { GetProperties()->m_mimeType = type; }
    const wxString& GetMIMEType() { return GetProperties()->m_mimeType; }
    wxString* GetMIMETypePtr() { return & GetProperties()->m_mimeType; }

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_SHORTCUT_ICON_ID); }

    /// For when copying to the clipboard: store in memory/file
    /// instead of the project.
    bool GetUsingMemoryStorage() const { return m_usingMemoryStorage; }
    void SetUsingMemoryStorage(bool b) { m_usingMemoryStorage = b; }

    /// Override if we're using a different properties object
    virtual pxFileDocumentProperties* GetProperties() { return & m_fileDocumentProperties; }

    const pxFileDocumentProperties& GetFileDocumentProperties() const { return m_fileDocumentProperties; }
    pxFileDocumentProperties& GetFileDocumentProperties() { return m_fileDocumentProperties; }

protected:
#if 0
    wxString    m_description;     // Description text
    wxString    m_objectId;        // The id - not seen by user, unique id for object
    wxString    m_dataFilename;
    wxString    m_mimeType;
    long        m_dataSize;
#endif
    pxFileDocumentProperties    m_fileDocumentProperties;

    // For when copying to the clipboard: store in memory/file
    // instead of the project.
    bool        m_usingMemoryStorage;
    // Stores the original object id if we saved the data to memory (a file)
    wxString    m_savedObjectId;
};

/*
 * Template to determine some behaviour for pxFileDocuments.
 */

class pxFileDocumentTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxFileDocumentTemplate)

public:
    pxFileDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxFileDocumentTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pxDocument* PasteNewFromClipboard(pxDocument* parent) ;
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) ;
};

/*
 * pxFileDocumentView
 */

class pxFileDocumentView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxFileDocumentView)
public:
   pxFileDocumentView();
   ~pxFileDocumentView();

// Accessors

// Operations (overridable)

    /// Activate the view
    virtual bool Activate();

    /// Deactivate the view
    virtual bool Deactivate(int flags) ;

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pxDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pxDocument* doc);

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pxContainerWindow* container);

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pxContainerWindow* container);

    /// Set the focus to the main content window
    virtual bool SetFocus();

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance();

    /// Finish any editing so that it's safe to change the underlying data
    virtual bool FinishEditing();

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxToolBar* toolBar);

    pxFileDocumentPanel* GetShortcutPanel() { return m_filePanel; }

protected:
    pxFileDocumentPanel*     m_filePanel;

DECLARE_EVENT_TABLE()
};

/*
 * pxFileDocumentDescriptionTextCtrl: a kind of wxTextCtrl
 */

class pxFileDocumentDescriptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxFileDocumentDescriptionTextCtrl)
public:
    pxFileDocumentDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * pxFileDocumentTextCtrl: a kind of wxTextCtrl
 */

class pxFileDocumentTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxFileDocumentTextCtrl)
public:
    pxFileDocumentTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*!
 * Forward declarations
 */

////@begin forward declarations
class pxFileDocumentTextCtrl;
class pxFileDocumentDescriptionTextCtrl;
////@end forward declarations

class pxFileDocumentView;
class pxFileDocument;

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

////@begin control identifiers
#define ID_FILEDOCUMENTPANEL 14550
#define ID_MEDIAOBJECTPANEL_FILENAME 14551
#define ID_MEDIAOBJECTPANEL_MIMETYPE 14553
#define ID_MEDIAOBJECTPANEL_IMPORT 14554
#define ID_MEDIAOBJECTPANEL_EXPORT 14555
#define ID_MEDIAOBJECTPANEL_OPEN 14556
#define ID_MEDIAOBJECTPANEL_DESCRIPTION 14557
#define SYMBOL_PXFILEDOCUMENTPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_PXFILEDOCUMENTPANEL_TITLE wxEmptyString
#define SYMBOL_PXFILEDOCUMENTPANEL_IDNAME ID_FILEDOCUMENTPANEL
#define SYMBOL_PXFILEDOCUMENTPANEL_SIZE wxSize(267, 185)
#define SYMBOL_PXFILEDOCUMENTPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * pxFileDocumentPanel class declaration
 */

class pxFileDocumentPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( pxFileDocumentPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxFileDocumentPanel();
    pxFileDocumentPanel( wxWindow* parent, wxWindowID id = SYMBOL_PXFILEDOCUMENTPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXFILEDOCUMENTPANEL_POSITION, const wxSize& size = SYMBOL_PXFILEDOCUMENTPANEL_SIZE, long style = SYMBOL_PXFILEDOCUMENTPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_PXFILEDOCUMENTPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXFILEDOCUMENTPANEL_POSITION, const wxSize& size = SYMBOL_PXFILEDOCUMENTPANEL_SIZE, long style = SYMBOL_PXFILEDOCUMENTPANEL_STYLE );

    /// Destructor
    ~pxFileDocumentPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Associates with the document, or resets validators
    /// if NULL
    void Associate(pxFileDocument* doc);

    void SetView(pxFileDocumentView* view) { m_view = view; }
    pxFileDocumentView* GetView() const { return m_view; }

    // Save any data from the view to the document. This may only be needed
    // if the view contains data not yet in the document, e.g. a text control.
    bool TransferDataToDocument(pxFileDocumentView* view);

    // Load any data from the document to the view. This may only be needed
    // if the document contains data not yet in the view, e.g. a text control.
    bool TransferDataToView(pxFileDocumentView* view);

////@begin pxFileDocumentPanel event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_MEDIAOBJECTPANEL_FILENAME
    void OnMediaObjectUpdateEnableIfWritable( wxUpdateUIEvent& event );

////@end pxFileDocumentPanel event handler declarations

////@begin pxFileDocumentPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxFileDocumentPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxFileDocumentPanel member variables
    pxFileDocumentTextCtrl* m_filenameCtrl;
    wxComboBox* m_mimeTypeCtrl;
    pxFileDocumentDescriptionTextCtrl* m_descriptionCtrl;
////@end pxFileDocumentPanel member variables

    pxFileDocument*  m_document;
    pxFileDocumentView*      m_view;
};

/**
    @class pxFileDocumentCustomObject

    A class for streaming the data for the media object.

  **/

class pxFileDocumentCustomObject: public pxCustomObject
{
    DECLARE_CLASS(pxFileDocumentCustomObject)
public:
    pxFileDocumentCustomObject(pxFileDocument* doc, const wxString& id,
        wxOutputStream& outputStream);

    pxFileDocumentCustomObject(pxFileDocument* doc, const wxString& id,
        wxInputStream& inputStream, wxLongLong dataSize = 0);

    void Init();

    /// Called as a side-effect of Save
    virtual bool SaveStream(wxOutputStream& stream);

    /// Called as a side-effect of Load
    virtual bool LoadStream(wxInputStream& stream);

    /// Get the Id value
    virtual wxString GetId() const;

    /// Get the DataType value
    virtual wxString GetDataType() const;

    /// Get the Title value
    virtual wxString GetTitle() const;

    /// Set modified
    virtual void SetModified(bool mod);

    /// Get modified
    virtual bool GetModified() const;

    /// Set loaded
    virtual void SetLoaded(bool loaded);

    /// Get modified
    virtual bool GetLoaded() const;

    wxInputStream* GetInputStream() const { return m_inputStream; }
    wxOutputStream* GetOutputStream() const { return m_outputStream; }

protected:
    wxString                m_pageId;
    pxFileDocument*         m_doc;
    wxInputStream*          m_inputStream;
    wxOutputStream*         m_outputStream;
    wxLongLong              m_dataSize; // Input stream size if non-zero
};

/*!
    @class pxFileDocumentData

  An object that can be passed to document creation to initialise it.

*/

class pxFileDocumentData: public pxDocumentData
{
DECLARE_CLASS(pxFileDocumentData)
public:
    pxFileDocumentData(const wxString& sourceFilename, bool external = false) { Init(); m_sourceFilename = sourceFilename; m_external = external; }

    void Init() { m_external = false; }

    wxString    m_sourceFilename;
    bool        m_external;
};

#endif
    // _PX_FILEDOC_H_

