/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuts.cpp
// Purpose:     Shortcut customisation classes
// Author:      Julian Smart
// Modified by:
// Created:     2011-01-01
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

/*

  On Windows, we show:

  Shift Ctrl Alt

  On Mac, we show:

  Shift Cmd Alt Ctrl <-- Raw Ctrl

  In Jutoh, we represent these as follows:

  Shift         = wxSHORTCUT_ACCEL_SHIFT
  Ctrl/Cmd      = wxSHORTCUT_ACCEL_CTRL
  Alt           = wxSHORTCUT_ACCEL_ALT
  Raw Ctrl      = wxSHORTCUT_ACCEL_RAW_CTRL

  On Mac, we set/get m_primaryRawCtrlCtrl but not on other platforms.

  wxMac 2.8.12:
  
    wxSHORTCUT_ACCEL_CTRL maps to wxACCEL_CMD
    wxSHORTCUT_ACCEL_RAW_CTRL maps to wxACCEL_CTRL

    When parsing *initial* accelerator string, Ctrl maps to wxACCEL_CMD, and
    XCtrl (none actually specified initially) maps to wxACCEL_CTRL.
    This is translated to wxSHORTCUT_ACCEL_CTRL.   

  wxOSX 3.0+:

    wxSHORTCUT_ACCEL_CTRL maps to wxACCEL_CTRL (wxACCEL_CTRL now means Cmd in wxWidgets)
    wxSHORTCUT_ACCEL_RAW_CTRL maps to wxACCEL_RAW_CTRL

*/

#include "pch/pch.h"

#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/mimetype.h"
#include "wx/filename.h"
#include "wx/tokenzr.h"
#include "wx/hashmap.h"

#include "wx/richtext/richtextstyles.h"

#include "shortcuts/shortcuts.h"
#include "shortcuts/shortcuteditordialog.h"
#include "shortcuts/shortcutitemeditordialog.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextutils.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"
#include "uiutils/uiutils.h"

#if !wxCHECK_VERSION(2,9,0)
#define wxBRUSHSTYLE_SOLID wxSOLID
#endif

WX_DEFINE_OBJARRAY(wxShortcutArray)

wxString wxShortcutInfo::GetAccelString() const
{
    int actualFlags = GetTranslatedShortcutFlags();
    wxAcceleratorEntry entry(actualFlags, m_shortcutKey);
    wxString str = entry.ToString();
    str.Replace(wxT("-"), wxT("+"));
    return str;
}

bool wxShortcutInfo::ParseShortcut(const wxString& str)
{
    if (str.IsEmpty())
    {
        Enable(false);
        return false;
    }
    wxAcceleratorEntry entry;
    if (entry.FromString(wxT("\t") + str))
    {
        SetTranslatedShortcutFlags(entry.GetFlags());
        SetShortcutKey(entry.GetKeyCode());
        Enable(true);
    }
    else
        Enable(false);
    return IsEnabled();
}

// Translate wxWidgets to internal form for the current platform/version.
void wxShortcutInfo::SetTranslatedShortcutFlags(int actualFlags)
{
    int internalFlags = 0;
    if (actualFlags & wxACCEL_SHIFT)
        internalFlags |= wxSHORTCUT_ACCEL_SHIFT;
    if (actualFlags & wxACCEL_ALT)
        internalFlags |= wxSHORTCUT_ACCEL_ALT;

#if wxCHECK_VERSION(2,9,0)

#ifdef __WXMAC__
    if (actualFlags & (wxACCEL_CTRL|wxACCEL_CMD))
        internalFlags |= wxSHORTCUT_ACCEL_CTRL;
    if (actualFlags & wxACCEL_RAW_CTRL)
        internalFlags |= wxSHORTCUT_ACCEL_RAW_CTRL;
#else
    if (actualFlags & (wxACCEL_CTRL|wxACCEL_CMD))
        internalFlags |= wxSHORTCUT_ACCEL_CTRL;
#endif

#else

#ifdef __WXMAC__
    if (actualFlags & wxACCEL_CMD)
        internalFlags |= wxSHORTCUT_ACCEL_CTRL;
    if (actualFlags & wxACCEL_CTRL)
        internalFlags |= wxSHORTCUT_ACCEL_RAW_CTRL;
#else
    if (actualFlags & (wxACCEL_CTRL|wxACCEL_CMD))
        internalFlags |= wxSHORTCUT_ACCEL_CTRL;
#endif

#endif
    m_shortcutFlags = internalFlags;
}

// Translate internal form to wxWidgets form for the current platform/version.
int wxShortcutInfo::GetTranslatedShortcutFlags() const
{
    int actualFlags = 0;
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_ALT)
        actualFlags |= wxACCEL_ALT;
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_SHIFT)
        actualFlags |= wxACCEL_SHIFT;

#if wxCHECK_VERSION(2,9,0)
    // 2.9 +
#ifdef __WXMAC__
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_CTRL)
        actualFlags |= wxACCEL_CTRL;
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_RAW_CTRL)
        actualFlags |= wxACCEL_RAW_CTRL;
#else
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_CTRL)
        actualFlags |= wxACCEL_CTRL;
#endif

#else
    // 2.8.12
#ifdef __WXMAC__
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_CTRL)
        actualFlags |= wxACCEL_CMD;
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_RAW_CTRL)
        actualFlags |= wxACCEL_CTRL;
#else
    if (m_shortcutFlags & wxSHORTCUT_ACCEL_CTRL)
        actualFlags |= wxACCEL_CTRL;
#endif
#endif
    
    return actualFlags;
}

void wxShortcut::Init()
{
    m_cmd = 0;
    // m_enabled = true;
    m_isFavourite = false;
    m_isMenuItem = false;
    m_itemKind = (int) wxITEM_NORMAL;
}

void wxShortcut::Copy(const wxShortcut& shortcut)
{
    m_cmd = shortcut.m_cmd;
    m_primaryShortcut = shortcut.m_primaryShortcut;
    m_secondaryShortcut = shortcut.m_secondaryShortcut;
    m_defaultShortcut = shortcut.m_defaultShortcut;
    m_isFavourite = shortcut.m_isFavourite;
    m_name = shortcut.m_name;
    m_category = shortcut.m_category;
    m_menuLabel = shortcut.m_menuLabel;
    m_description = shortcut.m_description;
    m_stringValue = shortcut.m_stringValue;
    m_isMenuItem = shortcut.m_isMenuItem;
    m_type = shortcut.m_type;
    m_dynamicMenuGroup = shortcut.m_dynamicMenuGroup;
    m_itemKind = shortcut.m_itemKind;
    m_fontName = shortcut.m_fontName;
}

bool wxShortcut::operator==(const wxShortcut& shortcut) const
{
    return (m_cmd == shortcut.m_cmd &&
    m_primaryShortcut == shortcut.m_primaryShortcut &&
    m_secondaryShortcut == shortcut.m_secondaryShortcut &&
    m_defaultShortcut == shortcut.m_defaultShortcut &&
    m_isFavourite == shortcut.m_isFavourite &&
    m_isMenuItem == shortcut.m_isMenuItem &&
    m_name == shortcut.m_name &&
    m_type == shortcut.m_type &&
    m_category == shortcut.m_category &&
    m_menuLabel == shortcut.m_menuLabel &&
    m_description == shortcut.m_description &&
    m_dynamicMenuGroup == shortcut.m_dynamicMenuGroup &&
    m_stringValue == shortcut.m_stringValue &&
    m_fontName == shortcut.m_fontName &&
    m_itemKind == shortcut.m_itemKind
    );
}

