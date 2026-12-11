/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmath.cp
// Purpose:     Math object implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if 0

#ifdef wxHAVE_RICHTEXT2

#include "wx/xml/xml.h"
#include "wx/sstream.h"
#include "wx/mstream.h"
#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextxml.h"
#include "wx/module.h"

#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtextmath.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextodt.h"

#include "datautils/datautils.h"

IMPLEMENT_CLASS(wxRichTextMathObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextMathObjectTemplate::Copy(const wxRichTextMathObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextMathObjectTemplate::Init()
{
    //SetBitmap(wxBitmap(indexentry16x16_xpm));

    AddProperty(wxT("Alt"), wxT(""), _("Alternative text for this image."));
    AddProperty(wxT("PreserveOriginalFormat"), wxT("false"), _("Whether to preserve the original image format."));
    AddProperty(wxT("ShowImage"), wxT("false"), wxEmptyString);
    AddProperty(wxT("SVGContent"), wxT(""), wxEmptyString);
    AddProperty(wxT("MathMLContent"), wxT(""), wxEmptyString);
    AddProperty(wxT("Id"), wxT(""), wxEmptyString);
    AddProperty(wxT("Class"), wxT(""), wxEmptyString);

    AddProperty(wxT("URL"), wxEmptyString, _("An optional link from this image."));
    AddProperty(wxT("Name"), wxEmptyString, _("An optional unique name for this image."));

    SetName(wxT("math-object"));
    SetDisplayName(wxTRANSLATE("Math object"));
}

// Helper for creating a field/special object
wxRichTextObject* wxRichTextMathObjectTemplate::CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

    wxASSERT(GetBitmap().IsOk());

    if (!GetBitmap().IsOk())
        return NULL;

    wxRichTextField* field = new wxRichTextImageField(GetName());
    field->GetAttributes() = attr;
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
}

// Show an editor and apply any changes to the given object, possibly including deletion
// This is only used by non-wxRTC2, since in wxRTC2 we use the format dialog
// with a special image properties page.

bool wxRichTextMathObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;
#if 0
    wxRichTextImage* imageObj = wxDynamicCast(richTextObj, wxRichTextImage);
    if (!imageObj)
        return false;

    wxRichTextMathInfo imageInfo(obj);

    wxRichTextImagePropertiesDialog dialog(wxGetTopLevelParent(ctrl));
    dialog.SetInfo(imageInfo);
    dialog.SetRichTextCtrl(ctrl);
    dialog.SetImageObject(imageObj);

    if (dialog.ShowModal() == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        wxRichTextSpecialObject obj2(obj);
        dialog.GetInfo().CopyTo(obj2);

        // Should already have been done in the calling function
#if 0
        if (!url.IsEmpty() && !wxRichTextSpecialObject::IsSpecialObject(url))
            obj.SetProperty(wxT("URL"), url);
#endif

        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
            // TODO: reset old-style URL properties
#else
            wxString url2 = obj2.CreateURL();
            if (url2.IsEmpty())
                return false;
            
            // Assume that the range is correct
            wxRichTextAttr attr;
            attr.SetURL(url2);
            
            ctrl->SetStyleEx(sel, attr);
#endif
            return true;
        }
    }
    else
        return false;
#endif
    return true;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextMathObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), int WXUNUSED(flags)) const
{
    // For an image, there is no bracketed text following the object.
    return Parse_NoBracketedContent;
}

