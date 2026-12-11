/////////////////////////////////////////////////////////////////////////////
// Name:        pmtextfolder.h
// Purpose:     Text folder document and view
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-22
// RCS-ID:      $Id: pmtextfolder.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMTEXTFOLDER_H_
#define _PM_PMTEXTFOLDER_H_

#include "guide/pmdoctemplate.h"
#include "guide/pmfolder.h"

// Use some classes from pmtextnote.h
class pmTextNoteCtrl;

/*!
 * A text note folder document.
 */

class pmTextFolderDocument: public pmFolderDocument
{
DECLARE_DYNAMIC_CLASS(pmTextFolderDocument)

public:
 
    pmTextFolderDocument(const wxString& name = wxEmptyString);
    ~pmTextFolderDocument();

    /// Init the document
    virtual bool CreateNewDocument();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Remove document from disk
    virtual bool RemoveFile();

    /// Save document to file, if necessary.
    virtual bool Save();

    // Save document to file, if necessary.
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

// Accessors
    inline void SetText(const wxString& text) { m_text = text; }
    inline const wxString& GetText() const { return m_text; }

    inline void SetFacename(const wxString& facename) { m_faceName = facename; }
    inline const wxString& GetFacename() const { return m_faceName; }

    inline void SetPointSize(int pointSize) { m_pointSize = pointSize; }
    inline int GetPointSize() const { return m_pointSize; }

    inline void SetFamily(int family) { m_family = family; }
    inline int GetFamily() const { return m_family; }

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_FOLDER_ICON_ID); }

protected:
    wxString    m_text;         // Text stored temporarily, not if not being viewed
    wxString    m_faceName;     // Font facename
    int         m_pointSize;    // Font point size
    int         m_family;       // Font family
};

/*!
 * Template to determine some behaviour for pmTextFolderDocuments.
 */

class pmTextFolderTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(pmTextFolderTemplate)

public:
    pmTextFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pmTextFolderTemplate() {};

// Operations
};

/*!
 * pmTextFolderView represents a series of textual notes.
 */

class pmTextFolderView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmTextFolderView)
public:
   pmTextFolderView();
   ~pmTextFolderView();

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

#endif
    // _PM_PMTEXTFOLDER_H_

