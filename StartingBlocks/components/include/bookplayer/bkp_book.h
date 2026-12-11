/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_book.h
// Purpose:     Book player framework - book data classes
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_BOOK_H_
#define _BKP_BOOK_H_

/*!
 * Includes
 */

#include "wx/treectrl.h"
#include "wx/dynarray.h"

/*!
 * Styles and types
 */

typedef enum {
    wxBKP_NEXT_SECTION,
    wxBKP_PREVIOUS_SECTION,
    wxBKP_BOOK_START,
    wxBKP_BOOK_END,
    wxBKP_SECTION_START,
    wxBKP_SECTION_END,
    wxBKP_NEXT_SENTENCE,
    wxBKP_PREVIOUS_SENTENCE,
    wxBKP_NEXT_PARAGRAPH,
    wxBKP_PREVIOUS_PARAGRAPH,
    wxBKP_NEXT_WORD,
    wxBKP_PREVIOUS_WORD,
    wxBKP_FORWARD,
    wxBKP_BACK
} wxBookPlayerNavigation;


/*
 * Forward declarations
 */

class wxBookPlayerSection;
class wxBookPlayerView;

WX_DECLARE_OBJARRAY(wxBookPlayerSection, wxBookPlayerSections);

#if 0
/*!
 * wxBookPlayerLocation class declaration
 * Defines a location: section (contents) id, subsection, paragraph, sentence.
 * Problem with this is that the context may be held in the content viewer (i.e. current
 * cursor position). So it might be quite difficult to go to an absolute location,
 * compared with moving this way or that.
 */

class wxBookPlayerLocation: public wxObject
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerLocation )
public:
// Constructors

    wxBookPlayerLocation() { Init(); }
    wxBookPlayerLocation(const wxBookPlayerLocation& location) { Copy(location); }
    ~wxBookPlayerLocation() {}

// Operations

    /// Member initialisation
    void Init();

    /// Copy
    void Copy(const wxBookPlayerLocation& location);

    /// Assignment
    void operator=(const wxBookPlayerLocation& location) { Copy(location); }

    /// Equality test
    bool operator==(const wxBookPlayerLocation& location) const;

    /// Clear
    void Clear();

// Accessors

    /// Set id
    void SetSectionId(const wxString& id) { m_sectionId = id; }

    /// Get id
    const wxString& GetSectionId() const { return m_sectionId; }

protected:

    wxString                m_sectionId;        // An identifier for the section
};
#endif

/*
    @class wxBookPlayerSection
    Holds a hierarchical index of the book
 */

class wxBookPlayerSection: public wxObject
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerSection )
public:
// Constructors

    wxBookPlayerSection() { Init(); }
    wxBookPlayerSection(const wxBookPlayerSection& section, bool includingChildren = true) { Copy(section, includingChildren); }
    ~wxBookPlayerSection() {}

// Operations

    /// Member initialisation
    void Init();

    /// Copy
    void Copy(const wxBookPlayerSection& section, bool includingChildren = true);

    /// Assignment
    void operator=(const wxBookPlayerSection& section) { Copy(section); }

    /// Equality test
    bool operator==(const wxBookPlayerSection& section) const;

    /// Clear
    void Clear();

    /// Add child
    wxBookPlayerSection* AddChild(const wxBookPlayerSection& section);

    /// Find by name
    wxBookPlayerSection* FindSectionByName(const wxString& name) const;

    /// Find by location
    wxBookPlayerSection* FindSectionByLocation(const wxString& location) const;

