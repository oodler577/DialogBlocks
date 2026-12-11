/////////////////////////////////////////////////////////////////////////////
// Name:        htmlparser.h
// Purpose:     Simple HTML parser, breaking file into linear stream of tags
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-25
// RCS-ID:      $Id: htmlparser.h,v 1.2 2006/12/14 04:19:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLPARSER_H_
#define _HTMLPARSER_H_

#include "wx/module.h"
#include "wx/stream.h"
#include "wx/dynarray.h"

class wxRichTextAttr;

/*!
    @class wxSimpleHtmlAttribute
    Representation of an attribute
 */

class wxSimpleHtmlAttribute
{
    friend class wxSimpleHtmlTag;
public:
    wxSimpleHtmlAttribute(const wxSimpleHtmlAttribute& attr) { m_next = NULL; Copy(attr); }
    wxSimpleHtmlAttribute(const wxString& name, const wxString& value)
    {
        m_name = name; m_value = value; m_next = NULL;
    }
//// Operations

    // Write this attribute
    void Write(wxOutputStream& stream);

    void Copy(const wxSimpleHtmlAttribute& attr) { m_name = attr.m_name; m_value = attr.m_value; }

//// Accessors
    const wxString& GetName() const { return m_name; }
    const wxString& GetValue() const { return m_value; }

    wxSimpleHtmlAttribute* GetNextAttribute() { return m_next; }
    void SetNextAttribute(wxSimpleHtmlAttribute* attr) { m_next = attr; }

    bool HasName(const wxString& name) const { return (0 == m_name.CmpNoCase(name)); }
    bool HasValue(const wxString& val) const { return (0 == m_value.CmpNoCase(val)); }

public:
    wxString                m_name;
    wxString                m_value;
    wxSimpleHtmlAttribute*  m_next;
};

/*!
    @class wxSimpleHtmlTag
    Representation of a tag or chunk of text
 */

enum { wxSimpleHtmlTag_Text, wxSimpleHtmlTag_TopLevel, wxSimpleHtmlTag_Open, wxSimpleHtmlTag_Close, wxSimpleHtmlTag_Directive,
       wxSimpleHtmlTag_Entity, wxSimpleHtmlTag_StyleSheet,  wxSimpleHtmlTag_Style, wxSimpleHtmlTag_Unknown };

class wxSimpleHtmlTag
{
public:
    wxSimpleHtmlTag() { Init(); }
    wxSimpleHtmlTag(const wxSimpleHtmlTag& tag) { Init(); Copy(tag); }
    wxSimpleHtmlTag(const wxString& tagName, int tagType);
    ~wxSimpleHtmlTag();

//// Operations

    void operator=(const wxSimpleHtmlTag& tag) { Init(); Copy(tag); }
    void Copy(const wxSimpleHtmlTag& tag);
    void Init();

    void ClearAttributes();
    wxSimpleHtmlAttribute* FindAttribute(const wxString& name) const ;
    void AppendAttribute(const wxString& name, const wxString& value);
    void ClearChildren();
    void AppendTag(wxSimpleHtmlTag* tag);
    // Write this tag
    void Write(wxOutputStream& stream);

    // Gets the text from this tag and its descendants
    wxString GetTagText();

//// Accessors
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    int GetType() const { return m_type; }
    void SetType(int t) { m_type = t; }

    // Optional level that can be assigned to make recursive parsing easier
    void SetLevel(int level) { m_level = level; }
    int GetLevel() const { return m_level; }

    // If type is wxSimpleHtmlTag_Text, m_text will contain some text.
    const wxString& GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

    wxSimpleHtmlAttribute* GetFirstAttribute() const { return m_attributes; }
    void SetFirstAttribute(wxSimpleHtmlAttribute* attr) { m_attributes = attr; }

    int GetAttributeCount() const ;
    wxSimpleHtmlAttribute* GetAttribute(int i) const ;

    wxSimpleHtmlTag* GetChildren() const { return m_children; }
    void SetChildren(wxSimpleHtmlTag* children) { m_children = children; }

    wxSimpleHtmlTag* GetParent() const { return m_parent; }
    void SetParent(wxSimpleHtmlTag* parent) { m_parent = parent; }
    int GetChildCount() const;
    wxSimpleHtmlTag*    GetChild(int i) const;
    wxSimpleHtmlTag*    GetNext() const { return m_next; }
    wxSimpleHtmlTag*    GetLastChild() const { return m_lastChild; }

