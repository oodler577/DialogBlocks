/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfinddialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/04/2013 11:16:33
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#if wxHAVE_RICHTEXT2

#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsymboldlg.h"
#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "richtextutils/richtextadvancedfinddialog.h"
#include "richtextutils/richtextadvancedfindpresetdialog.h"
#include "richtextutils/richtextadvancedfindpresetmanagerdialog.h"
#include "richtextutils/richtextstyleselectiondialog.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextdocument.h"
#include "richtextutils/richtextformatdlgex.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextdropcapspage.h"
#endif

////@begin XPM images
////@end XPM images

void wxRichTextAdvancedFindData::Init()
{
    m_flags = 0;
    m_advancedFlags = 0;
    m_objectFlags = 0;
    m_matchCase = false;
    m_autoFindNext = true;
    m_matchWholeWord = false;
    m_matchRegEx = false;
    // It's faster to match accents (we don't have to strip them) so have this
    // as the default.
    m_matchAccents = true;
    m_promptToSearchInNextDocument = true;
    m_takeFindTextFromSelection = true;
    m_replaceBuffer = NULL;
    m_replaceBufferStyleSheet = NULL;
}

wxRichTextAdvancedFindData::~wxRichTextAdvancedFindData()
{
    delete m_replaceBuffer;
    delete m_replaceBufferStyleSheet;
}

// Resets the search parameters, but not search history
void wxRichTextAdvancedFindData::ResetSearch()
{
    m_searchText = wxEmptyString;
    m_replaceText = wxEmptyString;

    m_processedSearchText = wxEmptyString;
    m_processedReplaceText = wxEmptyString;

    m_searchCharacterStyle = wxEmptyString;
    m_searchParagraphStyle = wxEmptyString;

    m_searchListStyle = wxEmptyString;
    m_searchBoxStyle = wxEmptyString;

    m_replaceCharacterStyle = wxEmptyString;
    m_replaceParagraphStyle = wxEmptyString;

    m_replaceListStyle = wxEmptyString;
    m_replaceBoxStyle = wxEmptyString;

    m_searchCharacterAttr = wxRichTextAttr();
    m_searchParagraphAttr = wxRichTextAttr();
    m_replaceCharacterAttr = wxRichTextAttr();
    m_replaceParagraphAttr = wxRichTextAttr();
    m_removeCharacterAttr = wxRichTextAttr();
    m_removeParagraphAttr = wxRichTextAttr();

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    m_searchParagraphAdvancedAttr = wxRichTextAdvancedAttr();
    m_replaceParagraphAdvancedAttr = wxRichTextAdvancedAttr();
    m_removeParagraphAdvancedAttr = wxRichTextAdvancedAttr();
#endif

    m_matchCase = false;
    m_matchWholeWord = false;
    m_matchRegEx = false;
    m_matchAccents = true;
    m_autoFindNext = true;
    
#if wxHAVE_RICHTEXT2
    m_searchProperties.Clear();
#endif

    if (m_replaceBuffer)
    {
        m_replaceBuffer->SetStyleSheet(NULL);
        delete m_replaceBuffer;
        m_replaceBuffer = NULL;
    }

    if (m_replaceBufferStyleSheet)
    {
        delete m_replaceBufferStyleSheet;
        m_replaceBufferStyleSheet = NULL;
    }

    m_flags = 0;
    m_advancedFlags = 0;
    m_objectFlags = 0;
}

void wxRichTextAdvancedFindData::Copy(const wxRichTextAdvancedFindData& data)
{
    m_searchHistory = data.m_searchHistory;
    m_replaceHistory = data.m_replaceHistory;

    CopyNoHistory(data);
}

void wxRichTextAdvancedFindData::CopyNoHistory(const wxRichTextAdvancedFindData& data)
{
    m_searchText = data.m_searchText;
    m_replaceText = data.m_replaceText;

    m_processedSearchText = data.m_processedSearchText;
    m_processedReplaceText = data.m_processedReplaceText;

    m_searchCharacterStyle = data.m_searchCharacterStyle;
    m_searchParagraphStyle = data.m_searchParagraphStyle;
    m_replaceCharacterStyle = data.m_replaceCharacterStyle;
    m_replaceParagraphStyle = data.m_replaceParagraphStyle;

    m_searchListStyle = data.m_searchListStyle;
    m_searchBoxStyle = data.m_searchBoxStyle;
    m_replaceListStyle = data.m_replaceListStyle;
    m_replaceBoxStyle = data.m_replaceBoxStyle;

    m_searchCharacterAttr = data.m_searchCharacterAttr;
    m_searchParagraphAttr = data.m_searchParagraphAttr;
    m_replaceCharacterAttr = data.m_replaceCharacterAttr;
    m_replaceParagraphAttr = data.m_replaceParagraphAttr;
    m_removeCharacterAttr = data.m_removeCharacterAttr;
    m_removeParagraphAttr = data.m_removeParagraphAttr;

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    m_searchParagraphAdvancedAttr = data.m_searchParagraphAdvancedAttr;
    m_replaceParagraphAdvancedAttr = data.m_replaceParagraphAdvancedAttr;
    m_removeParagraphAdvancedAttr = data.m_removeParagraphAdvancedAttr;
#endif

    m_matchCase = data.m_matchCase;
    m_autoFindNext = data.m_autoFindNext;
    m_matchWholeWord = data.m_matchWholeWord;
    m_matchRegEx = data.m_matchRegEx;
    m_matchAccents = data.m_matchAccents;
    m_promptToSearchInNextDocument = data.m_promptToSearchInNextDocument;
    m_takeFindTextFromSelection = data.m_takeFindTextFromSelection;
    
    m_flags = data.m_flags;
    m_advancedFlags = data.m_advancedFlags;
    m_objectFlags = data.m_objectFlags;

#if wxHAVE_RICHTEXT2
    m_searchProperties = data.m_searchProperties;
#endif

#if 0
    m_documentsToIncludeTags = data.m_documentsToIncludeTags;
    m_documentsToExcludeTags = data.m_documentsToExcludeTags;
#endif

    if (data.m_replaceBufferStyleSheet)
    {
        if (!m_replaceBufferStyleSheet)
            m_replaceBufferStyleSheet = new wxRichTextStyleSheet;
        (*m_replaceBufferStyleSheet) = *(data.m_replaceBufferStyleSheet);
    }
    else
    {
        if (m_replaceBuffer)
            m_replaceBuffer->SetStyleSheet(NULL);
        if (m_replaceBufferStyleSheet)
        {
            delete m_replaceBufferStyleSheet;
            m_replaceBufferStyleSheet = NULL;
        }
    }

    if (data.m_replaceBuffer)
    {
        if (!m_replaceBuffer)
            m_replaceBuffer = new wxRichTextBuffer;
        m_replaceBuffer->wxRichTextParagraphLayoutBox::Copy(* data.m_replaceBuffer);
        m_replaceBuffer->SetStyleSheet(m_replaceBufferStyleSheet);
    }
    else
    {
        delete m_replaceBuffer;
        m_replaceBuffer = NULL;
    }

    if (m_matchRegEx && !m_processedSearchText.IsEmpty())
    {
#if 0
        int flags = wxRE_EXTENDED;
#else
        int flags = wxRE_ADVANCED;
#endif
        if (!m_matchCase)
            flags |= wxRE_ICASE;
        if (!m_regex.Compile(m_processedSearchText, flags))
        {
        }
    }
}

bool wxRichTextAdvancedFindData::operator==(const wxRichTextAdvancedFindData& data) const
{
    return
        m_flags == data.m_flags &&
        m_advancedFlags == data.m_advancedFlags &&
        m_objectFlags == data.m_objectFlags &&

       (m_searchText == data.m_searchText &&
        m_replaceText == data.m_replaceText &&

        m_searchCharacterStyle == data.m_searchCharacterStyle &&
        m_searchParagraphStyle == data.m_searchParagraphStyle &&
        m_replaceCharacterStyle == data.m_replaceCharacterStyle &&
        m_replaceParagraphStyle == data.m_replaceParagraphStyle &&

        m_searchListStyle == data.m_searchListStyle &&
        m_searchBoxStyle == data.m_searchBoxStyle &&
        m_replaceListStyle == data.m_replaceListStyle &&
        m_replaceBoxStyle == data.m_replaceBoxStyle &&

        m_searchCharacterAttr == data.m_searchCharacterAttr &&
        m_searchParagraphAttr == data.m_searchParagraphAttr &&
        m_replaceCharacterAttr == data.m_replaceCharacterAttr &&
        m_replaceParagraphAttr == data.m_replaceParagraphAttr &&
        m_removeCharacterAttr == data.m_removeCharacterAttr &&
        m_removeParagraphAttr == data.m_removeParagraphAttr &&

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        m_searchParagraphAdvancedAttr == data.m_searchParagraphAdvancedAttr &&
        m_replaceParagraphAdvancedAttr == data.m_replaceParagraphAdvancedAttr &&
        m_removeParagraphAdvancedAttr == data.m_removeParagraphAdvancedAttr &&
#endif

        m_matchCase == data.m_matchCase &&
        m_autoFindNext == data.m_autoFindNext &&
        m_matchWholeWord == data.m_matchWholeWord &&
        m_matchRegEx == data.m_matchRegEx &&
        m_matchAccents == data.m_matchAccents &&
        m_promptToSearchInNextDocument == data.m_promptToSearchInNextDocument &&
        m_takeFindTextFromSelection == data.m_takeFindTextFromSelection &&
    
#if wxHAVE_RICHTEXT2
        m_searchProperties == data.m_searchProperties &&
#endif
#if 0
        m_documentsToIncludeTags == data.m_documentsToIncludeTags &&
        m_documentsToExcludeTags == data.m_documentsToExcludeTags &&
#endif

        ((!m_replaceBuffer && !data.m_replaceBuffer) ||
          (m_replaceBuffer && data.m_replaceBuffer && RichTextUtilities::BufferEq(m_replaceBuffer, data.m_replaceBuffer))) &&

        ((!m_replaceBufferStyleSheet && !data.m_replaceBufferStyleSheet) ||
        (m_replaceBufferStyleSheet && data.m_replaceBufferStyleSheet && RichTextUtilities::StyleSheetEq(m_replaceBufferStyleSheet, data.m_replaceBufferStyleSheet)))

        // Don't include histories
#if 0
        m_searchHistory == data.m_searchHistory &&
        m_replaceHistory == data.m_replaceHistory
#endif
        );
}

bool wxRichTextAdvancedFindData::FindingText() const
{
    return HasFlag(wxRichTextFindReplace_SearchText);
}

bool wxRichTextAdvancedFindData::FindingSpecial() const
{
    return (0 != (m_flags & wxRichTextFindReplace_SearchMask & ~wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText));
}

bool wxRichTextAdvancedFindData::FindingStyle() const
{
    return HasFlag(wxRichTextFindReplace_SearchParagraphStyle|wxRichTextFindReplace_SearchCharacterStyle|
        wxRichTextFindReplace_SearchListStyle|wxRichTextFindReplace_SearchBoxStyle);
}

bool wxRichTextAdvancedFindData::FindingAttributes() const
{
    return HasFlag(wxRichTextFindReplace_SearchCharacterAttributes|wxRichTextFindReplace_SearchParagraphAttributes|
        wxRichTextFindReplace_SearchCharacterAttributesPresent|wxRichTextFindReplace_SearchParagraphAttributesPresent);
}

// Are we finding something that needs object-by-object testing, such
// as character style, bookmark, etc.?
bool wxRichTextAdvancedFindData::FindingObjectCriteria() const
{
    return HasFlag(wxRichTextFindReplace_SearchCharacterStyle|wxRichTextFindReplace_SearchLineBreak|
        wxRichTextFindReplace_SearchBookmark|wxRichTextFindReplace_SearchURL|
        wxRichTextFindReplace_SearchObjects|
        wxRichTextFindReplace_SearchCharacterAttributes|
        wxRichTextFindReplace_SearchCharacterAttributesPresent|
        wxRichTextFindReplace_SearchBoxStyle);
}

// Are we finding anything at all?
bool wxRichTextAdvancedFindData::FindingAnything() const
{
    return ((m_flags & wxRichTextFindReplace_SearchMask) != 0);
}

// Are we replacing anything at all?
bool wxRichTextAdvancedFindData::ReplacingAnything() const
{
    return ((m_flags & wxRichTextFindReplace_ReplaceMask) != 0) || ((m_advancedFlags & wxRichTextFindReplace_AdvancedReplaceMask) != 0);;
}

bool wxRichTextAdvancedFindData::ReplacingText() const
{
    return HasFlag(wxRichTextFindReplace_ReplaceText);
}

bool wxRichTextAdvancedFindData::ReplacingSpecial() const
{
    return (0 != (m_flags & wxRichTextFindReplace_ReplaceMask & ~wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceText)) ||
           (0 != (m_advancedFlags & wxRichTextFindReplace_AdvancedReplaceMask));
}

// Returns a list of selected options that we can display
wxString wxRichTextAdvancedFindData::GetOptionDescription(bool replace) const
{
    wxArrayString arr;
    
    wxString str;
    if (!replace && HasFlag(wxRichTextFindReplace_SearchParagraphStyle))
    {
        str = _("Paragraph style:");
        str << wxT(" ");
        str << m_searchParagraphStyle;
        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceParagraphStyle))
    {
        str = _("Paragraph style:");
        str << wxT(" ");
        str << m_replaceParagraphStyle;
        arr.Add(str);
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchCharacterStyle))
    {
        str = _("Character style:");
        str << wxT(" ");
        str << m_searchCharacterStyle;
        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceCharacterStyle))
    {
        str = _("Character style:");
        str << wxT(" ");
        str << m_replaceCharacterStyle;
        arr.Add(str);
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchListStyle))
    {
        str = _("List style:");
        str << wxT(" ");
        str << m_searchListStyle;
        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceListStyle))
    {
        str = _("List style:");
        str << wxT(" ");
        str << m_replaceListStyle;
        arr.Add(str);
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchBoxStyle))
    {
        str = _("Box style:");
        str << wxT(" ");
        str << m_searchBoxStyle;
        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceBoxStyle))
    {
        str = _("Box style:");
        str << wxT(" ");
        str << m_replaceBoxStyle;
        arr.Add(str);
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchBookmark))
    {
        wxString str(_("Bookmark"));

#if wxHAVE_RICHTEXT2
        wxString value = m_searchProperties.GetPropertyString(wxT("bookmark-name"));
        if (!value.IsEmpty())
            str << wxT(": ") << value;
#endif                

        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceNoBookmark))
    {
        arr.Add(_("No Bookmark"));
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchURL))
    {
        wxString str(_("URL"));

#if wxHAVE_RICHTEXT2
        wxString value = m_searchProperties.GetPropertyString(wxT("url-name"));
        if (!value.IsEmpty())
            str << wxT(": ") << value;
#endif

        arr.Add(str);
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceNoURL))
    {
        arr.Add(_("No URL"));
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchPageBreak))
    {
        arr.Add(_("Page Break"));
    }
    if (!replace && HasFlag(wxRichTextFindReplace_SearchNoPageBreak))
    {
        arr.Add(_("No Page Break"));
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplacePageBreak))
    {
        arr.Add(_("Page Break"));
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceNoPageBreak))
    {
        arr.Add(_("No Page Break"));
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchLineBreak))
    {
        arr.Add(_("Line Break"));
    }
    if (!replace && HasFlag(wxRichTextFindReplace_SearchNoLineBreak))
    {
        arr.Add(_("No Line Break"));
    }
    if (replace && HasFlag(wxRichTextFindReplace_ReplaceNoLineBreak))
    {
        arr.Add(_("No Line Break"));
    }
    
    if (!replace && HasFlag(wxRichTextFindReplace_SearchObjects))
    {
        if (HasObjectFlag(wxRichTextFindReplace_ObjectImage))
        {
            arr.Add(_("Image"));
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectFootnote))
        {
            wxString str;
            str << _("Footnote");

            wxString value = m_searchProperties.GetPropertyString(wxT("footnote-type-translated"));
            if (!value.IsEmpty())
                str << wxT(": ") << value;
            arr.Add(str);
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectIndexEntry))
        {
            arr.Add(_("Index Entry"));
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectBox))
        {
            arr.Add(_("Box"));
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectTable))
        {
            arr.Add(_("Table"));
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectCondition))
        {
            wxString str(_("Condition"));

#if wxHAVE_RICHTEXT2
            wxString value = m_searchProperties.GetPropertyString(wxT("condition-tag"));
            if (!value.IsEmpty())
                str << wxT(": ") << value;
#endif
            arr.Add(str);                
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectComment))
        {
            wxString str(_("Comment"));

#if wxHAVE_RICHTEXT2
            wxString value = m_searchProperties.GetPropertyString(wxT("comment-tag"));
            if (!value.IsEmpty())
                str << wxT(": ") << value;
#endif
                
            arr.Add(str);
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectMediaObject))
        {
            arr.Add(_("Media object"));
        }

        if (HasObjectFlag(wxRichTextFindReplace_ObjectRule))
        {
            arr.Add(_("Rule"));
        }
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchParagraphAttributes))
    {
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_searchParagraphAttr, m_searchParagraphAdvancedAttr, wxEmptyString);
#else
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_searchParagraphAttr, wxEmptyString);
#endif
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Paragraph:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchCharacterAttributes))
    {
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_searchCharacterAttr, wxEmptyString);
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Character:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchParagraphAttributesPresent))
    {
        wxString name = wxAutomaticStylesHelper::CreateAttributesPresentString(m_searchParagraphAttr);
        name.Replace(wxT("Current + "), wxEmptyString);
        wxString descr = wxString(_("Paragraph Formatting Present"));
        if (!name.IsEmpty())
            descr << wxT(": ") << name;
        arr.Add(descr);
    }

    if (!replace && HasFlag(wxRichTextFindReplace_SearchCharacterAttributesPresent))
    {
        wxString name = wxAutomaticStylesHelper::CreateAttributesPresentString(m_searchCharacterAttr);
        name.Replace(wxT("Current + "), wxEmptyString);
        wxString descr = wxString(_("Character Formatting Present"));
        if (!name.IsEmpty())
            descr << wxT(": ") << name;
        arr.Add(descr);
    }

    if (replace && HasFlag(wxRichTextFindReplace_ReplaceParagraphAttributes))
    {
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_replaceParagraphAttr, m_replaceParagraphAdvancedAttr, wxEmptyString);
#else
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_replaceParagraphAttr, wxEmptyString);
#endif
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Paragraph:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (replace && HasFlag(wxRichTextFindReplace_ReplaceCharacterAttributes))
    {
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_replaceCharacterAttr, wxEmptyString);
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Character:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (replace && HasFlag(wxRichTextFindReplace_RemoveParagraphAttributes))
    {
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_removeParagraphAttr, m_removeParagraphAdvancedAttr, wxEmptyString);
#else
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_removeParagraphAttr, wxEmptyString);
#endif
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Remove Paragraph:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (replace && HasFlag(wxRichTextFindReplace_RemoveCharacterAttributes))
    {
        wxString descr = wxAutomaticStylesHelper::DoCreateAutoStyleName(m_removeCharacterAttr, wxEmptyString);
        descr.Replace(wxT("Current + "), wxEmptyString);
        descr = wxString(_("Remove Character:")) + wxT(" ") + descr;
        arr.Add(descr);
    }

    if (replace && HasAdvancedFlag(wxRichTextFindReplace_ReplaceBuffer) && m_replaceBuffer)
    {
        wxString value = RichTextUtilities::RichTextBufferToPlainTextFlattening(* m_replaceBuffer);
        wxString str(wxRichTextLineBreakChar);
        value.Replace(str, wxT(" "));
        str = (wxChar) 1;
        value.Replace(str, wxEmptyString);
        DataUtilities::StripWhitespace(value);
        if (value.Length() > 30)
        {
            value = value.Left(30);
            value << wxT("...");
        }
        wxString descr(_("Clipboard Contents"));
        if (!value.IsEmpty())
            descr << wxT(": ") << value;

        arr.Add(descr);
    }

    return DataUtilities::ArrayToString(arr, wxT(", "));
}

