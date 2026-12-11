/////////////////////////////////////////////////////////////////////////////
// Name:        richtextcontents.cpp
// Purpose:     Generic table of contents processing and data structures.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/richtext/richtextbuffer.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextcontents.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextlinkstyles.h"
#include "richtextutils/richtextmiscobjects.h"
#include "variantutils/variantutils.h"
#include "epubutils/epub_utils.h"
#include "datautils/datautils.h"

#include "wx/arrimpl.cpp"

IMPLEMENT_DYNAMIC_CLASS(wxTOCLevelInfo, wxObject)

WX_DEFINE_OBJARRAY(wxTOCLevelInfoArray)

void wxTOCLevelInfo::Copy(const wxTOCLevelInfo& level)
{
    m_level = level.m_level;
    m_styleName = level.m_styleName;
    m_matchStyle = level.m_matchStyle;
    m_matchStyleSecondaryHeading = level.m_matchStyleSecondaryHeading;
    m_matchSecondaryHeadings = level.m_matchSecondaryHeadings;
    m_headingSeparator = level.m_headingSeparator;
    m_enabled = level.m_enabled;
    m_linkEnabled = level.m_linkEnabled;
    m_groupHeadings = level.m_groupHeadings;
    m_groupHeadingSeparator = level.m_groupHeadingSeparator;
}

void wxTOCLevelInfo::Init()
{
    m_level = -1;
    m_enabled = true;
    m_linkEnabled = true;
    m_groupHeadings = false;
    m_matchSecondaryHeadings = false;
    m_headingSeparator = wxT(": ");
    m_groupHeadingSeparator = wxT(" | ");
}

bool wxTOCLevelInfo::operator==(const wxTOCLevelInfo& level) const
{
    return (
        m_level == level.m_level &&
        m_styleName == level.m_styleName &&
        m_matchStyle == level.m_matchStyle &&
        m_matchSecondaryHeadings == level.m_matchSecondaryHeadings &&
        m_matchStyleSecondaryHeading == level.m_matchStyleSecondaryHeading &&
        m_headingSeparator == level.m_headingSeparator &&
        m_groupHeadings == level.m_groupHeadings &&
        m_groupHeadingSeparator == level.m_groupHeadingSeparator &&
        m_enabled == level.m_enabled &&
        m_linkEnabled == level.m_linkEnabled
        );
}

IMPLEMENT_DYNAMIC_CLASS(wxTOCInfo, wxObject)

void wxTOCInfo::Copy(const wxTOCInfo& info)
{
    m_tocTitle = info.m_tocTitle;
    m_maxLevel = info.m_maxLevel;
    m_levels = info.m_levels;
    m_tocTitleStyle = info.m_tocTitleStyle;
    m_tocURLStyle = info.m_tocURLStyle;
    m_listStyle = info.m_listStyle;
    m_autoGenerateTOC = info.m_autoGenerateTOC;
    m_autoGenerateBookmarks = info.m_autoGenerateBookmarks;
    m_useSectionDepth = info.m_useSectionDepth;
    m_overwriteExistingText = info.m_overwriteExistingText;
    //m_validHeadingStyles = info.m_validHeadingStyles;
    m_headingsToRemove = info.m_headingsToRemove;
    m_alwaysAddEntryForSection = info.m_alwaysAddEntryForSection;
    m_linkBackToTOC = info.m_linkBackToTOC;
    m_sortTOC = info.m_sortTOC;
    m_optimiseLinks = info.m_optimiseLinks;
    m_tocTarget = info.m_tocTarget;

    m_name = info.m_name;
    m_guideType = info.m_guideType;
    m_indexType = info.m_indexType;
    m_leaderChar = info.m_leaderChar;
    m_contentsPageId = info.m_contentsPageId;
    m_rangeFromId = info.m_rangeFromId;
    m_rangeFromTitle = info.m_rangeFromTitle;
    m_rangeToId = info.m_rangeToId;
    m_rangeToTitle = info.m_rangeToTitle;
}

void wxTOCInfo::Init()
{
    m_maxLevel = 3;
    m_autoGenerateTOC = false;
    m_autoGenerateBookmarks = true;
    m_useSectionDepth = false;
    m_overwriteExistingText = true;
    m_alwaysAddEntryForSection = true;
    m_linkBackToTOC = false;
    m_sortTOC = false;
    m_optimiseLinks = true;

    m_name = wxT("Table of Contents");
    m_guideType = wxT("toc");
    m_indexType = wxT("table-of-contents");
    m_leaderChar = wxT(".");
    m_contentsPageId = -1;
    m_rangeFromId = -1;
    m_rangeToId = -1;
}

void wxTOCInfo::Clear()
{
    m_levels.Clear();
    //m_validHeadingStyles.Clear();
    m_headingsToRemove.Clear();
}

bool wxTOCInfo::operator==(const wxTOCInfo& info) const
{
    if (m_levels.GetCount() != info.m_levels.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_levels.GetCount(); i++)
    {
        if (!(m_levels[i] == info.m_levels[i]))
            return false;
    }

    return (
        m_tocTitle == info.m_tocTitle &&
        m_tocTitleStyle == info.m_tocTitleStyle &&
        m_maxLevel == info.m_maxLevel &&
        m_useSectionDepth == info.m_useSectionDepth &&
        m_autoGenerateBookmarks == info.m_autoGenerateBookmarks &&
        m_autoGenerateTOC == info.m_autoGenerateTOC &&
        m_overwriteExistingText == info.m_overwriteExistingText &&
        m_tocURLStyle == info.m_tocURLStyle &&
        m_listStyle == info.m_listStyle &&
        m_linkBackToTOC == info.m_linkBackToTOC &&
        m_sortTOC == info.m_sortTOC &&
        m_optimiseLinks == info.m_optimiseLinks &&
        DataUtilities::ArrayToString(m_headingsToRemove) == DataUtilities::ArrayToString(info.m_headingsToRemove) &&

        m_name == info.m_name &&
        m_guideType == info.m_guideType &&
        m_indexType == info.m_indexType &&
        m_leaderChar == info.m_leaderChar &&
        m_contentsPageId == info.m_contentsPageId &&
        m_rangeFromId == info.m_rangeFromId &&
        m_rangeFromTitle == info.m_rangeFromTitle &&
        m_rangeToId == info.m_rangeToId &&
        m_rangeToTitle == info.m_rangeToTitle
        );
}

