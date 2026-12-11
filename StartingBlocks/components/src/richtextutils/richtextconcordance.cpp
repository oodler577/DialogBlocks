/////////////////////////////////////////////////////////////////////////////
// Name:        richtextconcordance.cpp
// Purpose:     Index of bookmarks, fields and outline level information for
///             updating the document.
// Author:      Julian Smart
// Modified by:
// Created:     2015-03-2=08
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/richtext/richtextbuffer.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextconcordance.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextproperties.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"
#include "datautils/stringtable.h"

// wxRichTextConcordanceItem

wxRichTextConcordanceItem::~wxRichTextConcordanceItem()
{
    if (m_outline)
        delete m_outline;
}

void wxRichTextConcordanceItem::Copy(const wxRichTextConcordanceItem& item)
{
    if (item.m_outline)
        SetOutline(* (item.m_outline), item.m_level);
    m_object = item.m_object;
    m_id = item.m_id;
    m_address = item.m_id;
    m_type = item.m_type;
    m_documentId = item.m_documentId;
    m_lineNumber = item.m_lineNumber;
    m_isBufferObject = item.m_isBufferObject;
    m_context = item.m_context;
    m_isReference = item.m_isReference;
}
 
void wxRichTextConcordanceItem::Init()
{
    m_outline = NULL;
    m_object = NULL;
    m_type = Unknown;
    m_documentId = -1;
    m_lineNumber = -1;
    m_isBufferObject = false;
    m_isReference = false;
    m_level = 0;
}
 
void wxRichTextConcordanceItem::SetOutline(const wxArrayInt& outline, int level)
{
    if (!m_outline)
        m_outline = new wxArrayInt();
    (*m_outline) = outline;
    m_level = level;
}

// wxRichTextConcordance

wxRichTextConcordance::~wxRichTextConcordance()
{
    Clear();
}

void wxRichTextConcordance::Copy(const wxRichTextConcordance& info)
{
    Clear();
    size_t i;
    for (i = 0; i < info.m_items.GetCount(); i++)
    {
        m_items.Add(new wxRichTextConcordanceItem(* m_items[i]));
    }
    m_updatePhase = info.m_updatePhase;

    m_usedParagraphStyles = info.m_usedParagraphStyles;
    m_usedCharacterStyles = info.m_usedCharacterStyles;
    m_usedListStyles = info.m_usedListStyles;
    m_usedBoxStyles = info.m_usedBoxStyles;
}

void wxRichTextConcordance::Init()
{
    m_updatePhase = 0;
    m_stringTable = NULL;
}

void wxRichTextConcordance::Clear()
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        delete m_items[i];
        m_items[i] = NULL;
    }
    m_items.Clear();
    m_idHashMap.clear();
    m_documentIds.clear();
    m_updatePhase = 0;
    m_stringTable = NULL;

    m_usedParagraphStyles.clear();
    m_usedCharacterStyles.clear();
    m_usedListStyles.clear();
    m_usedBoxStyles.clear();
    m_usedFonts.clear();
}

void wxRichTextConcordance::AnalyzeBuffer(wxRichTextBuffer& buffer, long documentId, int bufferIdx, const wxRichTextOutlineStyle& outlineStyle, wxArrayInt& levels, int findWhat)
{
    AnalyzeBuffer(buffer, NULL, documentId, bufferIdx, outlineStyle, levels, false, 0, findWhat);
}

