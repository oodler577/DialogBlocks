/////////////////////////////////////////////////////////////////////////////
// Name:        variantutils.cpp
// Purpose:     General-purpose wxVariant utilities
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/datstrm.h"

#include "variantutils/varianthandlers.h"
#include "variantutils/variantutils.h"

/*!
 * A neater way of reading and writing attributes
 */

void wxDataStreamHelper::Init()
{
    m_outputStream = NULL;
    m_outputStream = NULL;
    
    m_inputStream = NULL;
    m_dataInputStream = NULL;
}


bool wxDataStreamHelper::Read(wxVariant& variant)
{
    wxASSERT(m_inputStream != NULL);
    wxASSERT(m_dataInputStream != NULL);
    if (!m_inputStream || !m_dataInputStream)
        return false;

    if (wxReadVariant(variant, *m_inputStream, *m_dataInputStream))
    {
#ifdef __WXDEBUG__
        wxString value = variant.GetString();
#endif
        if (variant.GetName() == wxT("*END*") && variant.GetType() == wxT("string") && variant.GetString() == wxT("*END*"))
            return false;
        else
            return true;
    }
    else
        return false;
}

bool wxDataStreamHelper::Write(const wxVariant& value)
{
    wxASSERT(m_outputStream != NULL);
    wxASSERT(m_dataOutputStream != NULL);
    if (!m_outputStream || !m_dataOutputStream)
        return false;

    return wxWriteVariant(value, *m_outputStream, *m_dataOutputStream);
}

bool wxDataStreamHelper::Write(const wxString& value, const wxString& name)
{
    return Write(wxVariant(value, name));
}

bool wxDataStreamHelper::WriteIfNotEmpty(const wxString& value, const wxString& name)
{
    if (!value.IsEmpty())
    {
        return Write(wxVariant(value, name));
    }
    return true;
}

bool wxDataStreamHelper::Write(double value, const wxString& name)
{
    return Write(wxVariant(value, name));
}

bool wxDataStreamHelper::Write(long value, const wxString& name)
{
    return Write(wxVariant(value, name));
}

bool wxDataStreamHelper::Write(int value, const wxString& name)
{
    return Write(wxVariant(value, name));
}

bool wxDataStreamHelper::Write(bool value, const wxString& name)
{
    return Write(wxVariant(value, name));
}

bool wxDataStreamHelper::WriteEnd()
{
    static wxVariant s_varEnd(wxT("*END*"), wxT("*END*"));
    return Write(s_varEnd);
}

// Older utilities, for compatibility

// Read an attribute name/value pair
// Returns false if the attribute name "END" was encountered
bool stReadAttributeValue(wxVariant& variant, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    // Attributes are stored as attribute name, attribute type, attribute value
    // wxVariant values are "string", "bool", "stringlist", "list", "double", "long"

    wxString name;
    int type = stTYPE_UNKNOWN;

    dataStream >> name;
    dataStream >> type;

    switch (type)
    {
        case stTYPE_STRING:
        {
            wxString value = dataStream.ReadStringEx(fileIsUnicode);
            // dataStream >> value;
            variant = wxVariant(value, name);
            break;
        }
        case stTYPE_LONG:
        {
            int value;
            dataStream >> value;
            variant = wxVariant((long) value, name);
            break;
        }
        case stTYPE_BOOL:
        {
            int value;
            dataStream >> value;
            variant = wxVariant((bool) (value != 0), name);
            break;
        }
        case stTYPE_DOUBLE:
        {
            double value;
            dataStream >> value;
            variant = wxVariant(value, name);
            break;
        }
        default:
        {
            wxASSERT_MSG(false, _("Unknown type when reading attribute/value"));
            return false;
            break;
        }
    }
    if (name == wxT("END"))
        return false;
    else
        return true;
}

// Writes an attribute name/value pair
bool stWriteAttributeValue(const wxVariant& variant, wxDataOutputStream& dataStream)
{
    int type = stTYPE_UNKNOWN;
    wxString strType(variant.GetType());
    if (strType == wxT("string"))
    {
        type = stTYPE_STRING;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << variant.GetString();
    }
    else if (strType == wxT("long"))
    {
        type = stTYPE_LONG;
        dataStream << variant.GetName();
        dataStream << type;
#if 0 // def __WXMSW__
        dataStream << (long) variant.GetLong();
#else
        // TODO: see if it's ok to have this under MSW (i.e.
        // is compatible with old files)
        dataStream << (int) variant.GetLong();
#endif
    }
    else if (strType == wxT("bool"))
    {
        type = stTYPE_BOOL;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << (int) variant.GetBool();
    }
    else if (strType == wxT("double"))
    {
        type = stTYPE_DOUBLE;
        dataStream << variant.GetName();
        dataStream << type;
        dataStream << (double) variant.GetReal();
    }
    else
    {
        wxASSERT_MSG(false, _("Unrecognised type"));
        return false;
    }
    return true;
}