// Same as Eq, but without the m_cmd
bool wxShortcut::MostlyEq(const wxShortcut& shortcut) const
{
    return (
    m_primaryShortcut == shortcut.m_primaryShortcut &&
    m_secondaryShortcut == shortcut.m_secondaryShortcut &&
    m_defaultShortcut == shortcut.m_defaultShortcut &&
    m_isFavourite == shortcut.m_isFavourite &&
    m_isMenuItem == shortcut.m_isMenuItem &&
    m_name == shortcut.m_name &&
    m_type == shortcut.m_type &&
    m_category == shortcut.m_category &&
    m_menuLabel == shortcut.m_menuLabel &&
    m_description == shortcut.m_description &&
    m_dynamicMenuGroup == shortcut.m_dynamicMenuGroup &&
    m_stringValue == shortcut.m_stringValue &&
    m_fontName == shortcut.m_fontName &&
    m_itemKind == shortcut.m_itemKind
    );
}

bool wxShortcut::Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_name, wxT("shortcut-name"));
    helper.Write(m_type, wxT("shortcut-type"));
    helper.Write(m_category, wxT("shortcut-category"));
    helper.Write(m_cmd, wxT("shortcut-cmd"));
    //helper.Write(m_enabled, wxT("shortcut-enabled"));
    helper.Write(m_isFavourite, wxT("shortcut-favourite"));
    helper.Write(m_isMenuItem, wxT("shortcut-is-menu-item"));
    helper.Write(m_itemKind, wxT("shortcut-item-kind"));
    helper.Write(m_menuLabel, wxT("shortcut-menu-label"));
    helper.Write(m_description, wxT("shortcut-description"));
    helper.Write(m_stringValue, wxT("shortcut-string-value"));
    if (!m_fontName.IsEmpty())
        helper.Write(m_fontName, wxT("shortcut-font-name"));
    helper.Write(m_dynamicMenuGroup, wxT("shortcut-dynamic-menu-group"));
    helper.Write(m_primaryShortcut.m_shortcutFlags, wxT("primary-shortcut-flags"));
    helper.Write(m_primaryShortcut.m_shortcutKey, wxT("primary-shortcut-key"));
    helper.Write(m_primaryShortcut.m_enabled, wxT("primary-shortcut-enabled"));
    helper.Write(m_secondaryShortcut.m_shortcutFlags, wxT("secondary-shortcut-flags"));
    helper.Write(m_secondaryShortcut.m_shortcutKey, wxT("secondary-shortcut-key"));
    helper.Write(m_secondaryShortcut.m_enabled, wxT("secondary-shortcut-enabled"));
    helper.Write(m_defaultShortcut.m_shortcutFlags, wxT("default-shortcut-flags"));
    helper.Write(m_defaultShortcut.m_shortcutKey, wxT("default-shortcut-key"));
    helper.Write(m_defaultShortcut.m_enabled, wxT("default-shortcut-enabled"));

    helper.WriteEnd();

    return true;
}

bool wxShortcut::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant attr;

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("shortcut-name"))
            m_name = attr.GetString();
        else if (name == wxT("shortcut-type"))
            m_type = attr.GetString();
        else if (name == wxT("shortcut-cmd"))
            m_cmd = attr.GetLong();
#if 0
        else if (name == wxT("shortcut-enabled"))
            m_enabled = attr.GetBool();
#endif
        else if (name == wxT("shortcut-favourite"))
            m_isFavourite = attr.GetBool();
        else if (name == wxT("shortcut-is-menu-item"))
            m_isMenuItem = attr.GetBool();
        else if (name == wxT("shortcut-menu-label"))
            m_menuLabel = attr.GetString();
        else if (name == wxT("shortcut-description"))
            m_description = attr.GetString();
        else if (name == wxT("shortcut-string-value"))
            m_stringValue = attr.GetString();
        else if (name == wxT("shortcut-font-name"))
            m_fontName = attr.GetString();
        else if (name == wxT("shortcut-dynamic-menu-group"))
            m_dynamicMenuGroup = attr.GetString();
        else if (name == wxT("shortcut-item-kind"))
            m_itemKind = (int) attr.GetLong();
        else if (name == wxT("primary-shortcut-flags"))
            m_primaryShortcut.m_shortcutFlags = attr.GetLong();
        else if (name == wxT("primary-shortcut-key"))
            m_primaryShortcut.m_shortcutKey = attr.GetLong();
        else if (name == wxT("primary-shortcut-enabled"))
            m_primaryShortcut.m_enabled = attr.GetBool();
        else if (name == wxT("secondary-shortcut-flags"))
            m_secondaryShortcut.m_shortcutFlags = attr.GetLong();
        else if (name == wxT("secondary-shortcut-key"))
            m_secondaryShortcut.m_shortcutKey = attr.GetLong();
        else if (name == wxT("secondary-shortcut-enabled"))
            m_secondaryShortcut.m_enabled = attr.GetBool();
        else if (name == wxT("default-shortcut-flags"))
            m_defaultShortcut.m_shortcutFlags = attr.GetLong();
        else if (name == wxT("default-shortcut-key"))
            m_defaultShortcut.m_shortcutKey = attr.GetLong();
        else if (name == wxT("default-shortcut-enabled"))
            m_defaultShortcut.m_enabled = attr.GetBool();
        else if (name == wxT("shortcut-category"))
            m_category = attr.GetString();

        attr.MakeNull();
    }

    return true;
}

wxArrayString wxShortcut::GetCategoryArray(const wxString& category)
{
    wxArrayString categories;
    wxStringTokenizer tok(category, wxT("/"));
    while (tok.HasMoreTokens())
    {
        wxString t = tok.GetNextToken();
        t.Trim(true); t.Trim(false);
        categories.Add(t);
    }
    return categories;
}

// Set the primary entry to the accelerator entry, returning true if there
// was a primary shortcut
bool wxShortcut::SetPrimary(wxAcceleratorEntry& entry, int cmdId)
{
    if (GetPrimaryShortcut().IsEnabled())
    {
        entry.Set(GetPrimaryShortcut().GetTranslatedShortcutFlags(),
            GetPrimaryShortcut().GetShortcutKey(),
            (cmdId == -1) ? GetCmd() : cmdId);
        return true;
    }
    else
        return false;
}

WX_DECLARE_STRING_HASH_MAP(int, wxShortcutHashMap);

wxShortcuts::~wxShortcuts()
{
    DeleteHashMap();
}

void wxShortcuts::Init()
{
    m_shortcutHashMap = NULL;
}

bool wxShortcuts::operator==(const wxShortcuts& shortcuts) const
{
    if (GetCount() != shortcuts.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (!(m_shortcuts[i] == shortcuts.m_shortcuts[i]))
            return false;
    }

    return true;
}

void wxShortcuts::DeleteHashMap()
{
    if (m_shortcutHashMap)
    {
        delete m_shortcutHashMap;
        m_shortcutHashMap = NULL;
    }
}

bool wxShortcuts::CreateHashMap()
{
    DeleteHashMap();
    m_shortcutHashMap = new wxShortcutHashMap;
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        wxString key = m_shortcuts[i].m_category + wxT("/") + m_shortcuts[i].m_name;
        (*m_shortcutHashMap)[key] = i;
    }
    return true;
}

void wxShortcuts::Copy(const wxShortcuts& shortcuts)
{
    DeleteHashMap();
    m_shortcuts = shortcuts.m_shortcuts;
}

int wxShortcuts::FindByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (m_shortcuts[i].m_name == name)
            return (int) i;
    }
    return -1;
}

