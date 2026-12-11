////////////////////////////////////////////////////
// Name:        macrostore.cpp
// Purpose:     Manages a store of macros.
// Author:      Julian Smart
// Modified by:
// Created:     2011-02-21
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"

#include "datautils/macrostore.h"

WX_DEFINE_OBJARRAY(wxMacroBodyArray)
WX_DEFINE_OBJARRAY(wxMacroArray)
WX_DEFINE_OBJARRAY(wxMacroStoreArray)

void wxMacro::Copy(const wxMacro& macro)
{
    m_bodies = macro.m_bodies;
    m_name = macro.m_name;
    m_parameters = macro.m_parameters;
}

void wxMacro::RemoveBody(const wxString& name)
{
    int idx = FindBody(name);
    if (idx != -1)
        RemoveBody(idx);
}

void wxMacro::RemoveBody(int idx)
{
    m_bodies.RemoveAt(idx);
}

void wxMacro::InitializeBodies(const wxArrayString& bodyNames)
{
    size_t i;
    for (i = 0; i < bodyNames.GetCount(); i++)
    {
        const wxString& name = bodyNames[i];
        int idx = FindBody(name);
        if (idx == -1)
        {
            AddBody(wxMacroBody(name));
        }
    }
}

void wxMacro::Clear()
{
    m_bodies.Clear();
}

int wxMacro::FindBody(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_bodies.GetCount(); i++)
    {
        if (m_bodies[i].GetName() == name)
        return i;
    }
    return -1;
}

// Save macro
bool wxMacro::Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_name, wxT("macro-name"));
    helper.Write(DataUtilities::ArrayToString(m_parameters), wxT("macro-parameters"));
    helper.Write((int) m_bodies.GetCount(), wxT("macro-body-count"));
    helper.WriteEnd();

    size_t j;
    for (j = 0; j < m_bodies.GetCount(); j++)
    {
        const wxMacroBody& body = m_bodies[j];
        helper.Write(body.GetName(), wxT("macro-body-name"));
        helper.Write(body.GetValue(), wxT("macro-body-value"));
        helper.WriteEnd();
    }

    return true;
}

// Load macro
bool wxMacro::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_bodies.Clear();
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant v;
    int bodyCount = 0;
    while (helper.Read(v))
    {
        if (v.GetName() == wxT("macro-name"))
            m_name = v.GetString();
        else if (v.GetName() == wxT("macro-parameters"))
        {
            wxString params = v.GetString();
            m_parameters = DataUtilities::StringToArray(params);
        }
        else if (v.GetName() == wxT("macro-body-count"))
            bodyCount = (int) v.GetLong();

        v.MakeNull();
    }

    int i;
    for (i = 0; i < bodyCount; i++)
    {
        wxMacroBody body;
        while (helper.Read(v))
        {
            if (v.GetName() == wxT("macro-body-name"))
                body.SetName(v.GetString());
            else if (v.GetName() == wxT("macro-body-value"))
                body.SetValue(v.GetString());
            v.MakeNull();
        }
        m_bodies.Add(body);
    }

    return true;
}

void wxMacroStore::Copy(const wxMacroStore& store)
{
    m_macros = store.m_macros;
    m_storeName = store.m_storeName;
}

void wxMacroStore::RemoveMacro(const wxString& name)
{
    int idx = FindMacro(name);
    if (idx != -1)
        RemoveMacro(idx);
}

void wxMacroStore::RemoveMacro(int idx)
{
    m_macros.RemoveAt(idx);
}

/// Clear the store
void wxMacroStore::Clear()
{
    m_macros.Clear();
}

/// Find a macro index
int wxMacroStore::FindMacro(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_macros.GetCount(); i++)
    {
        if (m_macros[i].GetName() == name)
            return i;
    }
    return -1;
}

/// Load from file
bool wxMacroStore::LoadFile(const wxString& filename)
{
    wxFileInputStream stream(filename);
    wxDataInputStream dataStream(stream);
    return Load(stream, dataStream);
}

/// Save to file
bool wxMacroStore::SaveFile(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    wxDataOutputStream dataStream(stream);
    return Save(stream, dataStream);
}

// Save macros
bool wxMacroStore::Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_storeName, wxT("macro-store-name"));
    helper.Write((int) m_macros.GetCount(), wxT("macro-count"));
    helper.WriteEnd();

    size_t j;
    for (j = 0; j < m_macros.GetCount(); j++)
    {
        const wxMacro& macro = m_macros[j];
        macro.Save(stream, dataStream);
    }
    return true;
}

// Load macros
bool wxMacroStore::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_macros.Clear();
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant v;
    int macroCount = 0;
    while (helper.Read(v))
    {
        if (v.GetName() == wxT("macro-store-name"))
            m_storeName = v.GetString();
        else if (v.GetName() == wxT("macro-count"))
            macroCount = (int) v.GetLong();

        v.MakeNull();
    }

    int i;
    for (i = 0; i < macroCount; i++)
    {
        wxMacro macro;
        macro.Load(stream, dataStream);
        m_macros.Add(macro);
    }
    return true;
}

/// Merge
bool wxMacroStore::Merge(const wxMacroStore& store, bool overrideExisting)
{
    // TODO
    return false;
}

/// Sort alphabetically
bool wxMacroStore::Sort()
{
    // TODO
    return false;
}

void wxMacroStores::Init()
{
}

wxMacroStore* wxMacroStores::FindStore(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_stores.GetCount(); i++)
    {
        if (m_stores[i].GetStoreName() == name)
            return & m_stores[i];
    }
    return NULL;
}

bool wxMacroStores::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) m_stores.GetCount(), wxT("macro-store-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_stores.GetCount(); i++)
    {
        m_stores[i].Save(stream, dataStream);
    }

    return true;
}

bool wxMacroStores::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    return Save(stream);
}

bool wxMacroStores::Load(wxInputStream& stream)
{
    m_stores.Clear();
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    int storeCount = 0;
    wxVariant v;
    while (helper.Read(v))
    {
        if (v.GetName() == wxT("macro-store-count"))
            storeCount = (int) v.GetLong();
        v.MakeNull();
    }

    int i;
    for (i = 0; i < storeCount; i++)
    {
        wxMacroStore store;
        store.Load(stream, dataStream);
        m_stores.Add(store);
    }

    return true;
}

bool wxMacroStores::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    return Load(stream);
}

wxMacroStore& wxMacroStores::Add(const wxMacroStore& store)
{
    m_stores.Add(store);
    return m_stores[m_stores.GetCount()-1];
}

/// Delete a store
bool wxMacroStores::Delete(size_t i)
{
    m_stores.RemoveAt(i);
    return true;
}
