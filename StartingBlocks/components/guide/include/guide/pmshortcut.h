/////////////////////////////////////////////////////////////////////////////
// Name:        pmshortcut.h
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

#include "guide/pmdoctemplate.h"

class pmShortcutDescriptionTextCtrl;
class pmShortcutTextCtrl;
class pmShortcutPanel;

/*!
 * A URL document, allowing the user to click on a button
 * to show the web page, with optional notes.
 */

class pmShortcutDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmShortcutDocument)
    friend class pmShortcutPanel;
public:
    /// Constructor. 
    pmShortcutDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pmShortcutDocument();

    // Clone the document
    virtual pmDocument* Clone();

    /// Init the document
    virtual bool CreateNewDocument();

    /// Remove document from disk
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save();

    /// Load document from file, if necessary.
    virtual bool Load();

    /// Create silently from given filename
    virtual bool CreateFromFile(const wxString& filename);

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

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* WXUNUSED(childDoc)) { return pmPASTE_BEFORE; }

    long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

// Accessors
    inline void SetText(const wxString& text) { m_text = text; }
    inline const wxString& GetText() const { return m_text; }
#if 0
    inline void SetLocation(const wxString& location) { m_location = location; }
    inline const wxString& GetLocation() const { return m_location; }
#endif
    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_SHORTCUT_ICON_ID); }

protected:
    wxString    m_text;         // Description text
    //wxString    m_location;     // The location
};

/*
 * Template to determine some behaviour for pmShortcutNoteDocuments.
 */

class pmShortcutTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmShortcutTemplate)

public:
    pmShortcutTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pmShortcutTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;
    virtual bool CanPasteNewFromClipboard() ;

    /// Determine if the given text is a URL or not (for pasting new note)
    bool IsTextURL(const wxString& url) const ;

};


/*
 * pmShortcutView represents a view onto the URL, title and description
 */

class pmShortcutView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmShortcutView)
public:
   pmShortcutView();
   ~pmShortcutView();

// Accessors

// Operations (overridable)

    /// Activate the view
    virtual bool Activate();

    /// Deactivate the view
    virtual bool Deactivate(bool hideWindows) ;

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc);

    /// Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container);

    /// Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container);

    /// Set the focus to the main content window
    virtual bool SetFocus();

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance();

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxBestToolBar* toolBar);

    pmShortcutPanel* GetShortcutPanel() { return m_shortcutPanel; }

protected:
    wxBitmap        m_backgroundBitmap;

    pmShortcutPanel*     m_shortcutPanel;

DECLARE_EVENT_TABLE()
};

/*
 * pmShortcutDescriptionTextCtrl: a kind of wxTextCtrl
 */

class pmShortcutDescriptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmShortcutDescriptionTextCtrl)
public:
    pmShortcutDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * pmShortcutTextCtrl: a kind of wxTextCtrl
 */

class pmShortcutTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmShortcutTextCtrl)
public:
    pmShortcutTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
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
class pmShortcutTextCtrl;
class pmShortcutDescriptionTextCtrl;
////@end forward declarations

class pmShortcutView;
class pmShortcutDocument;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WCSHORTCUTPANEL_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WCSHORTCUTPANEL_TITLE _T("")
#define SYMBOL_WCSHORTCUTPANEL_IDNAME ID_SHORTCUT_PANEL
#define SYMBOL_WCSHORTCUTPANEL_SIZE wxSize(400, 300)
#define SYMBOL_WCSHORTCUTPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * pmShortcutPanel class declaration
 */

class pmShortcutPanel: public wxPanel
{    
    DECLARE_CLASS( pmShortcutPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pmShortcutPanel( );
    pmShortcutPanel( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU );

    /// Creates the controls and sizers
    void CreateControls();

    /// Associates with the document, or resets validators
    /// if NULL
    void Associate(pmShortcutDocument* doc);

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    bool TransferDataToDocument(pmShortcutView* view);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    bool TransferDataToView(pmShortcutView* view);

////@begin pmShortcutPanel event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUT_LAUNCH
    void OnShortcutLaunchClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUT_LAUNCH
    void OnShortcutLaunchUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LOCATION_BROWSE
    void OnToolPropertiesLocationBrowseClick( wxCommandEvent& event );

////@end pmShortcutPanel event handler declarations

////@begin pmShortcutPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pmShortcutPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

    void SetView(pmShortcutView* view) { m_view = view; }
    pmShortcutView* GetView() const { return m_view; }

////@begin pmShortcutPanel member variables
    pmShortcutTextCtrl* m_location;
    pmShortcutDescriptionTextCtrl* m_description;
    /// Control identifiers
    enum {
        ID_SHORTCUT_PANEL = 14500,
        ID_SHORTCUT_LAUNCH = 14501,
        ID_SHORTCUT_LOCATION = 14502,
        ID_TOOL_PROPERTIES_LOCATION_BROWSE = 14503,
        ID_SHORTCUT_DESCRIPTION = 14504
    };
////@end pmShortcutPanel member variables

    pmShortcutDescriptionTextCtrl* GetDescriptionCtrl() { return m_description; }
    pmShortcutTextCtrl* GetLocationCtrl() { return m_location; }

    pmShortcutView* m_view;
};

#ifdef __WXMSW__

/*
http://codeguru.earthweb.com/shell/gettingshortcuts.shtml

I saw Michael Taupitz's idea of creating Links (shortcuts) and I
realized that there are many times when we stumble across a link
in command prompt mode and we have no idea what this .lnk file points to.

Here's a function I wrote which returns the Target and Arguments of a .lnk
file in a wxString. Hope you find it helpful.
*/

wxString pmGetShortcutTarget(const wxString& LinkFileName);
#endif

#endif
    // _PM_PMSHORTCUT_H_