int wxShortcuts::FindByCategoryAndName(const wxString& category, const wxString& name) const
{
    if (HasHashMap())
    {
        wxString key = category + wxT("/") + name;
        wxShortcutHashMap::iterator entry = m_shortcutHashMap->find(key);
        if (entry != m_shortcutHashMap->end())
        {
            int idx = entry->second;
            if (idx >= 0 && idx < (int) m_shortcuts.GetCount())
                return idx;
            else
                return -1;
        }
        else
            return -1;
    }
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (m_shortcuts[i].m_category == category && m_shortcuts[i].m_name == name)
            return (int) i;
    }
    return -1;
}

int wxShortcuts::FindByCmd(int cmd) const
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (m_shortcuts[i].m_cmd == cmd)
            return (int) i;
    }
    return -1;
}

int wxShortcuts::FindByShortcut(int key, int flags, bool isPrimary) const
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (isPrimary)
        {
            if (m_shortcuts[i].m_primaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_primaryShortcut.m_shortcutFlags == flags)
                return (int) i;
        }
        else
        {
            if (m_shortcuts[i].m_secondaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_secondaryShortcut.m_shortcutFlags == flags)
                return (int) i;
        }
    }
    return -1;
}

// Returns an array of command ids for all matching shortcuts found
wxArrayInt wxShortcuts::FindCmdsByShortcut(int key, int flags, bool isPrimary) const
{
    wxArrayInt arr;
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (isPrimary)
        {
            if (m_shortcuts[i].m_primaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_primaryShortcut.m_shortcutFlags == flags)
                arr.Add(m_shortcuts[i].GetCmd());
        }
        else
        {
            if (m_shortcuts[i].m_secondaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_secondaryShortcut.m_shortcutFlags == flags)
                arr.Add(m_shortcuts[i].GetCmd());
        }
    }
    return arr;
}

// Returns an array of indexes for all matching shortcuts found
wxArrayInt wxShortcuts::FindIndexesByShortcut(int key, int flags, bool isPrimary) const
{
    wxArrayInt arr;
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (isPrimary)
        {
            if (m_shortcuts[i].m_primaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_primaryShortcut.m_shortcutFlags == flags)
                arr.Add(i);
        }
        else
        {
            if (m_shortcuts[i].m_secondaryShortcut.m_shortcutKey == key && m_shortcuts[i].m_secondaryShortcut.m_shortcutFlags == flags)
                arr.Add(i);
        }
    }
    return arr;
}

int wxShortcuts::FindBySymbol(const wxString& symbol, const wxString& category) const
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if ((m_shortcuts[i].GetCategory() == category) && (m_shortcuts[i].GetStringValue() == symbol))
            return (int) i;
    }
    return -1;
}

void wxShortcuts::DeleteByPartialCategory(const wxString& category)
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        if (m_shortcuts[i].GetCategory().Find(category) == 0)
        {
            m_shortcuts.RemoveAt(i);

            if (HasHashMap())
                DeleteHashMap(); // becomes invalid

            i --;
        }
    }
}

void wxShortcuts::DeleteExceptPartialCategoryWithShortcut(const wxString& category)
{
    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        const wxShortcut& shortcut(m_shortcuts[i]);
        if ((shortcut.GetCategory().Find(category) != 0) || !(shortcut.GetPrimaryShortcut().IsEnabled() || shortcut.GetSecondaryShortcut().IsEnabled() || shortcut.IsFavourite()))
        {
            m_shortcuts.RemoveAt(i);

            if (HasHashMap())
                DeleteHashMap(); // becomes invalid

            i --;
        }
    }
}

bool wxShortcuts::Merge(const wxShortcuts& shortcuts)
{
    if (shortcuts.GetCount() == 0)
        return false;

    int added = 0;

    DeleteHashMap();
    int i;
    for (i = 0; i < shortcuts.GetCount(); i++)
    {
        const wxShortcut& shortcut = shortcuts.GetShortcuts()[i];
        int idx = FindByCategoryAndName(shortcut.GetCategory(), shortcut.GetName());
        if (idx == wxNOT_FOUND)
        {
            AddShortcut(shortcut);
            idx = GetCount()-1;

            added ++;
        }
        else
        {
            if (!GetShortcuts()[idx].MostlyEq(shortcut))
            {
                added ++;
                GetShortcuts()[idx] = shortcut;
            }
            else
                idx = wxNOT_FOUND;
        }
        if (idx != wxNOT_FOUND)
            GetShortcuts()[idx].SetCmd(0);
    }
    if (added > 0)
        Sort();

    return (added > 0);
}

bool wxShortcuts::Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((long) m_shortcuts.GetCount(), wxT("shortcuts-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_shortcuts.GetCount(); i++)
    {
        m_shortcuts[i].Save(stream, dataStream);
    }

    return true;
}

bool wxShortcuts::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_shortcuts.Clear();
    DeleteHashMap();

    wxDataStreamHelper helper(stream, dataStream);
    wxVariant attr;
    int count = 0;

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("shortcuts-count"))
            count = attr.GetLong();
        attr.MakeNull();
    }

    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        wxShortcut shortcut;
        shortcut.Load(stream, dataStream);
        m_shortcuts.Add(shortcut);
    }

    return true;
}

int wxShortcuts::CmpFunc(wxShortcut** shortcut1, wxShortcut** shortcut2)
{
    wxString str1((*shortcut1)->GetCategory() + wxT(" ") + (*shortcut1)->GetName());
    wxString str2((*shortcut2)->GetCategory() + wxT(" ") + (*shortcut2)->GetName());

    return wxStricmp(str1, str2);
}

void wxShortcuts::Sort()
{
    m_shortcuts.Sort(CmpFunc);
    if (HasHashMap())
        CreateHashMap();
}

void wxShortcuts::AddShortcut(const wxShortcut& shortcut)
{
    m_shortcuts.Add(shortcut);
    if (HasHashMap())
        (*m_shortcutHashMap)[shortcut.m_category + wxT("/") + shortcut.m_name] = m_shortcuts.GetCount()-1;
}

void wxShortcuts::RemoveShortcut(int idx)
{
    m_shortcuts.RemoveAt(idx);
    if (HasHashMap())
        DeleteHashMap(); // all indexes become invalid
}

void wxShortcuts::Clear()
{
    m_shortcuts.Clear();
    DeleteHashMap();
}

// Concatenates the given label to the primary shortcut string, if any.
wxString wxShortcuts::MakeMenuLabelAndShortcut(const wxShortcutUtils& utils, int cmd, const wxString& menuLabel) const
{
    wxString str(menuLabel);
    int idx = FindByCmd(cmd);
    if (idx != wxNOT_FOUND)
    {
        wxShortcut& shortcut = GetShortcuts()[idx];
        if (shortcut.GetPrimaryShortcut().IsEnabled())
        {
            wxString accel = utils.MakeShortcutString(shortcut.GetPrimaryShortcut());
            if (!accel.IsEmpty())
                str << wxT("\t") << accel;
        }
    }
    return str;
}

wxShortcutManager::~wxShortcutManager()
{
}

void wxShortcutManager::Init()
{
    m_modified = true;
    m_categoryForSymbols = wxTRANSLATE("Symbols");
}

void wxShortcutManager::Copy(const wxShortcutManager& manager)
{
    m_shortcuts = manager.m_shortcuts;
    m_primaryShortcutTable = manager.m_primaryShortcutTable;
    m_secondaryShortcutTable = manager.m_secondaryShortcutTable;
    m_editorShortcut = manager.m_editorShortcut;
    m_categoryForSymbols = manager.m_categoryForSymbols;
}

