/////////////////////////////////////////////////////////////////////////////
// Name:        richtextproperties.h
// Purpose:     Stores properties for a document, section etc.
// Author:      Julian Smart
// Modified by: Julian Smart
// Created:     2012-08-08
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef WXRICHTEXTPROPERTIES_H_
#define WXRICHTEXTPROPERTIES_H_

//#include "wx/dynarray.h"
#include "wx/hashmap.h"
#include "propertyeditor/wbproperty.h"
#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextfootnotes.h"

class wxRichTextSequenceDefinitions;

/*!
 * @class wxRichTextElementInstance
 * A single instance of an element: consists of attribute/value pairs
 */
class wxRichTextElementInstance
{
public:

    wxRichTextElementInstance() { Init(); }

    wxRichTextElementInstance(const wxRichTextElementInstance& inst) { Copy(inst); }

    void Init();
    void Clear() { m_attributes.Clear(); }

    void Copy(const wxRichTextElementInstance& inst);

    void operator=(const wxRichTextElementInstance& inst) { Init(); Copy(inst); }
    bool operator==(const wxRichTextElementInstance& inst) const;

    const wxVariant& operator[](size_t i) const { return GetAttribute(i); }
    wxVariant& operator[](size_t i) { return GetAttribute(i); }

    void SetAttributeValue(const wxString& name, const wxString& value, const wxArrayString& choices = wxArrayString());
    void SetAttributeValue(const wxVariant& value);
    wxVariant GetAttributeValue(const wxString& name) const;

    size_t GetCount() const { return m_attributes.GetCount(); }
    const wxVariant& GetAttribute(size_t i) const { return m_attributes.GetProperty((int) i)->GetVariant(); }
    wxVariant& GetAttribute(size_t i) { return m_attributes.GetProperty((int) i)->GetVariant(); }

    bool RemoveAttribute(size_t i);

    wbProperty* GetProperty(int i) const { return m_attributes.GetProperty(i); }

    wxVariant* FindAttribute(const wxString& name) const;
    wxVariant* FindOrCreateAttribute(const wxString& name);

    wbProperties& GetProperties() { return m_attributes; }
    const wbProperties& GetProperties() const { return m_attributes; }

protected:

    wbProperties m_attributes;
};

WX_DECLARE_OBJARRAY(wxRichTextElementInstance, wxRichTextElementInstanceArray);

/*!
 * @class wxRichTextElement
 * A named element, with one or more instances
 */
class wxRichTextElement
{
public:

    wxRichTextElement(const wxString& name = wxEmptyString) { Init(); m_name = name; }

    wxRichTextElement(const wxRichTextElement& element) { Copy(element); }

    void Init();

    void operator=(const wxRichTextElement& element) { Copy(element); }
    bool operator==(const wxRichTextElement& element) const;

    /// Create at least one instance
    void InitializeInstances();

    /// Get default value (Value of first instance)
    wxString GetDefaultValue() const;

    /// Get all non-empty values
    wxArrayString GetValues() const;

    /// Get combined string value from all instances
    wxString GetCombinedValue(const wxString& separator = wxT(","), bool useAnd = true) const;

    /// Get the variant corresponding to the default value
    wxVariant* GetDefaultValueVariant();

    /// Set default value (Value of first instance)
    void SetDefaultValue(const wxString& value);

    /// Get the first attribute matching this name
    wxString GetAttributeValue(const wxString& name) const;

    /// Set the first instance's attribute
    void SetAttributeValue(const wxString& name, const wxString& value);
    void SetAttributeValue(const wxVariant& value);

    void Clear() { m_instances.Clear(); }

    void Copy(const wxRichTextElement& element);

    size_t GetCount() const { return m_instances.GetCount(); }
    const wxRichTextElementInstance& GetInstance(size_t i) const { return m_instances[i]; }
    wxRichTextElementInstance& GetInstance(size_t i) { return m_instances[i]; }

    void AddInstance(const wxRichTextElementInstance& instance);
    bool RemoveInstance(size_t i);

    /// Actual element name
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    /// Display name
    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    bool IsEnabled() const { return m_enabled; }
    void Enable(bool enable) { m_enabled = enable; }

    bool IsEmpty() const { return m_instances.GetCount() == 0 || GetDefaultValue().IsEmpty(); }

protected:

    wxRichTextElementInstanceArray  m_instances;    // always has at least Value
    wxString                m_name;         // actual element name
    wxString                m_displayName;  // display name
    bool                    m_enabled;
};

WX_DEFINE_ARRAY_PTR(wxRichTextElement*, wxRichTextElementPtrArray);

WX_DECLARE_OBJARRAY(wxRichTextElement, wxRichTextElementArray);

/*!
 * @class wxRichTextDocumentDetailedProperties
 * A class for managing a number of elements (properties).
 */

class wxXmlNode;

class wxRichTextDocumentDetailedProperties
{
public:
    wxRichTextDocumentDetailedProperties() {}
    virtual ~wxRichTextDocumentDetailedProperties() {}
    wxRichTextDocumentDetailedProperties(const wxRichTextDocumentDetailedProperties& props) { Copy(props); }

    void Copy(const wxRichTextDocumentDetailedProperties& props) { m_elements = props.m_elements; }
    void operator=(const wxRichTextDocumentDetailedProperties& props) { Copy(props); }
    bool operator==(const wxRichTextDocumentDetailedProperties& props) const;

    const wxRichTextElementArray& GetProperties() const { return m_elements; }
    wxRichTextElementArray& GetProperties() { return m_elements; }