// Generate HTML at the start of the object
wxString wxRichTextMathObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxRichTextImageField* imageField = wxDynamicCast(richObj, wxRichTextImageField);
    if (!imageField)
        return wxEmptyString;

    wxString str;

    wxRichTextMathInfo info(obj);

    bool useMathML = false;
    bool useSVG = false;
    bool useBitmap = false;

    int formatsToBeExportedCount = 0;

    wxString formats = GetGlobalProperties().FindPropertyValueString(wxT("Formats"));
    formats = formats.Lower();
    formats.Trim(true);
    formats.Trim(false);
    if (formats.IsEmpty() || formats == wxT("all"))
    {
        bool useMathML = true;
        bool useSVG = true;
        bool useBitmap = true;
    }
    else if (formats == wxT("none"))
    {
        // Nothing to do
    }
    else
    {
        wxArrayString formatArr = DataUtilities::StringToArray(formats, wxT(","));
        size_t i;
        for (i = 0; i < formatArr.GetCount(); i++)
        {
            if (formatArr[i] == wxT("mathml"))
                useMathML = true;
            else if (formatArr[i] == wxT("svg"))
                useSVG = true;
            else if (formatArr[i] == wxT("bitmap"))
                useBitmap = true;
        }
    }

    if (useMathML && info.m_mathMLContent.IsEmpty())
        useMathML = false;

    if (useSVG && info.m_svgContent.IsEmpty())
        useSVG = false;

    if (useBitmap && !imageField->GetImageBlock().IsOk())
        useBitmap = false;

    if (useMathML)
        formatsToBeExportedCount ++;
    if (useSVG)
        formatsToBeExportedCount ++;
    if (useBitmap)
        formatsToBeExportedCount ++;

    if (formatsToBeExportedCount == 0)
        return str;

    // TODO: further conditions for writing out the content, even if available.
    // TODO: if only one format available, write out just that without a switch,
    // and also transfer id to image object if available.

    wxString switchId;

    if (formatsToBeExportedCount > 1)
    {
        str << wxT("<ops:switch");
        if (!switchId.IsEmpty())
            str << wxT(" id=\"") << switchId << wxT("\"");
        str << wxT(" xmlns:ops=\"http://www.idpf.org/2007/ops\">\n");
    }

    if (useMathML && !info.m_mathMLContent.IsEmpty())
    {
        if (formatsToBeExportedCount > 1)
            str << wxT("<ops:case required-namespace=\"http://www.w3.org/1998/Math/MathML\">\n");
        
        str << info.m_mathMLContent << wxT("\n");
        
        if (formatsToBeExportedCount > 1)
            str << wxT("</ops:case>\n");
    }

    if (useSVG && !info.m_svgContent.IsEmpty())
    {
        if (formatsToBeExportedCount > 1)
            str << wxT("<ops:case required-namespace=\"http://www.w3.org/2000/svg\">\n");

        str << info.m_svgContent << wxT("\n");

        if (formatsToBeExportedCount > 1)
            str << wxT("</ops:case>\n");
    }

    if (useBitmap && imageField->GetImageBlock().IsOk())
    {
        wxRichTextImageInfo imageInfo;
        info.CopyTo(imageInfo);
        wxImage image;
        wxRichTextAttr attr = imageField->GetAttributesFromProperties();
        wxString s;
        if (htmlHandler->WriteImage(imageInfo, attr, imageField->GetImageBlock(), image, s, NULL /* not used in wxRTC2 */))
        {
            if (formatsToBeExportedCount > 1)
                str << wxT("<ops:default>\n");

            str << s;
            
            if (formatsToBeExportedCount > 1)
                str << wxT("</ops:default>\n");
        }
    }

    if (formatsToBeExportedCount > 1)
    {
        str << wxT("</ops:switch>");
    }

    return str;
}

/// Generate HTML at the end of the object
wxString wxRichTextMathObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

/// Generate ODT at the start of the object
/// TODO: should add ODT handler to these functions so we exploit existing functionality such as writing an image.
/// Refactor ODT image writing code!!
wxString wxRichTextMathObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextODTHandler* odtHandler) const
{
    wxRichTextImageField* imageField = wxDynamicCast(richObj, wxRichTextImageField);
    if (!imageField)
        return wxEmptyString;

    wxRichTextMathInfo info(richObj);

    wxString str;

    // For now, only write the image, if there is one.
    if (imageField->GetImageBlock().IsOk())
    {
        wxRichTextImageInfo imageInfo;
        info.CopyTo(imageInfo);
        wxImage image;
        wxRichTextAttr attr = imageField->GetAttributesFromProperties();
        wxString s;
        {
            wxStringOutputStream strStream(& s);
            wxTextOutputStream textStream(strStream);
            odtHandler->WriteImage(textStream, imageInfo, attr, imageField->GetImageBlock(), image);
        }
        
        str << s;
    }

    return str;
}

