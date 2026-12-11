/////////////////////////////////////////////////////////////////////////////
// Name:        richtextinspectorpalette.h
// Purpose:     A generic palette class for implementing HTML list-base
//              inspectors.
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-20
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTINSPECTORPALETTE_H_
#define _RICHTEXTINSPECTORPALETTE_H_

#include "wx/dynarray.h"
#include "uiutils/htmllistboxex.h"
#include "wx/richtext/richtextbuffer.h"
//#include "richtextutils/richtextcontainer.h"

class wxFixedSearchCtrl;
class wxRichTextCtrl;
class wxHtmlCheckListBox;
class wxExternalControllerBook;
class wxRichTextInspectorPalettePanel;
class wxRichTextInspectorHandler;
class wxHtmlLinkEvent;
class wxConfigBase;

#define wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON 1

// A wxChoice is better on Mac (wxComboBox hides some items), and fine on Windows, but
// not so good on wxGTK - large and unnecessary scrolling.
#if defined(__WXMAC__) || defined(__WXMSW__)
#define wxUSE_CHOICE_FOR_TYPE_CTRL 1
#else
#define wxUSE_CHOICE_FOR_TYPE_CTRL 0
#endif

/*
    @class wxRichTextInspectorPaletteItem
    
    Describes an item found in the document and displayed in the inspector.
 */

