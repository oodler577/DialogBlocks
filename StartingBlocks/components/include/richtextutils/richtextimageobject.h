/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimageobject.h
// Purpose:     Image properties implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTIMAGEBJECT_H_
#define _WX_RICHTEXTIMAGEBJECT_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "richtextutils/richtextspecial.h"

WX_DECLARE_OBJARRAY(wxRichTextImageBlock, wxRichTextImageBlockArray);

/*!
    @class wxRichTextImageObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextImageObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextImageObjectTemplate)
public:
    wxRichTextImageObjectTemplate() { Init(); }
    wxRichTextImageObjectTemplate(const wxRichTextImageObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextImageObjectTemplate(*this); }

    void operator =(const wxRichTextImageObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextImageObjectTemplate& obj);

    void Init();

// Override these

    /// Create a special object of this kind at the given point in the control,
    /// applying the URL and maybe inserting other text and applying styles
    /// (e.g. applying for a footnote: insert an image with URL for this object,
    /// insert square brackets, apply a footnote source style, and position
    /// the cursor between the square brackets.
    virtual bool InsertSpecialObject(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj);

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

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

    /// Whether to show the property editor on left-click, instead of a URL dialog.
    virtual bool ShowPropertyEditorOnLeftClick(wxRichTextSpecialObject& WXUNUSED(obj)) { return false; }

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Picture")); }

protected:
};

/*
    @class wxRichTextImageInfo

    Stores image info for passing to image properties dialog.
  
*/

class wxRichTextImageInfo: public wxObject
{
DECLARE_CLASS(wxRichTextImageInfo)

public: 
    wxRichTextImageInfo() { Init(); }

    wxRichTextImageInfo(const wxRichTextImageInfo& info) { Copy(info); }
    wxRichTextImageInfo(const wxRichTextSpecialObject& obj);
    wxRichTextImageInfo(wxRichTextImage* image);

    void operator =(const wxRichTextImageInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextImageInfo& info) const { return Eq(info); }

    bool Eq(const wxRichTextImageInfo& info) const;
    void Copy(const wxRichTextImageInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyFrom(const wxRichTextSpecialObject& obj);

    // Copy info to the image object, translating from strings if necessary
    void CopyTo(wxRichTextImage* image) const;

    void Init();

    const wxString& GetLeftPadding() const { return m_leftPadding; }
    void SetLeftPadding(const wxString& padding) { m_leftPadding = padding; }

    const wxString& GetRightPadding() const { return m_rightPadding; }
    void SetRightPadding(const wxString& padding) { m_rightPadding = padding; }

    const wxString& GetTopPadding() const { return m_topPadding; }
    void SetTopPadding(const wxString& padding) { m_topPadding = padding; }

    const wxString& GetBottomPadding() const { return m_bottomPadding; }
    void SetBottomPadding(const wxString& padding) { m_bottomPadding = padding; }

    const wxString& GetAltText() const { return m_altText; }
    void SetAltText(const wxString& text) { m_altText = text; }

    const wxString& GetTitle() const { return m_title; }
    void SetTitle(const wxString& text) { m_title = text; }

    const wxString& GetURL() const { return m_url; }
    void SetURL(const wxString& url) { m_url = url; }

    const wxString& GetAlignment() const { return m_alignment; }
    void SetAlignment(const wxString& alignment) { m_alignment = alignment; }

    const wxString& GetWidth() const { return m_width; }
    void SetWidth(const wxString& width) { m_width = width; }

    const wxString& GetHeight() const { return m_height; }
    void SetHeight(const wxString& height) { m_height = height; }

    const wxString& GetMaxWidth() const { return m_maxWidth; }
    void SetMaxWidth(const wxString& width) { m_maxWidth = width; }

    const wxString& GetMaxHeight() const { return m_maxHeight; }
    void SetMaxHeight(const wxString& height) { m_maxHeight = height; }

    /// Original resolution of the image
    const wxSize& GetOriginalPixelSize() const { return m_originalPixelSize; }
    void SetOriginalPixelSize(const wxSize& sz) { m_originalPixelSize = sz; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetClass() const { return m_class; }
    void SetClass(const wxString& c) { m_class = c; }

    /// Names can be repeated in order to share images, but ids must be unique.
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    /// An SVG alternate for the image
    const wxString& GetSVG() const { return m_svg; }
    void SetSVG(const wxString& name) { m_svg = name; }

    /// Optional MathML content folder name (not actual content). Doesn't get written to object; only for passing to image functions.
    const wxString& GetMathML() const { return m_mathML; }
    void SetMathML(const wxString& name) { m_mathML = name; }

#ifdef wxHAVE_RICHTEXT2
    // For extra attributes and CSS properties
    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }
    const wxRichTextProperties& GetProperties() const { return m_properties; }
    wxRichTextProperties& GetProperties() { return m_properties; }
#endif

    /// Convert to tenths of a mm, percent, or pixels: used by older code
    /// without wxRTC2

    enum DimensionType { Dimension_None, Dimension_TenthsMM, Dimension_Percentage, Dimension_Pixels } ;

    static wxRichTextImageInfo::DimensionType ConvertStringToDimension(const wxString& str, int& value);

#ifdef wxHAVE_RICHTEXT2
    /// Has old-style dimensions
    bool HasOldDimensions() const;

    /// Blank out old-style dimensions
    void EmptyOldDimensions();

    /// Convert a dimension from a string
    static bool ConvertDimension(const wxString& str, wxTextAttrDimension& dim);

    /// Convert standard attributes from info-form, for translating old-style
    /// attributes such as dimensions to wxRTC2 attributes, which we do as a one-off
    static bool ConvertToStandardAttributes(const wxRichTextImageInfo& info, wxRichTextObject* obj);
    static bool ConvertToStandardAttributes(const wxRichTextImageInfo& info, wxRichTextAttr& attr);

    /// Convert info to properties
    static bool InfoToProperties(const wxRichTextImageInfo& info, wxRichTextProperties& properties, wxRichTextObject* obj);

    /// Convert info to properties
    bool InfoToProperties(wxRichTextProperties& properties, wxRichTextObject* obj) const;

    /// Convert properties to info. Take from object's URL if old-style properties still exist
    static bool PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextImageInfo& info, wxRichTextObject* obj);

    /// Convert properties to info. Take from object's URL if old-style properties still exist
    bool PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextObject* obj);
#endif

    // As strings, so we can include dimensions
    wxString        m_leftPadding;
    wxString        m_rightPadding;
    wxString        m_topPadding;
    wxString        m_bottomPadding;

    wxString        m_altText;
    wxString        m_title;
    wxString        m_url;
    wxString        m_alignment;

    wxString        m_width;
    wxString        m_height;
    wxString        m_maxWidth;
    wxString        m_maxHeight;

    wxString        m_x;
    wxString        m_y;
    wxString        m_anchor;

    wxString        m_name;
    wxString        m_class;

    wxString        m_svg;
    wxString        m_mathML;
    wxString        m_id;

    bool            m_preserveOriginalFormat;

#ifdef wxHAVE_RICHTEXT2
    // For extra attributes and CSS properties
    wxRichTextProperties m_properties;
#endif

    wxSize          m_originalPixelSize;
};

#endif
    // _WX_RICHTEXTIMAGEBJECT_H_