    void Clear() { m_elements.Clear(); }

    wxRichTextElement* FindElement(const wxString& name) const;
    wxRichTextElement* FindOrCreateElement(const wxString& name);

    /// Get the simple string value
    wxString GetValue(const wxString& name, const wxString& propName = wxT("Value")) const;

    /// Set the simple string value
    void SetValue(const wxString& name, const wxString& value, const wxString& propName = wxT("Value"));

    /// Set the variant value
    void SetValue(const wxVariant& value, const wxString& propName = wxT("Value"));

    wxRichTextElementArray  m_elements;
};

/*
 * Specification of page and document properties
 */

class wxRichTextDocumentProperties
{
public:

    wxRichTextDocumentProperties() { Init(); }
    wxRichTextDocumentProperties(const wxRichTextDocumentProperties& properties) { Init(); Copy(properties); }

    void Init();
    void Copy(const wxRichTextDocumentProperties& properties);
    void operator=(const wxRichTextDocumentProperties& properties) { Copy(properties); }
    bool operator==(const wxRichTextDocumentProperties& properties) const;

    // Properties may contain extra information not handled by simple strings
    const wxRichTextDocumentDetailedProperties& GetDetailedProperties() const { return m_detailedProperties; }
    wxRichTextDocumentDetailedProperties& GetDetailedProperties() { return m_detailedProperties; }
    void SetDetailedProperties(const wxRichTextDocumentDetailedProperties& properties) { m_detailedProperties = properties; }

    // Get paper size in cm
    bool GetPaperSize(float& width, float& height) const;

    // Get content size once page margins are taken into account
    bool GetContentSize(float& width, float& height) const;

    /// Parse properties from an XML document
    bool ParseDOCXDocumentProperties(wxXmlNode* parent);
  
    /// Parse custom properties.
    /// Pass the <Properties> top node of the custom.xml file.
    bool ParseDOCXCustomDocumentProperties(wxXmlNode* parent);
    bool ParseODTCustomDocumentProperties(wxXmlNode* parent);

    // Page margins. Dimensions in mm
    bool        m_hasPageMargins;
    int         m_pageMarginLeft;
    int         m_pageMarginRight;
    int         m_pageMarginTop;
    int         m_pageMarginBottom;

    // Header and footer
    bool        m_hasHeader;
    bool        m_hasFooter;
    wxString    m_headerText;
    wxString    m_footerText;
    wxString    m_headerStyle;
    wxString    m_footerStyle;

    // Default style
    wxString    m_defaultStyle;

    // Generator
    wxString    m_generator;

    // Language
    wxString    m_language;

    // Author
    wxString    m_author;

    // Title
    wxString    m_title;

    // Subject
    wxString    m_subject;

    // Description
    wxString    m_description;

    // Comma-separated keywords
    wxString    m_keywords;

    // --- NEW 2020-04-18 below

    // Project notes (different from description)
    wxString    m_notes;

    // Initial author of the document
    wxString    m_originalCreator;

    // Last modified by
    wxString    m_lastModifiedBy;

    // The date on which the project was created.
    wxString    m_createdDate;

    // The date on which the project was last modified.
    wxString    m_lastModifiedDate;

    // Document version number: user defined and edited
    wxString    m_documentVersion;

    // Tags
    wxString    m_tags;

    // --- NEW 2020-04-18 above

    // Paper size
    wxPaperSize m_paperSize;

    // Customer paper width in tenths of a mm
    int         m_customPaperWidth;

    // Customer paper height in tenths of a mm
    int         m_customPaperHeight;

    // Whether to mirror the margins
    bool        m_mirrorMargins;

    // Properties may contain extra information not handled by simple strings
    wxRichTextDocumentDetailedProperties    m_detailedProperties;
};

// Experimental

#ifdef wxHAVE_RICHTEXT2

/*!
    @class wxRichTextHeaderFooterStyle
    Specification of header and footer properties.
 */

class wxRichTextHeaderFooterStyle
{
public:
    wxRichTextHeaderFooterStyle() { Init(); }
    wxRichTextHeaderFooterStyle(const wxRichTextHeaderFooterStyle& style) { Copy(style); }

    void Init();
    void Copy(const wxRichTextHeaderFooterStyle& style);
    void operator=(const wxRichTextHeaderFooterStyle& style) { Copy(style); }
    bool operator==(const wxRichTextHeaderFooterStyle& style) const;

    const wxRichTextAttr& GetAttr() const { return m_attr; }
    wxRichTextAttr& GetAttr() { return m_attr; }
    void SetAttr(const wxRichTextAttr& attr) { m_attr = attr; }

    bool GetEnabled() const { return m_enabled; }
    void SetEnabled(bool b) { m_enabled = b; }

    bool GetAutoFitHeight() const { return m_autoFitHeight; }
    void SetAutoFitHeight(bool b) { m_autoFitHeight = b; }

    /// The same header/footer for first and subsequent pages. If @false, the first page header/footer is different.
    bool GetSameFirst() const { return m_sameFirst; }
    void SetSameFirst(bool b) { m_sameFirst = b; }

    /// The same header/footer for left and right pages. If @false, the left and right page header/footers are different.
    bool GetSameLeftRight() const { return m_sameLeftRight; }
    void SetSameLeftRight(bool b) { m_sameLeftRight = b; }

    wxRichTextAttr  m_attr;
    bool            m_autoFitHeight;
    bool            m_enabled;