class wxRichTextInspectorPaletteItem: public wxObject
{
public:
    wxRichTextInspectorPaletteItem(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    wxRichTextInspectorPaletteItem(const wxRichTextInspectorPaletteItem& item) { Copy(item); }

    void Init();
    void Copy(const wxRichTextInspectorPaletteItem& item);
    void operator=(const wxRichTextInspectorPaletteItem& item) { Copy(item); }
    bool operator==(const wxRichTextInspectorPaletteItem& item) const;

    /// Make the description consistent, e.g. remove period at the end of the description.
    void MakeDescriptionConsistent();

    /// The kind of object
    wxString GetKind() const { return m_kind; }
    void SetKind(const wxString& kind) { m_kind = kind; }

    /// The name of the object.
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// An optional id, with no HTML
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    /// The description
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// The details (below the description)
    const wxString& GetDetails() const { return m_details; }
    void SetDetails(const wxString& details) { m_details = details; }

    /// The HTML for the list item.
    const wxString& GetItemHtml() const { return m_html; }
    void SetItemHtml(const wxString& html) { m_html = html; }

    const wxString& GetCustomString1() const { return m_customString1; }
    void SetCustomString1(const wxString& s) { m_customString1 = s; }

    const wxString& GetCustomString2() const { return m_customString2; }
    void SetCustomString2(const wxString& s) { m_customString2 = s; }

    const wxString& GetCustomString3() const { return m_customString3; }
    void SetCustomString3(const wxString& s) { m_customString3 = s; }

    const wxString& GetCustomString4() const { return m_customString4; }
    void SetCustomString4(const wxString& s) { m_customString4 = s; }

    /// The object address
    const wxRichTextObjectAddress& GetObjectAddress() const { return m_objectAddress; }
    wxRichTextObjectAddress& GetObjectAddress() { return m_objectAddress; }
    void SetObjectAddress(const wxRichTextObjectAddress& address) { m_objectAddress = address; }

    /// The object address within a footnote, if any
    const wxRichTextObjectAddress& GetFootnoteObjectAddress() const { return m_footnoteObjectAddress; }
    wxRichTextObjectAddress& GetFootnoteObjectAddress() { return m_footnoteObjectAddress; }
    void SetFootnoteObjectAddress(const wxRichTextObjectAddress& address) { m_footnoteObjectAddress = address; }

    long GetDocumentId() const { return m_documentId; }
    void SetDocumentId(long id) { m_documentId = id; }

    const wxString& GetProjectId() const { return m_projectId; }
    void SetProjectId(const wxString& id) { m_projectId = id; }

    /// Original ordering in the list
    int GetOrder() const { return m_order; }
    void SetOrder(int o) { m_order = o; }

    /// Allows renumbering to be done when positions change
    const wxString& GetNameFormatString() const { return m_nameFormatString; }
    void SetNameFormatString(const wxString& str) { m_nameFormatString = str; }

    /// HTML creation flags
    int GetDisplayOptions() const { return m_displayOptions; }
    void SetDisplayOptions(int options) { m_displayOptions = options; }

    /// Index of object in the document, e.g. for fixed layout document.
    /// Zero for a normal document.
    int GetObjectIndex() const { return m_objectIndex; }
    void SetObjectIndex(int idx) { m_objectIndex = idx; }

    /// The range of the selection - used by e.g. a "find" type.
    /// If this is not -1, -1, then object address refers to the container.
    const wxRichTextRange& GetRange() const { return m_richTextRange; }
    wxRichTextRange& GetRange() { return m_richTextRange; }
    void SetRange(const wxRichTextRange& range) { m_richTextRange = range; }

    const wxRichTextRange& GetFootnoteRange() const { return m_footnoteRichTextRange; }
    wxRichTextRange& GetFootnoteRange() { return m_footnoteRichTextRange; }
    void SetFootnoteRange(const wxRichTextRange& range) { m_footnoteRichTextRange = range; }

    /// Make and set a unique id from the document id, object index, and object address.
    static wxString MakeUniqueId(const wxString& projectId, long docId, int objectIdx, const wxRichTextObjectAddress& address, const wxRichTextRange& range, const wxRichTextObjectAddress& footnoteAddress = wxRichTextObjectAddress(), const wxRichTextRange& footnoteRange = wxRichTextRange(-1, -1));

public:
    wxString                m_kind;
    wxString                m_name;
    wxString                m_id; // Not HTML
    wxString                m_projectId;
    wxString                m_html;
    wxString                m_tagName;
    wxString                m_customString1;
    wxString                m_customString2;
    wxString                m_customString3;
    wxString                m_customString4;
    wxString                m_description;
    wxString                m_details;
    wxString                m_nameFormatString; // Allows renumbering to be done when positions change
    long                    m_documentId;
    int                     m_order; // Original ordering in the list
    wxRichTextRange         m_richTextRange;
    wxRichTextRange         m_footnoteRichTextRange;
    int                     m_displayOptions; // HTML creation flags

    // Index of object in the document, e.g. for fixed layout document.
    // Zero for a normal document.
    int                     m_objectIndex;

    // The address of the object or relevant container at the top-level
    wxRichTextObjectAddress m_objectAddress;

    // The address of the object or relevant container inside the footnote.
    // To find a container within the footnote, first find the footnote object in m_objectAddress.
    // Then open up the footnote object that's found and find the range or object within m_footnoteObjectAddress.
    wxRichTextObjectAddress m_footnoteObjectAddress;
};

WX_DECLARE_OBJARRAY(wxRichTextInspectorPaletteItem, wxRichTextInspectorPaletteItemArray);

/*
  @class wxRichTextInspectorPaletteList
 
  A list of all the objects to be displayed in a palette, as collected by a handler.
 */

class wxRichTextInspectorPaletteList: public wxObject
{
public:    
    wxRichTextInspectorPaletteList() { Init(); }
    wxRichTextInspectorPaletteList(const wxRichTextInspectorPaletteList& list) { Copy(list); }

    /// Initialize
    void Init();

    /// Sort the objects by name
    void Sort();
    
    /// Renumber items that have format strings
    void Renumber(wxRichTextInspectorHandler* handler);

    /// Compare two items
    int SortComparison(wxRichTextInspectorPaletteItem& item1, wxRichTextInspectorPaletteItem& item2);

    /// Copy
    void Copy(const wxRichTextInspectorPaletteList& list);

    /// Clear
    void Clear() { m_items.Clear(); }

    /// Add an item
    void AddObject(wxRichTextInspectorPaletteItem& item) { m_items.Add(item); }

    /// Delete an object description
    void Remove(int idx) { m_items.RemoveAt(idx); }

    /// Find the index for a name
    int Find(const wxString& name) const;

    /// Find the index for an id and document id
    int FindById(const wxString& id, long docId) const;

    /// Find object by name
    wxRichTextInspectorPaletteItem* FindObjectByName(const wxString& name) const;
    