// Accessors

    /// Set title
    void SetTitle(const wxString& title) { m_title = title; }

    /// Get title
    const wxString& GetTitle() const { return m_title; }

    /// Set id
    void SetSectionId(const wxString& id) { m_sectionId = id; }

    /// Get id
    const wxString& GetSectionId() const { return m_sectionId; }

    /// Set content location
    void SetContentLocation(const wxString& location) { m_contentLocation = location; }

    /// Get content location
    const wxString& GetContentLocation() const { return m_contentLocation; }

    /// Set tree item
    void SetTreeItem(const wxTreeItemId& treeItem) { m_treeItemId = treeItem; }

    /// Get content location
    const wxTreeItemId& GetTreeItem() const { return m_treeItemId; }

    /// An optional name for the outline icon
    const wxString& GetIconName() const { return m_iconName; }
    void SetIconName(const wxString& name) { m_iconName = name; }

    /// Get child sections
    wxBookPlayerSections& GetChildren() { return m_children; }
    const wxBookPlayerSections& GetChildren() const { return m_children; }

    /// Get child
    wxBookPlayerSection* GetChild(size_t i) const;

    /// Get number of children
    size_t GetCount() const { return m_children.GetCount(); }

    /// Set parent
    void SetParent(wxBookPlayerSection* parent) { m_parent = parent; }

    /// Get parent
    wxBookPlayerSection* GetParent() const { return m_parent; }

protected:

    wxString                m_title;
    wxString                m_sectionId;        // An identifier for the section
    wxString                m_contentLocation;  // A name or URL for the content
    wxString                m_iconName;         // An optional name for the outline icon
    wxTreeItemId            m_treeItemId;       // Tree item id
    wxBookPlayerSection*    m_parent;

    wxBookPlayerSections    m_children;
};

/**
    @class wxBookPlayerOutline
    Holds a hierarchical index of the book
 */

class wxBookPlayerOutline: public wxObject
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerOutline )

public:
// Constructors

    wxBookPlayerOutline(const wxBookPlayerOutline& outline) { Copy(outline); }
    wxBookPlayerOutline() {}
    ~wxBookPlayerOutline() {}

// Operations

    /// Member initialisation
    void Init() {}

    void operator=(const wxBookPlayerOutline& outline) { Copy(outline); }
    bool operator==(const wxBookPlayerOutline& outline) const { return m_outlineRoot == outline.m_outlineRoot; }
    void Copy(const wxBookPlayerOutline& outline) { m_outlineRoot = outline.m_outlineRoot; }

    /// Clear
    void Clear() { m_outlineRoot.Clear(); }

    /// Get outline root
    const wxBookPlayerSection& GetRoot() const { return m_outlineRoot; }
    wxBookPlayerSection& GetRoot() { return m_outlineRoot; }

    /// Find section for name
    wxBookPlayerSection* FindSectionByName(const wxString& name) const { return m_outlineRoot.FindSectionByName(name); }

    /// Find section for location
    wxBookPlayerSection* FindSectionByLocation(const wxString& location) const { return m_outlineRoot.FindSectionByLocation(location); }

    /// Get next section
    wxBookPlayerSection* GetNextSection(wxBookPlayerSection* section) const;

    /// Get previous section
    wxBookPlayerSection* GetPreviousSection(wxBookPlayerSection* section) const;

    /// Get first section
    wxBookPlayerSection* GetFirstSection() const;

    /// Get first child
    wxBookPlayerSection* GetFirstChild(wxBookPlayerSection* section) const;

    /// Get last child
    wxBookPlayerSection* GetLastChild(wxBookPlayerSection* section) const;

    /// Get next sibling
    wxBookPlayerSection* GetNextSibling(wxBookPlayerSection* section) const;

    /// Get previous sibling
    wxBookPlayerSection* GetPreviousSibling(wxBookPlayerSection* section) const;

    /// Get last section
    wxBookPlayerSection* GetLastSection() const;
    wxBookPlayerSection* GetLastSection(wxBookPlayerSection* section) const;

protected:

    // The top-level section is the book, which may or may not be displayed in the tree
    wxBookPlayerSection m_outlineRoot;
};

/**
    @class wxBookPlayerMetaData
    Holds book metadata
 */

class wxBookPlayerMetaData: public wxObject
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerMetaData )

public:
// Constructors

    wxBookPlayerMetaData() { Init(); }
    wxBookPlayerMetaData(const wxBookPlayerMetaData& data) { Init(); Copy(data); }
    ~wxBookPlayerMetaData() {}

