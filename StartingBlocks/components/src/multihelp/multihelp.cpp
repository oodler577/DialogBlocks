/////////////////////////////////////////////////////////////////////////////
// Name:        multihelp.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     02/08/2007 11:23:55
// RCS-ID:
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if wxUSE_UXTHEME && defined(__WXMSW__)
#include "wx/msw/uxtheme.h"
#endif

#include "multihelp/multihelp.h"

#include "uiutils/checktreectrl.h"
#include "datautils/datautils.h"
#include "wx/arrimpl.cpp"

// Default icon
// #include "search/bitmaps/notebook16x16.xpm"

////@begin XPM images
////@end XPM images


WX_DEFINE_OBJARRAY(wxMultiHelpSearchCategories);
WX_DEFINE_OBJARRAY(wxMultiHelpSearchItems);

/*!
 * wxMultiHelpSearchItem
 */

/// Initialise
void wxMultiHelpSearchItem::Init()
{
    m_clientData = NULL;
    m_displayIndex = -1;
    m_matchFlags = 0;
    m_ordering = 0;
    m_score = 0;
    m_handler = NULL;
}

/// Copy
void wxMultiHelpSearchItem::Copy(const wxMultiHelpSearchItem& item)
{
    m_id = item.m_id;
    m_ordering = item.m_ordering;
    m_score = item.m_score;
    m_matchFlags = item.m_matchFlags;
    m_displayIndex = item.m_displayIndex;
    m_summary = item.m_summary;
    m_searchText = item.m_searchText;
    m_category = item.m_category;
    m_subcategory = item.m_subcategory;
    m_creationDate = item.m_creationDate;
    m_clientData = item.m_clientData;
    m_handler = item.m_handler;
    m_cachedListHtml = item.m_cachedListHtml;
    m_extraInfo = item.m_extraInfo;
}

/// Equality
bool wxMultiHelpSearchItem::operator== (const wxMultiHelpSearchItem& item) const
{
    return (
        m_id == item.m_id &&
        m_matchFlags == item.m_matchFlags &&
        m_ordering == item.m_ordering &&
        m_score == item.m_score &&
        m_summary == item.m_summary &&
        m_extraInfo == item.m_extraInfo &&
        m_searchText == item.m_searchText &&
        m_subcategory == item.m_subcategory &&
        m_clientData == item.m_clientData
        );
}

/*!
 * wxMultiHelpSearchCategory
 */

/// Initialise
void wxMultiHelpSearchCategory::Init()
{
    m_active = true;
}

/// Copy
void wxMultiHelpSearchCategory::Copy(const wxMultiHelpSearchCategory& category)
{
    ClearSubcategories();

    m_active = category.m_active;
    m_name = category.m_name;
    m_subcategories = category.m_subcategories;
    m_subcategoriesActive = category.m_subcategoriesActive;
}

static bool wxArrayIntEq(const wxArrayInt& arr1, const wxArrayInt& arr2)
{
    if (arr1.GetCount() != arr2.GetCount())
        return false;
    for (size_t i = 0; i < arr1.GetCount(); i++)
    {
        if (arr1[i] != arr2[i])
            return false;
    }
    return true;
}

/// Equality
bool wxMultiHelpSearchCategory::operator ==(const wxMultiHelpSearchCategory& category) const
{
    return (m_active == category.m_active && m_name == category.m_name && m_subcategories == category.m_subcategories && wxArrayIntEq(m_subcategoriesActive, category.m_subcategoriesActive));
}

bool wxMultiHelpSearchCategory::GetSubcategoryActive(const wxString& name) const
{
    int idx = FindSubcategory(name);
    if (idx != -1)
        return (m_subcategoriesActive[idx] != 0);
    else
        return false;
}

/// Add a subcategory
void wxMultiHelpSearchCategory::AddSubcategory(const wxString& name, bool active)
{
    m_subcategories.Add(name);
    m_subcategoriesActive.Add(active ? 1 : 0);
}

