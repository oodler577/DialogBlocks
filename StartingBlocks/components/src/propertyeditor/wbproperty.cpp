/////////////////////////////////////////////////////////////////////////////
// Name:        wbproperty.cpp
// Purpose:     wbProperty objects represent name/value pairs.
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-11
// RCS-ID:      $Id: wbproperty.cpp,v 1.2 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "propertyeditor/wbproperty.h"
//#include "anthemionutils.h"

IMPLEMENT_CLASS(wbProperty, wxObject)

wxString stPropertyCategory::sm_category;

// Is this property applicable to the given wxWidgets version?
bool wbProperty::IsApplicableToVersion(const wxString& useVersion) const
{
    return (useVersion.IsEmpty() || useVersion == wxT("<Any>") ||
        (
        (GetMinVersion().IsEmpty() || wbVersionGe(useVersion, GetMinVersion())) &&
        (GetMaxVersion().IsEmpty() || wbVersionGe(GetMaxVersion(), useVersion))
        ));
}

IMPLEMENT_CLASS(wbProperties, wxObject)

wbProperty* wbProperties::AddProperty(wbProperty* property, const wxString& insertAfter)
{
    wbProperty* oldProp = FindProperty(property->GetName());
    if (oldProp)
        m_list.DeleteObject(oldProp);

    wxObjectList::compatibility_iterator insertBeforeNode = NULL;
    if (!insertAfter.IsEmpty())
    {
        wbProperty* insertAfterProp = FindProperty(insertAfter);
        if (insertAfterProp)
        {
            wxObjectList::compatibility_iterator node = m_list.Find(insertAfterProp);
            if (node)
                insertBeforeNode = node->GetNext();
        }
    }
    if (insertBeforeNode)
        m_list.Insert(insertBeforeNode, property);
    else
        m_list.Append(property);

    if (oldProp)
    {
        property->GetVariant() = oldProp->GetVariant();

        delete oldProp;
    }
    return property;
}

void wbProperties::RemoveProperty(wbProperty* property)
{
    m_list.DeleteObject(property);
}

void wbProperties::DeleteProperty(wbProperty* property)
{
    m_list.DeleteObject(property);
    delete property;
}

void wbProperties::DeleteProperty(size_t i)
{
    wbProperty* prop = GetProperty(i);
    if (prop)
        DeleteProperty(prop);
}

void wbProperties::DeleteProperty(const wxString& name)
{
    wbProperty* prop = FindProperty(name);
    if (prop)
    {
        m_list.DeleteObject(prop);
        delete prop;
    }
}

wbProperty* wbProperties::FindProperty(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();
        if (prop->GetName() == name)
            return prop;

        node = node->GetNext();
    }
    return (wbProperty*) NULL;
}

wbProperty* wbProperties::FindPropertyByDisplayName(const wxString& name)
{
    wxObjectList::compatibility_iterator node = m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();
        if (prop->GetDisplayName() == name)
            return prop;

        node = node->GetNext();
    }
    return (wbProperty*) NULL;
}

wxVariant wbProperties::FindPropertyValue(const wxString& name) const
{
    wbProperty* prop = FindProperty(name);
    if (prop)
        return prop->m_variant;
    else
        return wxEmptyString;
}

wxString wbProperties::FindPropertyValueString(const wxString& name) const
{
    wbProperty* prop = FindProperty(name);
    if (prop)
        return prop->m_variant.GetString();
    else
        return wxEmptyString;
}

bool wbProperties::FindPropertyValueBool(const wxString& name) const
{
    wbProperty* prop = FindProperty(name);
    if (prop)
        return prop->m_variant.GetBool();
    else
        return false;
}

long wbProperties::FindPropertyValueLong(const wxString& name) const
{
    wbProperty* prop = FindProperty(name);
    if (prop)
        return prop->m_variant.GetLong();
    else
        return 0;
}

double wbProperties::FindPropertyValueDouble(const wxString& name) const
{
    wbProperty* prop = FindProperty(name);
    if (prop)
        return prop->m_variant.GetDouble();
    else
        return 0.0;
}

wbProperty* wbProperties::FindOrCreateProperty(const wxString& name)
{
    wbProperty* prop = FindProperty(name);
    if (!prop)
    {
        prop = new wbProperty(name);
        AddProperty(prop);
    }
    return prop;
}

void wbProperties::Clear()
{
    m_list.DeleteContents(TRUE);
    m_list.Clear();
    m_list.DeleteContents(FALSE);
}

void wbProperties::Copy(const wbProperties& properties)
{
    wxObjectList::compatibility_iterator node = properties.m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

        //AddProperty(new wbProperty(* prop));
        GetList().Append(new wbProperty(* prop));

        node = node->GetNext();
    }
}

bool wbProperties::operator == (const wbProperties& properties) const
{
    if (m_list.GetCount() != properties.m_list.GetCount())
        return false;

    wxObjectList::compatibility_iterator node1 = m_list.GetFirst();
    wxObjectList::compatibility_iterator node2 = properties.m_list.GetFirst();
    while (node1 && node2)
    {
        wbProperty* prop1 = (wbProperty*) node1->GetData();
        wbProperty* prop2 = (wbProperty*) node2->GetData();

        if (!(*prop1 == *prop2))
            return false;

        node1 = node1->GetNext();
        node2 = node2->GetNext();
    }
    return true;
}

