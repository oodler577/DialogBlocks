/////////////////////////////////////////////////////////////////////////////
// Name:        richtextfootnotes.h
// Purpose:     Footnotes/endnotes implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTFOOTNOTES_H_
#define _WX_RICHTEXTFOOTNOTES_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextbufmanip.h"

// For wxRichTextHRuleInfo
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtexteditordialog.h"

#include "wx/dynarray.h"

class wxDataInputStream;
class wxDataOutputStream;
class wxInputStream;
class wxOutputStream;
class wxRichTextLinkStyles;
class pxDocument;

/*!
  @class wxRichTextFootnoteObjectTemplate

  Provides information about footnote objects.
 */

class wxRichTextFootnoteObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextFootnoteObjectTemplate)
public:
    wxRichTextFootnoteObjectTemplate() { Init(); }
    wxRichTextFootnoteObjectTemplate(const wxRichTextFootnoteObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextFootnoteObjectTemplate(*this); }

    void operator =(const wxRichTextFootnoteObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextFootnoteObjectTemplate& obj);

    void Init();

// Override these

#ifdef wxHAVE_RICHTEXT2
    /// Updates the content of the field, setting FieldLabel e.g. Cat to produce e.g. "index | Cat"
    //virtual bool UpateField(wxRichTextField* field);
