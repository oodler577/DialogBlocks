/////////////////////////////////////////////////////////////////////////////
// Name:        richtextfontbundle.h
// Purpose:     Font bundle, containing font file and style information.
// Author:      Julian Smart
// Modified by:
// Created:     2015-02-20
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTFONTBUNDLE_H_
#define _WX_RICHTEXTFONTBUNDLE_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"

/*!
  @class wxRichTextBinaryData

  Handles binary data and a data size.
 */

class wxRichTextBinaryData
{
public:
    wxRichTextBinaryData() { Init(); }
    virtual ~wxRichTextBinaryData() { Clear(); }
    wxRichTextBinaryData(const wxRichTextBinaryData& item) { Init(); Copy(item); }

    void Copy(const wxRichTextBinaryData& item);
    void Init();
    void Clear();
    bool operator ==(const wxRichTextBinaryData& item) const;
    
    bool ReadData(const wxString& filename);
    bool WriteData(const wxString& filename) const;

    // Allocate and read from stream as a block of memory
    unsigned char* ReadData(wxInputStream& stream, size_t size);
    bool WriteData(wxOutputStream& stream, size_t size) const;
    
    unsigned char* GetData() const { return m_data; }
    void SetData(unsigned char* data) { m_data = data; }

    size_t GetDataSize() const { return m_dataSize; }
    void SetDataSize(size_t sz) { m_dataSize = sz; }

public:
    unsigned char*  m_data;
    size_t          m_dataSize;
};

/*!
  @class wxRichTextFontBundleItem

  Provides information about a font.
 */

class wxRichTextFontBundleItem
{
public:
    wxRichTextFontBundleItem() { Init(); }
    virtual ~wxRichTextFontBundleItem();
    wxRichTextFontBundleItem(const wxRichTextFontBundleItem& item) { Init(); Copy(item); }

    virtual wxRichTextFontBundleItem* Clone() const { return new wxRichTextFontBundleItem(*this); }

    void operator =(const wxRichTextFontBundleItem& item) { Init(); Copy(item); }
    bool operator ==(const wxRichTextFontBundleItem& item) const;

    void Copy(const wxRichTextFontBundleItem& item);

    void Init();
    
    void Clear();
    
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    bool GuessFontAttributes();

    const wxString& GetFamilyName() const { return m_familyName; }
    void SetFamilyName(const wxString& name) { m_familyName = name; }

    const wxString& GetOriginalFilename() const { return m_originalFilename; }
    void SetOriginalFilename(const wxString& name) { m_originalFilename = name; }

    const wxString& GetInternalFilename() const { return m_internalFilename; }
    void SetInternalFilename(const wxString& name) { m_internalFilename = name; }

    const wxString& GetStyle() const { return m_style; }
    void SetStyle(const wxString& style) { m_style = style; }

    const wxString& GetWeight() const { return m_weight; }
    void SetWeight(const wxString& weight) { m_weight = weight; }

    const wxRichTextBinaryData& GetBinaryData() const { return m_binaryData; }
    wxRichTextBinaryData& GetBinaryData() { return m_binaryData; }
    void SetBinaryData(const wxRichTextBinaryData& data) { m_binaryData = data; }

public:
    wxString        m_familyName;
    wxString        m_originalFilename;
    wxString        m_internalFilename;
    wxString        m_style;
    wxString        m_weight;
    
    wxRichTextBinaryData    m_binaryData;
};

WX_DECLARE_OBJARRAY(wxRichTextFontBundleItem, wxRichTextFontBundleItemArray);

/*!
  @class wxRichTextFontBundle

  Provides information about a bundle of related fonts.
 */

class wxRichTextFontBundle
{
public:
    wxRichTextFontBundle() { Init(); }
    virtual ~wxRichTextFontBundle() {}
    wxRichTextFontBundle(const wxRichTextFontBundle& bundle) { Copy(bundle); }

    virtual wxRichTextFontBundle* Clone() const { return new wxRichTextFontBundle(*this); }

    void operator =(const wxRichTextFontBundle& bundle) { Copy(bundle); }
    bool operator ==(const wxRichTextFontBundle& bundle) const;

    void Copy(const wxRichTextFontBundle& bundle);

    void Init();

    void Clear();

    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    wxRichTextFontBundleItemArray& GetItems() { return m_items; }
    const wxRichTextFontBundleItemArray& GetItems() const { return m_items; }

    const wxString& GetFamilyName() const { return m_familyName; }
    void SetFamilyName(const wxString& name) { m_familyName = name; }

    const wxString& GetDefaultFontSubstitutions() const { return m_defaultFontSubstitutions; }
    void SetDefaultFontSubstitutions(const wxString& sub) { m_defaultFontSubstitutions = sub; }

    const wxString& GetMediaType() const { return m_mediaType; }
    void SetMediaType(const wxString& mediaType) { m_mediaType = mediaType; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

public:
    wxString    m_familyName;
    wxString    m_defaultFontSubstitutions;
    wxString    m_mediaType;
    wxString    m_description;
    
    wxRichTextFontBundleItemArray    m_items;
};

WX_DECLARE_OBJARRAY(wxRichTextFontBundle, wxRichTextFontBundleArray);

#endif
    // _WX_RICHTEXTFONTBUNDLE_H_