    /// Returns the number of objects
    size_t GetCount() const { return m_items.GetCount(); }
    
    /// Returns the object array
    const wxRichTextInspectorPaletteItemArray& GetItems() const { return m_items; }
    wxRichTextInspectorPaletteItemArray& GetItems() { return m_items; }

    /// Returns an object
    const wxRichTextInspectorPaletteItem& GetItem(size_t i) const { return m_items[i]; }
    wxRichTextInspectorPaletteItem& GetItem(size_t i) { return m_items[i]; }

    /// The current type used to make this list
    const wxString& GetType() const { return m_type; }
    void SetType(const wxString& type) { m_type = type; }

public:    
    wxRichTextInspectorPaletteItemArray m_items;
    wxString    m_type;
};

/*
    @class wxRichTextInspectorHandler
    
    The base class for handlers that implement the appropriate functionality for a given mode.
 */

class wxRichTextInspectorHandler: public wxEvtHandler
{
    DECLARE_CLASS(wxRichTextInspectorHandler)
public:
    enum { HTMLConversion_Auto = 0x0, HTMLConversion_Convert = 0x01, HTMLConversion_DoNotConvert = 0x02,
            HTMLConversion_DoNotTruncateDescription = 0x04 };

    wxRichTextInspectorHandler(const wxString& name) { Init(); m_name = name; }

    void Init() {}
    
    /// The name of the handler, e.g. "bookmarks". It won't be displayed to the user.
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// The description
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }
    
    /// Returns @true if this handler supports the specified type
    virtual bool Handles(const wxString& type) = 0;

    /// Enumerates the types and display names for those types supported by the handler.
    virtual bool EnumerateSupportedTypes(wxArrayString& types, wxArrayString& displayNames) = 0;

    /// Should this type's list have an initial selection?
    virtual bool HasInitialSection(const wxString& type) { return false; }

    /// Should items of this type be renumbered when only some documents are regenerated?
    virtual bool CanRenumber(const wxString& type) const { return false; }

    /// Should we show the information pane? Used in e.g. Find inspector type to show
    /// the current search criteria
    virtual bool ShowsInformationPane(const wxString& type) { return false; }

    /// Show optional information in the information pane, e.g. search criteria for Find.
    virtual bool ShowInformation(const wxString& type, wxHtmlWindow* ctrl) { return false; }

    /// Should we show the options list (a wxHtmlCheckListBox)?
    virtual bool ShowsOptionsList(const wxString& type) { return false; }

    /// Show options in an HTML checklistbox
    virtual bool ShowOptions(const wxString& type, wxHtmlCheckListBox* ctrl) { return false; }

    /// Option was toggled: pass current value
    virtual bool OptionToggled(const wxString& type, wxHtmlCheckListBox* ctrl, int optionIdx, bool value) { return false; }

    /// Should we implement a custom panel for this type?
    virtual bool ShowsCustomPanel(const wxString& type) { return false; }

    /// Creates the custom panel for this type. It should be added to 'parent'
    /// with 'type' as the name.
    virtual bool CreateCustomPanel(const wxString& type, wxExternalControllerBook* parent) { return false; }

    /// Gets the ideal size of the custom panel, for layout. If wxDefaultSize is returned, uses the min size.
    virtual wxSize GetCustomPanelSize(const wxString& type, wxExternalControllerBook* parent) { return wxDefaultSize; }

    /// Updates the custom panel
    virtual bool ShowCustomPanel(const wxString& type, wxRichTextInspectorPalettePanel* panel) { return false; }

    /// Get the project name for the given document id (or active project)
    virtual wxString GetProjectName(long documentId) = 0;

    /// Gets a help topic for the type, or returns the standard one.
    virtual int GetHelpTopic(const wxString& type) = 0;

    /// Does pre-search functionality such as caching information to speed up the search
    virtual void PreSearch(wxRichTextInspectorPalettePanel* panel, const wxString& type) {}

    /// Fills the list from a rich text buffer.
    virtual bool FillList(wxRichTextInspectorPalettePanel* panel, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer, long documentId, int objectIndex) = 0;

