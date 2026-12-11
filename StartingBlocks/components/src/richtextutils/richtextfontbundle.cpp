/////////////////////////////////////////////////////////////////////////////
// Name:        richtextfontbundle.cpp
// Purpose:     Font bundle, containing font file and style information.
// Author:      Julian Smart
// Modified by:
// Created:     2015-02-20
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/xml/xml.h"
#include "wx/sstream.h"
#include "wx/mstream.h"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/arrimpl.cpp"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "uiutils/messageboxex.h"
#include "variantutils/variantutils.h"

#include "richtextutils/richtextfontbundle.h"

void wxRichTextBinaryData::Clear()
{
    wxDELETEA(m_data);
    m_dataSize = 0;
}

void wxRichTextBinaryData::Copy(const wxRichTextBinaryData& item)
{
    Clear();
    
    m_dataSize = item.m_dataSize;
    
    if (m_dataSize != 0)
    {
        m_data = new unsigned char[m_dataSize];
        unsigned int i;
        for (i = 0; i < m_dataSize; i++)
            m_data[i] = item.m_data[i];
    }
}

bool wxRichTextBinaryData::operator ==(const wxRichTextBinaryData& item) const
{
    return (m_dataSize == item.m_dataSize
            );           
}

void wxRichTextBinaryData::Init()
{
    m_data = NULL;
    m_dataSize = 0;
}

// Allocate and read from stream as a block of memory
unsigned char* wxRichTextBinaryData::ReadData(wxInputStream& stream, size_t size)
{
    unsigned char* block = new unsigned char[size];
    if (!block)
        return NULL;

    stream.Read(block, size);

    return block;
}

bool wxRichTextBinaryData::ReadData(const wxString& filename)
{
    size_t size = 0;

    {
        wxFile file;
        if (!file.Open(filename))
            return false;
        size = (size_t) file.Length();
        file.Close();
    }
    
    wxFileInputStream stream(filename);
    if (!stream.IsOk())
        return false;

    unsigned char* data = ReadData(stream, size);
    if (data)
    {
        wxDELETEA(m_data);
        m_data = data;
        m_dataSize = size;
        
        return true;
    }
    else
        return false;
}

bool wxRichTextBinaryData::WriteData(const wxString& filename) const
{
    wxFileOutputStream outStream(filename);
    if (!outStream.IsOk())
        return false;

    return WriteData(outStream, m_dataSize);
}

bool wxRichTextBinaryData::WriteData(wxOutputStream& stream, size_t size) const
{
    stream.Write((void*) m_data, size);
    return stream.IsOk();
}


// wxRichTextFontBundleItem

WX_DEFINE_OBJARRAY(wxRichTextFontBundleItemArray)
WX_DEFINE_OBJARRAY(wxRichTextFontBundleArray)

wxRichTextFontBundleItem::~wxRichTextFontBundleItem()
{
    Clear();
}

void wxRichTextFontBundleItem::Clear()
{
    m_binaryData.Clear();
}

void wxRichTextFontBundleItem::Copy(const wxRichTextFontBundleItem& item)
{
    Clear();
    
    m_binaryData = item.m_binaryData;
    m_familyName = item.m_familyName;
    m_originalFilename = item.m_originalFilename;
    m_internalFilename = item.m_internalFilename;
    m_style = item.m_style;
    m_weight = item.m_weight;
}

bool wxRichTextFontBundleItem::operator ==(const wxRichTextFontBundleItem& item) const
{
    return (m_familyName == item.m_familyName &&
            m_originalFilename == item.m_originalFilename &&
            m_internalFilename == item.m_internalFilename &&
            m_style == item.m_style &&
            m_weight == item.m_weight &&
            m_binaryData == item.m_binaryData
            );           
}

void wxRichTextFontBundleItem::Init()
{
    m_style = wxT("(unspecified)");
    m_weight = wxT("(unspecified)");
}

bool wxRichTextFontBundleItem::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name(variant.GetName());
        if (name == wxT("family-name"))
            m_familyName = variant.GetString();
        else if (name == wxT("original-filename"))
            m_originalFilename = variant.GetString();
        else if (name == wxT("internal-filename"))
            m_internalFilename = variant.GetString();
        else if (name == wxT("style"))
            m_style = variant.GetString();
        else if (name == wxT("weight"))
            m_weight = variant.GetString();
        else if (name == wxT("data-size"))
            m_binaryData.m_dataSize = variant.GetLong();
        else if (name == wxT("data"))
        {
            m_binaryData.ReadData(stream, m_binaryData.m_dataSize);
        }

        variant.MakeNull();
    }
    return true;
}

bool wxRichTextFontBundleItem::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_familyName, wxT("family-name"));
    helper.Write(m_originalFilename, wxT("original-filename"));
    helper.Write(m_internalFilename, wxT("internal-filename"));
    helper.Write(m_style, wxT("style"));
    helper.Write(m_weight, wxT("weight"));
    helper.Write((long) m_binaryData.m_dataSize, wxT("data-size"));
    if (m_binaryData.m_dataSize > 0)
    {
        helper.Write(wxString(), wxT("data"));
        m_binaryData.WriteData(stream, m_binaryData.m_dataSize);
    }
    helper.WriteEnd();
    return true;
}