void wxRichTextConcordance::AnalyzeBuffer(wxRichTextBuffer& buffer, wxRichTextObject* topLevelObj, long documentId, int bufferIdx, const wxRichTextOutlineStyle& outlineStyle, wxArrayInt& levels,
    bool inBufferObject, int lineNumber, int findWhat)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    wxRichTextParagraph* lastPara = NULL;
    wxString lastBookmark;
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);

        // Keep track of the current chapter/section so we can use it if necessary.
        // Don't fill levels from the calling function if outline is not enabled.
        if (Finding(findWhat, FindHeadings) && para && para != lastPara && levels.GetCount() > 0)
        {
            int level = outlineStyle.FindLevelForStyle(para->GetAttributes().GetParagraphStyleName());
            if (level != -1)
            {
                levels[level] ++;

                int j;
                for (j = level+1; j < (int) levels.GetCount(); j++)
                    levels[j] = 0;

                wxRichTextConcordanceItem* item = new wxRichTextConcordanceItem;
                item->m_type = wxRichTextConcordanceItem::Outline;
                item->m_object = inBufferObject ? topLevelObj : para;
                item->m_documentId = documentId;
                item->m_lineNumber = inBufferObject ? lineNumber : RichTextUtilities::GetLineNumber(buffer, obj);
                item->m_context = RichTextUtilities::GetTextForParagraph(para);
                item->SetOutline(levels, level);

                item->m_id = RichTextUtilities::FindBookmark(para, item->m_isReference);

                // Create a unique address that can identify the object without needing a pointer address,
                // assuming the content doesn't change.
                item->m_address = RichTextUtilities::CreateOverallAddress(para, * para->GetBuffer(), topLevelObj, documentId, bufferIdx);

                Add(item);
            }

            lastPara = para;
        }
        
        if (Finding(findWhat, FindFields) && obj->GetProperties().HasProperty(wxT("Field-Name")))
        {
            wxRichTextConcordanceItem* item = new wxRichTextConcordanceItem;
            if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("sequence"))
            {
                item->m_sequenceType = obj->GetProperties().GetPropertyString(wxT("Field-Category"));
                item->m_type = wxRichTextConcordanceItem::Sequence;
                if (para)
                    item->m_context = RichTextUtilities::GetTextForParagraph(para);
            }
            else
            {
                item->m_type = wxRichTextConcordanceItem::Field;
                item->m_context = obj->GetProperties().GetPropertyString(wxT("Field-Value"));
            }

            item->m_object = inBufferObject ? topLevelObj : obj;
            item->m_documentId = documentId;
            item->m_lineNumber = inBufferObject ? lineNumber : RichTextUtilities::GetLineNumber(buffer, obj);
            item->m_id = obj->GetProperties().GetPropertyString(wxT("Field-Name"));

            // Create a unique address that can identify the object without needing a pointer address,
            // assuming the content doesn't change.
            item->m_address = RichTextUtilities::CreateOverallAddress(obj, * obj->GetBuffer(), topLevelObj, documentId, bufferIdx);

            Add(item);
        }
        else if (Finding(findWhat, FindBookmarks))
        {
            wxString bookmark = obj->GetProperties().GetPropertyString(wxT("Id"));
            if (bookmark.IsEmpty())
            {
                wxString url = wxRichTextSpecialObject::GetActualURL(obj);
                if (!url.IsEmpty())
                {
                    wxRichTextURLParser urlObj(url);
                    if (urlObj.HasBookmark())
                    {
                        bookmark = urlObj.GetBookmark();
                    }
                }
            }

            // Reduce the chance of using repeated bookmarks separated by formatting
            if (!bookmark.IsEmpty() && bookmark != lastBookmark)
            {
                wxString name = obj->GetProperties().GetPropertyString(wxT("object-name"));
                wxRichTextConcordanceItem* item = new wxRichTextConcordanceItem;
                if (name == wxT("ref"))
                    item->m_type = wxRichTextConcordanceItem::Reference;
                else
                    item->m_type = wxRichTextConcordanceItem::Bookmark;
                item->m_object = inBufferObject ? topLevelObj : obj;
                item->m_documentId = documentId;
                item->m_lineNumber = inBufferObject ? lineNumber : RichTextUtilities::GetLineNumber(buffer, obj);
                item->m_id = bookmark;

                // Create a unique address that can identify the object without needing a pointer address,
                // assuming the content doesn't change.
                item->m_address = RichTextUtilities::CreateOverallAddress(obj, * obj->GetBuffer(), topLevelObj, documentId, bufferIdx);

                Add(item);

                lastBookmark = bookmark;
            }
        }

        if (Finding(findWhat, FindCharacterStyles) && obj->GetAttributes().HasCharacterStyleName() &&
            !obj->GetAttributes().GetCharacterStyleName().IsEmpty())
        {
            wxString name(obj->GetAttributes().GetCharacterStyleName());
            if (wxAutomaticStylesHelper::IsAutomaticStyle(name))
            {
                name = name.BeforeFirst(wxT('+'));
                name.Trim(true);
            }
            AddCharacterStyle(name);
        }

