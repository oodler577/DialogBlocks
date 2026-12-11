/////////////////////////////////////////////////////////////////////////////
// Name:        multihelp.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     2013-04-05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTIHELP_H_
#define _MULTIHELP_H_

#include "wx/dynarray.h"
#include "wx/confbase.h"

class wxMultiHelpManager;
class wxMultiHelpHandler;
class wxExternalControllerBook;
class wxHtmlLinkEvent;

#define wxMULTIHELP_SEARCH_MATCH_CASE      0x01
#define wxMULTIHELP_SEARCH_MATCH_WORD      0x02

// Don't use information pane by default since it complicates the UI
#define wxMULTIHELP_USE_INFO_PANE 0

#if wxMULTIHELP_USE_INFO_PANE
// For DialogBlocks
#define MULTIHELP_USE_INFO_PANE 1
#endif

/*!
    @class wxMultiHelpSearchItem

    wxMultiHelpSearchItem represents one match.
    The id is a handler-specific specification not seen by the user that
    identifies the match within the object, and that can be parsed
    to allow the item to be highlighted.
    The category is the top-level category such as Characters,
    and the subcategory is the 2nd level, such as Name.
 */

class wxMultiHelpSearchItem: public wxObject
{
public:
    wxMultiHelpSearchItem()
    {
        Init();
    }

    wxMultiHelpSearchItem(const wxMultiHelpSearchItem& item)
    {
        Copy(item);
    }

    wxMultiHelpSearchItem(const wxString& id,
                       const wxString& summary,
                       const wxString& category,
                       const wxString& subcategory)
    {
        Init();

        m_id = id;
        m_summary = summary;
        m_category = category;
        m_subcategory = subcategory;
        m_handler = NULL;
    }
    ~wxMultiHelpSearchItem() {}

    /// Initialise
    void Init();

    /// Copy
    void Copy(const wxMultiHelpSearchItem& item);

    /// Assignment
    void operator= (const wxMultiHelpSearchItem& item)
    {
        Copy(item);
    }

    /// Equality
    bool operator== (const wxMultiHelpSearchItem& item) const;

    /// Clone
    virtual wxMultiHelpSearchItem* Clone() const { return new wxMultiHelpSearchItem(*this); }

    /// Set/get id
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    /// Set/get display index (index into list control)
    int GetDisplayIndex() const { return m_displayIndex; }
    void SetDisplayIndex(int index) { m_displayIndex = index; }

    /// Set/get the original match flags used to find this result
    int GetMatchFlags() const { return m_matchFlags; }
    void SetMatchFlags(int flags) { m_matchFlags = flags; }

    /// Set/get the sequential ordering
    int GetOrdering() const { return m_ordering; }
    void SetOrdering(int ordering) { m_ordering = ordering; }

    /// Set/get the score
    int GetScore() const { return m_score; }
    void SetScore(int score) { m_score = score; }

    /// Set/get summary, which should be easy for the user to assimilate
    const wxString& GetSummary() const { return m_summary; }
    void SetSummary(const wxString& summary) { m_summary = summary; }

    /// Extra information that can't easily be constructed at item-display time,
    /// so can be stored here. For example, word occurrences in a page
    const wxString& GetExtraInfo() const { return m_extraInfo; }
    void SetExtraInfo(const wxString& info) { m_extraInfo = info; }

    /// Set/get the original search text, in case we need to do another search inside
    /// a document to get to a specific match
    const wxString& GetSearchText() const { return m_searchText; }
    void SetSearchText(const wxString& searchText) { m_searchText = searchText; }

    /// Set/get category, such as MyNotebook or Characters
    const wxString& GetCategory() const { return m_category; }
    void SetCategory(const wxString& category) { m_category = category; }

    /// Set/get subcategory, such as Name
    const wxString& GetSubcategory() const { return m_subcategory; }
    void SetSubcategory(const wxString& subcategory) { m_subcategory = subcategory; }

    /// Cached HTML for displaying in the list of results, in case the original
    /// item has disappeared.
    const wxString& GetCachedListHtml() const { return m_cachedListHtml; }
    void SetCachedListHtml(const wxString& str) { m_cachedListHtml = str; }

    /// Set/get creation date of the item
    const wxDateTime& GetCreationDate() const { return m_creationDate; }
    void SetCreationDate(const wxDateTime& date) { m_creationDate = date; }

    /// Set/get client data. It's not recommended to keep pointers around
    /// in case the underlying data changes.
    wxObject* GetClientData() const { return m_clientData; }
    void SetClientData(wxObject* clientData) { m_clientData = clientData; }

