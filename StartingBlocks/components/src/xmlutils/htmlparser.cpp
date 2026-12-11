/////////////////////////////////////////////////////////////////////////////
// Name:        htmlparser.cpp
// Purpose:     Simple HTML parser
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-25
// RCS-ID:      $Id: htmlparser.cpp,v 1.2 2006/12/14 04:19:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

// Includes other headers for precompiled compilation
#include "pch/pch.h"

#include "wx/textfile.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/tokenzr.h"
#include "wx/arrimpl.cpp"

#include "wx/richtext/richtextbuffer.h"

#include <ctype.h>

#include "datautils/datautils.h"
#include "xmlutils/htmlparser.h"

/// Useful insertion operators for wxOutputStream.
static wxOutputStream& operator <<(wxOutputStream& stream, const wxString& s)
{
    stream.Write(s, s.Length());
    return stream;
}

/*
 * wxSimpleHtmlAttribute
 * Representation of an attribute
 */

wxSimpleHtmlParser::wxSimpleHtmlParser()
{
    m_topLevel = NULL;
    //m_styleSheet = NULL;
    m_lastOpenStyleTag = NULL;
    m_pos = 0;
    m_inPreformatted = 0;
}

wxSimpleHtmlParser::~wxSimpleHtmlParser()
{
    Clear();
}

bool wxSimpleHtmlParser::ParseFile(const wxString& filename, const wxString& encoding)
{
    bool success = false;
    wxTextFile textFile;

    wxMBConv* conv = NULL;
    if (encoding.IsEmpty())
        conv = & wxConvUTF8;
    else
        conv = new wxCSConv(encoding);

    if (textFile.Open(filename, * conv))
    {
        wxString text;
        wxString line;
        int i;
        int count = textFile.GetLineCount();
        for (i = 0; i < count; i++)
        {
            if (i == 0)
                line = textFile.GetFirstLine();
            else
                line = textFile.GetNextLine();

            text += line;
            if (i != (count - 1))
                text += wxT("\n");
        }

        success = ParseString(text);
    }
    else
        success = false;
    if (!encoding.IsEmpty())
        delete conv;
    return success;
}

bool wxSimpleHtmlParser::ParseStream(wxInputStream& stream, const wxString& encoding)
{
    bool success = false;

    wxMBConv* conv = NULL;
    if (encoding.IsEmpty())
        conv = & wxConvUTF8;
    else
        conv = new wxCSConv(encoding);

    wxTextInputStream textStream(stream, wxT("\t"), * conv);
    
    wxString text;
    wxString line;

    while (!stream.Eof())
    {
        line = textStream.ReadLine();

        text += line;
        text += wxT("\n");
    }
    
    success = ParseString(text);

    if (!encoding.IsEmpty())
        delete conv;
    return success;
}

bool wxSimpleHtmlParser::ParseString(const wxString& str)
{
    Clear();

    m_lastOpenStyleTag = NULL;
    m_pos = 0;
    m_text = str;

    // Remove UTF-8 BOM marker
    if (m_text.Length() > 0 && m_text[0] == 65279)
        m_text = m_text.Mid(1);        

    m_length = m_text.Length();
    m_inPreformatted = 0;

    m_topLevel = new wxSimpleHtmlTag(wxT("TOPLEVEL"), wxSimpleHtmlTag_TopLevel);

    return ParseHtml(m_topLevel);
}

// Main recursive parsing function
bool wxSimpleHtmlParser::ParseHtml(wxSimpleHtmlTag* parent)
{
    while (!Eof())
    {
        if (!IsPreformatted())
            EatWhitespace(false /* non-strict - so allow for space before plain text */);

        if (IsComment())
        {
            wxSimpleHtmlTag* tag = ParseComment();
            if (tag)
                parent->AppendTag(tag);
        }
        else if (IsDirective())
        {
            wxSimpleHtmlTag* tag = ParseDirective();
            if (tag)
                parent->AppendTag(tag);
        }
        else if (IsTagClose())
        {
            wxSimpleHtmlTag* tag = ParseTagClose();
            if (tag)
            {
                parent->AppendTag(tag);

                if (tag->GetName().Lower() == wxT("pre"))
                    m_inPreformatted --;

#if 1 // wxHTML_PARSE_CSS
                if (tag->NameIs(wxT("style")) && m_lastOpenStyleTag)
                {
#if 0
                    // Gather up all children, and parse as a set of styles
                    wxString style;

                    wxSimpleHtmlTag* t = m_lastOpenStyleTag->GetNext();
                    while (t && t != tag)
                    {
                        if (t->GetType() == wxSimpleHtmlTag_Text)
                        {
                            style += t->GetText();
                        }

                        t = t->GetNext();
                    }
#endif
                    m_lastOpenStyleTag = NULL;

                    // TODO: parse style
                }
#endif
            }
        }
        else if (IsTagStartBracket(GetChar()))
        {
            bool hasTagClose = false;
            wxSimpleHtmlTag* tag = ParseTagHeader(hasTagClose);
            if (tag)
            {
                parent->AppendTag(tag);
#if 1 // wxHTML_PARSE_CSS
                if (tag->NameIs(wxT("style")))
                    m_lastOpenStyleTag = tag;
#endif
                if (hasTagClose)
                {
                    wxSimpleHtmlTag* tagClose = new wxSimpleHtmlTag(tag->GetName(), wxSimpleHtmlTag_Close);
                    parent->AppendTag(tagClose);
                }
                else
                {
                    if (tag->GetName().Lower() == wxT("pre"))
                        m_inPreformatted ++;
                }
            }
        }
        else if (GetChar() == wxT('&'))
        {
            wxString entity;
            m_pos ++;

            if (IsWhitespace(GetChar()))
            {
                // Assume is a rogue ampersand
                wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(wxT("amp"), wxSimpleHtmlTag_Entity);
                parent->AppendTag(tag);
            }
            else
            {
                while (!Eof(m_pos) && GetChar() != wxT(';') && !IsWhitespace(GetChar()))
                {
                    entity += GetChar();
                    m_pos ++;
                }
                if (!Eof(m_pos))
                    m_pos ++;
                
                wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(entity, wxSimpleHtmlTag_Entity);
                parent->AppendTag(tag);
            }
        }
        else
        {
            // Just a text string
            wxString text;
            ParseText(text);

            wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(wxT("TEXT"), wxSimpleHtmlTag_Text);
            tag->SetText(text);
            parent->AppendTag(tag);
        }
    }
    return true;
}

// Plain text, up until an angled bracket
bool wxSimpleHtmlParser::ParseText(wxString& text)
{
    wxChar oldChar;
    while (!Eof() && GetChar() != wxT('<') && GetChar() != wxT('&'))
    {
        wxChar ch = GetChar();
#if 1
        if (ch == wxT('\n') && !IsPreformatted())
        {
            if (ch != oldChar)
            {
                ch = wxT(' ');
                text += ch;
            }
        }
        else
#endif
        if ((ch != wxT('\t')) || IsPreformatted())
            text += ch;
        m_pos ++;

        oldChar = ch;
    }

    return true;
}

