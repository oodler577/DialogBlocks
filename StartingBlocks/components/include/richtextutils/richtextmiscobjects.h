/////////////////////////////////////////////////////////////////////////////
// Name:        richtextindexmiscobjects.h
// Purpose:     Various special objects for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTMISCOBJECTS_H_
#define _WX_RICHTEXTMISCOBJECTS_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextbufmanip.h"
#include "wx/dynarray.h"

class wxDataInputStream;
class wxDataOutputStream;
class wxInputStream;
class wxOutputStream;
class wxRichTextHRuleInfo;
class wxRichTextHTMLAdvHandler;

// Use in URL attribute instead of property
// #define USE_BOOKMARK_IN_URL_ATTRIBUTE 0

/*!
    @class wxRichTextBookmarkObjectTemplate

  Provides information about a bookmark object.
 */

class wxRichTextBookmarkObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextBookmarkObjectTemplate)
public:
    wxRichTextBookmarkObjectTemplate() { Init(); }
    wxRichTextBookmarkObjectTemplate(const wxRichTextBookmarkObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextBookmarkObjectTemplate(*this); }

    void operator =(const wxRichTextBookmarkObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextBookmarkObjectTemplate& obj);

    void Init();

// Override these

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

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Bookmark")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Sets the properties FieldLabel (and optionally FieldObjectNameOverride)
    /// so that wxRichTextFieldTypeSpecialObject can render the labels inside the field.
    /// Call this when the user has made edits that might affect the field label(s).
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Gets the default background colour for the field.
    /// YELLOW
    virtual wxColour GetDefaultColour() const { return wxColour(255, 255, 168); }
#endif

// NEW FUNCTIONS

    // Convenience function: create an image object containing bookmark
    static wxRichTextObject* AppendBookmark(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxString& bookmark);

    // Convenience function: create an image object containing bookmark
    static wxRichTextObject* InsertBookmark(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxString& bookmark, wxRichTextObject* inFrontOf = NULL);

protected:
};

/*!
    @class wxRichTextHRuleObjectTemplate

  Provides information about a bookmark object.
 */

class wxRichTextHRuleObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextHRuleObjectTemplate)
public:
    wxRichTextHRuleObjectTemplate() { Init(); }
    wxRichTextHRuleObjectTemplate(const wxRichTextHRuleObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextHRuleObjectTemplate(*this); }

    void operator =(const wxRichTextHRuleObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextHRuleObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Expand the content
    virtual bool Expand(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags);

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

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Rule")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Gets the default background colour for the field.
    /// PINK
    virtual wxColour GetDefaultColour() const { return wxColour(255, 211, 168); }
#endif

// NEW FUNCTIONS

    // Convenience function: create an image object containing hrule
    static bool AppendHRule(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxRichTextHRuleInfo& info);

protected:
};

/*
    @class wxRichTextHRuleInfo

    Stores image info for passing to the hrule dialog.
  
*/

class wxRichTextHRuleInfo: public wxObject
{
DECLARE_CLASS(wxRichTextHRuleInfo)

public:

    //enum { Style_Solid, Style_Shaded } Style;
    enum { Style_SolidBorder, Style_Shaded, Style_Default, Style_NoBorder, Style_DottedBorder, Style_DashedBorder, Style_DoubleBorder,
           Style_GrooveBorder, Style_RidgeBorder, Style_InsetBorder, Style_OutsetBorder } Style;
    enum { Alignment_Left, Alignment_Centre, Alignment_Right } Alignment;

    wxRichTextHRuleInfo() { Init(); }

    wxRichTextHRuleInfo(const wxRichTextHRuleInfo& info) { Copy(info); }
    wxRichTextHRuleInfo(const wxRichTextSpecialObject& obj);

    void operator =(const wxRichTextHRuleInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextHRuleInfo& info) const;

