/////////////////////////////////////////////////////////////////////////////
// Name:        propertystore.h
// Purpose:     A class for storing and editing general variant-based properties
// Author:      Julian Smart
// Modified by:
// Created:     2007-07-10
// RCS-ID:      $Id: propertystore.cpp,v 1.1 2007/07/10 02:25:15 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "guide/pmutils.h"
#include "guide/pmproject.h"
#include "datautils/datautils.h"

#include "symbols.h"

#include "propertyeditor/wbproperty.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "propertystore.h"

/*!
 * Class for manipulating properties
 */

IMPLEMENT_CLASS(wbPropertyStore, wxObject)

wbPropertyStore::wbPropertyStore()
{
}

wbPropertyStore::~wbPropertyStore()
{
}

/// Clear store
void wbPropertyStore::Clear()
{
    m_properties.Clear();
}

/// Init store
void wbPropertyStore::Init()
{
}

/// Copy store
void wbPropertyStore::Copy(const wbPropertyStore& store)
{
    Clear();
    m_properties = store.m_properties;
}

/// Equality operator
bool wbPropertyStore::operator== (const wbPropertyStore& store)
{
    // TODO
    return false;
}

/// Add property
bool wbPropertyStore::AddProperty(wbProperty* property)
{
    m_properties.AddProperty(property);
    return true;
}

/// Remove property
bool wbPropertyStore::RemoveProperty(const wxString& name)
{
    m_properties.DeleteProperty(name);
    return true;
}

/// Set property
bool wbPropertyStore::SetProperty(const wxString& name, const wxString& value)
{
    m_properties.SetProperty(name, value);
    return true;
}

/// Set property
bool wbPropertyStore::SetProperty(const wxVariant& variant)
{
    m_properties.SetProperty(variant.GetName(), variant);
    return true;
}

/// Get property for name
wbProperty* wbPropertyStore::GetProperty(const wxString& name) const
{
    return m_properties.FindProperty(name);
}

/// Has property?
bool wbPropertyStore::HasProperty(const wxString& name) const
{
    return (GetProperty(name) != NULL);
}

/// Save properties
bool wbPropertyStore::Save(wxConfigBase& config)
{
    size_t i;
    wxString str;
#if 0
    // First delete existing entries
    wxArrayString existingEntries;
    long idx;
    if (config.GetFirstEntry(str, idx))
    {
        existingEntries.Add(str);
        while (config.GetNextEntry(str, idx))
        {
            existingEntries.Add(str);
        }
    }

    for (i = 0; i < existingEntries.GetCount(); i++)
    {
        config.DeleteEntry(existingEntries[i], false);
    }
#endif

    // Now we can save the properties
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        str = wxEmptyString;
        if (m_properties.GetProperty(i)->GetVariant().GetData())
            m_properties.GetProperty(i)->GetVariant().GetData()->Write(str);
        config.Write(m_properties.GetProperty(i)->GetName(), str);
    }

    return true;
}

bool wbPropertyStore::Save(const wxString& filename)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    fileConfig.SetPath(wxT("Global Defaults"));
    return Save(fileConfig);
}

/// Load properties
bool wbPropertyStore::Load(wxConfigBase& config, wxGeneralPurposeStringHashMap* oldToNewMapping)
{
    wxString str;
    long idx;
    if (config.GetFirstEntry(str, idx))
    {
        wxString val;
        config.Read(str, & val);

        wxString actualName = str;
        if (oldToNewMapping)
        {
            const wxGeneralPurposeStringHashMap::const_iterator& it = oldToNewMapping->find(str);
            if (it != oldToNewMapping->end())
                actualName = it->second;
        }

        wbProperty* p = GetProperty(actualName);
        if (p && p->GetVariant().GetData())
        {
            p->GetVariant().GetData()->Read(val);
        }
        while (config.GetNextEntry(str, idx))
        {
            config.Read(str, & val);
            actualName = str;
            if (oldToNewMapping)
            {
                const wxGeneralPurposeStringHashMap::const_iterator& it = oldToNewMapping->find(str);
                if (it != oldToNewMapping->end())
                    actualName = it->second;
            }

            wbProperty* p = GetProperty(actualName);
            if (p && p->GetVariant().GetData())
            {
                p->GetVariant().GetData()->Read(val);
            }
        }
    }
    return true;
}

bool wbPropertyStore::Load(const wxString& filename, wxGeneralPurposeStringHashMap* oldToNewMapping)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    fileConfig.SetPath(wxT("Global Defaults"));
    return Load(fileConfig, oldToNewMapping);
}

/*!
 * The data for the property editor.
 */

IMPLEMENT_CLASS(wbPropertyStoreData, wxPropertyEditorData)

wbPropertyStoreData::wbPropertyStoreData()
{
}

wbPropertyStoreData::~wbPropertyStoreData()
{
}

/// Apply the property.
bool wbPropertyStoreData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    return true;
}

/// Can we edit this property?
bool wbPropertyStoreData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// Notification that the properties have been modified
void wbPropertyStoreData::Modify()
{
}

/// Transfer properties from document to this data
void wbPropertyStoreData::TransferFromStore(wbPropertyStore& store)
{
    GetProperties() = store.GetProperties();
}

/// Transfer properties from data to this document
void wbPropertyStoreData::TransferToStore(wbPropertyStore& store)
{
    store.GetProperties() = GetProperties();
}


