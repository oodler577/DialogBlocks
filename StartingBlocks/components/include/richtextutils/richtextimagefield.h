/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimagefield.h
// Purpose:     A field that can show a text label, or an image.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTIMAGEFIELD_H_
#define _WX_RICHTEXTIMAGEFIELD_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"

#ifdef wxHAVE_RICHTEXT2

class wxRichTextImageInfo;

/**
    A field type that can manage be a fully-featured image field, or a text field, suitable
    for use with an object that should display an image if available, or
    a text name if it's not.
 */

class wxRichTextFieldTypeOptionalImage: public wxRichTextFieldTypeSpecialObject
{
public:
    DECLARE_CLASS(wxRichTextFieldTypeOptionalImage)

    wxRichTextFieldTypeOptionalImage(const wxString& name, const wxString& label, int displayStyle = wxRICHTEXT_FIELD_STYLE_RECTANGLE);
    wxRichTextFieldTypeOptionalImage(const wxString& name, const wxBitmap& bitmap, int displayStyle = wxRICHTEXT_FIELD_STYLE_NO_BORDER);

    /**
        Returns @true if we can edit the object's properties via a GUI.
    */
    virtual bool CanEditProperties(wxRichTextField* obj) const;

    /**
        Edits the object's properties via a GUI.
    */
    virtual bool EditProperties(wxRichTextField* obj, wxWindow* parent, wxRichTextBuffer* buffer);

    /**
        Returns the label to be used for the properties context menu item.
    */
    virtual wxString GetPropertiesMenuLabel(wxRichTextField* obj) const;

    /**
        Draw the item, within the given range. Some objects may ignore the range (for
        example paragraphs) while others must obey it (lines, to implement wrapping)
    */
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /**
        Lay the item out at the specified position with the given size constraint.
        Layout must set the cached size. @rect is the available space for the object,
        and @a parentRect is the container that is used to determine a relative size
        or position (for example if a text box must be 50% of the parent text box).
    */
    virtual bool Layout(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style);

    /**
        Returns the object size for the given range. Returns @false if the range
        is invalid for this object.
    */
    virtual bool GetRangeSize(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position = wxPoint(0,0), const wxSize& parentSize = wxDefaultSize, wxArrayInt* partialExtents = NULL) const;

// New functions

    /// Can we show the image? Under user control. We may of course only have an image.
    bool CanShowImage(wxRichTextField* obj) const;

};

/**
    A field that can have an image associated with it, which is cached and stored as per a wxRichTextImage,
    only it is optional and can be switched to a text field, and perhaps later, show an SVG image.
 */

class wxRichTextImageField: public wxRichTextField
{
    DECLARE_DYNAMIC_CLASS(wxRichTextImageField)
public:
    enum { ImageState_Unloaded, ImageState_Loaded, ImageState_Bad };

// Constructors

    /**
        Default constructor; optionally pass the parent object.
    */

    wxRichTextImageField(const wxString& fieldType = wxEmptyString, wxRichTextObject* parent = NULL);

    /**
        Copy constructor.
    */

    wxRichTextImageField(const wxRichTextField& obj): wxRichTextField() { Copy(obj); }

    void Init();

// Overridables

