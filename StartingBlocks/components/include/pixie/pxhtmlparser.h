/////////////////////////////////////////////////////////////////////////////
// Name:        pxhtmlparser.cpp
// Purpose:     Simple HTML parser
// Author:      Julian Smart
// Modified by: This has been modified to require more complex usage
//              than I would like, so this is now local to Guide for
//              file loading purposes only.
// Created:     2002-09-25
// RCS-ID:      $Id: pxhtmlparser.h,v 1.1 2005/12/01 06:50:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#ifndef _PMHTMLPARSER_H_
#define _PMHTMLPARSER_H_

#include "wx/stream.h"

/*
 * pxSimpleHtmlAttribute
 * Representation of an attribute
 */

class pxSimpleHtmlAttribute
{
    friend class pxSimpleHtmlTag;
public:
    pxSimpleHtmlAttribute(const wxString& name, const wxString& value)
    {
        m_name = name; m_value = value; m_next = NULL;
    }
//// Operations

    // Write this attribute
    void Write(wxOutputStream& stream);

//// Accessors
    const wxString& GetName() const { return m_name; }
    const wxString& GetValue() const { return m_value; }
    void SetName(const wxString& name)  { m_name = name; }
    void SetValue(const wxString& value)  { m_value = value; }

    pxSimpleHtmlAttribute* GetNextAttribute() { return m_next; }
    void SetNextAttribute(pxSimpleHtmlAttribute* attr) { m_next = attr; }

    bool HasName(const wxString& name) const { return (0 == m_name.CmpNoCase(name)); }
    bool HasValue(const wxString& val) const { return (0 == m_value.CmpNoCase(val)); }

private:
    wxString                m_name;
    wxString                m_value;
    pxSimpleHtmlAttribute*  m_next;
};


/*
 * pxSimpleHtmlTag
 * Representation of a tag or chunk of text
 */

enum { pxSimpleHtmlTag_Text, pxSimpleHtmlTag_TopLevel, pxSimpleHtmlTag_Open, pxSimpleHtmlTag_Close, pxSimpleHtmlTag_Directive, pxSimpleHtmlTag_XMLDeclaration  };

class pxSimpleHtmlTag
{
public:
    pxSimpleHtmlTag(const wxString& tagName, int tagType);
    ~pxSimpleHtmlTag();

//// Operations
    void ClearAttributes();
    pxSimpleHtmlAttribute* FindAttribute(const wxString& name) const ;
    void AppendAttribute(const wxString& name, const wxString& value);
    void ClearChildren();
    // Remove 1 tag from the child list.
    void RemoveChild(pxSimpleHtmlTag *remove);
    // Appaned tag to the end of the child list.
    void AppendTag(pxSimpleHtmlTag* tag); 
    // Insert tag after ourself in the parents child list.
    void AppendTagAfterUs(pxSimpleHtmlTag* tag);
    // Write this tag
    void Write(wxOutputStream& stream);

    // Gets the text from this tag and its descendants
    wxString GetTagText();

//// Accessors
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    int GetType() const { return m_type; }
    void SetType(int t) { m_type = t; }

    // If type is pxSimpleHtmlTag_Text, m_text will contain some text.
    const wxString& GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

    pxSimpleHtmlAttribute* GetFirstAttribute() { return m_attributes; }
    void SetFirstAttribute(pxSimpleHtmlAttribute* attr) { m_attributes = attr; }

    int GetAttributeCount() const ;
    pxSimpleHtmlAttribute* GetAttribute(int i) const ;

    pxSimpleHtmlTag* GetChildren() const { return m_children; }
    void SetChildren(pxSimpleHtmlTag* children) { m_children = children; }

    pxSimpleHtmlTag* GetParent() const { return m_parent; }
    void SetParent(pxSimpleHtmlTag* parent) { m_parent = parent; }
    int GetChildCount() const;
    pxSimpleHtmlTag*    GetChild(int i) const;
    pxSimpleHtmlTag*    GetNext() const { return m_next; }

//// Convenience accessors & search functions
    bool NameIs(const wxString& name) { return (m_name.CmpNoCase(name) == 0); }
    bool HasAttribute(const wxString& name, const wxString& value) const;
    bool HasAttribute(const wxString& name) const;
    bool GetAttributeValue(wxString& value, const wxString& attrName);

    // Search forward from this tag until we find a tag with this name & optionally attribute 
    pxSimpleHtmlTag* FindTag(const wxString& tagName, const wxString& attrName = wxEmptyString, bool recurse = false);

    // Gather the text until we hit the given close tag
    bool FindTextUntilTagClose(wxString& text, const wxString& tagName);

private:
    wxString                m_name;
    int                     m_type;
    wxString                m_text;
    pxSimpleHtmlAttribute*  m_attributes;

