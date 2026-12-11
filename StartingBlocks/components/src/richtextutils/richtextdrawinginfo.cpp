/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawinginfo.cp
// Purpose:     Drawing object information implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtextdrawinginfo.h"
#include "richtextutils/richtextutils.h"

IMPLEMENT_CLASS(wxRichTextDrawingInfo, wxRichTextImageFieldInfo)

wxRichTextDrawingInfo::wxRichTextDrawingInfo(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField)
{
    CopyFrom(obj, imageField);
}

void wxRichTextDrawingInfo::CopyFrom(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField)
{
    m_altText = obj.GetProperty(wxT("Alt"));
    m_title = obj.GetProperty(wxT("Title"));
    m_url = obj.GetProperty(wxT("URL"));
    m_name = obj.GetProperty(wxT("Name"));
    //m_id = obj.GetProperty(wxT("Id"));
    //m_class = obj.GetProperty(wxT("Class"));
    m_tag = obj.GetProperty(wxT("Tag"));
    m_preserveOriginalFormat = (obj.GetProperty(wxT("PreserveOriginalFormat")) == wxT("true"));
    m_showImage = (obj.GetProperty(wxT("ShowImage")) == wxT("true"));
    m_svgResource = obj.GetProperty(wxT("SVGResource"));
    m_svgMode = wxAtoi(obj.GetProperty(wxT("SVGMode")));
    m_mathMLResource = obj.GetProperty(wxT("MathMLResource"));
    m_attr = RichTextUtilities::HexStringToAttributes(obj.GetProperty(wxT("Attributes")));

    m_bitmapTimeStamp = obj.GetProperty(wxT("BitmapTime"));
    m_svgTimeStamp = obj.GetProperty(wxT("SVGTime"));
    m_mathMLTimeStamp = obj.GetProperty(wxT("MathMLTime"));

    if (imageField)
    {
        m_imageBlock = imageField->GetImageBlock();
        m_properties = imageField->GetProperties();

        if (imageField->HasXMLType(wxT("svg")))
            m_svgContent = imageField->GetXML(wxT("svg"));
        if (imageField->HasXMLType(wxT("mathml")))
            m_mathMLContent = imageField->GetXML(wxT("mathml"));
    }
}

void wxRichTextDrawingInfo::CopyFrom(wxRichTextImageField* imageField)
{
    wxRichTextSpecialObject obj(imageField);
    CopyFrom(obj, imageField);
}

void wxRichTextDrawingInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("Alt"), m_altText);
    obj.SetProperty(wxT("Title"), m_title);
    obj.SetProperty(wxT("URL"), m_url);
    //obj.SetProperty(wxT("Id"), m_id);
    //obj.SetProperty(wxT("Class"), m_class);
    obj.SetProperty(wxT("Tag"), m_tag);
    obj.SetProperty(wxT("PreserveOriginalFormat"), m_preserveOriginalFormat ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("ShowImage"), m_showImage ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("Name"), m_name);
    obj.SetProperty(wxT("SVGResource"), m_svgResource);
    obj.SetProperty(wxT("MathMLResource"), m_mathMLResource);
    obj.SetProperty(wxT("Attributes"), RichTextUtilities::AttributesToHexString(m_attr));
    obj.SetProperty(wxT("SVGMode"), wxString::Format(wxT("%d"), m_svgMode));

    obj.SetProperty(wxT("BitmapTime"), m_bitmapTimeStamp);
    obj.SetProperty(wxT("SVGTime"), m_svgTimeStamp);
    obj.SetProperty(wxT("MathMLTime"), m_mathMLTimeStamp);
}

void wxRichTextDrawingInfo::CopyTo(wxRichTextImageInfo& imageInfo) const
{
    imageInfo.m_name = m_name;
    imageInfo.m_url = m_url;
    //imageInfo.m_id = m_id;
    //imageInfo.m_class = m_class;
    imageInfo.m_id = GetProperties().GetPropertyString(wxT("Id"));
    imageInfo.m_class = GetProperties().GetPropertyString(wxT("Class"));
    imageInfo.m_altText = m_altText;
    imageInfo.m_title = m_title;
    imageInfo.m_preserveOriginalFormat = m_preserveOriginalFormat;
}

// Copy info to the field object
void wxRichTextDrawingInfo::CopyTo(wxRichTextField* field) const
{
    field->GetProperties().MergeProperties(GetProperties());

    wxRichTextSpecialObject obj(field, wxT("drawing-object"));
    CopyTo(obj);
    obj.Apply(field);

    wxRichTextImageField* imageField = wxDynamicCast(field, wxRichTextImageField);
    if (imageField)
    {
        imageField->GetImageBlock() = GetImageBlock();
        imageField->ResetImageCache();
        imageField->SetXML(m_svgContent, wxT("svg"));
        imageField->SetXML(m_mathMLContent, wxT("mathml"));
    }
}

void wxRichTextDrawingInfo::Copy(const wxRichTextDrawingInfo& info)
{
    m_altText = info.m_altText;
    m_title = info.m_title;
    m_url = info.m_url;
    //m_id = info.m_id;
    //m_class = info.m_class;
    m_tag = info.m_tag;

    m_name = info.m_name;
    m_svgContent = info.m_svgContent;
    m_svgResource = info.m_svgResource;
    m_mathMLContent = info.m_mathMLContent;
    m_mathMLResource = info.m_mathMLResource;

    m_attr = info.m_attr;
    m_properties = info.m_properties;

    m_preserveOriginalFormat = info.m_preserveOriginalFormat;
    m_showImage = info.m_showImage;
    m_svgMode = info.m_svgMode;

    m_imageBlock = info.m_imageBlock;

    m_bitmapTimeStamp = info.m_bitmapTimeStamp;
    m_svgTimeStamp = info.m_svgTimeStamp;
    m_mathMLTimeStamp = info.m_mathMLTimeStamp;
}

bool wxRichTextDrawingInfo::Eq(const wxRichTextDrawingInfo& info) const
{
    return (
    m_altText == info.m_altText &&
    m_title == info.m_title &&
    m_url == info.m_url &&

    m_name == info.m_name &&
    m_svgContent == info.m_svgContent &&
    m_svgResource == info.m_svgResource &&
    m_mathMLContent == info.m_mathMLContent &&
    m_mathMLResource == info.m_mathMLResource &&
    //m_id == info.m_id &&
    //m_class == info.m_class &&
    m_tag == info.m_tag &&
    m_attr == info.m_attr &&

    m_properties == info.m_properties &&

    m_showImage == info.m_showImage &&
    m_preserveOriginalFormat == info.m_preserveOriginalFormat &&

    m_svgMode == info.m_svgMode &&

    m_bitmapTimeStamp == info.m_bitmapTimeStamp &&
    m_svgTimeStamp == info.m_svgTimeStamp &&
    m_mathMLTimeStamp == info.m_mathMLTimeStamp &&

    RichTextUtilities::ImageBlockIsEq(m_imageBlock, info.m_imageBlock)

    );
}

void wxRichTextDrawingInfo::Init()
{
    m_svgContent = wxEmptyString;
    m_mathMLContent = wxEmptyString;
    //m_id = wxEmptyString;
    //m_class = wxEmptyString;

    m_preserveOriginalFormat = false;
    m_showImage = false;

    m_svgMode = CodeMode_Default;

    m_bitmapTimeStamp = wxEmptyString;
    m_svgTimeStamp = wxEmptyString;
    m_mathMLTimeStamp = wxEmptyString;
}

#endif
    // wxHAVE_RICHTEXT2
