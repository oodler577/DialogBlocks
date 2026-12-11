/////////////////////////////////////////////////////////////////////////////
// Name:        richtextcontents.h
// Purpose:     Generic table of contents processing and data structures.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTCONTENTS_H_
#define _ANTHEMION_RICHTEXTCONTENTS_H_

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextbufmanip.h"

class ebNavMap;
class wxRichTextLinkStyles;

/*!
    @class wxTOCLevelInfo

    Holds information about one level of the table of contents.
  */

class wxTOCLevelInfo: public wxObject
{
DECLARE_DYNAMIC_CLASS(wxTOCLevelInfo)

public:
 
    wxTOCLevelInfo() { Init(); }
    wxTOCLevelInfo(const wxTOCLevelInfo& level) { Init(); Copy(level); }
    ~wxTOCLevelInfo() {}

    void Copy(const wxTOCLevelInfo& level);
    void Init();
    void operator=(const wxTOCLevelInfo& level) { Copy(level); }
    bool operator==(const wxTOCLevelInfo& level) const;

    int             m_level;
    wxString        m_styleName;
    wxString        m_matchStyle; // the style to match. By default, Heading <level>

    bool            m_matchSecondaryHeadings;
    wxString        m_matchStyleSecondaryHeading;
    wxString        m_headingSeparator; // the separator between primary and secondary headings in the TOC

    wxString        m_groupHeadingSeparator; // the separator between grouped headings
    bool            m_groupHeadings; // Group headings in one paragraph

    bool            m_enabled;
    bool            m_linkEnabled;
};

WX_DECLARE_OBJARRAY(wxTOCLevelInfo, wxTOCLevelInfoArray);

/*!
    @class wxTOCInfo

    Holds information about the table of contents and how it should be presented.
  */

class wxTOCInfo: public wxObject
{
DECLARE_DYNAMIC_CLASS(wxTOCInfo)

public:
 
    wxTOCInfo() { Init(); }
    wxTOCInfo(const wxTOCInfo& info) { Init(); Copy(info); }
    ~wxTOCInfo() {}

    void Copy(const wxTOCInfo& info);
    void Init();
    void operator=(const wxTOCInfo& info) { Copy(info); }
    bool operator==(const wxTOCInfo& info) const;

    void Clear();

    void InitDefaults();
    void InitLevels();

    const wxString& GetTocTitle() const { return m_tocTitle; }
    void SetTocTitle(const wxString& title) { m_tocTitle = title; }

    const wxString& GetTocTitleStyle() const { return m_tocTitleStyle; }
    void SetTocTitleStyle(const wxString& style) { m_tocTitleStyle = style; }

    const wxString& GetTOCUrlStyle() const { return m_tocURLStyle; }
    void SetTOCUrlStyle(const wxString& style) { m_tocURLStyle = style; }

    const wxString& GetListStyle() const { return m_listStyle; }
    void SetListStyle(const wxString& style) { m_listStyle = style; }

    int GetMaxLevels() const { return m_maxLevel; }
    void SetMaxLevels(int m) { m_maxLevel = m; }
    
    const wxTOCLevelInfoArray& GetLevels() const { return m_levels; }
    wxTOCLevelInfoArray& GetLevels() { return m_levels; }

#if 0
    // Which headings we auto-label
    const wxArrayString& GetValidHeadingStyles() const { return m_validHeadingStyles; }
    wxArrayString& GetValidHeadingStyles() { return m_validHeadingStyles; }
    void SetValidHeadingStyles(const wxArrayString& headings) { m_validHeadingStyles = headings; }
#endif

    // Which headings we would like to remove from the TOC
    const wxArrayString& GetHeadingsToRemove() const { return m_headingsToRemove; }
    wxArrayString& GetHeadingsToRemove() { return m_headingsToRemove; }
    void SetHeadingsToRemove(const wxArrayString& headings) { m_headingsToRemove = headings; }

    bool GetAutoGenerateTOC() const { return m_autoGenerateTOC; }
    void SetAutoGenerateTOC(bool autoGenerate) { m_autoGenerateTOC = autoGenerate; }

    /// May not want to override existing bookmarks
    bool GetAutoGenerateBookmarks() const { return m_autoGenerateBookmarks; }
    void SetAutoGenerateBookmarks(bool autoGenerate) { m_autoGenerateBookmarks = autoGenerate; }