/// Remove a subcategory
void wxMultiHelpSearchCategory::RemoveSubcategory(const wxString& name)
{
    int idx = FindSubcategory(name);
    if (idx != -1)
    {
        m_subcategories.RemoveAt(idx);
        m_subcategoriesActive.RemoveAt(idx);
    }
}

/// Clear subcategories
void wxMultiHelpSearchCategory::ClearSubcategories()
{
    m_subcategories.Clear();
    m_subcategoriesActive.Clear();
}

/// Find the index for the given category name
int wxMultiHelpSearchCategory::FindSubcategory(const wxString& name) const
{
    int i;
    for (i = 0; i < (int) m_subcategories.GetCount(); i++)
    {
        if (m_subcategories[i] == name)
            return i;
    }
    return -1;
}

/*!
 * wxMultiHelpHandler
 */

IMPLEMENT_CLASS(wxMultiHelpHandler, wxObject)

/// Initialise
void wxMultiHelpHandler::Init()
{
    // m_dialog = NULL;
}

/// Initialize the handler categories etc. according to the current data. This might be called
/// just before showing the dialog, for example, or if the application indicates that a refresh
/// is in order. By default, the categories/subcategories are filled by enumerating them.
void wxMultiHelpHandler::Initialize()
{
    ClearCategories();

    wxArrayString categories;
    EnumerateCategories(categories);

    int i;
    for (i = 0; i < (int) categories.GetCount(); i++)
    {
        wxArrayString subcategories;
        EnumerateSubcategories(categories[i], subcategories);

        wxMultiHelpSearchCategory category(categories[i]);
        int j;
        for (j = 0; j < (int) subcategories.GetCount(); j++)
        {
            category.AddSubcategory(subcategories[j], GetDefaultSubcategoryState(categories[i], subcategories[j]));
        }

        AddCategory(category);
    }
}

wxMultiHelpSearchCategory* wxMultiHelpHandler::FindCategory(const wxString& categoryName) const
{
    int i;
    for (i = 0; i < (int) m_categories.GetCount(); i++)
    {
        if (m_categories[i].GetName() == categoryName)
            return & m_categories[i];
    }
    return NULL;
}

/// Activate/deactive the given category (e.g. Name in the Characters table).
bool wxMultiHelpHandler::ActivateCategory(const wxString& categoryName, bool active)
{
    wxMultiHelpSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        category->SetActive(active);
        return true;
    }
    else
        return false;

}

/// Activate/deactive given subcategory (e.g. Name in the Characters table).
/// By default it'll change the m_subcategories array
bool wxMultiHelpHandler::ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool active)
{
    wxMultiHelpSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        int idx = category->FindSubcategory(subcategoryName);
        if (idx != -1)
        {
            category->SetSubcategoryActive((size_t) idx, active);
            return true;
        }
    }
    return false;
}

/// Get the active status of the given category
bool wxMultiHelpHandler::GetCategoryActive(const wxString& categoryName)
{
    wxMultiHelpSearchCategory* category = FindCategory(categoryName);
    if (category)
        return category->GetActive();
    else
        return false;
}

/// Get the active status of the given category + subcategory
bool wxMultiHelpHandler::GetSubcategoryActive(const wxString& categoryName, const wxString& subcategoryName)
{
    wxMultiHelpSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        int idx = category->FindSubcategory(subcategoryName);
        if (idx != -1)
        {
            return category->GetSubcategoryActive((size_t) idx);
        }
    }
    return false;
}

// Gets HTML summary to put in a list box item.
// A default implementation. For further possibilities, see e.g. richtextsymbolhighlighting.cpp.
wxString wxMultiHelpHandler::GetShortItemSummary(const wxMultiHelpSearchItem& item)
{
    wxString str = item.GetSummary();
    DataUtilities::ConvertTextToHTML(str);
    return str;
}

/*!
 * wxMultiHelpManager
 */

void wxMultiHelpManager::Init()
{
    m_searchFlags = 0;
    m_config = NULL;
    m_optionsPath = wxT("MultiHelpOptions");
}