bool wxRichTextFontBundleItem::GuessFontAttributes()
{
    if (m_originalFilename.IsEmpty())
        return false;

    m_style = wxT("normal");
    m_weight = wxT("normal");

    wxString familyName = wxFileNameFromPath(m_originalFilename);
    familyName = wxFileName::StripExtension(familyName);

    wxArrayString fileStyleNames, fontStyleNames;
    fileStyleNames.Add(wxT("Oblique")); fontStyleNames.Add(wxT("oblique"));
    fileStyleNames.Add(wxT("Italic")); fontStyleNames.Add(wxT("italic"));
    fileStyleNames.Add(wxT("Normal")); fontStyleNames.Add(wxT("normal"));
    fileStyleNames.Add(wxT("Regular")); fontStyleNames.Add(wxT("normal"));

    wxArrayString fileWeightNames, fontWeightNames;
    fileWeightNames.Add(wxT("ExtraBold")); fontWeightNames.Add(wxT("bolder"));
    fileWeightNames.Add(wxT("Bolder")); fontWeightNames.Add(wxT("bolder"));
    fileWeightNames.Add(wxT("Bold")); fontWeightNames.Add(wxT("bold"));
    fileWeightNames.Add(wxT("ExtraLight")); fontWeightNames.Add(wxT("lighter"));
    fileWeightNames.Add(wxT("Lighter")); fontWeightNames.Add(wxT("lighter"));
    fileWeightNames.Add(wxT("Light")); fontWeightNames.Add(wxT("light"));

    size_t i;
    for (i = 0; i < fileStyleNames.GetCount(); i++)
    {
        wxString name = fileStyleNames[i];
        if (familyName.Find(name) != wxNOT_FOUND)
        {
            familyName.Replace(name, wxEmptyString);
            m_style = fontStyleNames[i];
            break;
        }
        else if (familyName.Find(name.Lower()) != wxNOT_FOUND)
        {
            familyName.Replace(name.Lower(), wxEmptyString);
            m_style = fontStyleNames[i];
            break;
        }
    }

    for (i = 0; i < fileWeightNames.GetCount(); i++)
    {
        wxString name = fileWeightNames[i];
        if (familyName.Find(name) != wxNOT_FOUND)
        {
            familyName.Replace(name, wxEmptyString);
            m_weight = fontWeightNames[i];
            break;
        }
        else if (familyName.Find(name.Lower()) != wxNOT_FOUND)
        {
            familyName.Replace(name.Lower(), wxEmptyString);
            m_weight = fontWeightNames[i];
            break;
        }
    }

    if (familyName.Find(wxT('-')) != wxNOT_FOUND)
        familyName = familyName.BeforeFirst(wxT('-'));
    if (familyName.Find(wxT('_')) != wxNOT_FOUND)
        familyName = familyName.BeforeFirst(wxT('_'));

    m_familyName = familyName;

    return true;
}

// wxRichTextFontBundle

void wxRichTextFontBundle::Copy(const wxRichTextFontBundle& bundle)
{
    m_items = bundle.m_items;
    m_familyName = bundle.m_familyName;
    m_defaultFontSubstitutions = bundle.m_defaultFontSubstitutions;
    m_mediaType = bundle.m_mediaType;
    m_description = bundle.m_description;
}

void wxRichTextFontBundle::Init()
{
}

void wxRichTextFontBundle::Clear()
{
    m_items.Clear();
    m_familyName = wxEmptyString;
    m_defaultFontSubstitutions = wxEmptyString;
    m_mediaType = wxEmptyString;
    m_description = wxEmptyString;
}

bool wxRichTextFontBundle::operator ==(const wxRichTextFontBundle& bundle) const
{
    if (m_familyName != bundle.m_familyName)
        return false;
    if (m_defaultFontSubstitutions != bundle.m_defaultFontSubstitutions)
        return false;
    if (m_mediaType != bundle.m_mediaType)
        return false;
    if (m_description != bundle.m_description)
        return false;

    if (m_items.GetCount() != bundle.m_items.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == bundle.m_items[i]))
            return false;
    }

    return true;
}

bool wxRichTextFontBundle::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_items.Clear();

    wxDataStreamHelper helper(stream, dataStream);

    int fontCount = 0;
    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name(variant.GetName());
        if (name == wxT("family-name"))
            m_familyName = variant.GetString();
        else if (name == wxT("font-count"))
            fontCount = variant.GetInteger();
        else if (name == wxT("font-substitutions"))
            m_defaultFontSubstitutions = variant.GetString();
        else if (name == wxT("media-type"))
            m_mediaType = variant.GetString();
        else if (name == wxT("description"))
            m_description = variant.GetString();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < fontCount; i++)
    {
        m_items.Add(wxRichTextFontBundleItem());
        wxRichTextFontBundleItem& item = m_items[m_items.GetCount()-1];

        item.Read(stream, dataStream);
    }
    return true;
}

bool wxRichTextFontBundle::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_familyName, wxT("family-name"));
    helper.Write((int) GetItems().GetCount(), wxT("font-count"));
    helper.Write(m_defaultFontSubstitutions, wxT("font-substitutions"));
    helper.Write(m_mediaType, wxT("media-type"));
    helper.Write(m_description, wxT("description"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetItems().GetCount(); i++)
    {
        GetItems()[i].Write(stream, dataStream);
    }

    return true;
}
