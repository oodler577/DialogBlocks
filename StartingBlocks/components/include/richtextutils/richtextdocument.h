/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdocument.h
// Purpose:     Base rich text document class with some common functionality.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTDOCUMENT_H_
#define _ANTHEMION_RICHTEXTDOCUMENT_H_

#include "pixie/pxdoctemplate.h"
#include "pixie/pxtextnote.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextutils.h"
#include "uiutils/widgets.h"

class pxRichTextEditorCtrl;
class pxRichTextDocumentContainerWindow;
class pxRichTextProject;

/*!
   @class pxRichTextDocument
   
   A base rich text document.
 */

class pxRichTextDocument: public pxTextNoteDocument
{
public:
    DECLARE_CLASS(pxRichTextDocument)
 
    pxRichTextDocument(const wxString& name = wxEmptyString);
    //pxRichTextDocument(const pxRichTextDocument& doc);
    ~pxRichTextDocument();

    /// Copy object
    void Copy(const pxRichTextDocument& doc);

    /// Load into a buffer
    virtual bool LoadIntoBuffer(wxRichTextBuffer& buffer, int* conversionCount = NULL) const;
    virtual bool LoadIntoBuffer(wxRichTextBuffer& buffer, const wxString& text) const;

    /// Save buffer to text
    virtual bool SaveFromBuffer(wxRichTextBuffer& buffer);

    /// Unload the data from the document, to free up memory.
    virtual bool Unload();

    /// Do processing just after loading the buffer from the document storage
    virtual void ProcessBufferAfterLoading(wxRichTextBuffer& buffer) const {}

    /// Do processing just before saving the buffer to the document storage
    virtual void ProcessBufferBeforeSaving(wxRichTextBuffer& buffer) const {}

    /// Might we modify the buffer on saving? If so, we may need to make a temporary
    /// copy of the buffer.
    virtual bool MayModifyBufferOnSaving(wxRichTextBuffer& buffer) const { return false; }

    /// Merge the source sheet with the internal merged sheet.
    virtual bool MergeStyleSheet(wxRichTextStyleSheet* sourceSheet);

    /// Merge automatic styles from the control into the local style sheet.
    virtual bool MergeAutomaticStyles(wxRichTextStyleSheet* richTextCtrlSheet);

    /// Remove unused automatic styles
    virtual int PurgeUnusedAutomaticStyles();

    /// Get or calculate the word count
    virtual int GetOrCalculateWordCount(const wxString& paragraphsToExclude, int& charCount, bool onlyIfFast = false, bool forceRecount = false, bool countFootnotes = false);

    /// Should we count footnotes? Override in derived classes.
    virtual bool GetCountFootnotes() const { return false; }

    /// Paragraphs to exclude. Override in derived classes.
    virtual wxString GetParagraphsToExclude() const { return wxEmptyString; }

    /// Search a document, returning an integer >=0 if the string was found.
    /// Eventually the return value, and searchFrom, will be used to allow
    /// the UI to pinpoint where the string is in the document.
    /// Note that the document cannot rely on it having a view at this point.
    virtual long SearchContent(const wxString& str, long searchFrom, int flags);

    // Search content, but used cached content string if not empty
    long DoSearchContent(const wxString& str, long searchFrom, int flags, wxString& contentCache);

    /// Search buffer
    long SearchBuffer(const wxString& str, long searchFrom, int flags, wxString& contentCache, wxRichTextBuffer& buffer);

    // Search footnotes, returning the position of a matching footnote.
    virtual long SearchFootnotes(int objectIdx, const wxString& str, long searchFrom, int flags);

    /// Search for a matching footnote from this point in the (top-level) buffer.
    /// We return the buffer position, not within the footnote, since we intend to simply
    /// flag up that the footnote contains a match.
    virtual long DoSearchFootnotes(const wxString& str, long searchFrom, int flags, wxRichTextBuffer& buffer);

    /// Search within text editor objects: for text sections, only 1, but may be multiple
    /// objects for a fixed page document.
    virtual long SearchContentObject(int WXUNUSED(objectIdx), const wxString& str, long searchFrom, int flags) { return SearchContent(str, searchFrom, flags); }

    /// Gets the number of text objects in the document. If includeEmbeddedObjects is @true,
    /// objects such as footnotes will be included.
    virtual int GetContentObjectCount() { return 1; }

    /// Gets the number of sub-objects for this document, e.g. footnotes.
    virtual int GetContentSubObjectCount(int WXUNUSED(object)) { return 0; }

    /// Is this object editable as text?
    virtual bool IsObjectEditableAsText(int WXUNUSED(object)) const { return true; }

    // This set of functions allows the application to cycle through 'important' objects:
    // for example, the summary for a storyboard card and not all the other fields in the card,
    // making navigation between cards more practical.