/// Generate ODT at the end of the object
wxString wxRichTextMathObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

IMPLEMENT_CLASS(wxRichTextMathInfo, wxObject)

wxRichTextMathInfo::wxRichTextMathInfo(const wxRichTextSpecialObject& obj)
{
    CopyFrom(obj);
}

void wxRichTextMathInfo::CopyFrom(const wxRichTextSpecialObject& obj)
{
    m_altText = obj.GetProperty(wxT("Alt"));
    m_url = obj.GetProperty(wxT("URL"));
    m_name = obj.GetProperty(wxT("Name"));
    m_id = obj.GetProperty(wxT("Id"));
    m_class = obj.GetProperty(wxT("Class"));
    m_preserveOriginalFormat = (obj.GetProperty(wxT("PreserveOriginalFormat")) == wxT("true"));
    m_showImage = (obj.GetProperty(wxT("ShowImage")) == wxT("true"));
    m_svgContent = ConvertFromHex(obj.GetProperty(wxT("SVGContent")));
    m_mathMLContent = ConvertFromHex(obj.GetProperty(wxT("MathMLContent")));
    m_attr = RichTextUtilities::HexStringToAttributes(obj.GetProperty(wxT("Attributes")));
}

void wxRichTextMathInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("Alt"), m_altText);
    obj.SetProperty(wxT("URL"), m_url);
    obj.SetProperty(wxT("Id"), m_id);
    obj.SetProperty(wxT("Class"), m_class);
    obj.SetProperty(wxT("PreserveOriginalFormat"), m_preserveOriginalFormat ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("ShowImage"), m_showImage ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("Name"), m_name);
    obj.SetProperty(wxT("SVGContent"), ConvertToHex(m_svgContent));
    obj.SetProperty(wxT("MathMLContent"), ConvertToHex(m_mathMLContent));
    obj.SetProperty(wxT("Attributes"), RichTextUtilities::AttributesToHexString(m_attr));
}

void wxRichTextMathInfo::CopyTo(wxRichTextImageInfo& imageInfo) const
{
    imageInfo.m_name = m_name;
    imageInfo.m_url = m_url;
    imageInfo.m_id = m_id;
    imageInfo.m_class = m_class;
    imageInfo.m_altText = m_altText;
}

// Copy info to the field object
void wxRichTextMathInfo::CopyTo(wxRichTextField* field) const
{
    wxRichTextSpecialObject obj(field, wxT("math-object"));
    CopyTo(obj);
    obj.Apply(field);
}

void wxRichTextMathInfo::Copy(const wxRichTextMathInfo& info)
{
    m_altText = info.m_altText;
    m_url = info.m_url;
    m_id = info.m_id;

    m_name = info.m_name;
    m_class = info.m_class;
    m_svgContent = info.m_svgContent;
    m_mathMLContent = info.m_mathMLContent;

    m_attr = info.m_attr;

    m_preserveOriginalFormat = info.m_preserveOriginalFormat;
    m_showImage = info.m_showImage;
}

bool wxRichTextMathInfo::Eq(const wxRichTextMathInfo& info) const
{
    return (
    m_altText == info.m_altText &&
    m_url == info.m_url &&

    m_name == info.m_name &&
    m_svgContent == info.m_svgContent &&
    m_mathMLContent == info.m_mathMLContent &&
    m_id == info.m_id &&
    m_class == info.m_class &&
    m_attr == info.m_attr &&

    m_showImage == info.m_showImage &&
    m_preserveOriginalFormat == info.m_preserveOriginalFormat
    );
}

void wxRichTextMathInfo::Init()
{
    m_svgContent = wxEmptyString;
    m_mathMLContent = wxEmptyString;
    m_id = wxEmptyString;
    m_class = wxEmptyString;

    m_preserveOriginalFormat = false;
    m_showImage = false;
}

// Convert to hex if not empty
wxString wxRichTextMathInfo::ConvertToHex(const wxString& str)
{
    if (str.IsEmpty())
        return str;
    else
        return wxRichTextStringToHex4(str);
}

