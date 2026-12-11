/////////////////////////////////////////////////////////////////////////////
// Name:        htmlparser.cpp
// Purpose:     Simple HTML parser
// Author:      Julian Smart
// Modified by: This has been modified to require more complex usage
//              than I would like, so this is now local to Guide for
//              file loading purposes only.
// Created:     2002-09-25
// RCS-ID:      $Id: pmhtmlparser.cpp,v 1.1 2005/12/01 06:51:02 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/textfile.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#include <ctype.h>

#include "guide/pmhtmlparser.h"
#include "guide/pmutils.h"

#if 0
/// Useful insertion operators for wxOutputStream.
static wxOutputStream& operator <<(wxOutputStream& stream, const wxString& s)
{
    wxTextOutputStream txt(stream); // This is to make sure the line-ending is native!

    txt.WriteString(s);
    return stream;
}
#endif

#if 0 // Gives warning because not used...
static wxOutputStream& operator <<(wxOutputStream& stream, long l)
{
    wxString str;
    str.Printf("%ld", l);
    return stream << str;
}

static wxOutputStream& operator <<(wxOutputStream& stream, const char c)
{
    wxString str;
    str.Printf("%c", c);
    return stream << str;
}
#endif // 0

/*
 * pmSimpleHtmlAttribute
 * Representation of an attribute
 */

pmSimpleHtmlParser::pmSimpleHtmlParser()
{
    m_topLevel = NULL;
    m_pos = 0;
}


pmSimpleHtmlParser::~pmSimpleHtmlParser()
{
    Clear();
}

bool pmSimpleHtmlParser::ParseFile(const wxString& filename)
{
    wxTextFile textFile;

    bool success = textFile.Open(filename);
    if (!success)
        success = textFile.Open(filename, wxConvISO8859_1);

    if (success)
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

#if 0
        for ( line = textFile.GetFirstLine(); !textFile.Eof(); line = textFile.GetNextLine() )
        {
            text += line;
            if (!textFile.Eof())
                text += wxT("\n");
        }
#endif

        return ParseString(text);
    }
    else
        return FALSE;
}

bool pmSimpleHtmlParser::ParseString(const wxString& str)
{
    Clear();

    m_pos = 0;
    m_text = str;
    m_length = str.Length();

    m_topLevel = new pmSimpleHtmlTag(wxT("TOPLEVEL"), pmSimpleHtmlTag_TopLevel);

    bool bResult = ParseHtml(m_topLevel);

    wxASSERT(bResult); // Failed to parse the TAGs. 
                       // Hint: Check if every open tag has a close tag!

    return bResult;
}

// Main recursive parsing function
bool pmSimpleHtmlParser::ParseHtml(pmSimpleHtmlTag* parent)
{
    if (!parent)
        return FALSE;

    while (!Eof())
    {
        EatWhitespace();
        if (IsComment())
        {
            ParseComment();
        }
        else if (IsDirective())
        {
            pmSimpleHtmlTag* tag = ParseDirective();
            if (tag)
                parent->AppendTag(tag);
        }
        else if (IsXMLDeclaration())
        {
            pmSimpleHtmlTag* tag = ParseXMLDeclaration();
            if (tag)
                parent->AppendTag(tag);
        }
        else if (IsTagClose())
        {
            pmSimpleHtmlTag* tag = ParseTagClose();
            if (tag)
            {
                if (IsCloseTagNeeded(tag->GetName()))
                {
                    if (!parent->GetParent())
                        return FALSE;
                    parent->GetParent()->AppendTag(tag);
                    return TRUE;
                }
                else
                    parent->AppendTag(tag);
            }               
        }
        else if (IsTagStartBracket(GetChar(m_pos)))
        {
            pmSimpleHtmlTag* tag = ParseTagHeader();
            if (tag)
                parent->AppendTag(tag);

            if (IsCloseTagNeeded(tag->GetName()))
            {
                if (!ParseHtml(tag))
                    return FALSE;   // Something didn't go ok, so don't continue.
            }
        }
        else
        {
            // Just a text string
            wxString text;
            ParseText(text);

            pmSimpleHtmlTag* tag = new pmSimpleHtmlTag(wxT("TEXT"), pmSimpleHtmlTag_Text);
            tag->SetText(text);
            if(parent->GetParent())
                parent->GetParent()->AppendTag(tag);
            else
                parent->AppendTag(tag); // When this occurs it is probably the 
                                        // empty lines at the end of the file...
        }
    }
    return TRUE;
}

