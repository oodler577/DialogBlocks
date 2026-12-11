/////////////////////////////////////////////////////////////////////////////
// Name:        globalsearchdlg.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     02/08/2007 11:23:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _GLOBALSEARCHDLG_H_
#define _GLOBALSEARCHDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/listctrl.h"
#include "wx/treectrl.h"
#include "wx/valgen.h"
#include "wx/srchctrl.h"
#include "wx/statline.h"
////@end includes

#include "wx/imaglist.h"
#include "wx/dynarray.h"
#include "wx/confbase.h"

#include "uiutils/tags.h"
#include "uiutils/namedimagelist.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxListCtrl;
class wxCheckTreeCtrl;
class wxBoxSizer;
class wxSearchCtrl;
////@end forward declarations

class wxCheckTreeEvent;

class wxGlobalSearchManager;
class wxGlobalSearchHandler;
class wxGlobalSearchItem;

/// Search flags

#define wxGLOBAL_SEARCH_MATCH_CASE      0x01
#define wxGLOBAL_SEARCH_MATCH_WORD      0x02
#define wxGLOBAL_SEARCH_TAGS            0x04
#define wxGLOBAL_SEARCH_MATCH_ALL_TAGS  0x08

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXGLOBALSEARCHDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WXGLOBALSEARCHDIALOG_TITLE _("Search")
#define SYMBOL_WXGLOBALSEARCHDIALOG_IDNAME ID_GLOBALSEARCHDIALOG
#define SYMBOL_WXGLOBALSEARCHDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXGLOBALSEARCHDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxGlobalSearchDialog class declaration
 */

class wxGlobalSearchDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxGlobalSearchDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxGlobalSearchDialog();
    wxGlobalSearchDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXGLOBALSEARCHDIALOG_IDNAME, const wxString& caption = SYMBOL_WXGLOBALSEARCHDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXGLOBALSEARCHDIALOG_POSITION, const wxSize& size = SYMBOL_WXGLOBALSEARCHDIALOG_SIZE, long style = SYMBOL_WXGLOBALSEARCHDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXGLOBALSEARCHDIALOG_IDNAME, const wxString& caption = SYMBOL_WXGLOBALSEARCHDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXGLOBALSEARCHDIALOG_POSITION, const wxSize& size = SYMBOL_WXGLOBALSEARCHDIALOG_SIZE, long style = SYMBOL_WXGLOBALSEARCHDIALOG_STYLE );

    /// Destructor
    ~wxGlobalSearchDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Allows creation of custom search manager, e.g. that returns specific tag manager
    virtual wxGlobalSearchManager* CreateSearchManager() const;

    /// Gets the search manager
    wxGlobalSearchManager* GetSearchManager();

    /// Gets the selected search item
    wxGlobalSearchItem* GetSelectedItem() const;

    /// Adds a handler
    void AddSearchHandler(wxGlobalSearchHandler* handler);

    /// Fills in the categories tree
    void FillCategories();

    /// Fills the data items
    void FillData();

    /// Save options if necessary
    void SaveOptions();

    /// Load options
    void LoadOptions();

    /// Resets the display index after sorting
    void ResetDisplayIndices();

    /// Perform the search
    bool Search();

    /// Go to the selected item
    bool GoToSelection();

    /// Toggle category
    void OnCategoryToggled(wxCheckTreeEvent& event);

    /// Data transfer
    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    /// Set the focus to the search box
    void SetFocusToSearchBox();

    /// Get the named image list
    wxNamedImageList& GetNamedImageList() { return m_namedImageList; }

    /// Use DPI-appropriate size
    wxSize GetImageListSize() const;

    /// Adds an icon for the given category
    int AddIcon(const wxString& name, const wxIcon& icon);

    /// Finds the index in the image list, from the given icon name.
    int FindIconIndex(const wxString& name);

    /// Set/get last displayed rect
    void SetLastRect(const wxRect& rect) { m_lastRect = rect; }
    const wxRect& GetLastRect() const { return m_lastRect; }

    /// Did we change an option?
    bool GetOptionsChanged() const { return m_optionsChanged; }
    void SetOptionsChanged(bool changed) { m_optionsChanged = true; }

    /// Config object to be used for saving option state
    wxConfigBase* GetConfig();
    void SetConfig(wxConfigBase* config);

    /// Set/get search term
    const wxString& GetSearchTerm() const { return m_searchTerm; }
    void SetSearchTerm(const wxString& term);

    /// Set/get the tags specified
    wxArrayString GetTags() const;
    void SetTags(const wxArrayString& tags);

    void OnTagClear(wxCommandEvent& event);
    void OnTagMenuCommand(wxCommandEvent& event);
    void OnTagMatchAllTags(wxCommandEvent& event);

