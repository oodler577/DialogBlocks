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

#include "pixie/pxpch.h"

#include "wx/arrimpl.cpp"

#include "fileutils/fileutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxautosave.h"

IMPLEMENT_DYNAMIC_CLASS(pxAutoSaveItem, wxObject)
IMPLEMENT_DYNAMIC_CLASS(pxAutoSaveRegistry, wxObject)

WX_DEFINE_OBJARRAY(pxAutoSaveItemArray);

bool pxAutoSaveRegistry::SaveRegistry()
{
    return SaveRegistry(* pxGetProjectManager().GetConfig());
}

bool pxAutoSaveRegistry::SaveRegistry(wxConfigBase& config)
{
    config.SetPath(wxT("/AutoSave/"));

    config.Write(wxT("AutoSaveCount"), (int) m_items.GetCount());
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        wxString key1 = wxString::Format(wxT("OriginalFilename%d"), (int) i);
        wxString key2 = wxString::Format(wxT("AutoSaveFilename%d"), (int) i);
        config.Write(key1, m_items[i].m_originalFilename);
        config.Write(key2, m_items[i].m_autoSaveFilename);
    }

    config.SetPath(wxT("/"));

    config.SetPath(wxT("/RelocatedFiles/"));

    config.Write(wxT("RelocatedFilesCount"), (int) m_relocatedEditingItems.GetCount());
    for (i = 0; i < m_relocatedEditingItems.GetCount(); i++)
    {
        wxString key1 = wxString::Format(wxT("OriginalFilename%d"), (int) i);
        wxString key2 = wxString::Format(wxT("RelocatedFilename%d"), (int) i);
        config.Write(key1, m_relocatedEditingItems[i].m_originalFilename);
        config.Write(key2, m_relocatedEditingItems[i].m_autoSaveFilename);
    }

    config.SetPath(wxT("/"));
    config.Flush();

    return true;
}

bool pxAutoSaveRegistry::LoadRegistry()
{
    return LoadRegistry(* pxGetProjectManager().GetConfig());
}

bool pxAutoSaveRegistry::LoadRegistry(wxConfigBase& config)
{
    config.SetPath(wxT("/AutoSave/"));

    int count = 0;
    config.Read(wxT("AutoSaveCount"), & count);
    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        wxString key1 = wxString::Format(wxT("OriginalFilename%d"), (int) i);
        wxString key2 = wxString::Format(wxT("AutoSaveFilename%d"), (int) i);

        pxAutoSaveItem item;
        config.Read(key1, & item.m_originalFilename);
        config.Read(key2, & item.m_autoSaveFilename);

        if (!item.m_originalFilename.IsEmpty() &&
            !item.m_autoSaveFilename.IsEmpty() &&
            wxFileExists(item.m_autoSaveFilename) &&
            wxFileExists(item.m_originalFilename) 
            )
        {
            m_items.Add(item);            
        }
    }

    config.SetPath(wxT("/"));

    config.SetPath(wxT("/RelocatedFiles/"));

    count = 0;
    config.Read(wxT("RelocatedFilesCount"), & count);
    for (i = 0; i < (size_t) count; i++)
    {
        wxString key1 = wxString::Format(wxT("OriginalFilename%d"), (int) i);
        wxString key2 = wxString::Format(wxT("RelocatedFilename%d"), (int) i);

        pxAutoSaveItem item;
        config.Read(key1, & item.m_originalFilename);
        config.Read(key2, & item.m_autoSaveFilename);

        if (!item.m_originalFilename.IsEmpty() &&
            !item.m_autoSaveFilename.IsEmpty() &&
            wxFileExists(item.m_autoSaveFilename) // Original file may not exist if we created a new file
            )
        {
            m_relocatedEditingItems.Add(item);            
        }
    }

    config.SetPath(wxT("/"));
    return true;
}

bool pxAutoSaveRegistry::Add(const wxString& originalFilename, const wxString& autoSaveFilename)
{
    pxAutoSaveItem* existingItem = FindByOriginalFilename(originalFilename);
    if (existingItem)
    {
        existingItem->m_autoSaveFilename = autoSaveFilename;

        return true;
    }
    else
    {
        pxAutoSaveItem item;
        item.m_originalFilename = originalFilename;
        item.m_autoSaveFilename = autoSaveFilename;
        return Add(item);
    }
}

pxAutoSaveItem* pxAutoSaveRegistry::FindByOriginalFilename(const wxString& filename) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (m_items[i].m_originalFilename == filename)
        {
            return & m_items[i];
        }
    }
    return NULL;
}

bool pxAutoSaveRegistry::RemoveByOriginalFilename(const wxString& filename, bool removeAutoSaveFile)
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (m_items[i].m_originalFilename == filename)
        {
            if (removeAutoSaveFile && !m_items[i].m_autoSaveFilename.IsEmpty() &&
                wxFileExists(m_items[i].m_autoSaveFilename) &&
                m_items[i].m_autoSaveFilename != m_items[i].m_originalFilename)
            {
                wxRemoveFile(m_items[i].m_autoSaveFilename);
            }

            return Remove(i);
        }
    }
    return false;
}

bool pxAutoSaveRegistry::Remove(size_t i)
{
    m_items.RemoveAt(i);
    return true;
}

bool pxAutoSaveRegistry::AddRelocated(const wxString& originalFilename, const wxString& tempFilename)
{
    pxAutoSaveItem* existingItem = FindRelocatedByOriginalFilename(originalFilename);
    if (existingItem)
    {
        existingItem->m_autoSaveFilename = tempFilename;

        return true;
    }
    else
    {
        pxAutoSaveItem item;
        item.m_originalFilename = originalFilename;
        item.m_autoSaveFilename = tempFilename;
        return AddRelocated(item);
    }
}

pxAutoSaveItem* pxAutoSaveRegistry::FindRelocatedByOriginalFilename(const wxString& filename) const
{
    size_t i;
    for (i = 0; i < m_relocatedEditingItems.GetCount(); i++)
    {
        if (m_relocatedEditingItems[i].m_originalFilename == filename)
        {
            return & m_relocatedEditingItems[i];
        }
    }
    return NULL;
}

bool pxAutoSaveRegistry::RemoveRelocatedByOriginalFilename(const wxString& filename, bool removeTempFile)
{
    size_t i;
    for (i = 0; i < m_relocatedEditingItems.GetCount(); i++)
    {
        if (m_relocatedEditingItems[i].m_originalFilename == filename)
        {
            if (removeTempFile && !m_relocatedEditingItems[i].m_autoSaveFilename.IsEmpty() &&
                wxFileExists(m_relocatedEditingItems[i].m_autoSaveFilename) &&
                m_relocatedEditingItems[i].m_autoSaveFilename != m_relocatedEditingItems[i].m_originalFilename)
            {
                wxRemoveFile(m_relocatedEditingItems[i].m_autoSaveFilename);
            }

            return RemoveRelocated(i);
        }
    }
    return false;
}

bool pxAutoSaveRegistry::RemoveRelocated(size_t i)
{
    m_relocatedEditingItems.RemoveAt(i);
    return true;
}