// Plain text, up until an angled bracket
bool pmSimpleHtmlParser::ParseText(wxString& text)
{
    while (!Eof() && GetChar(m_pos) != wxT('<'))
    {
        text += GetChar(m_pos);
        m_pos ++;
    }
    DecodeSpecialChars(text);
    return TRUE;
}

pmSimpleHtmlTag* pmSimpleHtmlParser::ParseTagHeader()
{
    if (IsTagStartBracket(GetChar(m_pos)))
    {
        m_pos ++;
        EatWhitespace();

        wxString word;
        ReadWord(word, TRUE);

        EatWhitespace();

        pmSimpleHtmlTag* tag = new pmSimpleHtmlTag(word, pmSimpleHtmlTag_Open);

        ParseAttributes(tag);

        EatWhitespace();

        if (IsTagEndBracket(GetChar(m_pos)))
            m_pos ++;

        return tag;
    }
    else
        return NULL;
}

pmSimpleHtmlTag* pmSimpleHtmlParser::ParseTagClose()
{
    Matches(wxT("</"), TRUE);

    EatWhitespace();

    wxString word;
    ReadWord(word, TRUE);

    EatWhitespace();
    m_pos ++;

    pmSimpleHtmlTag* tag = new pmSimpleHtmlTag(word, pmSimpleHtmlTag_Close);
    return tag;
}

bool pmSimpleHtmlParser::ParseAttributes(pmSimpleHtmlTag* tag)
{
    // Parse attributes of a tag header until we reach >
    while (!IsTagEndBracket(GetChar(m_pos)) && !Eof())
    {
        EatWhitespace();

        wxString attrName, attrValue;

        if (IsString())
        {
            ReadString(attrName, TRUE);
            tag->AppendAttribute(attrName, wxEmptyString);
        }
        else if (IsNumeric(GetChar(m_pos)))
        {
            ReadNumber(attrName, TRUE);
            tag->AppendAttribute(attrName, wxEmptyString);
        }
        else
        {
            // Try to read an attribute name/value pair, or at least a name
            // without the value
            ReadLiteral(attrName, TRUE);
            EatWhitespace();

            if (GetChar(m_pos) == wxT('='))
            {
                m_pos ++;
                EatWhitespace();

                if (IsString())
                    ReadString(attrValue, TRUE);
                else if (!Eof() && !IsTagEndBracket(GetChar(m_pos)))
                    ReadLiteral(attrValue, TRUE);
            }
            if (!attrName.IsEmpty())
                tag->AppendAttribute(attrName, attrValue);
        }
    }
    return TRUE;
}

// e.g. <!DOCTYPE ....>
pmSimpleHtmlTag* pmSimpleHtmlParser::ParseDirective()
{
    Matches(wxT("<!"), TRUE);

    EatWhitespace();

    wxString word;
    ReadWord(word, TRUE);

    EatWhitespace();

    pmSimpleHtmlTag* tag = new pmSimpleHtmlTag(word, pmSimpleHtmlTag_Directive);

    ParseAttributes(tag);

    EatWhitespace();

    if (IsTagEndBracket(GetChar(m_pos)))
        m_pos ++;

    return tag;
}

// e.g. <?xml .... ?>
pmSimpleHtmlTag* pmSimpleHtmlParser::ParseXMLDeclaration()
{
    Matches(wxT("<?"), TRUE);

    EatWhitespace();

    wxString word;
    ReadWord(word, TRUE);

    EatWhitespace();

    pmSimpleHtmlTag* tag = new pmSimpleHtmlTag(word, pmSimpleHtmlTag_XMLDeclaration);

    ParseAttributes(tag);

    EatWhitespace();

    if (IsTagEndBracket(GetChar(m_pos)))
        m_pos ++;

    return tag;
}

bool pmSimpleHtmlParser::ParseComment()
{
    // Eat the comment tag start
    Matches(wxT("<!--"), TRUE);

    while (!Eof() && !Matches(wxT("-->"), TRUE))
    {
        m_pos ++;
    }

    return TRUE;
}

