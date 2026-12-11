/////////////////////////////////////////////////////////////////////////////
// Name:        richtextindexobject.h
// Purpose:     Index entry implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTINDEXOBJECT_H_
#define _WX_RICHTEXTINDEXOBJECT_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextbufmanip.h"
#include "wx/dynarray.h"

#define wxRICHTEXT_USE_FOUR_LEVELS 1

#if wxRICHTEXT_USE_FOUR_LEVELS
#define INDEX_USE_FOUR_LEVELS 1
#endif

class wxDataInputStream;
class wxDataOutputStream;
class wxInputStream;
class wxOutputStream;
class wxRichTextFootnotesInfo;
class wxRichTextLinkStyles;
class wxRichTextIndexInfo;

/*!
    @class wxRichTextIndexObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextIndexObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextIndexObjectTemplate)
public:
    wxRichTextIndexObjectTemplate() { Init(); }
    wxRichTextIndexObjectTemplate(const wxRichTextIndexObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextIndexObjectTemplate(*this); }

    void operator =(const wxRichTextIndexObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextIndexObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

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

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Index Entry")); }

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

#if wxUSE_RICHTEXT_FIELDS
    /// Sets the properties FieldLabel (and optionally FieldObjectNameOverride)
    /// so that wxRichTextFieldTypeSpecialObject can render the labels inside the field.
    /// Call this when the user has made edits that might affect the field label(s).
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Gets the default background colour for the field.
    /// LIGHT PURPPLE
    virtual wxColour GetDefaultColour() const { return wxColour(255, 215, 235); }
#endif

    /// An application can set this to switch embedded index object output on and off.
    static void SetGenerateSpecialIndexFormatting(bool b) { sm_generateSpecialIndexFormatting = b; }
    static bool GetGenerateSpecialIndexFormatting() { return sm_generateSpecialIndexFormatting; }

protected:

    static bool sm_generateSpecialIndexFormatting;
};

/*
    @class wxRichTextIndexEntry

    Class storing information about a single entry
  
*/

class wxRichTextIndexEntry: public wxObject
{
DECLARE_CLASS(wxRichTextIndexEntry)

public:
    enum { IndexEntryType_Normal = 0, IndexEntryType_See = 1, IndexEntryType_SeeAlso = 2 };

    wxRichTextIndexEntry() { Init(); }

    wxRichTextIndexEntry(const wxRichTextIndexEntry& entry) { Copy(entry); }

    void operator =(const wxRichTextIndexEntry& entry) { Copy(entry); }
    bool operator ==(const wxRichTextIndexEntry& entry) const;

    void Copy(const wxRichTextIndexEntry& entry);

    void Init();

    void Trim();
    void Trim(wxString& str);

    const wxString& GetEntry() const { return m_entry; }
    void SetEntry(const wxString& entry) { m_entry = entry; }

    const wxString& GetKey1() const { return m_key1; }
    void SetKey1(const wxString& key1) { m_key1 = key1; }

    const wxString& GetKey2() const { return m_key2; }
    void SetKey2(const wxString& key2) { m_key2 = key2; }

#if wxRICHTEXT_USE_FOUR_LEVELS
    const wxString& GetKey3() const { return m_key3; }
    void SetKey3(const wxString& key3) { m_key3 = key3; }
#endif

    const wxString& GetBookmark() const { return m_bookmark; }
    void SetBookmark(const wxString& bookmark) { m_bookmark = bookmark; }

    /// See, see also
    const wxString& GetReferencedEntry() const { return m_referencedEntry; }
    void SetReferencedEntry(const wxString& referencedEntry) { m_referencedEntry = referencedEntry; }

    int GetOrder() const { return m_order; }
    void SetOrder(int order) { m_order = order; }

    int GetType() const { return m_type; }
    void SetType(int type) { m_type = type; }

    /// Gets the zero-based level of this entry - which depends on
    /// where either of key1 and key2 are present.
    int GetLevel() const;