// Save
bool wxShortcutManager::Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(true, wxT("shortcut-manager-has-editor-shortcut"));
    helper.Write(m_categoryForSymbols, wxT("shortcut-manager-category-for-symbols"));
    helper.WriteEnd();

    m_shortcuts.Save(stream, dataStream);

    m_editorShortcut.Save(stream, dataStream);

    return true;
}

bool wxShortcutManager::Save(const wxString& filename) const
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
    {
        wxDataOutputStream dataStream(stream);
        return Save(stream, dataStream);
    }
    else
        return false;
}

// Load
bool wxShortcutManager::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxVariant attr;
    wxDataStreamHelper helper(stream, dataStream);
    bool hasEditorShortcut = false;

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("shortcut-manager-has-editor-shortcut"))
            hasEditorShortcut = attr.GetBool();
        else if (name == wxT("shortcut-manager-category-for-symbols"))
            m_categoryForSymbols = attr.GetString();
    }

    m_shortcuts.Load(stream, dataStream);

    if (hasEditorShortcut)
        m_editorShortcut.Load(stream, dataStream);

    // Reset all symbol shortcuts to have unique command ids for this session
    int i;
    for (i = 0; i < GetShortcuts().GetCount(); i++)
    {
        wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
        if (shortcut.GetCategory() == m_categoryForSymbols)
        {
            shortcut.SetCmd(wxWindow::NewControlId());
        }
    }

    return true;
}

bool wxShortcutManager::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
    {
        wxDataInputStream dataStream(stream);
        return Load(stream, dataStream);
    }
    else
        return false;
}

// Creates the accelerator table for those shortcuts that don't have an associated menu item
wxAcceleratorEntry* wxShortcutManager::DoCreatePrimaryShortcutTable(bool ignoreMenuShortcuts, int& countResult)
{
    int count = GetShortcuts().GetCount();

    wxAcceleratorEntry* extraEntries = NULL;

    /// Override to add further custom accelerators
    int extraCount = EnumerateAdditionalAccelerators(& extraEntries);

    if (count + extraCount > 0)
    {
        wxAcceleratorEntry *entries = new wxAcceleratorEntry[count+extraCount];
        
        int actualCount = 0;
        
        int i;
        for (i = 0; i < count; i++)
        {
            const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
            if (shortcut.GetPrimaryShortcut().IsEnabled() && (!ignoreMenuShortcuts || !shortcut.IsMenuItem()))
            {
                entries[actualCount].Set(shortcut.GetPrimaryShortcut().GetTranslatedShortcutFlags(),
                    shortcut.GetPrimaryShortcut().GetShortcutKey(),
                    shortcut.GetCmd());
                
                actualCount ++;
            }
        }

        for (i = 0; i < extraCount; i++)
        {
            entries[actualCount] = extraEntries[i];
            actualCount ++;
        }

        countResult = actualCount;

        delete[] extraEntries;
        
        return entries;
    }
    else
    {        
        countResult = 0;
        return NULL;
    }
}

// Creates the accelerator table for those shortcuts that don't have an associated menu item
bool wxShortcutManager::CreatePrimaryShortcutTable(bool ignoreMenuShortcuts)
{
    int count = 0;
    wxAcceleratorEntry* entries = DoCreatePrimaryShortcutTable(ignoreMenuShortcuts, count);
    if (entries && count > 0)
    {
        wxAcceleratorTable table(count, entries);
        SetPrimaryShortcutTable(table);
        
        delete[] entries;

        return true;
    }
    else
        return false;
}

bool wxShortcutManager::CreateSecondaryShortcutTable()
{
    int count = GetShortcuts().GetCount();

    if (count)
    {
        wxAcceleratorEntry *entries = new wxAcceleratorEntry[count];

        // Keep track of the commands we've processed so we don't repeat any
        wxArrayInt cmds;
        
        int actualCount = 0;
        
        int i;
        for (i = 0; i < count; i++)
        {
            const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
            if (shortcut.GetSecondaryShortcut().IsEnabled() && cmds.Index(shortcut.GetCmd()) == wxNOT_FOUND)
            {
                entries[actualCount].Set(shortcut.GetSecondaryShortcut().GetTranslatedShortcutFlags(),
                    shortcut.GetSecondaryShortcut().GetShortcutKey(),
                    shortcut.GetCmd());

                cmds.Add(shortcut.GetCmd());
                
                actualCount ++;
            }
        }

        if (actualCount > 0)
        {
            wxAcceleratorTable table(actualCount, entries);
            SetSecondaryShortcutTable(table);
        }
        
        delete[] entries;

        return true;
    }
    else
        return false;
}

// Reset shortcuts, returning the number of shortcuts reset.
int wxShortcutManager::Reset()
{
    int count = 0;
    int i;
    for (i = 0; i < GetShortcuts().GetCount(); i++)
    {
        bool wasChanged = false;
        wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
        if (shortcut.GetPrimaryShortcut() == shortcut.GetDefaultShortcut())
        {
            // Nothing to do
        }
        else
        {
            shortcut.GetPrimaryShortcut() = shortcut.GetDefaultShortcut();
            wasChanged = true;
            count ++;
        }

        if (shortcut.GetSecondaryShortcut().IsEnabled())
        {
            shortcut.GetSecondaryShortcut().SetShortcutKey(0);
            shortcut.GetSecondaryShortcut().SetInternalShortcutFlags(0);
            shortcut.GetSecondaryShortcut().Enable(false);

            wasChanged = true;
        }

        if (wasChanged)
            count ++;
    }

    return count;
}

// Adds favourites to arrays.
bool wxShortcutManager::AddFavourites(wxArrayString& labels, wxArrayString& primaryShortcuts, wxArrayString& secondaryShortcuts, wxArrayInt& ids, bool addSeparators, const wxString& category)
{
    wxString lastCategory;
    wxShortcutUtils utils;
    int i;
    for (i = 0; i < GetShortcuts().GetCount(); i ++)
    {
        const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
        if (shortcut.IsFavourite() && (category.IsEmpty() || category == shortcut.GetCategory()))
        {
            int cmd = shortcut.GetCmd();
            wxString label;

            if (addSeparators && !lastCategory.IsEmpty() && lastCategory != shortcut.GetCategory() && labels.GetCount() > 0)
            {
                labels.Add(wxEmptyString);
                primaryShortcuts.Add(wxEmptyString);
                secondaryShortcuts.Add(wxEmptyString);
                ids.Add(-1);
            }

            wxString primaryShortcutString, secondaryShortcutString;
            if (shortcut.GetPrimaryShortcut().IsEnabled())
                primaryShortcutString = utils.MakeShortcutStringMacFriendly(shortcut.GetPrimaryShortcut());
                
            if (shortcut.GetSecondaryShortcut().IsEnabled())
                secondaryShortcutString = utils.MakeShortcutStringMacFriendly(shortcut.GetSecondaryShortcut());

            labels.Add(shortcut.GetName());
            primaryShortcuts.Add(primaryShortcutString);
            secondaryShortcuts.Add(secondaryShortcutString);
            ids.Add(cmd);

            lastCategory = shortcut.GetCategory();
        }
    }
    return labels.GetCount() > 0;
}