// Operations

    /// Member initialisation
    void Init() {}

    /// Copy
    void Copy(const wxBookPlayerMetaData& data);

    /// Assignment
    void operator=(const wxBookPlayerMetaData& data) { Copy(data); }

    /// Equality
    bool operator==(const wxBookPlayerMetaData& data) const;
    
    /// Clear
    void Clear() { Copy(wxBookPlayerMetaData()); }

// Accessors

    wxString GetAuthors() const { return m_authors; }
    void SetAuthors(const wxString& authors) { m_authors = authors; }

    wxString GetTitle() const { return m_title; }
    void SetTitle(const wxString& title)  { m_title = title; }

    wxString GetCategory() const { return m_category; }
    void SetCategory(const wxString& value) { m_category = value; }

    wxString GetId() const { return m_id; }
    void SetId(const wxString& value) { m_id = value; }

    wxString GetPublisher() const { return m_publisher; }
    void SetPublisher(const wxString& value) { m_publisher = value; }

    wxString GetLanguage() const { return m_language; }
    void SetLanguage(const wxString& value) { m_language = value; }

    wxString GetDescription() const { return m_description; }
    void SetDescription(const wxString& value) { m_description = value; }

    wxString GetContributors() const { return m_contributors; }
    void SetContributors(const wxString& value) { m_contributors = value; }

    wxString GetSubject() const { return m_subject; }
    void SetSubject(const wxString& value) { m_subject = value; }

    wxString GetDate() const { return m_date; }
    void SetDate(const wxString& value) { m_date = value; }

    wxString GetSource() const { return m_source; }
    void SetSource(const wxString& value) { m_source = value; }

    wxString GetEncoding() const { return m_encoding; }
    void SetEncoding(const wxString& value) { m_encoding = value; }

    wxString GetLocation() const { return m_location; }
    void SetLocation(const wxString& value) { m_location = value; }

protected:

    wxString        m_title;
    wxString        m_id; // e.g. ISBN
    wxString        m_authors;
    wxString        m_contributors;
    wxString        m_subject;
    wxString        m_language;
    wxString        m_publisher;
    wxString        m_date;
    wxString        m_description;
    wxString        m_category;
    wxString        m_source; // e.g. URL
    wxString        m_encoding;
    wxString        m_location; // Local location of the book
};

/**
    @class wxBookPlayerData
 
    This is a base class for extra book data (if required).
 */

class wxBookPlayerData: public wxObject
{    
    DECLARE_CLASS( wxBookPlayerData )

public:
// Constructors

    wxBookPlayerData() { Init(); }
    ~wxBookPlayerData() {}

// Operations

    /// Member initialisation
    void Init() {}

    /// Copy
    virtual wxBookPlayerData* Clone() const = 0;

// Accessors

protected:

};

/**
    @class wxBookPlayerContentProvider
    Provides content for the book; must be implemented
    for each type/source of content.
 */

typedef enum
{
    wxBookPlayerContentKindString,
    wxBookPlayerContentKindFile,
    wxBookPlayerContentKindURL
} wxBookPlayerContentKind;

class wxBookPlayerBook;
class wxBookPlayerView;
class wxBookPlayerCtrl;

class wxBookPlayerContentProvider: public wxObject
{    
    DECLARE_CLASS( wxBookPlayerContentProvider )

public:
// Constructors