    /// The same header/footer for first and subsequent pages. If @false, the first page header/footer is different.
    bool            m_sameFirst;

    /// The same header/footer for left and right pages. If @false, the left and right page header/footers are different.
    bool            m_sameLeftRight;
};

/*!
    @class wxRichTextPageLayoutStyle
    Specification of page layout properties.
 */

class wxRichTextPageLayoutStyle: public wxObject
{
public:

    enum { LayoutMode_RightAndLeft, LayoutMode_Mirrored, LayoutMode_OnlyRight, LayoutMode_OnlyLeft };

    wxRichTextPageLayoutStyle() { Init(); }
    wxRichTextPageLayoutStyle(const wxRichTextPageLayoutStyle& style) { Init(); Copy(style); }

    void Init();
    void Copy(const wxRichTextPageLayoutStyle& style);
    void operator=(const wxRichTextPageLayoutStyle& style) { Copy(style); }
    bool operator==(const wxRichTextPageLayoutStyle& style) const;
    bool EqExceptName(const wxRichTextPageLayoutStyle& style) const;

    /// Get paper size in cm
    bool GetPaperSize(float& width, float& height) const;

    /// Get content size once page margins are taken into account
    bool GetContentSize(float& width, float& height) const;

    /// Paper size.
    wxPaperSize GetPaperSize() const { return m_paperSize; }
    void SetPaperSize(wxPaperSize sz) { m_paperSize = sz; }

    /// Paper size name, in case the size id is not available.
    const wxString& GetPaperSizeName() const { return m_paperSizeName; }
    void SetPaperSizeName(const wxString& name) { m_paperSizeName = name; }

    /// May be undefined, in which case paper size will be used.
    const wxRichTextAttr& GetPageSize() const { return m_pageSize; }
    wxRichTextAttr& GetPageSize() { return m_pageSize; }
    void SetPageSize(const wxRichTextAttr& sz) { m_pageSize = sz; }

    /// Get a string with the dimension in cm
    static wxString GetCm(const wxTextAttrDimension& dim, const wxString& defaultValue = wxT("2cm"));

    /// The style name
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// The page layout mode: mirrored, both pages etc.
    int GetLayoutMode() const { return m_layoutMode; }
    void SetLayoutMode(int mode) { m_layoutMode = mode; }

    /// Whether register-true should be active for this page style (text aligning on both sides of the paper)
    bool GetRegisterTrue() const { return m_registerTrue; }
    void SetRegisterTrue(bool b) { m_registerTrue = b; }

    /// Register-true paragraph style
    const wxString& GetRegisterTrueParagraphStyle() const { return m_registerTrueParagraphStyle; }
    void SetRegisterTrueParagraphStyle(const wxString& s) { m_registerTrueParagraphStyle = s; }

    /// Numbering style. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetNumberingStyle() const { return m_numberingStyle; }
    void SetNumberingStyle(int style) { m_numberingStyle = style; }

    /// Footnote nmbering style. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetFootnoteNumberingStyle() const { return m_footnoteNumberingStyle; }
    void SetFootnoteNumberingStyle(int style) { m_footnoteNumberingStyle = style; }

    /// Endnote nmbering style. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetEndnoteNumberingStyle() const { return m_endnoteNumberingStyle; }
    void SetEndnoteNumberingStyle(int style) { m_endnoteNumberingStyle = style; }

    /// Page start number. Strictly speaking, this is specified in the paragraph style not page style (in ODT at least),
    /// but if all page styles are unique (not shared), then we can store it here and output it as appropriate.
    int GetStartNumber() const { return m_startNumber; }
    void SetStartNumber(int startNumber) { m_startNumber = startNumber; }
    
    bool GetSpecifyStartNumber() const { return m_specifyStartNumber; }
    void SetSpecifyStartNumber(bool b) { m_specifyStartNumber = b; }

    /// The header style
    const wxRichTextHeaderFooterStyle& GetHeaderStyle() const { return m_headerStyle; }
    wxRichTextHeaderFooterStyle& GetHeaderStyle() { return m_headerStyle; }
    void SetHeaderStyle(const wxRichTextHeaderFooterStyle& style) { m_headerStyle = style; }

    /// The footer style
    const wxRichTextHeaderFooterStyle& GetFooterStyle() const { return m_footerStyle; }
    wxRichTextHeaderFooterStyle& GetFooterStyle() { return m_footerStyle; }
    void SetFooterStyle(const wxRichTextHeaderFooterStyle& style) { m_footerStyle = style; }

public:
    /// Paper size.
    wxPaperSize     m_paperSize;

    /// The paper size name, in case the size ID above is not available.
    wxString        m_paperSizeName;

    /// May be undefined, in which case paper size will be used.
    wxRichTextAttr  m_pageSize;

    /// The style name
    wxString        m_name;

    /// Whether to mirror margins
    //bool            m_mirrorMargins;

    /// The page layout mode
    int             m_layoutMode;

    /// Numbering style. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int             m_numberingStyle;

    /// Whether register-true should be active for this page style (text aligning on both sides of the paper)
    bool            m_registerTrue;

    /// Register-true paragraph style
    wxString        m_registerTrueParagraphStyle;

    /// Page start number. Strictly speaking, this is specified in the paragraph style not page style (in ODT at least),
    /// but if all page styles are unique (not shared), then we can store it here and output it as appropriate.
    int             m_startNumber;
    bool            m_specifyStartNumber;

	// Footnote numbering style
	int				m_footnoteNumberingStyle;
	