    /// Get the number of major objects
    virtual int GetMajorContentObjectCount() { return GetContentObjectCount(); }
    virtual int IsMajorObjectEditableAsText(int object) const { return IsObjectEditableAsText(object); }

// Accessors

    // Cached word count. -1 if the count has become invalid.
    void SetWordCount(int count) { m_wordCount = count; }
    int GetWordCount() const { return m_wordCount; }

    // Cached character count. -1 if the count has become invalid.
    void SetCharacterCount(int count) { m_characterCount = count; }
    int GetCharacterCount() const { return m_characterCount; }

    /// Get the appropriate document-local style sheet. This may be the merged
    /// sheet, or maybe the source style sheet if we don't have a per-document sheet.
    virtual wxRichTextStyleSheet* GetLocalStyleSheet() const = 0;

    /// Get the appropriate 'source' style sheet, i.e. the one that is user editable.
    /// We don't modify the source style sheet except by editing the source style sheet explicitly.
    virtual wxRichTextStyleSheet* GetSourceStyleSheet() const = 0;

    /// Contains automatic styles + source ('appropriate') style sheet
    wxRichTextStyleSheet* GetMergedStyleSheet() const { return m_mergedStyleSheet; }

    /// The name for the style that's most recently been applied
    const wxString& GetCurrentStyleSheetName() const { return m_currentStyleSheetName; }
    void SetCurrentStyleSheetName(const wxString& name) { m_currentStyleSheetName = name; }

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_TEXT_ICON_ID); }

    /// Returns a paste type if this doc has a preference about how the child doc
    /// is pasted
    virtual pxPasteType GetPastePreference(pxDocument* WXUNUSED(childDoc)) { return pxPASTE_BEFORE; }

    /// Get content from document, if necessary loading first.
    // virtual wxString GetContent() ;

    /// Get the rich-text specific project pointer
    pxRichTextProject* GetRichTextProject() const;

    /// Faster alternative to XML storage in m_text
    wxRichTextBinaryStorage& GetBinaryStorage() { return m_binaryStorage; }
    const wxRichTextBinaryStorage& GetBinaryStorage() const { return m_binaryStorage; }

#if 0
    /// Whether to always save as binary
    static bool GetAlwaysSaveAsBinary() { return sm_alwaysSaveAsBinary; }
    static void SetAlwaysSaveAsBinary(bool b) { sm_alwaysSaveAsBinary = b; }
#endif

    /// Is the content (XML or binary) valid?
    bool IsContentValid() const { return !m_text.IsEmpty() || m_binaryStorage.IsOk(); }

    /// Current version of the buffer. 1 = original RTC, 2 = RTC2
    int GetBufferVersion() const { return m_bufferVersion; }
    void SetBufferVersion(int ver) { m_bufferVersion = ver; }

    /// Cached buffer for speeding up processes such as search and inspection
    wxRichTextBuffer& GetCacheBuffer() { return m_cacheBuffer; }

    /// Is the cache buffer valid?
    bool GetCacheBufferValid() const { return m_cacheBufferValid; }
    void SetCacheBufferValid(bool b) { m_cacheBufferValid = b; }

    /// Invalidate the cache and clear the buffer if necessary
    virtual void InvalidateCacheBuffer();

    /// Load the cache buffer, but not if already loaded and force is false.
    virtual bool LoadCacheBuffer(bool force = false);

protected:

    // Contains automatic styles + source ('appropriate') style sheet
    wxRichTextStyleSheet*   m_mergedStyleSheet;

    wxString                m_currentStyleSheetName;

    // Cached word count. -1 if the count has become invalid.
    int                     m_wordCount;
    int                     m_characterCount;

    // Faster alternative to XML storage in m_text
    wxRichTextBinaryStorage m_binaryStorage;

    // Current version of the buffer. 1 = original RTC, 2 = RTC2
    int                     m_bufferVersion;

    // Cached buffer for speeding up processes such as search and inspection
    wxRichTextBuffer        m_cacheBuffer;

    // Is the cached buffer valid?
    bool                    m_cacheBufferValid;

    // Whether to always save as binary
    // static bool             sm_alwaysSaveAsBinary;
};

/*!
   @class pxRichTextDocumentTemplate
   
   Template to determine some behaviour for rich text documents.
 */

class pxRichTextDocumentTemplate: public pxDocumentTemplate
{
DECLARE_CLASS(pxRichTextDocumentTemplate)

public:
    pxRichTextDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension);
    ~pxRichTextDocumentTemplate() {};

