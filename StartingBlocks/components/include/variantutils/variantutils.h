/////////////////////////////////////////////////////////////////////////////
// Name:        variantutils.h
// Purpose:     General-purpose wxVariant utilities
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _VARIANTUTILS_H_
#define _VARIANTUTILS_H_

class wxInputStream;
class wxOutputStream;
class wxDataInputStream;
class wxDataOutputStream;

#include "wx/variant.h"
#include "fileutils/fileutils.h"

/*!
 * A neater way of reading and writing attributes
 */

class wxDataStreamHelper
{
public:
    wxDataStreamHelper(wxOutputStream& stream, wxDataOutputStream& dataStream)
    {
        Init();

        m_outputStream = & stream;
        m_dataOutputStream = & dataStream;
    }
    wxDataStreamHelper(wxInputStream& stream, wxDataInputStream& dataStream)
    {
        Init();

        m_inputStream = & stream;
        m_dataInputStream = & dataStream;
    }

    bool Read(wxVariant& variant);

    bool Write(const wxVariant& value);
    bool Write(const wxString& value, const wxString& name);
    bool WriteIfNotEmpty(const wxString& value, const wxString& name);
    bool Write(double value, const wxString& name);
    bool Write(long value, const wxString& name);
    bool Write(int value, const wxString& name);
    bool Write(bool value, const wxString& name);
    bool WriteEnd();

    void Init();

    wxOutputStream*     m_outputStream;
    wxDataOutputStream* m_dataOutputStream;

    wxInputStream*      m_inputStream;
    wxDataInputStream*  m_dataInputStream;
};

// Types for document I/O
#define stTYPE_UNKNOWN  0
#define stTYPE_LONG     1
#define stTYPE_DOUBLE   2
#define stTYPE_STRING   3
#define stTYPE_BOOL     4

// Read an attribute name/value pair
// Returns FALSE if the attribute name "END" was encountered
bool stReadAttributeValue(wxVariant& variant, wxDataInputStreamEx& dataStream, bool fileIsUnicode = false);

// Writes an attribute name/value pair
bool stWriteAttributeValue(const wxVariant& variant, wxDataOutputStream& dataStream);
bool stWriteAttributeValue(const wxString& value, const wxString& name, wxDataOutputStream& dataStream);
bool stWriteAttributeValue(long value, const wxString& name, wxDataOutputStream& dataStream);
bool stWriteAttributeValue(int value, const wxString& name, wxDataOutputStream& dataStream);
bool stWriteAttributeValue(double value, const wxString& name, wxDataOutputStream& dataStream);
bool stWriteAttributeValue(bool value, const wxString& name, wxDataOutputStream& dataStream);

// Write end of attributes marker
bool stWriteAttributeEnd(wxDataOutputStream& dataStream);

// New attribute reading code, using wxVariantHandlers
bool wxReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode = false);

// Writes an attribute name/value pair
bool wxWriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool wxWriteAttributeValue(const wxString& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool wxWriteAttributeValue(long value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool wxWriteAttributeValue(int value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool wxWriteAttributeValue(double value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool wxWriteAttributeValue(bool value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);

// Write end of attributes marker
bool wxWriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream);

WX_DECLARE_OBJARRAY(wxVariant, wxVariantArray);

/*!
    @class wxVariantProperties
    A very simple property class using wxVariants.
*/

class wxVariantProperties: public wxObject
{
DECLARE_DYNAMIC_CLASS(wxVariantProperties)
public:
    wxVariantProperties() {}
    wxVariantProperties(const wxVariantProperties& props) { Copy(props); }

    void operator=(const wxVariantProperties& props) { Copy(props); }
    bool operator==(const wxVariantProperties& props) const;
    void Copy(const wxVariantProperties& props) { m_properties = props.m_properties; }
    const wxVariant& operator[](size_t idx) const { return m_properties[idx]; }
    wxVariant& operator[](size_t idx) { return m_properties[idx]; }
    void Clear() { m_properties.Clear(); }

    const wxVariantArray& GetProperties() const { return m_properties; }
    wxVariantArray& GetProperties() { return m_properties; }
    void SetProperties(const wxVariantArray& props) { m_properties = props; }

    wxArrayString GetPropertyNames() const;

    size_t GetCount() const { return m_properties.GetCount(); }

    int HasProperty(const wxString& name) const { return Find(name) != -1; }

    int Find(const wxString& name) const;
    const wxVariant& GetProperty(const wxString& name) const;
    wxVariant* FindOrCreateProperty(const wxString& name);

    wxString GetPropertyString(const wxString& name) const;
    long GetPropertyLong(const wxString& name) const;
    bool GetPropertyBool(const wxString& name) const;
    double GetPropertyDouble(const wxString& name) const;

    void SetProperty(const wxVariant& variant);
    void SetProperty(const wxString& name, const wxVariant& variant);
    void SetProperty(const wxString& name, const wxString& value);
    void SetProperty(const wxString& name, long value);
    void SetProperty(const wxString& name, double value);
    void SetProperty(const wxString& name, bool value);

protected:
    wxVariantArray  m_properties;
};


#endif
 // _VARIANTUTILS_H_