void wxTOCInfo::InitDefaults()
{
    Clear();

    m_tocTitle = wxT("Table of Contents");
    m_tocURLStyle = wxT("URL");
    m_listStyle = wxT("(none)");
    m_maxLevel = 3; // (1 - 6)
    m_autoGenerateBookmarks = true;
    m_useSectionDepth = false;
    m_overwriteExistingText = true;
    m_alwaysAddEntryForSection = true;
    m_linkBackToTOC = false;
    m_sortTOC = false;
    m_optimiseLinks = true;
    m_tocTarget = wxEmptyString;

    m_tocTitleStyle = wxT("TOC Heading");

    m_name = wxT("Table of Contents");
    m_guideType = wxT("toc");
    m_indexType = wxT("table-of-contents");
    m_leaderChar = wxT(".");
    m_contentsPageId = -1;
    m_rangeFromId = -1;
    m_rangeToId = -1;
    m_rangeFromTitle = wxEmptyString;
    m_rangeToTitle = wxEmptyString;

    InitLevels();
}

void wxTOCInfo::InitLevels()
{
    m_levels.Clear();
    size_t i;
    for (i = 0; i < joMAX_NO_TOC_LEVELS; i++)
    {
        wxTOCLevelInfo level;
        level.m_level = i;
        level.m_matchStyle = wxString::Format(wxT("Heading %d*"), (int) (i+1));
        level.m_styleName = wxString::Format(wxT("TOC Entry %d"), (int) (i+1));
        level.m_enabled = true;

        m_levels.Add(level);

        //m_validHeadingStyles.Add(level.m_matchStyle);
    }
}

#if 0
// Actually this is now obsolete because we do pattern matching and
// check against each pattern, not in this list of styles.
bool wxTOCInfo::FindValidHeadingStyles()
{
    m_validHeadingStyles.Clear();

    wxASSERT(m_levels.GetCount() > 0);

    int i;
    for (i = 0; i < m_maxLevel; i++)
    {
        if (i < (int) m_levels.GetCount())
        {
            wxString matchStyle = m_levels[i].m_matchStyle;
            if (m_validHeadingStyles.Index(matchStyle) == wxNOT_FOUND)
                m_validHeadingStyles.Add(matchStyle);
        }
    }

    return true;
}
#endif

// Make a suitable name to add to automatic bookmarks designated for a particular
// TOC
wxString wxTOCInfo::MakeAutoBookmarkId() const
{
    wxString s(m_name);
    if (s.IsEmpty())
        s = m_tocTitle;
    s.MakeLower();
    s = MakeBookMarkValid(s);
    return s;
}

// Save to a stream
bool wxTOCInfo::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_tocTitle, wxT("toc-info-title"));
    helper.Write(m_tocTitleStyle, wxT("toc-info-title-style"));
    helper.Write(m_tocURLStyle, wxT("toc-info-url-style"));    
    helper.Write(m_listStyle, wxT("toc-info-list-style"));
    helper.Write(m_maxLevel, wxT("toc-info-max-levels"));
    helper.Write(m_useSectionDepth, wxT("toc-info-use-section-depth"));
    helper.Write(m_autoGenerateTOC, wxT("toc-info-auto-generate-toc"));
    helper.Write(m_autoGenerateBookmarks, wxT("toc-info-auto-generate-bookmarks"));
    helper.Write(m_overwriteExistingText, wxT("toc-info-overwrite-existing-text"));
    helper.Write(m_alwaysAddEntryForSection, wxT("toc-info-always-add-entry-for-section"));
    helper.Write(m_linkBackToTOC, wxT("toc-info-link-back-to-toc"));
    helper.Write(m_sortTOC, wxT("toc-info-sort"));
    helper.Write(m_optimiseLinks, wxT("toc-info-optimise-links"));
    helper.Write(DataUtilities::ArrayToString(m_headingsToRemove), wxT("toc-info-headings-to-remove"));
    helper.Write((int) m_levels.GetCount(), wxT("toc-info-level-count"));

    helper.Write(m_name, wxT("toc-info-name"));
    helper.Write(m_guideType, wxT("toc-info-guide-type"));
    helper.Write(m_indexType, wxT("toc-info-index-type"));
    helper.Write(m_leaderChar, wxT("toc-info-leader-char"));
    helper.Write(m_contentsPageId, wxT("toc-info-contents-page-id"));
    helper.Write(m_rangeFromId, wxT("toc-info-range-from-id"));
    helper.Write(m_rangeFromTitle, wxT("toc-info-range-from-title"));
    helper.Write(m_rangeToId, wxT("toc-info-range-to-id"));
    helper.Write(m_rangeToTitle, wxT("toc-info-range-to-title"));
    
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_levels.GetCount(); i++)
    {
        const wxTOCLevelInfo& level = m_levels[i];

        helper.Write(level.m_styleName, wxT("toc-level-style-name"));
        helper.Write(level.m_matchStyle, wxT("toc-level-match-style"));
        helper.Write(level.m_matchSecondaryHeadings, wxT("toc-level-match-secondary-headings"));
        if (!level.m_matchStyleSecondaryHeading.IsEmpty())
            helper.Write(level.m_matchStyleSecondaryHeading, wxT("toc-level-match-style-secondary"));
        if (level.m_headingSeparator != wxT(": ")) // don't write if the default
            helper.Write(level.m_headingSeparator, wxT("toc-level-heading-separator"));
        helper.Write(level.m_enabled, wxT("toc-level-enabled"));
        helper.Write(level.m_linkEnabled, wxT("toc-level-link-enabled"));
        if (level.m_groupHeadings)
        {
            helper.Write(level.m_groupHeadings, wxT("toc-level-group-headings"));
            helper.Write(level.m_groupHeadingSeparator, wxT("toc-level-group-heading-separator"));
        }
        
        helper.WriteEnd();
    }

    return true;
}

