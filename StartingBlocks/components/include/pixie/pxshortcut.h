/////////////////////////////////////////////////////////////////////////////
// Name:        pxshortcut.h
// Purpose:     Program shortcut document
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-03
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSHORTCUT_H_
#define _PM_PMSHORTCUT_H_

#include "pixie/pxdoctemplate.h"

class pxShortcutDescriptionTextCtrl;
class pxShortcutTextCtrl;
class pxShortcutPanel;

/*!
 * A URL document, allowing the user to click on a button
 * to show the web page, with optional notes.
 */

class pxShortcutDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxShortcutDocument)
    friend class pxShortcutPanel;
public:
    /// Constructor. 
    pxShortcutDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pxShortcutDocument();

    // Clone the document
    virtual pxDocument* Clone(pxProject* project);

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

    /// Do we support tag editing, if tag mode is on project-wide?
    virtual bool SupportsTags() const { return true; }

// Accessors
    void SetText(const wxString& text) { m_text = text; }
    const wxString& GetText() const { return m_text; }

    void SetLocation(const wxString& location) { m_location = location; }
    const wxString& GetLocation() const { return m_location; }

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_SHORTCUT_ICON_ID); }

protected:
    wxString    m_text;         // Description text
    wxString    m_location;     // The location
};

/*
 * Template to determine some behaviour for pxShortcutNoteDocuments.
 */

class pxShortcutTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxShortcutTemplate)

public:
    pxShortcutTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxShortcutTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pxDocument* PasteNewFromClipboard(pxDocument* parent) ;
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) ;

    /// Determine if the given text is a URL or not (for pasting new note)
    bool IsTextURL(const wxString& url) const ;

};


/*
 * pxShortcutView represents a view onto the URL, title and description
 */

class pxShortcutView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxShortcutView)
public:
   pxShortcutView();
   ~pxShortcutView();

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

    /// Finish any editing so that it's safe to change the underlying data
    virtual bool FinishEditing() { return true; }

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance();

    void OnLaunch(wxCommandEvent& event);
    void OnUpdateLaunch(wxUpdateUIEvent& event);
    void OnBrowse(wxCommandEvent& event);

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxToolBar* toolBar);

    pxShortcutPanel* GetShortcutPanel() { return m_shortcutPanel; }

protected:
    wxBitmap        m_backgroundBitmap;

    pxShortcutPanel*     m_shortcutPanel;

DECLARE_EVENT_TABLE()
};

/*
 * pxShortcutDescriptionTextCtrl: a kind of wxTextCtrl
 */

class pxShortcutDescriptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxShortcutDescriptionTextCtrl)
public:
    pxShortcutDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * pxShortcutTextCtrl: a kind of wxTextCtrl
 */

class pxShortcutTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxShortcutTextCtrl)
public:
    pxShortcutTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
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
class pxShortcutTextCtrl;
class pxShortcutDescriptionTextCtrl;
////@end forward declarations

class pxShortcutView;
class pxShortcutDocument;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SHORTCUT_PANEL 14500
#define ID_SHORTCUT_LOCATION 14502
#define ID_TOOL_PROPERTIES_LOCATION_BROWSE 14503
#define ID_SHORTCUT_LAUNCH 14501
#define ID_SHORTCUT_DESCRIPTION 14504
#define SYMBOL_PXSHORTCUTPANEL_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXSHORTCUTPANEL_TITLE wxEmptyString
#define SYMBOL_PXSHORTCUTPANEL_IDNAME ID_SHORTCUT_PANEL
#define SYMBOL_PXSHORTCUTPANEL_SIZE wxSize(267, 185)
#define SYMBOL_PXSHORTCUTPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * pxShortcutPanel class declaration
 */

class pxShortcutPanel: public wxPanel
{    
    DECLARE_CLASS( pxShortcutPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxShortcutPanel( );
    pxShortcutPanel( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    /// Associates with the document, or resets validators
    /// if NULL
    void Associate(pxShortcutDocument* doc);

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    bool TransferDataToDocument(pxShortcutView* view);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    bool TransferDataToView(pxShortcutView* view);

////@begin pxShortcutPanel event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LOCATION_BROWSE
    void OnToolPropertiesLocationBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUT_LAUNCH
    void OnShortcutLaunchClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUT_LAUNCH
    void OnShortcutLaunchUpdate( wxUpdateUIEvent& event );

////@end pxShortcutPanel event handler declarations

////@begin pxShortcutPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxShortcutPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    void SetView(pxShortcutView* view) { m_view = view; }
    pxShortcutView* GetView() const { return m_view; }

////@begin pxShortcutPanel member variables
    pxShortcutTextCtrl* m_location;
    pxShortcutDescriptionTextCtrl* m_description;
////@end pxShortcutPanel member variables

    pxShortcutDescriptionTextCtrl* GetDescriptionCtrl() { return m_description; }
    pxShortcutTextCtrl* GetLocationCtrl() { return m_location; }

    pxShortcutView* m_view;
};

#endif
    // _PM_PMSHORTCUT_H_