wxSimpleHtmlTag* wxSimpleHtmlParser::ParseTagHeader(bool& hasTagClose)
{
    if (IsTagStartBracket(GetChar()))
    {
        hasTagClose = false;

        m_pos ++;
        EatWhitespace();

        if (GetChar() == wxT('?'))
            m_pos++;

        wxString word;
        ReadWord(word, true);

        EatWhitespace();

        wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(word, wxSimpleHtmlTag_Open);

        ParseAttributes(tag);

        EatWhitespace();

        if ((GetChar() == wxT('/') || GetChar() == wxT('?')) && IsTagEndBracket(GetChar(m_pos+1)))
        {
            m_pos ++;
            m_pos ++;

            hasTagClose = true;
        }
        else if (IsTagEndBracket(GetChar()))
            m_pos ++;

        return tag;
    }
    else
        return NULL;
}

wxSimpleHtmlTag* wxSimpleHtmlParser::ParseTagClose()
{
    Matches(wxT("</"), true);

    EatWhitespace();

    wxString word;
    ReadWord(word, true);

    EatWhitespace();
    m_pos ++;

    wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(word, wxSimpleHtmlTag_Close);
    return tag;
}

bool wxSimpleHtmlParser::ParseAttributes(wxSimpleHtmlTag* tag)
{
    // Parse attributes of a tag header until we reach >
    while (GetChar() != wxT('/') && GetChar() != wxT('?') && !IsTagEndBracket(GetChar()) && !Eof())
    {
        EatWhitespace();

        wxString attrName, attrValue;

        if (IsString())
        {
            ReadString(attrName, true);
            tag->AppendAttribute(attrName, wxEmptyString);
        }
        else if (IsNumeric(GetChar()))
        {
            ReadNumber(attrName, true);
            tag->AppendAttribute(attrName, wxEmptyString);
        }
        else if (GetChar() == wxT('/') || GetChar() == wxT('?'))
            break;
        else
        {
            // Try to read an attribute name/value pair, or at least a name
            // without the value
            ReadLiteral(attrName, true);
            EatWhitespace();

            if (GetChar() == wxT('='))
            {
                m_pos ++;
                EatWhitespace();

                if (IsString())
                    ReadString(attrValue, true);
                else if (!Eof() && !IsTagEndBracket(GetChar()))
                    ReadLiteral(attrValue, true);
            }
            if (!attrName.IsEmpty())
                tag->AppendAttribute(attrName, attrValue);
        }
    }
    return true;
}

// e.g. <!DOCTYPE ....>
wxSimpleHtmlTag* wxSimpleHtmlParser::ParseDirective()
{
    Matches(wxT("<!"), true);

    EatWhitespace();

    wxString word;
    ReadWord(word, true);

    EatWhitespace();

    wxSimpleHtmlTag* tag = new wxSimpleHtmlTag(word, wxSimpleHtmlTag_Directive);

    ParseAttributes(tag);

    EatWhitespace();

    if (IsTagEndBracket(GetChar()))
        m_pos ++;

    return tag;
}

wxSimpleHtmlTag* wxSimpleHtmlParser::ParseComment()
{
    // Eat the comment tag start
    Matches(wxT("<!--"), true);

    wxString text;

    while (!Eof() && !Matches(wxT("-->"), true))
    {
        text += GetChar();
        m_pos ++;
    }

    // We're in a style block, so don't throw the text away.
    // The style block is sometimes commented out in order to satisfy primitive browsers.
    wxSimpleHtmlTag* tag = NULL;
    if (m_lastOpenStyleTag)
    {
        tag = new wxSimpleHtmlTag(wxT("TEXT"), wxSimpleHtmlTag_Text);
        tag->SetText(text);
    }

    EatWhitespace();

    return tag;
}

bool wxSimpleHtmlParser::EatWhitespace(bool strictlyNone)
{
    int oldPos = m_pos;
    while (!Eof() && IsWhitespace(GetChar()))
        m_pos ++;

    // Restore some whitespace if we didn't find another tag, otherwise
    // we get stuff running together.
    // Actually, always restore at least one character of whitespace
    // if strictlyNone is false. BUT - we must clean up text afterwards.

    if (!strictlyNone && m_pos > oldPos /* && GetChar() != wxT('<') && GetChar(m_pos-1) != wxT('\n') */)
        m_pos --;

    return true;
}

bool wxSimpleHtmlParser::EatWhitespace(int& pos)
{
    while (!Eof(pos) && IsWhitespace(GetChar(pos)))
        pos ++;
    return true;
}

bool wxSimpleHtmlParser::ReadString(wxString& str, bool eatIt)
{
    int pos = m_pos;
    if (GetChar(pos) == (int) '"' || GetChar(pos) == (int) '\'')
    {
        wxChar quoteChar = GetChar(pos);

        pos ++;
        while (!Eof(pos) && GetChar(pos) != (int) quoteChar)
        {
            // TODO: how are quotes escaped in HTML?
            str += (wxChar) GetChar(pos);
            pos ++;
        }
        if (GetChar(pos) == (int) quoteChar)
            pos ++;
        if (eatIt)
            m_pos = pos;
        return true;
    }
    else
        return false;
}