    wxSimpleHtmlTag*    GetPrevious(wxSimpleHtmlTag* parent) const;

//// Convenience accessors & search functions
    bool NameIs(const wxString& name) { return (m_name.CmpNoCase(name) == 0); }
    bool HasAttribute(const wxString& name, const wxString& value) const;
    bool HasAttribute(const wxString& name) const;
    bool GetAttributeValue(wxString& value, const wxString& attrName);
    wxString GetAttributeValue(const wxString& attrName);
    bool IsOpen() const { return GetType() == wxSimpleHtmlTag_Open; }
    bool IsClose() const { return GetType() == wxSimpleHtmlTag_Close; }

    // Search forward from this tag until we find a tag with this name & optionally attribute 
    wxSimpleHtmlTag* FindTag(const wxString& tagName, const wxString& attrName = wxEmptyString);

    // Gather the text until we hit the given close tag
    bool FindTextUntilTagClose(wxString& text, const wxString& tagName);

public:
    wxString                m_name;
    int                     m_type;
    int                     m_level;
    wxString                m_text;
    wxSimpleHtmlAttribute*  m_attributes;

    // List of children
    wxSimpleHtmlTag*        m_children;
    wxSimpleHtmlTag*        m_lastChild;
    wxSimpleHtmlTag*        m_next; // Next sibling
    wxSimpleHtmlTag*        m_parent;
};

/*!
 * Extra information we should retain after interpreting CSS, but isn't represented
 * by wxRichTextAttr.
 */

class wxSimpleHtmlExtraCSSInfo
{
public:
    enum { CaptionSide_Unknown, CaptionSide_Top, CaptionSide_Bottom } ;

    wxSimpleHtmlExtraCSSInfo() { Init(); }
    wxSimpleHtmlExtraCSSInfo(const wxSimpleHtmlExtraCSSInfo& info) { Copy(info); }

    void Init() { m_captionSide = CaptionSide_Unknown; }

    void Copy(const wxSimpleHtmlExtraCSSInfo& info) { m_captionSide = info.m_captionSide; }
    void operator=(const wxSimpleHtmlExtraCSSInfo& info) { Copy(info); }

    void Apply(const wxSimpleHtmlExtraCSSInfo& info) { if (info.m_captionSide != CaptionSide_Unknown) { m_captionSide = info.m_captionSide; } }

    int             m_captionSide;
};

/*!
    @class wxSimpleHtmlStyle
    Representation of a CSS style definition
 */

class wxSimpleHtmlStyle: public wxSimpleHtmlTag 
{
public:
    wxSimpleHtmlStyle() { Init(); }
    wxSimpleHtmlStyle(const wxString& name, const wxString& inlineStyle = wxEmptyString, bool isPara = true);
    wxSimpleHtmlStyle(const wxSimpleHtmlStyle& style) { Init(); Copy(style); }
    ~wxSimpleHtmlStyle();

    void Init() { m_type = wxSimpleHtmlTag_Style; m_richTextAttr = NULL; m_isParagraphStyle = true; }
    void Copy(const wxSimpleHtmlStyle& style);

    wxRichTextAttr GetRichTextAttr() const;
    void SetRichTextAttr(const wxRichTextAttr& attr);

    bool IsParagraphStyle() const { return m_isParagraphStyle; }
    void SetParagraphStyle(bool b) { m_isParagraphStyle = b; }

    bool HasRichTextAttr() const { return (m_richTextAttr != NULL); }

    const wxSimpleHtmlExtraCSSInfo& GetExtraInfo() const { return m_extraInfo; }
    wxSimpleHtmlExtraCSSInfo& GetExtraInfo() { return m_extraInfo; }

public:
    wxRichTextAttr*             m_richTextAttr;
    bool                        m_isParagraphStyle;
    wxSimpleHtmlExtraCSSInfo    m_extraInfo;
};

/*!
    @class wxSimpleHtmlTag
    Representation of a style sheet
 */

class wxSimpleHtmlStyleSheet: public wxSimpleHtmlTag
{
public:
    wxSimpleHtmlStyleSheet(const wxString& tagName = wxT("StyleSheet")):
      wxSimpleHtmlTag(tagName, wxSimpleHtmlTag_StyleSheet)
    {
          m_pos = -1;
          m_length = 0;
    }

    ~wxSimpleHtmlStyleSheet() {}

    /// Add style, merging with existing one if duplicate
    void AddStyle(wxSimpleHtmlStyle* style, bool merge = true);

    /// Merge style into existingStyle
    void Merge(wxSimpleHtmlStyle* existingStyle, wxSimpleHtmlStyle* style);