// Load from a stream
bool wxTOCInfo::Load(wxInputStream& stream)
{
    Clear();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant attr;
    while (helper.Read(attr))
    {
        wxString name = attr.GetName();

        if (name == wxT("toc-info-title"))
            m_tocTitle = attr.GetString();
        else if (name == wxT("toc-info-title-style"))
            m_tocTitleStyle = attr.GetString();
        else if (name == wxT("toc-info-url-style"))
            m_tocURLStyle = attr.GetString();
        else if (name == wxT("toc-info-list-style"))
            m_listStyle = attr.GetString();
        else if (name == wxT("toc-info-max-levels"))
            m_maxLevel = attr.GetLong();
        else if (name == wxT("toc-info-level-count"))
            count = attr.GetLong();
        else if (name == wxT("toc-info-auto-generate-toc"))
            m_autoGenerateTOC = attr.GetBool();
        else if (name == wxT("toc-info-auto-generate-bookmarks"))
            m_autoGenerateBookmarks = attr.GetBool();
        else if (name == wxT("toc-info-use-section-depth"))
            m_useSectionDepth = attr.GetBool();
        else if (name == wxT("toc-info-overwrite-existing-text"))
            m_overwriteExistingText = attr.GetBool();
        else if (name == wxT("toc-info-always-add-entry-for-section"))
            m_alwaysAddEntryForSection = attr.GetBool();
        else if (name == wxT("toc-info-headings-to-remove"))
            m_headingsToRemove = DataUtilities::StringToArray(attr.GetString());
        else if (name == wxT("toc-info-link-back-to-toc"))
            m_linkBackToTOC = attr.GetBool();
        else if (name == wxT("toc-info-sort"))
            m_sortTOC = attr.GetBool();
        else if (name == wxT("toc-info-optimise-links"))
            m_optimiseLinks = attr.GetBool();

        else if (name == wxT("toc-info-name"))
            m_name = attr.GetString();
        else if (name == wxT("toc-info-guide-type"))
            m_guideType = attr.GetString();
        else if (name == wxT("toc-info-index-type"))
            m_indexType = attr.GetString();
        else if (name == wxT("toc-info-leader-char"))
            m_leaderChar = attr.GetString();
        else if (name == wxT("toc-info-contents-page-id"))
            m_contentsPageId = attr.GetLong();
        else if (name == wxT("toc-info-range-from-id"))
            m_rangeFromId = attr.GetLong();
        else if (name == wxT("toc-info-range-from-title"))
            m_rangeFromTitle = attr.GetString();
        else if (name == wxT("toc-info-range-to-id"))
            m_rangeToId = attr.GetLong();
        else if (name == wxT("toc-info-range-to-title"))
            m_rangeToTitle = attr.GetString();

        attr.MakeNull();
    }

    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        wxTOCLevelInfo level;
        level.m_level = i;

        // Compatibility with when we didn't have this member
        bool readMatchSecondaryHeading = false;

        while (helper.Read(attr))
        {
            wxString name = attr.GetName();
            
            if (name == wxT("toc-level-style-name"))
                level.m_styleName = attr.GetString();
            else if (name == wxT("toc-level-match-style"))
                level.m_matchStyle = attr.GetString();
            else if (name == wxT("toc-level-match-style-secondary"))
                level.m_matchStyleSecondaryHeading = attr.GetString();
            else if (name == wxT("toc-level-match-secondary-headings"))
            {
                level.m_matchSecondaryHeadings = attr.GetBool();
                readMatchSecondaryHeading = true;
            }
            else if (name == wxT("toc-level-heading-separator"))
                level.m_headingSeparator = attr.GetString();
            else if (name == wxT("toc-level-enabled"))
                level.m_enabled = attr.GetBool();
            else if (name == wxT("toc-level-link-enabled"))
                level.m_linkEnabled = attr.GetBool();
            else if (name == wxT("toc-level-group-headings"))
                level.m_groupHeadings = attr.GetBool();
            else if (name == wxT("toc-level-group-heading-separator"))
                level.m_groupHeadingSeparator = attr.GetString();

            attr.MakeNull();
        }

        if (!readMatchSecondaryHeading && !level.m_matchStyleSecondaryHeading.IsEmpty())
            level.m_matchSecondaryHeadings = true;

        m_levels.Add(level);
    }

    if (m_levels.GetCount() == 0)
    {
        InitLevels();
    }

    //FindValidHeadingStyles();

    return true;
}

// Finds the index of the level appropriate for this heading
int wxTOCInfo::FindLevelForMatchingHeading(const wxString& heading, bool& isSecondary, wxString* matchingStyle) const
{
    size_t i;
    for (i = 0; i < m_levels.GetCount(); i++)
    {
        {
            wxStringMatch stringMatch;
            int idx = -1;
            stringMatch.Compile(m_levels[i].m_matchStyle, true /* ignore spaces */);

            if (stringMatch.Matches(heading, idx))
            {
                if (matchingStyle && idx != -1 && idx < (int) stringMatch.GetPatterns().GetCount())
                    * matchingStyle = stringMatch.GetPatterns()[idx];

                isSecondary = false;
                return (int) i;
            }
        }

        if (m_levels[i].m_matchSecondaryHeadings && !m_levels[i].m_matchStyleSecondaryHeading.IsEmpty())
        {
            wxStringMatch stringMatch;
            int idx = -1;
            stringMatch.Compile(m_levels[i].m_matchStyleSecondaryHeading, true /* ignore spaces */);

            if (stringMatch.Matches(heading, idx))
            {
                isSecondary = true;

                if (matchingStyle && idx != -1 && idx < (int) stringMatch.GetPatterns().GetCount())
                    * matchingStyle = stringMatch.GetPatterns()[idx];

                return (int) i;
            }
        }
    }
    return -1;
}

