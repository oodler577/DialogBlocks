/////////////////////////////////////////////////////////////////////////////
// Name:        richtextconcordance.h
// Purpose:     Index of bookmarks, fields and outline level information for
///             updating the document.
// Author:      Julian Smart
// Modified by:
// Created:     2015-03-2=08
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTCONCORDANCE_H_
#define _RICHTEXTCONCORDANCE_H_

#include "wx/dynarray.h"
#include "wx/hashmap.h"
#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextbufmanip.h"

class wxRichTextOutlineStyle;
class wxStringTable;

/*!
    @class wxRichTextConcordanceItem

    Stores an item of informaation about the project.
  */

class wxRichTextConcordanceItem
{
public:
    enum { Unknown, Bookmark, Reference, Field, Sequence, Outline };
    wxRichTextConcordanceItem() { Init(); }
    wxRichTextConcordanceItem(const wxRichTextConcordanceItem& item) { Init(); Copy(item); }
    virtual ~wxRichTextConcordanceItem();

    void Copy(const wxRichTextConcordanceItem& item);
    void Init();
    void operator=(const wxRichTextConcordanceItem& item) { Copy(item); }
    
    void SetOutline(const wxArrayInt& outline, int level);

    wxArrayInt*         m_outline; // the current levels (outline state)
    int                 m_level; // if recording the current outline state
    wxRichTextObject*   m_object;
    wxString            m_id;
    wxString            m_address; // Like an id taking into account position in buffer, document id, buffer position in document, whether a footnote.
    wxString            m_sequenceType;
    wxString            m_context;
    int                 m_type;
    long                m_documentId;
    long                m_lineNumber;
    bool                m_isBufferObject; // In a footnote or similar object
    bool                m_isReference; // For outline items: whether the found id was a bookmark or reference.
};

WX_DEFINE_ARRAY_PTR(wxRichTextConcordanceItem*, wxRichTextConcordanceItemPtrArray);

WX_DECLARE_STRING_HASH_MAP(int, wxRichTextConcordanceHashMap);

/*!
    @class wxRichTextConcordance

    Holds items describing bookmarks and fields in the project.
  */

class wxRichTextConcordance
{
public:

    enum { FindBookmarks = 0x0001, FindFields = 0x0004, FindHeadings = 0x0008,
           FindParagraphStyles = 0x0010, FindCharacterStyles = 0x0020,
           FindListStyles = 0x0040, FindBoxStyles = 0x0080, FindFontNames = 0x0100 };
 
    wxRichTextConcordance() { Init(); }
    wxRichTextConcordance(const wxRichTextConcordance& info) { Init(); Copy(info); }
    ~wxRichTextConcordance();

    void Copy(const wxRichTextConcordance& info);
    void Init();
    void operator=(const wxRichTextConcordance& info) { Copy(info); }

    /// Clears all items
    void Clear();

    /// Adds an item
    void Add(wxRichTextConcordanceItem* item) { m_items.Add(item); }

    /// Adds a document id
    void AddDocument(int id) { m_documentIds.Add(id); }

    /// Returns the concordance items
    const wxRichTextConcordanceItemPtrArray& GetItems() const { return m_items; }
    wxRichTextConcordanceItemPtrArray& GetItems() { return m_items; }

    /// Returns the hash map of the concordance items
    const wxRichTextConcordanceHashMap& GetIdHashMap() const { return m_idHashMap; }
    wxRichTextConcordanceHashMap& GetIdHashMap() { return m_idHashMap; }

    /// Adds interesting items to the concordance.
    void AnalyzeBuffer(wxRichTextBuffer& buffer, long documentId, int bufferIdx, const wxRichTextOutlineStyle& outlineStyle, wxArrayInt& levels,
        int findWhat = FindBookmarks|FindFields|FindHeadings);
    void AnalyzeBuffer(wxRichTextBuffer& buffer, wxRichTextObject* topLevelObj, long documentId, int bufferIdx, const wxRichTextOutlineStyle& outlineStyle, wxArrayInt& levels, bool inBufferObject, int lineNumber, int findWhat);

    /// Finishes off analysis for project. Currently, this involves ensuring that
    /// all styles that are base styles for other used styles are included.
    bool Finish(const wxRichTextFastStyleSheet& fastSheet, int findWhat);

    /// Creates a hash map indexing bookmarks for easy access. Hashes by both standalone bookmark and
    /// document + bookmark.
    void CreateHashMap();

    /// Add an item to the hashmap
    void AddItemToHashMap(int idx);

    /// Finds the item for the given bookmark and optional document id, and optional type
    int FindItem(const wxString& bookmark, long documentId = -1, int itemType = -1) const;

    /// Finds the item by object - beware, may not work if different buffers used
    /// between concordance compilation and value updating.
    int FindItem(wxRichTextObject* obj) const;

    /// Finds the item by unique address
    int FindItemByAddress(const wxString& address) const;

    /// Returns < 0 if id1 comes before id2, > 0 if id1 comes after id2 and
    /// zero if they are the same.
    int CmpDocuments(int id1, int id2) const;

    /// An array of document ids giving document ordering
    const wxArrayInt& GetDocuments() const { return m_documentIds; }
    wxArrayInt& GetDocuments() { return m_documentIds; }
    void SetDocuments(const wxArrayInt& docs) { m_documentIds = docs; }

