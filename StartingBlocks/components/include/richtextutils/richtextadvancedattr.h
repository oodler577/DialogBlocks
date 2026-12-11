/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedattr.h
// Purpose:     wxRichTextAdvancedAttr class
// Author:      Julian Smart
// Modified by:
// Created:     2020-08-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDATTR_H_
#define _RICHTEXTADVANCEDATTR_H_

#if (wxCHECK_VERSION(2,9,0) || defined(wxHAVE_RICHTEXT2))
#define wxRICHTEXT_USE_ADVANCED_ATTRIBUTES 1
#else
#define wxRICHTEXT_USE_ADVANCED_ATTRIBUTES 0
#endif

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

// Advanced attributes that we couldn't fit in wxRichTextAttr;
// stored in an object or style's properties.

#define wxTEXT_ATTR_ADV_DROP_CAPS 0x00000001

#define wxTEXT_ATTR_ADV_DROP_CAPS_MODE_DROP_CAPS 0
#define wxTEXT_ATTR_ADV_DROP_CAPS_MODE_SMALL_CAPS 1

class wxRichTextAdvancedAttr
{
public:
    wxRichTextAdvancedAttr() { Init(); }
    wxRichTextAdvancedAttr(const wxRichTextAdvancedAttr& attr) { Copy(attr); }

    void Init();
    void Copy(const wxRichTextAdvancedAttr& attr);
    void operator=(const wxRichTextAdvancedAttr& attr) { Copy(attr); }
    bool operator==(const wxRichTextAdvancedAttr& attr) const;

    void CopyFrom(const wxRichTextProperties& properties);
    void CopyTo(wxRichTextProperties& properties) const;

    void CopyFrom(wxRichTextObject* obj) { CopyFrom(obj->GetProperties()); }
    void CopyTo(wxRichTextObject* obj) const { CopyTo(obj->GetProperties()); }

    // Partial equality test.  If @a weakTest is @true, attributes of this object do not
    // have to be present if those attributes of @a attr are present. If @a weakTest is
    // @false, the function will fail if an attribute is present in @a attr but not
    // in this object.
    bool EqPartial(const wxRichTextAdvancedAttr& attr, bool weakTest = true) const;

    // Merges the given attributes. If compareWith
    // is non-NULL, then it will be used to mask out those attributes that are the same in style
    // and compareWith, for situations where we don't want to explicitly set inherited attributes.
    bool Apply(const wxRichTextAdvancedAttr& style, const wxRichTextAdvancedAttr* compareWith = NULL);

    // Collects the attributes that are common to a range of content, building up a note of
    // which attributes are absent in some objects and which clash in some objects.
    void CollectCommonAttributes(const wxRichTextAdvancedAttr& attr, wxRichTextAdvancedAttr& clashingAttr, wxRichTextAdvancedAttr& absentAttr);

    // Removes the attributes
    bool RemoveStyle(const wxRichTextAdvancedAttr& style);

    // returns false if we have any attributes set, true otherwise
    bool IsDefault() const { return GetFlags() == 0; }

    long GetFlags() const { return m_flags; }
    void SetFlags(long flags) { m_flags = flags; }
    bool HasFlag(long flag) const { return (m_flags & flag) != 0; }
    void RemoveFlag(long flag) { m_flags &= ~flag; }
    void AddFlag(long flag) { m_flags |= flag; }

    bool IsCharacterStyle() const;
    bool IsParagraphStyle() const;
    bool IsBoxStyle() const;

    /// Is this property actually an advanced attribute?
    static bool IsAdvancedAttrProperty(const wxString& propName);

    bool HasDropCaps() const { return HasFlag(wxTEXT_ATTR_ADV_DROP_CAPS); }
    void SetDropCapsEnabled(bool b) { m_dropCapsEnabled = b; m_flags |= wxTEXT_ATTR_ADV_DROP_CAPS; }
    bool GetDropCapsEnabled() const { return m_dropCapsEnabled; }

    int         m_flags;

    bool        m_dropCapsEnabled;
    int         m_dropCapsMode;
    int         m_dropCapsWordCount;
    int         m_dropCapsLineCount;
    int         m_dropCapsCharCount;
    wxString    m_dropCapsSpaceToText;
    wxString    m_dropCapsCharacterStyle;
    wxString    m_dropCapsCustomCSS;
};

#endif
    // wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

#endif
    // _RICHTEXTADVANCEDATTR_H_