    /// Gets the string at the given level. This is a different
    /// member according to the number of levels in this entry.
    /// E.g. level 0 for a 1-level entry is m_entry, while it may
    /// be m_key2 for a 3-level entry.
    wxString GetStringForLevel(int level) const;

    /// Find the deepest matching level. If none, return -1.
    int FindDeepestMatchingLevel(const wxRichTextIndexEntry& entry, const wxRichTextIndexInfo& info) const;

    /// Return true if the entries match (apart from order and bookmark)
    bool Same(const wxRichTextIndexEntry& entry, const wxRichTextIndexInfo& info) const;

public:
    wxString        m_entry;
    wxString        m_key1;
    wxString        m_key2;
#if wxRICHTEXT_USE_FOUR_LEVELS
    wxString        m_key3;
#endif
    wxString        m_bookmark;
    wxString        m_referencedEntry; // see, see also
    int             m_order; // ordering in the book
    int             m_type;
};

WX_DECLARE_OBJARRAY(wxRichTextIndexEntry, wxRichTextIndexEntryArray);

/*
    @class wxRichTextIndexEntries

    Class storing multiple index entries.
  
*/

class wxRichTextIndexEntries: public wxObject
{
DECLARE_CLASS(wxRichTextIndexEntries)

public: 
    wxRichTextIndexEntries() { Init(); }

    wxRichTextIndexEntries(const wxRichTextIndexEntries& entries) { Copy(entries); }

    void Init() {}
    void operator =(const wxRichTextIndexEntries& entries) { Copy(entries); }
    bool operator ==(const wxRichTextIndexEntries& entries) const;
    void Copy(const wxRichTextIndexEntries& entries);

    wxRichTextIndexEntryArray& GetEntries() { return m_entries; }
    const wxRichTextIndexEntryArray& GetEntries() const { return m_entries; }
    size_t GetCount() const { return m_entries.GetCount(); }

    wxRichTextIndexEntryArray   m_entries;
};

// Compare function for sorting a wxRichTextIndexEntryArray
int wxRichTextIndexEntryCompare(wxRichTextIndexEntry** entry1, wxRichTextIndexEntry** entry2);

/*
    @class wxRichTextIndexInfo

    Class storing settings relevant to indexing.
  
*/

class wxRichTextIndexInfo: public wxObject
{
DECLARE_CLASS(wxRichTextIndexInfo)

public: 
    wxRichTextIndexInfo() { Init(); }

    wxRichTextIndexInfo(const wxRichTextIndexInfo& info) { Copy(info); }

    void operator =(const wxRichTextIndexInfo& info) { Copy(info); }

    bool operator ==(const wxRichTextIndexInfo& info) const;

    void Copy(const wxRichTextIndexInfo& info);

    bool Write(wxOutputStream& stream);
    bool Read(wxInputStream& stream);

    bool WriteEntries(wxRichTextIndexEntryArray& entries, wxOutputStream& stream);
    bool ReadEntries(wxRichTextIndexEntryArray& entries, wxInputStream& stream);

    void Init();

    wxArrayString& GetIndexEntryStyles() { return m_indexEntryStyles; }
    const wxArrayString& GetIndexEntryStyles() const { return m_indexEntryStyles; }
    void SetIndexEntryStyles(const wxArrayString& styles) { m_indexEntryStyles = styles; }

    const wxString& GetIndexTitle() const { return m_indexTitle; }
    void SetIndexTitle(const wxString& title) { m_indexTitle = title; }

    const wxString& GetIndexTitleStyle() const { return m_indexTitleStyle; }
    void SetIndexTitleStyle(const wxString& style) { m_indexTitleStyle = style; }

    /// The style for the group heading e.g. "A"
    const wxString& GetGroupStyle() const { return m_groupStyle; }
    void SetGroupStyle(const wxString& style) { m_groupStyle = style; }

    /// The text for the group heading e.g. %LETTER%
    const wxString& GetGroupText() const { return m_groupText; }
    void SetGroupText(const wxString& text) { m_groupText = text; }

    /// The style for the URL
    const wxString& GetURLStyle() const { return m_urlStyle; }
    void SetURLStyle(const wxString& style) { m_urlStyle = style; }

