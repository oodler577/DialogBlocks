/////////////////////////////////////////////////////////////////////////////
// Name:        pmhtmldoc.h
// Purpose:     HTML document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-30
// RCS-ID:      $Id: pmhtmldoc.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMHTMLDOC_H_
#define _PM_PMHTMLDOC_H_

#include "guide/pmdoctemplate.h"

class WXDLLEXPORT wxHtmlWindow;

/*!
 * An HTML document, that simply shows some HTML.
 */

class pmHTMLDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmHTMLDocument)

public:

    /// Constructor.
    pmHTMLDocument(const wxString& name = wxEmptyString);

    /// Destructor.
    ~pmHTMLDocument();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Helper for Clone.
    void CopyObject(const pmHTMLDocument& doc);

    /// Init the document.
    virtual bool CreateNewDocument();

    /// Remove document from disk.
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save();

    // Save document to file
    virtual bool DoSave(const wxString& filename);

    /// Load document from file, if necessary.
    virtual bool Load();

    /// Search a document, returning an integer >=0 if the string was found.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    /// Generate HTML for this document.
    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    /// Get content from document, if necessary loading first.
    wxString GetContent() ;

// Accessors

    /// Sets HTML text.
    inline void SetText(const wxString& text) { m_text = text; SetLoaded(TRUE); }

    /// Gets the HTML text.
    inline const wxString& GetText() const { return m_text; }

    /// Sets the current path to set before displaying HTML.
    inline void SetCwd(const wxString& cwd) { m_cwd = cwd; }

    /// Gets the current path to set before displaying HTML.
    inline const wxString& GetCwd() const { return m_cwd; }

    /// Returns the name of a suitable small GIF icon representing this document
    /// in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_FOLDER_ICON_ID); }

    /// This is conceptually a folder. Note: this may be
    /// too project specific. It <it>is</it> a folder
    /// when the document represents a logical group in
    /// a project file; but maybe not in general.
    virtual bool IsFolder() { return TRUE; }

protected:
    wxString    m_text;         // Text stored temporarily, not if not being viewed
    wxString    m_cwd;
};

/*!
 * A non-saving HTML document, that simply shows some HTML.
 */

class pmHTMLDocumentNonPersistent: public pmHTMLDocument
{
DECLARE_DYNAMIC_CLASS(pmHTMLDocumentNonPersistent)

public:
    /// Constructor.
    pmHTMLDocumentNonPersistent(const wxString& name = wxEmptyString):
        pmHTMLDocument(name) {}

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Init the document.
    virtual bool CreateNewDocument();

// Accessors

protected:
};

/*!
 * Template to determine some behaviour for pmHTMLDocuments.
 */

class pmHTMLTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmHTMLTemplate)

public:
    /// Constructor.
    pmHTMLTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible);

    /// Destructor.
    ~pmHTMLTemplate() {};

// Operations

    /// Override to determine whether this object can be pasted from the clipboard.
    /// N.B. add templates in the order they should have a crack at the clipboard,
    /// e.g. URL note first, then text note.
    /// If it can be pasted, create the new document and read in the data from
    /// the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;

    /// Returns TRUE if we can paste a new document from the clipboard.
    virtual bool CanPasteNewFromClipboard() ;
};

/*!
 * pmHTMLView represents a series of textual notes.
 */

class pmHTMLView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmHTMLView)
public:
    /// Constructor.
    pmHTMLView();

    /// Destructor.
    ~pmHTMLView();

// Operations (overridable)

    /// Activate the view.
    virtual bool Activate();

    /// Deactivate the view.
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

    /// Can this view import files?
    virtual bool CanImport() const { return FALSE; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

// Implementation

    /// Find the text control that has the focus,
    /// or the main text control if none.
    wxTextCtrl* GetFocusTextCtrl() const;

    /// Returns the HTML window.
    wxHtmlWindow* GetHtmlWindow() { return m_htmlWindow; }

protected:
    wxHtmlWindow*   m_htmlWindow;
DECLARE_EVENT_TABLE()
};

#endif
    // _PM_PMHTMLDOC_H_