	// Endnote numbering style
	int				m_endnoteNumberingStyle;

    /// The header style
    wxRichTextHeaderFooterStyle m_headerStyle;

    /// The footer style
    wxRichTextHeaderFooterStyle m_footerStyle;
};

WX_DECLARE_OBJARRAY(wxRichTextPageLayoutStyle, wxRichTextPageLayoutStyleArray);

/*!
    @class wxRichTextMasterPageStyle
    Specification of page properties, including header and footer content, separately
    from the page layout
 */

class wxRichTextMasterPageStyle: public wxObject
{
public:

    wxRichTextMasterPageStyle() { Init(); }
    wxRichTextMasterPageStyle(const wxRichTextMasterPageStyle& style) { Init(); Copy(style); }

    void Init();
    void Copy(const wxRichTextMasterPageStyle& style);
    void operator=(const wxRichTextMasterPageStyle& style) { Copy(style); }
    bool operator==(const wxRichTextMasterPageStyle& style) const;

    const wxRichTextBuffer& GetHeader() const { return m_header; }
    wxRichTextBuffer& GetHeader() { return m_header; }
    void SetHeader(const wxRichTextBuffer& buffer);

    const wxRichTextBuffer& GetHeaderFirstPage() const { return m_headerFirstPage; }
    wxRichTextBuffer& GetHeaderFirstPage() { return m_headerFirstPage; }
    void SetHeaderFirstPage(const wxRichTextBuffer& buffer);

    const wxRichTextBuffer& GetHeaderLeftPage() const { return m_headerLeftPage; }
    wxRichTextBuffer& GetHeaderLeftPage() { return m_headerLeftPage; }
    void SetHeaderLeftPage(const wxRichTextBuffer& buffer);

    const wxRichTextBuffer& GetFooter() const { return m_footer; }
    wxRichTextBuffer& GetFooter() { return m_footer; }
    void SetFooter(const wxRichTextBuffer& buffer);

    const wxRichTextBuffer& GetFooterFirstPage() const { return m_footerFirstPage; }
    wxRichTextBuffer& GetFooterFirstPage() { return m_footerFirstPage; }
    void SetFooterFirstPage(const wxRichTextBuffer& bufferFirstPage);

    const wxRichTextBuffer& GetFooterLeftPage() const { return m_footerLeftPage; }
    wxRichTextBuffer& GetFooterLeftPage() { return m_footerLeftPage; }
    void SetFooterLeftPage(const wxRichTextBuffer& buffer);

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetNextStyleName() const { return m_nextStyleName; }
    void SetNextStyleName(const wxString& name) { m_nextStyleName = name; }

    const wxString& GetPageLayoutName() const { return m_pageLayoutName; }
    void SetPageLayoutName(const wxString& name) { m_pageLayoutName = name; }

public:
    wxRichTextBuffer    m_header;
    wxRichTextBuffer    m_headerFirstPage;
    wxRichTextBuffer    m_headerLeftPage;
    wxRichTextBuffer    m_footer;
    wxRichTextBuffer    m_footerFirstPage;
    wxRichTextBuffer    m_footerLeftPage;
    wxString            m_name;
    wxString            m_nextStyleName;
    wxString            m_pageLayoutName;
};

WX_DECLARE_OBJARRAY(wxRichTextMasterPageStyle, wxRichTextMasterPageStyleArray);

/*!
    @class wxRichTextSectionStyle
    OpenDocument section style.
 */

class wxRichTextSectionStyle: public wxObject
{
public:

    wxRichTextSectionStyle() { Init(); }
    wxRichTextSectionStyle(const wxRichTextSectionStyle& style) { Init(); Copy(style); }

    void Init();
    void Copy(const wxRichTextSectionStyle& style);
    void operator=(const wxRichTextSectionStyle& style) { Copy(style); }
    bool operator==(const wxRichTextSectionStyle& style) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    int GetColumnCount() const { return m_columnCount; }
    void SetColumnCount(int c) { m_columnCount = c; }

    int GetColumnGap() const { return m_columnGap; }
    void SetColumnGap(int gap) { m_columnGap = gap; }

public:

    wxString            m_name;
    int                 m_columnCount;
    int                 m_columnGap; // tenths of mm
};

WX_DECLARE_OBJARRAY(wxRichTextSectionStyle, wxRichTextSectionStyleArray);

/*!
    @class wxRichTextOutlineStyleItem
    A level in an ODT outline style, used for formatting chapter headings.
    There is only one outline style per document, called "Outline".
 */

class wxRichTextOutlineStyleItem: public wxObject
{
public:

    wxRichTextOutlineStyleItem() { Init(); }
    wxRichTextOutlineStyleItem(const wxRichTextOutlineStyleItem& item) { Init(); Copy(item); }

    void Init();
    void Copy(const wxRichTextOutlineStyleItem& item);
    void operator=(const wxRichTextOutlineStyleItem& item) { Copy(item); }
    bool operator==(const wxRichTextOutlineStyleItem& item) const;

public:

    wxString            m_paragraphStyle;
    wxString            m_characterStyle;
    int                 m_level;
    int                 m_startAt;
    int                 m_showSubLevels;
    int                 m_numberingStyle; // as per bullet style
    wxString            m_separatorBefore;
    wxString            m_separatorAfter;
};

WX_DECLARE_OBJARRAY(wxRichTextOutlineStyleItem, wxRichTextOutlineStyleItemArray);