// Get the id, label for the source string
bool wxTOCInfo::ParseId(const wxString& source, long& id, wxString& anchor)
{
    wxString idStr;
    if (source.Find(wxT(",")) != wxNOT_FOUND)
    {
        idStr = source.BeforeFirst(wxT(','));
        anchor = source.AfterFirst(wxT(','));
    }
    else
        idStr = source;

    if (idStr.IsNumber())
        return idStr.ToLong(& id);
    else
        return false;
}

// Compose the combined id, label
wxString wxTOCInfo::CombineId(long id, const wxString& anchor)
{
    wxString source;
    wxString strId = wxString::Format(wxT("%ld"), id);
    if (!anchor.IsEmpty())
        source = strId + wxT(",") + anchor;
    else
        source = strId;
    return source;
}

// Find the index of an entry containing this document id
int wxTOCInfo::FindEntryById(const ebNavMap& sourceNavmap, long id)
{
    size_t i;
    for (i = 0; i < sourceNavmap.GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = sourceNavmap.GetItems()[i];
        long thisId = -1;
        wxString anchor;
        if (ParseId(item.m_source, thisId, anchor) && thisId == id)
            return (int) i;
    }

    return -1;
}

// Find the range of the content with attributes that match this URL
wxRichTextRange wxTOCInfo::GetRangeForURL(const wxRichTextRange& urlRange, const wxString& url)
{
    // TODO
    wxRichTextRange range;
    return range;
}

// Validate bookmark
bool wxTOCInfo::BookMarkIsValid(const wxString& bookmark, wxString& msg)
{
    return wxRichTextBookmarkIsValid(bookmark, msg);
}

// Make bookmark valid
// NOTE: redundant since we don't alter the bookmark at this stage, only at the output stage,
// e.g. in richtexthtml_adv.cpp when exporting bookmarks and links, and in epub_utils.cpp when
// outputing the NCX file.
wxString wxTOCInfo::MakeBookMarkValid(const wxString& bookmark)
{
    wxString b = bookmark;
    size_t i;
    for (i = 0; i < b.Length(); i++)
    {
        wxChar ch = b[i];
        if (!wxIsalnum(ch) && ch != wxT('-') && ch != wxT('_'))
        {
            b[i] = wxT('_');
        }
    }
    return b;
}

// Gets arrays of names and strings
bool wxTOCInfo::GetAvailableIndexTypes(wxArrayString& typeNames, wxArrayString& displayNames)
{
    typeNames.Add(wxT("table-of-contents"));    displayNames.Add(wxT("Table of contents"));
    typeNames.Add(wxT("illustration-index"));   displayNames.Add(wxT("Illustration index"));
    typeNames.Add(wxT("table-index"));          displayNames.Add(wxT("Table index"));
    typeNames.Add(wxT("custom-index"));         displayNames.Add(wxT("Custom index"));
    return true;
}

// Gets default title for a given type
wxString wxTOCInfo::GetDefaultTitleForType(const wxString& type)
{
    wxString title;
    if (type == wxT("illustration-index"))
        title = wxT("Illustration Index");
    else if (type == wxT("table-index"))
        title = wxT("Table Index");
    else if (type == wxT("custom-index"))
        title = wxT("Custom Index");
    else
        title = wxT("Table of Contents");
    return title;
}

IMPLEMENT_CLASS(wxRichTextTableOfContentsProcessor, wxRichTextBufferManipulation)

// Check that the nav map levels make sense.
bool wxRichTextTableOfContentsProcessor::CheckNavMapIntegrity(ebNavMap& map, wxString& msg, wxString& untranslatedMsg)
{
    int currentLevel = 0;
    size_t i;
    for (i = 0; i < map.GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = map.GetItems()[i];
        
        if (item.m_showInNavMap)
        {
            if (item.m_level > currentLevel + 1)
            {
                msg = wxString::Format(_("Section \"%s\" has a level (%d) greater than the previous level plus one."), item.m_title.c_str(), item.m_level);
                untranslatedMsg = wxT("Section has a level greater than the previous level plus one.");
                return false;
            }
            else
            {
                currentLevel = item.m_level;
            }
        }
    }

    return true;
}

wxString wxRichTextTableOfContentsProcessor::CreateAutoBookmark(const wxString& extraId,
                int& labelCounter, const wxArrayString& existingBookmarks)
{
    wxString value;
    while (value.IsEmpty() || (existingBookmarks.Index(value) != wxNOT_FOUND))
    {
        value = wxString::Format(wxT("auto_bookmark_%s%d"), extraId.c_str(), labelCounter);
        labelCounter ++;
    }

    return value;
}

static bool wxRichTextTableOfContentsProcessorIsAscii(wxRichTextObject* obj)
{
    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
    if (textObj)
    {
        const wxString& text = textObj->GetText();
        int asciiCount = 0;
        size_t i;
        for (i = 0; i < text.Length(); i++)
        {
            if (text[i] > 32)
                asciiCount ++;
        }
        return (asciiCount > 0);
    }
    else
        return false;
}