/// Find search handler
wxMultiHelpHandler* wxMultiHelpManager::FindSearchHandler(const wxString& name)
{
    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxMultiHelpHandler* handler = GetSearchHandler(i);
        if (handler->GetName() == name)
            return handler;
    }

    return NULL;
}

/// Find search handler that handles the given category
wxMultiHelpHandler* wxMultiHelpManager::FindSearchHandlerForCategory(const wxString& categoryName)
{
    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxMultiHelpHandler* handler = GetSearchHandler(i);
        if (handler->Handles(categoryName))
            return handler;
    }

    return NULL;
}

/// Clear search handlers
void wxMultiHelpManager::ClearSearchHandlers()
{
    m_searchHandlers.DeleteContents(true);
    m_searchHandlers.Clear();
    m_searchHandlers.DeleteContents(false);
}

static wxMultiHelpManager* s_manager = NULL;
static int wxCMPFUNC_CONV wxMultiHelpManagerSortComparison(wxMultiHelpSearchItem** item1, wxMultiHelpSearchItem **item2)
{
    if (s_manager)
        return s_manager->SortComparison(**item1, **item2);
    else
        return 0;
}

/// Sort the results
void wxMultiHelpManager::Sort(wxMultiHelpSearchItems& items)
{
    s_manager = this;
    items.Sort(wxMultiHelpManagerSortComparison);
    s_manager = NULL;
}

/// The overrideable sort function
int wxMultiHelpManager::SortComparison(wxMultiHelpSearchItem& item1, wxMultiHelpSearchItem& item2)
{
    // The ordering allows specification that e.g. all command results should come before all
    // help file results.

    // The lower the ordering, the sooner it should be shown.
    if (item1.GetOrdering() < item2.GetOrdering())
        return -1;
    else if (item1.GetOrdering() > item2.GetOrdering())
        return 1;
    else
    {
        // The higher the score, the sooner it should be shown.
        if (item1.GetScore() > item2.GetScore())
            return -1;
        else if (item1.GetScore() < item2.GetScore())
            return 1;
        else
            return wxStricmp(item1.GetSummary(), item2.GetSummary());
    }

    return 0;
}

/// Activate/deactivate the given category.
bool wxMultiHelpManager::ActivateCategory(const wxString& categoryName, bool activate)
{
    wxMultiHelpHandler* handler = FindSearchHandlerForCategory(categoryName);
    if (handler)
    {
        handler->ActivateCategory(categoryName, activate);
        return true;
    }
    else
        return false;
}

/// Activate/deactivate the given subcategory.
bool wxMultiHelpManager::ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool activate)
{
    wxMultiHelpHandler* handler = FindSearchHandlerForCategory(categoryName);
    if (handler)
    {
        handler->ActivateSubcategory(categoryName, subcategoryName, activate);
        return true;
    }
    else
        return false;
}

/// Do search
/// TODO: a way of updating the dialog so the user knows something's happening.
/// Maybe send an event to the dialog.
bool wxMultiHelpManager::Search(const wxString& matchString, int flags, wxMultiHelpSearchResults& results)
{
    results.ClearSearchItems();

    //int count = 1;

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxMultiHelpHandler* handler = GetSearchHandler(i);
        handler->Search(matchString, results.GetSearchItems(), flags);
    }

    Sort(results.GetSearchItems());

    return true;
}

/// Go to item
bool wxMultiHelpManager::GotoMatch(const wxMultiHelpSearchItem& item, wxPanel* panel)
{
    wxMultiHelpHandler* handler = item.GetHandler(); // FindSearchHandlerForCategory(item.GetCategory());
    if (handler)
        return handler->GotoMatch(item, panel);
    else
        return false;
}

