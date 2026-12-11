/////////////////////////////////////////////////////////////////////////////
// Name:        pmtextnote.h
// Purpose:     Text note document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmtextnote.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMTEXTNOTE_H_
#define _PM_PMTEXTNOTE_H_

#include "guide/pmdoctemplate.h"

class pmTextNoteCtrl;

/*!
 * A simple text note document.
 */

class pmTextNoteDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmTextNoteDocument)

public:
 
    pmTextNoteDocument(const wxString& name = wxEmptyString);
    ~pmTextNoteDocument();

    /// Init the document
    virtual bool CreateNewDocument();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Remove document from disk
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save();

    // Save document to file
    virtual bool DoSave(const wxString& filename);

    /// Load document from file, if necessary.
    virtual bool Load();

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

    /// Search a document, returning an integer >=0 if the string was found.
    /// Eventually the return value, and searchFrom, will be used to allow
    /// the UI to pinpoint where the string is in the document.
    /// Note that the document cannot rely on it having a view at this point.

    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    /// Get content from document, if necessary loading first.
    wxString GetContent() ;

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pmPasteType GetPastePreference(pmDocument* WXUNUSED(childDoc)) { return pmPASTE_BEFORE; }

// Accessors
    inline void SetText(const wxString& text) { m_text = text; }
    inline const wxString& GetText() const { return m_text; }

    inline void SetFacename(const wxString& facename) { m_faceName = facename; }
    inline const wxString& GetFacename() const { return m_faceName; }

    inline void SetPointSize(int pointSize) { m_pointSize = pointSize; }
    inline int GetPointSize() const { return m_pointSize; }

    inline void SetFamily(int family) { m_family = family; }
    inline int GetFamily() const { return m_family; }

    inline void SetInsertionPoint(long p) { m_insertionPoint = p; }
    inline long GetInsertionPoint() const { return m_insertionPoint; }

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_TEXT_ICON_ID); }

protected:
    wxString    m_text;         // Text stored temporarily, not if not being viewed
    wxString    m_faceName;     // Font facename
    int         m_pointSize;    // Font point size
    int         m_family;       // Font family
    long        m_insertionPoint; // Insertion point
};

/*!
 * Template to determine some behaviour for pmTextNoteDocuments.
 */

class pmTextNoteTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmTextNoteTemplate)

public:
    pmTextNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pmTextNoteTemplate() {};

// Operations

    // Override to determine whether this object can be pasted from the clipboard.
    // N.B. add templates in the order they should have a crack at the clipboard,
    // e.g. URL note first, then text note.
    // If it can be pasted, create the new document and read in the data from
    // the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard() ;
    virtual bool CanPasteNewFromClipboard() ;
};

/*!
 * pmTextNoteView represents a series of textual notes.
 */

class pmTextNoteView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmTextNoteView)
public:
   pmTextNoteView();
   ~pmTextNoteView();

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

    /// Can this view import files?
    virtual bool CanImport() const { return TRUE; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

    //// Called when the view's appearance has been changed and needs refreshing
    virtual void RefreshAppearance() ;

// Implementation

    /// Initialize the content-specific toolbar
    void InitToolBar(wxBestToolBar* toolBar);

    /// The user has selected a new point size
    void OnPointSize(wxCommandEvent& event);

    /// The user has selected a new facename
    void OnFacename(wxCommandEvent& event);

/*
    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
*/

    /// Find the text control that has the focus,
    /// or the main text control if none.
    wxTextCtrl* GetFocusTextCtrl() const;

    wxTextCtrl* GetTextCtrl() { return m_textCtrl; }

    inline wxStringList& GetFacenames() { return (wxStringList&) m_faceNames; }

protected:
    wxBitmap    m_backgroundBitmap;
    wxComboBox* m_pointSizeComboBox;
    wxComboBox* m_facenameComboBox;
    wxTextCtrl* m_textCtrl;

    //// The available facenames
    wxStringList    m_faceNames;

DECLARE_EVENT_TABLE()
};

/*!
 * pmTextNoteCtrl: a kind of wxTextCtrl, used by pmTextNoteView.
 */

class pmTextNoteCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmTextNoteCtrl)
public:
    pmTextNoteCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    void OnChar(wxKeyEvent& event);
    void OnCut(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

#if 0
/*
 * pmTextPanel: a container for the text control
 */

class pmTextPanel: public wxPanel
{
public:
    pmTextPanel(wxWindow* parent, wxWindowID id);

    void SetView(pmTextNoteView* view) { m_view = view; }
    pmTextNoteView* GetView() const { return m_view; }

    void OnSize(wxSize& event);
    void OnEraseBackground(wxEraseEvent& event);

protected:
    pmTextNoteView*     m_view;

DECLARE_EVENT_TABLE()
};
#endif

#endif
    // _PM_PMTEXTNOTE_H_