////@begin wxGlobalSearchDialog event handler declarations

   /// wxEVT_CLOSE_WINDOW event handler for ID_GLOBALSEARCHDIALOG
    void OnCloseWindow( wxCloseEvent& event );

   /// wxEVT_COMMAND_LIST_ITEM_ACTIVATED event handler for ID_GLOBALSEARCHDIALOG_RESULTS
    void OnGlobalsearchdialogResultsItemActivated( wxListEvent& event );

   /// wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_GLOBALSEARCHDIALOG_RESULTS
    void OnGlobalsearchdialogResultsColLeftClick( wxListEvent& event );

   /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_GLOBALSEARCHDIALOG_MATCH_CASE
    void OnGlobalsearchdialogMatchCaseClick( wxCommandEvent& event );

   /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_GLOBALSEARCHDIALOG_MATCH_WHOLE_WORD
    void OnGlobalsearchdialogMatchWholeWordClick( wxCommandEvent& event );

   /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_GLOBALSEARCHDIALOG_SEARCH_TEXT
    void OnGlobalsearchdialogSearchTextEnter( wxCommandEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_SEARCH
    void OnGlobalsearchdialogSearchClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_SEARCH
    void OnGlobalsearchdialogSearchUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_TAGS_BUTTON
    void OnGlobalsearchdialogTagsButtonClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_TAGS_BUTTON
    void OnGlobalsearchdialogTagsButtonUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_FIRST
    void OnGlobalsearchdialogFirstClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_FIRST
    void OnGlobalsearchdialogFirstUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_PREVIOUS
    void OnGlobalsearchdialogPreviousClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_PREVIOUS
    void OnGlobalsearchdialogPreviousUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_NEXT
    void OnGlobalsearchdialogNextClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_NEXT
    void OnGlobalsearchdialogNextUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_LAST
    void OnGlobalsearchdialogLastClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_LAST
    void OnGlobalsearchdialogLastUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_GO
    void OnGlobalsearchdialogGoClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_GO
    void OnGlobalsearchdialogGoUpdate( wxUpdateUIEvent& event );

#if defined(__WXMSW__) || defined(__WXGTK__)
   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

#endif
#if defined(__WXMSW__) || defined(__WXGTK__)
   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

#endif
////@end wxGlobalSearchDialog event handler declarations

////@begin wxGlobalSearchDialog member function declarations

    bool GetMatchCase() const { return m_bMatchCase ; }
    void SetMatchCase(bool value) { m_bMatchCase = value ; }

    bool GetMatchWholeWord() const { return m_bMatchWholeWord ; }
    void SetMatchWholeWord(bool value) { m_bMatchWholeWord = value ; }

   /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

   /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxGlobalSearchDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxGlobalSearchDialog member variables
    wxStaticText* m_resultsReportStaticCtrl;
    wxListCtrl* m_searchResultsCtrl;
    wxCheckTreeCtrl* m_searchInCtrl;
    wxCheckBox* m_matchCaseCtrl;
    wxCheckBox* m_matchWholeWordCtrl;
    wxBoxSizer* m_buttonSizer;
    wxSearchCtrl* m_searchTextCtrl;
    wxTextCtrl* m_tagsTextCtrl;
    wxButton* m_searchButton;
    wxButton* m_tagButton;
    bool m_bMatchCase;
    bool m_bMatchWholeWord;
   /// Control identifiers
    enum {
        ID_GLOBALSEARCHDIALOG = 30000,
        ID_GLOBALSEARCHDIALOG_RESULTS = 30001,
        ID_GLOBALSEARCHDIALOG_SEARCH_IN = 30002,
        ID_GLOBALSEARCHDIALOG_MATCH_CASE = 30003,
        ID_GLOBALSEARCHDIALOG_MATCH_WHOLE_WORD = 30004,
        ID_GLOBALSEARCHDIALOG_SEARCH_TEXT = 30005,
        ID_GLOBALSEARCHDIALOG_TAGS_TEXTCTRL = 30013,
        ID_GLOBALSEARCHDIALOG_SEARCH = 30006,
        ID_GLOBALSEARCHDIALOG_TAGS_BUTTON = 30012,
        ID_GLOBALSEARCHDIALOG_FIRST = 30007,
        ID_GLOBALSEARCHDIALOG_PREVIOUS = 30008,
        ID_GLOBALSEARCHDIALOG_NEXT = 30009,
        ID_GLOBALSEARCHDIALOG_LAST = 30010,
        ID_GLOBALSEARCHDIALOG_GO = 30011
    };
////@end wxGlobalSearchDialog member variables

    bool                    m_bMatchAllTags;
    wxGlobalSearchManager*  m_searchManager;
    int                     m_sortColumn;
    wxNamedImageList        m_namedImageList;
#if 0
    /// Images for tree and list controls, etc.
    wxImageList             m_imageList;

    /// Maps a node name to index in the image list
    wxHashTable             m_imageListMapping;
#endif

    /// Last position and size
    wxRect                  m_lastRect;

    /// Did we change an option?
    bool                    m_optionsChanged;

    /// Search term to use, if any
    wxString                m_searchTerm;
};

