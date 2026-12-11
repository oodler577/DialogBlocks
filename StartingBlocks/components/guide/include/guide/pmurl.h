/////////////////////////////////////////////////////////////////////////////
// Name:        pmurl.h
// Purpose:     URL note
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmurl.h,v 1.3 2007/06/06 22:55:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMURL_H_
#define _PM_PMURL_H_

#include "guide/pmdoctemplate.h"

class pmURLDescriptionTextCtrl;
class pmURLTextCtrl;
class pmURLPanel;

/*!
 * A URL document, allowing the user to click on a button
 * to show the web page, with optional notes.
 */

class pmURLDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmURLDocument)

public:
    /// Constructor. 
    pmURLDocument(const wxString& name = wxEmptyString, const wxString& descr = wxEmptyString);

    /// Destructor.
    ~pmURLDocument();

    // Clone the document
    virtual pmDocument* Clone();

    /// Init the document
    virtual bool CreateNewDocument();

    /// Remove document from disk
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save();

    // Save document to file, if necessary.
    virtual bool DoSave(const wxString& filename);

    /// Load document from file, if necessary.
    virtual bool Load();

    long SearchContent(const wxString& str, long searchFrom, int flags);

    // Generate the heading using the note name
    virtual bool GenerateHTMLHeading(wxTextOutputStream& stream);

    // Generate the HTML
    virtual bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* WXUNUSED(childDoc)) { return pmPASTE_BEFORE; }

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
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_URL_ICON_ID); }

protected:
    wxString    m_text;         // Description text
    wxString    m_url;          // The URL
    wxString    m_faceName;     // Font facename
    int         m_pointSize;    // Font point size
    int         m_family;       // Font family
};

/*
 * Template to determine some behaviour for pmURLNoteDocuments.
 */

class pmURLNoteTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmURLNoteTemplate)

public:
    pmURLNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pmURLNoteTemplate() {};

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
 * pmURLView represents a view onto the URL, title and description
 */

class pmURLView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmURLView)
public:
   pmURLView();
   ~pmURLView();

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
    virtual void RefreshAppearance() ;

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxBestToolBar* toolBar);

    /// The user has pressed the go (world image) button
    void OnGo(wxCommandEvent& event);

    void OnUpdateGo(wxUpdateUIEvent& event);

    pmURLPanel* GetURLPanel() { return m_urlPanel; }


protected:
    pmURLPanel*     m_urlPanel;

DECLARE_EVENT_TABLE()
};

/*
 * pmURLPanel: a container for the URL and description
 */

class pmURLPanel: public wxPanel
{
public:
    DECLARE_CLASS(pmURLPanel)

    pmURLPanel(wxWindow* parent, wxWindowID id);

// Accessors
    void SetURLTextCtrl(pmURLTextCtrl* textCtrl) { m_urlTextCtrl = textCtrl; }
    pmURLTextCtrl* GetURLTextCtrl() const { return m_urlTextCtrl; }

    void SetDescriptionTextCtrl(pmURLDescriptionTextCtrl* textCtrl) { m_descriptionTextCtrl = textCtrl; }
    pmURLDescriptionTextCtrl* GetDescriptionTextCtrl() const { return m_descriptionTextCtrl; }

    wxStaticText* GetURLLabel() const { return m_urlLabel; }
    wxStaticText* GetDescriptionLabel() const { return m_descriptionLabel; }
    wxBitmapButton* GetGoButton() const { return m_goButton; }

    void SetView(pmURLView* view) { m_view = view; }
    pmURLView* GetView() const { return m_view; }

// Events
    void OnSize(wxSizeEvent& event);

// Operations

    // Create the necessary windows for this view
    virtual bool CreateWindows();

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc);

    /// Can be overridden to force layout
    virtual void DoPanelLayout();

protected:
    pmURLView*     m_view;

    wxBitmap        m_backgroundBitmap;

    pmURLDescriptionTextCtrl*  m_descriptionTextCtrl;
    pmURLTextCtrl*     m_urlTextCtrl;
    wxStaticText*   m_urlLabel;
    wxStaticText*   m_descriptionLabel;
    wxBitmapButton* m_goButton;

DECLARE_EVENT_TABLE()
};

/*
 * pmURLDescriptionTextCtrl: a kind of wxTextCtrl (or wxRichEditCtrl under Windows)
 */

class pmURLDescriptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmURLDescriptionTextCtrl)
public:
    pmURLDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * pmURLTextCtrl: a kind of wxTextCtrl (or wxRichEditCtrl under Windows)
 */

class pmURLTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmURLTextCtrl)
public:
    pmURLTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};



#endif
    // _PM_PMURL_H_

