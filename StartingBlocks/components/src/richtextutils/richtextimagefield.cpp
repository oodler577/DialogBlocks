/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimagefield.cpp
// Purpose:     A field that can show a text label, or an image.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "wx/xml/xml.h"
#include "wx/sstream.h"
#include "wx/mstream.h"
#include "wx/richtext/richtextxml.h"
#include "wx/richtext/bitmaps/image_placeholder24x24.xpm"

#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextimageobject.h"

#include "datautils/datautils.h"

static wxSize wxGetBitmapScaledSize(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,1,0)
    return wxSize(bitmap.GetScaledWidth(), bitmap.GetScaledHeight());
#else
    return wxSize(bitmap.GetWidth(), bitmap.GetHeight());
#endif
}

static int wxGetBitmapScaledWidth(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,1,0)
    return bitmap.GetScaledWidth();
#else
    return bitmap.GetWidth();
#endif
}

static int wxGetBitmapScaledHeight(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,1,0)
    return bitmap.GetScaledHeight();
#else
    return bitmap.GetHeight();
#endif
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

wxString wxRichTextFieldTypeOptionalImage::GetPropertiesMenuLabel(wxRichTextField* obj) const
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
        return templ->GetPropertiesMenuLabel(obj);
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
            return imageField->ImageGetRangeSize(range, size, descent, dc, context, flags, position, parentSize, partialExtents);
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
    m_imageState = ImageState_Unloaded;
}

// TODO: make this more generic, and not dependent upon wxRichTextImageFieldInfo in case we want to reuse
// this field elsewhere. Could have an accompanying wxRichTextImageFieldInfo from
// which wxRichTextImageFieldInfo is derived.
wxRichTextAttr wxRichTextImageField::GetAttributesFromProperties() const
{
    return RichTextUtilities::HexStringToAttributes(GetProperties().GetPropertyString(wxT("Attributes")));
}

// Sets the image attributes as properties.
void wxRichTextImageField::SetAttributesToProperties(const wxRichTextAttr& attr)
{
    GetProperties().SetProperty(wxT("Attributes"), RichTextUtilities::AttributesToHexString(attr));
}

// Update the object's attributes to reflect whether an image is being displayed
void wxRichTextImageField::UpdateAttributesForKindOfContent()
{
    SetAttributes(GetAttributesFromProperties());
    if (!GetImageBlock().IsOk())
    {
        GetAttributes().GetTextBoxAttr().Reset();
    }
}

/// Create a cached image at the required size
bool wxRichTextImageField::LoadImageCache(wxDC& dc, wxRichTextDrawingContext& context,
    wxSize& retImageSize, bool resetCache, const wxSize& parentSize)
{
    if (!m_imageBlock.IsOk())
    {
        m_imageState = ImageState_Bad;
        return false;
    }

    // Don't repeat unless absolutely necessary
    if (m_imageCache.IsOk() && !resetCache && !context.GetLayingOut())
    {
        retImageSize = wxGetBitmapScaledSize(m_imageCache);
        return true;
    }

    // If we have an original image size, use that to compute the cached bitmap size
    // instead of loading the image each time. This way we can avoid loading
    // the image so long as the new cached bitmap size hasn't changed.

    wxRichTextAttr attr(GetAttributesFromProperties());

    // Commented out because it gets text field attributes
    //AdjustAttributes(attr, context);

    if (!context.GetImagesEnabled())
    {
        if (resetCache || !m_imageCache.IsOk())
        {
            wxBitmap bitmap(image_placeholder24x24_xpm);
            m_imageCache = bitmap;
            m_imageState = ImageState_Loaded;
        }
        retImageSize = wxGetBitmapScaledSize(m_imageCache);
        return true;
    }

    // This scale factor is for non-Mac platforms that need
    // to explicitly scale graphics including bitmaps. If we specify the image
    // with pixels, or not at all, and we have a DPI scaling factor, we need to
    // scale by this amount.
    double scaleFactor = 1.0;
#if wxCHECK_VERSION(3,1,0) && !defined(__WXMAC__)
    if (context.GetBuffer() && context.GetBuffer()->GetRichTextCtrl())
        scaleFactor = context.GetBuffer()->GetRichTextCtrl()->GetContentScaleFactor();
#endif

    wxImage image;
    if (resetCache || m_originalImageSize.GetWidth() <= 0 || m_originalImageSize.GetHeight() <= 0)
    {
        m_imageCache = wxNullBitmap;
        m_imageState = ImageState_Unloaded;

        if (!m_imageBlock.Load(image) || !image.IsOk())
        {
            wxBitmap bitmap(image_placeholder24x24_xpm);
            m_imageCache = bitmap;
            m_originalImageSize = wxGetBitmapScaledSize(bitmap);
            m_imageState = ImageState_Bad;
            retImageSize = m_originalImageSize;
            return false;
        }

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

            // JACS
            // Take away space used by the image's margins
            {
                // Find the actual space available when margin is taken into account
                wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
                marginRect = wxRect(0, 0, 100, 100); // To force GetBoxRects to return content rect
                GetBoxRects(dc, buffer, attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);
                sz += (contentRect.GetSize() - wxSize(100, 100));
            }

            // Use a minimum size to stop images becoming very small
            parentWidth = wxMax(100, sz.GetWidth());
            parentHeight = wxMax(100, sz.GetHeight());

            // NOT IN wxRTC so commenting out
            //if (buffer->GetRichTextCtrl())

                // Start with a maximum width of the control size, even if not specified by the content,
                // to minimize the amount of picture overlapping the right-hand side
                maxWidth = parentWidth;
        }
    }

    wxTextAttrDimensionConverter converter(dc, buffer ? buffer->GetScale() : 1.0, wxSize(parentWidth, parentHeight));

    // JACS
    // Scale original image size to DPI-adjusted size if we don't explicitly set the size.
    // Note that the converter will also adjust to DPI.
    if (scaleFactor > 1.0)
    {
        width = int(width * scaleFactor);
        height = int(height * scaleFactor);
    }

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

    retImageSize = wxSize(width, height);

    bool changed = false;
    return LoadAndScaleImageCache(image, retImageSize, context.GetDelayedImageLoading(), changed);
}