    /// Use the depth of the document instead of the heading style
    bool GetUseSectionDepth() const { return m_useSectionDepth; }
    void SetUseSectionDepth(bool useDepth) { m_useSectionDepth = useDepth; }

    /// Overwrite contents page text on regeneration
    bool GetOverwriteExistingText() const { return m_overwriteExistingText; }
    void SetOverwriteExistingText(bool overwrite) { m_overwriteExistingText = overwrite; }

    /// Always add an entry for a section, even if no headings were found
    bool GetAlwaysAddEntryForSection() const { return m_alwaysAddEntryForSection; }
    void SetAlwaysAddEntryForSection(bool alwaysAdd) { m_alwaysAddEntryForSection = alwaysAdd; }

    /// Whether to link headings back to the TOC
    bool GetLinkBackToTOC() const { return m_linkBackToTOC; }
    void SetLinkBackToTOC(bool linkBack) { m_linkBackToTOC = linkBack; }

    /// The TOC target to link back to. Call this from the application before
    /// collecting the bookmarks and populating the TOC.
    const wxString& GetTOCLinkTarget() const { return m_tocTarget; }
    void SetTOCLinkTarget(const wxString& target) { m_tocTarget = target; }
    
    /// The unique name of this table
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// The guide type corresponding to the type of table
    const wxString& GetGuideType() const { return m_guideType; }
    void SetGuideType(const wxString& type) { m_guideType = type; }

    /// "table-of-contents" "custom-index", "illustration-index", "table-index"
    /// Non-TOC types may be implemented simply as custom indexes for ODT
    /// since we don't use fields to collect items
    wxString GetIndexType() const { return m_indexType; }
    void SetIndexType(const wxString& indexType) { m_indexType = indexType; }

    /// Gets arrays of names and strings
    static bool GetAvailableIndexTypes(wxArrayString& typeNames, wxArrayString& displayNames);

    /// Gets default title for a given type
    static wxString GetDefaultTitleForType(const wxString& type);

    /// Leader character for filling space to number, e.g. dot or space
    const wxString& GetLeaderChar() const { return m_leaderChar; }
    void SetLeaderChar(const wxString& leader) { m_leaderChar = leader; }

    /// The optional id identifying the page containing the TOC. There might be several pages.
    long GetContentsPageId() const { return m_contentsPageId; }
    void SetContentsPageId(long id) { m_contentsPageId = id; }

    /// The page representing the starting point for scanning for entries
    long GetRangeFromId() const { return m_rangeFromId; }
    void SetRangeFromId(long id) { m_rangeFromId = id; }

    /// The title of the start page, for user convenience
    const wxString& GetRangeFromTitle() const { return m_rangeFromTitle; }
    void SetRangeFromTitle(const wxString& title) { m_rangeFromTitle = title; }

    /// The page representing the starting point for scanning for entries
    long GetRangeToId() const { return m_rangeToId; }
    void SetRangeToId(long id) { m_rangeToId = id; }

    /// The title of the end page, for user convenience
    const wxString& GetRangeToTitle() const { return m_rangeToTitle; }
    void SetRangeToTitle(const wxString& title) { m_rangeToTitle = title; }

    /// Sort the TOC after collection
    bool GetSortTOC() const { return m_sortTOC; }
    void SetSortTOC(bool sort) { m_sortTOC = sort; }

    /// Optimise links, especially for Kindle
    bool GetOptimiseLinks() const { return m_optimiseLinks; }
    void SetOptimiseLinks(bool opt) { m_optimiseLinks = opt; }

    /// Save to a stream
    bool Save(wxOutputStream& stream);

    /// Load from a stream
    bool Load(wxInputStream& stream);

    /// Finds the index of the level appropriate for this heading
    int FindLevelForMatchingHeading(const wxString& heading, bool& isSecondary, wxString* matchingStyle = NULL) const;

    /// Assigns labels to Heading paragraph styles 
    // int AssignBookmarksToHeadings(joTextSectionScrap* section, wxRichTextBuffer& buffer, int docDepth, ebNavMap& navMap);

    /// Add TOC heading
    // bool AddTOCHeading(wxRichTextBuffer& tocBuffer);

    /// Find the valid heading styles
    //bool FindValidHeadingStyles();

