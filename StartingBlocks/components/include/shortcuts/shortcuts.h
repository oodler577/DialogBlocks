/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuts.h
// Purpose:     Shortcut customisation classes
// Author:      Julian Smart
// Modified by:
// Created:     2011-01-01
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef __SHORTCUTS_H__
#define __SHORTCUTS_H__

#include "wx/dialog.h"
#include "wx/dynarray.h"
#include "wx/accel.h"
#include "uiutils/htmllistboxex.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxShortcutFavouritesListBox;
class wxAcceleratorEntry;

// wxWidgets-independent values that we have been using since wxWidgets 2.8.

enum
{
    wxSHORTCUT_ACCEL_NORMAL     =  0x0000,   // no modifiers
    wxSHORTCUT_ACCEL_ALT        =  0x0001,   // hold Alt key down
    wxSHORTCUT_ACCEL_CTRL       =  0x0002,   // hold Ctrl/Cmd key down
    wxSHORTCUT_ACCEL_SHIFT      =  0x0004,   // hold Shift key down
    wxSHORTCUT_ACCEL_RAW_CTRL   =  0x0008    // hold Raw Control key down on Mac
};

/**
    @class wxShortcutInfo

    Implements the basic information for a keyboard shortcut - key, flags, and whether enabled.
  */

class wxShortcutInfo
{
public:
    wxShortcutInfo() { Init(); }
    wxShortcutInfo(const wxShortcutInfo& info) { Copy(info); }

    bool operator==(const wxShortcutInfo& info) const { return m_shortcutFlags == info.m_shortcutFlags && m_enabled == info.m_enabled && m_shortcutKey == info.m_shortcutKey; }

    void Init() { m_shortcutFlags = 0; m_shortcutKey = 0; m_enabled = false; }

    void Copy(const wxShortcutInfo& info) { m_shortcutFlags = info.m_shortcutFlags; m_shortcutKey = info.m_shortcutKey; m_enabled = info.m_enabled; }
    void operator=(const wxShortcutInfo& info) { Copy(info); }

    /// Set/get flags in internal (not precisely wxWidgets) form.
    void SetInternalShortcutFlags(int flags) { m_shortcutFlags = flags; }
    int GetInternalShortcutFlags() const { return m_shortcutFlags; }

    /// Translate wxWidgets to internal form for the current platform/version.
    void SetTranslatedShortcutFlags(int flags);

    /// Translate internal form to wxWidgets form for the current platform/version.
    int GetTranslatedShortcutFlags() const;

    void SetShortcutKey(int key) { m_shortcutKey = key; }
    int GetShortcutKey() const { return m_shortcutKey; }

    void Enable(bool enable) { m_enabled = enable; }
    bool IsEnabled() const { return m_enabled; }

    /// Parses the accelerator (should have no \t)
    bool ParseShortcut(const wxString& str);

    /// Returns a string representing the accelerator
    wxString GetAccelString() const;

public:
    int                 m_shortcutFlags; // wxACCEL_ALT, wxACCEL_SHIFT, wxACCEL_CTRL, wxACCEL_NORMAL
    int                 m_shortcutKey;
    bool                m_enabled;
};


/** @class wxShortcutCommand
    Information about a single shortcut
 */

class wxShortcut: public wxObject
{
public:
    wxShortcut() { Init(); }
    wxShortcut(const wxShortcut& shortcut) { Copy(shortcut); }

    void Init();
    void Copy(const wxShortcut& shortcut);
    void operator=(const wxShortcut& shortcut) { Copy(shortcut); }
    bool operator==(const wxShortcut& shortcut) const;
    bool MostlyEq(const wxShortcut& shortcut) const;