// Convert from hex if not empty
wxString wxRichTextMathInfo::ConvertFromHex(const wxString& hex)
{
    if (hex.IsEmpty())
        return hex;
    else
        return wxRichTextHexToString4(hex);
}

IMPLEMENT_CLASS(wxRichTextFieldTypeOptionalImage, wxRichTextFieldTypeSpecialObject)

wxRichTextFieldTypeOptionalImage::wxRichTextFieldTypeOptionalImage(const wxString& name, const wxString& label, int displayStyle):
        wxRichTextFieldTypeSpecialObject(name, label, displayStyle)
{
}

wxRichTextFieldTypeOptionalImage::wxRichTextFieldTypeOptionalImage(const wxString& name, const wxBitmap& bitmap, int displayStyle):
        wxRichTextFieldTypeSpecialObject(name, bitmap, displayStyle)
{
}

bool wxRichTextFieldTypeOptionalImage::CanEditProperties(wxRichTextField* obj) const
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
        return templ->CanEditProperties(obj);
    else
        return false;
}

bool wxRichTextFieldTypeOptionalImage::EditProperties(wxRichTextField* obj, wxWindow* parent, wxRichTextBuffer* buffer)
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
    {
        wxRichTextSpecialObject specialObj(obj);
        if (specialObj.IsValid())
        {
            wxRichTextRange range;
            if (obj->IsTopLevel())
                range = obj->GetOwnRange();
            else
                range = obj->GetRange();

            specialObj.ApplyTemplate(templ);
            return templ->ShowEditor(buffer->GetRichTextCtrl(), specialObj, range.FromInternal(), obj);
        }
    }
    return false;
}

wxString wxRichTextFieldTypeOptionalImage::GetPropertiesMenuLabel(wxRichTextField* WXUNUSED(obj)) const
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
        return templ->GetPropertiesMenuLabel();
    else
        return wxEmptyString;
}

bool wxRichTextFieldTypeOptionalImage::Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    if (CanShowImage(obj))
    {
        wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
        if (imageField)
            return imageField->ImageDraw(dc, context, range, selection, rect, descent, style);
    }

    return wxRichTextFieldTypeSpecialObject::Draw(obj, dc, context, range, selection, rect, descent, style);
}

bool wxRichTextFieldTypeOptionalImage::Layout(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style)
{
    if (CanShowImage(obj))
    {
        wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
        if (imageField)
            return imageField->ImageLayout(dc, context, rect, parentRect, style);
    }

    return wxRichTextFieldTypeSpecialObject::Layout(obj, dc, context, rect, parentRect, style);
}

bool wxRichTextFieldTypeOptionalImage::GetRangeSize(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position, const wxSize& parentSize, wxArrayInt* partialExtents) const
{
    if (CanShowImage(obj))
    {
        wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
        if (imageField)
            return imageField->GetRangeSize(range, size, descent, dc, context, flags, position, parentSize, partialExtents);
    }

    return wxRichTextFieldTypeSpecialObject::GetRangeSize(obj, range, size, descent, dc, context, flags, position, parentSize, partialExtents);
}

bool wxRichTextFieldTypeOptionalImage::CanShowImage(wxRichTextField* obj) const
{
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
    if (imageField)
    {
        if ((imageField->GetProperties().GetPropertyString(wxT("ShowImage")) == wxT("true")) &&
            imageField->GetImageBlock().IsOk())
            return true;
    }
    return false;
}

IMPLEMENT_DYNAMIC_CLASS(wxRichTextImageField, wxRichTextField)

wxRichTextImageField::wxRichTextImageField(const wxString& fieldType, wxRichTextObject* parent):
    wxRichTextField(fieldType, parent)
{
    Init();
}

void wxRichTextImageField::Init()
{
    m_originalImageSize = wxSize(-1, -1);
}

