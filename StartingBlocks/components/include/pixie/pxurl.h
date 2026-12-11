/////////////////////////////////////////////////////////////////////////////
// Name:        pxurl.h
// Purpose:     URL note
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxurl.h,v 1.3 2007/06/06 22:55:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMURL_H_
#define _PM_PMURL_H_

#include "pixie/pxdoctemplate.h"

class pxURLDescriptionTextCtrl;
class pxURLTextCtrl;
class pxURLPanel;

/*!
 * A URL document, allowing the user to click on a button
 * to show the web page, with optional notes.
 */

class pxURLDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxURLDocument)

public:
    /// Constructor. 
    pxURLDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pxURLDocument();

    // Clone the document
    virtual pxDocument* Clone(pxProject* project);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Unload the data from the document, to free up memory.
    virtual bool Unload();

    long SearchContent(const wxString& str, long searchFrom, int flags);

    // Generate the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    // Generate the HTML
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return pxPASTE_BEFORE; }

    /// Do we support tag editing, if tag mode is on project-wide?
    virtual bool SupportsTags() const { return true; }

// Accessors
    inline void SetText(const wxString& text) { m_text = text; }
    inline const wxString& GetText() const { return m_text; }

    inline void SetURL(const wxString& url) { m_url = url; }
    inline const wxString& GetURL() const { return m_url; }

    inline void SetFacename(const wxString& facename) { m_faceName = facename; }
    inline const wxString& GetFacename() const { return m_faceName; }

    inline void SetPointSize(int pointSize) { m_pointSize = pointSize; }
    inline int GetPointSize() const { return m_pointSize; }

    inline void SetFamily(int family) { m_family = family; }
    inline int GetFamily() const { return m_family; }

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_URL_ICON_ID); }

protected:
    wxString    m_text;         // Description text
    wxString    m_url;          // The URL
    wxString    m_faceName;     // Font facename
    int         m_pointSize;    // Font point size
    int         m_family;       // Font family
};

/*
 * Template to determine some behaviour for pxURLNoteDocuments.
 */

class pxURLNoteTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxURLNoteTemplate)

public:
    pxURLNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxURLNoteTemplate() {};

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
 * pxURLView represents a view onto the URL, title and description
 */

class pxURLView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxURLView)
public:
   pxURLView();
   ~pxURLView();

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
    virtual void RefreshAppearance() ;

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxToolBar* toolBar);

    /// The user has pressed the go (world image) button
    void OnGo(wxCommandEvent& event);

    void OnUpdateGo(wxUpdateUIEvent& event);

    pxURLPanel* GetURLPanel() { return m_urlPanel; }


protected:
    pxURLPanel*     m_urlPanel;

DECLARE_EVENT_TABLE()
};

/*
 * pxURLPanel: a container for the URL and description
 */

class pxURLPanel: public wxPanel
{
public:
    DECLARE_CLASS(pxURLPanel)

    pxURLPanel(wxWindow* parent, wxWindowID id);

// Accessors
    void SetURLTextCtrl(pxURLTextCtrl* textCtrl) { m_urlTextCtrl = textCtrl; }
    pxURLTextCtrl* GetURLTextCtrl() const { return m_urlTextCtrl; }

    void SetDescriptionTextCtrl(pxURLDescriptionTextCtrl* textCtrl) { m_descriptionTextCtrl = textCtrl; }
    pxURLDescriptionTextCtrl* GetDescriptionTextCtrl() const { return m_descriptionTextCtrl; }

    wxStaticText* GetURLLabel() const { return m_urlLabel; }
    wxStaticText* GetDescriptionLabel() const { return m_descriptionLabel; }
    wxBitmapButton* GetGoButton() const { return m_goButton; }

    void SetView(pxURLView* view) { m_view = view; }
    pxURLView* GetView() const { return m_view; }

// Events
    void OnSize(wxSizeEvent& event);

// Operations

    // Create the necessary windows for this view
    virtual bool CreateWindows();

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pxDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pxDocument* doc);

    /// Can be overridden to force layout
    virtual void DoPanelLayout();

protected:
    pxURLView*     m_view;

    wxBitmap        m_backgroundBitmap;

    pxURLDescriptionTextCtrl*  m_descriptionTextCtrl;
    pxURLTextCtrl*     m_urlTextCtrl;
    wxStaticText*   m_urlLabel;
    wxStaticText*   m_descriptionLabel;
    wxBitmapButton* m_goButton;

DECLARE_EVENT_TABLE()
};

/*
 * pxURLDescriptionTextCtrl: a kind of wxTextCtrl (or wxRichEditCtrl under Windows)
 */

class pxURLDescriptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxURLDescriptionTextCtrl)
public:
    pxURLDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * pxURLTextCtrl: a kind of wxTextCtrl (or wxRichEditCtrl under Windows)
 */

class pxURLTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxURLTextCtrl)
public:
    pxURLTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};



#endif
    // _PM_PMURL_H_