// Adds favourites to the menu.
bool wxShortcutManager::AddFavourites(wxMenu* menu)
{
    wxString lastCategory;
    wxShortcutUtils utils;
    int i;
    for (i = 0; i < GetShortcuts().GetCount(); i ++)
    {
        const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
        if (shortcut.IsFavourite())
        {
            int cmd = shortcut.GetCmd();
            wxString label;
            if (shortcut.GetPrimaryShortcut().IsEnabled())
            {
                wxString primaryShortcutString = utils.MakeShortcutString(shortcut.GetPrimaryShortcut());
                label = shortcut.GetName() + wxT("\t") + primaryShortcutString;
            }
            else
                label = shortcut.GetName();

            if (!lastCategory.IsEmpty() && lastCategory != shortcut.GetCategory())
                menu->AppendSeparator();

            if (shortcut.GetItemKind() == (int) wxITEM_CHECK)
                menu->AppendCheckItem(cmd, label, shortcut.GetDescription());
            else
                menu->Append(cmd, label, shortcut.GetDescription());

            lastCategory = shortcut.GetCategory();
        }
    }
    return menu->GetMenuItemCount() > 0;
}

// Get the indexes of items with primary shortcuts that are in the given categories, returning array of indexes
bool wxShortcutManager::GetIndexesForPrimaryShortcuts(const wxArrayString& categoriesToFind, wxArrayInt& foundIndexes) const
{
    int i;
    for (i = 0; i < GetShortcuts().GetCount(); i ++)
    {
        const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[i];
        if (categoriesToFind.Index(shortcut.GetCategory()) != wxNOT_FOUND && shortcut.GetPrimaryShortcut().IsEnabled())
        {
            foundIndexes.Add(i);
        }
    }
    return foundIndexes.GetCount() > 0;
}

// Append items to a menu given indexes
bool wxShortcutManager::AddToMenu(wxMenu* menu, const wxArrayInt& indexes) const
{
    wxString lastCategory;
    wxShortcutUtils utils;
    size_t i;
    for (i = 0; i < indexes.GetCount(); i ++)
    {
        int idx = indexes[i];
        const wxShortcut& shortcut = GetShortcuts().GetShortcuts()[idx];
        int cmd = shortcut.GetCmd();
        wxString label;
        if (shortcut.GetPrimaryShortcut().IsEnabled())
        {
            wxString primaryShortcutString = utils.MakeShortcutString(shortcut.GetPrimaryShortcut());
            label = shortcut.GetName() + wxT("\t") + primaryShortcutString;
        }
        else
            label = shortcut.GetName();

        if (!lastCategory.IsEmpty() && lastCategory != shortcut.GetCategory())
            menu->AppendSeparator();

        if (shortcut.GetItemKind() == (int) wxITEM_CHECK)
            menu->AppendCheckItem(cmd, label, shortcut.GetDescription());
        else
            menu->Append(cmd, label, shortcut.GetDescription());

        lastCategory = shortcut.GetCategory();
    }

    return menu->GetMenuItemCount() > 0;
}