// TODO: make this more generic, and not dependent upon wxRichTextMathInfo in case we want to reuse
// this field elsewhere. Could have an accompanying wxRichTextImageFieldInfo from
// which wxRichTextMathInfo is derived.
wxRichTextAttr wxRichTextImageField::GetAttributesFromProperties() const
{
    wxRichTextSpecialObject obj(GetFieldType(), wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
    wxRichTextMathInfo info(obj);
    return info.GetAttributes();
}

/// Create a cached image at the required size
bool wxRichTextImageField::LoadImageCache(wxDC& dc, bool resetCache, const wxSize& parentSize)
{
    if (!m_imageBlock.IsOk())
        return false;

    // If we have an original image size, use that to compute the cached bitmap size
    // instead of loading the image each time. This way we can avoid loading
    // the image so long as the new cached bitmap size hasn't changed.

    wxRichTextAttr attr(GetAttributesFromProperties());

    wxImage image;
    if (resetCache || m_originalImageSize.GetWidth() <= 0 || m_originalImageSize.GetHeight() <= 0)
    {
        m_imageCache = wxNullBitmap;

        m_imageBlock.Load(image);
        if (!image.IsOk())
            return false;

        m_originalImageSize = wxSize(image.GetWidth(), image.GetHeight());
    }

    int width = m_originalImageSize.GetWidth();
    int height = m_originalImageSize.GetHeight();

    int parentWidth = 0;
    int parentHeight = 0;

    int maxWidth = -1;
    int maxHeight = -1;

    wxSize sz = parentSize;
    if (sz == wxDefaultSize)
    {
        if (GetParent() && GetParent()->GetParent())
            sz = GetParent()->GetParent()->GetCachedSize();
    }

    wxRichTextBuffer* buffer = GetBuffer();

    if (sz != wxDefaultSize)
    {
        if (buffer)
        {
            // Find the actual space available when margin is taken into account
            wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
            marginRect = wxRect(0, 0, sz.x, sz.y);
            if (GetParent() && GetParent()->GetParent())
            {
                buffer->GetBoxRects(dc, buffer, GetParent()->GetParent()->GetAttributes(), marginRect, borderRect, contentRect, paddingRect, outlineRect);
                sz = contentRect.GetSize();
            }

            // Use a minimum size to stop images becoming very small
            parentWidth = wxMax(100, sz.GetWidth());
            parentHeight = wxMax(100, sz.GetHeight());

            if (buffer->GetRichTextCtrl())
                // Start with a maximum width of the control size, even if not specified by the content,
                // to minimize the amount of picture overlapping the right-hand side
                maxWidth = parentWidth;
        }
    }

    wxTextAttrDimensionConverter converter(dc, buffer ? buffer->GetScale() : 1.0, wxSize(parentWidth, parentHeight));

    if (attr.GetTextBoxAttr().GetWidth().IsValid() && attr.GetTextBoxAttr().GetWidth().GetValue() > 0)
    {
        int widthPixels = converter.GetPixels(attr.GetTextBoxAttr().GetWidth(), wxHORIZONTAL);
        if (widthPixels > 0)
            width = widthPixels;
    }

    // Limit to max width

    if (attr.GetTextBoxAttr().GetMaxSize().GetWidth().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetWidth().GetValue() > 0)
    {
        int mw = converter.GetPixels(attr.GetTextBoxAttr().GetMaxSize().GetWidth(), wxHORIZONTAL);

        // If we already have a smaller max width due to the constraints of the control size,
        // don't use the larger max width.
        if (mw > 0 && ((maxWidth == -1) || (mw < maxWidth)))
            maxWidth = mw;
    }

    if (maxWidth > 0 && width > maxWidth)
        width = maxWidth;

    // Preserve the aspect ratio
    if (width != m_originalImageSize.GetWidth())
        height = (int) (float(m_originalImageSize.GetHeight()) * (float(width)/float(m_originalImageSize.GetWidth())));

    if (attr.GetTextBoxAttr().GetHeight().IsValid() && attr.GetTextBoxAttr().GetHeight().GetValue() > 0)
    {
        int heightPixels = converter.GetPixels(attr.GetTextBoxAttr().GetHeight(), wxVERTICAL);
        if (heightPixels > 0)
            height = heightPixels;

        // Preserve the aspect ratio
        if (height != m_originalImageSize.GetHeight())
            width = (int) (float(m_originalImageSize.GetWidth()) * (float(height)/float(m_originalImageSize.GetHeight())));
    }

    // Limit to max height

    if (attr.GetTextBoxAttr().GetMaxSize().GetHeight().IsValid() && attr.GetTextBoxAttr().GetMaxSize().GetHeight().GetValue() > 0)
    {
        int mh = converter.GetPixels(attr.GetTextBoxAttr().GetMaxSize().GetHeight(), wxVERTICAL);
        if (mh > 0)
            maxHeight = mh;
    }

    if (maxHeight > 0 && height > maxHeight)
    {
        height = maxHeight;

        // Preserve the aspect ratio
        if (height != m_originalImageSize.GetHeight())
            width = (int) (float(m_originalImageSize.GetWidth()) * (float(height)/float(m_originalImageSize.GetHeight())));
    }

    // Prevent the use of zero size
    width = wxMax(1, width);
    height = wxMax(1, height);

    if (m_imageCache.IsOk() && m_imageCache.GetWidth() == width && m_imageCache.GetHeight() == height)
    {
        // Do nothing, we didn't need to change the image cache
    }
    else
    {
        if (!image.IsOk())
        {
            m_imageBlock.Load(image);
            if (!image.IsOk())
                return false;
        }

        if (image.GetWidth() == width && image.GetHeight() == height)
            m_imageCache = wxBitmap(image);
        else
        {
            // If the original width and height is small, e.g. 400 or below,
            // scale up and then down to improve image quality. This can make
            // a big difference, with not much performance hit.
            int upscaleThreshold = 400;
            wxImage img;
            if (image.GetWidth() <= upscaleThreshold || image.GetHeight() <= upscaleThreshold)
            {
                img = image.Scale(image.GetWidth()*2, image.GetHeight()*2);
                img.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
            }
            else
                img = image.Scale(width, height, wxIMAGE_QUALITY_HIGH);
            m_imageCache = wxBitmap(img);
        }
    }

    return m_imageCache.IsOk();
}

/// Draw the item
bool wxRichTextImageField::Draw(wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    if (!IsShown())
        return true;

    wxRichTextFieldType* fieldType = wxRichTextBuffer::FindFieldType(GetFieldType());
    if (fieldType && fieldType->Draw(this, dc, context, range, selection, rect, descent, style))
        return true;

    // Fallback; but don't draw guidelines.
    style &= ~wxRICHTEXT_DRAW_GUIDELINES;
    return wxRichTextParagraphLayoutBox::Draw(dc, context, range, selection, rect, descent, style);
}

bool wxRichTextImageField::ImageDraw(wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    if (!IsShown())
        return true;

    // Don't need cached size AFAIK
    // wxSize size = GetCachedSize();
    if (!LoadImageCache(dc))
        return false;

    wxRichTextAttr attr(GetAttributesFromProperties());
    AdjustAttributes(attr, context);

    DrawBoxAttributes(dc, GetBuffer(), attr, wxRect(rect.GetPosition(), GetCachedSize()));

    wxSize imageSize(m_imageCache.GetWidth(), m_imageCache.GetHeight());
    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    marginRect = rect; // outer rectangle, will calculate contentRect
    GetBoxRects(dc, GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

    dc.DrawBitmap(m_imageCache, contentRect.x, contentRect.y, true);

    if (selection.WithinSelection(GetRange().GetStart(), this))
    {
        dc.SetBrush(*wxBLACK_BRUSH);
        dc.SetPen(*wxBLACK_PEN);
        dc.SetLogicalFunction(wxINVERT);
        dc.DrawRectangle(contentRect);
        dc.SetLogicalFunction(wxCOPY);
    }

    return true;
}

bool wxRichTextImageField::Layout(wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style)
{
    wxRichTextFieldType* fieldType = wxRichTextBuffer::FindFieldType(GetFieldType());
    if (fieldType && fieldType->Layout(this, dc, context, rect, parentRect, style))
        return true;

    // Fallback
    return wxRichTextParagraphLayoutBox::Layout(dc, context, rect, parentRect, style);
}

bool wxRichTextImageField::ImageLayout(wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style)
{
    if (!LoadImageCache(dc))
        return false;

    wxSize imageSize(m_imageCache.GetWidth(), m_imageCache.GetHeight());
    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    contentRect = wxRect(wxPoint(0,0), imageSize);

    wxRichTextAttr attr(GetAttributesFromProperties());
    AdjustAttributes(attr, context);

    GetBoxRects(dc, GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

    wxSize overallSize = marginRect.GetSize();

    SetCachedSize(overallSize);
    SetMaxSize(overallSize);
    SetMinSize(overallSize);
    SetPosition(rect.GetPosition());

    return true;
}

// image size.
wxTextAttrSize wxRichTextImageField::GetNaturalSize() const
{
    wxTextAttrSize size;
    if (CanShowImage() && GetImageCache().IsOk())
    {
        size.SetWidth(GetImageCache().GetWidth(), wxTEXT_ATTR_UNITS_PIXELS);
        size.SetHeight(GetImageCache().GetHeight(), wxTEXT_ATTR_UNITS_PIXELS);
    }
    return size;
}

/// Copy
void wxRichTextImageField::Copy(const wxRichTextImageField& obj)
{
    wxRichTextField::Copy(obj);

    m_imageBlock = obj.m_imageBlock;
    m_originalImageSize = obj.m_originalImageSize;

    UpdateField(GetBuffer());
}

/// Get/set the object size for the given range. Returns false if the range
/// is invalid for this object.
bool wxRichTextImageField::ImageGetRangeSize(const wxRichTextRange& range, wxSize& size, int& WXUNUSED(descent), wxDC& dc, wxRichTextDrawingContext& context, int WXUNUSED(flags), const wxPoint& WXUNUSED(position), const wxSize& parentSize, wxArrayInt* partialExtents) const
{
    if (!range.IsWithin(GetRange()))
        return false;

    if (!((wxRichTextImageField*)this)->LoadImageCache(dc, false, parentSize))
    {
        size.x = 0; size.y = 0;
        if (partialExtents)
            partialExtents->Add(0);
        return false;
    }

    wxRichTextAttr attr(GetAttributesFromProperties());
    ((wxRichTextObject*)this)->AdjustAttributes(attr, context);

    wxSize imageSize(m_imageCache.GetWidth(), m_imageCache.GetHeight());
    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    contentRect = wxRect(wxPoint(0,0), imageSize);
    GetBoxRects(dc, GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

    wxSize overallSize = marginRect.GetSize();

    if (partialExtents)
        partialExtents->Add(overallSize.x);

    size = overallSize;

    return true;
}

#if wxUSE_XML
bool wxRichTextImageField::ImportFromXML(wxRichTextBuffer* buffer, wxXmlNode* node, wxRichTextXMLHandler* handler, bool* recurse)
{
    wxRichTextField::ImportFromXML(buffer, node, handler, recurse);

    wxBitmapType imageType = wxBITMAP_TYPE_PNG;
    wxString value = node->GetAttribute(wxT("imagetype"), wxEmptyString);
    if (!value.empty())
    {
        int type = wxAtoi(value);

        // note: 0 == wxBITMAP_TYPE_INVALID
#if wxCHECK_VERSION(2,9,0)
        if (type <= 0 || type >= wxBITMAP_TYPE_MAX)
#else
        if (type <= 0 || type > wxBITMAP_TYPE_ANY)
#endif
        {
            wxLogWarning(wxT("Invalid bitmap type specified for <image-field> tag: %d"), type);
        }
        else
        {
            imageType = (wxBitmapType)type;
        }
    }

    wxString data;

    wxXmlNode* imageChild = node->GetChildren();
    while (imageChild)
    {
        wxString childName = imageChild->GetName();
        if (childName == wxT("data"))
        {
            wxXmlNode* dataChild = imageChild->GetChildren();
            while (dataChild)
            {
                data = dataChild->GetContent();
                // wxLogDebug(data);
                dataChild = dataChild->GetNext();
            }

        }
        imageChild = imageChild->GetNext();
    }

    if (!data.empty())
    {
        wxStringInputStream strStream(data);

        GetImageBlock().ReadHex(strStream, data.length(), imageType);

        return true;
    }
    else
        return false;
}
#endif

#if wxRICHTEXT_HAVE_DIRECT_OUTPUT
bool wxRichTextImageField::ExportXML(wxOutputStream& stream, int indent, wxRichTextXMLHandler* handler)
{
    wxString style = handler->GetHelper().AddAttributes(this, false);

    handler->GetHelper().OutputIndentation(stream, indent);
    handler->GetHelper().OutputString(stream, wxString(wxT("<")) + GetXMLNodeName());
    if (!GetImageBlock().IsOk())
    {
        // No data
        handler->GetHelper().OutputString(stream, style + wxT(">"));
    }
    else
    {
        handler->GetHelper().OutputString(stream, wxString::Format(wxT(" imagetype=\"%d\""), (int) GetImageBlock().GetImageType()) + style + wxT(">"));
    }
    if (GetProperties().GetCount() > 0)
    {
        handler->GetHelper().WriteProperties(stream, GetProperties(), indent);
        handler->GetHelper().OutputIndentation(stream, indent);
    }

    handler->GetHelper().OutputIndentation(stream, indent+1);
    handler->GetHelper().OutputString(stream, wxT("<data>"));

    GetImageBlock().WriteHex(stream);

    handler->GetHelper().OutputString(stream, wxT("</data>\n"));
    handler->GetHelper().OutputIndentation(stream, indent);
    handler->GetHelper().OutputString(stream, wxString(wxT("</")) + GetXMLNodeName());
    return true;
}
#endif

#if wxRICHTEXT_HAVE_XMLDOCUMENT_OUTPUT
bool wxRichTextImageField::ExportXML(wxXmlNode* parent, wxRichTextXMLHandler* handler)
{
    wxXmlNode* elementNode = new wxXmlNode(wxXML_ELEMENT_NODE, GetXMLNodeName());
    parent->AddChild(elementNode);

    if (GetImageBlock().IsOk())
        elementNode->AddAttribute(wxT("imagetype"), wxRichTextXMLHelper::MakeString((int) GetImageBlock().GetImageType()));

    handler->GetHelper().AddAttributes(elementNode, this, false);
    handler->GetHelper().WriteProperties(elementNode, GetProperties());

    wxXmlNode* dataNode = new wxXmlNode(wxXML_ELEMENT_NODE, wxT("data"));
    elementNode->AddChild(dataNode);
    wxXmlNode* textNode = new wxXmlNode(wxXML_TEXT_NODE, wxT("text"));
    dataNode->AddChild(textNode);

    wxString strData;
#if 1
    {
        wxMemoryOutputStream stream;
        if (GetImageBlock().WriteHex(stream))
        {
            if (stream.GetSize() > 0)
            {
                int size = stream.GetSize();
#ifdef __WXDEBUG__
                int size2 = stream.GetOutputStreamBuffer()->GetIntPosition();
                wxASSERT(size == size2);
#endif
                unsigned char* data = new unsigned char[size];
                stream.CopyTo(data, size);
                strData = wxString((const char*) data, wxConvUTF8, size);
                delete[] data;
            }
            else
                strData = wxEmptyString;
        }

    }
#else
    {
        wxStringOutputStream strStream(& strData);
        GetImageBlock().WriteHex(strStream);
    }
#endif

    textNode->SetContent(strData);
#if wxCHECK_VERSION(2,9,0)
    textNode->SetNoConversion(true); // optimize speed
#endif

    return true;
}
#endif

// A module to initialise the image-field type for XML writing
class wxRichTextImageFieldModule: public wxModule
{
  public:
      wxRichTextImageFieldModule() { }
      virtual bool OnInit()
      {
         wxRichTextXMLHandler::RegisterNodeName(wxT("image-field"), wxT("wxRichTextImageField"));
         return true;
      };
      virtual void OnExit() { };

  private:
      DECLARE_DYNAMIC_CLASS(wxRichTextImageFieldModule)
};

IMPLEMENT_DYNAMIC_CLASS(wxRichTextImageFieldModule, wxModule)

#endif
    // wxHAVE_RICHTEXT2

#endif
    // 0
    