/*!
    @class wxRichTextOutlineStyle
    An ODT outline style is used for formatting chapter headings.
    There is only one outline style per document, called "Outline",
    but we'll implement the possibility of multiple styles just in case
    we find a need for them.
 */

class wxRichTextOutlineStyle: public wxObject
{
public:

    wxRichTextOutlineStyle() { Init(); }
    wxRichTextOutlineStyle(const wxRichTextOutlineStyle& style) { Init(); Copy(style); }

    void Init();
    void Copy(const wxRichTextOutlineStyle& style);
    void operator=(const wxRichTextOutlineStyle& style) { Copy(style); }
    bool operator==(const wxRichTextOutlineStyle& style) const;

    const wxRichTextOutlineStyleItemArray& GetItems() const { return m_items; }
    wxRichTextOutlineStyleItemArray& GetItems() { return m_items; }

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// For a given paragraph style, find a level defined by this outline style, or
    /// return -1.
    int FindLevelForStyle(const wxString& styleName) const;

    /// Apply numbering to the attributes as bullet attributes
    bool ApplyNumbering(wxRichTextAttr& attr, int level, wxArrayInt& levels) const;

    /// Remove numbering
    bool RemoveNumbering(wxRichTextAttr& attr) const;

    /// Renumber headings or remove numbering, optionally resetting sequence counters
    int RenumberHeadings(wxRichTextBuffer& buffer, wxArrayInt& levels, bool applyNumbering, wxRichTextSequenceDefinitions* sequences = NULL);

    /// Format the number for the given level
    wxString FormatNumber(wxArrayInt& levels, int level) const;

    /// Initialise levels for use with RenumberHeadings
    static void InitLevels(wxArrayInt& levels);

public:
    wxRichTextOutlineStyleItemArray m_items;
    wxString                        m_name;
};

WX_DECLARE_OBJARRAY(wxRichTextOutlineStyle, wxRichTextOutlineStyleArray);

/*!
    @class wxRichTextOutlineStyles
    A collection of outline styles. Normally there is only one.
 */

class wxRichTextOutlineStyles
{
public:

    wxRichTextOutlineStyles() { Init(); }
    wxRichTextOutlineStyles(const wxRichTextOutlineStyles& styles) { Init(); Copy(styles); }

    void Init();
    void Copy(const wxRichTextOutlineStyles& styles);
    void operator=(const wxRichTextOutlineStyles& styles) { Copy(styles); }
    bool operator==(const wxRichTextOutlineStyles& styles) const;

    const wxRichTextOutlineStyleArray& GetStyles() const { return m_styles; }
    wxRichTextOutlineStyleArray& GetStyles() { return m_styles; }

    /// Whether the outline is written for ODT (not currently used)
    void SetEnableODT(bool b) { m_enableODT = b; }
    bool GetEnableODT() const { return m_enableODT; }

    /// Whether auto heading numbering is performed in the UI
    void SetEnableAutoNumbering(bool b) { m_enableAutoNumbering = b; }
    bool GetEnableAutoNumbering() const { return m_enableAutoNumbering; }

    /// Whether to automatically update all heading numbers (before compile)
    void SetEnableAutoUpdateNumbering(bool b) { m_enableAutoUpdateNumbering = b; }
    bool GetEnableAutoUpdateNumbering() const { return m_enableAutoUpdateNumbering; }

    size_t GetCount() const { return GetStyles().GetCount(); }

    int AddOutlineStyle(const wxRichTextOutlineStyle& style);
    int FindOutlineStyleIndex(const wxString& name) const;
    wxRichTextOutlineStyle* FindOutlineStyle(const wxString& name) const;
    void ClearOutlineStyles() { m_styles.Clear();  }

    bool AddDefaultOutlineStyleIfNecessary();

    /// For a given paragraph style, find a level defined by this outline style, or
    /// return -1.
    int FindLevelForStyle(const wxString& styleName) const;

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

public:
    wxRichTextOutlineStyleArray m_styles;
    
    bool                        m_enableODT;
    bool                        m_enableAutoNumbering;
    bool                        m_enableAutoUpdateNumbering;
};

/*!
    @class wxRichTextSequenceDefinition

    Holds information about a sequence such as an illustration caption number.
  */

class wxRichTextSequenceDefinition
{
public: 
    wxRichTextSequenceDefinition(const wxString& name = wxEmptyString) { Init(); m_name = name; m_label = name; }
    wxRichTextSequenceDefinition(const wxRichTextSequenceDefinition& def) { Init(); Copy(def); }
    ~wxRichTextSequenceDefinition() {}

    void Copy(const wxRichTextSequenceDefinition& def);
    void Init();
    void operator=(const wxRichTextSequenceDefinition& def) { Copy(def); }
    bool operator==(const wxRichTextSequenceDefinition& def) const;

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    wxString        m_name;
    wxString        m_label; // actual label to insert if automatically inserting a caption, etc.
    int             m_value;
    int             m_numberingStyle; // as per bullet style
    int             m_restartAtLevel; // -1 for never restart
    bool            m_showChapterNumbering;
    wxString        m_chapterNumberSeparator; // between chapter numbering and sequence number, usually "."
    wxString        m_separator; // between number and caption
    wxString        m_paragraphStyle; // for caption
    wxString        m_figureParagraphStyle; // for caption
    wxString        m_boxParagraphStyle; // paragraph style for container of the new box
    wxString        m_boxStyle;   // Optional style to apply to the surrounding box
    wxString        m_imageStyle; // Optional style to apply to the image
    bool            m_insertBox;  // Optionally insert box
    int             m_position; // 0: above, 1: below. Acts as a default for the caption dialog.
};