// Load search/replace history
bool wxRichTextAdvancedFindData::LoadHistory(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (!stream.IsOk())
        return false;

    m_searchHistory.Clear();
    m_replaceHistory.Clear();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name = variant.GetName();
        if (name == wxT("search-count"))
        {
            int count = (int) variant.GetInteger();
            int i;
            for (i = 0; i < count; i++)
            {
                wxString searchString;
                dataStream >> searchString;
                m_searchHistory.Add(searchString);
            }
        }
        else if (name == wxT("replace-count"))
        {
            int count = (int) variant.GetInteger();
            int i;
            for (i = 0; i < count; i++)
            {
                wxString replaceString;
                dataStream >> replaceString;
                m_replaceHistory.Add(replaceString);
            }
        }
        variant.MakeNull();
    }

    return true;
}

// Save search/replace history
bool wxRichTextAdvancedFindData::SaveHistory(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (!stream.IsOk())
        return false;

    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    size_t i;
    helper.Write((long) m_searchHistory.GetCount(), wxT("search-count"));
    for (i = 0; i < m_searchHistory.GetCount(); i++)
    {
        wxString searchString = m_searchHistory[i];
        dataStream << searchString;
    }
    helper.Write((long) m_replaceHistory.GetCount(), wxT("replace-count"));
    for (i = 0; i < m_replaceHistory.GetCount(); i++)
    {
        wxString replaceString = m_replaceHistory[i];
        dataStream << replaceString;
    }

    helper.WriteEnd();

    return true;
}

// Clear search/replace history
bool wxRichTextAdvancedFindData::ClearHistory()
{
    m_searchHistory.Clear();
    m_replaceHistory.Clear();
    return true;
}

// Add to search history
bool wxRichTextAdvancedFindData::AddToSearchHistory(const wxString& term)
{
    if (term.IsEmpty())
        return false;

    if (m_searchHistory.Index(term) == wxNOT_FOUND)
        m_searchHistory.Insert(term, 0);
    else
        return false;

    while (m_searchHistory.GetCount() > wxRICHTEXTADVANCED_MAX_SEARCH_HISTORY)
        m_searchHistory.RemoveAt(m_searchHistory.GetCount()-1);

    // Presence of the same text with different case causes a problem
    // in Windows comboboxes - selection of the wrong text
#ifdef __WXMSW__
    size_t i;
    for (i = 0; i < m_searchHistory.GetCount(); i++)
    {
        if (m_searchHistory[i] != term && m_searchHistory[i].Lower() == term.Lower())
        {
            m_searchHistory.RemoveAt(i);
            return true;
        }
    }
#endif

    return true;
}

// Add to replace history
bool wxRichTextAdvancedFindData::AddToReplaceHistory(const wxString& term)
{
    if (term.IsEmpty())
        return false;

    if (m_replaceHistory.Index(term) == wxNOT_FOUND)
        m_replaceHistory.Insert(term, 0);
    else
        return false;

    while (m_replaceHistory.GetCount() > wxRICHTEXTADVANCED_MAX_SEARCH_HISTORY)
        m_replaceHistory.RemoveAt(m_replaceHistory.GetCount()-1);

    // Presence of the same text with different case causes a problem
    // in Windows comboboxes - selection of the wrong text
#ifdef __WXMSW__
    size_t i;
    for (i = 0; i < m_replaceHistory.GetCount(); i++)
    {
        if (m_replaceHistory[i] != term && m_replaceHistory[i].Lower() == term.Lower())
        {
            m_replaceHistory.RemoveAt(i);
            return true;
        }
    }
#endif

    return true;
}

// Process the search and replace text to remove symbolic representations
bool wxRichTextAdvancedFindData::ProcessText(bool isReplace)
{
    m_processedSearchText = DoProcessText(m_searchText, true);
    m_processedReplaceText = DoProcessText(m_replaceText, false);

    if (m_matchRegEx && !m_processedSearchText.IsEmpty())
    {
        int flags = wxRE_ADVANCED;
        if (!m_matchCase)
            flags |= wxRE_ICASE;
        if (!m_regex.Compile(m_processedSearchText, flags))
        {
            wxLogError(_("Sorry, this was an invalid regular expression."));
            return false;
        }
    }

    if (!m_searchText.IsEmpty())
        m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText;
    else
        m_flags &= ~wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText;

    if (isReplace)
    {
        bool replacingText = false;

        bool somethingSpecialToFind = FindingSpecial();
        bool somethingSpecialToReplace = ReplacingSpecial();
        
        wxUnusedVar(somethingSpecialToFind);

        // If we are replacing with special actions, don't interpret an empty replacement field
        // as 'replace with nothing' as we could then do no non-empty-text replacements.
        // We can still specify ~{empty} for empty text.
        if (!m_replaceText.IsEmpty() && !ReplacingBuffer())
            replacingText = true;
        else if (m_replaceText.IsEmpty() && !somethingSpecialToReplace)
            replacingText = true;

        if (replacingText)
            m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceText;
        else
            m_flags &= ~wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceText;
    }

    return true;
}

// Do the translation
wxString wxRichTextAdvancedFindData::DoProcessText(const wxString& text1, bool removeAccents)
{
    if (text1.Find(wxT('~')) == wxNOT_FOUND && m_matchAccents)
        return text1;

    wxString text;
    if (!m_matchAccents && removeAccents)
        text = DataUtilities::RemoveAccents(text1, true /* preserveLength */);
    else
        text = text1;

    wxString str;
    int len = (int) text.Length();
    int i = 0;
    wxChar oldCh = 0;
    while (i < len)
    {
        wxChar ch = text[i];
        if (ch == wxT('~') && oldCh != wxT('~') && i < (len-1) && text[i+1] == wxT('{'))
        {
            wxString symbol;
            i += 2;
            while (i < len)
            {
                ch = text[i];
                if (ch == wxT('}'))
                {
                    i ++;
                    break;
                }
                else
                {
                    symbol += ch;
                    i ++;
                }
            }
            if (symbol == wxT("linebreak"))
                str += wxRichTextLineBreakChar;
            else if (symbol == wxT("tab"))
                str += wxT("\t");
            else if (symbol == wxT("empty"))
            {
                // Appending nothing - we're specifying that this is empty, for
                // text replacement with nothing
            }
            else if (symbol.IsNumber())
            {
                wxChar newCh = (wxChar) wxAtoi(symbol);
                str += newCh;
            }
        }
        else
        {
            str += ch;
            i ++;
        }
        oldCh = ch;
    }

    return str;
}

void wxRichTextAdvancedFindCustomData::Init()
{
}

void wxRichTextAdvancedFindCustomData::Copy(const wxRichTextAdvancedFindCustomData& data)
{
    m_customSymbolNames = data.m_customSymbolNames;
    m_customSymbolValues = data.m_customSymbolValues;
}

void wxRichTextAdvancedFindCustomData::AddCustomSymbol(const wxString& name, const wxString& value)
{
    m_customSymbolNames.Add(name);
    m_customSymbolValues.Add(value);
}

void wxRichTextAdvancedFindCustomData::ClearCustomSymbols()
{
    m_customSymbolNames.Clear();
    m_customSymbolValues.Clear();
}

/*
 * wxRichTextAdvancedFindDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindDialog, wxScrollingDialog )


/*
 * wxRichTextAdvancedFindDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindDialog, wxScrollingDialog )

////@begin wxRichTextAdvancedFindDialog event table entries
    EVT_CLOSE( wxRichTextAdvancedFindDialog::OnCloseWindow )
    EVT_TEXT_ENTER( ID_RICHTEXTADVANCEDFIND_FIND_CTRL, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindCtrlEnter )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_CTRL, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindCtrlUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_MENU_BUTTON, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMenuButtonClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceCtrlUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_MORE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMoreClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_MORE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMoreUpdate )
    EVT_BUTTON( wxID_FIND, wxRichTextAdvancedFindDialog::OnFindClick )
    EVT_UPDATE_UI( wxID_FIND, wxRichTextAdvancedFindDialog::OnFindUpdate )
    EVT_BUTTON( wxID_REPLACE, wxRichTextAdvancedFindDialog::OnReplaceClick )
    EVT_UPDATE_UI( wxID_REPLACE, wxRichTextAdvancedFindDialog::OnReplaceUpdate )
    EVT_BUTTON( wxID_REPLACE_ALL, wxRichTextAdvancedFindDialog::OnReplaceAllClick )
    EVT_UPDATE_UI( wxID_REPLACE_ALL, wxRichTextAdvancedFindDialog::OnReplaceAllUpdate )
    EVT_BUTTON( wxID_CANCEL, wxRichTextAdvancedFindDialog::OnCancelClick )
#if defined(__WXMSW__)
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindDialog::OnHelpClick )
#endif

#if defined(__WXGTK__)
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindDialog::OnHelpClick )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindDialog::OnHelpClick )
#endif

    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindWholeWordsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_FIND_STYLE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindStyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_STYLE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindStyleUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_FIND_RESET, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_FIND_RESET, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindResetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceStyleClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceStyleUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceResetUpdate )
    EVT_CHOICE( ID_RICHTEXTADVANCEDFIND_PRESET_LIBRARIES, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindPresetLibrariesSelected )
////@end wxRichTextAdvancedFindDialog event table entries

// "..." menu commands
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SHOW_PRESETS, wxRichTextAdvancedFindDialog::OnMenuShowPresets)
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_MANAGE_PRESETS, wxRichTextAdvancedFindDialog::OnMenuManagePresets)
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SAVE_TO_PRESET, wxRichTextAdvancedFindDialog::OnMenuSavePreset)
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_GO_TO_START, wxRichTextAdvancedFindDialog::OnMenuGoToStart)
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFurtherOptionsClick)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS, wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFurtherOptionsUpdate)

    EVT_LISTBOX(ID_RICHTEXTADVANCEDFIND_PRESET_LIST, wxRichTextAdvancedFindDialog::OnPresetsSelected)
    EVT_LISTBOX_DCLICK(ID_RICHTEXTADVANCEDFIND_PRESET_LIST, wxRichTextAdvancedFindDialog::OnPresetsDoubleClicked)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_APPLY, wxRichTextAdvancedFindDialog::OnPresetsApply)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_APPLY, wxRichTextAdvancedFindDialog::OnPresetsApplyUpdate)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND, wxRichTextAdvancedFindDialog::OnPresetsFind)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND, wxRichTextAdvancedFindDialog::OnPresetsFindUpdate)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND_FROM_START, wxRichTextAdvancedFindDialog::OnPresetsFindFromStart)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND_FROM_START, wxRichTextAdvancedFindDialog::OnPresetsFindFromStartUpdate)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL, wxRichTextAdvancedFindDialog::OnPresetsReplaceAll)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL, wxRichTextAdvancedFindDialog::OnPresetsReplaceAllUpdate)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL_FROM_START, wxRichTextAdvancedFindDialog::OnPresetsReplaceAllFromStart)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL_FROM_START, wxRichTextAdvancedFindDialog::OnPresetsReplaceAllFromStartUpdate)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_SHOW_DETAILS, wxRichTextAdvancedFindDialog::OnPresetsShowDetails)

    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_PRESETS_EDIT, wxRichTextAdvancedFindDialog::OnPresetsEdit)
    EVT_UPDATE_UI(wxID_RICHTEXTADVANCEDFIND_PRESETS_EDIT, wxRichTextAdvancedFindDialog::OnPresetsEditUpdate)    
END_EVENT_TABLE()

wxUICustomization* wxRichTextAdvancedFindDialog::sm_uiCustomization = NULL;
wxRichTextAdvancedFindDialogCustomizations* wxRichTextAdvancedFindDialog::sm_customizations = NULL;

long               wxRichTextAdvancedFindDialog::sm_helpId = -1;
wxRichTextAdvancedFindCustomData wxRichTextAdvancedFindDialog::sm_customFindData;

/*
 * wxRichTextAdvancedFindDialog constructors
 */

wxRichTextAdvancedFindDialog::wxRichTextAdvancedFindDialog()
{
    Init();
}

wxRichTextAdvancedFindDialog::wxRichTextAdvancedFindDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextFindReplaceStyleDialog creator
 */

bool wxRichTextAdvancedFindDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
#if 0
////@begin wxRichTextAdvancedFindDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindDialog creation
#endif

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        if (sm_savedDialogSize.x != -1)
            SetSizeHintsPreservingSize(sm_savedDialogSize, true);
        else
            GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}

/*
 * wxRichTextAdvancedFindDialog destructor
 */

wxRichTextAdvancedFindDialog::~wxRichTextAdvancedFindDialog()
{
    m_dialogHelper.SetFindDialog(NULL);

    if (GetEventHandler() == & m_dialogHelper)
        PopEventHandler();

    delete m_source;

////@begin wxRichTextAdvancedFindDialog destruction
////@end wxRichTextAdvancedFindDialog destruction
}

/*
 * Member initialisation
 */

long wxRichTextAdvancedFindDialog::sm_showAdvancedOptions = 0;
wxSize wxRichTextAdvancedFindDialog::sm_savedDialogSize = wxDefaultSize;

void wxRichTextAdvancedFindDialog::Init()
{
    // Routes command events to the helper.
    m_dialogHelper.SetFindDialog(this);
    PushEventHandler(& m_dialogHelper);

    m_ignoreUpdates = false;
    m_readOnly = false;
    m_showMore = false;
    m_showMenuButton = false;
    m_showPresets = false;
    m_containerCtrl = NULL;
    m_primaryContainerWindow = NULL;
    m_imageCache = NULL;
    m_stopping = false;
    m_working = false;
    m_source = NULL;
    
////@begin wxRichTextAdvancedFindDialog member initialisation
    m_actualTopSizer = NULL;
    m_topSizer = NULL;
    m_parentSizer = NULL;
    m_menuParentSizer = NULL;
    m_findComboBox = NULL;
    m_menuButton = NULL;
    m_replaceComboBox = NULL;
    m_currentStyleMsg = NULL;
    m_foundMsg = NULL;
    m_buttonParentSizer = NULL;
    m_moreButton = NULL;
    m_replaceAllCtrl = NULL;
    m_cancelCtrl = NULL;
#if defined(__WXMSW__)
    m_helpButton = NULL;
#endif
#if defined(__WXGTK__)
    m_helpButton = NULL;
#endif
#if defined(__WXMAC__)
    m_helpButton = NULL;
#endif
    m_moreOptionsSizer = NULL;
    m_matchCaseCtrl = NULL;
    m_matchWholeWordsCtrl = NULL;
#if defined(__NONE__)
    m_promptToSearchNextDocCtrl = NULL;
#endif
    m_matchAccentsCtrl = NULL;
    m_matchRegExCtrl = NULL;
    m_findFormatLabel = NULL;
    m_findExtraCtrl = NULL;
    m_replaceFormatLabel = NULL;
    m_replaceExtraCtrl = NULL;
    m_richTextCtrlSizer = NULL;
    m_richTextCtrlLabel = NULL;
    m_presetSizer = NULL;
    m_presetLibrariesCtrl = NULL;
    m_presetsCtrl = NULL;
////@end wxRichTextAdvancedFindDialog member initialisation
}

void wxRichTextAdvancedFindDialog::SetCustomizations(wxRichTextAdvancedFindDialogCustomizations* customizations)
{
    if (sm_customizations && (sm_customizations != customizations))
        delete sm_customizations;
    sm_customizations = customizations;
}

// Start working
bool wxRichTextAdvancedFindDialog::BeginWorking()
{
    if (IsWorking())
        return false;

    SetWorking(true);
    m_stopping = false;
    m_cancelCtrl->SetLabel(_("Stop"));
    wxSafeYield(this);
    wxTheApp->ProcessIdle();
    Update();
    if (wxTheApp->GetTopWindow())
        wxTheApp->GetTopWindow()->Enable(false);
    return true;
}

// End working
bool wxRichTextAdvancedFindDialog::EndWorking()
{
    if (!IsWorking())
        return false;

    SetWorking(false);
    m_cancelCtrl->SetLabel(_("Close"));
    if (wxTheApp->GetTopWindow())
        wxTheApp->GetTopWindow()->Enable(true);
    m_stopping = false;
    return true;
}

// Sets the internal data according to the current control state
bool wxRichTextAdvancedFindDialog::FillData(bool isReplace)
{
    m_data.m_matchCase = m_matchCaseCtrl->GetValue();
    m_data.m_matchWholeWord = m_matchWholeWordsCtrl->GetValue();
    m_data.m_matchRegEx = m_matchRegExCtrl->GetValue();
    m_data.m_matchAccents = m_matchAccentsCtrl->GetValue();
    //m_data.m_promptToSearchInNextDocument = m_promptToSearchNextDocCtrl->GetValue();

    wxString str = m_findComboBox->GetValue();
    wxString strReplace = m_replaceComboBox->GetValue();

    if (!str.IsEmpty())
        AddToSearchHistory(str);
    if (!strReplace.IsEmpty())
        AddToReplaceHistory(strReplace);

    m_data.m_searchText = str;
    m_data.m_replaceText = strReplace;

    // Translate search and replace strings
    m_data.ProcessText(isReplace);
    
    return true;
}

// Describe format/special search/replace options
void wxRichTextAdvancedFindDialog::DescribeFormat()
{
    wxString searchFormatDescr = m_data.GetOptionDescription(false);
    wxString replaceFormatDescr = m_data.GetOptionDescription(true);
    
    m_findExtraCtrl->SetValue(searchFormatDescr);
    m_replaceExtraCtrl->SetValue(replaceFormatDescr);
}