    // List of children
    pxSimpleHtmlTag*        m_children;
    pxSimpleHtmlTag*        m_next; // Next sibling
    pxSimpleHtmlTag*        m_parent;
};

/*
 * pxSimpleHtmlParser
 * Simple HTML parser, for such tasks as scanning HTML for keywords, contents, etc.
 */

class pxSimpleHtmlParser : public wxObject
{
    
public:
    pxSimpleHtmlParser();
    ~pxSimpleHtmlParser();

//// Operations
    bool ParseFile(const wxString& filename);
    bool ParseString(const wxString& str);
    void Clear();
    // Write this file
    void Write(wxOutputStream& stream);
    bool WriteFile(wxString& filename);

//// Helpers

    // Main recursive parsing function
    bool ParseHtml(pxSimpleHtmlTag* parent);

    pxSimpleHtmlTag* ParseTagHeader();
    pxSimpleHtmlTag* ParseTagClose();
    bool ParseAttributes(pxSimpleHtmlTag* tag);
    pxSimpleHtmlTag* ParseDirective(); // e.g. <!DOCTYPE ....>    
    pxSimpleHtmlTag* ParseXMLDeclaration(); // e.g. <?xml .... ?>
    bool ParseComment(); // Throw away comments
    // Plain text, up until an angled bracket
    bool ParseText(wxString& text);

    bool EatWhitespace(); // Throw away whitespace
    bool EatWhitespace(int& pos); // Throw away whitespace: using 'pos'
    bool ReadString(wxString& str, bool eatIt = FALSE);
    bool ReadWord(wxString& str, bool eatIt = FALSE);
    bool ReadNumber(wxString& str, bool eatIt = FALSE);
    // Could be number, string, whatever, but read up until whitespace.
    bool ReadLiteral(wxString& str, bool eatIt = FALSE);

    bool IsComment();
    bool IsDirective();
    bool IsXMLDeclaration();    
    bool IsString();
    bool IsWord();
    bool IsTagClose();
    bool IsTagStartBracket(int ch);
    bool IsTagEndBracket(int ch);
    bool IsWhitespace(int ch);
    bool IsAlpha(int ch);
    bool IsWordChar(int ch);
    bool IsNumeric(int ch);
    // Check if a specific tag needs a close tag. If not this function should return FALSE.
    // If no close tag is needed the result will be that the tag will be insert in a none 
    // hierarchical way. i.e. if the function would return FALSE all the time we would get
    // a flat list of all tags (like it used to be previously).
    virtual bool IsCloseTagNeeded(const wxString &name);
    
    // Encode/Decode Special Characters like:
    // >    Begins a tag.      &gt;
    // <    Ends a tag.        &lt;
    // "    Quotation mark.    &quot;
    // '    Apostrophe.        &apos;
    // &    Ampersand.         &amp;
    static void DecodeSpecialChars(wxString &value);
    static wxString EncodeSpecialChars(const wxString &value);

    // Matches this string (case insensitive)
    bool Matches(const wxString& tok, bool eatIt = FALSE) ;
    bool Eof() const { return (m_pos >= m_length); }
    bool Eof(int pos) const { return (pos >= m_length); }

    void SetPosition(int pos) { m_pos = pos; }


//// Accessors
    pxSimpleHtmlTag* GetTopLevelTag() const { return m_topLevel; }

    // Safe way of getting a character
    int GetChar(size_t i) const;
    
private:

    pxSimpleHtmlTag*    m_topLevel;
    int                 m_pos;    // Position in string
    int                 m_length; // Length of string
    wxString            m_text;   // The actual text

};

/*
 * pxSimpleHtmlTagSpec
 * Describes a tag, and what type it is.
 * pxSimpleHtmlModule will initialise/cleanup a list of these, one per tag type
 */

#if 0
class pxSimpleHtmlTagSpec : public wxObject
{
    
public:
    pxSimpleHtmlTagSpec(const wxString& name, int type);

//// Operations
    static void AddTagSpec(pxSimpleHtmlTagSpec* spec);
    static void Clear();

//// Accessors
    const wxString& GetName() const { return m_name; }
    int GetType() const { return m_type; }

private:

    wxString    m_name;
    int         m_type;

    static wxList* sm_tagSpecs;
};

/*
 * pxSimpleHtmlModule
 * Responsible for init/cleanup of appropriate data structures
 */

class pxSimpleHtmlModule : public wxModule
{
DECLARE_DYNAMIC_CLASS(pxSimpleHtmlModule)

public:
    pxSimpleHtmlModule() {};

    bool OnInit() ;
    void OnExit() ;
};
#endif

#endif