WX_DECLARE_OBJARRAY(wxRichTextSequenceDefinition, wxRichTextSequenceDefinitionArray);

/*!
    @class wxRichTextSequenceDefinitions

    Holds information about the sequences in a project.
  */

class wxRichTextSequenceDefinitions
{
public: 
    wxRichTextSequenceDefinitions() { Init(); }
    wxRichTextSequenceDefinitions(const wxRichTextSequenceDefinitions& defs) { Init(); Copy(defs); }
    ~wxRichTextSequenceDefinitions() {}

    void Copy(const wxRichTextSequenceDefinitions& defs);
    void Init();
    void operator=(const wxRichTextSequenceDefinitions& defs) { Copy(defs); }
    bool operator==(const wxRichTextSequenceDefinitions& defs) const;

    const wxRichTextSequenceDefinitionArray& GetDefinitions() const { return m_definitions; }
    wxRichTextSequenceDefinitionArray& GetDefinitions() { return m_definitions; }
    void SetDefinitions(const wxRichTextSequenceDefinitionArray& defs) { m_definitions = defs; }

    /// Gets all the definition names
    wxArrayString GetCategoryNames() const;

    /// Adds a definition
    void AddDefinition(const wxRichTextSequenceDefinition& def) { m_definitions.Add(def); }

    /// Merges definitions with this one
    void MergeDefinitions(const wxRichTextSequenceDefinitions& defs);

    /// Finds the definition index
    int FindDefinition(const wxString& name) const;

    /// Resets all definitions
    void ResetDefinitions();

    /// Adds default definitions
    void InitStandardDefinitions();

    /// Clears definitions
    void Clear() { m_definitions.Clear(); }

    /// Returns the number of definitions
    size_t GetCount() const { return m_definitions.GetCount(); }

    /// Read/write
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    wxRichTextSequenceDefinitionArray   m_definitions;
};

/*!
    @class wxRichTextMiscStyle

    Holds information about an arbitrary string/style that may be needed during parsing or exporting.
  */

class wxRichTextMiscStyle
{
public: 
    wxRichTextMiscStyle(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    wxRichTextMiscStyle(const wxRichTextMiscStyle& def) { Init(); Copy(def); }
    ~wxRichTextMiscStyle() {}

    void Copy(const wxRichTextMiscStyle& def);
    void Init() {}
    void operator=(const wxRichTextMiscStyle& def) { Copy(def); }
    bool operator==(const wxRichTextMiscStyle& def) const;

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetType(const wxString& type) { m_type = type; }
    const wxString& GetType() const { return m_type; }

    void SetValue(const wxString& value) { m_value = value; }
    const wxString& GetValue() const { return m_value; }

    wxString        m_name;
    wxString        m_type;
    wxString        m_value;
};

WX_DECLARE_OBJARRAY(wxRichTextMiscStyle, wxRichTextMiscStyleArray);

/*!
    @class wxRichTextMiscStyles

    Holds information about arbitrary styles, such as date formatting strings.
  */

class wxRichTextMiscStyles
{
public: 
    wxRichTextMiscStyles() { Init(); }
    wxRichTextMiscStyles(const wxRichTextMiscStyles& defs) { Init(); Copy(defs); }
    ~wxRichTextMiscStyles() {}

    void Copy(const wxRichTextMiscStyles& defs);
    void Init() {}
    void operator=(const wxRichTextMiscStyles& defs) { Copy(defs); }
    bool operator==(const wxRichTextMiscStyles& defs) const;

    const wxRichTextMiscStyleArray& GetDefinitions() const { return m_definitions; }
    wxRichTextMiscStyleArray& GetDefinitions() { return m_definitions; }
    void SetDefinitions(const wxRichTextMiscStyleArray& defs) { m_definitions = defs; }

    /// Adds a definition
    void AddDefinition(const wxRichTextMiscStyle& def) { m_definitions.Add(def); }

    /// Finds a definition by name
    int FindDefinition(const wxString& name) const;

    /// Clears definitions
    void Clear() { m_definitions.Clear(); }

    /// Returns the number of definitions
    size_t GetCount() const { return m_definitions.GetCount(); }

    wxRichTextMiscStyleArray   m_definitions;
};

/*!
    @class wxRichTextExtraStyles
    Specification of further styles, such as page layout and master page styles.
 */

class wxRichTextExtraStyles: public wxObject
{
public:

    wxRichTextExtraStyles() { Init(); }
    wxRichTextExtraStyles(const wxRichTextExtraStyles& styles) { Init(); Copy(styles); }

    void Init();
    void Copy(const wxRichTextExtraStyles& styles);
    void operator=(const wxRichTextExtraStyles& styles) { Copy(styles); }

    void Clear();

    int AddPageLayoutStyle(const wxRichTextPageLayoutStyle& style);
    int FindPageLayoutStyleIndex(const wxString& name) const;
    wxRichTextPageLayoutStyle* FindPageLayoutStyle(const wxString& name) const;
    wxRichTextPageLayoutStyle* FindMatchingPageLayoutStyle(const wxRichTextPageLayoutStyle& style) const;
    void ClearPageLayoutStyles();
    wxRichTextPageLayoutStyleArray& GetPageLayoutStyles() { return m_pageLayoutStyles; }
    const wxRichTextPageLayoutStyleArray& GetPageLayoutStyles() const { return m_pageLayoutStyles; }
    wxString AllocatePageLayoutStyleName(const wxString& prefix = wxT("Layout Style"), bool alwaysNumber = true) const;