#ifdef wxHAVE_RICHTEXT2
        if (Finding(findWhat, FindBoxStyles) && obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName() &&
            !obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName().IsEmpty())
        {
            wxString name(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
            if (wxAutomaticStylesHelper::IsAutomaticStyle(name))
            {
                name = name.BeforeFirst(wxT('+'));
                name.Trim(true);
            }
            AddBoxStyle(name);
        }
#endif

        if (Finding(findWhat, FindFontNames))
        {
            if (obj && obj->GetAttributes().HasFontFaceName())
                AddFontName(obj->GetAttributes().GetFontFaceName());
            if (para && para->GetAttributes().HasFontFaceName())
                AddFontName(para->GetAttributes().GetFontFaceName());
        }

        // Recurse into buffer object
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            AnalyzeBuffer(objBuffer, topLevelObj ? topLevelObj : obj, documentId, bufferIdx, outlineStyle, levels, true, lineNumber, findWhat);
        }

        it.NextObject();

        //position ++;
    }

    if (Finding(findWhat, FindParagraphStyles) || Finding(findWhat, FindListStyles))
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();

            if (Finding(findWhat, FindParagraphStyles) && para->GetAttributes().HasParagraphStyleName() &&
                !para->GetAttributes().GetParagraphStyleName().IsEmpty())
            {
                wxString name(para->GetAttributes().GetParagraphStyleName());
                if (wxAutomaticStylesHelper::IsAutomaticStyle(name))
                {
                    name = name.BeforeFirst(wxT('+'));
                    name.Trim(true);
                }
                AddParagraphStyle(name);
            }

            if (Finding(findWhat, FindListStyles) && para->GetAttributes().HasListStyleName() &&
                !para->GetAttributes().GetListStyleName().IsEmpty())
            {
                wxString name(para->GetAttributes().GetListStyleName());
                if (wxAutomaticStylesHelper::IsAutomaticStyle(name))
                {
                    name = name.BeforeFirst(wxT('+'));
                    name.Trim(true);
                }
                AddListStyle(name);
            }

            it.NextParagraph();
        }
    }
}

// Finishes off analysis for project. Currently, this involves ensuring that
// all styles that are base styles for other used styles are included.
bool wxRichTextConcordance::Finish(const wxRichTextFastStyleSheet& fastSheet, int findWhat)
{
    if (Finding(findWhat, FindParagraphStyles))
    {
        wxArrayString usedParagraphStyles = GetUsedParagraphStyleNames();
        size_t count = usedParagraphStyles.GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wxArrayString seen; // to avoid accidental looping
            wxRichTextParagraphStyleDefinition* def = fastSheet.FindParagraphStyle(usedParagraphStyles[i]);
            wxString name = def ? def->GetBaseStyle() : wxString();
            seen.Add(usedParagraphStyles[i]);
            while (!name.IsEmpty())
            {
                if (seen.Index(name) != wxNOT_FOUND)
                    break;
                seen.Add(name);
                AddParagraphStyle(name);

                wxRichTextParagraphStyleDefinition* baseDef = fastSheet.FindParagraphStyle(name);
                if (baseDef)
                    name = baseDef->GetBaseStyle();
                else
                    break;
            }
        }
    }

    if (Finding(findWhat, FindListStyles))
    {
        wxArrayString usedListStyles = GetUsedListStyleNames();
        size_t count = usedListStyles.GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wxArrayString seen; // to avoid accidental looping
            wxRichTextListStyleDefinition* def = fastSheet.FindListStyle(usedListStyles[i]);
            wxString name = def ? def->GetBaseStyle() : wxString();
            seen.Add(usedListStyles[i]);
            while (!name.IsEmpty())
            {
                if (seen.Index(name) != wxNOT_FOUND)
                    break;
                seen.Add(name);
                AddListStyle(name);

                wxRichTextListStyleDefinition* baseDef = fastSheet.FindListStyle(name);
                if (baseDef)
                    name = baseDef->GetBaseStyle();
                else
                    break;
            }
        }
    }

    if (Finding(findWhat, FindCharacterStyles))
    {
        wxArrayString usedCharacterStyles = GetUsedCharacterStyleNames();
        size_t count = usedCharacterStyles.GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wxArrayString seen; // to avoid accidental looping
            wxRichTextCharacterStyleDefinition* def = fastSheet.FindCharacterStyle(usedCharacterStyles[i]);
            wxString name = def ? def->GetBaseStyle() : wxString();
            seen.Add(usedCharacterStyles[i]);
            while (!name.IsEmpty())
            {
                if (seen.Index(name) != wxNOT_FOUND)
                    break;
                seen.Add(name);
                AddCharacterStyle(name);

                wxRichTextCharacterStyleDefinition* baseDef = fastSheet.FindCharacterStyle(name);
                if (baseDef)
                    name = baseDef->GetBaseStyle();
                else
                    break;
            }
        }
    }