void wbProperties::SetProperty(const wxString& name, const wxString& value)
{
    wbProperty* prop = FindOrCreateProperty(name);
    prop->SetValue(value);
}

void wbProperties::SetProperty(const wxString& name, long value)
{
    wbProperty* prop = FindOrCreateProperty(name);
    prop->GetVariant() = value;
}

void wbProperties::SetProperty(const wxString& name, double value)
{
    wbProperty* prop = FindOrCreateProperty(name);
    prop->GetVariant() = value;
}

void wbProperties::SetProperty(const wxString& name, bool value)
{
    wbProperty* prop = FindOrCreateProperty(name);
    prop->GetVariant() = (bool) value;
}

void wbProperties::SetProperty(const wxString& name, const wxVariant& value)
{
    wbProperty* prop = FindOrCreateProperty(name);
    prop->SetValue(value);
}

wbProperty* wbProperties::GetNth(int i) const
{
    wxASSERT( i < (int) GetCount() );
    if (i < (int) GetCount())
    {
        wxObjectList::compatibility_iterator node = m_list.Item(i);
        return (wbProperty*) node->GetData();
    }
    return NULL;
}

wxArrayString wbProperties::GetPropertyNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbProperty* prop = GetNth(i);
        arr.Add(prop->GetName());
    }

    return arr;
}

/// Combine the styles of all selected properties
/// with this group name.
long wbProperties::CombineStyles(const wxString& groupName, const wxString& WXUNUSED(useVersion))
{
    long styleValue = 0;

    wxObjectList::compatibility_iterator node = m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

        // Assume for now that if we have 2 contradictory styles,
        // we'll filter it out in the appropriate code when checking
        // real version and target version.
        if (prop->GetGroupName() == groupName && prop->GetVariant().GetBool() /* && prop->IsApplicableToVersion(useVersion) */)
        {
            styleValue |= prop->GetStyleValue();
        }

        node = node->GetNext();
    }
    return styleValue;
}

/// Combine the styles of all selected properties
/// with this group name.
wxString wbProperties::CombineStylesString(const wxString& groupName, const wxString& useVersion)
{
    wxString styleList;

    wxObjectList::compatibility_iterator node = m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

        if (prop->GetGroupName() == groupName && prop->GetVariant().GetBool())
        {
            // Hard wire a test for wxDIALOG_MODAL since properties used to lose their min/max version info
            if (prop->IsApplicableToVersion(useVersion) &&
                    !(prop->GetName() == wxT("wxDIALOG_MODAL") && prop->GetMinVersion().IsEmpty() && prop->GetMaxVersion().IsEmpty())
               )
            {
                if (styleList.IsEmpty())
                    styleList = prop->GetName();
                else
                    styleList = styleList + _T("|") + prop->GetName();
            }
        }

        node = node->GetNext();
    }
    wxString customStyles = FindPropertyValueString(wxT("Custom styles"));
    if (groupName == wxT("window-style") && !customStyles.IsEmpty())
    {
        if (!styleList.IsEmpty())
            styleList += wxT("|");
        styleList += customStyles;
    }

    return styleList;
}

// Remove any spurious properties that need garbage
// collecting.
void wbProperties::RemoveHiddenProperties()
{
    wxObjectList::compatibility_iterator node = m_list.GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();

        if (!prop->IsShown())
        {
            m_list.DeleteNode(node);
            delete prop;
        }

        node = next;
    }
}

void wbParseVersion(const wxString& version, long& major, long& minor, long& release)
{
    wxString s = version;
    wxString majorStr = s.BeforeFirst(wxT('.'));
    s = s.AfterFirst(wxT('.'));

    wxString minorStr = s.BeforeFirst(wxT('.'));
    wxString releaseStr = s.AfterFirst(wxT('.'));

    if (majorStr == wxT("x"))
        major = 0;
    else
        major = wxAtoi(majorStr);

    if (minorStr == wxT("x"))
        minor = 0;
    else
        minor = wxAtoi(minorStr);

    if (releaseStr == wxT("x"))
        release = 0;
    else
        release = wxAtoi(releaseStr);
}

// Check that version1 > version2
bool wbVersionGt(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return (major1 > major2 ||
    (major1 == major2 && minor1 > minor2) ||
    (major1 == major2 && minor1 == minor2 && release1 > release2)) ;
}

bool wbVersionGt(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionGt(major1, minor1, release1, major2, minor2, release2);
}

// Check that version1 == version2
bool wbVersionEq(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return (major1 == major2 && minor1 == minor2 && release1 == release2) ;
}

bool wbVersionEq(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionEq(major1, minor1, release1, major2, minor2, release2);
}

// Check that version1 >= version2
bool wbVersionGe(int major1, int minor1, int release1, int major2, int minor2, int release2)
{
    return wbVersionGt(major1, minor1, release1, major2, minor2, release2) ||
           wbVersionEq(major1, minor1, release1, major2, minor2, release2);
}

bool wbVersionGe(const wxString& version1, const wxString& version2)
{
    long major1, minor1, release1, major2, minor2, release2;
    wbParseVersion(version1, major1, minor1, release1);
    wbParseVersion(version2, major2, minor2, release2);

    return wbVersionGe(major1, minor1, release1, major2, minor2, release2);
}

bool wbVersionAny(const wxString& version)
{
    return version.IsEmpty() || version == wxT("<Any>") ;
}