    // Create a single class that combined several specified classes, so we can treat
    // the multiple classes as a single class when processing
    wxSimpleHtmlStyle* CreateCombinedClass(const wxString& classes, const wxString& newClassName);

#if 0
    /// Search forward from this tag until we find a tag with this name & optionally attribute 
    wxSimpleHtmlStyle* FindStyle(const wxString& tagName, const wxString& attrName = wxEmptyString)
    {
        return (wxSimpleHtmlStyle*) FindTag(tagName, attrName);
    }
#endif
    /// Find the class which is either a top-level class, or has parent classes.
    wxSimpleHtmlStyle* FindClass(const wxString& className, wxArrayString& parentClasses);
    wxSimpleHtmlStyle* FindClass(const wxString& className);

    /// Parse style definitions from a string
    bool ParseStyleDefinitions(const wxString& input);

    /// Parse a style="" value. Note that this should be used with a separate
    /// wxSimpleHtmlStyleSheet object since it uses the internal string state.
    bool ParseInlineStyle(wxSimpleHtmlStyle* style, const wxString& text);

    bool EatWhitespace(bool strictlyNone = true); // Throw away whitespace
    bool EatWhitespace(int& pos); // Throw away whitespace: using 'pos'
    bool ReadLiteral(wxString& str, const wxString& untilChars, bool includeWhitespace = false);
    bool ReadString(wxString& str);

    static bool IsWhitespace(int ch);

    // Matches this string (case insensitive)
    bool Matches(const wxString& tok, bool eatIt = false) ;
    bool Eof() const { return (m_pos >= m_length); }
    bool Eof(int pos) const { return (pos >= m_length); }

    void SetPosition(int pos) { m_pos = pos; }

    // Safe way of getting a character
    wxChar GetChar(size_t i) const;
    wxChar GetChar() const;

    static wxSimpleHtmlStyleSheet* CreateStandardSheet();

protected:
    int                 m_pos;    // Position in string
    int                 m_length; // Length of string
    wxString            m_text;   // The actual text
};

/*!
    @class wxSimpleHtmlParser
    Simple HTML parser, for such tasks as scanning HTML for keywords, contents, etc.
 */

class wxSimpleHtmlParser : public wxObject
{
    
public:
    wxSimpleHtmlParser();
    ~wxSimpleHtmlParser();

//// Operations
    bool ParseFile(const wxString& filename, const wxString& encoding = wxEmptyString);
    bool ParseStream(wxInputStream& stream, const wxString& encoding = wxEmptyString);
    bool ParseString(const wxString& str);
    void Clear();
    // Write this file
    void Write(wxOutputStream& stream);
    bool WriteFile(wxString& filename);

//// Helpers

    // Main recursive parsing function
    bool ParseHtml(wxSimpleHtmlTag* parent);

    wxSimpleHtmlTag* ParseTagHeader(bool& hasTagClose);
    wxSimpleHtmlTag* ParseTagClose();
    bool ParseAttributes(wxSimpleHtmlTag* tag);
    wxSimpleHtmlTag* ParseDirective(); // e.g. <!DOCTYPE ....>
    wxSimpleHtmlTag* ParseComment(); // Throw away comments, unless they are in a style block
    // Plain text, up until an angled bracket
    bool ParseText(wxString& text);

    bool EatWhitespace(bool strictlyNone = true); // Throw away whitespace
    bool EatWhitespace(int& pos); // Throw away whitespace: using 'pos'
    bool ReadString(wxString& str, bool eatIt = false);
    bool ReadWord(wxString& str, bool eatIt = false);
    bool ReadNumber(wxString& str, bool eatIt = false);
    // Could be number, string, whatever, but read up until whitespace.
    bool ReadLiteral(wxString& str, bool eatIt = false);

    bool IsDirective();
    bool IsComment();
    bool IsString();
    bool IsWord();
    bool IsTagClose();
    bool IsTagStartBracket(int ch);
    bool IsTagEndBracket(int ch);
    static bool IsWhitespace(int ch);
    bool IsAlpha(int ch);
    bool IsWordChar(int ch);
    bool IsNumeric(int ch);

    // Matches this string (case insensitive)
    bool Matches(const wxString& tok, bool eatIt = false) ;
    bool Eof() const { return (m_pos >= m_length); }
    bool Eof(int pos) const { return (pos >= m_length); }

    void SetPosition(int pos) { m_pos = pos; }

/// High level utilities for when using the parser

    /// Eats all TEXT nodes
    static void EatText(wxSimpleHtmlTag** tag);

    /// Eats all whitespace after this node, potentially deleting text within the TEXT nodes.
    static void EatWhitespaceTagsAfter(wxSimpleHtmlTag* tag);