    wxBookPlayerContentProvider(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    ~wxBookPlayerContentProvider() {}

// Operations

    /// Member initialisation
    void Init() {}

    /// Copy
    void Copy(const wxBookPlayerContentProvider& provider) { m_name = provider.m_name; }

    /// Clone
    //virtual wxBookPlayerContentProvider* Clone() const = 0;

    /// Returns true if this file can be handled by the provider
    virtual bool CanHandle(const wxString& WXUNUSED(filename)) const { return false; }

    /// Returns an array of filters of the form HTB files (*.htb)|*.htb, and extensions
    virtual bool GetFilters(wxArrayString& WXUNUSED(filters), wxArrayString& WXUNUSED(extensions)) const { return false; }

    /// Pass book location
    virtual bool LoadBook(wxBookPlayerBook& book, const wxString& location) = 0;

    /// Unload the current book
    virtual bool UnloadBook(wxBookPlayerBook& book) = 0;

    /// Show the given section
    virtual bool ShowSection(wxBookPlayerBook& book, const wxBookPlayerSection& section) = 0;

    /// Return the current section as a string
    virtual wxString GetSectionText(wxBookPlayerBook& book, const wxBookPlayerSection& section) = 0;

    /// Supports this kind of navigation? Basic support for section navigation
    virtual bool SupportsNavigation(wxBookPlayerView* view, wxBookPlayerBook& book, wxBookPlayerNavigation navigation) const;

    /// Can we navigate to this item?
    virtual bool CanNavigate(wxBookPlayerView* view, wxBookPlayerBook& book, wxBookPlayerNavigation navigation) const;

    /// Go to the next or previous item. But this implies using the view class.
    /// What visual stuff does the content provider do, compared with the view?
    /// Let's assume it then calls back into the view, which might be specialised.
    /// So e.g. DoNavigate.
    virtual bool Navigate(wxBookPlayerView* view, wxBookPlayerBook& book, wxBookPlayerNavigation navigation) const;

    /// Create a view object
    virtual wxBookPlayerView* CreateView() = 0;

// Accessors

    /// Set name
    void SetName(const wxString& name) { m_name = name; }

    /// Get name
    const wxString& GetName() const { return m_name; }

// Static functions for maintaining a number of content providers

    /// Clear providers
    static void ClearProviders();

    /// Add content provider (handler for particular file types or in-memory content)
    static void AddContentProvider(wxBookPlayerContentProvider* provider);

    /// Remove content provider without deleting it
    static bool RemoveContentProvider(wxBookPlayerContentProvider* provider);

    /// Remove content provider by name
    static bool RemoveContentProvider(const wxString& name);

    /// Get content providers
    static wxList& GetContentProviders() { return sm_contentProviders; }

    /// Find content provider by name
    static wxBookPlayerContentProvider* FindContentProvider(const wxString& name);

    /// Find content provider by filename (look at extension)
    static wxBookPlayerContentProvider* FindContentProviderByFilename(const wxString& filename);

    /// Get the number of content providers
    static size_t GetProviderCount() { return sm_contentProviders.GetCount(); }

    /// Get content provider
    static wxBookPlayerContentProvider* GetProvider(size_t i);

    /// Get a combined filter using all the content providers
    static wxString GetFilter();

protected:
    wxString        m_name;

    static wxList   sm_contentProviders;

};

/**
    @class wxBookPlayerNavHistory
    Keeps track of users navigation for the purposes of
    going back and forward.
 */

class wxBookPlayerNavHistory: public wxObject
{    
    DECLARE_CLASS( wxBookPlayerNavHistory )

public:
// Constructors

    wxBookPlayerNavHistory(const wxBookPlayerNavHistory& history) { Init(); Copy(history); }
    wxBookPlayerNavHistory() { Init(); }
    ~wxBookPlayerNavHistory() {}

// Operations

    /// Member initialisation
    void Init();

    /// Copy
    void Copy(const wxBookPlayerNavHistory& history);

    /// Assignment
    void operator=(const wxBookPlayerNavHistory& history) { Copy(history); }

    /// Clear history
    void Clear() { m_locations.Clear(); m_titles.Clear(); m_index = -1; }

    /// Go forward
    virtual bool GoForward();

    /// Can we go forward?
    virtual bool CanGoForward() const;

    /// Go backward
    virtual bool GoBack();

    /// Can we go back?
    virtual bool CanGoBack() const;

    /// Visit this location, pruning any forward locations in the process.
    virtual bool Visit(const wxString& location, const wxString& title);

    /// Go directly to a history index
    virtual bool GoTo(int idx);

// Accessors