bool pmSimpleHtmlParser::EatWhitespace()
{
    while (!Eof() && IsWhitespace(GetChar(m_pos)))
        m_pos ++;
    return TRUE;
}

bool pmSimpleHtmlParser::EatWhitespace(int& pos)
{
    while (!Eof(pos) && IsWhitespace(GetChar(pos)))
        pos ++;
    return TRUE;
}

bool pmSimpleHtmlParser::ReadString(wxString& str, bool eatIt)
{
    int pos = m_pos;
    if (GetChar(pos) == (int) '"')
    {
        pos ++;
        while (!Eof(pos) && GetChar(pos) != (int) '"')
        {
            // TODO: how are quotes escaped in HTML?
            str += (wxChar) GetChar(pos);
            pos ++;
        }
        if (GetChar(pos) == (int) '"')
            pos ++;
        if (eatIt)
            m_pos = pos;
        DecodeSpecialChars(str);
        return TRUE;
    }
    else
        return FALSE;
}

bool pmSimpleHtmlParser::ReadWord(wxString& str, bool eatIt)
{
    int pos = m_pos;

    if (!IsAlpha(GetChar(pos)))
        return FALSE;

    str += (wxChar) GetChar(pos) ;
    pos ++;

    while (!Eof(pos) && IsWordChar(GetChar(pos)))
    {
        str += (wxChar) GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    DecodeSpecialChars(str);
    return TRUE;
}

bool pmSimpleHtmlParser::ReadNumber(wxString& str, bool eatIt)
{
    int pos = m_pos;

    if (!IsNumeric(GetChar(pos)))
        return FALSE;

    str += (wxChar) GetChar(pos) ;
    pos ++;

    while (!Eof(pos) && IsNumeric(GetChar(pos)))
    {
        str += (wxChar) GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    DecodeSpecialChars(str);
    return TRUE;
}

// Could be number, string, whatever, but read up until whitespace or end of tag (but not a quoted string)
bool pmSimpleHtmlParser::ReadLiteral(wxString& str, bool eatIt)
{
    int pos = m_pos;

    while (!Eof(pos) && !IsWhitespace(GetChar(pos)) && !IsTagEndBracket(GetChar(pos)) && GetChar(pos) != wxT('='))
    {
        str += GetChar(pos);
        pos ++;
    }
    if (eatIt)
        m_pos = pos;
    DecodeSpecialChars(str);
    return TRUE;
}

bool pmSimpleHtmlParser::IsComment()
{
    return Matches(wxT("<!--"));
}

bool pmSimpleHtmlParser::IsDirective()
{
    return Matches(wxT("<!"));
}

bool pmSimpleHtmlParser::IsXMLDeclaration()
{
    return Matches(wxT("<?xml"));
}

bool pmSimpleHtmlParser::IsString()
{
    return (GetChar(m_pos) == (int) '"') ;
}

bool pmSimpleHtmlParser::IsWord()
{
    return (IsAlpha(GetChar(m_pos)));
}

bool pmSimpleHtmlParser::IsTagClose()
{
    return Matches(wxT("</"));
}

bool pmSimpleHtmlParser::IsTagStartBracket(int ch)
{
    return (ch == wxT('<'));
}

bool pmSimpleHtmlParser::IsTagEndBracket(int ch)
{
    return (ch == wxT('>'));
}

bool pmSimpleHtmlParser::IsWhitespace(int ch)
{
    return ((ch == 13) || (ch == 10) || (ch == 32) || (ch == (int) '\t')) ;
}

bool pmSimpleHtmlParser::IsAlpha(int ch)
{
    return (wxIsalpha((wxChar) ch) != 0);
}

bool pmSimpleHtmlParser::IsWordChar(int ch)
{
    return (wxIsalpha((wxChar) ch) != 0 || ch == wxT('-') || ch == wxT('_') || IsNumeric(ch));
}

bool pmSimpleHtmlParser::IsNumeric(int ch)
{
    return (wxIsdigit((wxChar) ch) != 0 || ch == wxT('-') || ch == wxT('.')) ;
}

bool pmSimpleHtmlParser::IsCloseTagNeeded(const wxString &name)
{
    if (name.IsSameAs(wxT("P"), FALSE)) // e.g <P>
        return FALSE;

    // ToDo add more items here.

    return TRUE;
}

// Encode/Decode Special Characters.
// See here for the used table: http://msdn.microsoft.com/library/default.asp?url=/library/en-us/xmlsql/ac_xml1_1nqk.asp
/* static */ void pmSimpleHtmlParser::DecodeSpecialChars(wxString &value)
{
    // XML translation      
    value.Replace(wxT("&gt;"),   wxT(">"),  TRUE);
    value.Replace(wxT("&lt;"),   wxT("<"),  TRUE);
    value.Replace(wxT("&quot;"), wxT("\""), TRUE);
    value.Replace(wxT("&apos;"), wxT("'"),  TRUE);
    value.Replace(wxT("&amp;"),  wxT("&"),  TRUE);    // Note: do this as last to prevent replace problems.
}

/* static */ wxString pmSimpleHtmlParser::EncodeSpecialChars(const wxString &value)
{
    wxString newvalue = value;

    // XML translation      
    newvalue.Replace(wxT("&"), wxT("&amp;"),  TRUE);    // Note: do this as first to prevent replace problems.
    newvalue.Replace(wxT(">"), wxT("&gt;"),   TRUE);
    newvalue.Replace(wxT("<"), wxT("&lt;"),   TRUE);
    newvalue.Replace(wxT("\""),wxT("&quot;"), TRUE);
    newvalue.Replace(wxT("'"), wxT("&apos;"), TRUE);
    
    return newvalue;
}

// Matches this string (case insensitive)
bool pmSimpleHtmlParser::Matches(const wxString& tok, bool eatIt)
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
int pmSimpleHtmlParser::GetChar(size_t i) const
{
    if (i >= (size_t) m_length)
        return -1;
    return m_text[i];
}

void pmSimpleHtmlParser::Clear()
{
    if (m_topLevel)
        delete m_topLevel;
    m_topLevel = NULL;
    m_text = wxEmptyString;
    m_pos = 0;
    m_length = 0;
}

// Write this file
void pmSimpleHtmlParser::Write(wxOutputStream& stream)
{
    if (m_topLevel)
        m_topLevel->Write(stream);
}

bool pmSimpleHtmlParser::WriteFile(wxString& filename)
{
    wxFileOutputStream fstream(filename);
    if (fstream.Ok())
    {
        Write(fstream);
        return TRUE;
    }
    else
        return FALSE;
}

/*
 * pmSimpleHtmlTag
 * Representation of a tag or chunk of text
 */

pmSimpleHtmlTag::pmSimpleHtmlTag(const wxString& tagName, int tagType)
{
    m_name = tagName;
    m_type = tagType;
    m_attributes = NULL;
    m_children = NULL;
    m_parent = NULL;
    m_next = NULL;
}

pmSimpleHtmlTag::~pmSimpleHtmlTag()
{
    ClearAttributes();
    ClearChildren();
}

//// Operations
void pmSimpleHtmlTag::ClearAttributes()
{
    if (m_attributes)
    {
        pmSimpleHtmlAttribute* attr = m_attributes;
        while (attr)
        {
            pmSimpleHtmlAttribute* next = attr->m_next;

            attr->m_next = NULL;
            delete attr;
            attr = next;
        }
        m_attributes = NULL;
    }
}

pmSimpleHtmlAttribute* pmSimpleHtmlTag::FindAttribute(const wxString& name) const
{
    pmSimpleHtmlAttribute* attr = m_attributes;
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

void pmSimpleHtmlTag::AppendAttribute(const wxString& name, const wxString& value)
{
    pmSimpleHtmlAttribute* attr = new pmSimpleHtmlAttribute(name, value);
    if (m_attributes)
    {
        // Find tail
        pmSimpleHtmlAttribute* last = m_attributes;
        while (last->m_next)
            last = last->m_next;

        last->m_next = attr;
    }
    else
        m_attributes = attr;
}

void pmSimpleHtmlTag::ClearChildren()
{
    if (m_children)
    {
        pmSimpleHtmlTag* child = m_children;
        while (child)
        {
            pmSimpleHtmlTag* next = child->m_next;

            child->m_next = NULL;
            delete child;
            child = next;
        }
        m_children = NULL;
    }
}

void pmSimpleHtmlTag::RemoveChild(pmSimpleHtmlTag *remove)
{
    if (m_children)
    {
        pmSimpleHtmlTag* child = m_children;
        pmSimpleHtmlTag* prev = NULL;
        while (child)
        {
            pmSimpleHtmlTag* next = child->m_next;

            if (child == remove)
            {
                child->m_next = NULL;
                delete child;
                
                if (prev != NULL)
                    prev->m_next = next;
                else
                    m_children = next;

                return;
            }
            prev = child;
            child = next;
        }
    }
}

void pmSimpleHtmlTag::AppendTag(pmSimpleHtmlTag* tag)
{
    if (!tag)
        return;

    if (m_children)
    {
        // Find tail
        pmSimpleHtmlTag* last = m_children;
        while (last->m_next)
            last = last->m_next;

        last->m_next = tag;        
    }
    else
    {
        m_children = tag;
    }

    tag->m_parent = this;
}

void pmSimpleHtmlTag::AppendTagAfterUs(pmSimpleHtmlTag* tag)
{
    if (!tag)
        return;

    tag->m_parent = m_parent;
    tag->m_next = m_next;
    m_next = tag;
}

// Gets the text from this tag and its descendants
wxString pmSimpleHtmlTag::GetTagText()
{
    wxString text;
    if (m_children)
    {
        pmSimpleHtmlTag* tag = m_children;
        while (tag)
        {
            text += tag->GetTagText();
            tag = tag->m_next;
        }
        return text;
    }
    else if (GetType() == pmSimpleHtmlTag_Text)
        return GetText();
    else
        return wxEmptyString;
}

int pmSimpleHtmlTag::GetAttributeCount() const
{
    int count = 0;
    pmSimpleHtmlAttribute* attr = m_attributes;
    while (attr)
    {
        count ++;
        attr = attr->m_next;
    }
    return count;
}

pmSimpleHtmlAttribute* pmSimpleHtmlTag::GetAttribute(int i) const
{
    int count = 0;
    pmSimpleHtmlAttribute* attr = m_attributes;
    while (attr)
    {
        if (count == i)
            return attr;
        count ++;
        attr = attr->m_next;
    }
    return NULL;
}

int pmSimpleHtmlTag::GetChildCount() const
{
    int count = 0;
    pmSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        count ++;
        tag = tag->m_next;
    }
    return count;
}

bool pmSimpleHtmlTag::HasAttribute(const wxString& name, const wxString& value) const
{
    pmSimpleHtmlAttribute* attr = FindAttribute(name);

    return (attr && (attr->GetValue().CmpNoCase(value) == 0)) ;
}

bool pmSimpleHtmlTag::HasAttribute(const wxString& name) const
{
    return FindAttribute(name) != NULL ;
}

bool pmSimpleHtmlTag::GetAttributeValue(wxString& value, const wxString& attrName)
{
    pmSimpleHtmlAttribute* attr = FindAttribute(attrName);
    if (attr)
    {
        value = attr->GetValue();
        return TRUE;
    }
    else
        return FALSE;
}

// Search forward from this tag until we find a tag with this name & attribute 
pmSimpleHtmlTag* pmSimpleHtmlTag::FindTag(const wxString& tagName, const wxString& attrName, bool recurse)
{
    pmSimpleHtmlTag* tag = this;
    while (tag)
    {
        if (tag->NameIs(tagName) && (attrName.IsEmpty() || tag->FindAttribute(attrName)))
            return tag;

        tag = tag->m_next;
    }
    if (recurse)
    {
        tag = this;
        while (tag)
        {
            pmSimpleHtmlTag* child = tag->GetChildren();
            if (child)
            {
                pmSimpleHtmlTag* next = child->FindTag(tagName, attrName, recurse);
                if (next)
                    return next;
            }
            
            tag = tag->m_next;
        }
    }
#if 0
    pmSimpleHtmlTag* tag = m_next;
    while (tag)
    {
        if (tag->NameIs(tagName) && (attrName.IsEmpty() || tag->FindAttribute(attrName)))
            return tag;

        tag = tag->m_next;
    }
#endif
    return NULL;
}

bool pmSimpleHtmlTag::FindTextUntilTagClose(wxString& text, const wxString& tagName)
{
    pmSimpleHtmlTag* tag = this;
    while (tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Close && tag->NameIs(tagName))
            return TRUE;

        if (tag->GetType() == pmSimpleHtmlTag_Text)
            text += tag->GetText();

        tag = tag->m_next;
    }
    return TRUE;
}


pmSimpleHtmlTag* pmSimpleHtmlTag::GetChild(int i) const
{
    int count = 0;
    pmSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        if (count == i)
            return tag;

        count ++;
        tag = tag->m_next;
    }
    return NULL;
}

