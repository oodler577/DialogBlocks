/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawinginfo.h
// Purpose:     Drawing object information implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTDRAWINGINFO_H_
#define _WX_RICHTEXTDRAWINGINFO_H_

/*!
 * Includes
 */

#include "richtextutils/richtextimagefield.h"

/*
    @class wxRichTextDrawingInfo

    Stores image info for passing to the drawing object properties dialog.
  
*/

class wxRichTextDrawingInfo: public wxRichTextImageFieldInfo
{
DECLARE_CLASS(wxRichTextDrawingInfo)

public: 
    enum { CodeMode_Default = 0, CodeMode_Inline = 1, CodeMode_Image = 2, CodeMode_Object = 3, CodeMode_Embed = 4 };

    wxRichTextDrawingInfo() { Init(); }

    wxRichTextDrawingInfo(const wxRichTextDrawingInfo& info) { Copy(info); }
    wxRichTextDrawingInfo(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField = NULL);
    wxRichTextDrawingInfo(wxRichTextImageField* imageField) { CopyFrom(imageField); }

    void operator =(const wxRichTextDrawingInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextDrawingInfo& info) const { return Eq(info); }

    bool Eq(const wxRichTextDrawingInfo& info) const;
    void Copy(const wxRichTextDrawingInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyTo(wxRichTextImageInfo& imageInfo) const;
    void CopyFrom(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField = NULL);
    void CopyFrom(wxRichTextImageField* imageField);

    // Copy info to the field object
    void CopyTo(wxRichTextField* field) const;

    void Init();

    const wxString& GetAltText() const { return m_altText; }
    void SetAltText(const wxString& text) { m_altText = text; }

    const wxString& GetTitle() const { return m_title; }
    void SetTitle(const wxString& text) { m_title = text; }

    const wxString& GetURL() const { return m_url; }
    void SetURL(const wxString& url) { m_url = url; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

#if 0
    const wxString& GetClass() const { return m_class; }
    void SetClass(const wxString& c) { m_class = c; }

    /// Names can be repeated in order to share images, but ids must be unique.
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }
#endif

    /// Should the image be used to render the object in the editor?
    bool GetShowImage() const { return m_showImage; }
    void SetShowImage(bool b) { m_showImage = b; }

    /// For the user to identify the type of drawing, e.g. math, chart, drawing, ...
    const wxString& GetTag() const { return m_tag; }
    void SetTag(const wxString& tag) { m_tag = tag; }

    /// SVG content. Note that in the info object, this is the actual content.
    /// In the object properties, it is encoded in hex.
    const wxString& GetSVGContent() const { return m_svgContent; }
    void SetSVGContent(const wxString& svg) { m_svgContent = svg; }

    const wxString& GetSVGResource() const { return m_svgResource; }
    void SetSVGResource(const wxString& svg) { m_svgResource = svg; }

    /// SVG code generation mode
    int GetSVGMode() const { return m_svgMode; }
    void SetSVGMode(int mode) { m_svgMode = mode; }

    /// MathML content Note that in the info object, this is the actual content.
    /// In the object properties, it is encoded in hex.
    const wxString& GetMathMLContent() const { return m_mathMLContent; }
    void SetMathMLContent(const wxString& math) { m_mathMLContent = math; }

    const wxString& GetMathMLResource() const { return m_mathMLResource; }
    void SetMathMLResource(const wxString& mathML) { m_mathMLResource = mathML; }

    /// Not copied to special object or field attributes; but used
    /// when editing the properties or applying back to the field
    const wxRichTextImageBlock& GetImageBlock() const { return m_imageBlock; }
    wxRichTextImageBlock& GetImageBlock() { return m_imageBlock; }
    void SetImageBlock(const wxRichTextImageBlock& block) { m_imageBlock = block; }

    const wxString& GetBitmapTimeStamp() const { return m_bitmapTimeStamp; }
    void SetBitmapTimeStamp(const wxString& t) { m_bitmapTimeStamp = t; }

    const wxString& GetSVGTimeStamp() const { return m_svgTimeStamp; }
    void SetSVGTimeStamp(const wxString& t) { m_svgTimeStamp = t; }

    const wxString& GetMathMLTimeStamp() const { return m_mathMLTimeStamp; }
    void SetMathMLTimeStamp(const wxString& t) { m_mathMLTimeStamp = t; }

    wxString        m_altText;
    wxString        m_title;
    wxString        m_url;

    wxString        m_name;
    //wxString        m_class;
    //wxString        m_id;

    wxString        m_svgContent;
    wxString        m_svgResource;
    wxString        m_mathMLContent;
    wxString        m_mathMLResource;
    wxString        m_tag; // e.g. math, drawing, bitmap

    wxString        m_bitmapTimeStamp;
    wxString        m_svgTimeStamp;
    wxString        m_mathMLTimeStamp;

    // Code generation mode
    int             m_svgMode;

    bool            m_preserveOriginalFormat;

    // Not copied to special object or field attributes; but used
    // when editing the properties or applying back to the field
    wxRichTextImageBlock    m_imageBlock;
};

#endif
    // _WX_RICHTEXTDRAWINGINFO_H_