bool wxSimpleHtmlParser::ReadWord(wxString& str, bool eatIt)
{
    int pos = m_pos;

    if (!IsAlpha(GetChar(pos)) && GetChar(pos) != wxT(':'))
        return false;

    str += (wxChar) GetChar(pos) ;
    pos ++;

    while (!Eof(pos) && (GetChar(pos) == wxT(':') || IsWordChar(GetChar(pos))))
    {
        str += (wxChar) GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    return true;
}

bool wxSimpleHtmlParser::ReadNumber(wxString& str, bool eatIt)
{
    int pos = m_pos;

    if (!IsNumeric(GetChar(pos)))
        return false;

    str += (wxChar) GetChar(pos) ;
    pos ++;

    while (!Eof(pos) && IsNumeric(GetChar(pos)))
    {
        str += (wxChar) GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    return true;
}

// Could be number, string, whatever, but read up until whitespace or end of tag (but not a quoted string)
bool wxSimpleHtmlParser::ReadLiteral(wxString& str, bool eatIt)
{
    int pos = m_pos;

    while (!Eof(pos) && !IsWhitespace(GetChar(pos)) && !IsTagEndBracket(GetChar(pos)) && GetChar(pos) != wxT('='))
    {
        str += GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    return true;
}

bool wxSimpleHtmlParser::IsTagClose()
{
    return Matches(wxT("</"));
}

bool wxSimpleHtmlParser::IsComment()
{
    return Matches(wxT("<!--"));
}

bool wxSimpleHtmlParser::IsDirective()
{
    return Matches(wxT("<!"));
}

bool wxSimpleHtmlParser::IsString()
{
    return (GetChar() == (int) '"' || GetChar() == (int) '\'' );
}

bool wxSimpleHtmlParser::IsWord()
{
    return (IsAlpha(GetChar()));
}

bool wxSimpleHtmlParser::IsTagStartBracket(int ch)
{
    return (ch == wxT('<'));
}

bool wxSimpleHtmlParser::IsTagEndBracket(int ch)
{
    return (ch == wxT('>'));
}

bool wxSimpleHtmlParser::IsWhitespace(int ch)
{
    return ((ch == 13) || (ch == 10) || (ch == 32) || (ch == (int) '\t')) ;
}

bool wxSimpleHtmlParser::IsAlpha(int ch)
{
    return (wxIsalpha((wxChar) ch) != 0);
}

bool wxSimpleHtmlParser::IsWordChar(int ch)
{
    return (wxIsalpha((wxChar) ch) != 0 || ch == wxT('-') || ch == wxT('_') || IsNumeric(ch));
}

bool wxSimpleHtmlParser::IsNumeric(int ch)
{
    return (wxIsdigit((wxChar) ch) != 0 || ch == wxT('-') || ch == wxT('.')) ;
}

// Matches this string (case insensitive)
bool wxSimpleHtmlParser::Matches(const wxString& tok, bool eatIt)
{
    wxString text(m_text.Mid(m_pos, tok.Length()));
    bool success = (text.CmpNoCase(tok) == 0) ;
    if (success && eatIt)
    {
        m_pos += tok.Length();
    }
    return success;
}

// Safe way of getting a character
int wxSimpleHtmlParser::GetChar(size_t i) const
{
    if (i >= (size_t) m_length)
        return -1;
    return m_text[i];
}

int wxSimpleHtmlParser::GetChar() const
{
    if (m_pos >= m_length)
        return -1;
    return m_text[m_pos];
}

void wxSimpleHtmlParser::Clear()
{
    if (m_topLevel)
        delete m_topLevel;
    m_topLevel = NULL;
    //if (m_styleSheet)
    //    delete m_styleSheet;
    //m_styleSheet = NULL;
    m_text = wxEmptyString;
    m_pos = 0;
    m_length = 0;
}

// Write this file
void wxSimpleHtmlParser::Write(wxOutputStream& stream)
{
    if (m_topLevel)
        m_topLevel->Write(stream);
}

bool wxSimpleHtmlParser::WriteFile(wxString& filename)
{
    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        Write(fstream);
        return true;
    }
    else
        return false;
}

// Eats all TEXT nodes
void wxSimpleHtmlParser::EatText(wxSimpleHtmlTag** tag)
{
    while ((*tag) && (*tag)->NameIs(wxT("TEXT")))
        (*tag) = (*tag)->GetNext();
}

// Eats all whitespace after this node, potentially deleting text within the TEXT nodes.
void wxSimpleHtmlParser::EatWhitespaceTagsAfter(wxSimpleHtmlTag* tag)
{
    wxSimpleHtmlTag* t = tag->GetNext();
    while (t)
    {
        if (t->NameIs(wxT("TEXT")))
        {
            if (t->GetText().Length() == 0)
                t = t->GetNext();
            else
            {
                while (t->GetText().Length() > 0 && IsWhitespace(t->GetText()[0]))
                {
                    t->m_text = t->m_text.Mid(1);
                }
                if (t->m_text.Length() > 0)
                    break;
                else
                    t = t->GetNext();
            }
        }
        else
            break;
    }
}

// Eats newline after this node, potentially deleting text within the TEXT nodes.
void wxSimpleHtmlParser::EatNewLineAfter(wxSimpleHtmlTag* tag)
{
    wxSimpleHtmlTag* t = tag->GetNext();
    if (t->NameIs(wxT("TEXT")))
    {
        if (t->GetText().Length() == 0)
            t = t->GetNext();
        if (t && t->NameIs(wxT("TEXT")) && t->GetText().Length() > 0 && t->GetText()[0] == wxT('\n'))
        {
            t->m_text = t->m_text.Mid(1);
        }
    }
}

/*
 * wxSimpleHtmlTag
 * Representation of a tag or chunk of text
 */

wxSimpleHtmlTag::wxSimpleHtmlTag(const wxString& tagName, int tagType)
{
    Init();

    m_name = tagName;
    m_type = tagType;
}

void wxSimpleHtmlTag::Init()
{
    m_name = wxEmptyString;
    m_type = wxSimpleHtmlTag_Unknown;
    m_attributes = NULL;
    m_children = NULL;
    m_lastChild = NULL;
    m_parent = NULL;
    m_next = NULL;
    m_level = 0;
}

wxSimpleHtmlTag::~wxSimpleHtmlTag()
{
    ClearAttributes();
    ClearChildren();
}

void wxSimpleHtmlTag::Copy(const wxSimpleHtmlTag& tag)
{
    m_name = tag.m_name;
    m_type = tag.m_type;
    m_parent = tag.m_parent;
    m_level = tag.m_level;

    wxSimpleHtmlAttribute* attr = tag.m_attributes;
    wxSimpleHtmlAttribute* lastAttr = NULL;
    while (attr)
    {
        wxSimpleHtmlAttribute* newAttr = new wxSimpleHtmlAttribute(* attr);
        if (lastAttr)
            lastAttr->m_next = newAttr;
        else
            m_attributes = newAttr;
        lastAttr = newAttr;
        attr = attr->m_next;
    }

    wxSimpleHtmlTag* child = tag.m_children;
    wxSimpleHtmlTag* lastTag = NULL;
    while (child)
    {
        wxSimpleHtmlTag * newTag = new wxSimpleHtmlTag(* child);
        if (lastTag)
            lastTag->m_next = newTag;
        else
            m_children = newTag;
        lastTag = newTag;
        child = child->m_next;
    }
}

//// Operations
void wxSimpleHtmlTag::ClearAttributes()
{
    if (m_attributes)
    {
        wxSimpleHtmlAttribute* attr = m_attributes;
        while (attr)
        {
            wxSimpleHtmlAttribute* next = attr->m_next;

            attr->m_next = NULL;
            delete attr;
            attr = next;
        }
        m_attributes = NULL;
    }
}

wxSimpleHtmlAttribute* wxSimpleHtmlTag::FindAttribute(const wxString& name) const
{
    wxSimpleHtmlAttribute* attr = m_attributes;
    while (attr)
    {
        if (attr->GetName().CmpNoCase(name) == 0)
        {
            return attr;
        }
        attr = attr->m_next;
    }
    return NULL;
}

void wxSimpleHtmlTag::AppendAttribute(const wxString& name, const wxString& value)
{
    wxSimpleHtmlAttribute* attr = new wxSimpleHtmlAttribute(name, value);
    if (m_attributes)
    {
        // Find tail
        wxSimpleHtmlAttribute* last = m_attributes;
        while (last->m_next)
            last = last->m_next;

        last->m_next = attr;
    }
    else
        m_attributes = attr;
}

void wxSimpleHtmlTag::ClearChildren()
{
    if (m_children)
    {
        wxSimpleHtmlTag* child = m_children;
        while (child)
        {
            wxSimpleHtmlTag* next = child->m_next;

            child->m_next = NULL;
            delete child;
            child = next;
        }
        m_children = NULL;
        m_lastChild = NULL;
    }
}

void wxSimpleHtmlTag::AppendTag(wxSimpleHtmlTag* tag)
{
    if (m_children)
    {
        wxSimpleHtmlTag* last = m_lastChild;
        if (!last)
        {
            wxSimpleHtmlTag* last = m_children;
            while (last->m_next)
                last = last->m_next;
        }

        last->m_next = tag;
        tag->m_parent = this;

        m_lastChild = tag;
    }
    else
    {
        m_children = tag;
        m_lastChild = tag;
    }
}

// Gets the text from this tag and its descendants
wxString wxSimpleHtmlTag::GetTagText()
{
    wxString text;
    if (m_children)
    {
        wxSimpleHtmlTag* tag = m_children;
        while (tag)
        {
            text += tag->GetTagText();
            tag = tag->m_next;
        }
        return text;
    }
    else if (GetType() == wxSimpleHtmlTag_Text)
        return GetText();
    else
        return wxEmptyString;
}

int wxSimpleHtmlTag::GetAttributeCount() const
{
    int count = 0;
    wxSimpleHtmlAttribute* attr = m_attributes;
    while (attr)
    {
        count ++;
        attr = attr->m_next;
    }
    return count;
}

wxSimpleHtmlAttribute* wxSimpleHtmlTag::GetAttribute(int i) const
{
    int count = 0;
    wxSimpleHtmlAttribute* attr = m_attributes;
    while (attr)
    {
        if (count == i)
            return attr;
        count ++;
        attr = attr->m_next;
    }
    return NULL;
}

int wxSimpleHtmlTag::GetChildCount() const
{
    int count = 0;
    wxSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        count ++;
        tag = tag->m_next;
    }
    return count;
}

bool wxSimpleHtmlTag::HasAttribute(const wxString& name, const wxString& value) const
{
    wxSimpleHtmlAttribute* attr = FindAttribute(name);

    return (attr && (attr->GetValue().CmpNoCase(value) == 0)) ;
}

bool wxSimpleHtmlTag::HasAttribute(const wxString& name) const
{
    return FindAttribute(name) != NULL ;
}

bool wxSimpleHtmlTag::GetAttributeValue(wxString& value, const wxString& attrName)
{
    wxSimpleHtmlAttribute* attr = FindAttribute(attrName);
    if (attr)
    {
        value = attr->GetValue();
        return true;
    }
    else
        return false;
}

wxString wxSimpleHtmlTag::GetAttributeValue(const wxString& attrName)
{
    wxString str;
    GetAttributeValue(str, attrName);
    return str;
}

// Search forward from this tag until we find a tag with this name & attribute 
wxSimpleHtmlTag* wxSimpleHtmlTag::FindTag(const wxString& tagName, const wxString& attrName)
{
    wxSimpleHtmlTag* tag = m_next;
    while (tag)
    {
        if (tag->NameIs(tagName) && (attrName.IsEmpty() || tag->FindAttribute(attrName)))
            return tag;

        tag = tag->m_next;
    }
    return NULL;
}

bool wxSimpleHtmlTag::FindTextUntilTagClose(wxString& text, const wxString& tagName)
{
    wxSimpleHtmlTag* tag = this;
    while (tag)
    {
        if (tag->GetType() == wxSimpleHtmlTag_Close && tag->NameIs(tagName))
            return true;

        if (tag->GetType() == wxSimpleHtmlTag_Text)
            text += tag->GetText();

        tag = tag->m_next;
    }
    return true;
}


wxSimpleHtmlTag* wxSimpleHtmlTag::GetChild(int i) const
{
    int count = 0;
    wxSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        if (count == i)
            return tag;

        count ++;
        tag = tag->m_next;
    }
    return NULL;
}