    wxMultiHelpHandler* GetHandler() const { return m_handler; }
    void SetHandler(wxMultiHelpHandler* handler) { m_handler = handler; }    

public:

    wxString    m_id;
    wxString    m_summary;
    wxString    m_category;
    wxString    m_subcategory;
    wxString    m_searchText;
    wxString    m_cachedListHtml;
    wxString    m_extraInfo;
    wxDateTime  m_creationDate;
    wxObject*   m_clientData;
    int         m_displayIndex;
    int         m_matchFlags; // the original match flags used to find this match
    int         m_ordering; // the order in which the match was found
    int         m_score; // A score that's dependent on the implementation
    wxMultiHelpHandler* m_handler; // the handler that deals with this item
};

WX_DECLARE_OBJARRAY(wxMultiHelpSearchItem, wxMultiHelpSearchItems);

/*!
    @class wxMultiHelpSearchCategory

    A category can consist of multiple subcategories.
    This models the subcategories so we can load/save them
    and query them when searching.
 */

class wxMultiHelpSearchCategory: public wxObject
{
public:

    wxMultiHelpSearchCategory(const wxMultiHelpSearchCategory& category) { Copy(category); }
    wxMultiHelpSearchCategory(const wxString& categoryName = wxEmptyString) { Init(); m_name = categoryName; }
    ~wxMultiHelpSearchCategory() { ClearSubcategories(); }

    /// Initialise
    void Init();

    /// Copy
    void Copy(const wxMultiHelpSearchCategory& category);

    /// Assignment
    void operator =(const wxMultiHelpSearchCategory& category) { Copy(category); }

    /// Equality
    bool operator ==(const wxMultiHelpSearchCategory& category) const;

    /// Set/get category name
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// Set/get active
    bool GetActive() const { return m_active; }
    void SetActive(bool active) { m_active = active; }

    /// Set/get subcategory name
    const wxString& GetName(size_t i) const { return m_subcategories[i]; }
    void SetName(size_t i, const wxString& name) { m_subcategories[i] = name; }

    /// Set/get subcategory active
    bool GetSubcategoryActive(size_t i) const { return m_subcategoriesActive[i] != 0; }
    bool GetSubcategoryActive(const wxString& name) const;
    void SetSubcategoryActive(size_t i, bool active) { m_subcategoriesActive[i] = (int) active; }

    /// Add a subcategory
    void AddSubcategory(const wxString& name, bool active = true);

    /// Remove a subcategory
    void RemoveSubcategory(const wxString& name);

    /// Clear subcategories
    void ClearSubcategories();

    /// Find the index for the given category name
    int FindSubcategory(const wxString& name) const;

protected:
    wxString        m_name;
    bool            m_active; // true if category should be searched

    wxArrayString   m_subcategories;
    wxArrayInt      m_subcategoriesActive; // whether the subcategory is being searched
};

WX_DECLARE_OBJARRAY(wxMultiHelpSearchCategory, wxMultiHelpSearchCategories);

/*!
    @class wxMultiHelpHandler
    
    wxMultiHelpHandler is the base class for a definition for one or particular
    category of help search. The handler must be able to enumerate the
    subcategories it supports (if any) as well as the categories.
 */

class wxMultiHelpHandler: public wxObject
{
    DECLARE_CLASS(wxMultiHelpHandler)
public:

    wxMultiHelpHandler(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    ~wxMultiHelpHandler() { ClearCategories(); }

    /// Initialise
    void Init();

    /// Does the handler handle this category?
    virtual bool Handles(const wxString& categoryName) = 0;

    /// What categories does this handler support?
    virtual bool EnumerateCategories(wxArrayString& categories) = 0;

    /// For a given category, what subcategories does it support?
    virtual bool EnumerateSubcategories(const wxString& categoryName, wxArrayString& subcategories) = 0;

    /// The default active state for the subcategory
    virtual bool GetDefaultSubcategoryState(const wxString& WXUNUSED(categoryName), const wxString& WXUNUSED(subCategoryName)) { return true; }

    /// Initialize the handler categories etc. according to the current data. This might be called
    /// just before showing the dialog, for example, or if the application indicates that a refresh
    /// is in order. By default, the categories/subcategories are filled by enumerating them.
    virtual void Initialize();
    
    /// Performs the search in the data that this handler supports.
    virtual bool Search(const wxString& text, wxMultiHelpSearchItems& items, int flags) = 0;

    /// Gets HTML summary to put in a list box item
    virtual wxString GetShortItemSummary(const wxMultiHelpSearchItem& item);

#if wxMULTIHELP_USE_INFO_PANE
    /// Find or create the panel for displaying items of this kind
    virtual wxPanel* GetDisplayPanel(wxExternalControllerBook* book, const wxMultiHelpSearchItem& item) = 0;

    /// Display a summary of the item, and any related controls, in the panel previously
    /// found or created by GetDisplayPanel
    virtual bool ShowItem(wxPanel* panel, const wxMultiHelpSearchItem& item) = 0;
#endif

#if 0
    /// Start search
    virtual bool StartSearch() = 0;

    /// Returns true if there was a next match
    virtual bool GetNextMatch(const wxString& matchString, const wxArrayString& tags, int flags, wxMultiHelpSearchItem& item) = 0;
 #endif

    /// Goes to (highlights) the item, returning true if successful.
    /// panel is a window associated with the current summary of the selected item.
    virtual bool GotoMatch(const wxMultiHelpSearchItem& item, wxPanel* panel) = 0;
    
    /// Activate/deactive the given category (e.g. Name in the Characters table).
    virtual bool ActivateCategory(const wxString& categoryName, bool active);

    /// Activate/deactive given subcategory (e.g. Name in the Characters table).
    /// By default it'll change the m_subcategories array
    virtual bool ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool active);

    /// Get the active status of the given category
    virtual bool GetCategoryActive(const wxString& categoryName);

    /// Get the active status of the given category + subcategory
    virtual bool GetSubcategoryActive(const wxString& categoryName, const wxString& subcategoryName);

    /// Get the default status of the given category
    virtual bool GetDefaultCategoryActive(const wxString& categoryName) { return true; }

    /// Get the default status of the given category + subcategory
    virtual bool GetDefaultSubcategoryActive(const wxString& categoryName, const wxString& subcategoryName) { return true; }

    /// Creates a search item, in case it's a different class for this handler.
    virtual wxMultiHelpSearchItem* CreateSearchItem() const { return new wxMultiHelpSearchItem; }

    /// Do we have a subcategory icon?
    virtual bool HasSubcategoryIcon(const wxString& WXUNUSED(category), const wxString& WXUNUSED(subcategory)) const { return false; }

    /// Do we have a category icon?
    virtual bool HasCategoryIcon(const wxString& WXUNUSED(category)) { return false; }

    /// Get a subcategory icon
    virtual wxIcon GetSubcategoryIcon(const wxString& WXUNUSED(category), const wxString& WXUNUSED(subcategory)) { return wxIcon(); }

    /// Get a category icon
    virtual wxIcon GetCategoryIcon(const wxString& WXUNUSED(category)) { return wxIcon(); }

    /// Handles a custom URL from the information panel
    virtual bool OnURLClick(wxPanel* WXUNUSED(panel), wxMultiHelpSearchItem* WXUNUSED(item), wxHtmlLinkEvent& WXUNUSED(event)) { return false; }

    /// What to do if only result was found - e.g. view it immediately.
    virtual bool OnFindOneResult(const wxMultiHelpSearchItem& WXUNUSED(item), wxPanel* WXUNUSED(panel)) { return false; }

    /// Optional behaviour after user clicks on result
    virtual bool OnAfterResultSelection(const wxMultiHelpSearchItem& WXUNUSED(item), wxPanel* WXUNUSED(panel)) { return false; }

    /// Set/get handler name
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

#if 0
    /// Set/get dialog
    wxGlobalSearchDialog* GetDialog() const { return m_dialog; }
    void SetDialog(wxGlobalSearchDialog* dialog) { m_dialog = dialog; }
#endif

    /// Category object access
    int GetCategoryCount() const { return (int) m_categories.GetCount(); }
    wxMultiHelpSearchCategories GetCategories() { return m_categories; }
    wxMultiHelpSearchCategory* FindCategory(const wxString& categoryName) const;
    void AddCategory(const wxMultiHelpSearchCategory& category) { m_categories.Add(category); }
    void ClearCategories() { m_categories.Clear(); }

protected:

    wxString                    m_name;
    wxMultiHelpSearchCategories    m_categories;
    // wxGlobalSearchDialog*       m_dialog;
};

/*!
    @class wxMultiHelpSearchResults

    This class stores search results and will be associated with a search panel.
    There might be several search results objects in an application if multiple
    search panels are used; but only usually a single manager containing the handlers
    and other search capabilities.
 */