    /// Set the primary entry to the accelerator entry, returning true if there
    /// was a primary shortcut
    bool SetPrimary(wxAcceleratorEntry& entry, int cmdId = -1);

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    void SetCmd(int cmd) { m_cmd = cmd; }
    int GetCmd() const { return m_cmd; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetCategory(const wxString& category) { m_category = category; }
    const wxString& GetCategory() const { return m_category; }

    void SetMenuLabel(const wxString& label) { m_menuLabel = label; }
    const wxString& GetMenuLabel() const { return m_menuLabel; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetPrimaryShortcut(const wxShortcutInfo& info) { m_primaryShortcut = info; }
    const wxShortcutInfo& GetPrimaryShortcut() const { return m_primaryShortcut; }
    wxShortcutInfo& GetPrimaryShortcut() { return m_primaryShortcut; }

    void SetSecondaryShortcut(const wxShortcutInfo& info) { m_secondaryShortcut = info; }
    const wxShortcutInfo& GetSecondaryShortcut() const { return m_secondaryShortcut; }
    wxShortcutInfo& GetSecondaryShortcut() { return m_secondaryShortcut; }

    void SetDefaultShortcut(const wxShortcutInfo& info) { m_defaultShortcut = info; }
    const wxShortcutInfo& GetDefaultShortcut() const { return m_defaultShortcut; }
    wxShortcutInfo& GetDefaultShortcut() { return m_defaultShortcut; }

  // If present, names a dynamic menu so we can duplicate commands/shortcuts between menus
    const wxString& GetDynamicMenuGroup() const { return m_dynamicMenuGroup; }
    void SetDynamicMenuGroup(const wxString& group) { m_dynamicMenuGroup = group; }

#if 0
    void Enable(bool enable) { m_enabled = enable; }
    bool IsEnabled() const { return m_enabled; }
#endif
    void SetFavourite(bool fav) { m_isFavourite = fav; }
    bool IsFavourite() const { return m_isFavourite; }

    void SetStringValue(const wxString& str) { m_stringValue = str; }
    const wxString& GetStringValue() const { return m_stringValue; }

    const wxString& GetFontName() const { return m_fontName; }
    void SetFontName(const wxString& fontName) { m_fontName = fontName; }

    bool IsMenuItem() const { return m_isMenuItem; }
    void SetMenuItem(bool b) { m_isMenuItem = b; }

    const wxString& GetType() const { return m_type; }
    void SetType(const wxString& str) { m_type = str; }

    int GetItemKind() const { return m_itemKind; }
    void SetItemKind(int kind) { m_itemKind = kind; }

    static wxArrayString GetCategoryArray(const wxString& category);

public:
    wxString            m_type;
    int                 m_cmd;
    wxString            m_name;
    wxString            m_category;
    wxString            m_menuLabel;     // if present, is used for a menu label instead of name
    wxString            m_description;
    wxString            m_dynamicMenuGroup;  // If present, names a dynamic menu so we can duplicate commands/shortcuts between menus
    wxShortcutInfo      m_primaryShortcut;
    wxShortcutInfo      m_secondaryShortcut;
    wxShortcutInfo      m_defaultShortcut;
    //bool                m_enabled;
    bool                m_isFavourite;
    bool                m_isMenuItem;
    int                 m_itemKind;
    wxString            m_stringValue;      // Command or string
    wxString            m_fontName;         // Optional font name if symbol
};

WX_DECLARE_OBJARRAY(wxShortcut, wxShortcutArray);

class wxShortcutHashMap;
class wxShortcutUtils;

/** @class wxShortcuts
    Represents a set of shortcuts. Used to store all shortcuts, and also
    temporary sets of shortcuts.
 */

class wxShortcuts: public wxObject
{
public:
    wxShortcuts() { Init(); }

    wxShortcuts(const wxShortcuts& shortcuts) { Copy(shortcuts); }
    ~wxShortcuts();

    void Init();
    void Copy(const wxShortcuts& shortcuts);
    void operator=(const wxShortcuts& shortcuts) { Copy(shortcuts); }
    bool operator==(const wxShortcuts& shortcuts) const;

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    static int CmpFunc(wxShortcut** shortcut1, wxShortcut** shortcut2);

    void Sort();

    int FindByName(const wxString& name) const;
    int FindByCategoryAndName(const wxString& category, const wxString& name) const;
    int FindByCmd(int cmd) const;
    int FindByShortcut(int key, int flags, bool isPrimary = true) const;
    int FindBySymbol(const wxString& symbol, const wxString& category = wxT("Symbols")) const;

    // Returns an array of command ids for all matching shortcuts found
    wxArrayInt FindCmdsByShortcut(int key, int flags, bool isPrimary = true) const;

    // Returns an array of indexes for all matching shortcuts found
    wxArrayInt FindIndexesByShortcut(int key, int flags, bool isPrimary = true) const;

    // Concatenates the given label to the primary shortcut string, if any.
    wxString MakeMenuLabelAndShortcut(const wxShortcutUtils& utils, int cmd, const wxString& menuLabel) const;

    void AddShortcut(const wxShortcut& shortcut);
    void RemoveShortcut(int idx);
    void Clear();
    void DeleteByPartialCategory(const wxString& category);
    void DeleteExceptPartialCategoryWithShortcut(const wxString& category);
    bool Merge(const wxShortcuts& shortcuts);

    wxShortcutArray& GetShortcuts() { return m_shortcuts; }
    const wxShortcutArray& GetShortcuts() const { return m_shortcuts; }
    int GetCount() const { return (int) m_shortcuts.GetCount(); }

    void DeleteHashMap();
    bool CreateHashMap();
    bool HasHashMap() const { return m_shortcutHashMap != NULL; }

public:
    wxShortcutArray     m_shortcuts;
    wxShortcutHashMap*  m_shortcutHashMap;
};

/**
    @class wxShortcutUtils
    Overcomes some shortcomings of wxAcceleratorEntry.
    */

class wxShortcutUtils
{
public:
    wxShortcutUtils() { InitKeys(); }

    void AddKey(const wxString& name, const wxString& codeName, int keyCode);
    wxString MakeShortcutString(const wxShortcutInfo& info) const;
    wxString MakeShortcutStringMacFriendly(const wxShortcutInfo& info) const;

    // Make full shortcut description, e.g.
    // "Ctrl+F; Ctrl+. 6" (primary and secondary shortcuts both defined)
    wxString MakeFullShortcutString(const wxShortcut& shortcut, const wxShortcut& editorShortcut) const;

    int FindKeyByName(const wxString& name) const;
    int FindKeyByCodeName(const wxString& name) const;
    int FindKeyByCode(int keyCode) const;

    const wxArrayString& GetKeyNames() const { return m_keyNames; }
    const wxArrayString& GetCodeNames() const { return m_codeNames; }
    const wxArrayInt& GetKeyCodes() const { return m_keyCodes; }

    int GetCount() const { return (int) m_keyNames.GetCount(); }

    void InitKeys();

protected:
    // Friendly name
    wxArrayString   m_keyNames;

    // wxWidgets-centric name
    wxArrayString   m_codeNames;

    // Keycodes
    wxArrayInt      m_keyCodes;
};

/**
    @class wxShortcutManager

    Manages the database of shortcuts.
 */

class wxRichTextStyleDefinition;
class wxShortcutManager: public wxObject
{
public:
    wxShortcutManager() { Init(); }
    wxShortcutManager(const wxShortcutManager& manager) { Copy(manager); }
    ~wxShortcutManager();

    void Init();
    void Copy(const wxShortcutManager& manager);
    void operator=(const wxShortcutManager& manager) { Copy(manager); }

    /// Save
    virtual bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    virtual bool Save(const wxString& filename) const;

    /// Load
    virtual bool Load(wxInputStream& stream, wxDataInputStream& dataStream);
    virtual bool Load(const wxString& filename);

    /// Clear
    virtual void Clear() { m_shortcuts.Clear(); }

    /// Override to add further custom accelerators
    virtual int EnumerateAdditionalAccelerators(wxAcceleratorEntry** WXUNUSED(entries)) { return 0; }

    /// Override if we can purge obsolete shortcuts
    virtual bool CanPurgeObsoleteShortcuts() { return false; }

    /// Override to purge obsolete shortcuts
    virtual bool PurgeObsoleteShortcuts() { return false; }

    wxShortcuts& GetShortcuts() { return m_shortcuts; }
    const wxShortcuts& GetShortcuts() const { return m_shortcuts; }

    void SetEditorShortcut(const wxShortcut& shortcut) { m_editorShortcut = shortcut; }
    const wxShortcut& GetEditorShortcut() const { return m_editorShortcut; }
    wxShortcut& GetEditorShortcut() { return m_editorShortcut; }

    void SetSecondaryShortcutTable(const wxAcceleratorTable& table) { m_secondaryShortcutTable = table; }
    wxAcceleratorTable& GetSecondaryShortcutTable() { return m_secondaryShortcutTable; }
    const wxAcceleratorTable& GetSecondaryShortcutTable() const { return m_secondaryShortcutTable; }

    void SetPrimaryShortcutTable(const wxAcceleratorTable& table) { m_primaryShortcutTable = table; }
    wxAcceleratorTable& GetPrimaryShortcutTable() { return m_primaryShortcutTable; }
    const wxAcceleratorTable& GetPrimaryShortcutTable() const { return m_primaryShortcutTable; }

    /// Creates the accelerator table for those shortcuts that don't have an associated menu item.
    bool CreatePrimaryShortcutTable(bool ignoreMenuShortcuts = true);

    /// Creates the accelerator table for those shortcuts that don't have an associated menu item
    wxAcceleratorEntry* DoCreatePrimaryShortcutTable(bool ignoreMenuShortcuts, int& countResult);

    /// Creates the accelerator table for all shortcuts, using the secondary shortcut.
    bool CreateSecondaryShortcutTable();

    /// Reset shortcuts, returning the number of shortcuts reset.
    int Reset();

    bool IsModified() const { return m_modified; }
    void SetModified(bool mod = true) { m_modified = mod; }

    const wxString& GetCategoryForSymbols() const { return m_categoryForSymbols; }
    void SetCategoryForSymbols(const wxString& category) { m_categoryForSymbols = category; }

    /// Adds favourites to the menu.
    bool AddFavourites(wxMenu* menu);

    /// Adds favourites to arrays.
    bool AddFavourites(wxArrayString& labels, wxArrayString& primaryShortcuts, wxArrayString& secondaryShortcuts, wxArrayInt& ids, bool addSeparators = true, const wxString& category = wxEmptyString);

    /// Get the indexes of items with primary shortcuts that are in the given categories, returning array of indexes
    bool GetIndexesForPrimaryShortcuts(const wxArrayString& categoriesToFind, wxArrayInt& foundIndexes) const;

    /// Append items to a menu given categories and indexes
    bool AddToMenu(wxMenu* menu, const wxArrayInt& indexes) const;

    /// Edits the given shortcut. Returns true if the shortcut changed.
    bool EditShortcut(wxShortcut& shortcut, wxWindow* parent);

    /// Merge shortcuts from a set of style sheets, taking into account any existing shortcuts. The result
    /// is put into newShortcuts.
    static bool MergeShortcutsFromStyleSheets(wxShortcuts& newShortcuts, wxShortcuts& existingShortcuts, const wxList& styleSheets);

    /// Gets the appropriate category for the kind of definition
    static wxString GetCategoryForStyleDefinition(wxRichTextStyleDefinition* def);

    /// Utilities: prevent constant reinitialisation by having them in the shortcut manager.
    const wxShortcutUtils& GetUtils() const { return m_utils; }

    /// Get the primary shortcut string for the command
    wxString GetPrimaryShortcutString(int cmd);

public:
    wxShortcuts         m_shortcuts;
    wxShortcut          m_editorShortcut;
    wxAcceleratorTable  m_primaryShortcutTable;
    wxAcceleratorTable  m_secondaryShortcutTable;
    bool                m_modified;
    wxString            m_categoryForSymbols;
    wxShortcutUtils     m_utils;
};

/**
    @class wxSecondaryShortcutWindow
    Shows when the initial shortcut is pressed.
    */

#define wxSecondaryShortcutWindow_DefaultStyle wxCAPTION|wxCLOSE_BOX|wxSYSTEM_MENU

class wxSecondaryShortcutWindow: public wxDialog
{
    DECLARE_DYNAMIC_CLASS(wxSecondaryShortcutWindow)
    DECLARE_EVENT_TABLE()
public:
    wxSecondaryShortcutWindow() { Init(); }

    wxSecondaryShortcutWindow(wxWindow* parent, int id, const wxString& title, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long flags = wxSecondaryShortcutWindow_DefaultStyle);
    bool Create(wxWindow* parent, int id, const wxString& title, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long flags = wxSecondaryShortcutWindow_DefaultStyle);

    virtual bool TransferDataToWindow();

    void Init();
    void OnShortcut(wxCommandEvent& event);
    void OnEditShortcuts(wxCommandEvent& event);
    void OnClose(wxCommandEvent& event);

    wxShortcutManager* GetShortcutManager() const { return m_shortcutManager; }
    void SetShortcutManager(wxShortcutManager* manager) { m_shortcutManager = manager; }

    int GetLastCmd() const { return m_lastCmd; }
    void SetLastCmd(int cmd) { m_lastCmd = cmd; }

    wxShortcutFavouritesListBox* GetFavouritesListBox() const { return m_favouritesListBox; }
    void SetFavouritesListBox(wxShortcutFavouritesListBox* listBox) { m_favouritesListBox = listBox; }

    void SetShowFavourites(bool b) { m_showFavourites = b; }
    bool GetShowFavourites() const { return m_showFavourites; }

protected:
    wxShortcutManager*              m_shortcutManager;
    int                             m_lastCmd;
    wxShortcutFavouritesListBox*    m_favouritesListBox;
    bool                            m_showFavourites;
};

/*!
    @class wxShortcutFavouritesListBox

    An HTML list box for showing the available favourites.
 */

class wxShortcutFavouritesListBox: public wxHtmlListBoxEx
{
    DECLARE_CLASS(wxShortcutFavouritesListBox)
    DECLARE_EVENT_TABLE()

public:
    wxShortcutFavouritesListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxShortcutFavouritesListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    wxShortcutManager* GetShortcuts() const { return m_shortcuts; }
    void SetShortcuts(wxShortcutManager* shortcuts);

    wxArrayInt& GetFavouriteIds() { return m_favouriteIds; }
    const wxArrayInt& GetFavouriteIds() const { return m_favouriteIds; }

    // The category that the list box should show, or empty for all
    const wxString& GetCategory() const { return m_category; }
    void SetCategory(const wxString& category) { m_category = category; }

    int GetSelectedShortcutId() const;

    static bool GetShowDescription() { return sm_showDescription; }
    static void SetShowDescription(bool b) { sm_showDescription = b; }

    /// Updates the list, for example if the results changed
    void UpdateView();

protected:

    wxShortcutManager*      m_shortcuts;
    wxArrayInt              m_favouriteIds;
    wxArrayString           m_labels;
    wxString                m_category;
    static bool             sm_showDescription;
};

#endif
    // __SHORTCUTS_H__