#ifdef wxHAVE_RICHTEXT2
    if (Finding(findWhat, FindBoxStyles))
    {
        wxArrayString usedBoxStyles = GetUsedBoxStyleNames();
        size_t count = usedBoxStyles.GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wxArrayString seen; // to avoid accidental looping
            wxRichTextBoxStyleDefinition* def = fastSheet.FindBoxStyle(usedBoxStyles[i]);
            wxString name = def ? def->GetBaseStyle() : wxString();
            seen.Add(usedBoxStyles[i]);
            while (!name.IsEmpty())
            {
                if (seen.Index(name) != wxNOT_FOUND)
                    break;
                seen.Add(name);
                AddBoxStyle(name);

                wxRichTextBoxStyleDefinition* baseDef = fastSheet.FindBoxStyle(name);
                if (baseDef)
                    name = baseDef->GetBaseStyle();
                else
                    break;
            }
        }
    }
#endif

    return true;
}

// Get the id/bookmark from the object, if any
wxString wxRichTextConcordance::GetBookmark(wxRichTextObject* obj)
{
    wxString id;
    if (obj->GetProperties().HasProperty(wxT("Field-Name")))
        id = obj->GetProperties().GetPropertyString(wxT("Field-Name"));
    else
    {
        id = obj->GetProperties().GetPropertyString(wxT("Id"));
        if (id.IsEmpty())
        {
            wxString url = wxRichTextSpecialObject::GetActualURL(obj);
            if (!url.IsEmpty())
            {
                wxRichTextURLParser urlObj(url);
                if (urlObj.HasBookmark())
                {
                    id = urlObj.GetBookmark();
                }
            }
        }
    }
    return id;
}

void wxRichTextConcordance::CreateHashMap()
{
    m_idHashMap.clear();
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        AddItemToHashMap(i);
    }
}

/// Add an item to the hashmap
void wxRichTextConcordance::AddItemToHashMap(int idx)
{
    wxRichTextConcordanceItem* item = m_items[idx];
    if (!item->m_id.IsEmpty())
    {
        wxString str1 = item->m_id;
        wxString str2 = wxString::Format(wxT("%ld"), item->m_documentId) + wxT("|") + item->m_id;
        wxString str3 = wxString::Format(wxT("%ld"), item->m_documentId) + wxT("|") + item->m_id + wxString::Format(wxT("/%d"), item->m_type);
        wxString str4 = item->m_id + wxString::Format(wxT("/%d"), item->m_type);

        // Just the id
        wxRichTextConcordanceHashMap::const_iterator it1 = m_idHashMap.find(str1);
        if (it1 == m_idHashMap.end())
            m_idHashMap[str1] = (int) idx;

        // Id and document id
        wxRichTextConcordanceHashMap::const_iterator it2 = m_idHashMap.find(str2);
        if (it2 == m_idHashMap.end())
            m_idHashMap[str2] = (int) idx;

        // Id, document id and type
        wxRichTextConcordanceHashMap::const_iterator it3 = m_idHashMap.find(str3);
        if (it3 == m_idHashMap.end())
            m_idHashMap[str3] = (int) idx;

        // Id and type
        wxRichTextConcordanceHashMap::const_iterator it4 = m_idHashMap.find(str4);
        if (it4 == m_idHashMap.end())
            m_idHashMap[str4] = (int) idx;
    }
}