// Operations

    // Override to determine whether this object can be pasted from the clipboard.
    // N.B. add templates in the order they should have a crack at the clipboard,
    // e.g. URL note first, then text note.
    // If it can be pasted, create the new document and read in the data from
    // the clipboard; otherwise return NULL.
    virtual pmDocument* PasteNewFromClipboard(pxDocument* parent) ;
    virtual bool CanPasteNewFromClipboard(pxDocument* parent) ;
};

/*!
   @class pxRichTextDocumentView
   
   The view for the rich text document.
 */

class pxRichTextDocumentView: public pxView
{
public:
   DECLARE_CLASS(pxRichTextDocumentView)
   
   pxRichTextDocumentView(const wxString& name = wxEmptyString);
   ~pxRichTextDocumentView();

// Operations (overridable)

    /// Apply content to the control.
    virtual bool SetRichText(/* wxString& text, */ bool restoreInsertionPoint);

#if 0
    /// Get the rich text from the control.
    virtual wxString GetRichText();
#endif

// Implementation

    /// Activate the view
    virtual bool Activate();

    /// Deactivate the view
    virtual bool Deactivate(int flags) ;

    /// Returns the rich text container.
    pxRichTextDocumentContainerWindow* GetRichTextContainerWindow() const { return m_richTextContainerWindow; }

    /// Returns the rich text container that is the parent of the rich text container,
    /// in case permanent and transient containers are both used.
    virtual wxRichTextEditorContainerWindow* GetActualRichTextContainerWindow() const;

    /// Returns the rich text control.
    virtual wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }

    /// Find the text control that has the focus,
    /// or the main text control if none.
    wxWindow* GetFocusTextCtrl() const;

    /// Get the rich text document
    pxRichTextDocument* GetRichTextScrap() const { return wxDynamicCast(GetDocument(), pxRichTextDocument); }

    /// Find the insertion point at the top level, so we don't use the insertion point
    /// in a nested container.
    virtual long FindInsertionPoint(wxRichTextCtrl* ctrl);

    /// Notify style sheet changed; doesn't notify any other scraps.
    virtual void DoSourceStyleSheetChanged(wxRichTextStyleSheet* sheet);

    /// Set the focus to the main content window
    virtual bool SetFocus();

    /// Can this view import files?
    virtual bool CanImport() const { return true; }

    /// Import, prompting for a file to import.
    virtual bool Import(wxWindow* parent) ;

    /// Save any data from the view to the document. This may only be needed
    /// if the view contains data not yet in the document, e.g. a text control.
    virtual bool TransferDataToDocument(pxDocument* doc);

    /// Load any data from the document to the view. This may only be needed
    /// if the document contains data not yet in the view, e.g. a text control.
    virtual bool TransferDataToView(pxDocument* doc);

    /// Shows the editor for the given object, and returns the rich text control.
    virtual wxRichTextCtrl* EditObject(int WXUNUSED(objectIdx), int WXUNUSED(subObjectIdx)) { return GetRichTextCtrl(); }

    /// The id of the object currently being edited, or -1 if none.
    virtual int GetCurrentlyEditedContentObject() { return 0; }

    /// Finish editing any edited object
    virtual bool FinishEditingObject() { return true; }

    // This set of functions allows the application to cycle through 'important' objects:
    // for example, the summary for a storyboard card and not all the other fields in the card,
    // making navigation between cards more practical.

    /// Shows the editor for the given object, and returns the rich text control.
    virtual wxRichTextCtrl* EditMajorObject(int objectIdx, int subObjectIdx) { return EditObject(objectIdx, subObjectIdx); }

    /// The id of the object currently being edited, or -1 if none.
    virtual int GetCurrentlyEditedMajorContentObject() { return GetCurrentlyEditedContentObject(); }

protected:
    pxRichTextDocumentContainerWindow* m_richTextContainerWindow;
    wxRichTextCtrl*                 m_richTextCtrl;

    DECLARE_EVENT_TABLE()
};

/*!
   @class pxRichTextDocumentContainerWindow
   
    Container window to manage the toolbar and rich text window.
 */

class pxRichTextDocumentContainerWindow: public wxRichTextEditorContainerWindow
{
public:
    DECLARE_CLASS(pxRichTextDocumentContainerWindow)
    DECLARE_EVENT_TABLE()

public:
    pxRichTextDocumentContainerWindow() { Init(); }
    pxRichTextDocumentContainerWindow(const wxString& toolbarName, wxImageCache* imageCache, wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxBORDER_NONE /* wxBORDER_SUNKEN */);
    bool Create(const wxString& toolbarName, wxImageCache* imageCache, wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxBORDER_NONE /* wxBORDER_SUNKEN */);

    void Init();

    /// Initialize the windows
    virtual bool InitWindows() = 0;