    /// The update phase, so updating fields can choose whether to update only
    /// on the first phase.
    int GetUpdatePhase() const { return m_updatePhase; }
    void SetUpdatePhase(int phase) { m_updatePhase = phase; }

    /// A string table, if any, for translations
    wxStringTable* GetStringTable() const { return m_stringTable; }
    void SetStringTable(wxStringTable* table) { m_stringTable = table; }

    /// Returns a map of used (non-automatic) paragraph styles in the project
    const wxRichTextConcordanceHashMap& GetUsedParagraphStyles() const { return m_usedParagraphStyles; }

    /// Returns a map of used (non-automatic) character styles in the project
    const wxRichTextConcordanceHashMap& GetUsedCharacterStyles() const { return m_usedCharacterStyles; }

    /// Returns a map of used (non-automatic) list styles in the project
    const wxRichTextConcordanceHashMap& GetUsedListStyles() const { return m_usedListStyles; }

    /// Returns a map of used (non-automatic) box styles in the project
    const wxRichTextConcordanceHashMap& GetUsedBoxStyles() const { return m_usedBoxStyles; }

    /// Returns a list of used (non-automatic) paragraph styles in the project
    wxArrayString GetUsedParagraphStyleNames() const { return GetUsedStyleNames(m_usedParagraphStyles); }

    /// Returns a list of used (non-automatic) character styles in the project
    wxArrayString GetUsedCharacterStyleNames() const { return GetUsedStyleNames(m_usedCharacterStyles); }

    /// Returns a list of used (non-automatic) list styles in the project
    wxArrayString GetUsedListStyleNames() const { return GetUsedStyleNames(m_usedListStyles); }

    /// Returns a list of used (non-automatic) box styles in the project
    wxArrayString GetUsedBoxStyleNames() const { return GetUsedStyleNames(m_usedBoxStyles); }

    /// Returns a list of the used fonts in the project
    wxArrayString GetUsedFontNames() const { return GetUsedStyleNames(m_usedFonts); }

    /// Returns a list of the strings in the given hash map
    wxArrayString GetUsedStyleNames(const wxRichTextConcordanceHashMap& map) const;

    /// Is this style found?
    bool HasParagraphStyle(const wxString& style) const { return HasStyle(m_usedParagraphStyles, style); }

    /// Is this style found?
    bool HasCharacterStyle(const wxString& style) const { return HasStyle(m_usedCharacterStyles, style); }

    /// Is this style found?
    bool HasListStyle(const wxString& style) const { return HasStyle(m_usedListStyles, style); }

    /// Is this style found?
    bool HasBoxStyle(const wxString& style) const { return HasStyle(m_usedBoxStyles, style); }

    /// Is this style found?
    bool HasStyle(const wxRichTextConcordanceHashMap& map, const wxString& style) const;

    /// Get the style count
    int GetParagraphStyleCount(const wxString& style) const { return GetStyleCount(m_usedParagraphStyles, style); }

    /// Get the style count
    int GetCharacterStyleCount(const wxString& style) const { return GetStyleCount(m_usedCharacterStyles, style); }

    /// Get the style count
    int GetListStyleCount(const wxString& style) const { return GetStyleCount(m_usedListStyles, style); }

    /// Get the style count
    int GetBoxStyleCount(const wxString& style) const { return GetStyleCount(m_usedBoxStyles, style); }

    /// Get the font name count
    int GetFontNameCount(const wxString& fontName) const { return GetStyleCount(m_usedFonts, fontName); }

    /// Get the style count
    int GetStyleCount(const wxRichTextConcordanceHashMap& map, const wxString& style) const;

    /// Add the style
    void AddParagraphStyle(const wxString& style) { AddStyle(m_usedParagraphStyles, style); }

    /// Add the style
    void AddCharacterStyle(const wxString& style) { AddStyle(m_usedCharacterStyles, style); }

    /// Add the style
    void AddListStyle(const wxString& style) { AddStyle(m_usedListStyles, style); }

    /// Add the style
    void AddBoxStyle(const wxString& style) { AddStyle(m_usedBoxStyles, style); }

    /// Add font name
    void AddFontName(const wxString& fontName) { AddStyle(m_usedFonts, fontName); }

    /// Add the style
    void AddStyle(wxRichTextConcordanceHashMap& map, const wxString& style);

    /// Get the id/bookmark from the object, if any
    static wxString GetBookmark(wxRichTextObject* obj);

    /// Finding what?
    static bool Finding(int options, int flag) { return (options & flag) != 0; }

public:

    wxRichTextConcordanceItemPtrArray   m_items;
    wxRichTextConcordanceHashMap        m_idHashMap;
    wxArrayInt                          m_documentIds;
    int                                 m_updatePhase;
    wxStringTable*                      m_stringTable; // for translations

    wxRichTextConcordanceHashMap        m_usedParagraphStyles;
    wxRichTextConcordanceHashMap        m_usedCharacterStyles;
    wxRichTextConcordanceHashMap        m_usedListStyles;
    wxRichTextConcordanceHashMap        m_usedBoxStyles;
    wxRichTextConcordanceHashMap        m_usedFonts;
};

#endif
    // _RICHTEXTCONCORDANCE_H_