wxSimpleHtmlTag* wxSimpleHtmlTag::GetPrevious(wxSimpleHtmlTag* parent) const
{
    wxSimpleHtmlTag* tag = parent->GetChildren();
    while (tag)
    {
        if (tag->m_next == this)
            return tag;
        tag = tag->m_next;
    }

    return NULL;
}

void wxSimpleHtmlTag::Write(wxOutputStream& stream)
{
    switch (GetType())
    {
    case wxSimpleHtmlTag_Text:
        {
            stream << m_text;
            break;
        }
    case wxSimpleHtmlTag_Entity:
        {
            stream << wxT("&") << m_text << wxT(";");
            break;
        }
    case wxSimpleHtmlTag_Open:
        {
            stream << wxT("<") << m_name;
            if (GetAttributeCount() > 0)
                stream << wxT(" ");
            int i;
            for (i = 0; i < GetAttributeCount(); i++)
            {
                wxSimpleHtmlAttribute* attr = GetAttribute(i);
                attr->Write(stream);
                if (i < GetAttributeCount() - 1)
                    stream << wxT(" ");
            }
            stream << wxT(">\n");
            break;
        }
    case wxSimpleHtmlTag_Directive:
        {
            stream << wxT("<!") << m_name << wxT(" ");
            int i;
            for (i = 0; i < GetAttributeCount(); i++)
            {
                wxSimpleHtmlAttribute* attr = GetAttribute(i);
                attr->Write(stream);
                if (i < GetAttributeCount() - 1)
                    stream << wxT(" ");
            }
            stream << wxT(">\n");
            break;
        }
    case wxSimpleHtmlTag_Close:
        {
            stream << wxT("</") << m_name << wxT(">\n");
            break;
        }
    default:
        {
            break;
        }
    }
    wxSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        tag->Write(stream);
        tag = tag->m_next;
    }

}

void wxSimpleHtmlAttribute::Write(wxOutputStream& stream)
{
    if (m_value.IsEmpty())
        stream << m_name;
    else
    {
        stream << m_name;
        stream << wxT("=\"");
        stream << m_value;
        stream << wxT("\"");
    }
}