#endif

    /// Returns true if this has per-object display attributes that we query via GetEffectiveDisplayName
    virtual bool HasPerObjectAttributes() const { return true; }

    /// In case the name for finding the highlighting object is actually dependent on properties
    /// within the object, and not just the object name.
    virtual wxString GetEffectiveDisplayName(const wxRichTextObject* obj) const;

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Returns @true if this object stores a buffer (and can use wxRichTextBufferObjectInfo for generic
    /// processing of it)
    virtual bool IsBufferObject(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

#if wxUSE_RICHTEXT_FIELDS
    /// Sets the properties FieldLabel (and optionally FieldObjectNameOverride)
    /// so that wxRichTextFieldTypeSpecialObject can render the labels inside the field.
    /// Call this when the user has made edits that might affect the field label(s).
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Gets the default background colour for the field.
    /// GREEN
    virtual wxColour GetDefaultColour() const { return wxColour(183, 255, 183); }
#endif

    /// Get the property names for any bookmarks or URLs defined by this object, if any,
    /// so that we can preprocess all such references in the application.
    /// Doesn't include the URL property, since it's assumed to be present in some objects
    /// anyway.
    /// NOT YET USED
    virtual bool GetReferencePropertyNames(wxRichTextSpecialObject& WXUNUSED(obj), wxArrayString& WXUNUSED(names)) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Footnote")); }

    /// An application can set this to switch embedded index object output on and off.
    static void SetGenerateSpecialFootnoteFormatting(bool b) { sm_generateSpecialFootnoteFormatting = b; }
    static bool GetGenerateSpecialFootnoteFormatting() { return sm_generateSpecialFootnoteFormatting; }

    /// An application can set this to apply a consistent style to ODT footnotes.
    static void SetFootnoteOverrideStyle(const wxString& style) { sm_footnoteOverrideStyle = style; }
    static const wxString& GetFootnoteOverrideStyle() { return sm_footnoteOverrideStyle; }
protected:
    static bool sm_generateSpecialFootnoteFormatting;
    static wxString sm_footnoteOverrideStyle;
};

/*
    @class wxRichTextFootnotesInfo

    Class storing settings relevant to footnotes and endnotes.
  
*/

class wxRichTextFootnotesInfo: public wxObject
{
DECLARE_CLASS(wxRichTextFootnotesInfo)

public:
    enum { EndNoteStyle_GlobalNumbering, EndNoteStyle_ChapterNumbering } EndNoteNumberingStyle;
    enum { ReferenceStyle_Superscript, ReferenceStyle_SquareBrackets, ReferenceStyle_None, ReferenceStyle_Custom } ReferenceStyle;

    wxRichTextFootnotesInfo() { Init(); }

    wxRichTextFootnotesInfo(const wxRichTextFootnotesInfo& info) { Copy(info); }

    void operator =(const wxRichTextFootnotesInfo& info) { Copy(info); }

    bool operator ==(const wxRichTextFootnotesInfo& info) const;

    void Copy(const wxRichTextFootnotesInfo& info);

    bool Write(wxOutputStream& stream);
    bool Read(wxInputStream& stream);

    void Init();

    const wxString& GetFootnoteTitle() const { return m_footnoteTitle; }
    void SetFootnoteTitle(const wxString& title) { m_footnoteTitle = title; }

    const wxString& GetFootnoteTitleStyle() const { return m_footnoteTitleStyle; }
    void SetFootnoteTitleStyle(const wxString& style) { m_footnoteTitleStyle = style; }

    /// The style for footnotes
    const wxString& GetFootnoteStyle() const { return m_footnoteStyle; }
    void SetFootnoteStyle(const wxString& style) { m_footnoteStyle = style; }

    /// The style for the chapter group headings
    const wxString& GetEndnotesGroupStyle() const { return m_endnotesGroupStyle; }
    void SetEndnotesGroupStyle(const wxString& style) { m_endnotesGroupStyle = style; }

    /// The style for citations
    const wxString& GetCitationStyleName() const { return m_citationStyle; }
    void SetCitationStyleName(const wxString& style) { m_citationStyle = style; }

    /// Set/get auto-build mode
    bool GetAutoBuildFootnotes() const { return m_autoBuildFootnotes; }
    void SetAutoBuildFootnotes(bool autoBuild) { m_autoBuildFootnotes = autoBuild; }

    /// Set/get endnodes mode
    bool GetEndnotesMode() const { return m_endnotesMode; }
    void SetEndnotesMode(bool endNotes) { m_endnotesMode = endNotes; }

    /// Endnotes numbering style: EndNoteStyle_GlobalNumbering, EndNoteStyle_ChapterNumbering
    int GetEndnotesNumberingStyle() const { return m_endnotesNumberingStyle; }
    void SetEndnotesNumberingStyle(int style) { m_endnotesNumberingStyle = style; }

    /// Footnotes numbering style: EndNoteStyle_GlobalNumbering, EndNoteStyle_ChapterNumbering
    int GetFootnotesNumberingStyle() const { return m_footnotesNumberingStyle; }
    void SetFootnotesNumberingStyle(int style) { m_footnotesNumberingStyle = style; }

    /// Citation style (for the point of citation)
    int GetCitationStyle() const { return m_referenceStyleCitation; }
    void SetCitationStyle(int style) { m_referenceStyleCitation = style; }

    /// Reference style (in front of the actual reference)
    int GetReferenceStyle() const { return m_referenceStyleReference; }
    void SetReferenceStyle(int style) { m_referenceStyleReference = style; }

    /// The id of the endnotes document
    void SetEndnotesDocId(long id) { m_endnotesDocId = id; }
    long GetEndnotesDocId() const { return m_endnotesDocId; }

    wxRichTextHRuleInfo& GetRuleInfo() { return m_ruleInfo; }
    const wxRichTextHRuleInfo& GetRuleInfo() const { return m_ruleInfo; }
    void SetRuleInfo(const wxRichTextHRuleInfo& rule) { m_ruleInfo = rule; }

    bool GetAlwaysApplyFootnoteStyle() const { return m_alwaysApplyFootnoteStyle; }
    void SetAlwaysApplyFootnoteStyle(bool b) { m_alwaysApplyFootnoteStyle = b; }

    bool GetApplyFootnoteAttributesOnly() const { return m_applyFootnoteAttributesOnly; }
    void SetApplyFootnoteAttributesOnly(bool b) { m_applyFootnoteAttributesOnly = b; }

    /// Epub 3 epub:type="footnote" markup. Used for end-of-document markup that won't be permanently reflected in the project.
    bool GetEpubTypeFootnoteMarkup() const { return m_epubTypeFootnoteMarkup; }
    void SetEpubTypeFootnoteMarkup(bool b) { m_epubTypeFootnoteMarkup = b; }

    /// Epub 3 'aside' markup
    bool GetAsideMarkup() const { return m_asideMarkup; }
    void SetAsideMarkup(bool b) { m_asideMarkup = b; }

    /// A project-wide setting for when generating footnotes; determines whether section tags are generated.
    bool GetEpubMarkupForEndnotes() const { return m_epubMarkupForEndnotes; }
    void SetEpubMarkupForEndnotes(bool b) { m_epubMarkupForEndnotes = b; }

    /// Optimize for Kindle PaperWhite popup footnote heuristics
    bool GetKindlePopupOptimized() const { return m_kindlePopupOptimized; }
    void SetKindlePopupOptimized(bool b) { m_kindlePopupOptimized = b; }

    /// Numbering format. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetFootnotesNumberingFormat() const { return m_footnotesNumberingFormat; }
    void SetFootnotesNumberingFormat(int format) { m_footnotesNumberingFormat = format; }

    /// Numbering format. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetEndnotesNumberingFormat() const { return m_endnotesNumberingFormat; }
    void SetEndnotesNumberingFormat(int format) { m_endnotesNumberingFormat = format; }

    /// e.g. " [%REFERENCE%]" at citation point, if m_referenceStyleCitation is ReferenceStyle_Custom
    const wxString& GetCustomTextCitation() const { return m_customTextCitation; }
    void SetCustomTextCitation(const wxString& text) { m_customTextCitation = text; }

    /// e.g. " [%REFERENCE%]" at reference point, if m_referenceStyleReference is ReferenceStyle_Custom
    const wxString& GetCustomTextReference() const { return m_customTextReference; }
    void SetCustomTextReference(const wxString& text) { m_customTextReference = text; }

    wxString        m_footnoteTitle;
    wxString        m_footnoteTitleStyle;
    wxString        m_footnoteStyle;
    wxString        m_endnotesGroupStyle;
    wxString        m_citationStyle;
    bool            m_autoBuildFootnotes;
    bool            m_endnotesMode;
    bool            m_alwaysApplyFootnoteStyle;
    bool            m_applyFootnoteAttributesOnly;
    bool            m_epubTypeFootnoteMarkup; // Epub 3 footnote markup
    bool            m_asideMarkup; // Epub 3 'aside' markup
    bool            m_epubMarkupForEndnotes; // Generate Epub 3-ready tags in endnotes
    bool            m_kindlePopupOptimized; // Optimize for Kindle PaperWhite popup footnote heuristics
    int             m_endnotesNumberingStyle; // Global or by chapter
    int             m_footnotesNumberingStyle; // Global or by chapter

    int             m_footnotesNumberingFormat;
    int             m_endnotesNumberingFormat;

    int             m_referenceStyleCitation;  // ReferenceStyle
    int             m_referenceStyleReference; // ReferenceStyle

    wxString        m_customTextCitation; // e.g. " [%REFERENCE%]" at citation point, if m_referenceStyleCitation is ReferenceStyle_Custom
    wxString        m_customTextReference; // e.g. " [%REFERENCE%]" at reference point, if m_referenceStyleReference is ReferenceStyle_Custom

    long            m_endnotesDocId;
    wxRichTextHRuleInfo m_ruleInfo;
};

/*
    @class wxRichTextFootnote

    Class storing information about a single entry
  
*/

class wxRichTextFootnote: public wxRichTextBufferObjectInfo
{
DECLARE_CLASS(wxRichTextFootnote)

public: 
    wxRichTextFootnote() { Init(); }

    // wxRichTextFootnote(const wxString& content, int dummy) { wxASSERT(false); }
    wxRichTextFootnote(const wxRichTextFootnote& footnote) { Copy(footnote); }
    wxRichTextFootnote(bool WXUNUSED(dummy), const wxRichTextSpecialObject& obj) { CopyFrom(obj); }

    void operator =(const wxRichTextFootnote& footnote) { Copy(footnote); }
    bool operator ==(const wxRichTextFootnote& footnote) const;

    void Copy(const wxRichTextFootnote& footnote);

    void CopyTo(wxRichTextSpecialObject& obj, int flags = wxRichTextFootnote_CopyAll) const;
    void CopyFrom(const wxRichTextSpecialObject& obj, int flags = wxRichTextFootnote_CopyAll);

    void Init();

    const wxString& GetCitation() const { return m_citation; }
    void SetCitation(const wxString& citation) { m_citation = citation; }

    const wxString& GetBookmark1() const { return m_bookmark1; }
    void SetBookmark1(const wxString& bookmark1) { m_bookmark1 = bookmark1; }

    const wxString& GetBookmark2() const { return m_bookmark2; }
    void SetBookmark2(const wxString& bookmark2) { m_bookmark2 = bookmark2; }

    long GetDocId1() const { return m_docId1; }
    void SetDocId1(long docId1) { m_docId1 = docId1; }

    long GetDocId2() const { return m_docId2; }
    void SetDocId2(long docId2) { m_docId2 = docId2; }

    const wxString& GetChapterTitle() const { return m_chapter; }
    void SetChapterTitle(const wxString& title) { m_chapter = title; }

    int GetOrder() const { return m_order; }
    void SetOrder(int order) { m_order = order; }

    const wxRichTextParagraphLayoutBox& GetParagraphs() const { return m_paragraphs; }
    wxRichTextParagraphLayoutBox& GetParagraphs() { return m_paragraphs; }
    void SetParagraphs(const wxRichTextParagraphLayoutBox& paras) { m_paragraphs = paras; }

    // 0 = (auto), 1 = Footnote, 2 = Endnote
    int GetFootnoteMode() const { return m_footnoteMode; }
    void SetFootnoteMode(int mode) { m_footnoteMode = mode; }

    bool IsNested() const { return m_nested; }
    void SetNested(bool b) { m_nested = b; }

public:
    wxString            m_citation;
    wxString            m_bookmark1;
    wxString            m_bookmark2;
    long                m_docId1; // Contains the citation
    long                m_docId2; // Contains the footnote/endnote. May be the same as above.
    wxString            m_chapter; // Chapter title so we can add groups to endnotes
    int                 m_order; // ordering in the book
    int                 m_footnoteMode;
    bool                m_nested; // is nested in another footnote
};

WX_DECLARE_OBJARRAY(wxRichTextFootnote, wxRichTextFootnoteArray);

/// Finds the index of the footnote by either of the bookmarks.
int wxRichTextFootnoteFindByBookmark(const wxRichTextFootnoteArray& arr, const wxString& name);

/*
    @class wxRichTextFootnoteAdvancedPlacement

    Class storing information about experimental advanced placement options,
    particularly to place them under the citing paragraph.
  
*/

class wxRichTextFootnoteAdvancedPlacement
{
public: 
    enum { Mode_Default = 0, Mode_BelowParagraph = 2, Mode_Inline = 3 };

    wxRichTextFootnoteAdvancedPlacement() { Init(); }
    wxRichTextFootnoteAdvancedPlacement(const wxRichTextFootnoteAdvancedPlacement& placement) { Copy(placement); }
    void Copy(const wxRichTextFootnoteAdvancedPlacement& placement);

    void operator=(const wxRichTextFootnoteAdvancedPlacement& placement) { Copy(placement); }
    bool operator==(const wxRichTextFootnoteAdvancedPlacement& placement) const;

    void Init();

    bool IsDefaultPlacement() const { return m_mode == Mode_Default; }
    bool IsBelowParagraphPlacement() const { return m_mode == Mode_BelowParagraph; }
    bool IsInlinePlacement() const { return m_mode == Mode_Inline; }

    bool HasParagraphStyle() const { return !m_paragraphStyle.IsEmpty() && m_paragraphStyle != wxT("(none)"); }
    bool HasParagraphStyleFirst() const { return !m_paragraphStyleFirst.IsEmpty() && m_paragraphStyleFirst != wxT("(none)"); }
    bool HasParagraphStyleLast() const { return !m_paragraphStyleLast.IsEmpty() && m_paragraphStyleLast != wxT("(none)"); }
    bool HasParagraphStyleSingle() const { return !m_paragraphStyleSingle.IsEmpty() && m_paragraphStyleSingle != wxT("(none)"); }
    bool HasOuterParagraphStyle() const { return !m_outerParagraphStyle.IsEmpty() && m_outerParagraphStyle != wxT("(none)"); }
    bool HasCharacterStyle() const { return !m_characterStyle.IsEmpty() && m_characterStyle != wxT("(none)"); }
    bool HasBoxStyle() const { return !m_boxStyle.IsEmpty() && m_boxStyle != wxT("(none)"); }

    int             m_mode;
    wxString        m_paragraphStyle;
    wxString        m_paragraphStyleFirst;
    wxString        m_paragraphStyleLast;
    wxString        m_paragraphStyleSingle;
    wxString        m_outerParagraphStyle;
    wxString        m_characterStyle;
    wxString        m_boxStyle;

    wxString        m_startText;
    wxString        m_endText;
};

// Storage for an array of footnotes together with the information required to identify them.

class wxRichTextFootnoteLocation
{
public:
    wxRichTextFootnoteLocation()
    {
        Init();
    }

    void Init()
    {
        m_document = NULL;
        m_objectIdx = -1;
        m_subObjectIdx = -1;
    }

    wxRichTextFootnoteLocation(const wxRichTextFootnoteLocation& loc)
    {
        Copy(loc);
    }

    void operator=(const wxRichTextFootnoteLocation& loc)
    {
        Copy(loc);
    }

    void Copy(const wxRichTextFootnoteLocation& loc)
    {
        m_footnote = loc.m_footnote;
        m_document = loc.m_document;
        m_objectIdx = loc.m_objectIdx;
        m_subObjectIdx = loc.m_subObjectIdx;
        m_addressArray = loc.m_addressArray;
    }

    virtual ~wxRichTextFootnoteLocation()
    {
    }

    wxRichTextFootnote  m_footnote;

    // Identifies the location of the possibly nested object in its buffer
    wxRichTextObjectAddressArray m_addressArray;

    pxDocument*         m_document;
    int                 m_objectIdx;
    int                 m_subObjectIdx;

};

WX_DECLARE_OBJARRAY(wxRichTextFootnoteLocation, wxRichTextFootnoteLocationArray);

/*
    @class wxRichTextFootnoteProcessor

    Class with footnote manipulation functions.
  
*/

class wxRichTextFootnoteProcessor: public wxRichTextBufferManipulation
{
DECLARE_CLASS(wxRichTextFootnoteProcessor)

public: 
    wxRichTextFootnoteProcessor() { Init(); }

    void Init() {}

    /// Find all the footnotes in this buffer, reallocating all bookmark identifiers
    /// and returning the number of found bookmark objects.
    /// If footnoteMode is 0, all footnotes will be allocated. If 1, only those marked as footnotes.
    /// If 2, only those marked as endnotes.
    /// bufferId is a unique identifier for the buffer, which the calling code should increment for
    /// each buffer to ensure the bookmark is unique even for multiple buffers associated with a single document.
    static int AllocateFootnoteBookmarks(const wxRichTextFootnotesInfo& info, int& currentFootnoteItem, wxRichTextBuffer& buffer, int bufferId, const wxString& chapterTitle, wxRichTextFootnoteArray& entries,
        long originalDocId, long endNotesDocId, wxRichTextStyleSheet* destStyleSheet, int footnoteMode = 0, bool inFootnote = false, bool inEndnote = false, bool doAllocation = true);

    /// Add a footnote to a buffer
    static bool AddFootnote(wxRichTextBuffer& buffer, wxRichTextFootnotesInfo& info, const wxRichTextLinkStyles& linkStyles, wxRichTextFootnote& footnote, wxRichTextSpecialObjectTemplates* specialObjectTemplates, wxRichTextFootnoteAdvancedPlacement* advancedPlacement = NULL);

    /// Inserts a footnote citation at the start of the given paragraph
    static void InsertFootnoteCitation(wxRichTextBuffer& buffer, wxRichTextParagraph* para, wxRichTextFootnotesInfo& info, const wxRichTextLinkStyles& linkStyles, wxRichTextFootnote& footnote, wxRichTextSpecialObjectTemplates* specialObjectTemplates, bool useContainer, bool usingEndnotes, bool& haveEmittedEndBookmark, wxRichTextFootnoteAdvancedPlacement* advancedPlacement);

    /// Formats a footnote paragraph according to the current settings
    static void FormatFootnoteParagraph(wxRichTextBuffer& buffer, wxRichTextParagraph* para, wxRichTextFootnotesInfo& info, wxRichTextFootnote& footnote, const wxString& paragraphStyleOverride = wxEmptyString, wxRichTextFootnoteAdvancedPlacement* advancedPlacement = NULL);

    /// Finds citations in the whole buffer paragraph by paragraph and adds the footnotes below the paragraph
    static bool AddFootnotesInSitu(wxRichTextBuffer& buffer, wxRichTextFootnotesInfo& info, const wxRichTextLinkStyles& linkStyles, wxRichTextSpecialObjectTemplates* specialObjectTemplates, wxRichTextFootnoteAdvancedPlacement* advancedPlacement);

    /// Collect the footnotes in this paragraph
    static void CollectFootnotesForObject(wxRichTextObject* obj, wxRichTextFootnoteArray& footnotes);

    /// Get footnote objects for this buffer, including nested ones, adding to an array of locations.
    static bool GetFootnotesForBuffer(wxRichTextFootnoteLocationArray& locations, pxDocument* doc, int objectIdx, wxRichTextBuffer& buffer);
};

/*!
 * wxRichTextEditorFootnoteDialog class declaration
 */

class wxRichTextEditorFootnoteDialog: public wxRichTextEditorDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextEditorFootnoteDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextEditorFootnoteDialog();
    wxRichTextEditorFootnoteDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTEDITORDIALOG_STYLE );

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void OnPrevious(wxCommandEvent& event);
    void OnNext(wxCommandEvent& event);

    void OnUpdatePrevious(wxUpdateUIEvent& event);
    void OnUpdateNext(wxUpdateUIEvent& event);

    /// Sets the current footnote, saving the previous if needed
    void UpdateCurrentObject(wxRichTextObject* obj, bool showPreviousNext = true);
    void UpdateCurrentObject(int objIdx, bool showPreviousNext = true);

    /// Helper: gets all the footnotes in the original control
    void GetAllFootnotes(wxRichTextCtrl* ctrl, wxRichTextObjectList& list);

    /// Saves the current content, modifying the original control.
    bool SaveFootnote();

    bool GetShowNextPreviousButtons() const { return m_showNextPreviousButtons; }
    void SetShowNextPreviousButtons(bool b) { m_showNextPreviousButtons = b; }