/// Merge shortcuts from a set of style sheets, taking into account any existing shortcuts. The result
/// is put into newShortcuts.
bool wxShortcutManager::MergeShortcutsFromStyleSheets(wxShortcuts& newShortcuts, wxShortcuts& existingShortcuts, const wxList& styleSheets)
{
    int changes = 0;

    existingShortcuts.CreateHashMap();
    newShortcuts.CreateHashMap();

    size_t i;
    for (i = 0; i < styleSheets.GetCount(); i++)
    {
        wxRichTextStyleSheet* sheet = (wxRichTextStyleSheet*) styleSheets.Item(i)->GetData();
        wxString paragraphCategory = wxT("Styles/Paragraph Styles");
        wxString characterCategory = wxT("Styles/Character Styles");
        wxString listCategory = wxT("Styles/List Styles");
        size_t k = 0;
        size_t noCategories = 3;
#ifdef wxHAVE_RICHTEXT2
        noCategories ++;
        wxString boxCategory = wxT("Styles/Box Styles");
#endif
        for (k = 0; k < noCategories; k ++)
        {
            wxString category;
            size_t styleCount = 0;
            if (k == 0)
            {
                styleCount = sheet->GetParagraphStyleCount();
                category = paragraphCategory;
            }
            else if (k == 1)
            {
                styleCount = sheet->GetCharacterStyleCount();
                category = characterCategory;
            }
            else if (k == 2)
            {
                styleCount = sheet->GetListStyleCount();
                category = listCategory;
            }
#ifdef wxHAVE_RICHTEXT2
            else if (k == 3)
            {
                styleCount = sheet->GetBoxStyleCount();
                category = boxCategory;
            }
#endif
            size_t j;
            for (j = 0; j < styleCount; j++)
            {
                wxRichTextStyleDefinition* def = NULL;
                if (k == 0)
                    def = sheet->GetParagraphStyle(j);
                else if (k == 1)
                    def = sheet->GetCharacterStyle(j);
                else if (k == 2)
                    def = sheet->GetListStyle(j);
#ifdef wxHAVE_RICHTEXT2
                else if (k == 3)
                    def = sheet->GetBoxStyle(j);
#endif
                if (def && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
                {
                    wxShortcut shortcut;
                    shortcut.SetName(def->GetName());
                    shortcut.SetCategory(category);
                    shortcut.SetDescription(RichTextUtilities::GetDescription(def));
                    shortcut.SetMenuItem(false);

                    int idx = existingShortcuts.FindByCategoryAndName(category, def->GetName());
                    if (idx != -1)
                    {
                        if (existingShortcuts.GetShortcuts()[idx].GetPrimaryShortcut().IsEnabled())
                            shortcut.GetPrimaryShortcut() = existingShortcuts.GetShortcuts()[idx].GetPrimaryShortcut();
                        if (existingShortcuts.GetShortcuts()[idx].GetSecondaryShortcut().IsEnabled())
                            shortcut.GetSecondaryShortcut() = existingShortcuts.GetShortcuts()[idx].GetSecondaryShortcut();

                        if (existingShortcuts.GetShortcuts()[idx].GetCmd() == 0)
                            shortcut.SetCmd(wxWindow::NewControlId());
                        else
                            shortcut.SetCmd(existingShortcuts.GetShortcuts()[idx].GetCmd());

                        shortcut.SetFavourite(existingShortcuts.GetShortcuts()[idx].IsFavourite());
                    }
                    else
                        shortcut.SetCmd(wxWindow::NewControlId());

                    if (newShortcuts.FindByCategoryAndName(category, shortcut.GetName()) == -1)
                    {
                        newShortcuts.AddShortcut(shortcut);
                        changes ++;
                    }
                }
            }
        }
    }

    return (changes > 0);
}

// Gets the appropriate category for the kind of definition
wxString wxShortcutManager::GetCategoryForStyleDefinition(wxRichTextStyleDefinition* def)
{
    wxString category;
    if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
        category = wxT("Styles/Character Styles");
    else if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
        category = wxT("Styles/List Styles");
    else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
        category = wxT("Styles/Paragraph Styles");
    else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
        category = wxT("Styles/Box Styles");
    return category;
}

// Get the primary shortcut string for the command
wxString wxShortcutManager::GetPrimaryShortcutString(int cmd)
{
    wxString str;
    int idx = GetShortcuts().FindByCmd(cmd);
    if (idx != wxNOT_FOUND)
    {
        wxShortcut& shortcut(GetShortcuts().GetShortcuts()[idx]);
        if (shortcut.GetPrimaryShortcut().IsEnabled())
        {
            //str = GetUtils().MakeShortcutStringMacFriendly(shortcut.GetPrimaryShortcut());
            // This has to be non-Mac-friendly in the sense of being the original Ctrl+... string
            // we would normally pass.
            str = GetUtils().MakeShortcutString(shortcut.GetPrimaryShortcut());
        }
    }
    return str;
}

// Edits the given shortcut. Returns true if the shortcut changed.
bool wxShortcutManager::EditShortcut(wxShortcut& shortcut, wxWindow* parent)
{
    wxShortcutItemEditorDialog dialog;
    dialog.SetShortcut(shortcut);
    dialog.SetShortcutManager(this);
    dialog.SetSymbolMode(shortcut.GetType() == wxT("symbol"));

    dialog.Create(wxGetTopLevelParent(parent));

    if (dialog.ShowModal() == wxID_OK)
    {
        wxShortcut shortcut2 = dialog.GetShortcut();

        bool newName = shortcut2.GetName() != shortcut.GetName();
        if (newName)
            GetShortcuts().CreateHashMap();

        // No, we can't set a font for the description, so probably shouldn't try to create
        // a description containing the symbol.
#if 0
        // Update the description if necessary
        if (shortcut2.GetType() == wxT("symbol"))
            shortcut2.SetDescription(wxString(_("Inserts")) + wxT(" \"") + shortcut2.GetStringValue() + wxT("\""));
#endif

        if (!(shortcut2 == shortcut))
        {
            SetModified();

            shortcut = shortcut2;

            return true;
        }
    }
    return false;
}

void wxShortcutUtils::AddKey(const wxString& name, const wxString& codeName, int keyCode)
{
    m_keyNames.Add(name);
    m_codeNames.Add(codeName);
    m_keyCodes.Add(keyCode);
}

wxString wxShortcutUtils::MakeShortcutString(const wxShortcutInfo& info) const
{
    wxString text;

    int flags = info.GetInternalShortcutFlags();

    if ( flags & wxSHORTCUT_ACCEL_SHIFT )
        text += _("Shift+");
    if ( flags & wxSHORTCUT_ACCEL_ALT )
        text += _("Alt+");
    if ( flags & wxSHORTCUT_ACCEL_CTRL )
        text += _("Ctrl+");
#ifdef __WXMAC__
    if ( flags & wxSHORTCUT_ACCEL_RAW_CTRL )
    {
#if wxCHECK_VERSION(2,9,0)
        text += _("RawCtrl+");
#else
        text += _("XCtrl+");
#endif
    }
#endif
    const int code = info.GetShortcutKey();

    if ( code >= WXK_F1 && code <= WXK_F12 )
        text << _("F") << code - WXK_F1 + 1;
    else if ( code >= WXK_NUMPAD0 && code <= WXK_NUMPAD9 )
        text << _("KP_") << code - WXK_NUMPAD0;
    else if ( code >= WXK_SPECIAL1 && code <= WXK_SPECIAL20 )
        text << _("SPECIAL") << code - WXK_SPECIAL1 + 1;
    else // check the named keys
    {
        int n;
        for ( n = 0; n < GetCount(); n++ )
        {
            if (m_keyCodes[n] == code)
            {
                text << wxGetTranslation(m_codeNames[n]);
                break;
            }
        }

        if ( n == GetCount() )
        {
            // must be a simple key
            if (
#if !wxUSE_UNICODE
                 isascii(code) &&
#endif // ANSI
                    wxIsalnum(code) )
            {
                text << (wxChar)code;
            }
            else
            {
                wxFAIL_MSG( wxT("unknown keyboard accelerator code") );
            }
        }
    }

    return text;
}

wxString wxShortcutUtils::MakeShortcutStringMacFriendly(const wxShortcutInfo& info) const
{
    wxString str = MakeShortcutString(info);
#ifdef __WXMAC__
    str.Replace(wxT("Ctrl"), wxT("Cmd"));
#if wxCHECK_VERSION(2,9,0)
    str.Replace(wxT("RawCmd"), wxT("Ctrl"));
#else
    str.Replace(wxT("XCmd"), wxT("Ctrl"));
#endif
#endif
    return str;
}

wxString wxShortcutUtils::MakeFullShortcutString(const wxShortcut& shortcut, const wxShortcut& editorShortcut) const
{
    wxString s;
    wxString primaryShortcutString, secondaryShortcutString;
    if (shortcut.GetPrimaryShortcut().IsEnabled())
        primaryShortcutString = wxShortcutUtils::MakeShortcutStringMacFriendly(shortcut.GetPrimaryShortcut());

    if (shortcut.GetSecondaryShortcut().IsEnabled())
        secondaryShortcutString = wxShortcutUtils::MakeShortcutStringMacFriendly(shortcut.GetSecondaryShortcut());

    if (!primaryShortcutString.IsEmpty() || !secondaryShortcutString)
    {
        if (!primaryShortcutString.IsEmpty())
        {
            s << primaryShortcutString;
            if (!secondaryShortcutString.IsEmpty())
            {
                s += wxT(", ");
                s += _("or");
                s += wxT(" ");
            }
        }
        if (!secondaryShortcutString.IsEmpty())
        {
            wxString editorShortcutString = wxShortcutUtils::MakeShortcutStringMacFriendly(editorShortcut.GetPrimaryShortcut());
            if (!editorShortcutString.IsEmpty())
            {
                s << editorShortcutString << wxT(" ");
                s << secondaryShortcutString;
            }
        }
    }
    return s;
}

void wxShortcutUtils::InitKeys()
{
    AddKey(_("(None)"), wxEmptyString, 0);
    AddKey(wxT("1"), wxT("1"), '1');
    AddKey(wxT("2"), wxT("2"), '2');
    AddKey(wxT("3"), wxT("3"), '3');
    AddKey(wxT("4"), wxT("4"), '4');
    AddKey(wxT("5"), wxT("5"), '5');
    AddKey(wxT("6"), wxT("6"), '6');
    AddKey(wxT("7"), wxT("7"), '7');
    AddKey(wxT("8"), wxT("8"), '8');
    AddKey(wxT("9"), wxT("9"), '9');
    AddKey(wxT("0"), wxT("0"), '0');
    AddKey(wxT("A"), wxT("A"), 'A');
    AddKey(wxT("B"), wxT("B"), 'B');
    AddKey(wxT("C"), wxT("C"), 'C');
    AddKey(wxT("D"), wxT("D"), 'D');
    AddKey(wxT("E"), wxT("E"), 'E');
    AddKey(wxT("F"), wxT("F"), 'F');
    AddKey(wxT("G"), wxT("G"), 'G');
    AddKey(wxT("H"), wxT("H"), 'H');
    AddKey(wxT("I"), wxT("I"), 'I');
    AddKey(wxT("J"), wxT("J"), 'J');
    AddKey(wxT("K"), wxT("K"), 'K');
    AddKey(wxT("L"), wxT("L"), 'L');
    AddKey(wxT("M"), wxT("M"), 'M');
    AddKey(wxT("N"), wxT("N"), 'N');
    AddKey(wxT("O"), wxT("O"), 'O');
    AddKey(wxT("P"), wxT("P"), 'P');
    AddKey(wxT("Q"), wxT("Q"), 'Q');
    AddKey(wxT("R"), wxT("R"), 'R');
    AddKey(wxT("S"), wxT("S"), 'S');
    AddKey(wxT("T"), wxT("T"), 'T');
    AddKey(wxT("U"), wxT("U"), 'U');
    AddKey(wxT("V"), wxT("V"), 'V');
    AddKey(wxT("W"), wxT("W"), 'W');
    AddKey(wxT("X"), wxT("X"), 'X');
    AddKey(wxT("Y"), wxT("Y"), 'Y');
    AddKey(wxT("Z"), wxT("Z"), 'Z');
    
    AddKey(wxT("F1"), wxT("F1"), WXK_F1);
    AddKey(wxT("F2"), wxT("F2"), WXK_F2);
    AddKey(wxT("F3"), wxT("F3"), WXK_F3);
    AddKey(wxT("F4"), wxT("F4"), WXK_F4);
    AddKey(wxT("F5"), wxT("F5"), WXK_F5);
    AddKey(wxT("F6"), wxT("F6"), WXK_F6);
    AddKey(wxT("F7"), wxT("F7"), WXK_F7);
    AddKey(wxT("F8"), wxT("F8"), WXK_F8);
    AddKey(wxT("F9"), wxT("F9"), WXK_F9);
    AddKey(wxT("F10"), wxT("F10"), WXK_F10);
    AddKey(wxT("F11"), wxT("F11"), WXK_F11);
    AddKey(wxT("F12"), wxT("F12"), WXK_F12);

    //AddKey(_("Del"), wxT("Del"), WXK_DELETE);
    AddKey(_("Delete"), wxT("Delete"), WXK_DELETE);
    AddKey(_("Back"), wxT("BACK"), WXK_BACK);
    //AddKey(_("Ins"), wxT("Ins"), WXK_INSERT);
    AddKey(_("Insert"), wxT("Insert"), WXK_INSERT);
    AddKey(_("Return"), wxT("Return"), WXK_RETURN);
    AddKey(_("Enter"), wxT("Enter"), WXK_RETURN);

    AddKey(_("Page Up"), wxT("PgUp"), WXK_PAGEUP);
    AddKey(_("Page Down"), wxT("PgDn"), WXK_PAGEDOWN);
    AddKey(_("Left"), wxT("Left"), WXK_LEFT);
    AddKey(_("Right"), wxT("Right"), WXK_RIGHT);
    AddKey(_("Up"), wxT("Up"), WXK_UP);
    AddKey(_("Down"), wxT("Down"), WXK_DOWN);
    
    AddKey(_("Space"), wxT("Space"), WXK_SPACE);
    AddKey(_("Tab"), wxT("Tab"), WXK_TAB);
    //AddKey(_("Esc"), wxT("Esc"), WXK_ESCAPE);
    AddKey(_("Escape"), wxT("Escape"), WXK_ESCAPE);
    AddKey(_("End"), wxT("End"), WXK_END);
    AddKey(_("Home"), wxT("Home"), WXK_HOME);

    AddKey(_("Add"), wxT("Add"), WXK_ADD);
    AddKey(_("Subtract"), wxT("Subtract"), WXK_MULTIPLY);
    AddKey(_("Divide"), wxT("Divide"), WXK_DIVIDE);
    AddKey(_("Decimal"), wxT("Decimal"), WXK_DECIMAL);

    AddKey(wxT("*"), wxT("*"), '*');
    AddKey(wxT("+"), wxT("+"), '+');
    AddKey(wxT("-"), wxT("-"), '-');
    AddKey(wxT("."), wxT("."), '.');
    AddKey(wxT("/"), wxT("/"), '/');
    AddKey(wxT("{"), wxT("{"), '{');
    AddKey(wxT("}"), wxT("}"), '}');
    AddKey(wxT("["), wxT("["), '[');
    AddKey(wxT("]"), wxT("]"), ']');
    AddKey(wxT(";"), wxT(";"), ';');
    AddKey(wxT(":"), wxT(":"), ':');
    AddKey(wxT("'"), wxT("'"), '\'');
    AddKey(wxT("@"), wxT("@"), '@');
    AddKey(wxT("#"), wxT("#"), '#');
    AddKey(wxT("~"), wxT("~"), '~');
    AddKey(wxT("<"), wxT("<"), '<');
    AddKey(wxT(">"), wxT(">"), '>');
    AddKey(wxT(","), wxT(","), ',');
    AddKey(wxT("?"), wxT("?"), '?');
    AddKey(wxT("|"), wxT("|"), '|');
    AddKey(wxT("\\"), wxT("\\"), '\\');
    AddKey(wxT("="), wxT("="), '=');
#if 0
    AddKey(wxT("!"), wxT(""), '!');
    AddKey(wxT("\""), wxT(""), '"');
    AddKey(wxT("$"), wxT(""), '$');
    AddKey(wxT("%"), wxT(""), '%');
    AddKey(wxT("^"), wxT(""), '^');
    AddKey(wxT("&"), wxT(""), '&');
    AddKey(wxT("("), wxT(""), '(');
    AddKey(wxT(")"), wxT(""), ')');
    AddKey(wxT("_"), wxT(""), '_');
#endif
}

IMPLEMENT_DYNAMIC_CLASS(wxSecondaryShortcutWindow, wxDialog)

BEGIN_EVENT_TABLE(wxSecondaryShortcutWindow, wxDialog)
    EVT_MENU(wxID_ANY, wxSecondaryShortcutWindow::OnShortcut)
    EVT_BUTTON(wxID_OK, wxSecondaryShortcutWindow::OnEditShortcuts)
    EVT_BUTTON(wxID_CANCEL, wxSecondaryShortcutWindow::OnClose)
END_EVENT_TABLE()


wxSecondaryShortcutWindow::wxSecondaryShortcutWindow(wxWindow* parent, int id, const wxString& title, const wxPoint& pos, const wxSize& sz, long flags)
{
    Init();
    Create(parent, id, title, pos, sz, flags);
}

bool wxSecondaryShortcutWindow::Create(wxWindow* parent, int id, const wxString& title, const wxPoint& pos, const wxSize& sz, long flags)
{
    if (GetShowFavourites())
        flags |= wxRESIZE_BORDER;

    wxDialog::Create(parent, id, title, pos, sz, flags);

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS/*|wxWS_EX_TRANSIENT*/);

    if (m_shortcutManager)
        SetAcceleratorTable(m_shortcutManager->GetSecondaryShortcutTable());

    UIUtilities::SetStandardWindowVariant(this);

    wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(topSizer);
    wxStaticText* label = new wxStaticText(this, wxID_STATIC, _("Type a secondary shortcut"));
    topSizer->Add(label, 0, wxALL|wxALIGN_CENTER, 5);
    wxBoxSizer* sizer = new wxBoxSizer(wxHORIZONTAL);
    wxButton* button1 = new wxButton(this, wxID_OK, _("Edit Shortcuts"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
    wxButton* button2 = new wxButton(this, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
    sizer->Add(button1, 0, wxALL, 5);
    sizer->Add(button2, 0, wxALL&(~wxLEFT), 5);

    topSizer->Add(sizer, 0, wxALIGN_CENTER);

    if (GetShowFavourites() && m_shortcutManager)
    {
        wxArrayString labels, primaryShortcuts, secondaryShortcuts;    
        wxArrayInt favouriteIds;
        m_shortcutManager->AddFavourites(labels, primaryShortcuts, secondaryShortcuts, favouriteIds);

        // Only show if there are favourites
        if (favouriteIds.GetCount() > 0)
        {
            topSizer->Add(new wxStaticText(this, wxID_STATIC, _("Favourites:")), 0, wxTOP|wxRIGHT|wxLEFT, 5);
            m_favouritesListBox = new wxShortcutFavouritesListBox(this, wxID_ANY, 
                wxDefaultPosition, wxSize(HiDPI::Scale(280, this), HiDPI::Scale(280, this)), UIUtilities::GetControlBorderStyle());
            m_favouritesListBox->SetShortcuts(m_shortcutManager);
            topSizer->Add(m_favouritesListBox, 1, wxALL|wxEXPAND, 5);
        }
    }

    topSizer->SetSizeHints(this);
    //topSizer->Fit(this);

    return true;
}

bool wxSecondaryShortcutWindow::TransferDataToWindow()
{
    if (m_favouritesListBox)
    {
        m_favouritesListBox->UpdateView();
        // Actually, don't want to accidentally activate command when pressing return after Ctrl+.
#if 0
        if (m_favouritesListBox->GetItemCount() > 0)
            m_favouritesListBox->SetSelection(0);
#endif
    }

    ((wxButton*) FindWindow(wxID_OK))->SetDefault();
    FindWindow(wxID_OK)->SetFocus();

    return wxDialog::TransferDataToWindow();
}

void wxSecondaryShortcutWindow::Init()
{
    m_shortcutManager = NULL;
    m_favouritesListBox = NULL;
    m_showFavourites = false;
    m_lastCmd = 0;
}

void wxSecondaryShortcutWindow::OnShortcut(wxCommandEvent& event)
{
    //wxString msg(wxString::Format(wxT("Shortcut pressed, cmd = %d"), (int) event.GetId()));
    //wxMessageBox(msg);
    SetLastCmd(event.GetId());
    EndModal(wxID_CLOSE);
}

void wxSecondaryShortcutWindow::OnEditShortcuts(wxCommandEvent& event)
{
    m_shortcutManager->GetShortcuts().Sort();

    wxShortcutEditorDialog dialog;
    dialog.SetShortcutManager(m_shortcutManager);
    dialog.Create(this);
    dialog.ShowModal();
    if (m_shortcutManager->IsModified())
    {
        m_shortcutManager->CreatePrimaryShortcutTable();
        m_shortcutManager->CreateSecondaryShortcutTable();
    }

    EndModal(wxID_OK);
}

void wxSecondaryShortcutWindow::OnClose(wxCommandEvent& event)
{
    EndModal(wxID_CANCEL);
}

/*!
 * wxShortcutFavouritesListBox class
 */

IMPLEMENT_CLASS(wxShortcutFavouritesListBox, wxHtmlListBoxEx)

BEGIN_EVENT_TABLE(wxShortcutFavouritesListBox, wxHtmlListBoxEx)
END_EVENT_TABLE()

bool wxShortcutFavouritesListBox::sm_showDescription = true;

wxShortcutFavouritesListBox::wxShortcutFavouritesListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBoxEx(parent, id, pos, size, style)
{
    m_shortcuts = NULL;
}

wxShortcutFavouritesListBox::~wxShortcutFavouritesListBox()
{
}

void wxShortcutFavouritesListBox::SetShortcuts(wxShortcutManager* shortcuts)
{
    m_shortcuts = shortcuts;
}

/// Returns the HTML for this item
wxString wxShortcutFavouritesListBox::OnGetItem(size_t n) const
{
    if (n < m_labels.GetCount())
    {
        return m_labels[n];
    }

    return wxEmptyString;
}

int wxShortcutFavouritesListBox::GetSelectedShortcutId() const
{
    int sel = GetSelection();
    if (sel != -1)
        return GetFavouriteIds()[sel];
    else
        return -1;
}

/// Updates the list, for example if the results changed
void wxShortcutFavouritesListBox::UpdateView()
{
    Clear();
    if (!m_shortcuts)
        return;

    wxArrayString labels, primaryShortcuts, secondaryShortcuts;
    
    m_favouriteIds.Clear();
    m_labels.Clear();

    wxArrayInt favouriteIds;
    m_shortcuts->AddFavourites(labels, primaryShortcuts, secondaryShortcuts, favouriteIds, true, m_category);

    wxASSERT(labels.GetCount() == primaryShortcuts.GetCount());
    wxASSERT(labels.GetCount() == secondaryShortcuts.GetCount());

    int lastPos = labels.GetCount()-1;

    // Remove trailing separator, not needed here
    if (lastPos >= 0 && labels[lastPos].IsEmpty())
    {
        labels.RemoveAt(lastPos);
        primaryShortcuts.RemoveAt(lastPos);
        secondaryShortcuts.RemoveAt(lastPos);
        favouriteIds.RemoveAt(lastPos);
    }

    size_t i;
    for (i = 0; i < labels.GetCount(); i++)
    {
        // Add separator
        if (labels[i].IsEmpty())
        {
            // labels[i] = wxT("----------------------------");
        }
        else
        {
            wxString html;
            html << wxT("<html><head><meta charset=\"UTF-8\"></head><body leftmargin=5 topmargin=5 rightmargin=5 bottommargin=5>");
            html << wxT("<p>");
            html << wxT("<font color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"") << wxHtmlListBoxEx::GetFontSizeSpec() << wxT(">");

            wxString label = labels[i];

            wxString extra;
            if (!primaryShortcuts[i].IsEmpty())
                extra += primaryShortcuts[i];
            if (!secondaryShortcuts[i].IsEmpty())
            {
                if (!extra.IsEmpty())
                {
                    extra += wxT(", ");
                    extra += _("or");
                    extra += wxT(" ");
                }

                wxShortcutUtils utils;
                wxString editorShortcut = utils.MakeShortcutStringMacFriendly(m_shortcuts->GetEditorShortcut().GetPrimaryShortcut());
                extra += editorShortcut;
                extra += wxT(" ");
                extra += secondaryShortcuts[i];
            }
            if (!extra.IsEmpty())
            {
                label += wxT(" (");
                label += extra;
                label += wxT(")");
            }

            DataUtilities::ConvertTextToHTML(label);

            wxString secondaryText;
            int idx = m_shortcuts->GetShortcuts().FindByCmd(favouriteIds[i]);
            if (idx != wxNOT_FOUND)
            {
                const wxShortcut& shortcut = m_shortcuts->GetShortcuts().GetShortcuts()[idx];

                // Try not to repeat the symbol, if it's in the name
                if (!shortcut.GetStringValue().IsEmpty() && shortcut.GetStringValue() != shortcut.GetName() && shortcut.GetName().Find(shortcut.GetStringValue()) == wxNOT_FOUND)
                {
                    wxString extra;
                    if (shortcut.GetFontName().IsEmpty())
                    {
                        extra << wxT(" (") << shortcut.GetStringValue() << wxT(")");
                    }
                    else
                    {
                        extra << wxT(" (") << wxT("<font face=\"") + shortcut.GetFontName() + wxT("\">") << shortcut.GetStringValue() << wxT("</font> ") << DataUtilities::TextToHTML(shortcut.GetFontName()) << wxT(")");
                    }

                    // secondaryText << _("Text:") << wxT(" ") << shortcut.GetStringValue();

                    label << extra;
                }

                if (!shortcut.GetDescription().IsEmpty() && GetShowDescription())
                {
                    if (!secondaryText.IsEmpty())
                        secondaryText << wxT(". ");
                    secondaryText << shortcut.GetDescription();
                }
            }

            html << label;

            if (!secondaryText.IsEmpty())
            {
                DataUtilities::ConvertTextToHTML(secondaryText);

                html << wxT("<br>");
                html << wxT("<font size=-1 color=\"");
                if (UIUtilities::UsingDarkTheme())
                    html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
                else
                    html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
                html << wxT("\">");

                html << secondaryText;

                html << wxT("</font>");
            }

            html << wxT("</font>");
            html << wxT("</p></body></html>");

            m_labels.Add(html);
            m_favouriteIds.Add(favouriteIds[i]);
        }
    }

    SetItemCount(m_favouriteIds.GetCount());

    RefreshAll();
}
