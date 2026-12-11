/////////////////////////////////////////////////////////////////////////////
// Name:        richtextlinkstyles.h
// Purpose:     Data structures for representing HTML/CSS link styles.
// Author:      Julian Smart
// Modified by: Julian Smart
// Created:     2016-10-20
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef WXRICHTEXTLINKSTYLES_H_
#define WXRICHTEXTLINKSTYLES_H_

#ifdef wxHAVE_RICHTEXT2

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxRichTextStyleSheet;
class wxRichTextHTMLAdvHandler;

/*!
    @class wxRichTextLinkStyleSelector
    A selector, i.e. Link, Visited, Hover, Active
 */
class wxRichTextLinkStyleSelector
{
public:

    enum { Mode_Default = 0, Mode_None = 1, Mode_Specified = 2 };

    wxRichTextLinkStyleSelector() { Init(); }

    wxRichTextLinkStyleSelector(const wxRichTextLinkStyleSelector& sel) { Copy(sel); }

    void Init();

    void Copy(const wxRichTextLinkStyleSelector& sel);

    void operator=(const wxRichTextLinkStyleSelector& sel) { Init(); Copy(sel); }
    bool operator==(const wxRichTextLinkStyleSelector& sel) const;

    /// Full attributes
    const wxRichTextAttr& GetAttr() const { return m_attr; }
    wxRichTextAttr& GetAttr() { return m_attr; }
    void SetAttr(const wxRichTextAttr& attr) { m_attr = attr; }

    /// Convert attributes to simplified attributes,
    /// optionally merging with simplified settings that
    /// don't have a correspondence in wxRichTextAttr.
    void FromAttr(const wxRichTextAttr& attr, bool merge = false);

    /// Convert to an attribute, which may contain other attributes,
    /// so keep those.
    void ToAttr(wxRichTextAttr& attr) const;

    // Basic attributes.
    // More info is given here than is encoded in wxRichTextAttr,
    // since standard HTML CSS writing doesn't output 'inherit'.
    // 'inherit' is necessary to specify the standard (default viewer)
    // link attribute for colour. I.e., take the colour from the text colour,
    // not from the link colour or no colour at all (making the text invisible).
    // Although, we could interpret 'no colour specified' as 'inherit' since we're
    // unlikely to want no colour. Similarly for underline. NO. Can't,
    // because we need 3 possibilities:
    // * Use default link colour for the viewer;
    // * Use the default text colour (usually black);
    // * Use a specified text colour.
    // So we need to combine the wxRichTextAttr selection with
    // the current mode.

    int         m_underliningMode;

    int         m_textColourMode;
    wxString    m_textColour;

    int         m_bgColourMode;
    wxString    m_bgColour;

    bool        m_bold;
    bool        m_italic;

    // Full attributes
    wxRichTextAttr  m_attr;

    wxString    m_additionalProperties;
};

WX_DECLARE_OBJARRAY(wxRichTextLinkStyleSelector, wxRichTextLinkStyleSelectorArray);

/*!
    @class wxRichTextLinkStyle
    A link style containing 4 selectors
 */
class wxRichTextLinkStyle
{
public:

    wxRichTextLinkStyle() { Init(); }

    wxRichTextLinkStyle(const wxRichTextLinkStyle& s) { Copy(s); }

    void Init();

    void operator=(const wxRichTextLinkStyle& s) { Copy(s); }
    bool operator==(const wxRichTextLinkStyle& s) const;

    void Copy(const wxRichTextLinkStyle& s);

    // Are all selectors the same?
    bool AllSelectorsSame() const;

    /// Style name
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    /// Is it enabled for writing?
    bool IsEnabled() const { return m_enabled; }
    void SetEnabled(bool b) { m_enabled = b; }

    /// Apply this link style only to these styles
    const wxString& GetApplyToStyles() const { return m_applyToStyles; }
    void SetApplyToStyles(const wxString& s) { m_applyToStyles = s; }

    /// Get the array of (4) selectors
    const wxRichTextLinkStyleSelectorArray& GetSelectors() const { return m_selectors; }
    wxRichTextLinkStyleSelectorArray& GetSelectors() { return m_selectors; }

