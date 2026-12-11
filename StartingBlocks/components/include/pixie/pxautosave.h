/////////////////////////////////////////////////////////////////////////////
// Name:        pxautosave.h
// Purpose:     Auto-save management
// Author:      Julian Smart
// Modified by:
// Created:     2010-01-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXAUTOSAVE_H_
#define _PX_PXAUTOSAVE_H_

#include "wx/confbase.h"
#include "wx/dynarray.h"

/*!
 * Auto-save item
 */

class pxAutoSaveItem: public wxObject
{
public:
    DECLARE_DYNAMIC_CLASS(pxAutoSaveItem)

    pxAutoSaveItem()
    {
        Init();
    }

    pxAutoSaveItem(const pxAutoSaveItem& item)
    {
        Copy(item);
    }

    void operator =(const pxAutoSaveItem& item)
    {
        Copy(item);
    }

    void Copy(const pxAutoSaveItem& item)
    {
        m_originalFilename = item.m_originalFilename;
        m_autoSaveFilename = item.m_autoSaveFilename;
    }

    void Init() { }

    wxString    m_originalFilename;
    wxString    m_autoSaveFilename;
};

WX_DECLARE_OBJARRAY(pxAutoSaveItem, pxAutoSaveItemArray);

/*!
 * Auto-save registry
 */

class pxAutoSaveRegistry: public wxObject
{
public:
    DECLARE_DYNAMIC_CLASS(pxAutoSaveRegistry)

    pxAutoSaveRegistry()
    {
        Init();
    }

    pxAutoSaveRegistry(const pxAutoSaveRegistry& registry)
    {
        Copy(registry);
    }

    void operator =(const pxAutoSaveRegistry& registry)
    {
        Copy(registry);
    }

    void Copy(const pxAutoSaveRegistry& registry)
    {
        m_items = registry.m_items;
        m_relocatedEditingItems = registry.m_relocatedEditingItems;
    }

    void Init() { }

    void Clear() { m_items.Clear(); }

    bool SaveRegistry();
    bool SaveRegistry(wxConfigBase& config);
    bool LoadRegistry();
    bool LoadRegistry(wxConfigBase& config);

    size_t GetCount() const { return m_items.GetCount(); }

    bool Add(const pxAutoSaveItem& item) { m_items.Add(item); return true; }
    bool Add(const wxString& originalFilename, const wxString& autoSaveFilename);

    pxAutoSaveItem* FindByOriginalFilename(const wxString& filename) const;

    bool RemoveByOriginalFilename(const wxString& filename, bool removeAutoSaveFile = false);
    bool Remove(size_t i);

    pxAutoSaveItem& GetItem(size_t i) { return m_items[i]; }
    const pxAutoSaveItem& GetItem(size_t i) const { return m_items[i]; }

    pxAutoSaveItemArray& GetItems() { return m_items; }
    const pxAutoSaveItemArray& GetItems() const { return m_items; }

    // *** Recovery for files that were being edited in a temporary file (relocated) for
    // file sync service compatibility, but were ophaned when Jutoh crashed.

    size_t GetRelocatedCount() const { return m_relocatedEditingItems.GetCount(); }

    pxAutoSaveItem& GetRelocatedItem(size_t i) { return m_relocatedEditingItems[i]; }
    const pxAutoSaveItem& GetRelocatedItem(size_t i) const { return m_relocatedEditingItems[i]; }

    pxAutoSaveItemArray& GetRelocatedEditingItems() { return m_relocatedEditingItems; }
    const pxAutoSaveItemArray& GetRelocatedEditingItems() const { return m_relocatedEditingItems; }

    bool AddRelocated(const pxAutoSaveItem& item) { m_relocatedEditingItems.Add(item); return true; }
    bool AddRelocated(const wxString& originalFilename, const wxString& tempFilename);
    pxAutoSaveItem* FindRelocatedByOriginalFilename(const wxString& filename) const;

    bool RemoveRelocatedByOriginalFilename(const wxString& filename, bool removeAutoSaveFile = false);
    bool RemoveRelocated(size_t i);

    void ClearRelocated() { m_relocatedEditingItems.Clear(); }

    void ClearAll() { Clear(); ClearRelocated(); }

protected:
    pxAutoSaveItemArray m_items;
    pxAutoSaveItemArray m_relocatedEditingItems;
};


#endif
    // _PX_PXAUTOSAVE_H_