    wxArrayString& GetLocations() { return m_locations; }
    const wxArrayString& GetLocations() const { return m_locations; }

    wxArrayString& GetTitles() { return m_titles; }
    const wxArrayString& GetTitles() const { return m_titles; }

    wxString GetCurrentLocation() const;

    wxString GetCurrentTitle() const;

protected:
    wxArrayString   m_locations;
    wxArrayString   m_titles;
    int             m_index;
};

/**
    @class wxBookPlayerBook
    Holds all the data structures for one book
 */

class wxBookPlayerBook: public wxObject
{    
    DECLARE_CLASS( wxBookPlayerBook )

public:
// Constructors

    wxBookPlayerBook(const wxBookPlayerBook& book) { Init(); Copy(book); }
    wxBookPlayerBook() { Init(); }
    ~wxBookPlayerBook();

// Operations

    /// Member initialisation
    void Init();

    /// Copy
    void Copy(const wxBookPlayerBook& book);

    /// Assignment
    void operator=(const wxBookPlayerBook& book) { Copy(book); }

    /// Equality test
    bool operator==(const wxBookPlayerBook& book) const;

    /// Clear data
    void Clear() { m_outline.Clear(); m_metaData.Clear(); SetBookData(NULL); }

    /// Clear view
    void ClearView();

    /// Open book, by finding a suitable provider
    virtual bool OpenBook(const wxString& location, wxBookPlayerCtrl* ctrl);

    /// Close book, cleaning up any temporary resources used by the book
    virtual bool CloseBook();

    /// Load book
    virtual bool LoadBook(const wxString& location, wxBookPlayerContentProvider* provider = NULL);

    /// Get page
    virtual bool ShowSection(const wxBookPlayerSection& section);

// Accessors

    /// Set/get outline
    void SetOutline(const wxBookPlayerOutline& outline) { m_outline = outline; }
    wxBookPlayerOutline& GetOutline() { return m_outline; }
    const wxBookPlayerOutline& GetOutline() const { return m_outline; }

    /// Set/get history
    void SetNavHistory(const wxBookPlayerNavHistory& history) { m_history = history; }
    wxBookPlayerNavHistory& GetNavHistory() { return m_history; }
    const wxBookPlayerNavHistory& GetNavHistory() const { return m_history; }

    /// Set/get metadata
    void SetOutline(const wxBookPlayerMetaData& metaData) { m_metaData = metaData; }
    wxBookPlayerMetaData& GetMetaData() { return m_metaData; }
    const wxBookPlayerMetaData& GetMetaData() const { return m_metaData; }

    /// Set/get current content provider
    void SetContentProvider(wxBookPlayerContentProvider* provider) { m_contentProvider = provider; }
    wxBookPlayerContentProvider* GetContentProvider() const { return m_contentProvider; }

    /// Set/get loaded status
    void SetLoaded(bool loaded) { m_loaded = loaded; }
    bool IsLoaded() const { return m_loaded; }

    /// Set/get extra data, if needed
    void SetBookData(wxBookPlayerData* data);
    wxBookPlayerData* GetBookData() const { return m_bookData; }

    /// Set view
    void SetView(wxBookPlayerView* view);
    
    /// Get view
    wxBookPlayerView* GetView() const { return m_view; }

    /// Create view using the current content provider
    virtual bool CreateView(wxBookPlayerCtrl* ctrl);

    /// Last loaded location
    void SetLocation(const wxString& loc) { m_location = loc; }
    const wxString& GetLocation() const { return m_location; }

protected:

    wxBookPlayerOutline             m_outline;
    wxBookPlayerMetaData            m_metaData;
    wxBookPlayerContentProvider*    m_contentProvider;
    wxBookPlayerData*               m_bookData; // optional extra book data
    wxBookPlayerView*               m_view;
    wxBookPlayerNavHistory          m_history;
    wxString                        m_location; // last loaded location
    bool                            m_loaded;
};

#endif
    // _BKP_BOOK_H_