    /// Apply this selector to all selectors
    void ApplyToAll(const wxRichTextLinkStyleSelector& sel);

    /// Write CSS for one character style, or anonymously if applyToStyles is empty.
    wxString WriteCSS(wxRichTextHTMLAdvHandler& htmlHandler, bool isAnonymous = false, bool isPara = false) const;
    //wxString WriteCSS(const wxArrayString& applyToStyles1, bool isPara = false) const;

    /// Put the properties in an array
    void GetSelectorProperties(const wxRichTextLinkStyleSelector& selector, wxRichTextHTMLAdvHandler& htmlHandler,
                    wxRichTextVariantArray& arr) const;

    /// Remove attributes we don't need to apply when reproducing the current attributes
    /// since character formatting is already present and applying e.g. font size reduction
    /// will erroneously modify the formatting again.
    static void RemoveUnnecessaryAttributesFromLinkStyle(wxRichTextAttr& attr);

#if 0
    /// Write CSS. extraApplicableStyles contains further character styles that
    /// this link style should be applied to.
    wxString WriteCSS(wxRichTextStyleSheet* sheet, const wxArrayString& extraApplicableStyles = wxArrayString()) const;
#endif
    /// Create from attributes
    bool CreateFromAttributes(const wxRichTextAttr& attr);

    wxRichTextLinkStyleSelectorArray    m_selectors;    // always has at least Value
    wxString                            m_name;
    wxString                            m_applyToStyles;
    bool                                m_enabled;
};

WX_DECLARE_OBJARRAY(wxRichTextLinkStyle, wxRichTextLinkStyleArray);


/*!
    @class wxRichTextLinkStyles

    Holds information about the link styles in a project.
  */

class wxRichTextLinkStyles
{
public: 
    wxRichTextLinkStyles() { Init(); }
    wxRichTextLinkStyles(const wxRichTextLinkStyles& styles) { Init(); Copy(styles); }
    ~wxRichTextLinkStyles() {}

    void Copy(const wxRichTextLinkStyles& styles);
    void Init();
    void operator=(const wxRichTextLinkStyles& styles) { Copy(styles); }
    bool operator==(const wxRichTextLinkStyles& styles) const;

    const wxRichTextLinkStyleArray& GetStyles() const { return m_styles; }
    wxRichTextLinkStyleArray& GetStyles() { return m_styles; }
    void SetStyles(const wxRichTextLinkStyleArray& styles) { m_styles = styles; }

    /// Gets all the style names
    wxArrayString GetStyleNames() const;

    /// Gets the overall project default style name, if any
    //const wxString& GetDefaultStyleName() { return m_defaultStyleName; }
    wxString GetDefaultStyleName() { return GetDefaultStyleWholeBook(); }
    //void SetDefaultStyleName(const wxString& name) { m_defaultStyleName = name; }

    /// The default style for cross-references
    wxString GetDefaultCrossReferenceStyleName() const { return GetDefaultStyleCrossReference(); }
    //void SetDefaultCrossReferenceStyleName(const wxString& name) { m_defaultCrossReferenceStyleName = name; }

    /// Adds a style
    void AddStyle(const wxRichTextLinkStyle& s) { m_styles.Add(s); }

    /// Finds the style index
    int FindStyle(const wxString& name) const;

    /// Finds the style index, even if disabled
    int FindStyleAny(const wxString& name) const;

    /// Resets all styles
    void ResetStyles();

    /// Adds default styles
    void InitStandardStyles();

    /// Clears styles
    void Clear() { m_styles.Clear(); /* m_selectedStyles.Clear(); */ }

    /// Returns the number of styles
    size_t GetCount() const { return m_styles.GetCount(); }

    /// Read/write
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

#if 0
    /// Write CSS. extraStyleSpec specifies extra style/link style associations, of the
    /// form "TOC Entry*:TOC Link Style;Normal:Normal Link Style;Default Link Style".
    /// We parse this and pass the relevant extra styles to the CSS generator
    wxString WriteCSS(wxRichTextStyleSheet* sheet, const wxString& extraStyleSpec);
#endif

