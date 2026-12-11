/////////////////////////////////////////////////////////////////////////////
// Name:        wbsourceeditor.h
// Purpose:     Source code document/view classes
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-15
// RCS-ID:      $Id: wbsourceeditor.h,v 1.7 2007/02/17 08:01:10 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBSOURCEEDITOR_H_
#define _WB_WBSOURCEEDITOR_H_

#include "wx/splitter.h"

#include "guide/pmdoctemplate.h"
#include "guide/pmdocview.h"
#include "symbols.h"
#include "codeeditor.h"
#include "wbproxy.h"

/*!
 * A source document.
 */

class wbSourceEditorDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(wbSourceEditorDocument)

public:
 
    wbSourceEditorDocument(const wxString& name = wxEmptyString);
    ~wbSourceEditorDocument();

    // Init the document
    virtual bool CreateNewDocument();

    // Remove document from disk
    virtual bool RemoveFile();

    // Delete a document
    virtual bool DeleteDocument(int flags = pmDELETE_DOC_FORCE);

    // Save document to file, if necessary.
    virtual bool Save();

    // Load document from file, if necessary.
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

    /// Creates a suitable view object for this document.
    virtual pmView* CreateViewObject() const ;

    /// Create silently from given filename
    bool CreateFromFile(const wxString& filename);

    /// Check if the file has been updated externally
    bool CheckFileUpdated(const wxString& filename = wxEmptyString, bool suppressPromptForThisFile = false);

    /// Helper: prompt if it's necessary to reload, and there
    /// were modifications.
    bool PromptForReload();

    /// Clone the document.
    virtual pmDocument* Clone() ;

    /// Helper for Clone
    void CopyObject(const wbSourceEditorDocument& doc);

    /// Override Link to do proxy linking
    virtual bool Link(pmDocument* parent, pmDocument* insertAt = NULL);

    /// Override Unlink to do proxy unlinking
    virtual bool Unlink();

    /// After attaching, make sure the windows are created.
    virtual bool Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags = 0);

    /// Returns TRUE if this document can be pasted
    /// as a child of parent, and in front of insertAt (or appended to the
    /// end of parent's children if insertAt is NULL).
    virtual bool CanPaste(pmDocument* parent, pmDocument* insertAt) ;

    /// Returns TRUE if this document can be cut.
    virtual bool CanCut() ;

    /// Returns TRUE if the cut operation succeeded.
    virtual bool Cut() ;

    /// Returns TRUE if the delete operation succeeded.
    virtual bool Delete() ;

    /// Returns TRUE if the copy to clipboard operation succeeded.
    virtual bool Copy() ;

    /// Returns TRUE if the paste operation succeeded.
    virtual bool Paste(pmDocument* parent, pmDocument* insertAt) ;

    // Search a document, returning an integer >=0 if the string was found.
    // Eventually the return value, and searchFrom, will be used to allow
    // the UI to pinpoint where the string is in the document.
    // Note that the document cannot rely on it having a view at this point.

    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    // Get content from document, if necessary loading first.
    wxString GetContent() ;

// Accessors

    /// Return the name of a suitable small GIF icon representing this document
    /// in HTML output
    wxString GetSmallHTMLIconName() const { return wxT("text.gif"); }

    /// Data
    const wxString& GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

    /// Language
    const wxString& GetLanguage() const { return m_language; }
    void SetLanguage(const wxString& language) { m_language = language; }

    /// Sets the last-modified time
    void SetLastModified(const wxDateTime& date) { m_lastModified = date; }
    const wxDateTime& GetLastModified() const  { return m_lastModified; }

public:
    // Current visible position in file
    int         m_currentFilePos;
    // Current cursor position
    int         m_currentCursorPos;
    wxString    m_text;
    wxDateTime  m_lastModified;
    wxString    m_language;

protected:
};

/*!
 * Template to determine some behaviour for wbSourceEditorDocuments.
 */

class wbSourceEditorTemplate: public pmDocumentTemplate
{
DECLARE_CLASS(wbSourceEditorTemplate)

public:
    wbSourceEditorTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~wbSourceEditorTemplate() {};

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
 * wbSourceEditorView represents a dialog, to be viewed and edited.
 */

class wbDialogPanel;
class wbDialogScrolledWindow;
class wbSourceEditorCodeWindow;
class wxNotebook;

class wbSourceEditorView: public pmView
{
DECLARE_DYNAMIC_CLASS(wbSourceEditorView)
public:
   wbSourceEditorView();
   ~wbSourceEditorView();

// Operations (overridable)

    // Activate the view
    virtual bool Activate();

    // Deactivate the view
    virtual bool Deactivate(bool hideWindows) ;

    // Save any data from the view to the document. This may only be needed
    // if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pmDocument* doc);

    // Load any data from the document to the view. This may only be needed
    // if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pmDocument* doc);

    // Load file into view (not m_text data)
    bool LoadFileIntoView(pmDocument* doc);

    // Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container);

    // Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container);

    // Set the focus to the main content window
    virtual bool SetFocus();

    // Can this view import files?
    virtual bool CanImport() const { return TRUE; }

    // Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

    /// Show the properties for this view/document.
    virtual bool ShowProperties(wxWindow* window) ;

    /// Can we show properties for this view/document?
    virtual bool CanShowProperties() const { return true; }

// Implementation

    // Initialize the content-specific toolbar
    void InitToolBar(wxBestToolBar* toolBar);

    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);

    /// Intercept text modification
    void OnCodeUpdated(wxStyledTextEvent& event);

/*
    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
*/

    /// Expand all children
    void ExpandAllChildren(wbSourceEditorDocument* doc);

// Accessors

    // Find the text control that has the focus,
    // or the main text control if none.
    wxTextCtrl* GetFocusTextCtrl() const;

    // Returns the text control containing the generated code - cpp file.
    wbSourceEditorCodeWindow* GetCodeWindow() { return m_codeWindow; }

    // Are we responding to modification events in an editor?
    bool GetNoModify() const { return m_noModify; }
    void SetNoModify(bool mod) { m_noModify = mod; }

protected:

    // Don't respond to modification events if this is true
    bool                        m_noModify;
    wbSourceEditorCodeWindow*   m_codeWindow;

DECLARE_EVENT_TABLE()
};

// Helper class to suppress modification events
class wbNoModifySourceEditor
{
public:
    wbNoModifySourceEditor(wbSourceEditorView* view)
    {
        m_view = view;
        m_view->SetNoModify(TRUE);
    }
    ~wbNoModifySourceEditor()
    {
        m_view->SetNoModify(FALSE);
    }
private:
    wbSourceEditorView* m_view;
};

/*!
 * wbSourceEditorCodeWindow represents a page showing code
 * (.h, .cpp, XRC, ...) and a panel with a Copy to Clipboard
 * button.
 */

class wbSourceEditorCodeWindow: public wxPanel
{
DECLARE_CLASS(wbSourceEditorCodeWindow)
public:
    wbSourceEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        const wxString& lang,
#else
        int lang,
#endif
        wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wbSourceEditorCodeWindow();

    /// Initialise the windows.
    void CreateWindows(
#if wbUSE_EDITOR_SETTINGS
        const wxString& lang
#else
        int lang
#endif
        );

    /// Copies the text to the clipboard.
    void OnCopyToClipboard(wxCommandEvent& event);

    /// Saves the file.
    void OnSaveText(wxCommandEvent& event);
    void OnUpdateSaveText(wxUpdateUIEvent& event);

    /// Regenerates from scratch.
    void OnRegenerate(wxCommandEvent& event);

    /// Reloads the file.
    void OnReload(wxCommandEvent& event);

    /// Sets the code in the text control.
    void SetText(const wxString& text);

    /// Sets the filename.
    void SetFilename(const wxString& filename);

    /// Sets the document
    void SetDocument(wbSourceEditorDocument* doc) { m_doc = doc; }

    /// Gets the document
    wbSourceEditorDocument* GetDocument() const { return m_doc ; }

    /// Get text control
    wbCodeEditorCtrl* GetCodeCtrl() const { return m_codeCtrl; }

    /// Get filename control
    wxTextCtrl* GetFilenameCtrl() const { return m_filenameCtrl; }

    /// Save file if changed. Abort operation if returns FALSE.
    bool SaveIfModified(bool prompt = TRUE, bool allowCancel = TRUE);

/// Helpers
    
    // Load file using correct encoding
    bool DoLoad(const wxString& filename);

    // Save file using correct encoding
    bool DoSave(const wxString& filename);

protected:
    wbCodeEditorCtrl* m_codeCtrl;
    wxTextCtrl* m_filenameCtrl;
    wbSourceEditorDocument* m_doc;

DECLARE_EVENT_TABLE()
};

#define wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD   4000
#define wbID_SOURCE_EDITOR_RELOAD                   4001
#define wbID_SOURCE_EDITOR_SAVE                     4002
#define wbID_SOURCE_EDITOR_REGENERATE               4003
#define wbID_SOURCE_EDITOR_OPEN                     4004

/*!
 * wbSourceEditorCtrl
 * Specialised version of code editor control to
 * deal with modification notification
 */

class wbSourceEditorCtrl: public wbCodeEditorCtrl
{
DECLARE_CLASS(wbSourceEditorCtrl)
public:
    wbSourceEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
        const wxString& defaultLang,
#else
        int defaultLang,
#endif
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

// Event handlers

    void OnChar(wxKeyEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void OnIdle(wxIdleEvent& event);
//    void OnModified(wxStyledTextEvent& event);

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

// Operations

    void SetDocModified();

protected:

DECLARE_EVENT_TABLE()
};


#endif
    // _WB_WBSOURCEEDITOR_H_