// Do the loading and scaling
bool wxRichTextImageField::LoadAndScaleImageCache(wxImage& image, const wxSize& sz, bool delayLoading, bool& changed)
{
    int width = sz.x;
    int height = sz.y;

    if (m_imageCache.IsOk() && wxGetBitmapScaledWidth(m_imageCache) == width && wxGetBitmapScaledHeight(m_imageCache) == height)
    {
        // Do nothing, we didn't need to change the image cache
        changed = false;
    }
    else
    {
        changed = true;

        if (delayLoading)
        {
            if (m_imageCache.IsOk())
                m_imageCache = wxNullBitmap;
            m_imageState = ImageState_Unloaded;
            return true;
        }

        if (!image.IsOk())
        {
            if (!m_imageBlock.Load(image) || !image.IsOk())
            {
                wxBitmap bitmap(image_placeholder24x24_xpm);
                m_imageCache = bitmap;
                m_originalImageSize = wxSize(bitmap.GetWidth(), bitmap.GetHeight());
                m_imageState = ImageState_Bad;
                return false;
            }
        }

        m_originalImageSize = wxSize(image.GetWidth(), image.GetHeight());
        if (image.GetWidth() == width && image.GetHeight() == height)
            m_imageCache = wxBitmap(image);
        else
        {
            double scaleFactor = 1.0;
            // Scaled bitmaps only work on Mac and GTK+3 currently
#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
            wxRichTextBuffer* buffer = GetBuffer();
            if (buffer && buffer->GetRichTextCtrl() && buffer->GetRichTextCtrl()->GetContentScaleFactor() > 1.0)
                scaleFactor = 2.0;
#endif

            // If the original width and height is small, e.g. 400 or below,
            // scale up and then down to improve image quality. This can make
            // a big difference, with not much performance hit.
            int upscaleThreshold = 400;
            wxImage img;
            if (image.GetWidth() <= upscaleThreshold || image.GetHeight() <= upscaleThreshold)
            {
                img = image.Scale(image.GetWidth()*2, image.GetHeight()*2);
                img.Rescale(width*scaleFactor, height*scaleFactor, wxIMAGE_QUALITY_HIGH);
            }
            else
                img = image.Scale(width*scaleFactor, height*scaleFactor, wxIMAGE_QUALITY_HIGH);

#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
            // On Mac, this will create a bitmap that is twice as big as the required dimensions,
            // with a scale factor that indicates that the extra detail should be used on HiDPI displays.
            m_imageCache = wxBitmap(img, wxBITMAP_SCREEN_DEPTH, scaleFactor);
#else
            m_imageCache = wxBitmap(img);
#endif
            // TODO: how do implement scaling on Windows?
        }
    }

    if (m_imageCache.IsOk())
        m_imageState = ImageState_Loaded;
    else
        m_imageState = ImageState_Bad;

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
#if 0
    // Don't need cached size AFAIK
    // wxSize size = GetCachedSize();
    if (!LoadImageCache(dc, context))
        return false;
#endif

    wxRichTextAttr attr(GetAttributesFromProperties());
    // Commented out because it gets text field attributes
    //AdjustAttributes(attr, context);

    wxPoint position = rect.GetPosition();

    if (attr.GetTextBoxAttr().HasVerticalAlignment() &&
        (attr.GetTextBoxAttr().GetVerticalAlignment() > wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP))
    {
        int leftOverSpace = rect.height - GetCachedSize().y;
        if (leftOverSpace > 0)
        {
            if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
                position.y += (leftOverSpace/2);
            else if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
                position.y += leftOverSpace;
        }
    }

    DrawBoxAttributes(dc, GetBuffer(), attr, wxRect(position, GetCachedSize()));

    //wxSize imageSize(m_imageCache.GetWidth(), m_imageCache.GetHeight());
    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    marginRect = rect; // outer rectangle, will calculate contentRect
    GetBoxRects(dc, GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

    if (m_imageCache.IsOk())
        dc.DrawBitmap(m_imageCache, contentRect.x, contentRect.y, true);
    else
    {
        dc.SetPen(*wxLIGHT_GREY_PEN);
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawRectangle(contentRect);
    }

    if (selection.WithinSelection(GetRange().GetStart(), this))
    {
        dc.SetBrush(*wxBLACK_BRUSH);
        dc.SetPen(*wxBLACK_PEN);

#if defined(__WXMAC__) && wxOSX_USE_COCOA
        dc.SetLogicalFunction(wxXOR);
#else
        dc.SetLogicalFunction(wxINVERT);
#endif

#ifdef __WXMAC__
        if (m_imageCache.IsOk())
            dc.DrawBitmap(m_imageCache, contentRect.x, contentRect.y, true);
#endif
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
    wxSize imageSize;
    if (!LoadImageCache(dc, context, imageSize, false, parentRect.GetSize()))
        return false;
    //if (!LoadImageCache(dc, context))
    //    return false;

    //wxSize imageSize(m_imageCache.GetWidth(), m_imageCache.GetHeight());
    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    contentRect = wxRect(wxPoint(0,0), imageSize);

    wxRichTextAttr attr(GetAttributesFromProperties());
    // Commented out because it gets text field attributes
    //AdjustAttributes(attr, context);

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

    m_xmlContent = obj.m_xmlContent;
    m_xmlContentTypes = obj.m_xmlContentTypes;

    UpdateField(GetBuffer());
}

/// Get/set the object size for the given range. Returns false if the range
/// is invalid for this object.
bool wxRichTextImageField::ImageGetRangeSize(const wxRichTextRange& range, wxSize& size, int& WXUNUSED(descent), wxDC& dc, wxRichTextDrawingContext& context, int WXUNUSED(flags), const wxPoint& WXUNUSED(position), const wxSize& parentSize, wxArrayInt* partialExtents) const
{
    if (!range.IsWithin(GetRange()))
        return false;

    wxSize imageSize;
    if (!((wxRichTextImageField*)this)->LoadImageCache(dc, context, imageSize, false, parentSize))
    {
        size.x = 0; size.y = 0;
        if (partialExtents)
            partialExtents->Add(0);
        return false;
    }

    wxRichTextAttr attr(GetAttributesFromProperties());
    // Commented out because it gets text field attributes
    //((wxRichTextObject*)this)->AdjustAttributes(attr, context);

    wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
    contentRect = wxRect(wxPoint(0,0), imageSize);
    GetBoxRects(dc, GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

    wxSize overallSize = marginRect.GetSize();

    if (partialExtents)
        partialExtents->Add(overallSize.x);

    size = overallSize;

    return true;
}

// Set XML for a given format
void wxRichTextImageField::SetXML(const wxString& xml, const wxString& xmlType)
{
    int idx = m_xmlContentTypes.Index(xmlType);
    if (idx == wxNOT_FOUND)
    {
        m_xmlContentTypes.Add(xmlType);
        m_xmlContent.Add(xml);
    }
    else
    {
        m_xmlContent[idx] = xml;
    }
}

// Get XML for a given format
wxString wxRichTextImageField::GetXML(const wxString& xmlType) const
{
    int idx = m_xmlContentTypes.Index(xmlType);
    if (idx != wxNOT_FOUND)
        return m_xmlContent[idx];
    else
        return wxEmptyString;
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
        else if (childName == wxT("xml-data"))
        {
            wxString type = imageChild->GetAttribute(wxT("type"), wxEmptyString);
            wxString xmlData;
            if (!type.IsEmpty())
            {
                wxXmlNode* dataChild = imageChild->GetChildren();
                while (dataChild)
                {
                    xmlData = dataChild->GetContent();
                    dataChild = dataChild->GetNext();
                }

                if (!xmlData.IsEmpty())
                {
                    SetXML(wxRichTextImageFieldInfo::ConvertFromHex(xmlData), type);
                }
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

    handler->GetHelper().OutputString(stream, wxT("</data>"));

    size_t i;
    for (i = 0; i < m_xmlContentTypes.GetCount(); i++)
    {
        const wxString& xmlType = m_xmlContentTypes[i];
        const wxString& xml = m_xmlContent[i];

        if (!xml.IsEmpty())
        {
            handler->GetHelper().OutputIndentation(stream, indent+1);
            handler->GetHelper().OutputString(stream, wxString(wxT("<xml-data type=\"")) + xmlType + wxT("\">"));
            handler->GetHelper().OutputString(stream, wxRichTextImageFieldInfo::ConvertToHex(xml));
            handler->GetHelper().OutputString(stream, wxT("</xml-data>"));
        }
    }

    handler->GetHelper().OutputIndentation(stream, indent);
    handler->GetHelper().OutputString(stream, wxString(wxT("</")) + GetXMLNodeName() + wxT(">"));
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

    textNode->SetContent(strData);
#if wxCHECK_VERSION(2,9,0)
    textNode->SetNoConversion(true); // optimize speed
#endif

    size_t i;
    for (i = 0; i < m_xmlContentTypes.GetCount(); i++)
    {
        const wxString& xmlType = m_xmlContentTypes[i];
        const wxString& xml = m_xmlContent[i];

        if (!xml.IsEmpty())
        {
            wxXmlNode* dataNode = new wxXmlNode(wxXML_ELEMENT_NODE, wxT("xml-data"));
            dataNode->AddAttribute(wxT("type"), xmlType);
            elementNode->AddChild(dataNode);
            wxXmlNode* textNode = new wxXmlNode(wxXML_TEXT_NODE, wxT("text"));
            dataNode->AddChild(textNode);

            textNode->SetContent(wxRichTextImageFieldInfo::ConvertToHex(xml));
#if wxCHECK_VERSION(2,9,0)
            textNode->SetNoConversion(true); // optimize speed
#endif
        }
    }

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

IMPLEMENT_CLASS(wxRichTextImageFieldInfo, wxObject)

wxRichTextImageFieldInfo::wxRichTextImageFieldInfo(const wxRichTextSpecialObject& obj)
{
    CopyFrom(obj);
}

void wxRichTextImageFieldInfo::CopyFrom(const wxRichTextSpecialObject& obj)
{
    m_showImage = (obj.GetProperty(wxT("ShowImage")) == wxT("true"));
    m_attr = RichTextUtilities::HexStringToAttributes(obj.GetProperty(wxT("Attributes")));
    // m_properties = ??
}

void wxRichTextImageFieldInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("ShowImage"), m_showImage ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("Attributes"), RichTextUtilities::AttributesToHexString(m_attr));
    // Properties?
}

// Copy info to the field object
void wxRichTextImageFieldInfo::CopyTo(wxRichTextField* field) const
{
    field->GetProperties().MergeProperties(m_properties);

    wxRichTextSpecialObject obj(field, wxT("math-object"));
    CopyTo(obj);
    obj.Apply(field);
}

void wxRichTextImageFieldInfo::Copy(const wxRichTextImageFieldInfo& info)
{
    m_attr = info.m_attr;
    m_properties = info.m_properties;
    m_showImage = info.m_showImage;
}

bool wxRichTextImageFieldInfo::Eq(const wxRichTextImageFieldInfo& info) const
{
    return (
    m_attr == info.m_attr &&
    m_properties == info.m_properties &&
    m_showImage == info.m_showImage
    );
}

void wxRichTextImageFieldInfo::Init()
{
    m_showImage = false;
}

// Convert to hex if not empty
wxString wxRichTextImageFieldInfo::ConvertToHex(const wxString& str)
{
    if (str.IsEmpty())
        return str;
    else
        return wxRichTextStringToHex4(str);
}

// Convert from hex if not empty
wxString wxRichTextImageFieldInfo::ConvertFromHex(const wxString& hex)
{
    if (hex.IsEmpty())
        return hex;
    else
        return wxRichTextHexToString4(hex);
}

#endif
    // wxHAVE_RICHTEXT2
