/////////////////////////////////////////////////////////////////////////////
// Name:        pxmediaobject.h
// Purpose:     Media object such as audio file, video file, PDF
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-08
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMMEDIAOBJECT_H_
#define _PM_PMMEDIAOBJECT_H_

#include "pixie/pxfiledoc.h"

class pxFileDocumentDescriptionTextCtrl;
class pxFileDocumentTextCtrl;
class pxMediaObjectPanel;

/*!
 * A media object document.
 */

class pxMediaObjectDocument: public pxFileDocument
{
DECLARE_DYNAMIC_CLASS(pxMediaObjectDocument)
    friend class pxMediaObjectPanel;
public:
    /// Constructor. 
    pxMediaObjectDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pxMediaObjectDocument();

    // Clone the document
    virtual pxDocument* Clone(pxProject* project);

    /// Clone the document to memory (optional). Must be implemented if the data is usually project-dependent.
    virtual pxDocument* CloneToMemory(pxProject* project);

    /// Init the document
    virtual bool CreateNewDocument(int flags, pxDocumentData* data);

    /// Shows a new document prompt.
    virtual bool NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data);

    /// Create silently from given filename
    virtual bool CreateFromFile(const wxString& filename);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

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

    long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

// New virtuals

    /// Get the initial media (MIME) type
    virtual wxString GetMediaTypeForFile(const wxString& WXUNUSED(filename)) { return wxEmptyString; }

    /// Get all known MIME type strings
    virtual void GetMediaTypeStrings(wxArrayString& WXUNUSED(strings)) { }

// Accessors

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    /// TODO
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_SHORTCUT_ICON_ID); }

protected:
};

/*
 * pxMediaObjectView represents a view onto the URL, title and description
 */

class pxMediaObjectView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxMediaObjectView)
public:
   pxMediaObjectView();
   ~pxMediaObjectView();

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

    pxMediaObjectPanel* GetShortcutPanel() { return m_mediaPanel; }

protected:
    wxBitmap        m_backgroundBitmap;

    pxMediaObjectPanel*     m_mediaPanel;

DECLARE_EVENT_TABLE()
};

/*!
 * Forward declarations
 */

////@begin forward declarations
class pxFileDocumentTextCtrl;
class pxFileDocumentDescriptionTextCtrl;
////@end forward declarations

class pxMediaObjectView;
class pxMediaObjectDocument;

////@begin control identifiers
#define ID_MEDIAOBJECTPANEL 14550
#define ID_MEDIAOBJECTPANEL_FILENAME 14551
#define ID_MEDIAOBJECTPANEL_MIMETYPE 14553
#define ID_MEDIAOBJECTPANEL_IMPORT 14554
#define ID_MEDIAOBJECTPANEL_EXPORT 14555
#define ID_MEDIAOBJECTPANEL_OPEN 14556
#define ID_MEDIAOBJECTPANEL_DESCRIPTION 14557
#define SYMBOL_PXMEDIAOBJECTPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_PXMEDIAOBJECTPANEL_TITLE wxEmptyString
#define SYMBOL_PXMEDIAOBJECTPANEL_IDNAME ID_MEDIAOBJECTPANEL
#define SYMBOL_PXMEDIAOBJECTPANEL_SIZE wxSize(267, 185)
#define SYMBOL_PXMEDIAOBJECTPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * pxMediaObjectPanel class declaration
 */

class pxMediaObjectPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( pxMediaObjectPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxMediaObjectPanel();
    pxMediaObjectPanel( wxWindow* parent, wxWindowID id = SYMBOL_PXMEDIAOBJECTPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXMEDIAOBJECTPANEL_POSITION, const wxSize& size = SYMBOL_PXMEDIAOBJECTPANEL_SIZE, long style = SYMBOL_PXMEDIAOBJECTPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_PXMEDIAOBJECTPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXMEDIAOBJECTPANEL_POSITION, const wxSize& size = SYMBOL_PXMEDIAOBJECTPANEL_SIZE, long style = SYMBOL_PXMEDIAOBJECTPANEL_STYLE );

    /// Destructor
    ~pxMediaObjectPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Associates with the document, or resets validators
    /// if NULL
    void Associate(pxMediaObjectDocument* doc);

    void SetView(pxMediaObjectView* view) { m_view = view; }
    pxMediaObjectView* GetView() const { return m_view; }

    // Save any data from the view to the document. This may only be needed
    // if the view contains data not yet in the document, e.g. a text control.
    bool TransferDataToDocument(pxMediaObjectView* view);

    // Load any data from the document to the view. This may only be needed
    // if the document contains data not yet in the view, e.g. a text control.
    bool TransferDataToView(pxMediaObjectView* view);

////@begin pxMediaObjectPanel event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_MEDIAOBJECTPANEL_FILENAME
    void OnMediaObjectUpdateEnableIfWritable( wxUpdateUIEvent& event );

////@end pxMediaObjectPanel event handler declarations

////@begin pxMediaObjectPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxMediaObjectPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxMediaObjectPanel member variables
    pxFileDocumentTextCtrl* m_filenameCtrl;
    wxComboBox* m_mimeTypeCtrl;
    pxFileDocumentDescriptionTextCtrl* m_descriptionCtrl;
////@end pxMediaObjectPanel member variables

    pxMediaObjectDocument*  m_document;
    pxMediaObjectView*      m_view;
};

/*!
    @class pxMediaObjectDocumentData

  An object that can be passed to document creation to initialise it.

*/

class pxMediaObjectDocumentData: public pxFileDocumentData
{
DECLARE_CLASS(pxMediaObjectDocumentData)
public:
    pxMediaObjectDocumentData(const wxString& sourceFilename, bool external = false): pxFileDocumentData(sourceFilename, external) {}
};

/**
    @class pxMediaObjectImage

    A class for loading data from a media document into an image.

  **/

class pxMediaObjectImage: public pxCustomObject
{
    DECLARE_CLASS(pxMediaObjectImage)
public:
    pxMediaObjectImage(pxMediaObjectDocument* doc, const wxString& id,
        wxImage* image);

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

protected:
    wxString                m_pageId;
    pxMediaObjectDocument*  m_doc;
    wxImage*                m_image;
};


#endif
    // _PM_PMMEDIAOBJECT_H_