void pmSimpleHtmlTag::Write(wxOutputStream& stream)
{
    // Some helpers to layout the open and close tags.
    static bool sbUseTab = TRUE;
    static size_t snTabLevel = 0;

#if 0 // Enable if no tabs should be used to align the tags.
    snTabLevel = 0;
#endif

    // Handle the different types of tags we can write.
    switch (GetType())
    {
    case pmSimpleHtmlTag_Text:
        {
            stream << pmSimpleHtmlParser::EncodeSpecialChars(m_text);
            break;
        }
    case pmSimpleHtmlTag_Open:
        {
            size_t tab;
            for(tab = 0; tab < snTabLevel; tab++)
                stream << wxT("\t");
            stream << wxT("<") << pmSimpleHtmlParser::EncodeSpecialChars(m_name);
            if (GetAttributeCount() > 0)
                stream << wxT(" ");
            int i;
            for (i = 0; i < GetAttributeCount(); i++)
            {
                pmSimpleHtmlAttribute* attr = GetAttribute(i);
                attr->Write(stream);
                if (i < GetAttributeCount() - 1)
                    stream << wxT(" ");
            }            
            if(!m_children)
            {
                sbUseTab = FALSE;   // We're putting the open a close tag on the same line, 
                                    // so we don't wan't any tabs
                stream << wxT(">");
            }
            else
            {
                // sbUseTab = TRUE;
                stream << wxT(">\n");
            }
            snTabLevel++;
            break;
        }
    case pmSimpleHtmlTag_Directive:
        {
            stream << wxT("<!") << pmSimpleHtmlParser::EncodeSpecialChars(m_name) << wxT(" ");
            int i;
            for (i = 0; i < GetAttributeCount(); i++)
            {
                pmSimpleHtmlAttribute* attr = GetAttribute(i);
                attr->Write(stream);
                if (i < GetAttributeCount() - 1)
                    stream << wxT(" ");
            }
            stream << wxT(">\n");
            break;
        }
    case pmSimpleHtmlTag_XMLDeclaration:
        {
            stream << wxT("<?") << pmSimpleHtmlParser::EncodeSpecialChars(m_name) << wxT(" ");
            int i;
            for (i = 0; i < GetAttributeCount(); i++)
            {
                pmSimpleHtmlAttribute* attr = GetAttribute(i);
                attr->Write(stream);
                if (i < GetAttributeCount() - 1)
                    stream << wxT(" ");
            }
            stream << wxT(">\n\n");
            break;
        }
    case pmSimpleHtmlTag_Close:
        {
            if (snTabLevel)     // Safety to prevent going around...
                snTabLevel--;   // Reduce the tab level
            if (sbUseTab)   // Do we write the open tag and close tag on a other line?
            {
                size_t tab;
                for(tab = 0; tab < snTabLevel; tab++)
                    stream << wxT("\t");
            }
            stream << wxT("</") << pmSimpleHtmlParser::EncodeSpecialChars(m_name) << wxT(">\n");
            sbUseTab = TRUE;
            break;
        }
    default:
        {
            break;
        }
    }
    pmSimpleHtmlTag* tag = m_children;
    while (tag)
    {
        tag->Write(stream);
        tag = tag->m_next;
    }

}

void pmSimpleHtmlAttribute::Write(wxOutputStream& stream)
{
    if (m_value.IsEmpty())
        stream << pmSimpleHtmlParser::EncodeSpecialChars(m_name);
    else
    {
        stream << pmSimpleHtmlParser::EncodeSpecialChars(m_name);
        stream << wxT("=\"");
        stream << pmSimpleHtmlParser::EncodeSpecialChars(m_value);
        stream << wxT("\"");
    }
}