    /// Override to get the style sheet to edit
    virtual wxRichTextStyleSheet* GetStyleSheetToEdit() const;

    /// Override to get the local (merged) style sheet
    virtual wxRichTextStyleSheet* GetDocumentStyleSheet() const;

    /// Get/set the document associated with the window
    pxRichTextDocument* GetDocument() const { return m_doc; }
    void SetDocument(pxRichTextDocument* doc) { m_doc = doc; }

    pxRichTextEditorCtrl* GetEditCtrl() const { return m_editCtrl; }
    void SetEditControl(pxRichTextEditorCtrl* editCtrl) { m_editCtrl = editCtrl; }

    /// Set the font and apply settings to the control.
    virtual void SetEditCtrlFont(const wxFont& font, bool reapplyStyle);

    /// Apply style sheet
    virtual bool ApplyStyleSheet(wxRichTextStyleSheet* styleSheet);

    /// Apply style sheet scaling.
    bool ApplyScalingToStyleSheet(wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet);

    /// Refreshes the container window.
    virtual void RefreshContainerWindow(bool WXUNUSED(update) = true) { }

    /// Override to be notified when style sheet changed
    virtual void OnStyleSheetChanged(wxRichTextStyleSheet* sheet);

    /// Responds to a style sheet change but doesn't do further notification of other scraps
    virtual void DoStyleSheetChanged(wxRichTextStyleSheet* sheet);

    /// Merge the source sheet with the internal merged sheet.
    virtual bool MergeStyleSheet(wxRichTextStyleSheet* sourceSheet);

    /// Merge automatic styles from the control into the local style sheet.
    virtual bool MergeAutomaticStyles(wxRichTextStyleSheet* richTextCtrlSheet);

    /// Post a delayed refresh
    void DelayRefresh();

    /// Refresh the toolbars
    void RefreshToolbars();

    /// Respond to changes in the style sheet, for example addition of automatic styles
    void OnChangeStyleSheet(wxRichTextEvent& event);

    /// Make sure we mark the document as modified if the user changes styling
    void OnChangeStyle(wxRichTextEvent& event);

#ifdef wxHAVE_RICHTEXT2
    void OnPropertiesChanged(wxRichTextEvent& event);
#endif

    /// Idle processing
    void OnIdle(wxIdleEvent& event);

    /// Applies current system settings
    virtual void ApplyRichTextCtrlColours(wxRichTextCtrl* WXUNUSED(richTextCtrl)) {}

    /// Globally update appearance
    virtual void UpdateGlobalAppearance() {}

    /// Override to increase or decrease overall font size (+1, -1), or set its properties (0)
    virtual void OnSetOverallFontProperties(int inc);

    /// Allow an implementation reserve space on the left (for now)
    virtual wxSize ReserveLeftAreaSpace();

    /// Set the left area position optionally
    virtual void SetLeftAreaRect(const wxRect& rect);

    /// Returns the global config object, if any.
    virtual wxConfigBase* GetConfig() const { return NULL; }

    /// Get the rich-text specific project pointer
    pxRichTextProject* GetRichTextProject() const;
    void SetRichTextProject(pxRichTextProject* project);

    /// Returns the widget manager - for widgets on the left of the editor
    wxWidgetManager& GetWidgetManager() { return m_widgetManager; }

protected:
    pxRichTextDocument*     m_doc;
    pxRichTextProject*      m_project;
    pxRichTextEditorCtrl *  m_editCtrl;
    bool                    m_delayedRefresh;
    wxWidgetManager         m_widgetManager;
};

/**
    @class pxRichTextEditorCtrl
    An editor class that cooperates with the Pixie-specific container and document classes.
 */

class pxRichTextEditorCtrl: public wxRichTextCtrlEx
{
DECLARE_CLASS(pxRichTextEditorCtrl)
public:
    pxRichTextEditorCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~pxRichTextEditorCtrl();

    /// Get the parent container window
    pxRichTextDocumentContainerWindow* GetContainerWindow() const;

    /// Get the base control class
#if wxCHECK_VERSION(2,9,0)
    virtual wxRichTextCtrl* GetTextCtrl() { return this; }
#else
    virtual wxTextCtrlBase* GetTextCtrl() { return this; }
#endif

    void OnLeftClick(wxMouseEvent& event);
    void OnTextUpdated(wxCommandEvent& event);

    /// The last time a wxRTCEx was edited
    static long GetLastEditTime() { return sm_lastEditTime; }

public:

    static long         sm_lastEditTime;


    DECLARE_EVENT_TABLE()
};

/// Get the project for the given text control
pxRichTextProject* pxGetRichTextProject(wxRichTextCtrl* ctrl);

#endif
    // _ANTHEMION_RICHTEXTDOCUMENT_H_