// Parse style definitions from a string
bool wxSimpleHtmlStyleSheet::ParseStyleDefinitions(const wxString& input)
{
    m_pos = 0;
    m_text = input;
    m_length = input.Length();

    while (!Eof())
    {
        EatWhitespace();
        if (Matches(wxT("@namespace")) || Matches(wxT("@charset")) || Matches(wxT("@import")) ||
            Matches(wxT("@fontdef")) /* || Matches(wxT("@font-face")) */) // Let @font-face be parsed as if a style
        {
            while (!Eof() && GetChar() != wxT(';'))
                m_pos ++;
            if (GetChar() == wxT(';'))
                m_pos ++;
        }
        else
        {
            // We read the whole CSS style selector, which
            // may have multiple selectors separated by commas,
            // and all the other syntax - we will leave that for
            // a separate interpretation phase.

            wxString selector;
            ReadLiteral(selector, wxT("{"), true /* whitespace is part of literal */);
            
            selector.Trim(true); selector.Trim(false);
            if (selector.IsEmpty())
                break;

            // No, don't want to do this, case can be important when turning HTML classes into wxRTC styles
            //selector.MakeLower();

            wxArrayString selectors;
            wxStringTokenizer tkz(selector, wxT(","));
            while ( tkz.HasMoreTokens() )
            {
                wxString tok = tkz.GetNextToken();
                tok.Trim(true); tok.Trim(false);
                selectors.Add(tok);
            }

            wxString mainSelector = selectors[0];

            // TODO: we need to merge definitions with previous definitions, if any.

            wxSimpleHtmlStyle* style = new wxSimpleHtmlStyle(mainSelector);

            EatWhitespace();
            if (GetChar() == wxT('{'))
                m_pos ++;

            while (!Eof() && GetChar() != wxT('}'))
            {
                EatWhitespace();

                if (Eof() || GetChar() == wxT('}'))
                    break;
        
                // read attribute name, attribute value
                wxString attributeName, attributeValue;

                // Read name
                ReadLiteral(attributeName, wxT(":"), true /* include whitespace */);
                EatWhitespace();
                if (GetChar() == wxT(':'))
                    m_pos ++;

                attributeName.Trim(true); attributeName.Trim(false);

                EatWhitespace();

                //if (!ReadString(attributeValue))
                    ReadLiteral(attributeValue, wxT(";}"), true /* might contain spaces */);

                attributeValue.Trim(true); attributeValue.Trim(false);

                EatWhitespace();

                if (GetChar() == wxT(';'))
                    m_pos ++;

                EatWhitespace();

                if (!attributeName.IsEmpty())
                {
                    style->AppendAttribute(attributeName, attributeValue);
                }
            }

            if (GetChar() == wxT('}'))
                m_pos ++;

            if (selector == wxT("@font-face"))
            {
                // Add the style without merging
                AddStyle(style, false /* don't merge */);
            }
            else
            {
                // Add duplicate styles for remaining comma-separated selectors
                size_t i;
                for (i = 1; i < selectors.GetCount(); i++)
                {
                    wxSimpleHtmlStyle* newStyle = new wxSimpleHtmlStyle(*style);
                    newStyle->SetName(selectors[i]);
                    AddStyle(newStyle);
                }
                
                // Style may be deleted by AddStyle if duplicate, so leave until last.
                AddStyle(style);
            }
        }
    }

    return true;
}

// Add style, first checking whether we need to merge with previous definition.
void wxSimpleHtmlStyleSheet::AddStyle(wxSimpleHtmlStyle* style, bool merge)
{
    wxSimpleHtmlSelector sel(style->GetName());
    sel.Parse(0);

    if (sel.IsSimpleDefinition() && merge)
    {
#if 0
        wxArrayString parentClasses;
        wxString leafClass = sel.GetLeafClass();
        if (leafClass.IsEmpty())
        {
            int i = 0;
            i ++;
        }
        wxSimpleHtmlStyle* existingStyle = FindClass(leafClass, parentClasses);
#endif
        wxSimpleHtmlStyle* existingStyle = FindClass(style->GetName());
        if (existingStyle)
        {
            Merge(existingStyle, style);
            delete style;
            return;
        }
    }
    AppendTag(style);
}

// Merge style into existingStyle
void wxSimpleHtmlStyleSheet::Merge(wxSimpleHtmlStyle* existingStyle, wxSimpleHtmlStyle* style)
{
    // Append attributes to existing style
    wxSimpleHtmlAttribute* attr = style->m_attributes;
    wxSimpleHtmlAttribute* lastAttr = existingStyle->m_attributes;
    while (lastAttr && lastAttr->m_next)
        lastAttr = lastAttr->m_next;

    while (attr)
    {
        wxSimpleHtmlAttribute* newAttr = new wxSimpleHtmlAttribute(* attr);
        if (lastAttr)
            lastAttr->m_next = newAttr;
        else
            existingStyle->m_attributes = newAttr;
        lastAttr = newAttr;
        attr = attr->m_next;
    }
}

// Create a single class that combined several specified classes, so we can treat
// the multiple classes as a single class when processing
wxSimpleHtmlStyle* wxSimpleHtmlStyleSheet::CreateCombinedClass(const wxString& classes, const wxString& newClassName)
{
    wxString classes1(classes);
    // Just in case of stray spaces
    classes1.Replace(wxT("  "), wxT(" "));
    wxArrayString arr(DataUtilities::StringToArray(classes1, wxT(" ")));

    wxSimpleHtmlStyle* newClass = new wxSimpleHtmlStyle;
    newClass->m_name = newClassName;

    wxArrayString prefixes;
    prefixes.Add(wxEmptyString);
    prefixes.Add(wxT("span."));
    prefixes.Add(wxT("p."));
    prefixes.Add(wxT("div."));
    prefixes.Add(wxT("img."));

    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        const wxString& name(arr[i]);
        size_t j;
        for (j = 0; j < prefixes.GetCount(); j++)
        {
            wxString n(prefixes[j] + name);
            wxSimpleHtmlStyle* s = FindClass(n);
            if (s)
            {
                Merge(newClass, s);
                break;
            }
        }
    }

    AppendTag(newClass);
    return newClass;
}

// Parse a style="" value
bool wxSimpleHtmlStyleSheet::ParseInlineStyle(wxSimpleHtmlStyle* style, const wxString& text)
{
    style->ClearAttributes();

    m_pos = 0;
    m_text = text;
    m_length = text.Length();

    while (!Eof())
    {
        EatWhitespace();

        if (Eof())
            break;
        
        // read attribute name, attribute value
        wxString attributeName, attributeValue;
        
        // Read name and eat the ':'
        ReadLiteral(attributeName, wxT(":"));
        attributeName.Trim(true); attributeName.Trim(false);

        if (attributeName.IsEmpty())
            break;
        
        EatWhitespace();
        if (GetChar() == wxT(':'))
            m_pos ++;
        
        EatWhitespace();
        ReadLiteral(attributeValue, wxT(";}"), true /* include whitespace */);
        attributeValue.Trim(true); attributeValue.Trim(false);
        
        if (GetChar() == wxT(';'))
            m_pos ++;
        
        EatWhitespace();
        
        if (!attributeName.IsEmpty())
        {
            style->AppendAttribute(attributeName, attributeValue);
        }
    }

    return true;
}