    /// Fills the list from all documents in the current project
    virtual bool FillListAllDocuments(wxRichTextInspectorPalettePanel* panel, const wxString& type, wxRichTextInspectorPaletteList& list, long currentDocumentId) = 0;

    /// Implement selection behaviour
    virtual bool OnSelect(const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextInspectorPaletteItem& item, wxRichTextInspectorPalettePanel* palettePanel, wxRichTextCtrl* ctrl) = 0;

    /// Activates default functionality (double-click or return) for a given item
    virtual bool OnActivate(const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextInspectorPaletteItem& item, wxRichTextInspectorPalettePanel* palettePanel, wxRichTextCtrl* ctrl) = 0;

    /// Activates OnIdle functionality
    virtual bool OnIdle(const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextInspectorPalettePanel* palettePanel, wxRichTextCtrl* ctrl) { return false; }

    /// Responds to HTML click events. Return @false if it was not handled.
    virtual bool OnURLClick(wxRichTextInspectorPalettePanel* WXUNUSED(panel), wxRichTextInspectorPaletteList* WXUNUSED(list), wxRichTextCtrl* WXUNUSED(ctrl), const wxString& WXUNUSED(type), const wxString& WXUNUSED(url)) { return false; }

    // Add All Documents/All Projects menu items
    virtual void AddSearchAllOptions(wxRichTextInspectorPalettePanel* panel, wxMenu* menu);

    /// Show a menu for the "..." button.
    virtual bool ShowMoreMenu(wxRichTextInspectorPalettePanel* panel, const wxString& type);

    /// Activates a context menu for the item
    virtual bool OnContextMenu(wxRichTextInspectorPalettePanel* panel, const wxString& type, int hitIdx, const wxPoint& pt) = 0;

    /// Helper function for handlers - adds an item based on a name and a description.
    /// name may be HTML.
    wxRichTextInspectorPaletteItem& AddItem(const wxString& name, const wxString& descr, wxRichTextObject* obj, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
        long documentId, int objectIndex, int flags = HTMLConversion_Auto, const wxString& id = wxEmptyString,
        wxRichTextObject* footnoteObj = NULL, const wxRichTextRange& footnoteRange = wxRichTextRange(-1,-1))
    {
        return AddItem(name, descr, wxEmptyString, obj, type, list, buffer, documentId, objectIndex, flags, id, wxRichTextRange(-1,-1), footnoteObj, footnoteRange);
    }

    /// As above, but using object address
    wxRichTextInspectorPaletteItem& AddItem(const wxString& name, const wxString& descr, const wxRichTextObjectAddress& objAddress, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
        long documentId, int objectIndex, int flags = HTMLConversion_Auto, const wxString& id = wxEmptyString,
        const wxRichTextObjectAddress& footnoteObjAddress = wxRichTextObjectAddress(), const wxRichTextRange& footnoteRange = wxRichTextRange(-1,-1))
    {
        return AddItem(name, descr, wxEmptyString, objAddress, type, list, buffer, documentId, objectIndex, flags, id, wxRichTextRange(-1,-1), footnoteObjAddress, footnoteRange);
    }

    /// Helper function for handlers - adds an item based on a name, a description and optional details
    wxRichTextInspectorPaletteItem& AddItem(const wxString& name, const wxString& descr, const wxString& details, wxRichTextObject* obj, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
        long documentId, int objectIndex, int flags = HTMLConversion_Auto, const wxString& id = wxEmptyString, const wxRichTextRange& range = wxRichTextRange(-1,-1),
        wxRichTextObject* footnoteObj = NULL, const wxRichTextRange& footnoteRange = wxRichTextRange(-1,-1));

    /// As above, but uses addresses instead of object pointers
    wxRichTextInspectorPaletteItem& AddItem(const wxString& name, const wxString& descr, const wxString& details, const wxRichTextObjectAddress& objAddress, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
        long documentId, int objectIndex, int flags = HTMLConversion_Auto, const wxString& id = wxEmptyString, const wxRichTextRange& range = wxRichTextRange(-1,-1),
        const wxRichTextObjectAddress& footnoteObjAddress = wxRichTextObjectAddress(), const wxRichTextRange& footnoteRange = wxRichTextRange(-1,-1));