#if 0
    wxRichTextObject* GetCurrentObject() const { return m_currentObject; }
    wxRichTextObject* GetPreviousObject() const { return m_previousObject; }
    wxRichTextObject* GetNextObject() const { return m_nextObject; }
#endif
    int GetCurrentObjectIdx() const { return m_currentObjectIdx; }
    int GetPreviousObjectIdx() const { return m_currentObjectIdx > 0 ? m_currentObjectIdx - 1 : -1; }
    int GetNextObjectIdx() const { return m_currentObjectIdx == -1 ? -1 : (m_currentObjectIdx < (m_objectCount-1) ? m_currentObjectIdx + 1 : -1); }

    const wxRichTextRange& GetSelection() const { return m_selection; }

    /// Contains all the footnotes; not this footnote.
    wxRichTextCtrl* GetOriginalCtrl() const { return m_originalCtrl; }
    void SetOriginalCtrl(wxRichTextCtrl* ctrl) { m_originalCtrl = ctrl; }

    wxRichTextStyleSheet* GetOriginalStyleSheet() const { return m_styleSheet; }
    void SetOriginalStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    /// Return the footnote count
    int FindFootnoteCount();

    /// Find the object for the given footnote index
    wxRichTextObject* FindObjectForFootnoteIdx(int idx);

    /// Find the index for the given footnote object
    int FindIdxForFootnoteObject(wxRichTextObject* obj);

public:

#if 0
    wxRichTextObject*   m_currentObject;
    wxRichTextObject*   m_previousObject;
    wxRichTextObject*   m_nextObject;
#endif
    // 
    int                 m_currentObjectIdx;
    int                 m_objectCount;

    wxRichTextRange     m_selection;

    wxBitmapButton*     m_previousCtrl;
    wxBitmapButton*     m_nextCtrl;
    wxChoice*           m_footnoteModeCtrl;
    wxRichTextCtrl*     m_originalCtrl; // contains all the footnotes; not this footnote.
    wxRichTextStyleSheet*   m_styleSheet;

    bool                m_showNextPreviousButtons;
    int                 m_originalFootnoteMode;
};


#endif
    // _WX_RICHTEXTFOOTNOTES_H_