/*!
 * wxGlobalSearchItem represents one match.
 * The id is a handler-specific specification not seen by the user that
 * identifies the match within the object, and that can be parsed
 * to allow the item to be highlighted.
 * The category is the top-level category such as Characters,
 * and the subcategory is the 2nd level, such as Name.
 */

class wxGlobalSearchItem: public wxObject
{
public:
    wxGlobalSearchItem()
    {
        Init();
    }

    wxGlobalSearchItem(const wxGlobalSearchItem& item)
    {
        Copy(item);
    }

    wxGlobalSearchItem(const wxString& id,
                       const wxString& summary,
                       const wxString& category,
                       const wxString& subcategory)
    {
        Init();

        m_id = id;
        m_summary = summary;
        m_category = category;
        m_subcategory = subcategory;
    }
    ~wxGlobalSearchItem() {}

    /// Initialise
    void Init();

    /// Copy
    void Copy(const wxGlobalSearchItem& item);

    /// Assignment
    void operator= (const wxGlobalSearchItem& item)
    {
        Copy(item);
    }

    /// Equality
    bool operator== (const wxGlobalSearchItem& item) const;

    /// Clone
    virtual wxGlobalSearchItem* Clone() const { return new wxGlobalSearchItem(*this); }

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

    /// Set/get summary, which should be easy for the user to assimilate
    const wxString& GetSummary() const { return m_summary; }
    void SetSummary(const wxString& summary) { m_summary = summary; }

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

    /// Set/get creation date of the item
    const wxDateTime& GetCreationDate() const { return m_creationDate; }
    void SetCreationDate(const wxDateTime& date) { m_creationDate = date; }

    /// Set/get client data. It's not recommended to keep pointers around
    /// in case the underlying data changes.
    wxObject* GetClientData() const { return m_clientData; }
    void SetClientData(wxObject* clientData) { m_clientData = clientData; }

public:

    wxString    m_id;
    wxString    m_summary;
    wxString    m_category;
    wxString    m_subcategory;
    wxString    m_searchText;
    wxDateTime  m_creationDate;
    wxObject*   m_clientData;
    int         m_displayIndex;
    int         m_matchFlags; // the original match flags used to find this match
    int         m_ordering; // the order in which the match was found
};

WX_DECLARE_OBJARRAY(wxGlobalSearchItem, wxGlobalSearchItems);

/*!
 * wxGlobalSearchCategory
 * A category can consist of multiple subcategories.
 * This models the subcategories so we can load/save them
 * and query them when searching.
 */

class wxGlobalSearchCategory: public wxObject
{
public:

    wxGlobalSearchCategory(const wxGlobalSearchCategory& category) { Copy(category); }
    wxGlobalSearchCategory(const wxString& categoryName = wxEmptyString) { Init(); m_name = categoryName; }
    ~wxGlobalSearchCategory() { ClearSubcategories(); }

    /// Initialise
    void Init();