    /// Creates the HTML
    virtual void SetHtml(wxRichTextInspectorPaletteItem& item);

    /// Helper for formatting a name with a number
    static wxString FormatName(const wxString& formatStr, int n);

public:
    wxString                m_name;
    wxString                m_description;
};

WX_DEFINE_EXPORTED_ARRAY_PTR(wxRichTextInspectorHandler*, wxRichTextInspectorHandlerPtrArray);

/*!
    @class wxRichTextInspectorPaletteListBox

    An HTML list box for showing the available objects.
 */

class wxRichTextInspectorPaletteListBox: public wxHtmlListBoxEx
{
    DECLARE_CLASS(wxRichTextInspectorPaletteListBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextInspectorPaletteListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxRichTextInspectorPaletteListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    wxRichTextInspectorPaletteList* GetPaletteList() const { return m_paletteList; }
    void SetPaletteList(wxRichTextInspectorPaletteList* list) { m_paletteList = list; }

    /// Updates the list, for example if the results changed
    void UpdateView();

    void OnChar(wxKeyEvent& event);

protected:

    wxRichTextInspectorPaletteList* m_paletteList;
};

/*!
    @class wxRichTextInspectorPalettePanel

    The panel containing the object list and other controls.
 */

class wxRichTextInspectorPalettePanel: public wxPanel
{
    DECLARE_CLASS(wxRichTextInspectorPalettePanel)
    DECLARE_EVENT_TABLE()

public:
    enum { RefreshRequest_None, RefreshRequest_All, RefreshRequest_SpecifiedDocuments };

    wxRichTextInspectorPalettePanel() { Init(); }
    wxRichTextInspectorPalettePanel(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);
    ~wxRichTextInspectorPalettePanel();

    /// Allow custom controls
    virtual void AddFurtherControls(wxSizer* parentHorizontalSizer, wxSizer* regularControlsSizer) {}

    void Init();

    wxRichTextInspectorPaletteListBox* GetListBox() const { return m_listBox; }

    /// Shows a menu
    bool ShowContextMenu(bool showAtItemPosition, const wxPoint& pos, wxWindow* eventSource);

    /// Performs the default action on double-click or enter.
    virtual void DoDefaultAction();

    /// Gets/sets the associated rich text control
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }
    void SetRichTextCtrl(wxRichTextCtrl* ctrl, long currentDocId) { m_richTextCtrl = ctrl; m_currentDocumentId = currentDocId; }

    /// Gets the options check list control
    wxHtmlCheckListBox* GetOptionsCheckListBox() const { return m_optionsCheckListCtrl; }

    /// Get the book containing custom panels per inspector type
    wxExternalControllerBook* GetCustomPanelBookCtrl() const { return m_customPanelBookCtrl; }

    /// Gets the selected item, if any
    wxRichTextInspectorPaletteItem* GetSelection();

    /// Set the selection and do the selection action
    virtual void SetSelection(int idx, bool ensureVisible = false);
    //virtual int GetSelectionIndex() const;

    long GetCurrentDocumentId() const { return m_currentDocumentId; }
    void SetCurrentDocumentId(long id) { m_currentDocumentId = id; }

    virtual int GetCurrentObjectIndex() const { return 0; }

    /// Whether using tooltips
    bool IsUsingTooltips() const { return m_usingTooltips; }
    void SetUsingTooltips(bool b) { m_usingTooltips = b; }

    /// Disable context menu if used from e.g. a modal dialog.
    bool IsContextMenuEnabled() const { return m_enableContextMenu; }
    void EnableContextMenu(bool b) { m_enableContextMenu = b; }

    /// Disable double-click if used from e.g. a modal dialog.
    /// TODO: make behaviour configurable so sends event that can be used
    /// to close dialog and select item simultaneously.
    bool IsDoubleClickEnabled() const { return m_enableDoubleClick; }
    void EnableDoubleClick(bool b) { m_enableDoubleClick = b; }
    