// Add/refresh style names from sheet
void wxRichTextAdvancedFindDialog::AddStyleNames(wxRichTextStyleSheet* sheet)
{
    m_dialogHelper.AddStyleNames(sheet);
}

// Update the presets display, e.g. when something in the application changes.
void wxRichTextAdvancedFindDialog::UpdatePresets()
{
    if (GetShowPresets())
    {
        m_presetLibrariesCtrl->UpdateView(true);
        m_presetsCtrl->UpdateView();
    }
}

void wxRichTextAdvancedFindDialog::SetSizeHintsPreservingSize(const wxSize& savedSize, bool widthOnly)
{
    // Preserve the window's max size hints, but set the
    // lower bound according to the sizer calculations.

    // This is equivalent to calling Fit(), except that we need to set
    // the size hints _in between_ the two steps performed by Fit
    // (1. ComputeFittingWindowSize, 2. SetSize). That's because
    // otherwise SetSize() could have no effect if there already are
    // size hints in effect that forbid requested size.
    wxSize minSize = GetSizer()->ComputeFittingWindowSize(this);
    wxSize size = minSize;

    if (widthOnly && savedSize.x != -1)
        size.x = wxMax(size.x, savedSize.x);
    else if (savedSize != wxDefaultSize)
    {
        size.x = wxMax(size.x, savedSize.x);
        size.y = wxMax(size.y, savedSize.y);
    }

    SetSizeHints( minSize.x, minSize.y, GetMaxWidth(), GetMaxHeight() );

    // Size set may be different from min size
    SetSize(size);
}

void wxRichTextAdvancedFindDialog::ShowMore(bool showMore)
{
    wxSize oldDialogSize(GetSize());

    Freeze();
    m_topSizer->Show(m_moreOptionsSizer, showMore);
    if (!showMore)
        m_moreButton->SetLabel(_("More >>"));
    else
        m_moreButton->SetLabel(_("Less <<"));

    SetSizeHintsPreservingSize(oldDialogSize, true);
    //GetSizer()->SetSizeHints(this);
    Thaw();

#if 0
    // Keep the former width
    if (oldDialogSize.x != GetSize().x)
        SetSize(oldDialogSize.x, GetSize().y);
#endif
    
    m_showMore = showMore;
}

// Show the presets panel
void wxRichTextAdvancedFindDialog::ShowPresets(bool show)
{
    // Don't let the main part of the find dialog expand horizontally if showing the
    // presets, so that resizing changes the presets size.
    wxSizerItem* item = m_actualTopSizer->GetItem((size_t) 0);
    if (show)
        item->SetProportion(0);
    else
        item->SetProportion(1);

    if ((show && !m_actualTopSizer->IsShown(m_presetSizer)) || (!show && m_actualTopSizer->IsShown(m_presetSizer)))
    {
        Freeze();
        m_actualTopSizer->Show(m_presetSizer, show);
        GetSizer()->SetSizeHints(this);
        Thaw();
    }

    if (show)
    {
        m_presetLibrariesCtrl->UpdateView(true);
        m_presetsCtrl->UpdateView();
    }
    
    m_showPresets = show;
}   

// Show the optional menu button
void wxRichTextAdvancedFindDialog::ShowMenuButton(bool show)
{
    m_menuParentSizer->Show(m_menuButton, show);
    m_showMenuButton = show;
}   

// Called when editing or using presets.
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindDialog::GetPresets() const
{
    if (m_presetsCtrl)
        return m_presetsCtrl->GetPresets();
    else
        return NULL;
}

// Called to manage the presets. Has successfully edited the presets if returns true.
bool wxRichTextAdvancedFindDialog::ManagePresets()
{
    wxRichTextAdvancedFindPresetCollectionSource* source = GetSource();
    if (!source)
        return false;

    wxRichTextAdvancedFindPresetManagerDialog dialog;
    dialog.SetSource(source);
    dialog.Create(this);
    dialog.ShowModal();

    if (dialog.GetEdited())
        GetSource()->PresetsModified();    

    if (GetShowPresets())
    {
        UpdatePresets();
    }

    return true;
}

// Applies a preset and optionally starts finding.
bool wxRichTextAdvancedFindDialog::ApplyPreset(const wxRichTextAdvancedFindPreset& preset, bool startFind)
{
    // Currently, don't apply m_promptToSearchInNextDocument - assume only user-set in the dialog.
    bool promptNextDoc = GetData().m_promptToSearchInNextDocument;
    bool takeFindTextFromSelection = GetData().m_takeFindTextFromSelection;
    GetData().CopyNoHistory(preset.GetFindData());
    
    GetData().m_promptToSearchInNextDocument = promptNextDoc;
    GetData().m_takeFindTextFromSelection = takeFindTextFromSelection;

    DoTransferDataToWindow();

    if (startFind)
        Find();

    return true;
}

// Applies a preset and starts replacing all.
bool wxRichTextAdvancedFindDialog::ApplyPresetReplaceAll(const wxRichTextAdvancedFindPreset& preset)
{
    bool promptNextDoc = GetData().m_promptToSearchInNextDocument;
    bool takeFindTextFromSelection = GetData().m_takeFindTextFromSelection;
    GetData().CopyNoHistory(preset.GetFindData());

    GetData().m_promptToSearchInNextDocument = promptNextDoc;
    GetData().m_takeFindTextFromSelection = takeFindTextFromSelection;

    DoTransferDataToWindow();

    wxString extraWarning;
    FillData(true);
    if (m_data.ReplacingText() && m_data.m_replaceText.IsEmpty())
    {
        extraWarning << wxT(" ");
        extraWarning << _("You will be replacing with an empty string.");
    }

    int ans = wxMessageBox(wxString::Format(_("Are you sure you want to Replace All with this preset?%s"), extraWarning.c_str()), wxTheApp->GetAppName(), wxICON_QUESTION|wxYES_NO, this);
    if (ans == wxNO)
        return false;

    ReplaceAll();

    return true;
}

/*
 * Control creation for wxRichTextFindReplaceStyleDialog
 */

void wxRichTextAdvancedFindDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAdvancedFindDialog content construction
    wxRichTextAdvancedFindDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_actualTopSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(m_actualTopSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_topSizer = new wxBoxSizer(wxVERTICAL);
    m_actualTopSizer->Add(m_topSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(m_parentSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer7 = new wxFlexGridSizer(0, 2, 0, 0);
    m_parentSizer->Add(itemFlexGridSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Fi&nd:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_menuParentSizer = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer7->Add(m_menuParentSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_findComboBoxStrings;
    m_findComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, -1)), m_findComboBoxStrings, wxCB_DROPDOWN|FIND_CONTROL_EXTRA_STYLES );
    m_findComboBox->SetHelpText(_("The text to find."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_findComboBox->SetToolTip(_("The text to find."));
    m_menuParentSizer->Add(m_findComboBox, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_menuButton = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_MENU_BUTTON, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_menuParentSizer->Add(m_menuButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("Replace &with:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_replaceComboBoxStrings;
    m_replaceComboBox = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, -1)), m_replaceComboBoxStrings, wxCB_DROPDOWN );
    m_replaceComboBox->SetHelpText(_("The replacement text."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_replaceComboBox->SetToolTip(_("The replacement text."));
    itemFlexGridSizer7->Add(m_replaceComboBox, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer7->AddGrowableCol(1);

#if defined(__NONE__)
    m_parentSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    m_currentStyleMsg = new wxStaticText( itemDialog1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    m_currentStyleMsg->Show(false);
    m_parentSizer->Add(m_currentStyleMsg, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_foundMsg = new wxStaticText( itemDialog1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    m_foundMsg->Show(false);
    m_parentSizer->Add(m_foundMsg, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_topSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonParentSizer = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(m_buttonParentSizer, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_moreButton = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_MORE, _("More >>"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_moreButton->SetHelpText(_("Shows options and further search criteria."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_moreButton->SetToolTip(_("Shows options and further search criteria."));
    m_buttonParentSizer->Add(m_moreButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_FIND, _("&Find"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton20->SetDefault();
    itemButton20->SetHelpText(_("Finds the next match."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Finds the next match."));
    m_buttonParentSizer->Add(itemButton20, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_REPLACE, _("Rep&lace"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton21->SetHelpText(_("Replaces the text and/or formatting."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Replaces the text and/or formatting."));
    m_buttonParentSizer->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceAllCtrl = new wxButton( itemDialog1, wxID_REPLACE_ALL, _("Replace &All"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_replaceAllCtrl->SetHelpText(_("Replaces all text and/or formatting until the end of the document."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_replaceAllCtrl->SetToolTip(_("Replaces all text and/or formatting until the end of the document."));
    m_buttonParentSizer->Add(m_replaceAllCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_cancelCtrl = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_cancelCtrl->SetHelpText(_("Closes the dialog."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_cancelCtrl->SetToolTip(_("Closes the dialog."));
    m_buttonParentSizer->Add(m_cancelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__WXMSW__)
    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("?"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_helpButton->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_helpButton->SetToolTip(_("Shows help on this dialog."));
    m_buttonParentSizer->Add(m_helpButton, 0, wxGROW|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

#if defined(__WXGTK__)
    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("?"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_helpButton->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_helpButton->SetToolTip(_("Shows help on this dialog."));
    m_buttonParentSizer->Add(m_helpButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

#if defined(__WXMAC__)
    m_helpButton = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    m_helpButton->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_helpButton->SetToolTip(_("Shows help on this dialog."));
    m_buttonParentSizer->Add(m_helpButton, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    m_moreOptionsSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_moreOptionsSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_moreOptionsSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer29, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer29->Add(itemBoxSizer30, 1, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer30->Add(itemBoxSizer31, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText32 = new wxStaticText( itemDialog1, wxID_STATIC, _("Options"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer31->Add(itemStaticText32, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine33 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer31->Add(itemStaticLine33, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer30->Add(itemBoxSizer34, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer34->Add(wxDLG_UNIT(itemDialog1, wxSize(1, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer34->Add(itemBoxSizer1, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText2 = new wxStaticText( itemDialog1, wxID_STATIC, _("Match:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer1->Add(itemStaticText2, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchCaseCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_MATCH_CASE, _("&Case"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchCaseCtrl->SetValue(false);
    m_matchCaseCtrl->SetHelpText(_("Check to match case."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_matchCaseCtrl->SetToolTip(_("Check to match case."));
    itemBoxSizer1->Add(m_matchCaseCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchWholeWordsCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS, _("&Whole words only"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchWholeWordsCtrl->SetValue(false);
    m_matchWholeWordsCtrl->SetHelpText(_("Check to match whole words only."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_matchWholeWordsCtrl->SetToolTip(_("Check to match whole words only."));
    itemBoxSizer1->Add(m_matchWholeWordsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__NONE__)
    m_promptToSearchNextDocCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_PROMPT_NEXT_DOC, _("&Prompt for next document"), wxDefaultPosition, wxDefaultSize, 0 );
    m_promptToSearchNextDocCtrl->SetValue(false);
    m_promptToSearchNextDocCtrl->SetHelpText(_("Clear to avoid a prompt when a match was not found for the current document."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_promptToSearchNextDocCtrl->SetToolTip(_("Clear to avoid a prompt when a match was not found for the current document."));
    itemBoxSizer1->Add(m_promptToSearchNextDocCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    m_matchAccentsCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_MATCH_ACCENTS, _("&Accents"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchAccentsCtrl->SetValue(false);
    m_matchAccentsCtrl->SetHelpText(_("Clear to ignore accents when searching."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_matchAccentsCtrl->SetToolTip(_("Clear to ignore accents when searching."));
    itemBoxSizer1->Add(m_matchAccentsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchRegExCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_REGULAR_EXPRESSIONS, _("&Regex"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchRegExCtrl->SetValue(false);
    m_matchRegExCtrl->SetHelpText(_("Match using regular expressions."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_matchRegExCtrl->SetToolTip(_("Match using regular expressions."));
    itemBoxSizer1->Add(m_matchRegExCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer34->Add(wxDLG_UNIT(itemDialog1, wxSize(1, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(2, -1)).x);

    m_moreOptionsSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer43 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer43, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText44 = new wxStaticText( itemDialog1, wxID_STATIC, _("Additional criteria"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer43->Add(itemStaticText44, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine45 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer43->Add(itemStaticLine45, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer46 = new wxBoxSizer(wxHORIZONTAL);
    m_moreOptionsSizer->Add(itemBoxSizer46, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer46->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer48 = new wxFlexGridSizer(0, 2, -4, 0);
    itemBoxSizer46->Add(itemFlexGridSizer48, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_findFormatLabel = new wxStaticText( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_FORMAT_LABEL, _("Fin&d:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer48->Add(m_findFormatLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer50 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer48->Add(itemBoxSizer50, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_findExtraCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_EXTRA, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(100, -1)), wxTE_READONLY );
    m_findExtraCtrl->SetHelpText(_("Shows any additional search criteria that you have set."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_findExtraCtrl->SetToolTip(_("Shows any additional search criteria that you have set."));
    itemBoxSizer50->Add(m_findExtraCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton52 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_STYLE, _("&Add"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton52->SetHelpText(_("Adds additional search criteria."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton52->SetToolTip(_("Adds additional search criteria."));
    itemBoxSizer50->Add(itemButton52, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton53 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_FIND_RESET, _("C&lear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton53->SetHelpText(_("Clears additional search criteria."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton53->SetToolTip(_("Clears additional search criteria."));
    itemBoxSizer50->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceFormatLabel = new wxStaticText( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_FORMAT_LABEL, _("Replace wi&th:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer48->Add(m_replaceFormatLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer55 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer48->Add(itemBoxSizer55, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_replaceExtraCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_EXTRA, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(100, -1)), wxTE_READONLY );
    m_replaceExtraCtrl->SetHelpText(_("Shows any additional replacement options that you have set."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        m_replaceExtraCtrl->SetToolTip(_("Shows any additional replacement options that you have set."));
    itemBoxSizer55->Add(m_replaceExtraCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton57 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE, _("A&dd"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton57->SetHelpText(_("Adds additional replacement options."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton57->SetToolTip(_("Adds additional replacement options."));
    itemBoxSizer55->Add(itemButton57, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton58 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFIND_REPLACE_RESET, _("Cl&ear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton58->SetHelpText(_("Clears additional replacement options."));
    if (wxRichTextAdvancedFindDialog::ShowToolTips())
        itemButton58->SetToolTip(_("Clears additional replacement options."));
    itemBoxSizer55->Add(itemButton58, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer48->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer48->AddGrowableCol(1);

    m_richTextCtrlSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_richTextCtrlSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_richTextCtrlLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("Footnote"), wxDefaultPosition, wxDefaultSize, 0 );
    m_richTextCtrlSizer->Add(m_richTextCtrlLabel, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_presetSizer = new wxBoxSizer(wxVERTICAL);
    m_actualTopSizer->Add(m_presetSizer, 1, wxGROW|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer64 = new wxBoxSizer(wxHORIZONTAL);
    m_presetSizer->Add(itemBoxSizer64, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_presetLibrariesCtrlStrings;
    m_presetLibrariesCtrl = new wxRichTextAdvancedFindPresetLibraryChoice( itemDialog1, ID_RICHTEXTADVANCEDFIND_PRESET_LIBRARIES, wxDefaultPosition, wxDefaultSize, m_presetLibrariesCtrlStrings, 0 );
    itemBoxSizer64->Add(m_presetLibrariesCtrl, 1, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_presetsCtrl = new wxRichTextAdvancedFindPresetListBox( itemDialog1, ID_RICHTEXTADVANCEDFIND_PRESET_LIST, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, -1)), UIUtilities::GetControlBorderStyle() );
    m_presetSizer->Add(m_presetsCtrl, 1, wxGROW|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    // Set validators
    m_findComboBox->SetValidator( wxGenericValidator(& m_data.m_searchText) );
    m_replaceComboBox->SetValidator( wxGenericValidator(& m_data.m_replaceText) );
    m_matchCaseCtrl->SetValidator( wxGenericValidator(& m_data.m_matchCase) );
    m_matchWholeWordsCtrl->SetValidator( wxGenericValidator(& m_data.m_matchWholeWord) );
#if defined(__NONE__)
    m_promptToSearchNextDocCtrl->SetValidator( wxGenericValidator(& m_data.m_promptToSearchInNextDocument) );
#endif
    m_matchAccentsCtrl->SetValidator( wxGenericValidator(& m_data.m_matchAccents) );
    m_matchRegExCtrl->SetValidator( wxGenericValidator(& m_data.m_matchRegEx) );
    // Connect events and objects
    m_presetsCtrl->Connect(ID_RICHTEXTADVANCEDFIND_PRESET_LIST, wxEVT_CONTEXT_MENU, wxContextMenuEventHandler(wxRichTextAdvancedFindDialog::OnPresetsContextMenu), NULL, this);
////@end wxRichTextAdvancedFindDialog content construction

    if (!GetCustomization() || sm_helpId == -1)
    {
        m_buttonParentSizer->Show(m_helpButton, false);
    }

    m_presetsCtrl->SetSource(GetSource());
    m_presetLibrariesCtrl->SetPresetListBox(m_presetsCtrl);
    
    m_containerCtrl = CreateContainerWindow();
    if (m_containerCtrl)
    {
        //m_richTextCtrlSizer->Add(m_containerCtrl, 0, wxGROW|wxALL, 5);
        m_richTextCtrlSizer->Add(m_containerCtrl, 1, wxGROW|wxALL, 5);
    }
    
    m_topSizer->Show(m_richTextCtrlSizer, false);

    {
        wxSizerItem* item = m_actualTopSizer->GetItem((size_t) 0);
        if (GetShowPresets())
            item->SetProportion(0);
        else
            item->SetProportion(1);

        m_actualTopSizer->Show(m_presetSizer, GetShowPresets());
    }
}

// Get a suitable container window
wxRichTextEditorContainerWindow* wxRichTextAdvancedFindDialog::CreateContainerWindow()
{
    if (GetPrimaryContainer())
    {
        wxRichTextEditorContainerWindow* containerCtrl = GetPrimaryContainer()->CreateSecondaryContainerWindow(this);
        containerCtrl->PositionWindows();
        return containerCtrl;
    }
    else
    {
        wxRichTextEditorContainerWindow* containerCtrl = new wxRichTextEditorContainerWindow(GetImageCache(), this, wxID_ANY, wxDefaultPosition, wxSize(400, 300));
        
        containerCtrl->SetContainerExtraStyle(containerCtrl->GetContainerExtraStyle() & ~wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS);
        containerCtrl->SetFullSize(true);
        
        wxRichTextCtrlEx* richTextCtrl = wxDynamicCast(CreateRichTextCtrl(containerCtrl), wxRichTextCtrlEx);
        
        richTextCtrl->SetDefaultParagraphStyle(wxT("Normal"));
        richTextCtrl->SetStyleSheet(new wxRichTextStyleSheet);
        
        containerCtrl->SetRichTextCtrl(richTextCtrl);
        containerCtrl->SetContentWindow(richTextCtrl);
        //containerCtrl->AddDropTarget();
        containerCtrl->PositionWindows();
        return containerCtrl;
    }
}

// Create a suitable rich text control
wxRichTextCtrl* wxRichTextAdvancedFindDialog::CreateRichTextCtrl(wxWindow* parent) const
{
    wxRichTextCtrlEx* richTextCtrl = new wxRichTextCtrlEx( parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(150,90), wxTE_MULTILINE|wxTE_RICH|wxTE_READONLY|wxTE_PROCESS_TAB|wxVSCROLL);
    return richTextCtrl;
}

// Copy the rich text buffer to the control
bool wxRichTextAdvancedFindDialog::SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet)
{
    return GetRichTextContainer()->SetRichText(buffer, sheet);
}

// Get the rich text from the control.
bool wxRichTextAdvancedFindDialog::GetRichText(wxRichTextBuffer& buffer)
{
    return GetRichTextContainer()->GetRichText(buffer);
}    

bool wxRichTextAdvancedFindDialog::TransferDataFromWindow()
{
    return wxScrollingDialog::TransferDataFromWindow();
}

bool wxRichTextAdvancedFindDialog::TransferDataToWindow()
{
    DoTransferDataToWindow();

    ShowMenuButton(m_showMenuButton);
    ShowMore(m_showMore);
    ShowPresets(m_showPresets);

    return true;
}

bool wxRichTextAdvancedFindDialog::DoTransferDataToWindow()
{
    m_ignoreUpdates = true;

    m_findComboBox->Freeze();
    m_findComboBox->Clear();
    m_findComboBox->Append(m_data.m_searchHistory);
    m_findComboBox->Thaw();

    m_replaceComboBox->Freeze();
    m_replaceComboBox->Clear();
    m_replaceComboBox->Append(m_data.m_replaceHistory);
    m_replaceComboBox->Thaw();

    wxScrollingDialog::TransferDataToWindow();
    
    DescribeFormat();

    //m_findComboBox->SetFocus();
    UIUtilities::GetTextFocusWindow(m_findComboBox)->SetFocus();

    m_ignoreUpdates = false;
    return true;
}

// Show or hide the rich text control
void wxRichTextAdvancedFindDialog::ShowRichTextCtrl(bool show)
{
    if (show && !IsRichTextCtrlShown())
    {
        Freeze();
        m_topSizer->Show(m_richTextCtrlSizer, true);
        
        SetSizeHintsPreservingSize((sm_savedDialogSize == wxDefaultSize) ? GetSize() : sm_savedDialogSize, false);

        Thaw();
    }
    else if (!show)
    {
        if (IsRichTextCtrlShown())
        {
            sm_savedDialogSize = GetSize();

            Freeze();
            m_topSizer->Show(m_richTextCtrlSizer, false);
            SetSizeHintsPreservingSize(sm_savedDialogSize, true);
            //GetSizer()->SetSizeHints(this);
            Thaw();
        }

        if (GetPrimaryContainer())
        {
            GetPrimaryContainer()->SetSecondaryContainer(NULL);
            SetPrimaryContainer(NULL);
        }
        pxRichTextDocumentContainerWindow* docContainer = wxDynamicCast(GetRichTextContainer(), pxRichTextDocumentContainerWindow);
        if (docContainer)
            docContainer->SetDocument(NULL);

        SetCurrentSubObjectId(wxEmptyString);
    }
}

// Hide the rich text control if this document is the one being used
void wxRichTextAdvancedFindDialog::HideRichTextCtrlForDocument(pxRichTextDocument* doc)
{
    if (IsRichTextCtrlShown())
    {
        pxRichTextDocumentContainerWindow* docContainer = wxDynamicCast(GetRichTextContainer(), pxRichTextDocumentContainerWindow);
        if (docContainer && docContainer->GetDocument() == doc)
        {
            ShowRichTextCtrl(false);
        }
    }
}

// Is the rich text control showing?
bool wxRichTextAdvancedFindDialog::IsRichTextCtrlShown() const
{
    return GetRichTextContainer()->IsShown();
}

// Add to search history
bool wxRichTextAdvancedFindDialog::AddToSearchHistory(const wxString& term)
{
    if (m_data.AddToSearchHistory(term))
    {
        // Presence of the same text with different case causes a problem
        // in Windows comboboxes - selection of the wrong text
#ifdef __WXMSW__
        size_t i;
        for (i = 0; i < m_findComboBox->GetCount(); i++)
        {
            if ((m_findComboBox->GetString(i) != term) && (m_findComboBox->GetString(i).Lower() == term.Lower()))
            {
                m_findComboBox->Delete(i);
                break;
            }
        }
#endif
        if (m_findComboBox->FindString(term) == wxNOT_FOUND)
            m_findComboBox->Insert(term, 0);
    }
    return true;
}

// Add to replace history
bool wxRichTextAdvancedFindDialog::AddToReplaceHistory(const wxString& term)
{
    if (m_data.AddToReplaceHistory(term))
    {
        // Presence of the same text with different case causes a problem
        // in Windows comboboxes - selection of the wrong text
#ifdef __WXMSW__
        size_t i;
        for (i = 0; i < m_replaceComboBox->GetCount(); i++)
        {
            if ((m_replaceComboBox->GetString(i) != term) && (m_replaceComboBox->GetString(i).Lower() == term.Lower()))
            {
                m_replaceComboBox->Delete(i);
                break;
            }
        }
#endif
        if (m_replaceComboBox->FindString(term) == wxNOT_FOUND)
            m_replaceComboBox->Insert(term, 0);
    }
    return true;
}

void wxRichTextAdvancedFindDialog::SetFindText(const wxString& findText)
{
    m_findComboBox->SetValue(findText);
}

wxString wxRichTextAdvancedFindDialog::GetFindText() const
{
    return m_findComboBox->GetValue();
}

void wxRichTextAdvancedFindDialog::SetReplaceText(const wxString& replaceText)
{
    m_replaceComboBox->SetValue(replaceText);
}

wxString wxRichTextAdvancedFindDialog::GetReplaceText() const
{
    return m_replaceComboBox->GetValue();
}

void wxRichTextAdvancedFindDialog::SetStatusText(const wxString& statusText)
{
    if (statusText != m_foundMsg->GetLabel())
        m_foundMsg->SetLabel(statusText);
}

void wxRichTextAdvancedFindDialog::SetCurrentStyleText(const wxString& statusText)
{
    if (statusText != m_currentStyleMsg->GetLabel())
        m_currentStyleMsg->SetLabel(statusText);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedFindDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedFindDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedFindDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_FIND
 */

void wxRichTextAdvancedFindDialog::OnFindClick( wxCommandEvent& WXUNUSED(event) )
{
    if (wxGetKeyState(WXK_SHIFT))
        GoToProjectStart();

    Find();
}

void wxRichTextAdvancedFindDialog::Find()
{
    if (!FillData(false))
        return;

    OnFind(m_data);
}

bool wxRichTextAdvancedFindDialog::CanFind() const
{
    bool nothingToFind = (m_findComboBox->GetValue().IsEmpty() &&
        (0 == (m_data.m_flags & (wxRichTextFindReplace_SearchMask) & ~wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText)));

    return !nothingToFind;
}

// Calls OnReplace
void wxRichTextAdvancedFindDialog::Replace()
{
    if (!FillData(true))
        return;

    OnReplace(m_data);
}

// Calls OnReplaceAll
void wxRichTextAdvancedFindDialog::ReplaceAll()
{
    if (!FillData(true))
        return;

    OnReplaceAll(m_data);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_FIND
 */

void wxRichTextAdvancedFindDialog::OnFindUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsWorking() && CanFind());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE
 */

void wxRichTextAdvancedFindDialog::OnReplaceClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!FillData(true))
        return;

    OnReplace(m_data);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_REPLACE
 */

void wxRichTextAdvancedFindDialog::OnReplaceUpdate( wxUpdateUIEvent& event )
{
    if (IsWorking())
    {
        event.Enable(false);
        return;
    }
    
    bool nothingToFind = (m_findComboBox->GetValue().IsEmpty() &&
        (0 == (m_data.m_flags & wxRichTextFindReplace_SearchMask & ~wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText)));

    // We want to be able to replace with nothing
#if 0
    bool nothingToReplace = (m_replaceComboBox->GetValue().IsEmpty() &&
        (0 == (m_data.m_flags & wxRichTextFindReplace_ReplaceMask & ~wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceText)));
#endif

    event.Enable(!IsReadOnly() && !nothingToFind /* && !nothingToReplace */);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE_ALL
 */

void wxRichTextAdvancedFindDialog::OnReplaceAllClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!FillData(true))
        return;

    OnReplaceAll(m_data);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_REPLACE_ALL
 */

void wxRichTextAdvancedFindDialog::OnReplaceAllUpdate( wxUpdateUIEvent& event )
{
    if (IsWorking())
    {
        event.Enable(false);
        return;
    }
    
    OnReplaceUpdate(event);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxRichTextAdvancedFindDialog::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    if (IsWorking())
    {
        // Request stop
        Stop();
    }
    else
    {
        TransferDataFromWindow();
        Close(true);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindStyleClick( wxCommandEvent& WXUNUSED(event) )
{
    m_dialogHelper.AddAdditionalFindCriteria();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindResetClick( wxCommandEvent& WXUNUSED(event) )
{
    m_dialogHelper.ClearAdditionalFindCriteria();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceStyleClick( wxCommandEvent& WXUNUSED(event) )
{
    m_dialogHelper.AddAdditionalReplaceCriteria();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceResetClick( wxCommandEvent& WXUNUSED(event) )
{
    m_dialogHelper.ClearAdditionalReplaceCriteria();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_MORE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMoreClick( wxCommandEvent& WXUNUSED(event) )
{
    ShowMore(!m_showMore);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindResetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceResetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindReplaceCtrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindWholeWordsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_matchRegExCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindCtrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsWorking());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_MORE
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMoreUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsWorking());
}

/*
 * wxEVT_CLOSE_WINDOW event handler for ID_RICHTEXTADVANCEDFINDDIALOG
 */

void wxRichTextAdvancedFindDialog::OnCloseWindow( wxCloseEvent& event )
{
    if (IsWorking())
    {
        Stop();
    }
    else
        event.Skip();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_MENU_BUTTON
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindMenuButtonClick( wxCommandEvent& event )
{
    wxMenu* menu = new wxMenu;
    wxString showPresets(_("Show Presets"));
    if (GetShowPresets())
        showPresets = _("Hide Presets");

    menu->Append(wxID_RICHTEXTADVANCEDFIND_GO_TO_START, _("Go to Start"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SHOW_PRESETS, showPresets);
    menu->Append(wxID_RICHTEXTADVANCEDFIND_MANAGE_PRESETS, _("Manage Presets"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SAVE_TO_PRESET, _("Save to Preset"));
    if (HasFurtherOptions())
    {
        menu->AppendSeparator();
        menu->Append(wxID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS, _("Further Options..."));
    }
    PopupMenu(menu);
    delete menu;
}

// "..." menu commands
void wxRichTextAdvancedFindDialog::OnMenuShowPresets(wxCommandEvent& event)
{
    ShowPresets(!GetShowPresets());
}

void wxRichTextAdvancedFindDialog::OnMenuManagePresets(wxCommandEvent& event)
{
    ManagePresets();
}

void wxRichTextAdvancedFindDialog::OnMenuSavePreset(wxCommandEvent& event)
{
    if (!GetShowPresets())
        ShowPresets(true);

    if (GetPresets() && GetSource())
    {
        wxString collStr = m_presetsCtrl->GetCurrentCollection();
        wxString libStr = m_presetsCtrl->GetCurrentLibrary();
        int collIdx, libIdx;
        if (GetSource()->FindLibraryIndexes(collStr, libStr, collIdx, libIdx) && !GetSource()->IsReadOnly(collIdx))
        {
            TransferDataFromWindow();

            wxRichTextAdvancedFindPreset preset;
            preset.m_findData = GetData();
            wxRichTextAdvancedFindPresetDialog dialog;
            dialog.SetPreset(preset);
            if (GetSource())
                dialog.AddStyleNames(GetSource()->GetStyleSheet());
            dialog.Create(this);
            if (dialog.ShowModal() == wxID_OK)
            {
                GetPresets()->GetPresets().Add(dialog.GetPreset());

                wxString collStr = m_presetsCtrl->GetCurrentCollection();
                wxString libStr = m_presetsCtrl->GetCurrentLibrary();
                int collIdx, libIdx;
                if (GetSource() && GetSource()->FindLibraryIndexes(collStr, libStr, collIdx, libIdx))
                    GetSource()->LibraryModified(collIdx, libIdx);

                if (GetShowPresets())
                {
                    m_presetsCtrl->UpdateView();
                    m_presetsCtrl->SetSelection(int(GetPresets()->GetPresets().GetCount())-1);
                }
            }
        }
    }
    else
    {
        wxMessageBox(_("Please choose a preset library first."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
    }
}

void wxRichTextAdvancedFindDialog::OnMenuGoToStart(wxCommandEvent& event)
{
    GoToProjectStart();
}

void wxRichTextAdvancedFindDialog::OnPresetsSelected(wxCommandEvent& event)
{
    if (!GetPresets())
        return;
    int sel = event.GetSelection();
    if (sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        ApplyPreset(preset, false);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsDoubleClicked(wxCommandEvent& event)
{
    if (!GetPresets())
        return;

    int sel = event.GetSelection();
    if (sel != wxNOT_FOUND)
    {
        if (wxGetKeyState(WXK_SHIFT))
            GoToProjectStart();

        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        ApplyPreset(preset, true);
    }
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTADVANCEDFIND_PRESET_LIBRARIES
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindPresetLibrariesSelected( wxCommandEvent& event )
{
    if (!m_ignoreUpdates)
    {
        m_ignoreUpdates = true;

        m_presetLibrariesCtrl->ShowSelection(event.GetSelection());

        m_ignoreUpdates = false;
    }
}

/*
 * wxEVT_CONTEXT_MENU event handler for ID_RICHTEXTADVANCEDFIND_PRESET_LIST
 */

void wxRichTextAdvancedFindDialog::OnPresetsContextMenu( wxContextMenuEvent& event )
{
    if (GetPresets())
    {
        if (event.GetPosition() != wxDefaultPosition)
        {
            int idx = wxNOT_FOUND;
            wxSize sz = m_presetsCtrl->GetClientSize();
            wxPoint clientPos = m_presetsCtrl->ScreenToClient(event.GetPosition());
            if (clientPos.x >= 0 && clientPos.y >= 0 && clientPos.x < sz.x && clientPos.y < sz.y)
#if wxCHECK_VERSION(2,9,0)
                idx = m_presetsCtrl->VirtualHitTest(clientPos.y);
#else
                idx = m_presetsCtrl->HitTest(clientPos);
#endif
            if (idx != wxNOT_FOUND)
                m_presetsCtrl->SetSelection(idx);
        }
    }

    if (GetSource())
    {
        wxString collStr = m_presetsCtrl->GetCurrentCollection();
        wxString libStr = m_presetsCtrl->GetCurrentLibrary();
        int collIdx, libIdx;
        bool isReadOnly = false;
        if (GetSource()->FindLibraryIndexes(collStr, libStr, collIdx, libIdx) && GetSource()->IsReadOnly(collIdx))
            isReadOnly = true;

        wxMenu* menu = new wxMenu;

        menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_APPLY, _("Apply"));
        menu->AppendSeparator();
        menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND, _("Find"));
        menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND_FROM_START, _("Find from Start"));
        if (!IsReadOnly())
        {
            menu->AppendSeparator();
            menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL, _("Replace All"));
            menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL_FROM_START, _("Replace All from Start"));
        }
        menu->AppendSeparator();
        menu->AppendCheckItem(wxID_RICHTEXTADVANCEDFIND_PRESETS_SHOW_DETAILS, _("Show Details"));
        menu->Check(wxID_RICHTEXTADVANCEDFIND_PRESETS_SHOW_DETAILS, m_presetsCtrl->GetShowDetails());
        menu->AppendSeparator();
        menu->Append(wxID_RICHTEXTADVANCEDFIND_MANAGE_PRESETS, _("Manage Presets"));

        if (!isReadOnly)
        {
            menu->Append(wxID_RICHTEXTADVANCEDFIND_SAVE_TO_PRESET, _("Save to Preset"));
            menu->AppendSeparator();
            menu->Append(wxID_RICHTEXTADVANCEDFIND_PRESETS_EDIT, _("Edit"));
        }

        PopupMenu(menu);
        delete menu;
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsApply(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        ApplyPreset(preset, false);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsApplyUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

void wxRichTextAdvancedFindDialog::OnPresetsFind(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        ApplyPreset(preset, true);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsFindUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

void wxRichTextAdvancedFindDialog::OnPresetsFindFromStart(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        GoToProjectStart();
        ApplyPreset(preset, true);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsFindFromStartUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

void wxRichTextAdvancedFindDialog::OnPresetsReplaceAll(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        ApplyPresetReplaceAll(preset);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsReplaceAllUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

void wxRichTextAdvancedFindDialog::OnPresetsReplaceAllFromStart(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& preset(GetPresets()->GetPresets()[sel]);
        GoToProjectStart();
        ApplyPresetReplaceAll(preset);
    }
}

void wxRichTextAdvancedFindDialog::OnPresetsReplaceAllFromStartUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

void wxRichTextAdvancedFindDialog::OnPresetsShowDetails(wxCommandEvent& event)
{
    m_presetsCtrl->SetShowDetails(!m_presetsCtrl->GetShowDetails());
    m_presetsCtrl->UpdateView();
}

void wxRichTextAdvancedFindDialog::OnPresetsEdit(wxCommandEvent& event)
{
    int sel = m_presetsCtrl->GetSelection();
    if (GetPresets() && GetSource() && sel != wxNOT_FOUND)
    {
        const wxRichTextAdvancedFindPreset& existingPreset(GetPresets()->GetPresets()[sel]);

        wxRichTextAdvancedFindPreset preset(existingPreset);
        wxRichTextAdvancedFindPresetDialog dialog;
        dialog.SetPreset(preset);
        if (GetSource())
            dialog.AddStyleNames(GetSource()->GetStyleSheet());
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK && !(existingPreset == dialog.GetPreset()))
        {
            GetPresets()->GetPresets()[sel] = dialog.GetPreset();

            wxString collStr = m_presetsCtrl->GetCurrentCollection();
            wxString libStr = m_presetsCtrl->GetCurrentLibrary();
            int collIdx, libIdx;
            if (GetSource() && GetSource()->FindLibraryIndexes(collStr, libStr, collIdx, libIdx))
                GetSource()->LibraryModified(collIdx, libIdx);

            m_presetsCtrl->UpdateView();
            m_presetsCtrl->SetSelection(sel);
        }

    }
}

void wxRichTextAdvancedFindDialog::OnPresetsEditUpdate(wxUpdateUIEvent& event)
{
    event.Enable(GetPresets() && m_presetsCtrl->GetSelection() != wxNOT_FOUND);
}

/*!
 * wxRichTextAdvancedFindDialogHelperBase class declaration, with
 * functionality used by dialogs that edit search options
 */

IMPLEMENT_CLASS(wxRichTextAdvancedFindDialogHelperBase, wxEvtHandler)

BEGIN_EVENT_TABLE(wxRichTextAdvancedFindDialogHelperBase, wxEvtHandler)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterStyle)
    
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphStyle)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchListStyle)
    
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchBoxStyle)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceCharacterStyle)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceParagraphStyle)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceListStyle)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceBoxStyle)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_BUFFER
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_BUFFER, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceBuffer)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterAttributes)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphAttributes)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterAttributesPresent)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphAttributesPresent)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceCharacterAttributes)

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceParagraphAttributes)

    // wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuRemoveCharacterAttributes)

    // wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES, wxRichTextAdvancedFindDialogHelperBase::OnMenuRemoveParagraphAttributes)

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchPageBreak)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_PAGE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_PAGE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchNoPageBreak)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplacePageBreak)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoPageBreak)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchLineBreak)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_LINE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_LINE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachNoLineBreak)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_LINE_BREAK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_LINE_BREAK, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoLineBreak)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK, wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachBookmark)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_BOOKMARK
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_BOOKMARK, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoBookmark)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_URL
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_URL, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchURL)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_URL
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_URL, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoURL)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchImage)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchFootnote)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY, wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachIndexEntry)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchTable)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchBox)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCondition)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchComment)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchMediaObject)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchRule)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchSymbol)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceSymbol)
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_TAB
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_SEARCH_TAB, wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchTab)
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY
    EVT_MENU(wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY, wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceEmpty)

    EVT_MENU_RANGE(wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_START, wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_END, wxRichTextAdvancedFindDialogHelperBase::OnSearchCustomSymbol)
    EVT_MENU_RANGE(wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_START, wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_END, wxRichTextAdvancedFindDialogHelperBase::OnReplaceCustomSymbol)
END_EVENT_TABLE()

// Destructor
wxRichTextAdvancedFindDialogHelperBase::~wxRichTextAdvancedFindDialogHelperBase()
{
}

// Initialises member variables
void wxRichTextAdvancedFindDialogHelperBase::Init()
{
    m_dialog = NULL;
}

// Describe format/special search/replace options
void wxRichTextAdvancedFindDialogHelperBase::DescribeFormat()
{
    wxString searchFormatDescr = GetData()->GetOptionDescription(false);
    wxString replaceFormatDescr = GetData()->GetOptionDescription(true);
    
    GetAdvancedSearchCtrl()->SetValue(searchFormatDescr);
    GetAdvancedReplaceCtrl()->SetValue(replaceFormatDescr);
}


// Click on Add (Additional Find Critera)
void wxRichTextAdvancedFindDialogHelperBase::AddAdditionalFindCriteria()
{
    wxMenu* menu = new wxMenu;
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE, _("Character Style"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE, _("Paragraph Style"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE, _("List Style"));
#ifdef wxHAVE_RICHTEXT2
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE, _("Box Style"));
#endif
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES, _("Character Formatting"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES, _("Paragraph Formatting"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT, _("Character Formatting Present"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT, _("Paragraph Formatting Present"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK, _("Line Break"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK, _("Page Break"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_TAB, _("Tab Character"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL, _("Symbol"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK, _("Bookmark"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_URL, _("URL"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE, _("Image"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE, _("Footnote"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY, _("Index Entry"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT, _("Comment"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION, _("Condition"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT, _("Media Object"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE, _("Rule"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX, _("Box"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE, _("Table"));

    if (GetCustomData() && GetCustomData()->GetCustomSymbolCount() > 0)
    {
        wxMenu* customSymbolMenu = new wxMenu;
        size_t i;
        for (i = 0; i < GetCustomData()->GetCustomSymbolCount(); i++)
        {
            customSymbolMenu->Append(wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_START + i, GetCustomData()->GetCustomSymbolName(i));
        }
        menu->AppendSeparator();
        menu->AppendSubMenu(customSymbolMenu, _("More"));
    }
    
    m_dialog->PopupMenu(menu);
    
    delete menu;
}

// Click on Clear (Additional Find Critera)
void wxRichTextAdvancedFindDialogHelperBase::ClearAdditionalFindCriteria()
{
    GetData()->m_flags &= ~wxRichTextFindReplace_SearchMask;
    GetData()->m_objectFlags = 0;
    GetData()->m_searchCharacterAttr = wxRichTextAttr();
    GetData()->m_searchParagraphAttr = wxRichTextAttr();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    GetData()->m_searchParagraphAdvancedAttr = wxRichTextAdvancedAttr();
#endif
#if wxHAVE_RICHTEXT2
    GetData()->m_searchProperties.Clear();
#endif
    DescribeFormat();
}

// Click on Add (Additional Replace Critera)
void wxRichTextAdvancedFindDialogHelperBase::AddAdditionalReplaceCriteria()
{
    wxMenu* menu = new wxMenu;
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE, _("Character Style"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE, _("Paragraph Style"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE, _("List Style"));
#ifdef wxHAVE_RICHTEXT2
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE, _("Box Style"));
#endif
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES, _("Character Formatting"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES, _("Paragraph Formatting"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES, _("Remove Character Formatting"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES, _("Remove Paragraph Formatting"));
    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK, _("Page Break"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK, _("No Page Break"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL, _("Symbol"));
    menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY, _("Empty String"));

    if (wxRichTextAdvancedFindDialog::GetShowAdvancedOptions() & wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceBuffer)
    {
        menu->AppendSeparator();
        menu->Append(wxID_RICHTEXTADVANCEDFIND_REPLACE_BUFFER, _("Clipboard Contents"));
    }

    if (GetCustomData() && GetCustomData()->GetCustomSymbolCount() > 0)
    {
        wxMenu* customSymbolMenu = new wxMenu;
        size_t i;
        for (i = 0; i < GetCustomData()->GetCustomSymbolCount(); i++)
        {
            customSymbolMenu->Append(wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_START + i, GetCustomData()->GetCustomSymbolName(i));
        }
        menu->AppendSeparator();
        menu->AppendSubMenu(customSymbolMenu, _("More"));
    }
    
    m_dialog->PopupMenu(menu);
    
    delete menu;
}

// Click on Clear (Additional Replace Critera)
void wxRichTextAdvancedFindDialogHelperBase::ClearAdditionalReplaceCriteria()
{
    GetData()->m_flags &= ~wxRichTextFindReplace_ReplaceMask;
    GetData()->m_replaceCharacterAttr = wxRichTextAttr();
    GetData()->m_replaceParagraphAttr = wxRichTextAttr();
    GetData()->m_removeCharacterAttr = wxRichTextAttr();
    GetData()->m_removeParagraphAttr = wxRichTextAttr();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    GetData()->m_replaceParagraphAdvancedAttr = wxRichTextAdvancedAttr();
    GetData()->m_removeParagraphAdvancedAttr = wxRichTextAdvancedAttr();
#endif

    GetData()->m_advancedFlags &= ~wxRichTextFindReplace_AdvancedReplaceMask;

    DescribeFormat();
}

// Add/refresh style names from sheet
void wxRichTextAdvancedFindDialogHelperBase::AddStyleNames(wxRichTextStyleSheet* sheet)
{
    if (!sheet)
        return;

    m_paragraphStyles.Clear();
    m_characterStyles.Clear();
    m_listStyles.Clear();
    m_boxStyles.Clear();

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        m_paragraphStyles.Add(def->GetName());
    }
    m_paragraphStyles.Sort();

    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
        m_characterStyles.Add(def->GetName());
    }
    m_characterStyles.Sort();

    for (i = 0; i < sheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);
        m_listStyles.Add(def->GetName());
    }
    m_listStyles.Sort();
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
        m_boxStyles.Add(def->GetName());
    }
    m_boxStyles.Sort();
#endif

}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_searchCharacterStyle);

        wxArrayString styles = m_characterStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_searchCharacterStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterStyle;

            DescribeFormat();
        }
    }
    
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_searchParagraphStyle);
        dialog.SetStyleNames(m_paragraphStyles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_searchParagraphStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchListStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_searchListStyle);

        wxArrayString styles = m_listStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_searchListStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchListStyle;

            DescribeFormat();
        }
    }
    
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchBoxStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_searchBoxStyle);
        wxArrayString styles = m_boxStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_searchBoxStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchBoxStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceCharacterStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);

        dialog.SetStyleName(GetData()->m_replaceCharacterStyle);

        wxArrayString styles = m_characterStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_replaceCharacterStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceCharacterStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceParagraphStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_replaceParagraphStyle);
        dialog.SetStyleNames(m_paragraphStyles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_replaceParagraphStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceParagraphStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceListStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);

        dialog.SetStyleName(GetData()->m_replaceListStyle);

        wxArrayString styles = m_listStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_replaceListStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceListStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceBoxStyle(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextStyleSelectionDialog dialog(m_dialog);
        dialog.SetStyleName(GetData()->m_replaceBoxStyle);
        wxArrayString styles = m_boxStyles;
        styles.Insert(wxT("(none)"), 0);
        dialog.SetStyleNames(styles);

        if (dialog.ShowModal() == wxID_OK)
        {
            GetData()->m_replaceBoxStyle = dialog.GetStyleName();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceBoxStyle;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceBuffer(wxCommandEvent& WXUNUSED(event))
{
    {
        wxRichTextBuffer buffer;
        wxRichTextStyleSheet sheet;
        if (RichTextUtilities::PasteFromClipboard(buffer, sheet))
        {
            if (!GetData()->GetReplaceBuffer())
                GetData()->m_replaceBuffer = new wxRichTextBuffer;
            if (!GetData()->GetReplaceBufferStyleSheet())
                GetData()->m_replaceBufferStyleSheet = new wxRichTextStyleSheet;

            GetData()->m_replaceBuffer->wxRichTextParagraphLayoutBox::Copy(buffer);
            GetData()->m_replaceBufferStyleSheet->Copy(sheet);
            GetData()->m_replaceBuffer->SetStyleSheet(GetData()->m_replaceBufferStyleSheet);

            GetData()->m_advancedFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceBuffer;

            DescribeFormat();
        }
        else
        {
            wxMessageBox(_("Please copy data to the clipboard."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, m_dialog);
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT;
        wxRichTextFormattingDialog formatDlg(pages, m_dialog);
        wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
        formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

        formatDlg.SetAttributes(GetData()->m_searchCharacterAttr);

        if (formatDlg.ShowModal() == wxID_OK && !formatDlg.GetAttributes().IsDefault())
        {
            GetData()->m_searchCharacterAttr = formatDlg.GetAttributes();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_INDENTS_SPACING|wxRICHTEXT_FORMAT_TABS|wxRICHTEXT_FORMAT_BULLETS;
#ifdef wxHAVE_RICHTEXT2
        pages |= wxRICHTEXT_FORMAT_DROPCAPS;
        wxRichTextDropCapsPage::SetCharStyles(GetCharacterStyles());
#endif

        wxRichTextFormattingDialogEx formatDlg(pages, m_dialog);
        formatDlg.SetStyle(GetData()->m_searchParagraphAttr);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        formatDlg.SetAdvancedStyle(GetData()->m_searchParagraphAdvancedAttr);
#endif
        wxRichTextCustomColours customColours(& formatDlg);

        if (formatDlg.ShowModal() == wxID_OK && !(formatDlg.GetAttributes().IsDefault()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            && formatDlg.GetAdvancedAttributes().IsDefault()
#endif
            ))
        {
            GetData()->m_searchParagraphAttr = formatDlg.GetAttributes();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            GetData()->m_searchParagraphAdvancedAttr = formatDlg.GetAdvancedAttributes();
#endif
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCharacterAttributesPresent(wxCommandEvent& event)
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT;
        wxRichTextFormattingDialog formatDlg(pages, m_dialog);
        wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
        formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

        formatDlg.SetAttributes(GetData()->m_searchCharacterAttr);

        if (formatDlg.ShowModal() == wxID_OK && !formatDlg.GetAttributes().IsDefault())
        {
            GetData()->m_searchCharacterAttr = formatDlg.GetAttributes();
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterAttributesPresent;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchParagraphAttributesPresent(wxCommandEvent& event)
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_INDENTS_SPACING|wxRICHTEXT_FORMAT_TABS|wxRICHTEXT_FORMAT_BULLETS;
#ifdef wxHAVE_RICHTEXT2
        pages |= wxRICHTEXT_FORMAT_DROPCAPS;
        wxRichTextDropCapsPage::SetCharStyles(GetCharacterStyles());
#endif

        wxRichTextFormattingDialogEx formatDlg(pages, m_dialog);
        formatDlg.SetStyle(GetData()->m_searchParagraphAttr);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        formatDlg.SetAdvancedStyle(GetData()->m_searchParagraphAdvancedAttr);
#endif
        wxRichTextCustomColours customColours(& formatDlg);

        if (formatDlg.ShowModal() == wxID_OK && !(formatDlg.GetAttributes().IsDefault()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            && formatDlg.GetAdvancedAttributes().IsDefault()
#endif
            ))
        {
            GetData()->m_searchParagraphAttr = formatDlg.GetAttributes();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            GetData()->m_searchParagraphAdvancedAttr = formatDlg.GetAdvancedAttributes();
#endif
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphAttributesPresent;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceCharacterAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT;
        wxRichTextFormattingDialog formatDlg(pages, m_dialog);
        wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
        formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

        formatDlg.SetAttributes(GetData()->m_replaceCharacterAttr);

        if (formatDlg.ShowModal() == wxID_OK && !formatDlg.GetAttributes().IsDefault())
        {
            wxRichTextAttr attr(formatDlg.GetAttributes());
            GetData()->m_replaceCharacterAttr = attr;
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceCharacterAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceParagraphAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_INDENTS_SPACING|wxRICHTEXT_FORMAT_TABS|wxRICHTEXT_FORMAT_BULLETS;
#ifdef wxHAVE_RICHTEXT2
        pages |= wxRICHTEXT_FORMAT_DROPCAPS;
        wxRichTextDropCapsPage::SetCharStyles(GetCharacterStyles());
#endif

        wxRichTextFormattingDialogEx formatDlg(pages, m_dialog);
        formatDlg.SetStyle(GetData()->m_replaceParagraphAttr);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        formatDlg.SetAdvancedStyle(GetData()->m_replaceParagraphAdvancedAttr);
#endif
        wxRichTextCustomColours customColours(& formatDlg);

        if (formatDlg.ShowModal() == wxID_OK && !(formatDlg.GetAttributes().IsDefault()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            && formatDlg.GetAdvancedAttributes().IsDefault()
#endif
            ))
        {
            GetData()->m_replaceParagraphAttr = formatDlg.GetAttributes();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            GetData()->m_replaceParagraphAdvancedAttr = formatDlg.GetAdvancedAttributes();
#endif
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceParagraphAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuRemoveCharacterAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT;
        wxRichTextFormattingDialog formatDlg(pages, m_dialog);
        wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
        formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

        formatDlg.SetAttributes(GetData()->m_removeCharacterAttr);

        if (formatDlg.ShowModal() == wxID_OK && !formatDlg.GetAttributes().IsDefault())
        {
            wxRichTextAttr attr(formatDlg.GetAttributes());
            GetData()->m_removeCharacterAttr = attr;
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_RemoveCharacterAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES
void wxRichTextAdvancedFindDialogHelperBase::OnMenuRemoveParagraphAttributes(wxCommandEvent& WXUNUSED(event))
{
    {
        int pages = wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_INDENTS_SPACING|wxRICHTEXT_FORMAT_TABS|wxRICHTEXT_FORMAT_BULLETS;
#ifdef wxHAVE_RICHTEXT2
        pages |= wxRICHTEXT_FORMAT_DROPCAPS;
        wxRichTextDropCapsPage::SetCharStyles(GetCharacterStyles());
#endif

        wxRichTextFormattingDialogEx formatDlg(pages, m_dialog);
        formatDlg.SetStyle(GetData()->m_removeParagraphAttr);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        formatDlg.SetAdvancedStyle(GetData()->m_removeParagraphAdvancedAttr);
#endif
        wxRichTextCustomColours customColours(& formatDlg);

        if (formatDlg.ShowModal() == wxID_OK && !(formatDlg.GetAttributes().IsDefault()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            && formatDlg.GetAdvancedAttributes().IsDefault()
#endif
            ))
        {
            GetData()->m_removeParagraphAttr = formatDlg.GetAttributes();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            GetData()->m_removeParagraphAdvancedAttr = formatDlg.GetAdvancedAttributes();
#endif
            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_RemoveParagraphAttributes;

            DescribeFormat();
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchPageBreak(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_searchParagraphAttr.SetPageBreak(true);
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphAttributes;
        
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_PAGE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchNoPageBreak(wxCommandEvent& WXUNUSED(event))
{
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplacePageBreak(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags &= ~wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoPageBreak;
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplacePageBreak;
        
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoPageBreak(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags &= ~wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplacePageBreak;
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoPageBreak;
        
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchSymbol(wxCommandEvent& WXUNUSED(event))
{
    if (wxRichTextAdvancedFindDialog::GetCustomizations() && wxRichTextAdvancedFindDialog::GetCustomizations()->ImplementsSymbolPicker())
    {
        wxString symbol(wxT("*"));
        wxString fontName, normalFontName;
        if (wxRichTextAdvancedFindDialog::GetCustomizations()->ShowSymbolPicker(m_dialog, symbol, fontName, normalFontName))
        {
            bool success = true;
            wxString fontToFind;

            if (!fontName.IsEmpty())
            {
                wxString msg(wxString::Format(_("Also search for font '%s'?"), fontName.c_str()));
                int ans = wxMessageBox(msg, wxTheApp->GetAppName(), wxYES_NO|wxCANCEL|wxICON_QUESTION, m_dialog);
                if (ans == wxCANCEL)
                    success = false;
                else if (ans == wxYES)
                    fontToFind = fontName;
            }

            if (!success)
                return;

            wxString value = GetSearchCtrl()->GetValue();
            GetSearchCtrl()->SetValue(value + symbol);

            if (!fontToFind.IsEmpty())
            {
                GetData()->m_searchCharacterAttr.SetFontFaceName(fontToFind);
                GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterAttributes;

                DescribeFormat();
            }
        }
    }
    else
    {
        wxString currentFontName; // TODO
        wxSymbolPickerDialog dlg(wxT("*"), wxEmptyString, currentFontName, m_dialog);

        if (dlg.ShowModal() == wxID_OK)
        {
            if (dlg.HasSelection())
            {
                wxString symbol = dlg.GetSymbol();
                wxString value = GetSearchCtrl()->GetValue();
                GetSearchCtrl()->SetValue(value + symbol);
            }
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}
        
// wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceSymbol(wxCommandEvent& WXUNUSED(event))
{
    if (wxRichTextAdvancedFindDialog::GetCustomizations() && wxRichTextAdvancedFindDialog::GetCustomizations()->ImplementsSymbolPicker())
    {
        wxString symbol(wxT("*"));
        wxString fontName, normalFontName;
        if (wxRichTextAdvancedFindDialog::GetCustomizations()->ShowSymbolPicker(m_dialog, symbol, fontName, normalFontName))
        {
            bool success = true;
            wxString fontToApply;

            if (!fontName.IsEmpty())
            {
                wxString msg(wxString::Format(_("Also apply font '%s'?"), fontName.c_str()));
                int ans = wxMessageBox(msg, wxTheApp->GetAppName(), wxYES_NO|wxCANCEL|wxICON_QUESTION, m_dialog);
                if (ans == wxCANCEL)
                    success = false;
                else if (ans == wxYES)
                    fontToApply = fontName;
            }

            if (!success)
                return;

            wxString value = GetReplaceCtrl()->GetValue();
            GetReplaceCtrl()->SetValue(value + symbol);

            if (!fontToApply.IsEmpty())
            {
                GetData()->m_replaceCharacterAttr.SetFontFaceName(fontToApply);
                GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceCharacterAttributes;

                DescribeFormat();
            }
        }
    }
    else
    {
        wxString currentFontName; // TODO
        wxSymbolPickerDialog dlg(wxT("*"), wxEmptyString, currentFontName, m_dialog);

        if (dlg.ShowModal() == wxID_OK)
        {
            if (dlg.HasSelection())
            {
                wxString symbol = dlg.GetSymbol();
                wxString value = GetReplaceCtrl()->GetValue();
                GetReplaceCtrl()->SetValue(value + symbol);
            }
        }
    }
    // This must be done after the modal dialog has closed and been deleted,
    // or the modeless find dialog gets hidden behind the main window on Mac/Cocoa.
    m_dialog->Raise();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchLineBreak(wxCommandEvent& WXUNUSED(event))
{
    wxString value = GetSearchCtrl()->GetValue();
    GetSearchCtrl()->SetValue(value + wxT("~{linebreak}"));
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchTab(wxCommandEvent& WXUNUSED(event))
{
    wxString value = GetSearchCtrl()->GetValue();
    GetSearchCtrl()->SetValue(value + wxT("~{tab}"));
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_LINE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachNoLineBreak(wxCommandEvent& WXUNUSED(event))
{
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_LINE_BREAK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoLineBreak(wxCommandEvent& WXUNUSED(event))
{
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceEmpty(wxCommandEvent& event)
{
    GetReplaceCtrl()->SetValue(wxT("~{empty}"));
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachBookmark(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchBookmark;

#if wxHAVE_RICHTEXT2
    wxString value = wxGetTextFromUser(wxString(_("Bookmark")) + wxT(": (") + _("Leave empty to find all objects") + wxT(")"), wxTheApp->GetAppName(), wxEmptyString, m_dialog);

    if (!value.IsEmpty())
        wxMakeBookmarkValid(value);

    GetData()->m_searchProperties.SetProperty(wxT("bookmark-name"), value);
#endif

    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_BOOKMARK
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoBookmark(wxCommandEvent& WXUNUSED(event))
{
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_URL
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchURL(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchURL;

#if wxHAVE_RICHTEXT2
    wxString value = wxGetTextFromUser(wxString(_("URL")) + wxT(": (") + _("Leave empty to find all objects") + wxT(")"), wxTheApp->GetAppName(), wxEmptyString, m_dialog);
    GetData()->m_searchProperties.SetProperty(wxT("url-name"), value);
#endif

    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_URL
void wxRichTextAdvancedFindDialogHelperBase::OnMenuReplaceNoURL(wxCommandEvent& WXUNUSED(event))
{
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchImage(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectImage;
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchFootnote(wxCommandEvent& WXUNUSED(event))
{
    wxArrayString footnoteTypesTranslated;
    footnoteTypesTranslated.Add(_("All"));
    footnoteTypesTranslated.Add(_("Footnote"));
    footnoteTypesTranslated.Add(_("Endnote"));
    footnoteTypesTranslated.Add(_("Auto"));

    wxArrayString footnoteTypesInternal;
    footnoteTypesInternal.Add(wxT("all"));
    footnoteTypesInternal.Add(wxT("footnote"));
    footnoteTypesInternal.Add(wxT("endnote"));
    footnoteTypesInternal.Add(wxT("auto"));

    wxSingleChoiceDialog dialog(m_dialog, _("Choose the kind of footnote to find"), wxTheApp->GetAppName(), footnoteTypesTranslated);
    if (dialog.ShowModal() == wxID_OK)
    {
        int sel = dialog.GetSelection();
        if (sel != -1)
        {
            wxString footnoteType = footnoteTypesInternal[sel];
            wxString footnoteTypeTranslated = footnoteTypesTranslated[sel];

            GetData()->m_searchProperties.SetProperty(wxT("footnote-type"), footnoteType);
            GetData()->m_searchProperties.SetProperty(wxT("footnote-type-translated"), footnoteTypeTranslated);

            GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
            GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectFootnote;

            DescribeFormat();
        }
    }
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSeachIndexEntry(wxCommandEvent& WXUNUSED(event))
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectIndexEntry;
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchTable(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectTable;
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchBox(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectBox;
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchCondition(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectCondition;

#if wxHAVE_RICHTEXT2
    wxString value = wxGetTextFromUser(wxString(_("Condition")) + wxT(": (") + _("Leave empty to find all objects") + wxT(")"), wxTheApp->GetAppName(), wxEmptyString, m_dialog);
    GetData()->m_searchProperties.SetProperty(wxT("condition-tag"), value);
#endif

    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchComment(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectComment;

#if wxHAVE_RICHTEXT2
    wxString value = wxGetTextFromUser(wxString(_("Tag")) + wxT(": (") + _("Leave empty to find all objects") + wxT(")"), wxTheApp->GetAppName(), wxEmptyString, m_dialog);
    GetData()->m_searchProperties.SetProperty(wxT("comment-tag"), value);
#endif

    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchMediaObject(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectMediaObject;
    DescribeFormat();
}

// wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE
void wxRichTextAdvancedFindDialogHelperBase::OnMenuSearchRule(wxCommandEvent& event)
{
    GetData()->m_flags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects;
    GetData()->m_objectFlags |= wxRichTextAdvancedFindData::wxRichTextFindReplace_ObjectRule;
    DescribeFormat();
}

// Custom
void wxRichTextAdvancedFindDialogHelperBase::OnSearchCustomSymbol(wxCommandEvent& event)
{
    int i = event.GetId() - wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_START;
    if (i >= 0 && i < (int) GetCustomData()->GetCustomSymbolCount())
    {
        wxString value1 = GetCustomData()->GetCustomSymbolValue(i);
        wxString value = GetSearchCtrl()->GetValue();
        GetSearchCtrl()->SetValue(value + value1);
    }
}

void wxRichTextAdvancedFindDialogHelperBase::OnReplaceCustomSymbol(wxCommandEvent& event)
{
    int i = event.GetId() - wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_START;
    if (i >= 0 && i < (int) GetCustomData()->GetCustomSymbolCount())
    {
        wxString value1 = GetCustomData()->GetCustomSymbolValue(i);
        wxString value = GetReplaceCtrl()->GetValue();
        GetReplaceCtrl()->SetValue(value + value1);
    }
}

/*!
 * wxRichTextAdvancedFindDialogHelper implements the helper for this particular
 * find dialog.
 */

IMPLEMENT_CLASS(wxRichTextAdvancedFindDialogHelper, wxRichTextAdvancedFindDialogHelperBase)

void wxRichTextAdvancedFindDialogHelper::SetFindDialog(wxRichTextAdvancedFindDialog* dialog)
{
    m_findDialog = dialog; m_dialog = dialog;
}

// Get the find data
wxRichTextAdvancedFindData* wxRichTextAdvancedFindDialogHelper::GetData()
{
    return & m_findDialog->GetData();
}
    
// Get custom find data such as extra symbols
wxRichTextAdvancedFindCustomData* wxRichTextAdvancedFindDialogHelper::GetCustomData()
{
    return & m_findDialog->GetCustomData();
}

// Gets the search control
wxComboBox* wxRichTextAdvancedFindDialogHelper::GetSearchCtrl()
{
    return m_findDialog->m_findComboBox;
}

// Gets the replace control
wxComboBox* wxRichTextAdvancedFindDialogHelper::GetReplaceCtrl()
{
    return m_findDialog->m_replaceComboBox;
}

// Gets the advanced search control
wxTextCtrl* wxRichTextAdvancedFindDialogHelper::GetAdvancedSearchCtrl()
{
    return m_findDialog->m_findExtraCtrl;
}

// Gets the advanced replace control
wxTextCtrl* wxRichTextAdvancedFindDialogHelper::GetAdvancedReplaceCtrl()
{
    return m_findDialog->m_replaceExtraCtrl;
}

// Find preset

void wxRichTextAdvancedFindPreset::Init()
{
    m_enabled = true;
    m_errorLevel = 3; // Proof by default
}

void wxRichTextAdvancedFindPreset::Copy(const wxRichTextAdvancedFindPreset& preset)
{
    m_findData = preset.m_findData;
    m_enabled = preset.m_enabled;
    m_name = preset.m_name;
    m_description = preset.m_description;
    m_furtherDetails = preset.m_furtherDetails;
    //m_groups = preset.m_groups;
    m_errorLevel = preset.m_errorLevel;
    m_message = preset.m_message;
}

bool wxRichTextAdvancedFindPreset::operator==(const wxRichTextAdvancedFindPreset& preset) const
{
    if (!(m_findData == preset.m_findData))
        return false;

    return (
        m_enabled == preset.m_enabled &&
        m_name == preset.m_name &&
        m_description == preset.m_description &&
        m_furtherDetails == preset.m_furtherDetails &&
        //m_groups == preset.m_groups &&
        m_errorLevel == preset.m_errorLevel &&
        m_message == preset.m_message
            );
}

// Get 'name' which is taken from the actual name, and the content to be found
wxString wxRichTextAdvancedFindPreset::GetEffectiveName() const
{
    wxString name(GetName());
    wxString find(m_findData.m_searchText);
    find.Trim(true); find.Trim(false);

    wxString replace(m_findData.m_searchText);
    wxString findOptions(m_findData.GetOptionDescription(false));
    //wxString replaceOptions(m_findData.GetOptionDescription(true));

    wxString text;
    if (!name.IsEmpty())
        text << name;

    wxString secondPart;

    if (!find.IsEmpty() && find != name)
        secondPart << find;

    if (!findOptions.IsEmpty())
    {
        if (!secondPart.IsEmpty())
            secondPart << wxT(" ");
        secondPart << findOptions;
    }

    if (!secondPart.IsEmpty())
    {
        if (!text.IsEmpty())
            text << wxT(": ");
        text << secondPart;
    }

    return text;
}

// Get HTML for this item
wxString wxRichTextAdvancedFindPreset::GetHTML(bool verbose) const
{
    wxString html;

    html << wxT("<html><head><meta charset=\"UTF-8\"></head><body leftmargin=2 topmargin=2 rightmargin=2 bottommargin=2>");

    html << wxT("<p>");
    html << wxT("<font color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"") << wxHtmlListBoxEx::GetFontSizeSpec() << wxT(">");

    wxString summary(GetEffectiveName());

    DataUtilities::ConvertTextToHTML(summary);

    html << summary;

    if (!IsEnabled())
    {
        if (UIUtilities::UsingDarkTheme())
            html << wxT(" (") << _("disabled") << wxT(")");
        else
            html << wxT(" <font color=\"#B0B0B0\">(") << _("disabled") << wxT(")</font>");
    }

    if (verbose)
    {
        wxString details;

        if (!GetMessage().IsEmpty())
            details = GetMessage();
        if (!GetFurtherDetails().IsEmpty())
        {
            if (!details.IsEmpty())
                details << wxT(" ");
            details << GetFurtherDetails();
        }
        if (!GetDescription().IsEmpty() && details.IsEmpty())
            details = GetDescription();

        if (!details.IsEmpty())
        {
            html << wxT("<br>");
            html << wxT("<font size=-1 color=\"");
            if (UIUtilities::UsingDarkTheme())
                html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
            else
                html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
            html << wxT("\">");

            wxString descr(details);
            DataUtilities::ConvertTextToHTML(details);

            html << descr;
            html << wxT("</font>");
        }
    }

    html << wxT("</font>");
    html << wxT("</p>");
    html << wxT("</body></html>");

    return html;
}

bool wxRichTextAdvancedFindPreset::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    // Preset

    helper.Write(m_name, wxT("name"));
    if (!m_description.IsEmpty())
        helper.Write(m_description, wxT("description"));
    if (!m_furtherDetails.IsEmpty())
        helper.Write(m_furtherDetails, wxT("details"));
    //helper.Write(m_groups, wxT("groups"));
    if (!m_message.IsEmpty())
        helper.Write(m_message, wxT("message"));
    helper.Write(m_enabled, wxT("enabled"));
    helper.Write(m_errorLevel, wxT("error-level"));

    // Find data

    helper.Write(m_findData.m_flags, wxT("flags"));
    helper.Write(m_findData.m_advancedFlags, wxT("advanced-flags"));
    helper.Write(m_findData.m_objectFlags, wxT("object-flags"));
    helper.Write(m_findData.m_matchCase, wxT("match-case"));
    helper.Write(m_findData.m_matchWholeWord, wxT("match-whole-word"));
    helper.Write(m_findData.m_matchRegEx, wxT("match-regex"));
    helper.Write(m_findData.m_matchAccents, wxT("match-accents"));
    helper.Write(m_findData.m_promptToSearchInNextDocument, wxT("prompt-next-doc"));
    helper.Write(m_findData.m_autoFindNext, wxT("auto-find-next"));
    helper.Write(m_findData.m_takeFindTextFromSelection, wxT("take-find-text-from-selection"));

    helper.Write(m_findData.m_searchText, wxT("search-text"));
    helper.Write(m_findData.m_replaceText, wxT("replace-text"));

    if (!m_findData.m_searchCharacterStyle.IsEmpty())
        helper.Write(m_findData.m_searchCharacterStyle, wxT("search-char-style"));
    if (!m_findData.m_searchParagraphStyle.IsEmpty())
        helper.Write(m_findData.m_searchParagraphStyle, wxT("search-para-style"));
    if (!m_findData.m_searchListStyle.IsEmpty())
        helper.Write(m_findData.m_searchListStyle, wxT("search-list-style"));
    if (!m_findData.m_searchBoxStyle.IsEmpty())
        helper.Write(m_findData.m_searchBoxStyle, wxT("search-box-style"));

    if (!m_findData.m_replaceCharacterStyle.IsEmpty())
        helper.Write(m_findData.m_replaceCharacterStyle, wxT("replace-char-style"));
    if (!m_findData.m_replaceParagraphStyle.IsEmpty())
        helper.Write(m_findData.m_replaceParagraphStyle, wxT("replace-para-style"));
    if (!m_findData.m_replaceListStyle.IsEmpty())
        helper.Write(m_findData.m_replaceListStyle, wxT("replace-list-style"));
    if (!m_findData.m_replaceBoxStyle.IsEmpty())
        helper.Write(m_findData.m_replaceBoxStyle, wxT("replace-box-style"));

    if (!m_findData.m_searchCharacterAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_searchCharacterAttr), wxT("search-char-attributes"));

    if (!m_findData.m_searchParagraphAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_searchParagraphAttr), wxT("search-para-attributes"));

    if (!m_findData.m_replaceCharacterAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_replaceCharacterAttr), wxT("replace-char-attributes"));

    if (!m_findData.m_replaceParagraphAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_replaceParagraphAttr), wxT("replace-para-attributes"));

    if (!m_findData.m_removeCharacterAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_removeCharacterAttr), wxT("remove-char-attributes"));

    if (!m_findData.m_removeParagraphAttr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_findData.m_removeParagraphAttr), wxT("remove-para-attributes"));

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (!m_findData.m_searchParagraphAdvancedAttr.IsDefault())
        helper.Write(RichTextUtilities::AdvancedAttributesToHexString(m_findData.m_searchParagraphAdvancedAttr), wxT("search-para-advanced-attributes"));
    if (!m_findData.m_replaceParagraphAdvancedAttr.IsDefault())
        helper.Write(RichTextUtilities::AdvancedAttributesToHexString(m_findData.m_replaceParagraphAdvancedAttr), wxT("replace-para-advanced-attributes"));
    if (!m_findData.m_removeParagraphAdvancedAttr.IsDefault())
        helper.Write(RichTextUtilities::AdvancedAttributesToHexString(m_findData.m_removeParagraphAdvancedAttr), wxT("remove-para-advanced-attributes"));
#endif

    // No, now global app variables
#if 0
     helper.Write(m_findData.m_documentsToIncludeTags, wxT("documents-to-include-tags"));
     helper.Write(m_findData.m_documentsToExcludeTags, wxT("documents-to-exclude-tags"));
#endif

    if (m_findData.m_replaceBuffer && m_findData.m_replaceBuffer->GetChildren().GetCount() > 0)
    {
        wxRichTextBinaryStorage storage;
        if (storage.FromBuffer(* m_findData.m_replaceBuffer, true /* include style sheet */))
        {
            wxString hex = storage.ToHexString();
            if (!hex.IsEmpty())
            {
                helper.Write(hex, wxT("replace-buffer"));
            }
        }
    }

    size_t i;
    for (i = 0; i < m_findData.m_searchProperties.GetCount(); i++)
    {
        wxVariant var(m_findData.m_searchProperties.GetProperties()[i]);
        var.SetName(wxString(wxT("property-")) + var.GetName());
        helper.Write(var);
    }

    helper.WriteEnd();

    return true;
}

bool wxRichTextAdvancedFindPreset::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name.Find(wxT("property-")) == 0)
        {
            name.Replace(wxT("property-"), wxEmptyString);
            variant.SetName(name);
            m_findData.m_searchProperties.GetProperties().Add(variant);
        }
        else if (name == wxT("name"))
            m_name = variant.GetString();
        else if (name == wxT("description"))
            m_description = variant.GetString();
        else if (name == wxT("details"))
            m_furtherDetails = variant.GetString();
#if 0
        else if (name == wxT("groups"))
            m_groups = variant.GetString();
#endif
        else if (name == wxT("message"))
            m_message = variant.GetString();
        else if (name == wxT("enabled"))
            m_enabled = variant.GetBool();
        else if (name == wxT("error-level"))
            m_errorLevel = (int) variant.GetLong();
        else if (name == wxT("flags"))
            m_findData.m_flags = variant.GetLong();
        else if (name == wxT("advanced-flags"))
            m_findData.m_advancedFlags = variant.GetLong();
        else if (name == wxT("object-flags"))
            m_findData.m_objectFlags = variant.GetLong();
        else if (name == wxT("match-case"))
            m_findData.m_matchCase = variant.GetBool();
        else if (name == wxT("match-whole-word"))
            m_findData.m_matchWholeWord = variant.GetBool();
        else if (name == wxT("match-regex"))
            m_findData.m_matchRegEx = variant.GetBool();
        else if (name == wxT("match-accents"))
            m_findData.m_matchAccents = variant.GetBool();
        else if (name == wxT("prompt-next-doc"))
            m_findData.m_promptToSearchInNextDocument = variant.GetBool();
        else if (name == wxT("auto-find-next"))
            m_findData.m_autoFindNext = variant.GetBool();
        else if (name == wxT("take-find-text-from-selection"))
            m_findData.m_takeFindTextFromSelection = variant.GetBool();
        else if (name == wxT("search-text"))
            m_findData.m_searchText = variant.GetString();
        else if (name == wxT("replace-text"))
            m_findData.m_replaceText = variant.GetString();
        else if (name == wxT("search-char-style"))
            m_findData.m_searchCharacterStyle = variant.GetString();
        else if (name == wxT("search-para-style"))
            m_findData.m_searchParagraphStyle = variant.GetString();
        else if (name == wxT("search-list-style"))
            m_findData.m_searchListStyle = variant.GetString();
        else if (name == wxT("search-box-style"))
            m_findData.m_searchBoxStyle = variant.GetString();
        else if (name == wxT("replace-char-style"))
            m_findData.m_replaceCharacterStyle = variant.GetString();
        else if (name == wxT("replace-para-style"))
            m_findData.m_replaceParagraphStyle = variant.GetString();
        else if (name == wxT("replace-list-style"))
            m_findData.m_replaceListStyle = variant.GetString();
        else if (name == wxT("replace-box-style"))
            m_findData.m_replaceBoxStyle = variant.GetString();
        else if (name == wxT("search-char-attributes"))
            m_findData.m_searchCharacterAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("search-para-attributes"))
            m_findData.m_searchParagraphAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("replace-char-attributes"))
            m_findData.m_replaceCharacterAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("replace-para-attributes"))
            m_findData.m_replaceParagraphAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("remove-char-attributes"))
            m_findData.m_removeCharacterAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("remove-para-attributes"))
            m_findData.m_removeParagraphAttr = RichTextUtilities::HexStringToAttributes(variant.GetString());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        else if (name == wxT("search-para-advanced-attributes"))
            m_findData.m_searchParagraphAdvancedAttr = RichTextUtilities::HexStringToAdvancedAttributes(variant.GetString());
        else if (name == wxT("replace-para-advanced-attributes"))
            m_findData.m_replaceParagraphAdvancedAttr = RichTextUtilities::HexStringToAdvancedAttributes(variant.GetString());
        else if (name == wxT("remove-para-advanced-attributes"))
            m_findData.m_removeParagraphAdvancedAttr = RichTextUtilities::HexStringToAdvancedAttributes(variant.GetString());
#endif
#if 0
        else if (name == wxT("documents-to-include-tags"))
            m_findData.m_documentsToIncludeTags = variant.GetString();
        else if (name == wxT("documents-to-exclude-tags"))
            m_findData.m_documentsToExcludeTags = variant.GetString();
#endif

        else if (name == wxT("replace-buffer"))
        {
            wxString hex = variant.GetString();
            if (!hex.IsEmpty())
            {
                wxRichTextBinaryStorage storage;
                if (storage.FromHexString(hex))
                {
                    if (!m_findData.m_replaceBuffer)
                        m_findData.m_replaceBuffer = new wxRichTextBuffer;
                    if (!m_findData.m_replaceBufferStyleSheet)
                        m_findData.m_replaceBufferStyleSheet = new wxRichTextStyleSheet;
                    m_findData.m_replaceBuffer->SetStyleSheet(m_findData.m_replaceBufferStyleSheet);

                    storage.ToBuffer(* m_findData.m_replaceBuffer, true /* include style sheet */);
                }
            }
        }

        variant.MakeNull();
    }
    return true;
}

// Exception

void wxRichTextAdvancedFindException::Init()
{
    m_matchCase = false;
    m_wholeParagraph = true;
}

void wxRichTextAdvancedFindException::Copy(const wxRichTextAdvancedFindException& ex)
{
    m_presetName = ex.m_presetName;
    m_text = ex.m_text;
    m_matchCase = ex.m_matchCase;
    m_wholeParagraph = ex.m_wholeParagraph;
}

bool wxRichTextAdvancedFindException::operator==(const wxRichTextAdvancedFindException& ex) const
{
    return (
        m_presetName == ex.m_presetName &&
        m_text == ex.m_text &&
        m_matchCase == ex.m_matchCase &&
        m_wholeParagraph == ex.m_wholeParagraph
        );
}

// Get HTML for this item
wxString wxRichTextAdvancedFindException::GetHTML(bool verbose) const
{
    wxString html;

    html << wxT("<html><head><meta charset=\"UTF-8\"></head><body leftmargin=2 topmargin=2 rightmargin=2 bottommargin=2>");

    html << wxT("<p>");
    html << wxT("<font") << wxHtmlListBoxEx::GetFontSizeSpec() << wxT(">");
    wxString summary;
    if (GetPresetName() == wxT("spelling") && !GetText().IsEmpty())
    {
        summary = GetText();
    }
    else
    {
        summary = GetPresetName();
    }

    DataUtilities::ConvertTextToHTML(summary);

    html << summary;

    //if (verbose)
    if (!(GetPresetName() == wxT("spelling") && !GetText().IsEmpty()))
    {
        wxString details;

        if (!GetText().IsEmpty())
        {
            details = GetText();
            if (details.Length() > 150)
            {
                details = details.Left(150);
                details << wxT("...");
            }
        }

        if (!details.IsEmpty())
        {
            html << wxT("<br>");
            html << wxT("<font size=-1 color=\"");
            if (UIUtilities::UsingDarkTheme())
                html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
            else
                html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
            html << wxT("\">");

            wxString descr(details);
            DataUtilities::ConvertTextToHTML(details);

            html << descr;
            html << wxT("</font>");
        }
    }

    html << wxT("</font>");
    html << wxT("</p>");
    html << wxT("</body></html>");

    return html;
}

bool wxRichTextAdvancedFindException::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_presetName, wxT("preset-name"));
    helper.Write(m_text, wxT("text"));
    helper.Write(m_matchCase, wxT("match-case"));
    helper.Write(m_wholeParagraph, wxT("whole-paragraph"));

    helper.WriteEnd();

    return true;
}

bool wxRichTextAdvancedFindException::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("preset-name"))
            m_presetName = variant.GetString();
        else if (name == wxT("text"))
            m_text = variant.GetString();
        else if (name == wxT("match-case"))
            m_matchCase = variant.GetBool();
        else if (name == wxT("whole-paragraph"))
            m_wholeParagraph = variant.GetBool();

        variant.MakeNull();
    }
    return true;
}

WX_DEFINE_OBJARRAY(wxRichTextAdvancedFindPresetArray)
WX_DEFINE_OBJARRAY(wxRichTextAdvancedFindExceptionArray)
WX_DEFINE_OBJARRAY(wxRichTextAdvancedFindPresetsArray)

void wxRichTextAdvancedFindPresets::Init()
{
}

void wxRichTextAdvancedFindPresets::Copy(const wxRichTextAdvancedFindPresets& presets)
{
    m_presets = presets.m_presets;
    m_exceptions = presets.m_exceptions;
    m_name = presets.m_name;
}

bool wxRichTextAdvancedFindPresets::operator==(const wxRichTextAdvancedFindPresets& presets) const
{
    if ((m_presets.GetCount() != presets.m_presets.GetCount()) ||
        (m_exceptions.GetCount() != presets.m_exceptions.GetCount()) ||
        (m_name != presets.m_name))
        return false;

    size_t i;
    for (i = 0; i < m_presets.GetCount(); i++)
    {
        if (!(m_presets[i] == presets.m_presets[i]))
            return false;
    }

    for (i = 0; i < m_exceptions.GetCount(); i++)
    {
        if (!(m_exceptions[i] == presets.m_exceptions[i]))
            return false;
    }

    return true;
}

// Process the text for all presets, to prepare for matching.
void wxRichTextAdvancedFindPresets::ProcessText(bool isReplace)
{
    wxLogNull logNull;
    size_t i;
    for (i = 0; i < GetPresets().GetCount(); i++)
    {
        GetPresets()[i].GetFindData().ProcessText(isReplace);
    }
}

// Process the text for a single preset, to prepare for matching.
void wxRichTextAdvancedFindPresets::ProcessText(wxRichTextAdvancedFindPreset& preset, bool isReplace)
{
    wxLogNull logNull;
    preset.GetFindData().ProcessText(isReplace);
}

int wxRichTextAdvancedFindPresets::FindByEffectiveName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetPresets().GetCount(); i++)
    {
        wxString n(GetPresets()[i].GetEffectiveName());
        if (name == n)
            return (int) i;
    }
    return -1;
}

int wxRichTextAdvancedFindPresets::FindByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetPresets().GetCount(); i++)
    {
        wxString n(GetPresets()[i].GetName());
        if (name == n)
            return (int) i;
    }
    return -1;
}

int wxRichTextAdvancedFindPresets::FindExceptionByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetExceptions().GetCount(); i++)
    {
        wxString n(GetExceptions()[i].GetPresetName());
        if (name == n)
            return (int) i;
    }
    return -1;
}

int wxRichTextAdvancedFindPresets::FindExceptionByText(const wxString& text) const
{
    size_t i;
    for (i = 0; i < GetExceptions().GetCount(); i++)
    {
        if (GetExceptions()[i].GetText() == text)
            return (int) i;
    }
    return -1;
}

// Find exception
int wxRichTextAdvancedFindPresets::FindExceptionByContent(const wxRichTextAdvancedFindException& ex) const
{
    size_t i;
    for (i = 0; i < GetExceptions().GetCount(); i++)
    {
        if (GetExceptions()[i] == ex)
            return (int) i;
    }
    return -1;
}

// Find all preset names (name or effective name)
wxArrayString wxRichTextAdvancedFindPresets::FindPresetNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < GetPresets().GetCount(); i++)
    {
        wxString n(GetPresets()[i].GetName());
        if (n.IsEmpty())
            n = GetPresets()[i].GetEffectiveName();
        if (!n.IsEmpty())
            arr.Add(n);
    }
    return arr;
}

// Compare two items
int wxCMPFUNC_CONV wxRichTextAdvancedFindPresets::SortComparison(wxRichTextAdvancedFindPreset** item1, wxRichTextAdvancedFindPreset** item2)
{
    wxString str1((*item1)->GetEffectiveName());
    wxString str2((*item2)->GetEffectiveName());
    return str1.Cmp(str2);
}

// Compare two exception items
int wxCMPFUNC_CONV wxRichTextAdvancedFindPresets::ExceptionSortComparison(wxRichTextAdvancedFindException** item1, wxRichTextAdvancedFindException** item2)
{
    wxString str1((*item1)->GetPresetName() + (*item1)->GetText());
    wxString str2((*item2)->GetPresetName() + (*item2)->GetText());
    return str1.Cmp(str2);
}

// Sort the items by name
void wxRichTextAdvancedFindPresets::Sort()
{
    m_presets.Sort(wxRichTextAdvancedFindPresets::SortComparison);
}

// Sort the items by name
void wxRichTextAdvancedFindPresets::SortExceptions()
{
    m_exceptions.Sort(wxRichTextAdvancedFindPresets::ExceptionSortComparison);
}

bool wxRichTextAdvancedFindPresets::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_presets.GetCount(), wxT("preset-count"));
    helper.Write((int) m_exceptions.GetCount(), wxT("exception-count"));
    helper.Write(m_name, wxT("name"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_presets.GetCount(); i++)
    {
        m_presets[i].Write(stream, dataStream);
    }
    for (i = 0; i < m_exceptions.GetCount(); i++)
    {
        m_exceptions[i].Write(stream, dataStream);
    }

    return true;
}

bool wxRichTextAdvancedFindPresets::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    int count = 0;
    int exceptionCount = 0;
    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("preset-count"))
            count = (int) variant.GetLong();
        else if (name == wxT("exception-count"))
            exceptionCount = (int) variant.GetLong();
        else if (name == wxT("name"))
            m_name = variant.GetString();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        m_presets.Add(wxRichTextAdvancedFindPreset());
        m_presets[i].Read(stream, dataStream);
    }

    for (i = 0; i < exceptionCount; i++)
    {
        m_exceptions.Add(wxRichTextAdvancedFindException());
        m_exceptions[i].Read(stream, dataStream);
    }

    return true;
}

// TODO: read/write a unique string so can test file is valid first

bool wxRichTextAdvancedFindPresets::Write(const wxString& filename) const
{
    wxFileOutputStream fStream(filename);
    if (fStream.IsOk())
    {
        wxDataOutputStream dataStream(fStream);
        return Write(fStream, dataStream);
    }
    else
        return false;
}

bool wxRichTextAdvancedFindPresets::Read(const wxString& filename)
{
    wxFileInputStream fStream(filename);
    if (fStream.IsOk())
    {
        Clear();
        wxDataInputStream dataStream(fStream);
        return Read(fStream, dataStream);
    }
    else
        return false;
}

bool wxRichTextAdvancedFindPresets::Merge(const wxString& filename)
{
    wxFileInputStream fStream(filename);
    if (fStream.IsOk())
    {
        wxDataInputStream dataStream(fStream);
        return Read(fStream, dataStream);
    }
    else
        return false;
}

bool wxRichTextAdvancedFindPresets::MatchesException(const wxString& wholeParagraphText, const wxString& fragmentText, wxRichTextAdvancedFindPresetCollectionSource& source, wxStringMatch& match, const wxRichTextAdvancedFindPreset& preset)
{
    bool success = false;
    int collCount = (int) source.GetCollectionCount();

    // Check for exceptions.
    int c, l, e;
    for (c = 0; c < collCount; c++)
    {
        wxString categoryName = source.GetCollectionCategory(c);

        int libCount = source.GetLibraryCount(c);
        for (l = 0; l < libCount; l++)
        {
            wxRichTextAdvancedFindPresets* exceptionPresets = source.GetLibrary(c, l);
            if (exceptionPresets)
            {
                wxString libName = categoryName + wxT("/") + exceptionPresets->GetName();
                if (match.Matches(libName))
                {
                    for (e = 0; e < (int) exceptionPresets->GetExceptions().GetCount(); e++)
                    {
                        const wxRichTextAdvancedFindException& ex(exceptionPresets->GetExceptions()[e]);
                        if (ex.GetPresetName() == preset.GetName() || ex.GetPresetName() == preset.GetEffectiveName()
                            || ex.GetText().IsEmpty() /* using preset name instead */)
                        {
                            wxString exText;
                            if (ex.GetText().IsEmpty())
                                exText = ex.GetPresetName();
                            else
                                exText = ex.GetText();
                            if (ex.GetWholeParagraph())
                            {
                                if (ex.GetMatchCase())
                                    success = wholeParagraphText.Cmp(exText) == 0;
                                else
                                    success = wholeParagraphText.CmpNoCase(exText) == 0;
                            }
                            else
                            {
                                if (ex.GetMatchCase())
                                    success = fragmentText.Cmp(exText) == 0;
                                else
                                    success = fragmentText.CmpNoCase(exText) == 0;
                            }
                        }
                        if (success)
                            break;
                    }
                }
            }
        }
        if (success)
            break;
    }
    return success;
}

// Find and replace preset collection

void wxRichTextAdvancedFindPresetCollection::Init()
{
}

void wxRichTextAdvancedFindPresetCollection::Copy(const wxRichTextAdvancedFindPresetCollection& coll)
{
    m_presetsCollection = coll.m_presetsCollection;
}

bool wxRichTextAdvancedFindPresetCollection::operator==(const wxRichTextAdvancedFindPresetCollection& coll) const
{
    if (m_presetsCollection.GetCount() != coll.m_presetsCollection.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_presetsCollection.GetCount(); i++)
    {
        if (!(m_presetsCollection[i] == coll.m_presetsCollection[i]))
            return false;
    }
    
    return true;
}

bool wxRichTextAdvancedFindPresetCollection::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_presetsCollection.GetCount(), wxT("collection-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_presetsCollection.GetCount(); i++)
    {
        m_presetsCollection[i].Write(stream, dataStream);
    }

    return true;
}

bool wxRichTextAdvancedFindPresetCollection::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    int count = 0;
    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("collection-count"))
            count = (int) variant.GetLong();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        m_presetsCollection.Add(wxRichTextAdvancedFindPresets());
        m_presetsCollection[i].Read(stream, dataStream);
    }

    return true;
}

bool wxRichTextAdvancedFindPresetCollection::Write(const wxString& filename) const
{
    wxFileOutputStream fStream(filename);
    if (fStream.IsOk())
    {
        wxDataOutputStream dataStream(fStream);
        dataStream << wxString(wxT("JUTOHPRESETSFILE"));
        return Write(fStream, dataStream);
    }
    else
        return false;
}

bool wxRichTextAdvancedFindPresetCollection::Read(const wxString& filename)
{
    wxFileInputStream fStream(filename);
    if (fStream.IsOk())
    {
        Clear();

        wxDataInputStream dataStream(fStream);

        wxString versionSymbol;
        dataStream >> versionSymbol;

        if (!versionSymbol.Matches(wxT("*JUTOHPRESETSFILE*")))
        {
            wxLogMessage(_("Sorry, unrecognised document format %s."), versionSymbol.c_str());
            return false;
        }

        return Read(fStream, dataStream);
    }
    else
        return false;
}

bool wxRichTextAdvancedFindPresetCollection::Merge(const wxString& filename)
{
    wxFileInputStream fStream(filename);
    if (fStream.IsOk())
    {
        wxRichTextAdvancedFindPresetCollection coll;
        wxDataInputStream dataStream(fStream);

        wxString versionSymbol;
        dataStream >> versionSymbol;

        if (!versionSymbol.Matches(wxT("*PRESETSFILE*")))
        {
            wxLogMessage(_("Sorry, unrecognised document format %s."), versionSymbol.c_str());
            return false;
        }

        if (Read(fStream, dataStream))
        {
            // Assuming not overriding existing ones
            size_t i;
            for (i = 0; i < coll.GetPresetsCollection().GetCount(); i++)
            {
                const wxRichTextAdvancedFindPresets& presets(coll.GetPresetsCollection()[i]);
                int existingIdx = FindByName(presets.GetName());
                if (existingIdx == wxNOT_FOUND)
                {
                    GetPresetsCollection().Add(presets);
                }
            }
            return true;
        }
        else
            return false;
    }
    else
        return false;
}

int wxRichTextAdvancedFindPresetCollection::FindByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetPresetsCollection().GetCount(); i++)
    {
        if (GetPresetsCollection()[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

// Find all the library names
wxArrayString wxRichTextAdvancedFindPresetCollection::GetLibraryNames() const
{
    wxArrayString names;
    size_t i;
    for (i = 0; i < GetPresetsCollection().GetCount(); i++)
    {
        names.Add(GetPresetsCollection()[i].GetName());
    }
    return names;
}

/*!
 * wxRichTextAdvancedFindPresetListBox class
 */

IMPLEMENT_CLASS(wxRichTextAdvancedFindPresetListBox, wxHtmlListBoxEx)

BEGIN_EVENT_TABLE(wxRichTextAdvancedFindPresetListBox, wxHtmlListBoxEx)
END_EVENT_TABLE()

wxRichTextAdvancedFindPresetListBox::wxRichTextAdvancedFindPresetListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBoxEx(parent, id, pos, size, style)
{
    m_source = NULL;
    m_libraryChoice = NULL;
    m_showDetails = false;
}

wxRichTextAdvancedFindPresetListBox::~wxRichTextAdvancedFindPresetListBox()
{
}

/// Returns the HTML for this item
wxString wxRichTextAdvancedFindPresetListBox::OnGetItem(size_t n) const
{
    wxString str;
    wxRichTextAdvancedFindPresets* presets = GetPresets();

    if (presets && (n < (size_t) presets->GetPresets().GetCount()))
    {
        wxRichTextAdvancedFindPreset& item = presets->GetPresets()[n];
        str = item.GetHTML(GetShowDetails());
    }
    return str;
}

wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetListBox::GetPresets() const
{
    if (m_source && !m_currentCollection.IsEmpty() && !m_currentLibrary.IsEmpty())
        return m_source->FindLibrary(m_currentCollection, m_currentLibrary);
    return NULL;
}

/// Updates the list, for example if the results changed
void wxRichTextAdvancedFindPresetListBox::UpdateView()
{
    wxRichTextAdvancedFindPresets* presets = GetPresets();

    if (presets)
        SetItemCount(presets->GetPresets().GetCount());
    else
        SetItemCount(0);
    RefreshAll();
}

/*!
 * wxRichTextAdvancedFindExceptionListBox class
 */

IMPLEMENT_CLASS(wxRichTextAdvancedFindExceptionListBox, wxRichTextAdvancedFindPresetListBox)

BEGIN_EVENT_TABLE(wxRichTextAdvancedFindExceptionListBox, wxRichTextAdvancedFindPresetListBox)
END_EVENT_TABLE()

wxRichTextAdvancedFindExceptionListBox::wxRichTextAdvancedFindExceptionListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxRichTextAdvancedFindPresetListBox(parent, id, pos, size, style)
{
}

// Returns the HTML for this item
wxString wxRichTextAdvancedFindExceptionListBox::OnGetItem(size_t n) const
{
    wxString str;
    wxRichTextAdvancedFindPresets* presets = GetPresets();

    if (presets && (n < (size_t) presets->GetExceptions().GetCount()))
    {
        wxRichTextAdvancedFindException& item = presets->GetExceptions()[n];
        // Currently GetShowDetails() does nothing
        str = item.GetHTML(GetShowDetails());
    }
    return str;
}

// Updates the list, for example if the results changed
void wxRichTextAdvancedFindExceptionListBox::UpdateView()
{
    wxRichTextAdvancedFindPresets* presets = GetPresets();

    if (presets)
        SetItemCount(presets->GetExceptions().GetCount());
    else
        SetItemCount(0);
    RefreshAll();
}

IMPLEMENT_CLASS(wxRichTextAdvancedFindPresetLibraryChoice, wxChoice)

wxRichTextAdvancedFindPresetLibraryChoice::wxRichTextAdvancedFindPresetLibraryChoice(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style): wxChoice(parent, id, pos, size, choices, style)
{
    m_presetListBox = NULL;
}

wxRichTextAdvancedFindPresetLibraryChoice::~wxRichTextAdvancedFindPresetLibraryChoice()
{
}

// Shows the selection
void wxRichTextAdvancedFindPresetLibraryChoice::ShowSelection(int sel)
{
    if (GetPresetListBox() && GetPresetListBox()->GetSource())
    {
        int collIdx, libIdx;
        if (GetPresetListBox()->GetSource()->GetCollectionAndLibrary(sel, collIdx, libIdx))
        {
            wxString collName, libName;
            if (GetPresetListBox()->GetSource()->FindLibraryNames(collIdx, libIdx, collName, libName))
            {
                GetPresetListBox()->SetCurrentCollection(collName);
                GetPresetListBox()->SetCurrentLibrary(libName);
                GetPresetListBox()->UpdateView();
            }
        }
    }
}

// Update selection from the current library in the listbox, and possibly, fill the choices
void wxRichTextAdvancedFindPresetLibraryChoice::UpdateView(bool fillList)
{
    if (m_presetListBox && m_presetListBox->GetSource())
    {
        if (fillList)
        {
            Freeze();

            Clear();

            int collectionCount = (int) m_presetListBox->GetSource()->GetCollectionCount();
            int c;
            for (c = 0; c < collectionCount; c++)
            {
                wxRichTextAdvancedFindPresetCollection* collection = m_presetListBox->GetSource()->GetCollection(c);
                wxASSERT(collection != NULL);
                if (collection)
                {
                    wxString categoryName = m_presetListBox->GetSource()->GetCollectionCategory(c);

                    int libraryCount = (int) collection->GetPresetsCollection().GetCount();
                    int l;
                    for (l = 0; l < libraryCount; l++)
                    {
                        wxRichTextAdvancedFindPresets* library = & collection->GetPresetsCollection()[l];

                        wxString name = wxGetTranslation(categoryName);
                        name += wxT("/");
                        name += library->GetName();

                        Append(name);
                    }
                }
            }

            Thaw();

            int collectionIdx = -1, libraryIdx = -1;
            if (m_presetListBox->GetSource()->FindLibraryIndexes(m_presetListBox->GetCurrentCollection(), m_presetListBox->GetCurrentLibrary(),
                collectionIdx, libraryIdx))
            {
                int overallIdx = m_presetListBox->GetSource()->GetOverallLibraryIdx(collectionIdx, libraryIdx);
                if (overallIdx != -1 && overallIdx >= 0 && overallIdx < (int) GetCount())
                {
                    SetSelection(overallIdx);
                    ShowSelection(overallIdx);
                    return;
                }
            }

            // No selection yet
            if (GetCount() > 0)
            {
                SetSelection(0);
                ShowSelection(0);
            }
        }
    }
}

// The global collection source, set and destroyed by the application.
wxRichTextAdvancedFindPresetCollectionSource* wxRichTextAdvancedFindPresetCollectionSource::ms_collectionSource = NULL;

// Returns the number of libraries in the collection.
int wxRichTextAdvancedFindPresetCollectionSource::GetLibraryCount(int coll) const
{
    wxRichTextAdvancedFindPresetCollection* collection = GetCollection(coll);
    if (collection)
        return (int) collection->GetPresetsCollection().GetCount();
    return 0;
}

// Can return NULL, if a particular library is not available.
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetCollectionSource::GetLibrary(int collection, int library) const
{
    wxRichTextAdvancedFindPresetCollection* coll = GetCollection(collection);

    if (coll && library >= 0 && library < (int) coll->GetPresetsCollection().GetCount())
        return & coll->GetPresetsCollection()[library];
    else
        return NULL;
}

// Find library by collection category and library name, i.e. independent of position in
// collection.
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetCollectionSource::FindLibrary(const wxString& categoryName, const wxString& libraryName) const
{
    wxArrayString arr(GetAvailableCategories());
    int idx = arr.Index(categoryName);
    if (idx != wxNOT_FOUND)
    {
        wxRichTextAdvancedFindPresetCollection* coll = GetCollection(idx);
        int idx2 = coll->FindByName(libraryName);
        if (idx2 != wxNOT_FOUND)
            return & coll->GetPresetsCollection()[idx2];
    }
    return NULL;
}

bool wxRichTextAdvancedFindPresetCollectionSource::FindLibraryIndexes(const wxString& categoryName, const wxString& libraryName, int& collection, int& library) const
{
    wxArrayString arr(GetAvailableCategories());
    collection = arr.Index(categoryName);
    if (collection != wxNOT_FOUND)
    {
        wxRichTextAdvancedFindPresetCollection* coll = GetCollection(collection);
        if (coll)
        {
            library = coll->FindByName(libraryName);
            if (library != wxNOT_FOUND)
                return true;
        }
    }
    return false;
}

bool wxRichTextAdvancedFindPresetCollectionSource::FindLibraryNames(int collection, int library, wxString& categoryName, wxString& libraryName) const
{
    categoryName = GetCollectionCategory(collection);

    wxRichTextAdvancedFindPresets* presets = GetLibrary(collection, library);
    if (presets)
    {
        libraryName = presets->GetName();
        return true;
    }
    return false;
}

// Find the category for the given library
wxString wxRichTextAdvancedFindPresetCollectionSource::FindCategory(wxRichTextAdvancedFindPresets* lib) const
{
    int count = GetCollectionCount();
    int i;
    for (i = 0; i < count; i++)
    {
        int libCount = GetLibraryCount(i);
        int j;
        for (j = 0; j < libCount; j++)
        {
            wxRichTextAdvancedFindPresets* presets = GetLibrary(i, j);
            if (presets == lib)
                return GetCollectionCategory(i);
        }
    }
    return wxEmptyString;
}

// Returns a category name for the given collection, for example "Global" or "Project"
wxString wxRichTextAdvancedFindPresetCollectionSource::GetCollectionCategory(int n) const
{
    wxArrayString arr(GetAvailableCategories());
    if (arr.GetCount() > 0 && n < (int) arr.GetCount())
        return arr[n];
    else
        return wxEmptyString;
}

// Find the collection and library indices for the given overall library number
bool wxRichTextAdvancedFindPresetCollectionSource::GetCollectionAndLibrary(int overallLibrary, int& collection, int& library) const
{
    int collectionCount = (int) GetCollectionCount();
    int c;
    int libCount = 0;
    for (c = 0; c < collectionCount; c++)
    {
        wxRichTextAdvancedFindPresetCollection* coll = GetCollection(c);
        wxASSERT(coll != NULL);
        if (coll)
        {
            int libraryCount = (int) coll->GetPresetsCollection().GetCount();
            int l;
            for (l = 0; l < libraryCount; l++)
            {
                if (libCount == overallLibrary)
                {
                    collection = c;
                    library = l;

                    return true;
                }

                libCount ++;
            }
        }
    }
    return false;
}    

// Find the overall listbox index for the given collection and library indices
int wxRichTextAdvancedFindPresetCollectionSource::GetOverallLibraryIdx(int collection, int library) const
{
    int collectionCount = (int) GetCollectionCount();
    int c;
    int libCount = -1;
    for (c = 0; c < collectionCount; c++)
    {
        wxRichTextAdvancedFindPresetCollection* coll = GetCollection(c);
        wxASSERT(coll != NULL);
        if (coll)
        {
            int libraryCount = (int) coll->GetPresetsCollection().GetCount();
            int l;
            for (l = 0; l < libraryCount; l++)
            {
                libCount ++;

                if (c == collection && l == library)
                    return libCount;
            }
        }
    }

    return -1;
}

// Find the library for the given selection
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetCollectionSource::FindLibrary(int overallLibrary) const
{
    int collection = 0;
    int library = 0;
    if (GetCollectionAndLibrary(overallLibrary, collection, library))
    {
        wxRichTextAdvancedFindPresetCollection* coll = GetCollection(collection);
        if (coll && library < (int) coll->GetPresetsCollection().GetCount())
        {
            return & coll->GetPresetsCollection()[library];
        }
    }
    return NULL;
}

// UI helper to help fill a listbox or combobox with library names
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetCollectionSource::FillLibraries(wxControl* presetLibraryCtrl, wxRichTextAdvancedFindPresets* libraryToSelect)
{
    wxComboBox* comboBox = wxDynamicCast(presetLibraryCtrl, wxComboBox);
    wxListBox* listBox = wxDynamicCast(presetLibraryCtrl, wxListBox);

    if (!comboBox && !listBox)
        return NULL;

    if (comboBox)
        comboBox->Clear();
    else if (listBox)
        listBox->Clear();

    int sel = -1;
    int overallLibCount = 0;
    wxRichTextAdvancedFindPresets* selLibrary = NULL;

    int collectionCount = (int) GetCollectionCount();
    int c;
    for (c = 0; c < collectionCount; c++)
    {
        wxRichTextAdvancedFindPresetCollection* collection = GetCollection(c);
        wxASSERT(collection != NULL);
        if (collection)
        {
            wxString categoryName = GetCollectionCategory(c);

            int libraryCount = (int) collection->GetPresetsCollection().GetCount();
            int l;
            for (l = 0; l < libraryCount; l++)
            {
                wxRichTextAdvancedFindPresets* library = & collection->GetPresetsCollection()[l];

                if (libraryToSelect == library)
                {
                    sel = overallLibCount;
                    selLibrary = library;
                }

                wxString name = wxGetTranslation(categoryName);
                name += wxT("/");
                name += library->GetName();

                if (comboBox)
                    comboBox->Append(name);
                else if (listBox)
                    listBox->Append(name);

                overallLibCount ++;
            }
        }
    }

    if (sel == -1 && overallLibCount > 0)
    {
        sel = 0;
        selLibrary = FindLibrary(sel);
    }

    if (sel != -1)
    {
        if (comboBox)
            comboBox->SetSelection(sel);
        else if (listBox)
            listBox->SetSelection(sel);
        return selLibrary;
    }
    else
    {
        return NULL;
    }
}

// Returns the category/library names that are included by the given pattern.
wxArrayString wxRichTextAdvancedFindPresetCollectionSource::FindMatchingLibraries(const wxString& pattern) const
{
    wxArrayString arr;

    // Match libary name against pipe-separated patterns
    wxStringMatch match(pattern, wxT("|"), true /* ignore spaces */);

    int collCount = GetCollectionCount();
    int coll, lib;
    for (coll = 0; coll < collCount; coll++)
    {
        wxString categoryName = GetCollectionCategory(coll);

        int libCount = GetLibraryCount(coll);
        for (lib = 0; lib < libCount; lib++)
        {
            wxRichTextAdvancedFindPresets* presets = GetLibrary(coll, lib);
            if (presets)
            {
                wxString libName = categoryName + wxT("/") + presets->GetName();
                if (match.Matches(libName))
                {
                    arr.Add(libName);
                }
            }
        }
    }
    return arr;
}

// Find all the library names
wxArrayString wxRichTextAdvancedFindPresetCollectionSource::GetLibraryNames() const
{
    wxArrayString arr;

    int c;
    for (c = 0; c < GetCollectionCount(); c++)
    {
        wxString category = GetCollectionCategory(c);

        int l;
        for (l = 0; l < GetLibraryCount(c); l++)
        {
            wxRichTextAdvancedFindPresets* presets = GetLibrary(c, l);
            if (presets)
                arr.Add(category + wxT("/") + presets->GetName());
        }
    }
    return arr;
}

// Fill a hash map with preset names if the preset is found in exceptions.
// This will allow us to quickly determine whether it's worth checking a preset
// for exceptions.
void wxRichTextAdvancedFindPresetCollectionSource::FillExceptionPresetHashMap(wxStringMatch& match, wxGeneralPurposeStringHashMap& hashMap)
{
    hashMap.clear();

    int collCount = (int) GetCollectionCount();

    int c, l, e;
    for (c = 0; c < collCount; c++)
    {
        wxString categoryName = GetCollectionCategory(c);

        int libCount = GetLibraryCount(c);
        for (l = 0; l < libCount; l++)
        {
            wxRichTextAdvancedFindPresets* exceptionPresets = GetLibrary(c, l);
            if (exceptionPresets)
            {
                wxString libName = categoryName + wxT("/") + exceptionPresets->GetName();
                if (match.Matches(libName))
                {
                    for (e = 0; e < (int) exceptionPresets->GetExceptions().GetCount(); e++)
                    {
                        const wxRichTextAdvancedFindException& ex(exceptionPresets->GetExceptions()[e]);
                        wxString presetName(ex.GetPresetName());
                        // If there is no text, it means that we're just using preset name for exception text
                        if (ex.GetText().IsEmpty())
                            presetName = wxT("***EMPTYNAME***");
                        if (hashMap.find(presetName) == hashMap.end())
                        {
                            hashMap[presetName] = presetName;
                        }
                    }
                }
            }
        }
    }
}

// Does this preset have exceptions we should check?
bool wxRichTextAdvancedFindPresetCollectionSource::HasExceptions(const wxRichTextAdvancedFindPreset& preset, const wxGeneralPurposeStringHashMap& hashMap)
{
    // If there was no associated preset with an exception, we will need to check this whole collection.
    if (hashMap.find(wxT("***EMPTYNAME***")) != hashMap.end())
        return true;

    return ((hashMap.find(preset.GetName()) != hashMap.end()) || hashMap.find(preset.GetEffectiveName()) != hashMap.end());
}

/*
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFindCtrlEnter( wxCommandEvent& event )
{
#ifdef __WXMAC__
    if (wxGetKeyState(WXK_SHIFT))
        GoToProjectStart();

    Find();    
#endif

    // This causes Enter to then be processed by the Find dialog, which causes to Finds in succession.
    //event.Skip();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFurtherOptionsClick( wxCommandEvent& event )
{
    if (HasFurtherOptions())
        OnFurtherOptions(m_data);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS
 */

void wxRichTextAdvancedFindDialog::OnRichtextadvancedfindFurtherOptionsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(HasFurtherOptions());
}

#endif
    // wxHAVE_RICHTEXT2
