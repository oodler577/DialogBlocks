/////////////////////////////////////////////////////////////////////////////
// Name:        pxhtmldoc.h
// Purpose:     HTML document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-30
// RCS-ID:      $Id: pxhtmldoc.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMHTMLDOC_H_
#define _PM_PMHTMLDOC_H_

#include "pixie/pxdoctemplate.h"

class WXDLLEXPORT wxHtmlWindow;

/*!
 * An HTML document, that simply shows some HTML.
 */

class pxHTMLDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxHTMLDocument)

public:

    /// Constructor.
    pxHTMLDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pxHTMLDocument();

    /// Clone the document.
    virtual pxDocument* Clone(pxProject* project) ;

    /// Helper for Clone.
    void CopyObject(const pxHTMLDocument& doc);

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return true; }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream);

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Unload the data from the document, to free up memory.
    virtual bool Unload();

    /// Search a document, returning an integer >=0 if the string was found.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    /// Generate HTML for this document.
    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = false);

    /// Get content from document, if necessary loading first.
    wxString GetContent() ;

// Accessors

    /// Sets HTML text.
    inline void SetText(const wxString& text) { m_text = text; SetLoaded(true); }

    /// Gets the HTML text.
    inline const wxString& GetText() const { return m_text; }

    /// Sets the current path to set before displaying HTML.
    inline void SetCwd(const wxString& cwd) { m_cwd = cwd; }

    /// Gets the current path to set before displaying HTML.
    inline const wxString& GetCwd() const { return m_cwd; }

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_FOLDER_ICON_ID); }

    /// This is conceptually a folder. Note: this may be
    /// too project specific. It <it>is</it> a folder
    /// when the document represents a logical group in
    /// a project file; but maybe not in general.
    virtual bool IsFolder() const { return true; }

protected:
    wxString    m_text;         // Text stored temporarily, not if not being viewed
    wxString    m_cwd;
};

/*!
 * A non-saving HTML document, that simply shows some HTML.
 */

class pxHTMLDocumentNonPersistent: public pxHTMLDocument
{
DECLARE_DYNAMIC_CLASS(pxHTMLDocumentNonPersistent)

public:
    /// Constructor.
    pxHTMLDocumentNonPersistent(const wxString& name = wxEmptyString):
        pxHTMLDocument(name) {}

    /// Clone the document.
    virtual pxDocument* Clone() ;

// Accessors

protected:
};

/*!
 * Template to determine some behaviour for pxHTMLDocuments.
 */

class pxHTMLTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxHTMLTemplate)

public:
    /// Constructor.
    pxHTMLTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible);

    /// Destructor.
    ~pxHTMLTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pxDocument* PasteNewFromClipboard(pxDocument* parent) ;

    /// Returns true if we can paste a new document from the clipboard.
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) ;
};

/*!
 * pxHTMLView represents a series of textual notes.
 */

class pxHTMLView: public pxView
{
DECLARE_DYNAMIC_CLASS(pxHTMLView)
public:
    /// Constructor.
    pxHTMLView();

    /// Destructor.
    ~pxHTMLView();

// Operations (overridable)

    /// Activate the view.
    virtual bool Activate();

    /// Deactivate the view.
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

    /// Can this view import files?
    virtual bool CanImport() const { return false; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

// Implementation

    /// Find the text control that has the focus,
    /// or the main text control if none.
    wxWindow* GetFocusTextCtrl() const;

    /// Returns the HTML window.
    wxHtmlWindow* GetHtmlWindow() { return m_htmlWindow; }

protected:
    wxHtmlWindow*   m_htmlWindow;
DECLARE_EVENT_TABLE()
};

#endif
    // _PM_PMHTMLDOC_H_

