/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/profileeditor.cpp
// Purpose:     A higher-level profile editor based on wxPropertyEditor.
// Author:      Julian Smart
// Modified by:
// Created:     2015-08-12
// Copyright:   (c) Julian Smart, Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/tokenzr.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"

#include "propertyeditor/profileeditor.h"

IMPLEMENT_CLASS(wxProfileDocument, wxObject)

WX_DEFINE_OBJARRAY(wxProfileDocumentArray)

void wxProfileDocument::Init()
{
    m_data.GetProperties().Clear();
}

wxProfileDocument::~wxProfileDocument()
{
}

bool wxProfileDocument::operator==(const wxProfileDocument& profile) const
{
    if (m_name != profile.m_name || m_description != profile.m_description)
        return false;
    return (m_data == profile.m_data);
}

wbProperty* wxProfileDocument::Add(const wxString& descr, const wxVariant& var, const wxString& editor,
        const wxString& groupName, const wxString& exclusivityGroupName)
{
    return m_data.GetProperties().AddProperty(
            new wbProperty(descr, var, editor, groupName, exclusivityGroupName));
}

wbProperty* wxProfileDocument::Add(const wxString& descr, const wxVariant& var, const wxString& editor,
        const wxArrayString& choices)
{
    wbProperty* prop = m_data.GetProperties().AddProperty(
            new wbProperty(descr, var, editor));
    prop->SetChoices(choices);
    return prop;
}

bool wxProfileDocument::GetValueBool(const wxString& name) const
{
    return GetData().GetProperties().FindPropertyValueBool(name);
}

wxString wxProfileDocument::GetValueString(const wxString& name) const
{
    return GetData().GetProperties().FindPropertyValueString(name);
}

long wxProfileDocument::GetValueLong(const wxString& name) const
{
    return GetData().GetProperties().FindPropertyValueLong(name);
}

void wxProfileDocument::SetValue(const wxString& name, bool b)
{
    GetData().GetProperties().SetProperty(name, b);
}

void wxProfileDocument::SetValue(const wxString& name, const wxString& value)
{
    GetData().GetProperties().SetProperty(name, value);
}

void wxProfileDocument::SetValue(const wxString& name, long i)
{
    GetData().GetProperties().SetProperty(name, i);
}

// --------------------------------------------------------------------------

void wxProfileDocument::Copy(const wxProfileDocument& profile)
{
    m_name = profile.m_name;
    m_description = profile.m_description;
    m_data = profile.m_data;
}

IMPLEMENT_CLASS(wxProfileDocuments, wxObject)

wxProfileDocuments::~wxProfileDocuments()
{
}

void wxProfileDocuments::Init()
{
}

bool wxProfileDocuments::operator==(const wxProfileDocuments& profiles) const
{
    if (GetCount() != profiles.GetCount())
        return false;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!(m_profiles[i] == profiles.m_profiles[i]))
            return false;
    }

    return true;
}

void wxProfileDocuments::Clear()
{
    m_profiles.Clear();
}

void wxProfileDocuments::Copy(const wxProfileDocuments& profiles)
{
    m_profiles = profiles.m_profiles;
}

// Find a profile
wxProfileDocument* wxProfileDocuments::FindProfile(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_profiles[i].GetName() == name)
            return & m_profiles[i];
    }
    return NULL;
}

int wxProfileDocuments::FindProfileIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_profiles[i].GetName() == name)
            return i;
    }
    return -1;
}

// Add a profile
wxProfileDocument& wxProfileDocuments::Add(const wxProfileDocument& profile)
{
    m_profiles.Add(profile);
    return m_profiles[m_profiles.GetCount()-1];
}

wbProperty* wxProfileDocument::FindProperty(const wxString& name) const
{
    return GetData().GetProperties().FindProperty(name);
}

// Delete a profile
bool wxProfileDocuments::Delete(size_t i)
{
    m_profiles.RemoveAt(i);
    return true;
}