// Finds the item for the given bookmark and optional document id
int wxRichTextConcordance::FindItem(const wxString& bookmark, long documentId, int itemType) const
{
    if (documentId != -1)
    {
        if (itemType != -1)
        {
            wxString str = wxString::Format(wxT("%ld"), documentId) + wxT("|") + bookmark + wxString::Format(wxT("/%d"), itemType);
            wxRichTextConcordanceHashMap::const_iterator it = m_idHashMap.find(str);
            if (it != m_idHashMap.end())
            {
                return it->second;
            }
        }

        wxString str = wxString::Format(wxT("%ld"), documentId) + wxT("|") + bookmark;
        wxRichTextConcordanceHashMap::const_iterator it = m_idHashMap.find(str);
        if (it != m_idHashMap.end())
        {
            return it->second;
        }
    }

    if (itemType != -1)
    {
        wxString str = bookmark + wxString::Format(wxT("/%d"), itemType);
        wxRichTextConcordanceHashMap::const_iterator it = m_idHashMap.find(str);
        if (it != m_idHashMap.end())
        {
            return it->second;
        }
    }

    wxRichTextConcordanceHashMap::const_iterator it = m_idHashMap.find(bookmark);
    if (it != m_idHashMap.end())
    {
        return it->second;
    }
    return -1;
}

// Finds the item by object
int wxRichTextConcordance::FindItem(wxRichTextObject* obj) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        wxRichTextConcordanceItem* item = m_items[i];
        if (item->m_object == obj)
            return (int) i;
    }
    return -1;
}

// Finds the item by unique address
int wxRichTextConcordance::FindItemByAddress(const wxString& address) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        wxRichTextConcordanceItem* item = m_items[i];
        if (item->m_address == address)
            return (int) i;
    }
    return -1;
}

// Returns < 0 if id1 comes before id2, > 0 if id1 comes after id2 and
// zero if they are the same.
int wxRichTextConcordance::CmpDocuments(int id1, int id2) const
{
    int idx1 = m_documentIds.Index(id1);
    int idx2 = m_documentIds.Index(id2);
    return idx1 - idx2;
}

// Returns a list of the strings in the given hash map
wxArrayString wxRichTextConcordance::GetUsedStyleNames(const wxRichTextConcordanceHashMap& map) const
{
    wxArrayString arr;
    wxRichTextConcordanceHashMap::const_iterator it;
    for (it = map.begin(); it != map.end(); ++it)
    {
        arr.Add(it->first);
    }
    return arr;
}

// Is this style found?
bool wxRichTextConcordance::HasStyle(const wxRichTextConcordanceHashMap& map, const wxString& style) const
{
    wxRichTextConcordanceHashMap::const_iterator it = map.find(style);
    return (it != map.end());
}

// Get the style count
int wxRichTextConcordance::GetStyleCount(const wxRichTextConcordanceHashMap& map, const wxString& style) const
{
    wxRichTextConcordanceHashMap::const_iterator it = map.find(style);
    if (it == map.end())
        return 0;
    else
        return it->second;
}

// Add the style
void wxRichTextConcordance::AddStyle(wxRichTextConcordanceHashMap& map, const wxString& style)
{
    wxRichTextConcordanceHashMap::iterator it = map.find(style);
    if (it == map.end())
        map[style] = 1;
    else
        it->second ++;
}

#endif
    // wxHAVE_RICHTEXT2