    virtual bool Draw(wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /// Helper that does image drawing if showing an image.
    virtual bool ImageDraw(wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    virtual bool Layout(wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style);

    /// Helper that does image layout if showing an image.
    bool ImageLayout(wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style);

    /// Helper that calculates range size if showing an image.
    bool ImageGetRangeSize(const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position = wxPoint(0,0), const wxSize& parentSize = wxDefaultSize, wxArrayInt* partialExtents = NULL) const;

    /// Do the loading and scaling
    bool LoadAndScaleImageCache(wxImage& image, const wxSize& sz, bool delayLoading, bool& changed);

    virtual wxString GetXMLNodeName() const { return wxT("image-field"); }

    /**
        Returns @true if this class of object is floatable.
    */
    virtual bool IsFloatable() const { return m_imageBlock.IsOk(); }

    /**
        Returns @true if this object is currently floating.
    */
    virtual bool IsFloating() const { return GetAttributes().GetTextBoxAttr().IsFloating(); }

    /**
        Returns the floating direction.
    */
    virtual int GetFloatDirection() const { return GetAttributes().GetTextBoxAttr().GetFloatMode(); }

    /**
        Returns the 'natural' size for this object - the image size.
    */
    virtual wxTextAttrSize GetNaturalSize() const;

    virtual bool IsEmpty() const { return false; /* !m_imageBlock.IsOk(); */ }

#if wxUSE_XML
    virtual bool ImportFromXML(wxRichTextBuffer* buffer, wxXmlNode* node, wxRichTextXMLHandler* handler, bool* recurse);
#endif

#if wxRICHTEXT_HAVE_DIRECT_OUTPUT
    virtual bool ExportXML(wxOutputStream& stream, int indent, wxRichTextXMLHandler* handler);
#endif

#if wxRICHTEXT_HAVE_XMLDOCUMENT_OUTPUT
    virtual bool ExportXML(wxXmlNode* parent, wxRichTextXMLHandler* handler);
#endif

// Accessors

    /**
        Returns the image cache (a scaled bitmap).
    */
    const wxBitmap& GetImageCache() const { return m_imageCache; }

    /**
        Sets the image cache.
    */
    void SetImageCache(const wxBitmap& bitmap) { m_imageCache = bitmap; m_originalImageSize = wxSize(bitmap.GetWidth(), bitmap.GetHeight()); m_imageState = ImageState_Loaded; }

    /**
        Resets the image cache.
    */
    void ResetImageCache() { m_imageCache = wxNullBitmap; m_originalImageSize = wxSize(-1, -1); m_imageState = ImageState_Unloaded; }

    /**
        Returns the image block containing the raw data.
    */
    wxRichTextImageBlock& GetImageBlock() { return m_imageBlock; }

// Operations

    virtual wxRichTextObject* Clone() const { return new wxRichTextImageField(*this); }

    void Copy(const wxRichTextImageField& obj);

    /**
        Creates a cached image at the required size.
    */
    virtual bool LoadImageCache(wxDC& dc, wxRichTextDrawingContext& context,
        wxSize& retImageSize, bool resetCache = false, const wxSize& parentSize = wxDefaultSize);

    /**
        Gets the original image size.
    */
    wxSize GetOriginalImageSize() const { return m_originalImageSize; }

    /**
        Sets the original image size.
    */
    void SetOriginalImageSize(const wxSize& sz) { m_originalImageSize = sz; }

    /// Can we show the image?
    bool CanShowImage() const { return (GetProperties().GetPropertyString(wxT("ShowImage")) == wxT("true")) && m_imageBlock.IsOk(); }

    /// Get the attributes from properties since we can't store them in
    /// the field itself. Unless we do, of course, and switch. No, for now,
    /// get the attributes when necessary or it could get messy.
    wxRichTextAttr GetAttributesFromProperties() const;

    /// Sets the image attributes as properties.
    void SetAttributesToProperties(const wxRichTextAttr& attr);

    /// Update the object's attributes to reflect whether an image is being displayed
    void UpdateAttributesForKindOfContent();

    /// An array of alternate, XML contents
    const wxArrayString& GetXMLContent() const { return m_xmlContent; }
    wxArrayString& GetXMLContent() { return m_xmlContent; }
    
    /// An array of alternate, XML content formats e.g. "svg" "mathml"
    const wxArrayString& GetXMLContentTypes() const { return m_xmlContentTypes; }
    wxArrayString& GetXMLContentTypes() { return m_xmlContentTypes; }

    /// Set XML for a given format
    void SetXML(const wxString& xml, const wxString& xmlType);

    /// Get XML for a given format
    wxString GetXML(const wxString& xmlType) const;

    /// Has XML type
    bool HasXMLType(const wxString& xmlType) const { return m_xmlContentTypes.Index(xmlType) != wxNOT_FOUND; }

    // JACS
    /**
        Gets the image state.
    */
    int GetImageState() const { return m_imageState; }

    /**
        Sets the image state.
    */
    void SetImageState(int state) { m_imageState = state; }

protected:

    wxRichTextImageBlock    m_imageBlock;
    wxBitmap                m_imageCache;
    wxSize                  m_originalImageSize;
    int                     m_imageState;

    // An array of alternate, XML contents
    wxArrayString           m_xmlContent;
    wxArrayString           m_xmlContentTypes;
};

/*
    @class wxRichTextImageFieldInfo

    Stores image info for passing to the drawing object properties dialog.
  
*/

class wxRichTextImageFieldInfo: public wxObject
{
DECLARE_CLASS(wxRichTextImageFieldInfo)

public: 
    wxRichTextImageFieldInfo() { Init(); }

    wxRichTextImageFieldInfo(const wxRichTextImageFieldInfo& info) { Copy(info); }
    wxRichTextImageFieldInfo(const wxRichTextSpecialObject& obj);

    void operator =(const wxRichTextImageFieldInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextImageFieldInfo& info) const { return Eq(info); }

    bool Eq(const wxRichTextImageFieldInfo& info) const;
    void Copy(const wxRichTextImageFieldInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyFrom(const wxRichTextSpecialObject& obj);

    // Copy info to the field object
    void CopyTo(wxRichTextField* field) const;

    void Init();

    /// Should the image be used to render the object in the editor?
    bool GetShowImage() const { return m_showImage; }
    void SetShowImage(bool b) { m_showImage = b; }

    /// Set and get the box attributes that we have to store separately since they
    /// can't be applied directly to the field
    const wxRichTextAttr& GetAttributes() const { return m_attr; }
    void SetAttributes(const wxRichTextAttr& attr) { m_attr = attr; }

    /// Set and get the advanced properties
    const wxRichTextProperties& GetProperties() const { return m_properties; }
    wxRichTextProperties& GetProperties() { return m_properties; }
    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }

    /// Convert to hex if not empty
    static wxString ConvertToHex(const wxString& str);

    /// Convert from hex if not empty
    static wxString ConvertFromHex(const wxString& hex);

    bool                    m_showImage;
    wxRichTextAttr          m_attr;
    wxRichTextProperties    m_properties;
};

#endif
    // wxHAVE_RICHTEXT2

#endif
    // _WX_RICHTEXTIMAGEFIELD_H_