    /// Copy
    void Copy(const wxGlobalSearchCategory& category);

    /// Assignment
    void operator =(const wxGlobalSearchCategory& category) { Copy(category); }

    /// Equality
    bool operator ==(const wxGlobalSearchCategory& category) const;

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

WX_DECLARE_OBJARRAY(wxGlobalSearchCategory, wxGlobalSearchCategories);

/*!
 * wxGlobalSearchHandler is the base class for a definition for one or particular
 * category of search. A StoryLines Database handler may handle Story, Characters,
 * Locations as distinct categories - so they show up as distinct catageories, but
 * are handled by the same handler object. Under the categories, we have subcategories,
 * such as a field in the database table. The handler must be able to enumerate the
 * subcategories it supports (if any) as well as the categories.
 */

class wxGlobalSearchHandler: public wxObject
{
public:

    wxGlobalSearchHandler(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    ~wxGlobalSearchHandler() { ClearCategories(); }

    /// Initialise
    void Init();

    /// Does the handler handle this category?
    virtual bool Handles(const wxString& categoryName) = 0;

    /// What categories does this handler support?
    virtual bool EnumerateCategories(wxArrayString& categories) = 0;

    /// For a given category, what subcategories does it support?
    virtual bool EnumerateSubcategories(const wxString& categoryName, wxArrayString& subcategories) = 0;

    /// Initialize the handler categories etc. according to the current data. This might be called
    /// just before showing the dialog, for example, or if the application indicates that a refresh
    /// is in order. By default, the categories/subcategories are filled by enumerating them.
    virtual void Initialize();

    /// Start search
    virtual bool StartSearch() = 0;

    /// Returns true if there was a next match
    virtual bool GetNextMatch(const wxString& matchString, const wxArrayString& tags, int flags, wxGlobalSearchItem& item) = 0;

    /// Goes to (highlights) the item, returning true if successful
    virtual bool GotoMatch(const wxGlobalSearchItem& item) = 0;

    /// Activate/deactive the given category (e.g. Name in the Characters table).
    virtual bool ActivateCategory(const wxString& categoryName, bool active);

    /// Activate/deactive given subcategory (e.g. Name in the Characters table).
    /// By default it'll change the m_subcategories array
    virtual bool ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool active);

    /// Get the active status of the given category
    virtual bool GetCategoryActive(const wxString& categoryName);

    /// Get the active status of the given category + subcategory
    virtual bool GetSubcategoryActive(const wxString& categoryName, const wxString& subcategoryName);

    /// Creates a search item, in case it's a different class for this handler.
    virtual wxGlobalSearchItem* CreateSearchItem() const { return new wxGlobalSearchItem; }

    /// Do we have a subcategory icon?
    virtual bool HasSubcategoryIcon(const wxString& WXUNUSED(category), const wxString& WXUNUSED(subcategory)) const { return false; }

    /// Do we have a category icon?
    virtual bool HasCategoryIcon(const wxString& WXUNUSED(category)) { return false; }

    /// Get a subcategory icon
    virtual wxIcon GetSubcategoryIcon(const wxString& WXUNUSED(category), const wxString& WXUNUSED(subcategory)) { return wxIcon(); }

    /// Get a category icon
    virtual wxIcon GetCategoryIcon(const wxString& WXUNUSED(category)) { return wxIcon(); }

    /// Replacement functions for above, taking a size parameter.
    /// Get a subcategory icon
    virtual wxIcon GetSubcategoryIconForSize(const wxString& category, const wxString& subcategory, const wxSize& sz);

    /// Get a category icon
    virtual wxIcon GetCategoryIconForSize(const wxString& category, const wxSize& sz);

    /// Set/get handler name
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// Set/get dialog
    wxGlobalSearchDialog* GetDialog() const { return m_dialog; }
    void SetDialog(wxGlobalSearchDialog* dialog) { m_dialog = dialog; }

    /// Category object access
    int GetCategoryCount() const { return m_categories.GetCount(); }
    wxGlobalSearchCategories GetCategories() { return m_categories; }
    wxGlobalSearchCategory* FindCategory(const wxString& categoryName) const;
    void AddCategory(const wxGlobalSearchCategory& category) { m_categories.Add(category); }
    void ClearCategories() { m_categories.Clear(); }