    int AddMasterPageStyle(const wxRichTextMasterPageStyle& style);
    int FindMasterPageStyleIndex(const wxString& name) const;
    wxRichTextMasterPageStyle* FindMasterPageStyle(const wxString& name) const;
    void ClearMasterPageStyles();
    wxRichTextMasterPageStyleArray& GetMasterPageStyles() { return m_masterPageStyles; }
    const wxRichTextMasterPageStyleArray& GetMasterPageStyles() const { return m_masterPageStyles; }
    wxString AllocateMasterPageStyleName(const wxString& prefix = wxT("Page Style"), bool alwaysNumber = true) const;

    int AddSectionStyle(const wxRichTextSectionStyle& style);
    int FindSectionStyleIndex(const wxString& name) const;
    wxRichTextSectionStyle* FindSectionStyle(const wxString& name) const;
    void ClearSectionStyles();
    wxRichTextSectionStyleArray& GetSectionStyles() { return m_sectionStyles; }
    wxString AllocateSectionStyleName(const wxString& prefix = wxT("Section")) const;

    wxRichTextOutlineStyles& GetOutlineStyles() { return m_outlineStyles; }
    const wxRichTextOutlineStyles& GetOutlineStyles() const { return m_outlineStyles; }
    int AddOutlineStyle(const wxRichTextOutlineStyle& style);
    int FindOutlineStyleIndex(const wxString& name) const;
    wxRichTextOutlineStyle* FindOutlineStyle(const wxString& name) const;
    void ClearOutlineStyles();

    const wxRichTextSequenceDefinitions& GetSequenceDefinitions() const { return m_sequenceDefinitions; }
    wxRichTextSequenceDefinitions& GetSequenceDefinitions() { return m_sequenceDefinitions; }

    const wxRichTextMiscStyles& GetMiscStyles() const { return m_miscStyles; }
    wxRichTextMiscStyles& GetMiscStyles() { return m_miscStyles; }

    const wxRichTextFootnotesInfo& GetFootnotesInfo() const { return m_footnotesInfo; }
    wxRichTextFootnotesInfo& GetFootnotesInfo() { return m_footnotesInfo; }

public:
    wxRichTextPageLayoutStyleArray  m_pageLayoutStyles;
    wxRichTextMasterPageStyleArray  m_masterPageStyles;
    wxRichTextSectionStyleArray     m_sectionStyles;
    wxRichTextOutlineStyles         m_outlineStyles;
    wxRichTextSequenceDefinitions   m_sequenceDefinitions;
    wxRichTextFootnotesInfo         m_footnotesInfo;
    wxRichTextMiscStyles            m_miscStyles;
};

/*!
    @class wxRichTextPageStyle

    Defines page styles that can be manipulated in an application, and therefore
    are not ODT-specific. It combines wxRichTextMasterPageStyle and wxRichTextPageLayoutStyle.
  */

class wxRichTextPageStyle
{
public:
    wxRichTextPageStyle() { Init(); }
    wxRichTextPageStyle(const wxRichTextPageStyle& pageStyle) { Copy(pageStyle); }

    void Init();
    void Copy(const wxRichTextPageStyle& properties);
    void operator=(const wxRichTextPageStyle& properties) { Copy(properties); }
    
    /// Can't be fully implemented since comparing a buffer isn't yet implemented,
    /// so will have to supplement with 'modified' flag in editor.
    bool operator==(const wxRichTextPageStyle& properties) const;

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Load a buffer from a hex/XML string
    static bool LoadBuffer(wxRichTextBuffer& buffer, const wxString& str);

    // If true, make alternate page styles for each section unique so that first-page header and footer work properly
    bool GetAlternatePageStyles() const { return m_alternatePageStyles; }
    void SetAlternatePageStyles(bool b) { m_alternatePageStyles = b; }

    // Contains the actual header and footer content
    const wxRichTextMasterPageStyle& GetMasterPageStyle() const { return m_masterPageStyle; }
    wxRichTextMasterPageStyle& GetMasterPageStyle() { return m_masterPageStyle; }
    void SetMasterPageStyle(const wxRichTextMasterPageStyle& s) { m_masterPageStyle = s; }

    // Contains the page size etc.
    const wxRichTextPageLayoutStyle& GetPageLayoutStyle() const { return m_pageLayoutStyle; }
    wxRichTextPageLayoutStyle& GetPageLayoutStyle() { return m_pageLayoutStyle; }
    void SetPageLayoutStyle(const wxRichTextPageLayoutStyle& s) { m_pageLayoutStyle = s; }

public:
    // Contains the actual header and footer content
    wxRichTextMasterPageStyle   m_masterPageStyle;

    // Contains the page size etc.
    wxRichTextPageLayoutStyle   m_pageLayoutStyle;

    // Whether to use page size and margins values (true) or inherit from the configuration/project properties (false)
    bool                        m_specifyPageSize;

    // Whether the data was modified (header, footer) so we can implement == better
    bool                        m_modified;

    // An identifying name
    wxString                    m_name;

    // If true, make alternate page styles for each section unique so that first-page header and footer work properly
    bool                        m_alternatePageStyles;
};

WX_DECLARE_OBJARRAY(wxRichTextPageStyle, wxRichTextPageStyleArray);

/*!
    @class wxRichTextPageStyles
    
    Defines multiple page styles.
 */

class wxRichTextPageStyles
{
public:

    wxRichTextPageStyles() { Init(); }
    wxRichTextPageStyles(const wxRichTextPageStyles& styles) { Init(); Copy(styles); }

    void Init();
    void Copy(const wxRichTextPageStyles& styles);
    void operator=(const wxRichTextPageStyles& styles) { Copy(styles); }
    bool operator==(const wxRichTextPageStyles& styles) const;

    int AddPageStyle(const wxRichTextPageStyle& style);
    void DeletePageStyle(int idx);
    int FindPageStyleIndex(const wxString& name) const;
    wxRichTextPageStyle* FindPageStyle(const wxString& name) const;
    wxRichTextPageStyleArray& GetPageStyles() { return m_pageStyles; }
    const wxRichTextPageStyleArray& GetPageStyles() const { return m_pageStyles; }
    size_t GetCount() const { return m_pageStyles.GetCount(); }

    wxArrayString GetStyleNames() const;

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Import page styles from extra page styles, with reference to the given buffer - don't
    /// keep page styles not referenced by the buffer, except "Standard"
    bool ImportPageStyles(wxRichTextExtraStyles& extraStyles, wxRichTextBuffer& buffer);

	/// Sort
    void Sort();
	static int ComparePageStyleDefinitions(wxRichTextPageStyle** item1, wxRichTextPageStyle** item2);

public:
    wxRichTextPageStyleArray  m_pageStyles;
};

#endif
    // wxHAVE_RICHTEXT2

/*!
    @class wxRichTextLineNumberingStyle

    Defines how line numbering will be shown. ODT-specific.
  */

class wxRichTextLineNumberingStyle
{
public:
    enum { Position_Left, Position_Right, Position_Inner, Position_Outer };

    wxRichTextLineNumberingStyle() { Init(); }
    wxRichTextLineNumberingStyle(const wxRichTextLineNumberingStyle& style) { Copy(style); }

    void Init();
    void Copy(const wxRichTextLineNumberingStyle& style);
    void operator=(const wxRichTextLineNumberingStyle& style) { Copy(style); }
    bool operator==(const wxRichTextLineNumberingStyle& style) const;
    bool IsDefault() const;

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Numbering style. Uses values from wxRTC: wxTEXT_ATTR_BULLET_STYLE_ARABIC etc. Zero for not specified.
    int GetNumberingStyle() const { return m_numberingStyle; }
    void SetNumberingStyle(int style) { m_numberingStyle = style; }

    /// Enable or disable
    void SetEnabled(bool b) { m_enabled = b; }
    int GetEnabled() const { return m_enabled; }

    /// Set/get character style
    const wxString& GetCharacterStyle() const { return m_characterStyle; }
    void SetCharacterStyle(const wxString& style) { m_characterStyle = style; }

    /// Left, Right, Inner, Outer
    int GetPosition() const { return m_position; }
    void SetPosition(int pos) { m_position = pos; }

    /// Spacing: includes units, e.g. 0.50 cm
    const wxString& GetSpacing() const { return m_spacing; }
    void SetSpacing(const wxString& spacing) { m_spacing = spacing; }

    /// Every n lines
    int GetInterval() const { return m_interval; }
    void SetInterval(int i) { m_interval = i; }

    /// Separator
    const wxString& GetSeparator() const { return m_separator; }
    void SetSeparator(const wxString& separator) { m_separator = separator; }

    /// Every n lines
    int GetSeparatorInterval() const { return m_separatorInterval; }
    void SetSeparatorInterval(int i) { m_separatorInterval = i; }

    bool GetCountBlankLines() const { return m_countBlankLines; }
    void SetCountBlankLines(bool b) { m_countBlankLines = b; }

    bool GetCountLinesInTextFrames() const { return m_countLinesInTextFrames; }
    void SetCountLinesInTextFrames(bool b) { m_countLinesInTextFrames = b; }

    bool GetIncludeHeaderAndFooter() const { return m_includeHeaderAndFooter; }
    void SetIncludeHeaderAndFooter(bool b) { m_includeHeaderAndFooter = b; }

    bool GetRestartEveryPage() const { return m_restartEveryNewPage; }
    void SetRestartEveryPage(bool b) { m_restartEveryNewPage = b; }

    /// Not an ODT concept, but convenient to use instead of storing with paragrah styles.
    const wxString& GetStylesToExclude() const { return m_stylesToExclude; }
    void SetStylesToExclude(const wxString& styles) { m_stylesToExclude = styles; }

    /// Not an ODT concept, but convenient to use instead of storing with paragrah styles.
    const wxString& GetStylesToRestartNumbering() const { return m_stylesToRestartNumbering; }
    void SetStylesToRestartNumbering(const wxString& styles) { m_stylesToRestartNumbering = styles; }

    /// Should we exclude this paragraph style from line numbering?
    bool ExcludeFromNumbering(const wxString& paragraphStyle) const;

    /// Should we restart line numbering at paragraph style?
    bool RestartNumbering(const wxString& paragraphStyle) const;

public:

    bool        m_enabled;
    wxString    m_characterStyle;
    int         m_numberingStyle;
    int         m_position;
    wxString    m_spacing;
    int         m_interval;
    wxString    m_separator;
    int         m_separatorInterval;
    bool        m_countBlankLines;
    bool        m_countLinesInTextFrames;
    bool        m_includeHeaderAndFooter;
    bool        m_restartEveryNewPage;
    wxString    m_stylesToExclude;
    wxString    m_stylesToRestartNumbering;
};

#endif /* WXRICHTEXTPROPERTIES_H_ */