    void SetDoubleClickEndsDialog(bool b) { m_doubleClickEndsDialog = b; }
    bool GetDoubleClickEndsDialog() const { return m_doubleClickEndsDialog; }

    /// Set/get modified status as set by NotifyModified called from editor
    bool IsModified() const { return m_refreshRequestStatus != RefreshRequest_None; }
    //bool IsModified() const { return m_sourceIsModified; }
    //void SetModified(bool mod) { m_sourceIsModified = mod; }

    int GetRefreshRequestStatus() const { return m_refreshRequestStatus; }
    void SetRefreshRequestStatus(int status) { m_refreshRequestStatus = status; }

    wxArrayInt& GetModifiedDocuments() { return m_modifiedDocuments; }
    const wxArrayInt& GetModifiedDocuments() const { return m_modifiedDocuments; }
    void SetModifiedDocuments(const wxArrayInt& arr) { m_modifiedDocuments = arr; }

    /// Set/get the last-modified time so we can judge when to do delayed updating
    long GetTimeModified() const { return m_timeModified; }
    void SetTimeModified(long time) { m_timeModified = time; }

    /// Set/get the last-updated time for handler OnIdle processing so we can judge when to do delayed updating
    long GetHandlerOnIdleTimeModified() const { return m_handlerOnIdleTimeModified; }
    void SetHandlerOnIdleTimeModified(long time) { m_handlerOnIdleTimeModified = time; }

    /// Call from editor to notify that a change has occurred. Won't result in immediate update.
    /// If docId is not -1, will add to the modified documents list in order
    /// to refresh only the marked document(s) - but only if haven't already given
    /// a full refresh request.
    void NotifyModified(long docId = -1);

    /// Call to suppress notification, for example if we're modifying text from
    /// within the Inspector, updating the list ourselves, and we don't need it refreshed again.
    void BeginSuppressNotification() { m_notificationSuppressionCount ++; }
    void EndSuppressNotification() { m_notificationSuppressionCount --; }
    bool SuppressingNotification() const { return m_notificationSuppressionCount > 0; }

    /// Call to remove the delay before updating, just this time
    void ShowImmediately(bool show = true) { m_showImmediately = show; }
    bool GetShowImmediately() const { return m_showImmediately; }

    /// Call to freeze refresh, during other operations that will affect the list.
    void FreezeInspector() { m_freezeCount ++; }

    /// Thaw
    void ThawInspector() { m_freezeCount --; }

    /// Is the Inspector frozen??
    bool IsInspectorFrozen() const { return (m_freezeCount > 0); }

    /// A note of whether a global search was the last thing done. If so,
    /// don't need to always refresh when we activate a document - unless it
    /// was a different project.
    void SetGlobalSearchDone(bool done) { m_globalSearchDone = done; }
    bool GetGlobalSearchDone() const { return m_globalSearchDone; }

    /// What project the search was last done on
    void SetSearchedProject(const wxString& projectName) { m_searchedProject = projectName; }
    wxString GetSearchedProject() const { return m_searchedProject; }

#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    bool GetSearchAllDocuments() const { return m_searchAllDocuments; }
    void SetSearchAllDocuments(bool b) { m_searchAllDocuments = b; }
#endif

    bool GetSearchAllProjects() const { return m_searchAllProjects; }
    void SetSearchAllProjects(bool b) { m_searchAllProjects = b; }

    void SetCurrentType(const wxString& type) { m_currentType = type; }
    wxString GetCurrentType() { return m_currentType; }

    wxFixedSearchCtrl* GetSearchCtrl() const { return m_searchCtrl; }

    /// Override to make this return false if the current document doesn't support
    /// searching all documents.
    virtual bool CanSearchAllDocuments() { return true; }

    /// Temporarily suppress resetting the list during refresh
    static bool GetSuppressSelectionReset() { return sm_suppressSelectionReset; }
    static void SetSuppressSelectionReset(bool b) { sm_suppressSelectionReset = b; }

    /// Temporarily disable acting during selection, for right-clicking
    bool GetDisableSelection() const { return m_disableSelection; }
    void SetDisableSelection(bool b) { m_disableSelection = b; }

    /// Is this window or one of its child controls focused?
    bool IsWindowFocused() const;