class wxMultiHelpSearchResults: public wxObject
{
public:

    wxMultiHelpSearchResults(wxMultiHelpManager* manager = NULL) { Init(); m_manager = manager; }
    ~wxMultiHelpSearchResults() { ClearSearchItems(); }

    void Init();

    /// Add search item
    void AddSearchItem(const wxMultiHelpSearchItem& item) { m_searchItems.Add(item); }
    void AddSearchItem(wxMultiHelpSearchItem* item) { m_searchItems.Add(*item); }

    /// Remove search item
    // void RemoveSearchItem(wxMultiHelpSearchItem* item) { m_searchItems.DeleteObject(item); }

    /// Find search item by id
    wxMultiHelpSearchItem* FindSearchItem(const wxString& id);

    /// Clear search items
    void ClearSearchItems();

    /// Get search items
    wxMultiHelpSearchItems& GetSearchItems() { return m_searchItems; }
    const wxMultiHelpSearchItems& GetSearchItems() const { return m_searchItems; }

    /// Access
    int GetCount() const { return (int) m_searchItems.GetCount(); }
    wxMultiHelpSearchItem* GetSearchItem(int i) const { return & m_searchItems[i]; }

    /// Go to item
    /// panel is a window associated with the current summary of the selected item.
    virtual bool GotoMatch(const wxMultiHelpSearchItem& item, wxPanel* panel);

    wxMultiHelpManager* GetManager() const { return m_manager; }
    void SetManager(wxMultiHelpManager* manager) { m_manager = manager; }

protected:

    wxMultiHelpSearchItems  m_searchItems;
    wxMultiHelpManager*     m_manager;
};

/*!
    @class wxMultiHelpManager

    wxMultiHelpManager handles searches by routing them through the
    registered handlers
 */

class wxMultiHelpManager: public wxObject
{
public:

    wxMultiHelpManager() { Init(); }
    ~wxMultiHelpManager() { ClearSearchHandlers(); }

    void Init();

    /// Save/load search options
    bool LoadOptions();
    bool SaveOptions();

    /// The root config name to be used for saving options
    const wxString& GetOptionsPath() const { return m_optionsPath; }
    void SetOptionsPath(const wxString& path) { m_optionsPath = path; }

// HANDLERS

    /// Add search handler
    void AddSearchHandler(wxMultiHelpHandler* handler) { m_searchHandlers.Append(handler); }

    /// Remove search handler
    void RemoveSearchHandler(wxMultiHelpHandler* handler) { m_searchHandlers.DeleteObject(handler); }

    /// Find search handler
    wxMultiHelpHandler* FindSearchHandler(const wxString& name);

    /// Find search handler that handles the given category
    wxMultiHelpHandler* FindSearchHandlerForCategory(const wxString& categoryName);

    /// Clear search handlers
    void ClearSearchHandlers();

    /// Sort the results
    virtual void Sort(wxMultiHelpSearchItems& items);

    /// The overrideable sort function
    virtual int SortComparison(wxMultiHelpSearchItem& item1, wxMultiHelpSearchItem& item2);

    /// Activate/deactivate the given category
    bool ActivateCategory(const wxString& categoryName, bool activate);

    /// Activate/deactivate the given subcategory
    bool ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool activate);

    /// Get search handlers
    wxList& GetSearchHandlers() { return m_searchHandlers; }

    /// Access
    int GetSearchHandlerCount() const { return (int) m_searchHandlers.GetCount(); }
    wxMultiHelpHandler* GetSearchHandler(int i) const { return (wxMultiHelpHandler*) m_searchHandlers.Item(i)->GetData(); }

    /// Set/get search flags
    int GetSearchFlags() const { return m_searchFlags; }
    void SetSearchFlags(int flags) { m_searchFlags = flags; }

// SEARCH OPERATIONS

    /// Do search
    virtual bool Search(const wxString& matchString, int flags, wxMultiHelpSearchResults& results);

    /// Go to item
    /// panel is a window associated with the current summary of the selected item.
    virtual bool GotoMatch(const wxMultiHelpSearchItem& item, wxPanel* panel);

    /// Config object to be used for saving option state
    wxConfigBase* GetConfig() const { return m_config; }
    void SetConfig(wxConfigBase* config) { m_config = config; }

protected:

    wxList      m_searchHandlers;

    int         m_searchFlags;

    /// Config object to be used for saving option state
    wxConfigBase* m_config;

    /// The root config name to be used for saving options
    wxString    m_optionsPath;
};

#endif
    // _MULTIHELP_H_