// Save profiles
bool wxProfileDocuments::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    dataStream << (int) GetCount();

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxProfileDocument* c = GetProfile(i);
        helper.Write(wxVariant(c->GetName(), wxT("name")));
        helper.Write(wxVariant(c->GetDescription(), wxT("description")));

        size_t j;
        for (j = 0; j < c->GetData().GetProperties().GetCount(); j++)
        {
            wbProperty* prop = c->GetData().GetProperties().GetNth(j);
            helper.Write(prop->GetVariant());
        }
        helper.WriteEnd();
    }

    return true;
}

// Load profiles
bool wxProfileDocuments::Load(wxInputStream& stream)
{
    m_profiles.Clear();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant variant;
    dataStream >> count;
    size_t i;

    // The template profile
    wxProfileDocument c1;
    CreateProfileProperties(& c1);
    
    for (i = 0; i < (size_t) count; i++)
    {
        m_profiles.Add(c1);
        wxProfileDocument& c = m_profiles[i];

        while (helper.Read(variant))
        {
            if (variant.GetName() == wxT("name"))
                c.SetName(variant.GetString());
            else if (variant.GetName() == wxT("description"))
                c.SetDescription(variant.GetString());
            else
            {
                wbProperty* prop = c.GetData().GetProperties().FindProperty(variant.GetName());
                if (prop)
                {
                    prop->SetValue(variant);
                }
            }

            variant.MakeNull();
        }
    }

    if (GetCount() == 0)
        AddDefaultProfile();

    return true;
}

bool wxProfileDocuments::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    return Load(stream);
}

bool wxProfileDocuments::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    return Save(stream);
}

wxProfileDocument* wxProfileDocuments::GetProfile(size_t i)
{
    if (GetCount() == 0)
        return NULL;

    return & m_profiles[i];
}

wxProfileDocument* wxProfileDocuments::GetProfile(size_t i) const
{
    if (GetCount() == 0)
        return NULL;

    return & m_profiles[i];
}

wxArrayString wxProfileDocuments::GetProfileNames() const
{
    wxArrayString profiles;
    size_t i;
    for (i = 0; i < m_profiles.GetCount(); i++)
    {
        profiles.Add(m_profiles[i].GetName());
    }
    return profiles;
}

/*!
 * The data for the profiles
 */

IMPLEMENT_CLASS(wxProfileData, wxPropertyEditorData)

wxProfileData::wxProfileData()
{
    m_profiles = NULL;
}

wxProfileData::~wxProfileData()
{
}

void wxProfileData::Copy(const wxProfileData& data)
{
    m_properties = data.m_properties;
    m_profiles = data.m_profiles;
}

/// Apply the property.
bool wxProfileData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    wxASSERT(m_profiles != NULL);
    if (m_profiles)
        return m_profiles->ApplyProperty(* this, property, oldValue, refresh);
    else
        return false;
}

/// Called when the new value is about to be applied to the property. The data still has
/// the old values.
bool wxProfileData::ApplyingProperty(wbProperty* property, const wxVariant& oldValue, const wxVariant& newValue)
{
    wxASSERT(m_profiles != NULL);
    if (m_profiles)
        return m_profiles->ApplyingProperty(* this, property, oldValue, newValue);
    else
        return false;
}

/// Can we edit this property?
bool wxProfileData::CanEditProperty(wbProperty* prop)
{
    wxASSERT(m_profiles != NULL);
    if (m_profiles)
        return m_profiles->CanEditProperty(* this, prop);
    else
        return false;
}

/// The default property
wxString wxProfileData::GetDefaultProperty()
{
    wxASSERT(m_profiles != NULL);
    if (m_profiles)
        m_profiles->GetDefaultProperty(* this);

    return wxEmptyString;
}

/// Notification that the properties have been modified
void wxProfileData::Modify()
{
    wxASSERT(m_profiles != NULL);
    if (m_profiles)
        m_profiles->Modify(* this);
}