    /// Eats newline after this node, potentially deleting text within the TEXT nodes.
    static void EatNewLineAfter(wxSimpleHtmlTag* tag);

//// Accessors
    wxSimpleHtmlTag* GetTopLevelTag() const { return m_topLevel; }

    //wxSimpleHtmlStyleSheet* GetStyleSheet() const { return m_styleSheet; }

    // Safe way of getting a character
    int GetChar(size_t i) const;
    int GetChar() const;
    
    int IsPreformatted() const { return m_inPreformatted > 0; }

public:

    wxSimpleHtmlTag*    m_topLevel;
    //wxSimpleHtmlStyleSheet* m_styleSheet;
    int                 m_pos;    // Position in string
    int                 m_length; // Length of string
    wxString            m_text;   // The actual text
    wxSimpleHtmlTag*    m_lastOpenStyleTag;
    int                 m_inPreformatted;
};

/*!
    @class wxSimpleHtmlSelector
    Representation of and parser for a CSS selector (often just a definition
    name, but can be more complex, e.g. "a:href", "h1, h2, h3", a[href="value"] etc.)
 */

class wxSimpleHtmlSelector
{
public:
    wxSimpleHtmlSelector() { Init(); }
    wxSimpleHtmlSelector(const wxString& selectors) { Init(); SetSelectors(selectors); }

    void Init();

    /// Reset the values for the current selector
    void Reset();

    /// Parse the selector text
    bool Parse(int which = 0);

    /// How many comma-separated selectors are there?
    int GetSelectorCount() const { return m_selectors.Freq(wxT(',')) + 1; }

    /// Is this a multiple selector?
    bool IsMultiple() const { return GetSelectorCount() > 1; }

    /// The current selector number (0-based)
    int GetCurrentSelectorIndex() const { return m_currentSelectorIndex; }

    /// The current selector number (0-based)
    void SetCurrentSelectorIndex(int which);

    /// Original selector text, possibly multiple selectors separated by commas
    const wxString& GetSelectors() const { return m_selectors; }
    void SetSelectors(const wxString& sel) { m_selectors = sel; }

    /// Current single selector text
    const wxString& GetSelector() const { return m_selector; }
    void SetSelector(const wxString& sel) { m_selector = sel; }

    const wxString& GetClassName() const { return m_className; }
    const wxString& GetClassName2() const { return m_className2; }
    const wxString& GetNamespace() const { return m_namespace; }
    const wxString& GetAttributeName() const { return m_attributeName; }
    const wxString& GetAttributeValue() const { return m_attributeValue; }
    const wxString& GetPseudoClass() const { return m_pseudoClass; }

    bool IsAdjacent() const { return m_isAdjacent; }
    bool IsDescendant() const { return m_isDescendant; }
    bool IsDirectDescendant() const { return m_isDirectDescendant; }
    bool IsTopLevelDefinition() const { return m_isTopLevelDefinition; }
    /// Returns true if isn't a complex selector, e.g. psuedo-class etc.
    bool IsSimpleDefinition() const;
    wxString GetLeafClass() const;

    bool HasClassName() const { return !m_className.IsEmpty(); }
    bool HasClassName2() const { return !m_className2.IsEmpty(); }
    bool HasAttributeName() const { return !m_attributeName.IsEmpty(); }
    bool HasAttributeValue() const { return !m_attributeValue.IsEmpty(); }
    bool HasNamespace() const { return !m_namespace.IsEmpty(); }
    bool HasPseudoClass() const { return !m_pseudoClass.IsEmpty(); }
    bool HasParentClasses() const { return m_selector.Find(wxT(".")) != wxNOT_FOUND; }
    // Returns the class and any parent classes, e.g. div.name
    wxArrayString GetAllClasses() const;

protected:
    /// Original selector text, possibly multiple selectors separated by commas
    wxString    m_selectors;

    /// The current selector
    wxString    m_selector;

    /// The current selector number (0-based)
    int         m_currentSelectorIndex;

// Values for the parsed selector

    wxString    m_className;
    wxString    m_className2;    // 2nd class if e.g. adjacent or descendent selector
    wxString    m_namespace;
    wxString    m_attributeName; // if selecting by presence/value of attribute
    wxString    m_attributeValue; // if selecting by value of attribute
    wxString    m_pseudoClass;    // e.g. a:hover. Can also be pseudo-element, such as blockquote.foo:first-letter

    bool        m_isAdjacent;               // If adjacent selector
    bool        m_isDescendant;             // If descendant selector
    bool        m_isDirectDescendant;       // If direct descendant (parent child)
    bool        m_isTopLevelDefinition;     // If def began with a dot

};