    /// Tag-related helper - returns true if tagsToSearch contains some or all of matchTags, depending
    /// on the value of flags.
    static bool MatchTags(const wxArrayString& matchTags, const wxArrayString& tagsToSearch, int flags);

protected:

    wxString                    m_name;
    wxGlobalSearchCategories    m_categories;
    wxGlobalSearchDialog*       m_dialog;
};

/*!
 * wxGlobalSearchManager handles searches by routing them through the
 * registered handlers
 */

class wxGlobalSearchManager: public wxObject
{
public:

    wxGlobalSearchManager() { Init(); }
    ~wxGlobalSearchManager() { ClearSearchHandlers(); ClearSearchItems(); }

    void Init();

    /// Save/load search options
    bool LoadOptions();
    bool SaveOptions();

    /// The root config name to be used for saving options
    const wxString& GetOptionsPath() const { return m_optionsPath; }
    void SetOptionsPath(const wxString& path) { m_optionsPath = path; }

    /// Tag mamager
    virtual wxTagManager* GetTagManager() const { return NULL; }

    /// Should we support tags?
    virtual bool SupportsTags() const { return false; }

// HANDLERS

    /// Add search handler
    void AddSearchHandler(wxGlobalSearchHandler* handler) { m_searchHandlers.Append(handler); }

    /// Remove search handler
    void RemoveSearchHandler(wxGlobalSearchHandler* handler) { m_searchHandlers.DeleteObject(handler); }

    /// Find search handler
    wxGlobalSearchHandler* FindSearchHandler(const wxString& name);

    /// Find search handler that handles the given category
    wxGlobalSearchHandler* FindSearchHandlerForCategory(const wxString& categoryName);

    /// Clear search handlers
    void ClearSearchHandlers();

    /// Activate/deactivate the given category
    bool ActivateCategory(const wxString& categoryName, bool activate);

    /// Activate/deactivate the given subcategory
    bool ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool activate);

    /// Get search handlers
    wxList& GetSearchHandlers() { return m_searchHandlers; }

    /// Access
    int GetSearchHandlerCount() const { return m_searchHandlers.GetCount(); }
    wxGlobalSearchHandler* GetSearchHandler(int i) const { return (wxGlobalSearchHandler*) m_searchHandlers.Item(i)->GetData(); }

// ITEMS

    /// Add search item
    void AddSearchItem(wxGlobalSearchItem* item) { m_searchItems.Append(item); }

    /// Remove search item
    void RemoveSearchItem(wxGlobalSearchItem* item) { m_searchItems.DeleteObject(item); }

    /// Find search item by id
    wxGlobalSearchItem* FindSearchItem(const wxString& id);

    /// Clear search items
    void ClearSearchItems();

    /// Get search items
    wxList& GetSearchItems() { return m_searchItems; }

    /// Access
    int GetSearchItemCount() const { return m_searchItems.GetCount(); }
    wxGlobalSearchItem* GetSearchItem(int i) const { return (wxGlobalSearchItem*) m_searchItems.Item(i)->GetData(); }

    /// Set/get search flags
    int GetSearchFlags() const { return m_searchFlags; }
    void SetSearchFlags(int flags) { m_searchFlags = flags; }

// SEARCH OPERATIONS

    /// Do search
    virtual bool Search(const wxString& matchString, const wxArrayString& tags, int flags, wxGlobalSearchDialog* dialog);

    /// Go to item
    virtual bool GotoMatch(const wxGlobalSearchItem& item);

    /// Config object to be used for saving option state
    wxConfigBase* GetConfig() const { return m_config; }
    void SetConfig(wxConfigBase* config) { m_config = config; }

protected:

    wxList      m_searchHandlers;
    wxList      m_searchItems;

    int         m_searchFlags;
    bool        m_enableTagSearching;

    /// Config object to be used for saving option state
    wxConfigBase* m_config;

    /// The root config name to be used for saving options
    wxString    m_optionsPath;
};

#define wxID_SEARCH_TAG_CLEAR                       840
#define wxID_SEARCH_TAG_ALL_TAGS                    841
#define wxID_SEARCH_TAG_FIRST                       842
#define wxID_SEARCH_TAG_LAST                        899


#endif
    // _GLOBALSEARCHDLG_H_