    /// Make a suitable name to add to automatic bookmarks designated for a particular
    /// TOC
    wxString MakeAutoBookmarkId() const;

    /// Get the id, label for the source string
    static bool ParseId(const wxString& source, long& id, wxString& anchor);

    /// Compose the combined id, label
    static wxString CombineId(long id, const wxString& anchor);

    /// Find the index of an entry containing this document id
    static int FindEntryById(const ebNavMap& sourceNavmap, long id);

    /// Find the range of the content with attributes that matches this URL
    static wxRichTextRange GetRangeForURL(const wxRichTextRange& urlRange, const wxString& url);

    /// Validate bookmark
    static bool BookMarkIsValid(const wxString& bookmark, wxString& msg);

    /// Make bookmark valid
    static wxString MakeBookMarkValid(const wxString& bookmark);

public:
    wxString            m_tocTitle;
    wxString            m_tocTitleStyle;
    wxString            m_tocURLStyle;
    wxString            m_listStyle;
    int                 m_maxLevel;
    bool                m_autoGenerateTOC;
    bool                m_autoGenerateBookmarks; // What did I mean by this?
    bool                m_useSectionDepth;
    bool                m_overwriteExistingText;
    bool                m_alwaysAddEntryForSection;
    bool                m_linkBackToTOC; // Link headings to TOC: not yet implemented
    bool                m_sortTOC; // Sort TOC after collection
    bool                m_optimiseLinks; // Move link endpoint if necessary
    wxString            m_tocTarget; // A link target for the TOC for headings to link back to
    wxTOCLevelInfoArray m_levels;
    //wxArrayString       m_validHeadingStyles;
    wxArrayString       m_headingsToRemove;

    wxString            m_name; // The unique name of this table
    wxString            m_guideType; // The guide type corresponding to the type of table
    long                m_contentsPageId; // The optional id identifying the page containing the TOC. There might be several pages.
    long                m_rangeFromId; // The page representing the starting point for scanning for entries
    wxString            m_rangeFromTitle; // The title of the start page, for user convenience
    long                m_rangeToId; // The page representing the starting point for scanning for entries
    wxString            m_rangeToTitle; // The title of the end page, for user convenience

    // "table-of-contents" "custom-index", "illustration-index", "table-index"
    // Non-TOC types may be implemented simply as custom indexes for ODT
    // since we don't use fields to collect items
    wxString            m_indexType;

    // Leader character for filling space to number, e.g. dot or space
    wxString            m_leaderChar;
};

#define joMAX_NO_TOC_LEVELS 6

/*
    @class wxRichTextTableOfContentsProcessor

    Class with table of contents manipulation functions.
  
*/

class wxRichTextTableOfContentsProcessor: public wxRichTextBufferManipulation
{
DECLARE_CLASS(wxRichTextTableOfContentsProcessor)

public: 
    wxRichTextTableOfContentsProcessor() { Init(); }

    void Init() {}

    /// Check that the nav map levels make sense.
    static bool CheckNavMapIntegrity(ebNavMap& map, wxString& msg, wxString& untranslatedMsg);

    /// Assigns bookmarks to Heading paragraph styles, and also add a page link to
    /// the nav map, assuming the form id,bookmark where is is unique page id.
    static int AssignBookmarksToHeadings(wxTOCInfo& info, wxRichTextBuffer& buffer,
        int docDepth, ebNavMap& navMap, long id, const wxString& sectionTitle,
        int& actuallyChanged, int& bookmarkCounter, int& headingsFound, bool showInTOC, bool showInNavMap, const wxString& autoBookmarkId = wxEmptyString,
        const wxArrayString& existingBookmarks = wxArrayString());

    /// Add TOC items for this document from the nav map
    static int AddTOCItemsToContentsBuffer(const wxRichTextLinkStyles& linkStyles, wxTOCInfo& info, const ebNavMap& navMap, wxRichTextBuffer& tocBuffer, long tableOfContentsDocId);

    /// Add TOC heading
    static bool AddTOCHeading(wxTOCInfo& info, wxRichTextBuffer& tocBuffer);

    /// Create a unique automatic bookmark
    static wxString CreateAutoBookmark(const wxString& extraId,
                        int& labelCounter, const wxArrayString& existingBookmarks);
};

#endif
    // _ANTHEMION_RICHTEXTCONTENTS_H_