    /// The format string for the index entry link, e.g. [%NUM%]
    const wxString& GetLinkFormatString() const { return m_linkFormatString; }
    void GetLinkFormatString(const wxString& str) { m_linkFormatString = str; }

    /// Link separator, e.g. ", "
    const wxString& GetLinkSeparator() const { return m_linkSeparator; }
    void GetLinkSeparator(const wxString& str) { m_linkSeparator = str; }

    /// Separator between the entry title and the numbers, e.g. ": "
    const wxString& GetEntryLinkSeparator() const { return m_entryLinkSeparator; }
    void SetEntryLinkSeparator(const wxString& str) { m_entryLinkSeparator = str; }

    /// Set/get linked numbers-only mode, i.e. don't underline the entry names, only numbers
    bool GetLinkedNumbersOnly() const { return m_linkedNumbersOnly; }
    void SetLinkedNumbersOnly(bool b) { m_linkedNumbersOnly = b; }

    /// Set/get auto-build mode
    bool GetAutoBuildIndex() const { return m_autoBuildIndex; }
    void SetAutoBuildIndex(bool autoBuild) { m_autoBuildIndex = autoBuild; }

    /// Also write Key 2, Key 1, Entry and just Entry.
    bool GetShowAllPermutations() const { return m_showAllPermutations; }
    void SetShowAllPermutations(bool b) { m_showAllPermutations = b; }

    /// Ignore accents when sorting etc.
    bool GetIgnoreAccents() const { return m_ignoreAccents; }
    void SetIgnoreAccents(bool b) { m_ignoreAccents = b; }

    /// Case sensitive when sorting etc.
    bool GetCaseSensitive() const { return m_caseSensitive; }
    void SetCaseSensitive(bool b) { m_caseSensitive = b; }

    static wxString GetSeeString() { return sm_seeString; }
    static void SetSeeString(const wxString& s) { sm_seeString = s; }

    static wxString GetSeeAlsoString() { return sm_seeAlsoString; }
    static void SetSeeAlsoString(const wxString& s) { sm_seeAlsoString = s; }

    wxString        m_indexTitle;
    wxString        m_indexTitleStyle;
    wxString        m_groupStyle;
    wxString        m_groupText; // %LETTER% by default
    wxString        m_urlStyle;
    wxArrayString   m_indexEntryStyles;
    wxString        m_linkFormatString;
    wxString        m_linkSeparator;
    wxString        m_entryLinkSeparator;
    bool            m_autoBuildIndex;
    bool            m_linkedNumbersOnly;
    bool            m_showAllPermutations; // Also write Key 2, Key 1, Entry and just Entry.
    bool            m_ignoreAccents;
    bool            m_caseSensitive;
    static wxString sm_seeString;
    static wxString sm_seeAlsoString;
};

/*
    @class wxRichTextIndexerProcessor

    Class with index manipulation functions.
  
*/

class wxRichTextFootnote;
class wxRichTextIndexProcessor: public wxRichTextBufferManipulation
{
DECLARE_CLASS(wxRichTextIndexProcessor)

public: 
    wxRichTextIndexProcessor() { Init(); }

    void Init() {}

    /// Find all the index entries in this buffer, reallocating all bookmark identifiers
    /// and returning the number of found bookmark objects.
    static int AllocateIndexEntryBookmarks(int& currentIndexItem, wxRichTextBuffer& buffer, wxRichTextIndexEntryArray& entries,
        long documentId, const wxRichTextFootnotesInfo& footnotesInfo, bool doApply = true, wxRichTextFootnote* footnote = NULL);

    /// Add alphabetical entries to the index buffer.
    static bool AddIndexEntriesToBuffer(wxRichTextBuffer& buffer, const wxRichTextLinkStyles& linkStyles, const wxRichTextIndexEntryArray& entries, const wxRichTextIndexInfo& indexInfo);

    /// Sort the entries.
    static void Sort(wxRichTextIndexEntryArray& entries, const wxRichTextIndexInfo& indexInfo);
};

#endif
    // _WX_RICHTEXTINDEXOBJECT_H_