/*!
    @class wxSimpleHtmlRecursionHelper
    Helps with recursive parsing.
 */

class wxSimpleHtmlRecursionHelper
{
public:
    wxSimpleHtmlRecursionHelper() { Init(); }
    wxSimpleHtmlRecursionHelper(const wxSimpleHtmlRecursionHelper& helper) { Copy(helper); }

    void Init() {}
    void Copy(const wxSimpleHtmlRecursionHelper& helper) { m_tags = helper.m_tags; m_tagCounters = helper.m_tagCounters; }

    int StartTag(const wxString& tag);
    int EndTag(const wxString& tag);

    int GetTagCount(const wxString& tag) const;

    void Clear() { m_tags.Clear(); m_tagCounters.Clear(); }

    /// Assigns levels to tags so we can tell nested elements apart
    void AssignLevels(wxSimpleHtmlParser* parser);

    /// Skips an element that's at a deeper level
    static bool SkipDeeperElement(wxSimpleHtmlTag** tag, const wxString& tagName, int tagLevel);

    wxArrayString   m_tags;
    wxArrayInt      m_tagCounters;
};

/*!
    @class wxCSSProperty
    
    A CSS property alternative.
 */

class wxCSSProperty
{
public:
    wxCSSProperty() { Init(); }
    wxCSSProperty(const wxCSSProperty& prop) { Copy(prop); }

    void Init() {}
    void Copy(const wxCSSProperty& prop) { m_values = prop.m_values; m_types = prop.m_types; }
    void operator=(const wxCSSProperty& prop) { Copy(prop); }
    bool operator==(const wxCSSProperty& prop) const;

    void SetValues(const wxArrayString& values) { m_values = values; }
    const wxArrayString& GetValues() const { return m_values; }

    size_t GetCount() const { return m_values.GetCount(); }
    void Clear() { m_values.Clear(); m_types.Clear(); }

    wxString GetValue(int i) const { return m_values[i]; }
    int GetType(int i) const { return m_types[i]; }
    bool IsString(int i) const { return m_types[i] == 1; }

    /// 1 for string, 0 for other
    void SetTypes(const wxArrayInt& types) { m_types = types; }
    const wxArrayInt& GetTypes() const { return m_types; }

    /// Add a value
    void AddValue(const wxString& value, int type);

    wxArrayString   m_values;
    wxArrayInt      m_types; // 1 for string, 0 for other
};

WX_DECLARE_OBJARRAY(wxCSSProperty, wxCSSPropertyArray);


/*!
    @class wxCSSPropertyParser
    
    Parses a CSS property giving information about the kind of
    items found.
 */

class wxCSSPropertyParser
{
public:
    wxCSSPropertyParser() { Init(); }
    wxCSSPropertyParser(const wxString& value) { Init(); Parse(value); }
    wxCSSPropertyParser(const wxCSSPropertyParser& parser) { Copy(parser); }

    void Init() {}
    void Copy(const wxCSSPropertyParser& parser) { m_alternatives = parser.m_alternatives; }
    void operator=(const wxCSSPropertyParser& parser) { Copy(parser); }
    bool operator==(const wxCSSPropertyParser& parser) const;

    /// Parse value
    bool Parse(const wxString& value, bool preserveWhitespace = false);

    /// Helper assuming one alternative (comma-separated values, application rather than CSS
    /// syntax). Returns the number of values, or zero if there were alternatives.
    int GetFirstAlternativePropertyValues(const wxString& prop, wxArrayString& values) const;

    /// Compose back into a CSS value
    wxString Compose(bool useSingleQuotes = true) const;

    /// Eat whitespace
    bool EatWhitespace(const wxString& value, int& i) const;

    /// Eat a string or non-string
    bool EatString(wxString& str, const wxChar& untilChar, const wxString& value, int& i) const;

    wxCSSProperty GetProperty(int i) const { return m_alternatives[i]; }
    void AddProperty(const wxCSSProperty& prop) { m_alternatives.Add(prop); }

    const wxCSSPropertyArray& GetAlternatives() const { return m_alternatives; }
    wxCSSPropertyArray& GetAlternatives() { return m_alternatives; }

    size_t GetCount() const { return m_alternatives.GetCount(); }

    void Clear() { m_alternatives.Clear(); }

    /// Utilities
    static bool IsURL(const wxString& value) { return value.Find(wxT("url(")) != wxNOT_FOUND; }
    static wxString GetURL(const wxString& value);

    wxCSSPropertyArray  m_alternatives;
};

#endif