/// Save/load search options
bool wxMultiHelpManager::LoadOptions()
{
    if (!m_config)
        return false;

    m_config->SetPath(m_optionsPath);

    m_searchFlags = 0;

    bool wholeWord = false;
    bool matchCase = false;

    m_config->Read(wxT("MatchWholeWord"), & wholeWord);
    m_config->Read(wxT("MatchCase"), & matchCase);

    if (wholeWord)
        m_searchFlags |= wxMULTIHELP_SEARCH_MATCH_WORD;

    if (matchCase)
        m_searchFlags |= wxMULTIHELP_SEARCH_MATCH_CASE;

    // For working around a bug in old versions - if all are off, switch them all on.
    int activeCount = 0;

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxMultiHelpHandler* handler = GetSearchHandler(i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString category = categories[j];

            bool categoryActive = true;
            if (m_config->Read(category, & categoryActive))
                handler->ActivateCategory(category, categoryActive);
            else
                handler->ActivateCategory(category, handler->GetDefaultCategoryActive(category)); // Default

            if (categoryActive)
                activeCount ++;

            wxArrayString subcategories;
            handler->EnumerateSubcategories(category, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategory = subcategories[k];

                wxString combinedName = category + wxT("_") + subcategory;

                bool subcategoryActive = true;
                if (m_config->Read(combinedName, & subcategoryActive))
                    handler->ActivateSubcategory(category, subcategory, subcategoryActive);
                else
                    handler->ActivateSubcategory(category, subcategory, handler->GetDefaultSubcategoryActive(category, subcategory)); // Default

                if (subcategoryActive)
                    activeCount ++;

            }
        }
    }

    if (activeCount == 0)
    {
        // If they're all off, switch them all back on again

        for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
        {
            wxMultiHelpHandler* handler = GetSearchHandler(i);

            wxArrayString categories;
            handler->EnumerateCategories(categories);

            size_t j;
            for (j = 0; j < categories.GetCount(); j++)
            {
                wxString category = categories[j];

                handler->ActivateCategory(category, true);

                wxArrayString subcategories;
                handler->EnumerateSubcategories(category, subcategories);

                size_t k;
                for (k = 0; k < subcategories.GetCount(); k++)
                {
                    wxString subcategory = subcategories[k];

                    handler->ActivateSubcategory(category, subcategory, true);
                }
            }
        }
    }

    m_config->SetPath(wxT(".."));

    return true;
}

bool wxMultiHelpManager::SaveOptions()
{
    if (!m_config)
        return false;

    m_config->SetPath(m_optionsPath);

    bool wholeWord = (GetSearchFlags() & wxMULTIHELP_SEARCH_MATCH_WORD) != 0;
    bool matchCase = (GetSearchFlags() & wxMULTIHELP_SEARCH_MATCH_CASE) != 0;

    m_config->Write(wxT("MatchWholeWord"), (bool) wholeWord);
    m_config->Write(wxT("MatchCase"), (bool) matchCase);

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxMultiHelpHandler* handler = GetSearchHandler(i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString category = categories[j];
            m_config->Write(category, handler->GetCategoryActive(category));

            wxArrayString subcategories;
            handler->EnumerateSubcategories(category, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategory = subcategories[k];

                wxString combinedName = category + wxT("_") + subcategory;

                m_config->Write(combinedName, handler->GetSubcategoryActive(category, subcategory));
            }
        }
    }

    m_config->SetPath(wxT(".."));

    return true;
}

/*!
 * wxMultiHelpSearchResults
 */

void wxMultiHelpSearchResults::Init()
{
    m_manager = NULL;
}

/// Find search item by id
wxMultiHelpSearchItem* wxMultiHelpSearchResults::FindSearchItem(const wxString& id)
{
    int i;
    for (i = 0; i < (int) m_searchItems.GetCount(); i++)
    {
        wxMultiHelpSearchItem* item = GetSearchItem(i);
        if (item->GetId() == id)
            return item;
    }

    return NULL;
}

/// Clear search items
void wxMultiHelpSearchResults::ClearSearchItems()
{
    m_searchItems.Clear();
}

/// Go to item
bool wxMultiHelpSearchResults::GotoMatch(const wxMultiHelpSearchItem& item, wxPanel* panel)
{
    if (m_manager)
        return m_manager->GotoMatch(item, panel);
    else
        return false;
}