    /// Attach link CSS to each relevant style
    bool AttachCSS(wxRichTextHTMLAdvHandler& htmlHandler, wxRichTextStyleSheet* sheet, const wxString& extraStyleSpec);

    /// Generate CSS for styles and also write the global default, if any
    bool FinalizeLinkStyles(wxRichTextHTMLAdvHandler& htmlHandler, wxRichTextStyleSheet* sheet, const wxString& defaultGlobalStyle, const wxString& extraStyleSpec);

    /// Is this character style associated with link information?
    bool IsCharacterStyleAssociatedWithLink(wxRichTextStyleSheet* sheet, const wxString& charStyle, const wxString& extraStyleSpec,
        wxString& linkStyle) const;

    /// Parse an extra style spec of the form "TOC Entry*:TOC Link Style;Normal:Normal Link Style;Default Link Style".
    /// This might be in a configuration option, for example.
    static bool ParseExtraStyleSpec(const wxString& extraStyleSpec, wxArrayString& styleNames, wxArrayString& linkStyleNames, wxString& defaultLinkStyle);

    /// Expand the styles in the style/link style mappings
    static bool ExpandStylePatterns(wxRichTextStyleSheet* sheet, const wxArrayString& stylesOriginal, const wxArrayString& linkStylesOriginal,
                wxArrayString& stylesExpanded, wxArrayString& linkStylesExpanded, wxArrayString& styleTypesExpanded);

    /// The default styles
    const wxRichTextProperties& GetDefaultStyles() const { return m_defaultStyles; }
    wxRichTextProperties& GetDefaultStyles() { return m_defaultStyles; }
    void SetDefaultStyles(const wxRichTextProperties& styles) { m_defaultStyles = styles; }

    /// The names of the default styles: not read/write, only initialised.
    const wxArrayString& GetDefaultStyleNames() const { return m_defaultStyleNames; }
    wxArrayString& GetDefaultStyleNames() { return m_defaultStyleNames; }
    void SetDefaultStyleNames(const wxArrayString& names) { m_defaultStyleNames = names; }

    /// Get the default link style for the given default link style kind
    wxString GetDefaultStyle(const wxString& name) const { return m_defaultStyles.GetPropertyString(name); }
    void SetDefaultStyle(const wxString& name, const wxString& value) { m_defaultStyles.SetProperty(name, value); }

    /// Convenience wrappers
    wxString GetDefaultStyleWholeBook() const { return GetDefaultStyle(wxT("Whole book")); }
    wxString GetDefaultStyleExternalLink() const { return GetDefaultStyle(wxT("External link")); }
    wxString GetDefaultStyleInternalLink() const { return GetDefaultStyle(wxT("Internal link")); }
    wxString GetDefaultStyleCrossReference() const { return GetDefaultStyle(wxT("Cross-reference")); }
    wxString GetDefaultStyleBibCitation() const { return GetDefaultStyle(wxT("Bibliographic citation")); }
    wxString GetDefaultStyleFootnoteCitation() const { return GetDefaultStyle(wxT("Footnote citation")); }
    wxString GetDefaultStyleFootnoteBacklink() const { return GetDefaultStyle(wxT("Footnote backlink")); }
    wxString GetDefaultStyleAlphabeticalIndex() const { return GetDefaultStyle(wxT("Alphabetical index")); }
    wxString GetDefaultStyleTableOfContents() const { return GetDefaultStyle(wxT("Table of contents")); }

    wxRichTextLinkStyleArray    m_styles;
    //wxString                    m_defaultStyleName;
    //wxString                    m_defaultCrossReferenceStyleName;

    // Stores the default styles
    wxRichTextProperties        m_defaultStyles;
    
    // The names of the default style 'variabes': not read/write, only initialised.
    wxArrayString               m_defaultStyleNames;
};

#endif
    // wxHAVE_RICHTEXT2

#endif
    // WXRICHTEXTLINKSTYLES_H_