bool wxSimpleHtmlStyleSheet::EatWhitespace(bool strictlyNone)
{
    int oldPos = m_pos;
    while (!Eof() && IsWhitespace(GetChar()))
        m_pos ++;

    while (Matches(wxT("/*")))
    {
        Matches(wxT("/*"), true); // eat
        wxString text;
        while (!Eof() && !Matches(wxT("*/"), true))
        {
            text += GetChar();
            m_pos ++;
        }
        while (!Eof() && IsWhitespace(GetChar()))
            m_pos ++;
    }

    // Restore some whitespace if we didn't find another tag, otherwise
    // we get stuff running together.
    if (!strictlyNone && m_pos > oldPos && GetChar() != wxT('<') && GetChar(m_pos-1) != wxT('\n'))
        m_pos --;

    return true;
}

bool wxSimpleHtmlStyleSheet::EatWhitespace(int& pos)
{
    while (!Eof(pos))
    {
        if (IsWhitespace(GetChar(pos)))
            pos ++;
        // Eat comments
        else if (GetChar(pos) == wxT('/') && GetChar(pos+1) == wxT('*'))
        {
            pos ++;
            pos ++;

            while (!Eof(pos) && !(GetChar(pos) == wxT('*') && GetChar(pos+1) == wxT('/')))
                pos ++;

            if (Eof(pos))
                break;
            else if (GetChar(pos) == wxT('*') && GetChar(pos+1) == wxT('/'))
            {
                pos ++;
                pos ++;
            }
        }
        else
            break;
    }

    return true;
}

// Could be number, string, whatever, but read up until whitespace or end of tag (but not a quoted string)
bool wxSimpleHtmlStyleSheet::ReadLiteral(wxString& str, const wxString& untilChars, bool includeWhitespace)
{
    int pos = m_pos;

    while (!Eof(pos) && (includeWhitespace || !IsWhitespace(GetChar(pos))) && untilChars.Find(GetChar(pos)) == wxNOT_FOUND)
    {
        str += GetChar(pos);
        pos ++;
    }
    m_pos = pos;

    return true;
}

bool wxSimpleHtmlStyleSheet::ReadString(wxString& str)
{
    int pos = m_pos;
    if (GetChar(pos) == (int) '"' || GetChar(pos) == (int) '\'')
    {
        wxChar quoteChar = GetChar(pos);

        pos ++;
        while (!Eof(pos) && GetChar(pos) != (int) quoteChar)
        {
            // TODO: how are quotes escaped in HTML?
            str += (wxChar) GetChar(pos);
            pos ++;
        }
        if (GetChar(pos) == quoteChar)
            pos ++;
        m_pos = pos;
        return true;
    }
    else
        return false;
}

bool wxSimpleHtmlStyleSheet::IsWhitespace(int ch)
{
    return ((ch == 13) || (ch == 10) || (ch == 32) || (ch == (int) '\t')) ;
}

// Matches this string (case insensitive)
bool wxSimpleHtmlStyleSheet::Matches(const wxString& tok, bool eatIt)
{
    wxString text(m_text.Mid(m_pos, tok.Length()));
    bool success = (text.CmpNoCase(tok) == 0) ;
    if (success && eatIt)
    {
        m_pos += tok.Length();
    }
    return success;
}

// Safe way of getting a character
wxChar wxSimpleHtmlStyleSheet::GetChar(size_t i) const
{
    if (i >= (size_t) m_length)
        return -1;
    return m_text[i];
}

wxChar wxSimpleHtmlStyleSheet::GetChar() const
{
    if (m_pos >= m_length)
        return -1;
    return m_text[m_pos];
}

// Find the class which is either a top-level class, or has parent classes.
wxSimpleHtmlStyle* wxSimpleHtmlStyleSheet::FindClass(const wxString& className, wxArrayString& parentClasses)
{
    wxSimpleHtmlStyle* s = (wxSimpleHtmlStyle*) GetChildren();
    while (s)
    {
        wxSimpleHtmlSelector selector(s->GetName());
        selector.Parse(0);
        // TODO: do we need to process pseudo-classes/attributes later?
        if (selector.IsSimpleDefinition())
        {
            if (selector.GetClassName() == className)
                return s;
            else if (selector.HasParentClasses())
            {
                wxArrayString classes(selector.GetAllClasses());
                if (classes.GetCount() > 0 && className == classes[classes.GetCount()-1])
                {
                    classes.RemoveAt(classes.GetCount()-1);
                    parentClasses = classes;
                    return s;
                }
            }
        }
        s = (wxSimpleHtmlStyle*) s->GetNext();
    }
    return NULL;
}

// Find the class which is either a top-level class, or has parent classes.
wxSimpleHtmlStyle* wxSimpleHtmlStyleSheet::FindClass(const wxString& className)
{
    wxSimpleHtmlStyle* s = (wxSimpleHtmlStyle*) GetChildren();
    while (s)
    {
        if (s->GetName() == className)
            return s;
        if (s->GetName().Length() > 0 && s->GetName()[0] == wxT('.'))
        {
            if (s->GetName().Mid(1) == className)
                return s;
        }
        s = (wxSimpleHtmlStyle*) s->GetNext();
    }
    return NULL;
}