    wxConfigBase* GetConfig() { return m_config; }
    virtual void SetConfig(wxConfigBase* config);
        
    /// Initialise by querying handlers and enumerating types and names
    bool InitialiseTypes();
    
    /// Refresh for the current type
    void RefreshInspector(bool forceRefreshAll = false);

    /// Refresh just the existing items and item count
    void UpdateInspectorView();

    /// Clear the list, and reset the wxRTC pointer
    void ClearInspector();

    /// Clear the list only
    void ClearInspectorList();

    /// Set the item count display
    void ShowItemCount(bool update = false);

    /// Clear the item count display
    void ClearItemCount();

    /// Set the type and show the search results
    bool ShowType(const wxString& typeName);

    /// A chance to do something when selecting the type, before
    /// refreshing the data
    virtual void SelectingType(const wxString& type) { }

    /// Shows the custom panel
    void ShowCustomPanel();

    /// Get a help topic
    virtual int GetHelpTopic();

    static wxRichTextInspectorHandlerPtrArray& GetHandlers() { return sm_handlers; }
    static void AddHandler(wxRichTextInspectorHandler* handler) { sm_handlers.Add(handler); }
    static void ClearHandlers();
    static wxRichTextInspectorHandler* FindHandlerByType(const wxString& type);

    const wxRichTextInspectorPaletteList& GetItems() const { return m_items; }
    wxRichTextInspectorPaletteList& GetItems() { return m_items; }
    void SetItems(const wxRichTextInspectorPaletteList& items) { m_items = items; }    

    bool GetUseBitmapMenuButton() const { return m_useBitmapMenuButton; }
    void SetUseBitmapMenuButton(bool b) { m_useBitmapMenuButton = b; }

    bool GetAllowMultiProjectSearch() const { return m_allowMultiProjectSearch; }
    void SetAllowMultiProjectSearch(bool b) { m_allowMultiProjectSearch = b; }

    /// Get the display name for the type
    wxString GetDisplayNameForType(const wxString& inspectorType) const;

    void OnChoice(wxCommandEvent& event);
    void OnDoubleClickList(wxCommandEvent& event);
    void OnContextMenu(wxContextMenuEvent& event);
    void OnSearchTextUpdated(wxCommandEvent& event);
    void OnSearchEnter(wxCommandEvent& event);
    void OnPreviousClick(wxCommandEvent& event);
    void OnSearchPreviousUpdate(wxUpdateUIEvent& event);
    void OnSearchNextClick(wxCommandEvent& event);
    void OnSearchNextUpdate(wxUpdateUIEvent& event);
    void ShowCurrentResult(bool doSelectionAction = true);
    void OnIdle(wxIdleEvent& event);
    void OnRefresh(wxCommandEvent& event);
    void OnSelect(wxCommandEvent& event);
    void OnURLClick(wxHtmlLinkEvent& event);
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    void OnMenuButton(wxCommandEvent& event);
    void OnSearchAllDocuments(wxCommandEvent& event);
#endif
    void OnSearchAllProjects(wxCommandEvent& event);
    void OnSearchSingleDocument(wxCommandEvent& event);
    void OnToggleOption(wxCommandEvent& event);

    void DoSearch();

    wxRichTextInspectorPaletteListBox* m_listBox;
    wxRichTextCtrl*         m_richTextCtrl;
    wxFixedSearchCtrl*      m_searchCtrl;
#if wxUSE_CHOICE_FOR_TYPE_CTRL
    wxChoice*               m_typeChoiceCtrl;
#else
    wxComboBox*             m_typeChoiceCtrl;
#endif
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    wxWindow*               m_menuButton;
#endif
    wxBitmapButton*         m_nextButton;
    wxBitmapButton*         m_previousButton;
    wxStaticText*           m_countCtrl;
    wxHtmlWindow*           m_informationHTMLCtrl;
    wxHtmlCheckListBox*     m_optionsCheckListCtrl;
    wxExternalControllerBook*   m_customPanelBookCtrl;

    wxArrayInt              m_searchResults;
    int                     m_currentResult;

