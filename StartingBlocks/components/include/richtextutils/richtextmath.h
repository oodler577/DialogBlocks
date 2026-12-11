/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmath.h
// Purpose:     Math object implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#if 0

#ifndef _WX_RICHTEXTMATH_H_
#define _WX_RICHTEXTMATH_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "richtextutils/richtextspecial.h"

class wxRichTextImageInfo;

/*!
    @class wxRichTextMathObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextMathObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextMathObjectTemplate)
public:
    wxRichTextMathObjectTemplate() { Init(); }
    wxRichTextMathObjectTemplate(const wxRichTextMathObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextMathObjectTemplate(*this); }

    void operator =(const wxRichTextMathObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextMathObjectTemplate& obj);

    void Init();

// Override these

    /// Helper for creating a field/special object
    virtual wxRichTextObject* CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel() const { return wxString(_("Math")); }

protected:
};

/*
    @class wxRichTextMathInfo

    Stores image info for passing to the math object properties dialog.
  
*/

class wxRichTextMathInfo: public wxObject
{
DECLARE_CLASS(wxRichTextMathInfo)

public: 
    wxRichTextMathInfo() { Init(); }

    wxRichTextMathInfo(const wxRichTextMathInfo& info) { Copy(info); }
    wxRichTextMathInfo(const wxRichTextSpecialObject& obj);

    void operator =(const wxRichTextMathInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextMathInfo& info) const { return Eq(info); }

    bool Eq(const wxRichTextMathInfo& info) const;
    void Copy(const wxRichTextMathInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyTo(wxRichTextImageInfo& imageInfo) const;
    void CopyFrom(const wxRichTextSpecialObject& obj);

    // Copy info to the field object
    void CopyTo(wxRichTextField* field) const;

    void Init();

    const wxString& GetAltText() const { return m_altText; }
    void SetAltText(const wxString& text) { m_altText = text; }

    const wxString& GetURL() const { return m_url; }
    void SetURL(const wxString& url) { m_url = url; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetClass() const { return m_class; }
    void SetClass(const wxString& c) { m_class = c; }

    /// Names can be repeated in order to share images, but ids must be unique.
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    /// Should the image be used to render the object in the editor?
    bool GetShowImage() const { return m_showImage; }
    void SetShowImage(bool b) { m_showImage = b; }

    /// SVG content. Note that in the info object, this is the actual content.
    /// In the object properties, it is encoded in hex.
    const wxString& GetSVGContent() const { return m_svgContent; }
    void SetSVGContent(const wxString& svg) { m_svgContent = svg; }

    /// MathML content Note that in the info object, this is the actual content.
    /// In the object properties, it is encoded in hex.
    const wxString& GetMathMLContent() const { return m_mathMLContent; }
    void SetMathMLContent(const wxString& math) { m_mathMLContent = math; }

    /// Set and get the box attributes that we have to store separately since they
    /// can't be applied directly to the field
    const wxRichTextAttr& GetAttributes() const { return m_attr; }
    void SetAttributes(const wxRichTextAttr& attr) { m_attr = attr; }

    /// Convert to hex if not empty
    static wxString ConvertToHex(const wxString& str);

    /// Convert from hex if not empty
    static wxString ConvertFromHex(const wxString& hex);

    wxString        m_altText;
    wxString        m_url;

    wxString        m_name;
    wxString        m_class;

    wxString        m_svgContent;
    wxString        m_mathMLContent;
    wxString        m_id;

    bool            m_showImage;
    bool            m_preserveOriginalFormat;

    wxRichTextAttr  m_attr;
};

/**
    A field type that can manage be a fully-featured image field, or a text field, suitable
    for use with the math object that should display an image if available, or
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

    virtual wxString GetXMLNodeName() const { return wxT("image-field"); }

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
    void SetImageCache(const wxBitmap& bitmap) { m_imageCache = bitmap; m_originalImageSize = wxSize(bitmap.GetWidth(), bitmap.GetHeight()); }

    /**
        Resets the image cache.
    */
    void ResetImageCache() { m_imageCache = wxNullBitmap; m_originalImageSize = wxSize(-1, -1); }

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
    virtual bool LoadImageCache(wxDC& dc, bool resetCache = false, const wxSize& parentSize = wxDefaultSize);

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

protected:

    wxRichTextImageBlock    m_imageBlock;
    wxBitmap                m_imageCache;
    wxSize                  m_originalImageSize;
};


#endif
    // _WX_RICHTEXTMATH_H_

#endif
    // 0
    