wxSimpleHtmlStyleSheet* wxSimpleHtmlStyleSheet::CreateStandardSheet()
{
    wxSimpleHtmlStyleSheet* sheet = new wxSimpleHtmlStyleSheet;

    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("body"), wxT("font-family:'Times New Roman';margin-bottom:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("p"), wxT("font-size:12pt;")));

    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h1"), wxT("font-size:18pt;font-weight:bold;margin-top:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h2"), wxT("font-size:16pt;font-weight:bold;margin-top:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h3"), wxT("font-size:14pt;font-weight:bold;margin-top:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h4"), wxT("font-size:12pt;font-weight:bold;margin-top:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h5"), wxT("font-size:10pt;font-weight:bold;margin-top:8pt;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("h6"), wxT("font-size:8pt;font-weight:bold;margin-top:8pt;")));

    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("td"), wxT("margin-bottom:0;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("th"), wxT("margin-bottom:0;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("caption"), wxT("margin-bottom:0;margin-top:0;text-align:center;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("center"), wxT("text-align:center;")));
    sheet->AddStyle(new wxSimpleHtmlStyle(wxT("blockquote"), wxT("margin-left:1cm;")));

    return sheet;
}

void wxSimpleHtmlSelector::Init()
{
    m_currentSelectorIndex = 0;
    m_isAdjacent = false;
    m_isDescendant = false;
    m_isDirectDescendant = false;
    m_isTopLevelDefinition = false;
}

// The current selector number (0-based)
void wxSimpleHtmlSelector::SetCurrentSelectorIndex(int which)
{
    m_currentSelectorIndex = which;

    if (!m_selectors.IsEmpty())
    {
        if (!IsMultiple())
            m_selector = m_selectors;
        else
        {
            wxArrayString selectors;
            wxStringTokenizer tkz(m_selectors, wxT(","));
            while ( tkz.HasMoreTokens() )
            {
                selectors.Add(tkz.GetNextToken());
            }

            if (which < (int) selectors.GetCount())
            {
                m_selector = selectors[which];
                m_selector.Trim(true); m_selector.Trim(false); 
            }
        }
    }
}

// Reset the values for the current selector
void wxSimpleHtmlSelector::Reset()
{
    m_className = wxEmptyString;
    m_className2 = wxEmptyString;
    m_namespace = wxEmptyString;
    m_attributeName = wxEmptyString;
    m_attributeValue = wxEmptyString;
    m_pseudoClass = wxEmptyString;

    m_isAdjacent = false;
    m_isDescendant = false;
    m_isDirectDescendant = false;
    m_isTopLevelDefinition = false;
}

// Parse the selector text
// TODO: adjacent classes, <, etc. e.g. class1 class2, class1 < class2
bool wxSimpleHtmlSelector::Parse(int which)
{
    SetCurrentSelectorIndex(which);

    Reset();

    wxString selector = m_selector;

    if (selector.Find(wxT(' ')) != wxNOT_FOUND ||
        selector.Find(wxT('<')) != wxNOT_FOUND ||
        selector.Find(wxT('+')) != wxNOT_FOUND)
    {
        // For now, we don't parse complex selectors
        // such as adjacenct, descendant
        return false;
    }

    if (selector.Find(wxT('|')) != wxNOT_FOUND)
    {
        m_namespace = selector.BeforeFirst(wxT('|'));
        selector = selector.AfterFirst(wxT('|'));
    }

    if (selector.Find(wxT(':')) != wxNOT_FOUND)
    {
        m_pseudoClass = selector.AfterFirst(wxT(':'));
        selector = selector.BeforeFirst(wxT(':'));
    }

    if (selector.Find(wxT('[')) != wxNOT_FOUND)
    {
        // Parse attribute selector
        m_className = selector.BeforeFirst(wxT('['));

        wxString attr = selector.AfterFirst(wxT('[')).BeforeFirst(wxT(']'));

        if (attr.Find(wxT('=')))
        {
            m_attributeName = attr.BeforeFirst(wxT('='));
            m_attributeValue = attr.AfterFirst(wxT('='));
        }
        else
            m_attributeName = attr;
    }
    else
        m_className = selector;

    // TODO: what does the @page syntax do? Is this a pseudo-class?

    if (!m_className.IsEmpty() && m_className[0] == wxT('.'))
    {
        m_className = m_className.Mid(1);
        m_isTopLevelDefinition = true;
    }

    return true;
}

// Returns the class and any parent classes, e.g. div.name
wxArrayString wxSimpleHtmlSelector::GetAllClasses() const
{
    wxArrayString classes;
    wxStringTokenizer tkz(m_selector, wxT("."));
    while ( tkz.HasMoreTokens() )
    {
        wxString tok = tkz.GetNextToken();
        tok.Trim(true); tok.Trim(false);
        classes.Add(tok);
    }
    return classes;
}

// Returns true if isn't a complex selector, e.g. psuedo-class etc.
bool wxSimpleHtmlSelector::IsSimpleDefinition() const
{
    return m_selector.Find(wxT(' ')) == wxNOT_FOUND && m_selector.Find(wxT('>')) == wxNOT_FOUND && m_selector.Find(wxT('+')) == wxNOT_FOUND && m_selector.Find(wxT('[')) == wxNOT_FOUND && m_selector.Find(wxT(':')) == wxNOT_FOUND && m_selector.Find(wxT('|')) == wxNOT_FOUND;
}

wxString wxSimpleHtmlSelector::GetLeafClass() const
{
    if (HasParentClasses())
    {
        wxArrayString classes(GetAllClasses());
        if ((classes.GetCount() > 1) && !classes[classes.GetCount()-1].IsEmpty())
        {
            return classes[classes.GetCount()-1];
        }
    }
    return GetClassName();
}

wxSimpleHtmlStyle::wxSimpleHtmlStyle(const wxString& name, const wxString& inlineStyle, bool isPara)
{
    Init();

    m_name = name;
    m_isParagraphStyle = isPara;

    if (!inlineStyle.IsEmpty())
    {
        wxSimpleHtmlStyleSheet styleParser;
        bool success = styleParser.ParseInlineStyle(this, inlineStyle);
        wxUnusedVar(success);
        wxASSERT(success);
    }
}

wxSimpleHtmlStyle::~wxSimpleHtmlStyle()
{
    if (m_richTextAttr)
    {
        delete m_richTextAttr;
        m_richTextAttr = NULL;
    }
}

void wxSimpleHtmlStyle::Copy(const wxSimpleHtmlStyle& style)
{
    if (m_richTextAttr)
    {
        delete m_richTextAttr;
        m_richTextAttr = NULL;
    }

    if (style.m_richTextAttr)
    {
        m_richTextAttr = new wxRichTextAttr;
        (*m_richTextAttr) = *(style.m_richTextAttr);
    }

    m_extraInfo = style.m_extraInfo;

    wxSimpleHtmlTag::Copy(style);
}

void wxSimpleHtmlStyle::SetRichTextAttr(const wxRichTextAttr& attr)
{
    if (!m_richTextAttr)
        m_richTextAttr = new wxRichTextAttr;
    (*m_richTextAttr) = attr;
}

wxRichTextAttr wxSimpleHtmlStyle::GetRichTextAttr() const
{
    if (m_richTextAttr)
        return *m_richTextAttr;
    else
        return wxRichTextAttr();
}

int wxSimpleHtmlRecursionHelper::StartTag(const wxString& tag)
{
    int idx = m_tags.Index(tag);
    if (idx == -1)
    {
        m_tags.Add(tag);
        m_tagCounters.Add(0);
        idx = int(m_tags.GetCount())-1;
    }
    m_tagCounters[idx] ++;
    return m_tagCounters[idx];
}

int wxSimpleHtmlRecursionHelper::EndTag(const wxString& tag)
{
    int idx = m_tags.Index(tag);
    if (idx != -1)
    {
        int level = m_tagCounters[idx];
        m_tagCounters[idx] --;
        return level;
    }
    return 0;
}

int wxSimpleHtmlRecursionHelper::GetTagCount(const wxString& tag) const
{
    int idx = m_tags.Index(tag);
    if (idx != -1)
    {
        return m_tagCounters[idx];
    }
    else
        return 0;
}

void wxSimpleHtmlRecursionHelper::AssignLevels(wxSimpleHtmlParser* parser)
{
    wxSimpleHtmlTag* tag = parser->GetTopLevelTag()->GetChildren();
    while (tag)
    {
        if (tag->GetType() == wxSimpleHtmlTag_Open)
        {
            tag->SetLevel(StartTag(tag->GetName()));
        }
        else if (tag->GetType() == wxSimpleHtmlTag_Close)
        {
            // EndTag returns the level before the tag is closed, so it
            // matches the start tag level.
            tag->SetLevel(EndTag(tag->GetName()));
        }

        tag = tag->GetNext();
    }
}

// Skips an element that's at a deeper level
bool wxSimpleHtmlRecursionHelper::SkipDeeperElement(wxSimpleHtmlTag** tag, const wxString& tagName, int tagLevel)
{
    if ((*tag) && (*tag)->NameIs(tagName) && (*tag)->IsOpen() && (*tag)->GetLevel() > tagLevel)
    {
        int newLevel = (*tag)->GetLevel();
        while ((*tag))
        {
            // Stop when we've reached the end tag of the element we initially saw
            if ((*tag)->NameIs(tagName) && (*tag)->IsClose() && (*tag)->GetLevel() == newLevel)
            {
                (*tag) = (*tag)->GetNext();
                return true;
            }
            (*tag) = (*tag)->GetNext();
        }
    }
    return false;
}

WX_DEFINE_OBJARRAY(wxCSSPropertyArray);

bool wxCSSProperty::operator==(const wxCSSProperty& prop) const
{
    if (m_values.GetCount() != prop.m_values.GetCount())
        return false;

    if (m_types.GetCount() != prop.m_types.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_values.GetCount(); i++)
        if (m_values[i] != prop.m_values[i])
            return false;
    for (i = 0; i < m_types.GetCount(); i++)
        if (m_types[i] != prop.m_types[i])
            return false;
    return true;
}

// Add a value
void wxCSSProperty::AddValue(const wxString& value, int type)
{
    m_values.Add(value);
    m_types.Add(type);
}

bool wxCSSPropertyParser::operator==(const wxCSSPropertyParser& parser) const
{
    if (m_alternatives.GetCount() != parser.m_alternatives.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_alternatives.GetCount(); i++)
        if (!(m_alternatives[i] == parser.m_alternatives[i]))
            return false;
    return true;
}

// Parse value
bool wxCSSPropertyParser::Parse(const wxString& overallValue, bool preserveWhitespace)
{
    Clear();

    if (overallValue.IsEmpty())
        return true;

    wxArrayString alternatives;
    if (preserveWhitespace)
        alternatives = DataUtilities::SplitString(overallValue, wxT(","));
    else
        alternatives = DataUtilities::StringToArray(overallValue, wxT(","));

    size_t a;
    for (a = 0; a < alternatives.GetCount(); a++)
    {
        const wxString& value = alternatives[a];
        wxCSSProperty prop;
        wxString currentValue;
        int len = value.Length();
        int i = 0;
        while (i < len)
        {
            if (!EatWhitespace(value, i))
                return true;

            if (value[i] == wxT('\'') || value[i] == wxT('"'))
            {
                // Eat quoted string
                wxChar untilChar = value[i];
                i ++;

                EatString(currentValue, untilChar, value, i);
                prop.m_values.Add(currentValue);
                prop.m_types.Add(1);
                currentValue = wxEmptyString;
            }
            else
            {
                // Eat until space (but consume strings with spaces within quotes)
                EatString(currentValue, wxT(' '), value, i);
                prop.m_values.Add(currentValue);
                prop.m_types.Add(0); // not a string
                currentValue = wxEmptyString;
            }
        }

        m_alternatives.Add(prop);
    }

    return true;
}

// Helper assuming one alternative (comma-separated values, application rather than CSS
// syntax) and getting just the first value if there is a second null version,
// myvalue null. Returns the number of values, or zero if there were alternatives.
int wxCSSPropertyParser::GetFirstAlternativePropertyValues(const wxString& prop, wxArrayString& values) const
{
    if (GetAlternatives().GetCount() > 0)
    {
        // Assume only one 'alternative' (comma-separated property values in Jutoh syntax)
        const wxCSSProperty& prop(GetAlternatives()[0]);
        size_t i;
        for (i = 0; i < prop.GetCount(); i++)
            values.Add(prop.GetValue(i));
        return (int) values.GetCount();
    }
    else
        return 0;
}

bool wxCSSPropertyParser::EatWhitespace(const wxString& value, int& i) const
{
    while (i < (int) value.Length())
    {
        if (value[i] == wxT(' ') || value[i] == wxT('\t') || value[i] == wxT('\n'))
            i ++;
        else
            break;
    }
    return i < (int) value.Length();
}

// Eat a string or non-string
bool wxCSSPropertyParser::EatString(wxString& str, const wxChar& untilChar, const wxString& value, int& i) const
{
    int singleQuoteCount = 0;
    int doubleQuoteCount = 0;
    while (i < (int) value.Length())
    {
        if (singleQuoteCount == 0 && doubleQuoteCount == 0 && value[i] == untilChar)
        {
            i ++;
            return true;
        }

        if (value[i] == wxT('\''))
        {
            if (singleQuoteCount > 0)
                singleQuoteCount = 0;
            else
                singleQuoteCount = 1;
        }

        else if (value[i] == wxT('"'))
        {
            if (doubleQuoteCount > 0)
                doubleQuoteCount = 0;
            else
                doubleQuoteCount = 1;
        }

        str += value[i];
        i ++;
    }
    return false;
}

// Compose back into a CSS value
wxString wxCSSPropertyParser::Compose(bool useSingleQuotes) const
{
    wxChar quote = wxT('\'');
    if (!useSingleQuotes)
        quote = wxT('"');

    wxString value;
    size_t a;
    for (a = 0; a < m_alternatives.GetCount(); a++)
    {
        const wxCSSProperty& prop = m_alternatives[a];
        size_t i;
        for (i = 0; i < prop.m_values.GetCount(); i++)
        {
            if (prop.m_types[i] == 1)
            {
                value << quote;
                value << prop.m_values[i];
                value << quote;
            }
            else
                value << prop.m_values[i];
            if ((int) i < (int) (prop.m_values.GetCount()-1))
                value << wxT(" ");
        }
        if (a < (m_alternatives.GetCount()-1))
            value << wxT(",");
    }

    return value;
}

wxString wxCSSPropertyParser::GetURL(const wxString& value)
{
    wxString url = value;
    url.Trim(true);
    url.Trim(false);
    url.Replace(wxT("url("), wxEmptyString);
    if (url.Length() > 0 && url[url.Length()-1] == wxT(')'))
        url = url.Mid(0, url.Length()-1);
    if (url.Length() > 0 && (url[0] == wxT('\'') || url[0] == wxT('\"')))
        url = url.Mid(1);
    if (url.Length() > 0 && (url[url.Length()-1] == wxT('\'') || url[url.Length()-1] == wxT('\"')))
        url = url.Mid(0, url.Length()-1);
    return url;
}