    bool                    m_enableContextMenu;
    bool                    m_enableDoubleClick;
    bool                    m_doubleClickEndsDialog;

    bool                    m_usingTooltips;
    
    // Each type corresponds to a display name, e.g. "bookmarks"/"Bookmarks", as enumerated
    // by all handlers.
    wxArrayString           m_types;
    wxArrayString           m_displayNames;
    wxString                m_currentType;
    wxString                m_lastDisplayedType;
    long                    m_currentDocumentId;
    
    wxRichTextInspectorPaletteList m_items;

    wxArrayInt              m_modifiedDocuments;
    int                     m_refreshRequestStatus;
    long                    m_timeModified;
    long                    m_handlerOnIdleTimeModified;
    bool                    m_showImmediately;
    bool                    m_globalSearchDone;
    wxString                m_searchedProject;
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    bool                    m_searchAllDocuments;
#endif
    bool                    m_searchAllProjects;
    wxConfigBase*           m_config;

    static wxRichTextInspectorHandlerPtrArray   sm_handlers;
    static bool             sm_suppressSelectionReset;
    bool                    m_disableSelection;
    int                     m_freezeCount;
    int                     m_notificationSuppressionCount;
    bool                    m_useBitmapMenuButton;
    bool                    m_allowMultiProjectSearch;

    wxSizer*                m_controlTopSizer;
};

// Utility class for freezing inspector refresh in scope
class wxRichTextInspectorFreezer
{
public:
    wxRichTextInspectorFreezer(wxRichTextInspectorPalettePanel* panel)
    { m_panel = panel; if (m_panel) m_panel->FreezeInspector(); }

    ~wxRichTextInspectorFreezer() { if (m_panel) m_panel->ThawInspector(); }

    wxRichTextInspectorPalettePanel* m_panel;
};

// Utility class for suppressing inspector notification in scope
class wxRichTextInspectorNotificationSuppressor
{
public:
    wxRichTextInspectorNotificationSuppressor(wxRichTextInspectorPalettePanel* panel)
    { m_panel = panel; if (m_panel) m_panel->BeginSuppressNotification(); }

    ~wxRichTextInspectorNotificationSuppressor() { if (m_panel) m_panel->EndSuppressNotification(); }

    wxRichTextInspectorPalettePanel* m_panel;
};

/*!
    @class wxRichTextInspectorPaletteSearchCtrlEventHandler

    An event handler to intercept key events.
 */

class wxRichTextInspectorPaletteSearchCtrlEventHandler: public wxEvtHandler
{
    DECLARE_EVENT_TABLE()
public:

    wxRichTextInspectorPaletteSearchCtrlEventHandler(wxRichTextInspectorPalettePanel* panel) { m_panel = panel; }

    void OnKeyDown(wxKeyEvent& event);

    wxRichTextInspectorPalettePanel* m_panel;
};

// Temporarily disable selection changes during the scope of the variable
class wxRichTextInspectorDisabler
{
public:
    wxRichTextInspectorDisabler(wxRichTextInspectorPalettePanel* inspector)
    {
        m_inspector = inspector;
        m_inspector->SetDisableSelection(true);
    }
    ~wxRichTextInspectorDisabler();
    wxRichTextInspectorPalettePanel* m_inspector;
};

#define wxID_RICHTEXT_INSPECTOR_PALETTE                    30500
#define wxID_RICHTEXT_INSPECTOR_PALETTE_SEARCH             30501
#define wxID_RICHTEXT_INSPECTOR_PALETTE_PREVIOUS_RESULT    30502
#define wxID_RICHTEXT_INSPECTOR_PALETTE_NEXT_RESULT        30503
#define wxID_RICHTEXT_INSPECTOR_PALETTE_CHOICES            30504
#define wxID_RICHTEXT_INSPECTOR_PALETTE_REFRESH            30505
#define wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON        30506
#define wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS      30507
#define wxID_RICHTEXT_INSPECTOR_PALETTE_HELP               30508
#define wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS       30509
#define wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT    30510
#define wxID_RICHTEXT_INSPECTOR_PALETTE_PREFERENCES        30511
 
#endif
    // _RICHTEXTINSPECTORPALETTE_H_