bool stWriteAttributeValue(const wxString& value, const wxString& name, wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant(value, name), dataStream);
}

bool stWriteAttributeValue(long value, const wxString& name, wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant(value, name), dataStream);
}

bool stWriteAttributeValue(int value, const wxString& name, wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant((long) value, name), dataStream);
}

bool stWriteAttributeValue(double value, const wxString& name, wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant(value, name), dataStream);
}

bool stWriteAttributeValue(bool value, const wxString& name, wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant(value, name), dataStream);
}

// Write end of attributes marker
bool stWriteAttributeEnd(wxDataOutputStream& dataStream)
{
    return stWriteAttributeValue(wxVariant(wxT("END"), wxT("END")), dataStream);
}

// New attribute reading code, using wxVariantHandlers
bool wxReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool WXUNUSED(fileIsUnicode))
{
    if (wxReadVariant(variant, stream, dataStream))
    {
        if (variant.GetName() == wxT("*END*") && variant.GetType() == wxT("string") && variant.GetString() == wxT("*END*"))
            return false;
        else
            return true;
    }
    else
        return false;
}

// Writes an attribute name/value pair
bool wxWriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteVariant(variant, stream, dataStream);
}

bool wxWriteAttributeValue(const wxString& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(wxVariant(value, name), stream, dataStream);
}

bool wxWriteAttributeValue(long value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(wxVariant(value, name), stream, dataStream);
}

bool wxWriteAttributeValue(int value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(wxVariant(value, name), stream, dataStream);
}

bool wxWriteAttributeValue(double value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(wxVariant(value, name), stream, dataStream);
}

bool wxWriteAttributeValue(bool value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return wxWriteAttributeValue(wxVariant(value, name), stream, dataStream);
}

// Write end of attributes marker
bool wxWriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    static wxVariant s_varEnd(wxT("*END*"), wxT("*END*"));
    return wxWriteAttributeValue(s_varEnd, stream, dataStream);
}


WX_DEFINE_OBJARRAY(wxVariantArray);

IMPLEMENT_DYNAMIC_CLASS(wxVariantProperties, wxObject)

bool wxVariantProperties::operator==(const wxVariantProperties& props) const
{
    if (m_properties.GetCount() != props.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        const wxVariant& var1 = m_properties[i];
        int idx = props.Find(var1.GetName());
        if (idx == -1)
            return false;
        const wxVariant& var2 = props.m_properties[idx];
        if (!(var1 == var2))
            return false;
    }

    return true;
}

wxArrayString wxVariantProperties::GetPropertyNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        arr.Add(m_properties[i].GetName());
    }
    return arr;
}

int wxVariantProperties::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        if (m_properties[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

wxVariant* wxVariantProperties::FindOrCreateProperty(const wxString& name)
{
    int idx = Find(name);
    if (idx == wxNOT_FOUND)
        SetProperty(name, wxString());
    idx = Find(name);
    if (idx != wxNOT_FOUND)
    {
        return & (*this)[idx];
    }
    else
        return NULL;
}

const wxVariant& wxVariantProperties::GetProperty(const wxString& name) const
{
    static const wxVariant nullVariant;
    int idx = Find(name);
    if (idx != -1)
        return m_properties[idx];
    else
        return nullVariant;
}

wxString wxVariantProperties::GetPropertyString(const wxString& name) const
{
    return GetProperty(name).GetString();
}

long wxVariantProperties::GetPropertyLong(const wxString& name) const
{
    return GetProperty(name).GetLong();
}

bool wxVariantProperties::GetPropertyBool(const wxString& name) const
{
    return GetProperty(name).GetBool();
}

double wxVariantProperties::GetPropertyDouble(const wxString& name) const
{
    return GetProperty(name).GetDouble();
}

void wxVariantProperties::SetProperty(const wxVariant& variant)
{
    wxASSERT(!variant.GetName().IsEmpty());

    int idx = Find(variant.GetName());

    if (idx == -1)
        m_properties.Add(variant);
    else
        m_properties[idx] = variant;
}

void wxVariantProperties::SetProperty(const wxString& name, const wxVariant& variant)
{
    int idx = Find(name);
    wxVariant var(variant);
    var.SetName(name);

    if (idx == -1)
        m_properties.Add(var);
    else
        m_properties[idx] = var;
}

void wxVariantProperties::SetProperty(const wxString& name, const wxString& value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxVariantProperties::SetProperty(const wxString& name, long value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxVariantProperties::SetProperty(const wxString& name, double value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxVariantProperties::SetProperty(const wxString& name, bool value)
{
    SetProperty(name, wxVariant(value, name));
}