// Assigns bookmarks to Heading paragraph styles, and also add a page link to
// the nav map, assuming the form id,bookmark where is is unique page id.
int wxRichTextTableOfContentsProcessor::AssignBookmarksToHeadings(wxTOCInfo& info, wxRichTextBuffer& buffer, int docDepth, ebNavMap& navMap,
                                                                  long id, const wxString& sectionTitle, int& actuallyChanged, int& labelCounter,
                                                                  int& headingsFound, bool showInTOC, bool showInNavMap, const wxString& autoBookmarkId,
                                                                  const wxArrayString& existingBookmarks)
{
    int count = 0;
    int countTopLevel = 0;
    int paraCount = 0;
    // No - need them to be globally unique (as much as possible) in case of moving sections
    // around or sections being combined e.g. for a storyboard.
    //int labelCounter = 1;
    int currentNavMapCount = navMap.GetItems().GetCount();
    actuallyChanged = 0;
    wxString lineBreak = wxRichTextLineBreakChar;
    wxString extraBookmarkId;
    if (!autoBookmarkId.IsEmpty())
    {
        extraBookmarkId += autoBookmarkId;
        extraBookmarkId += wxT("_");
    }

    // Make sure we don't use the same bookmark twice, because this will cause an NCX error.
    wxArrayString bookmarksUsed;

    if (info.GetUseSectionDepth() && docDepth > info.GetMaxLevels())
        docDepth = info.GetMaxLevels();

    wxRichTextIterator it(& buffer);
    it.FirstParagraph();

    // TODO: add a single bookmark for first heading (or other) paragraph. Use this when adding
    // the single bookmark below.

    wxRichTextParagraph* firstPara = NULL;
    wxRichTextParagraph* firstParaWithTextObjects = NULL;

    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();

        if (!firstPara && para->GetRange().GetLength() > 1)
            firstPara = para;

        // Try to find a paragraph containing text objects for later,
        // in case the first paragraph is inadequate (just contains
        // special objects).
        if (!firstParaWithTextObjects)
        {
            wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
            while (node)
            {
                wxRichTextObject* child = node->GetData();
                wxRichTextPlainText* plainText = wxDynamicCast(child, wxRichTextPlainText);
                if (plainText && plainText->GetRange().GetLength() > 0)
                {
                    firstParaWithTextObjects = para;
                    node = NULL;
                    break;
                }
                node = node->GetNext();
            }
        }

        paraCount ++;

        int paraSize = 0;
        if (para)
            paraSize = para->GetRange().GetLength();

        const int minParaSize = 1;

        if (para && !info.GetUseSectionDepth() && para->GetAttributes().HasParagraphStyleName() && paraSize > minParaSize /* && info.GetValidHeadingStyles().Index(para->GetAttributes().GetParagraphStyleName()) != wxNOT_FOUND */)
        {
            wxString matchedStyle;
            bool isSecondaryHeading = false;
            int depth = info.FindLevelForMatchingHeading(para->GetAttributes().GetParagraphStyleName(), isSecondaryHeading, & matchedStyle) + 1;
            if (depth > 0)
            {
                const wxTOCLevelInfo& levelInfo = info.GetLevels()[depth-1];

                headingsFound ++;

                if (info.GetUseSectionDepth())
                    depth = docDepth;

                if (depth <= info.GetMaxLevels())
                {
                    bool thisChanged = true;
                    bool assignedBookmark = false;
                    wxString value;

                    if (!isSecondaryHeading)
                    {
                        // wxString value = wxString::Format(wxT("auto_bookmark_%s%d"), extraBookmarkId.c_str(), labelCounter);
                        value = CreateAutoBookmark(extraBookmarkId, labelCounter, existingBookmarks);

                        // Try to reuse existing bookmark if possible
                        wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
                        while (node)
                        {
                            wxRichTextObject* child = node->GetData();
                            bool useThis = true;
#if wxHAVE_RICHTEXT2
                            if (child->IsKindOf(CLASSINFO(wxRichTextTable)) || child->IsKindOf(CLASSINFO(wxRichTextBox)))
                                useThis = false;
#endif
                            if (useThis && child->GetRange().GetLength() > 0 && wxRichTextURLParser::HasBookmark(child))
                            {
                                // Avoid modifying index entries since this interferes with index processing
                                // and causes the index entry to potentially output repeated anchor names
                                // since there's no checking for duplicates within the index object generation.
                                // Also ignore other special objects, apart from bookmarks and images.
                                if (wxRichTextSpecialObject::IsSpecialObject(child))
                                {
                                    wxRichTextSpecialObject specialObject(child);
                                    if (specialObject.GetName() != wxT("bookmark") && specialObject.GetName() != wxT("image-properties")) // && specialObject != wxT("sequence") && specialObject != wxT("variable-set")
                                        useThis = false;
                                }
                                if (useThis)
                                {
                                    wxRichTextURLParser parser(node->GetData());
                                    if (parser.HasBookmark())
                                    {
                                        value = parser.GetBookmark();
                                        //wxMakeBookmarkValid(value);
                                        thisChanged = false;
                                        assignedBookmark = true;
                                        break;
                                    }
                                }
                            }
                            node = node->GetNext();
                        }

#ifdef wxHAVE_RICHTEXT2
                        if (!assignedBookmark && para->GetProperties().HasProperty(wxT("Id")) && !para->GetProperties().GetPropertyString(wxT("Id")).IsEmpty())
                        {
                            value = para->GetProperties().GetPropertyString(wxT("Id"));
                            //wxMakeBookmarkValid(value);
                            assignedBookmark = true;
                        }
#endif

                        // If we still don't have a bookmark, try to bookmark an existing object
                        if (!assignedBookmark)
                        {
                            // Problem with this is we might output several labels in HTML output.
                            // This is now catered for in the advanced HTML handler; but no other handlers.
                            node = para->GetChildren().GetFirst();
                            while (node)
                            {
                                wxRichTextObject* child = node->GetData();

                                bool useThis = true;
#if wxHAVE_RICHTEXT2
                                if (child->IsKindOf(CLASSINFO(wxRichTextTable)) || child->IsKindOf(CLASSINFO(wxRichTextBox)))
                                    useThis = false;
#endif

                                // Avoid modifying index entries since this interferes with index processing
                                // and causes the index entry to potentially output repeated anchor names
                                // since there's no checking for duplicates within the index object generation.
                                // Also ignore other special objects, apart from bookmarks and images.
                                if (useThis && wxRichTextSpecialObject::IsSpecialObject(child))
                                {
                                    wxRichTextSpecialObject specialObject(child);
                                    if (specialObject.GetName() != wxT("bookmark") && specialObject.GetName() != wxT("image-properties"))
                                        useThis = false;
                                }

                                wxRichTextURLParser parser(child);
                                if (parser.HasURL())
                                {
                                    // Don't override a URL with a bookmark. (This has to be a URL not a bookmark since
                                    // otherwise assignedBookmark would be true by now.)
                                    // However, if we make URLs and bookmarks coexist, we can use it.
                                    // CAN NOW USE IT
                                    // useThis = false;
                                }

                                if (useThis)
                                {
                                    parser.SetBookmark(value);
                                    parser.Set(child);
                                    assignedBookmark = true;

                                    if (child->GetRange().GetLength() > 0)
                                    {
                                        break;
                                    }
                                }

                                node = node->GetNext();
                            }

#if wxHAVE_RICHTEXT2
                            // Should be impossible to be in the situation where
                            // (a) we couldn't use an Id (because it didn't exist) and
                            // (b) we couldn't assign an Id (because it already existed)
                            // Therefore we can always assign a bookmark if we have a non-empty paragraph.
                            if (!assignedBookmark && (!para->GetProperties().HasProperty(wxT("Id")) || para->GetProperties().GetPropertyString(wxT("Id")).IsEmpty()))
                            {
                                para->GetProperties().SetProperty(wxT("Id"), value);
                                assignedBookmark = true;
                            }
#endif
                        }
                    }

                    if (assignedBookmark || isSecondaryHeading)
                    {
                        wxString title = RichTextUtilities::GetTextForParagraph(para);

                        title.Replace(lineBreak, wxT(" "));
                        title.Trim(true); title.Trim(false);

                        if (!title.IsEmpty() && info.GetHeadingsToRemove().Index(title) == wxNOT_FOUND)
                        {
                            if (para->GetAttributes().HasBulletText() && !para->GetAttributes().GetBulletText().IsEmpty())
                            {
                                wxString textNumber = para->GetAttributes().GetBulletText();
                                if (textNumber.Last() != wxT(' '))
                                    textNumber += wxT(" ");
                                title = textNumber + title;
                            }

                            if (isSecondaryHeading)
                            {
                                // Look back and append the heading to the last appropriate heading at this level.
                                // Currently, we only look back in the same document, otherwise we might append
                                // to the wrong heading.
                                int l = navMap.GetItems().GetCount() - 1;
                                while (l >= currentNavMapCount)
                                {
                                    ebNavMapItem& item(navMap.GetItems()[l]);

                                    if (item.m_level == depth)
                                    {
                                        item.m_title << levelInfo.m_headingSeparator;
                                        item.m_title << title;
                                        break;
                                    }

                                    l --;
                                }
                            }
                            else
                            {
                                ebNavMapItem item;
                                item.m_title = title;
                                item.m_level = depth; // check this is now 1...n
                                item.m_source = wxString::Format(wxT("%ld,%s"), id, value.c_str());
                                item.m_showInTOC = showInTOC;
                                item.m_showInNavMap = showInNavMap;
                                if (!levelInfo.m_linkEnabled)
                                    item.m_showInNavMap = false;

                                item.m_matchedStyle = matchedStyle;

                                navMap.GetItems().Add(item);

                                bookmarksUsed.Add(value);

                                count ++;

                                if (depth == 1)
                                    countTopLevel ++;
                            }
                        }

                        if (thisChanged)
                            actuallyChanged ++;
                    }
                }
            }
        }

        it.NextParagraph();
    }

    // New policy: only add an item if we didn't add ANY bookmarks, since adding a
    // level 1 item can mess up a perfectly good hierarchy.

    if (count == 0 && (info.GetAlwaysAddEntryForSection() || info.GetUseSectionDepth()))
    //if (countTopLevel == 0 && (info.GetAlwaysAddEntryForSection() || info.GetUseSectionDepth()))
    {
        wxString value;

        // wxString bookmarkValue = wxString::Format(wxT("auto_bookmark_%s%d"), extraBookmarkId.c_str(), labelCounter);
        wxString bookmarkValue = CreateAutoBookmark(extraBookmarkId, labelCounter, existingBookmarks);
        // labelCounter ++;

        wxList paragraphsToTry;

        if (firstPara && firstPara != firstParaWithTextObjects)
            paragraphsToTry.Append(firstPara);

        if (firstParaWithTextObjects)
            paragraphsToTry.Append(firstParaWithTextObjects);

        size_t i;
        for (i = 0; i < paragraphsToTry.GetCount(); i++)
        {
            wxRichTextParagraph* p = wxDynamicCast(paragraphsToTry[i], wxRichTextParagraph);
            if (p)
            {
                bool thisChanged = false;
                bool assignedBookmark = false;
                
                // Try to reuse existing bookmark if possible
                wxRichTextObjectList::compatibility_iterator node = p->GetChildren().GetFirst();
                while (node)
                {
                    wxRichTextObject* child = node->GetData();
                    bool useThis = true;
#if wxHAVE_RICHTEXT2
                    if (child->IsKindOf(CLASSINFO(wxRichTextTable)) || child->IsKindOf(CLASSINFO(wxRichTextBox)))
                        useThis = false;
#endif
                    if (useThis && child->GetRange().GetLength() > 0 && wxRichTextURLParser::HasBookmark(child))
                    {
                        // Avoid modifying index entries since this interferes with index processing
                        // and causes the index entry to potentially output repeated anchor names
                        // since there's no checking for duplicates within the index object generation.
                        // Also ignore other special objects, apart from bookmarks and images.
                        if (wxRichTextSpecialObject::IsSpecialObject(child))
                        {
                            wxRichTextSpecialObject specialObject(child);
                            if (specialObject.GetName() != wxT("bookmark") && specialObject.GetName() != wxT("image-properties"))
                                useThis = false;
                        }
                        if (useThis)
                        {
                            wxRichTextURLParser parser(child);
                            if (parser.HasBookmark())
                            {
                                wxString bm = parser.GetBookmark();
                                if (bookmarksUsed.Index(bm) == wxNOT_FOUND)
                                {
                                    value = parser.GetBookmark();
                                    //wxMakeBookmarkValid(value);
                                    thisChanged = false;
                                    assignedBookmark = true;
                                    break;
                                }
                            }
                        }
                    }
                    node = node->GetNext();
                }

                // Try to assign a bookmark to an existing object
                if (!assignedBookmark)
                {
                    node = p->GetChildren().GetFirst();
                    while (node)
                    {
                        wxRichTextObject* child = node->GetData();
                        
                        bool useThis = true;
#if wxHAVE_RICHTEXT2
                        if (child->IsKindOf(CLASSINFO(wxRichTextTable)) || child->IsKindOf(CLASSINFO(wxRichTextBox)))
                            useThis = false;
#endif
                        
                        // Avoid modifying index entries since this interferes with index processing
                        // and causes the index entry to potentially output repeated anchor names
                        // since there's no checking for duplicates within the index object generation.
                        // Also other special objects, except bookmark and image.
                        if (useThis && wxRichTextSpecialObject::IsSpecialObject(child))
                        {
                            wxRichTextSpecialObject specialObject(child);
                            if (specialObject.GetName() != wxT("bookmark") && specialObject.GetName() != wxT("image-properties"))
                                useThis = false;
                        }
                        
                        wxRichTextURLParser parser(child);
                        if (/* parser.HasURL() || */ parser.HasBookmark())
                        {
                            // Don't override a URL with a bookmark. (This has to be a URL not a bookmark since
                            // otherwise assignedBookmark would be true by now.)
                            // However, if we make URLs and bookmarks coexist, we can use it.
                            // USE IT if URL, since now can coexist. But keep HasBookmark test because there must be
                            // some reason we didn't already use it above (not sure why).
                            useThis = false;
                        }

                        if (useThis)
                        {
                            // Let's not assign it to e.g. a single line break or other difficult to see character.
                            // We need a better way of determining a suitable fragment, e.g. one with ASCII characters
                            if (!wxRichTextTableOfContentsProcessorIsAscii(child))
                                useThis = false;
                            else
                            {
                                parser.SetBookmark(bookmarkValue);
                                parser.Set(child);

                                value = bookmarkValue;
                                thisChanged = true;
                                assignedBookmark = true;

                                break;
                            }
                        }
                        
                        node = node->GetNext();
                    }
                }

                if (thisChanged)
                {
                    actuallyChanged ++;
                }

                if (assignedBookmark)
                {
                    // Stop searching through possible paragraphs to use
                    break;
                }
            }
        }

        // Give it at least one entry for the section as a whole
        wxString title = sectionTitle;
        if (info.GetHeadingsToRemove().Index(title) == wxNOT_FOUND)
        {
            ebNavMapItem item;
            
            item.m_title = title;
            item.m_level = docDepth;
            
            if (value.IsEmpty())
                item.m_source = wxString::Format(wxT("%ld"), id); // no bookmark - shouldn't happen generally
            else
                item.m_source = wxString::Format(wxT("%ld,%s"), id, value.c_str());

            item.m_showInTOC = showInTOC;
            item.m_showInNavMap = showInNavMap;

            if (!info.GetLevels()[docDepth-1].m_linkEnabled)
                item.m_showInNavMap = false;

            if (currentNavMapCount == (int) navMap.GetItems().GetCount())
                navMap.GetItems().Add(item);
            else
                // Insert in front of any non-top-level items we added. Otherwise,
                // ordering will be wrong.
                navMap.GetItems().Insert(item, navMap.GetItems().GetCount()-1);
        }

        count ++;
    }

    // New: try to ensure that the first entry is at the top of the section, or Kindle will chop off
    // content before it when navigating to it.
    if (info.GetOptimiseLinks() && count > 0 && int(navMap.GetItems().GetCount()) > currentNavMapCount)
    {
        // Is the first item not at the top of the buffer?
        ebNavMapItem& firstItem = navMap.GetItems()[currentNavMapCount];
        wxString firstBookmark;
        long id = 0;
        wxTOCInfo::ParseId(firstItem.m_source, id, firstBookmark);

        wxRichTextParagraph* firstPara = NULL;
        //int firstParaPosition = -1;

        wxRichTextIterator it2(& buffer);
        it2.FirstParagraph();
        int paraCount = 0;
        bool done = false;
        int hasContentCount = 0;
        while (it2.HasParagraph() && !done)
        {
            wxRichTextParagraph* para = it2.GetCurrentParagraph();
            bool isRef;
            wxString bookmark = RichTextUtilities::FindBookmark(para, isRef);

            if (!firstPara && ((para->GetRange().GetLength() > 1) || !bookmark.IsEmpty()))
            {
                firstPara = para;
                //firstParaPosition = paraCount;

                // If we have our bookmark, then nothing to optimise.
                if (RichTextUtilities::HasBookmark(para, firstBookmark))
                {
                    done = true;
                    break;
                }
            }

            if (RichTextUtilities::HasBookmark(para, firstBookmark))
            {
                // Is this bookmark below paragraphs which contain content?
                // If so, create a new bookmark in the first paragraph, and
                // link to that.

                if (hasContentCount > 0 && firstPara)
                {
                    bool isRef;
                    wxString existingBookmark = RichTextUtilities::FindBookmark(firstPara, isRef);
                    if (!existingBookmark.IsEmpty())
                    {
                        //wxMakeBookmarkValid(existingBookmark);
                        firstItem.m_source = wxString::Format(wxT("%ld,%s"), id, existingBookmark.c_str());
                    }
                    else
                    {
                        wxString bookmarkValue = CreateAutoBookmark(extraBookmarkId, labelCounter, existingBookmarks);

                        wxRichTextBookmarkObjectTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("bookmark")),
                            wxRichTextBookmarkObjectTemplate);
                        if (templ)
                        {
                            wxRichTextObject* o = firstPara->GetChildCount() > 0 ? firstPara->GetChild(0) : NULL;
                            templ->InsertBookmark(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), firstPara, bookmarkValue, o);
                            firstItem.m_source = wxString::Format(wxT("%ld,%s"), id, bookmarkValue.c_str());

                            actuallyChanged = true;
                        }
                    }
                    done = true;
                }

                break;
            }

            if (!RichTextUtilities::EffectivelyEmpty(para))
                hasContentCount += 1;

            it2.NextParagraph();
            paraCount ++;
        }
    }

    return count;
}