    void Copy(const wxRichTextHRuleInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;

#ifdef wxHAVE_RICHTEXT2
    // Copy information from a border object
    void Copy(const wxTextAttrBorder& border);
#endif

    void Init();

    const wxString& GetWidth() const { return m_width; }
    void SetWidth(const wxString& width) { m_width = width; }

    const wxString& GetBoxHeight() const { return m_boxHeight; }
    void SetBoxHeight(const wxString& height) { m_boxHeight = height; }

    /// The border thickness ('height' of an hrule border)
    const wxString& GetHeight() const { return m_height; }
    void SetHeight(const wxString& height) { m_height = height; }

    /// The border colour
    const wxString& GetColour() const { return m_colour; }
    void SetColour(const wxString& colour) { m_colour = colour; }

    const wxString& GetBackgroundColour() const { return m_backgroundColour; }
    void SetBackgroundColour(const wxString& colour) { m_backgroundColour = colour; }

    int GetAlignment() const { return m_alignment; }
    void SetAlignment(int alignment) { m_alignment = alignment; }

    int GetStyle() const { return m_style; }
    void SetStyle(int style) { m_style = style; }

    /// Custom CSS
    const wxString& GetCustomCSS() const { return m_customCSS; }
    void SetCustomCSS(const wxString& customCSS) { m_customCSS = customCSS; }

    /// CSS class
    const wxString& GetClass() const { return m_class; }
    void SetClass(const wxString& c) { m_class = c; }

    // As strings, so we can include dimensions
    wxString        m_width;
    wxString        m_height;
    wxString        m_boxHeight;
    wxString        m_colour;
    wxString        m_backgroundColour;
    int             m_alignment;
    int             m_style;
    wxString        m_customCSS;
    wxString        m_class;
};

/*!
    @class wxRichTextNonBreakingSpaceObjectTemplate

  Provides information about a non-breaking space.
 */

class wxRichTextNonBreakingSpaceObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextNonBreakingSpaceObjectTemplate)
public:
    wxRichTextNonBreakingSpaceObjectTemplate() { Init(); }
    wxRichTextNonBreakingSpaceObjectTemplate(const wxRichTextNonBreakingSpaceObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextNonBreakingSpaceObjectTemplate(*this); }

    void operator =(const wxRichTextNonBreakingSpaceObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextNonBreakingSpaceObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate text at the start of the object
    virtual wxString GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Non-Breaking Space")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Gets the default background colour for the field.
    /// WHITE
    virtual wxColour GetDefaultColour() const { return wxColour(255, 255, 255); }
#endif

// NEW FUNCTIONS

protected:
};

/*!
    @class wxRichTextNonBreakingHyphenObjectTemplate

  Provides information about a non-breaking hyphen.
 */

class wxRichTextNonBreakingHyphenObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextNonBreakingHyphenObjectTemplate)
public:
    wxRichTextNonBreakingHyphenObjectTemplate() { Init(); }
    wxRichTextNonBreakingHyphenObjectTemplate(const wxRichTextNonBreakingHyphenObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextNonBreakingHyphenObjectTemplate(*this); }

    void operator =(const wxRichTextNonBreakingHyphenObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextNonBreakingHyphenObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate text at the start of the object
    virtual wxString GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Non-Breaking Hyphen")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Gets the default background colour for the field.
    /// WHITE
    virtual wxColour GetDefaultColour() const { return wxColour(255, 255, 255); }
#endif

// NEW FUNCTIONS

protected:
};

/*!
    @class wxRichTextWordJoinerObjectTemplate

  Provides information about a word joiner.
 */

class wxRichTextWordJoinerObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextWordJoinerObjectTemplate)
public:
    wxRichTextWordJoinerObjectTemplate() { Init(); }
    wxRichTextWordJoinerObjectTemplate(const wxRichTextWordJoinerObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextWordJoinerObjectTemplate(*this); }

    void operator =(const wxRichTextWordJoinerObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextWordJoinerObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate text at the start of the object
    virtual wxString GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("Non-Breaking Space")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Gets the default background colour for the field.
    /// WHITE
    virtual wxColour GetDefaultColour() const { return wxColour(255, 255, 255); }
#endif

// NEW FUNCTIONS

protected:
};


#endif
    // _WX_RICHTEXTMISCOBJECTS_H_