// Add TOC items for this document from the nav map
int wxRichTextTableOfContentsProcessor::AddTOCItemsToContentsBuffer(const wxRichTextLinkStyles& linkStyles, wxTOCInfo& info, const ebNavMap& navMap, wxRichTextBuffer& tocBuffer, long tableOfContentsDocId)
{
    wxASSERT(tocBuffer.GetStyleSheet() != NULL);
    wxString urlStyle;
    if (!info.m_tocURLStyle.IsEmpty() && info.m_tocURLStyle != wxT("(none)") && (tocBuffer.GetStyleSheet() && tocBuffer.GetStyleSheet()->FindCharacterStyle(info.m_tocURLStyle)))
        urlStyle = info.m_tocURLStyle;

    wxString listStyle;
    if (!info.m_listStyle.IsEmpty() && info.m_listStyle != wxT("(none)") && (tocBuffer.GetStyleSheet() && tocBuffer.GetStyleSheet()->FindListStyle(info.m_listStyle)))
    {
        listStyle = info.m_listStyle;
    }

    int count = 0;

    int lastDepth = -1;
    wxRichTextParagraph* lastPara = NULL;

    size_t i;
    for (i = 0; i < navMap.GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = navMap.GetItems()[i];
        if (item.m_showInTOC)
        {
            int depth = item.m_level - 1;
            
            long docId = 0;
            wxString anchor;
            if (!item.m_source.IsEmpty() && item.m_source.Find(wxT("#")) == wxNOT_FOUND)
                wxTOCInfo::ParseId(item.m_source, docId, anchor);
            
            // Don't output a link to this very page, that would be silly
            if ((docId != tableOfContentsDocId) && (depth != -1) && (depth < info.GetMaxLevels()) && (depth < (int) info.GetLevels().GetCount()))
            {
                wxString tocHeadingStyle = info.GetLevels()[depth].m_styleName;
                bool linkEnabled = info.GetLevels()[depth].m_linkEnabled;

                // Deal with multiple toc item styles specified
                wxArrayString headingStyles = DataUtilities::StringToArray(tocHeadingStyle, wxT("|,"));
                if (headingStyles.GetCount() > 1)
                {
                    // Default, in case we don't find the actual style
                    tocHeadingStyle = headingStyles[0];

                    // Do we have a record of which style pattern matched for this heading?
                    // If so, we can find the actual TOC item style that we want to use, if several are specified,
                    // so we can have different styles at the same level in the TOC page.
                    if (!item.m_matchedStyle.IsEmpty() && depth < (int) info.GetLevels().GetCount())
                    {
                        wxArrayString matchStyles = DataUtilities::StringToArray(info.GetLevels()[depth].m_matchStyle, wxT("|,"));
                        int idx = matchStyles.Index(item.m_matchedStyle);
                        if (idx != -1 && idx < (int) headingStyles.GetCount())
                            tocHeadingStyle = headingStyles[idx];
                    }
                }
                
                // Output heading to TOC

                wxRichTextPlainText* textObj = new wxRichTextPlainText(item.m_title);
                
                wxRichTextAttr childAttr;
                if (!item.m_source.IsEmpty() && linkEnabled)
                {
                    if (!urlStyle.IsEmpty())
                        childAttr.SetCharacterStyleName(urlStyle);

                    wxRichTextURLParser parser;
                    if (item.m_source.Find(wxT("#")) != wxNOT_FOUND)
                        // Set the raw string
                        parser.SetURL(item.m_source);
                    else
                        // Assume is a document id to be processed later
                        parser.SetURL(wxString(wxT("doc:")) + item.m_source);

                    if (!urlStyle.IsEmpty())
                        parser.SetCharacterStyle(urlStyle);

                    if (!linkStyles.GetDefaultStyleTableOfContents().IsEmpty())
                        parser.SetLinkStyle(linkStyles.GetDefaultStyleTableOfContents());

                    childAttr.SetURL(parser.CreateContainerURL());
                }

                textObj->GetAttributes() = childAttr;
                                
                wxRichTextAttr attr;
                attr.SetParagraphStyleName(tocHeadingStyle);
                if (tocBuffer.GetStyleSheet())
                {
                    wxRichTextParagraphStyleDefinition* def = tocBuffer.GetStyleSheet()->FindParagraphStyle(tocHeadingStyle);
                    if (def)
                        attr = def->GetStyleMergedWithBase(tocBuffer.GetStyleSheet());
                }
                
                wxRichTextParagraph* thisPara = NULL;

                if (info.GetLevels()[depth].m_groupHeadings && (lastDepth == depth) && lastPara)
                {
                    lastPara->AppendChild(new wxRichTextPlainText(info.GetLevels()[depth].m_groupHeadingSeparator));
                    thisPara = lastPara;
                }
                else
                {
                    wxRichTextParagraph* newPara = new wxRichTextParagraph;
                    tocBuffer.AppendChild(newPara);
                    newPara->GetAttributes() = attr;
                    thisPara = newPara;

                    if (!listStyle.IsEmpty())
                    {
                        newPara->GetAttributes().SetOutlineLevel(depth);
                        newPara->GetAttributes().SetListStyleName(listStyle);
                    }
                }

                thisPara->AppendChild(textObj);
                
                lastPara = thisPara;                
                lastDepth = depth;
                
                count ++;
            }
        }
    }
    
    return count;
}

// Add TOC heading
bool wxRichTextTableOfContentsProcessor::AddTOCHeading(wxTOCInfo& info, wxRichTextBuffer& tocBuffer)
{
    return AddHeading(info.GetTocTitle(), info.GetTocTitleStyle(), wxT("bookmark:tableofcontents"), tocBuffer);
}

