/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautoreplace.cpp
// Purpose:     Auto-replace classes
// Author:      Julian Smart
// Modified by:
// Created:     2010-03-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/richtext/richtextctrl.h"
#include "wx/wfstream.h"
#include "wx/arrimpl.cpp"

#include "wx/datstrm.h"
#include "variantutils/variantutils.h"

#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextutils.h"

IMPLEMENT_CLASS(wxRichTextAutoReplaceItem, wxObject)

WX_DEFINE_OBJARRAY(wxRichTextAutoReplaceItemArray)

void wxRichTextAutoReplaceItem::Init()
{
    //m_type = wxRichTextAutoReplaceSeparateWord;
    m_enabled = true;
}

wxRichTextAutoReplaceItem::~wxRichTextAutoReplaceItem()
{
}

void wxRichTextAutoReplaceItem::Copy(const wxRichTextAutoReplaceItem& item)
{
#if 0
    m_name = item.m_name;
    m_description = item.m_description;
    m_type = item.m_type;
#endif
    m_textTarget = item.m_textTarget;
    m_textReplacement = item.m_textReplacement;
    m_enabled = item.m_enabled;
}

bool wxRichTextAutoReplaceItem::operator==(const wxRichTextAutoReplaceItem& item) const
{
    return (
#if 0
        m_name == item.m_name &&
        m_description == item.m_description &&
        m_type == item.m_type &&
#endif
        m_textTarget == item.m_textTarget &&
        m_textReplacement == item.m_textReplacement &&
        m_enabled == item.m_enabled);
}

IMPLEMENT_CLASS(wxRichTextAutoReplaceDatabase, wxObject)

wxRichTextAutoReplaceDatabase* wxRichTextAutoReplaceDatabase::sm_autoReplaceDatabase = NULL;

wxRichTextAutoReplaceDatabase::~wxRichTextAutoReplaceDatabase()
{
    if (sm_autoReplaceDatabase == this)
        sm_autoReplaceDatabase = NULL;
}

void wxRichTextAutoReplaceDatabase::Init()
{
    if (!sm_autoReplaceDatabase)
        sm_autoReplaceDatabase = this;
}

void wxRichTextAutoReplaceDatabase::Copy(const wxRichTextAutoReplaceDatabase& items)
{
    m_items = items.m_items;
    m_properties = items.m_properties;
}

// Find an item
wxRichTextAutoReplaceItem* wxRichTextAutoReplaceDatabase::FindItem(const wxString& name)
{
    //wxString n = name.Lower();
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].GetTextTarget() /* .Lower() */ == name)
            return & m_items[i];
    }
    return NULL;
}

// Add an item
wxRichTextAutoReplaceItem& wxRichTextAutoReplaceDatabase::Add(const wxRichTextAutoReplaceItem& item)
{
    m_items.Add(item);
    return m_items[m_items.GetCount()-1];
}

// Delete an item
bool wxRichTextAutoReplaceDatabase::Delete(size_t i)
{
    m_items.RemoveAt(i);
    return true;
}

// Save items
bool wxRichTextAutoReplaceDatabase::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(wxVariant((long) GetCount(), wxT("item-count")));
    helper.Write(wxVariant(m_properties.m_autoReplaceEnabled, wxT("auto-replace-enabled")));
    helper.Write(wxVariant(m_properties.m_singleQuoteStart, wxT("single-quote-start")));
    helper.Write(wxVariant(m_properties.m_singleQuoteEnd, wxT("single-quote-end")));
    helper.Write(wxVariant(m_properties.m_doubleQuoteStart, wxT("double-quote-start")));
    helper.Write(wxVariant(m_properties.m_doubleQuoteEnd, wxT("double-quote-end")));
    helper.Write(wxVariant(m_properties.m_singleQuoteReplacementEnabled, wxT("single-quote-replacement-enabled")));
    helper.Write(wxVariant(m_properties.m_doubleQuoteReplacementEnabled, wxT("double-quote-replacement-enabled")));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxRichTextAutoReplaceItem* c = GetItem(i);
#if 0
        helper.Write(wxVariant(c->GetName(), wxT("name")));
        helper.Write(wxVariant(c->GetDescription(), wxT("description")));
        helper.Write(wxVariant((long) c->GetType(), wxT("type")));
#endif
        helper.Write(wxVariant(c->GetTextTarget(), wxT("text-target")));
        helper.Write(wxVariant(c->GetTextReplacement(), wxT("text-replacement")));
        helper.Write(wxVariant(c->IsEnabled(), wxT("enabled")));

        helper.WriteEnd();
    }

    return true;
}

bool wxRichTextAutoReplaceDatabase::Save(const wxString& filename)
{
    wxFFileOutputStream stream(filename);
    if (stream.IsOk())
        return Save(stream);
    else
        return false;
}

// Load items
bool wxRichTextAutoReplaceDatabase::Load(wxInputStream& stream)
{
    m_items.Clear();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;

    wxVariant variant;
    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("item-count"))
            count = (int) variant.GetLong();
        else if (variant.GetName() == wxT("auto-replace-enabled"))
            m_properties.m_autoReplaceEnabled = variant.GetBool();
        else if (variant.GetName() == wxT("single-quote-replacement-enabled"))
            m_properties.m_singleQuoteReplacementEnabled = variant.GetBool();
        else if (variant.GetName() == wxT("double-quote-replacement-enabled"))
            m_properties.m_doubleQuoteReplacementEnabled = variant.GetBool();
        else if (variant.GetName() == wxT("single-quote-start"))
            m_properties.m_singleQuoteStart = variant.GetString();
        else if (variant.GetName() == wxT("single-quote-end"))
            m_properties.m_singleQuoteEnd = variant.GetString();
        else if (variant.GetName() == wxT("double-quote-start"))
            m_properties.m_doubleQuoteStart = variant.GetString();
        else if (variant.GetName() == wxT("double-quote-end"))
            m_properties.m_doubleQuoteEnd = variant.GetString();

        variant.MakeNull();
    }

    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        wxRichTextAutoReplaceItem c;

        while (helper.Read(variant))
        {
#if 0
            if (variant.GetName() == wxT("name"))
                c.SetName(variant.GetString());
            else if (variant.GetName() == wxT("description"))
                c.SetDescription(variant.GetString());
            else if (variant.GetName() == wxT("type"))
                c.SetType((wxRichTextAutoReplaceItem::wxRichTextAutoReplaceType) variant.GetLong());
#endif
            if (variant.GetName() == wxT("text-target"))
                c.SetTextTarget(variant.GetString());
            else if (variant.GetName() == wxT("text-replacement"))
                c.SetTextReplacement(variant.GetString());
            else if (variant.GetName() == wxT("enabled"))
                c.Enable(variant.GetBool());

            variant.MakeNull();
        }

        m_items.Add(c);
    }

    if (GetCount() == 0)
        AddDefaultItems();

    return true;
}

bool wxRichTextAutoReplaceDatabase::Load(const wxString& filename)
{
    wxFFileInputStream stream(filename);
    if (stream.IsOk())
        return Load(stream);
    else
        return false;
}

// Add default items
bool wxRichTextAutoReplaceDatabase::AddDefaultItems()
{
    Add(wxRichTextAutoReplaceItem(wxT("--"), IntCharToUnicodeString(8211)));
    Add(wxRichTextAutoReplaceItem(wxT("---"), IntCharToUnicodeString(8212)));
    Add(wxRichTextAutoReplaceItem(wxT("(c)"), IntCharToUnicodeString(169)));
    Add(wxRichTextAutoReplaceItem(wxT("(r)"), IntCharToUnicodeString(174)));
    Add(wxRichTextAutoReplaceItem(wxT("(euro)"), IntCharToUnicodeString(8364)));
    Add(wxRichTextAutoReplaceItem(wxT("(tm)"), IntCharToUnicodeString(8482)));
    
    return true;
}

bool wxRichTextAutoReplaceDatabase::operator==(const wxRichTextAutoReplaceDatabase& db) const
{
    if (m_items.GetCount() != db.GetItems().GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == db.GetItems()[i]))
            return false;
    }
    return (m_properties == db.GetProperties());
}

wxString wxRichTextAutoReplaceDatabase::IntCharToUnicodeString(int d)
{
    wxString s;
    s += (wxChar) d;

    return s;
}

static bool IsWhitespace(wxChar ch)
{
    if (ch == wxT(' ') || ch == wxT('\t') || ch == (int) 10)
        return true;
    else
        return false;
}

static bool IsEmDash(wxChar ch)
{
    if (ch == (int) 8212)
        return true;
    else
        return false;
}

static bool IsPunctuation(wxChar ch)
{
    if (ch == wxT(',') || ch == wxT('.') || ch == wxT(';') || ch == wxT('!') || ch == wxT('?'))
        return true;
    else
        return false;
}

static bool IsStartBracket(wxChar ch)
{
    if (ch == wxT('{') || ch == wxT('[') || ch == wxT('('))
        return true;
    else
        return false;
}

static bool IsStartDoubleQuote(wxChar ch)
{
    if (ch == wxT('"') || ch == (wxChar) 8220)
        return true;
    else
        return false;
}

static bool IsStartSingleQuote(wxChar ch)
{
    if (ch == wxT('"') || ch == (wxChar) 8216)
        return true;
    else
        return false;
}

// Call this from within your OnCharacter function to apply the auto-replace and
// quotation mark replacement.
bool wxRichTextAutoReplaceDatabase::ApplyAutoReplace(wxRichTextCtrl* ctrl, long pos, wxChar charPressed)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextParagraphLayoutBox* focusObject = ctrl->GetFocusObject();
#else
    wxRichTextParagraphLayoutBox* focusObject = & ctrl->GetBuffer();
#endif

    // Do quote replacement
    if (GetProperties().m_singleQuoteReplacementEnabled && charPressed == wxT('\''))
    {
        wxRichTextParagraph* para = focusObject->GetParagraphAtPosition(pos);
        if (para)
        {
            wxChar replaceWith = 0;

            // Omit the character we just typed
            wxString text = para->GetTextForRange(wxRichTextRange(para->GetRange().GetStart(), pos-1));

            int openQuoteCount = 0;
            size_t i;
            for (i = 0; i < text.Length(); i++)
            {
                if (text[i] == GetProperties().GetSingleQuoteStart())
                    openQuoteCount ++;
                else if (text[i] == GetProperties().GetSingleQuoteEnd())
                    openQuoteCount --;
            }

            // Was the last character not whitespace? In which case always use the closing single quote.
            if (text.Length() > 0 && !IsWhitespace(text[text.Length()-1]) && !IsEmDash(text[text.Length()-1]) && !IsStartBracket(text[text.Length()-1]) && !IsStartDoubleQuote(text[text.Length()-1]) && text[text.Length()-1] != GetProperties().GetDoubleQuoteStart())
            {
                replaceWith = GetProperties().GetSingleQuoteEnd();
            }
            else if (openQuoteCount > 0)
            {
                replaceWith = GetProperties().GetSingleQuoteEnd();
            }
            else if (text.IsEmpty())
            {
                replaceWith = GetProperties().GetSingleQuoteStart();
            }
            else
            {
                replaceWith = GetProperties().GetSingleQuoteStart();
            }

            if (replaceWith != 0)
            {
                wxString toInsert;
                toInsert += replaceWith;

                ctrl->BeginBatchUndo(_("Quote Replacement"));
                ctrl->Delete(wxRichTextRange(pos, pos+1));
                ctrl->WriteText(toInsert);
                ctrl->SetInsertionPoint(pos+1);
                ctrl->EndBatchUndo();
            }
        }
    }
        
    if (GetProperties().m_doubleQuoteReplacementEnabled && charPressed == wxT('\"'))
    {
        wxRichTextParagraph* para = focusObject->GetParagraphAtPosition(pos);
        if (para)
        {
            wxChar replaceWith = 0;

            // Omit the character we just typed
            wxString text = para->GetTextForRange(wxRichTextRange(para->GetRange().GetStart(), pos-1));

            int openQuoteCount = 0;
            int normalQuoteCount = 0;
            size_t i;
            for (i = 0; i < text.Length(); i++)
            {
                if (text[i] == GetProperties().GetDoubleQuoteStart())
                    openQuoteCount ++;
                else if (text[i] == GetProperties().GetDoubleQuoteEnd())
                    openQuoteCount --;
                else if (text[i] == wxT('\"'))
                {
                    if (normalQuoteCount > 0)
                        normalQuoteCount = 0;
                    else
                        normalQuoteCount ++;
                }
            }

            // Was the last character not whitespace? In which case always use the closing double quote.
            // But don't do this when following single opening quote.
            if (text.Length() > 0 && !IsWhitespace(text[text.Length()-1]) && !IsEmDash(text[text.Length()-1]) && !IsStartBracket(text[text.Length()-1]) && !IsStartSingleQuote(text[text.Length()-1]) && text[text.Length()-1] != GetProperties().GetSingleQuoteStart())
            {
                if (normalQuoteCount > 0)
                    replaceWith = wxT('\"');
                else
                    replaceWith = GetProperties().GetDoubleQuoteEnd();
            }
            else if (normalQuoteCount > 0)
            {
                replaceWith = wxT('\"');
            }
            else if (openQuoteCount > 0)
            {
                replaceWith = GetProperties().GetDoubleQuoteEnd();
            }
            else if (text.IsEmpty())
            {
                replaceWith = GetProperties().GetDoubleQuoteStart();
            }
            else
            {
                replaceWith = GetProperties().GetDoubleQuoteStart();
            }

            if (replaceWith != 0)
            {
                wxString toInsert;
                toInsert += replaceWith;

                ctrl->BeginBatchUndo(_("Quote Replacement"));
                ctrl->Delete(wxRichTextRange(pos, pos+1));
                ctrl->WriteText(toInsert);
                ctrl->SetInsertionPoint(pos+1);
                ctrl->EndBatchUndo();
            }
        }
    }

    // Do auto-replace
    if (GetProperties().m_autoReplaceEnabled)
    {
        wxRichTextParagraph* para = focusObject->GetParagraphAtPosition(pos);
        if (!para)
            return true;

        // We want to see if we've come to the end of a word, and then check back a bit.
        if (IsWhitespace(charPressed))
        {
            // Check back
            long startPos = pos-1;

            bool found = false;
            wxString word;

            // First do a special check for multiple full-stops that are defined in the database,
            // since we can't detect them the normal way as they're punctuation.
            //if (para->GetTextForRange(wxRichTextRange(startPos, startPos)) == wxT("."))
            {
                long oldStartPos = startPos;
                int periodCount = 0;
                
                while (startPos >= 0 && startPos >= para->GetRange().GetStart())
                {
                    wxString text = para->GetTextForRange(wxRichTextRange(startPos, startPos));
                    wxChar ch = 0;
                    if (!text.IsEmpty())
                        ch = text[(size_t) 0];
                    if (ch != wxT('.'))
                        break;
                    else
                    {
                        periodCount ++;
                        word = text + word;
                        startPos --;
                    }
                }

                if (periodCount < 2 || !FindItem(word))
                {
                    word = wxEmptyString;
                    startPos = oldStartPos;
                }
                else
                    found = true;
            }

            // Look for word within the text and use that if we found it.
            wxString matchingWordWithinText;
            long savedStartPos = startPos;
            
            if (!found)
            {
                // First go back from punctuation
                while (startPos >= 0 && startPos >= para->GetRange().GetStart())
                {
                    wxString text = para->GetTextForRange(wxRichTextRange(startPos, startPos));
                    wxChar ch = 0;
                    if (!text.IsEmpty())
                    {
                        ch = text[(size_t) 0];
                        if (!IsPunctuation(ch))
                            break;
                    }
                    else
                        break;
                    startPos --;
                }
                
                while (startPos >= 0 && startPos >= para->GetRange().GetStart())
                {
                    wxString text = para->GetTextForRange(wxRichTextRange(startPos, startPos));
                    wxChar ch = 0;
                    if (!text.IsEmpty())
                        ch = text[(size_t) 0];
                    if (IsWhitespace(ch) || IsPunctuation(ch) || ch == 0)
                        break;
                    else
                    {
                        word = ch + word;
                        wxRichTextAutoReplaceItem* item = FindItem(word);
                        if (item && item->GetTextTarget() != item->GetTextReplacement())
                        {
                            matchingWordWithinText = word;
                            savedStartPos = startPos - 1; // because 1 will be added below
                        }
                    }
                    startPos --;
                }
            }

            if (!found && !matchingWordWithinText.IsEmpty())
            {
                word = matchingWordWithinText;
                startPos = savedStartPos;
            }

            if (!word.IsEmpty())
            {
                wxRichTextAutoReplaceItem* item = FindItem(word);
                if (item && item->IsEnabled())
                {
                    int p = 0; // obsolete but in case we reinstate searching within the word
                    if (item->GetTextTarget() != item->GetTextReplacement())
                    {
                        ctrl->BeginBatchUndo(_("Auto Replace"));
                        
                        //ctrl->SetInsertionPoint(startPos + p + 1);
                        
                        ctrl->Delete(wxRichTextRange(startPos + p + 1, startPos + p + item->GetTextTarget().Length() + 1));
                        ctrl->WriteText(item->GetTextReplacement());
                        ctrl->SetInsertionPoint(pos + item->GetTextReplacement().Length() - item->GetTextTarget().Length() + 1);
                        
                        ctrl->EndBatchUndo();
                    }
                }
            }
        }
    }

    return true;
}

// Replace quotes in paragraph, returning the number of replacments.
int wxRichTextAutoReplaceDatabase::ReplaceQuotesInParagraph(wxRichTextParagraph* para)
{
    int count = 0;
    wxString text = RichTextUtilities::RichTextParagraphToPlainTextPreservingPositions(* para);

    int openSingleQuoteCount = 0;
    int openDoubleQuoteCount = 0;
    size_t i;
    for (i = 0; i < text.Length(); i++)
    {
        wxChar ch = text[i];

        if (ch == GetProperties().GetSingleQuoteStart())
            openSingleQuoteCount ++;
        else if (ch == GetProperties().GetSingleQuoteEnd())
        {
            if (openSingleQuoteCount > 0)
                openSingleQuoteCount --;
        }
        else if (ch == GetProperties().GetDoubleQuoteStart())
            openDoubleQuoteCount ++;
        else if (ch == GetProperties().GetDoubleQuoteEnd())
        {
            if (openDoubleQuoteCount > 0)
                openDoubleQuoteCount --;
        }
        else if (ch == wxT('\''))
        {
            wxChar replaceWith = 0;

            // Was the last character not whitespace? In which case always use the closing single quote.
            if (i > 0 && !IsWhitespace(text[i-1]) && !IsEmDash(text[i-1]) && !IsStartBracket(text[i-1]) && !IsStartDoubleQuote(text[i-1]))
            {
                replaceWith = GetProperties().GetSingleQuoteEnd();
                if (openSingleQuoteCount > 0)
                    openSingleQuoteCount --;
            }
            else if (openSingleQuoteCount > 0)
            {
                replaceWith = GetProperties().GetSingleQuoteEnd();
                if (openSingleQuoteCount > 0)
                    openSingleQuoteCount --;
            }
            else
            {
                replaceWith = GetProperties().GetSingleQuoteStart();
                openSingleQuoteCount ++;
            }

            if (replaceWith != 0)
            {
                RichTextUtilities::SetCharacter(* para, (int) i, replaceWith);
                count ++;
            }
        }
        else if (ch == wxT('\"'))
        {
            wxChar replaceWith = 0;

            // Was the last character not whitespace? In which case always use the closing double quote.
            if (i > 0 && !IsWhitespace(text[i-1]) && !IsEmDash(text[i-1]) && !IsStartBracket(text[i-1]))
            {
                replaceWith = GetProperties().GetDoubleQuoteEnd();
                if (openDoubleQuoteCount > 0)
                    openDoubleQuoteCount --;
            }
            else if (openDoubleQuoteCount > 0)
            {
                replaceWith = GetProperties().GetDoubleQuoteEnd();
                if (openDoubleQuoteCount > 0)
                    openDoubleQuoteCount --;
            }
            else
            {
                replaceWith = GetProperties().GetDoubleQuoteStart();
                openDoubleQuoteCount ++;
            }

            if (replaceWith != 0)
            {
                RichTextUtilities::SetCharacter(* para, (int) i, replaceWith);
                count ++;
            }
        }
    }

    return count;
}

IMPLEMENT_CLASS(wxRichTextAutoReplaceProperties, wxObject)

void wxRichTextAutoReplaceProperties::Init()
{
    m_autoReplaceEnabled = true;
    m_singleQuoteStart = GetDefaultSingleQuoteStart();
    m_singleQuoteEnd = GetDefaultSingleQuoteEnd();
    m_doubleQuoteStart = GetDefaultDoubleQuoteStart();
    m_doubleQuoteEnd = GetDefaultDoubleQuoteEnd();
    m_singleQuoteReplacementEnabled = true;
    m_doubleQuoteReplacementEnabled = true;
}

void wxRichTextAutoReplaceProperties::Copy(const wxRichTextAutoReplaceProperties& properties)
{
    m_autoReplaceEnabled = properties.m_autoReplaceEnabled;
    m_singleQuoteStart = properties.m_singleQuoteStart;
    m_singleQuoteEnd = properties.m_singleQuoteEnd;
    m_doubleQuoteStart = properties.m_doubleQuoteStart;
    m_doubleQuoteEnd = properties.m_doubleQuoteEnd;
    m_singleQuoteReplacementEnabled = properties.m_singleQuoteReplacementEnabled;
    m_doubleQuoteReplacementEnabled = properties.m_doubleQuoteReplacementEnabled;
}

bool wxRichTextAutoReplaceProperties::operator==(const wxRichTextAutoReplaceProperties& properties) const
{
    return (
    m_autoReplaceEnabled == properties.m_autoReplaceEnabled &&
    m_singleQuoteStart == properties.m_singleQuoteStart &&
    m_singleQuoteEnd == properties.m_singleQuoteEnd &&
    m_doubleQuoteStart == properties.m_doubleQuoteStart &&
    m_doubleQuoteEnd == properties.m_doubleQuoteEnd &&
    m_singleQuoteReplacementEnabled == properties.m_singleQuoteReplacementEnabled &&
    m_doubleQuoteReplacementEnabled == properties.m_doubleQuoteReplacementEnabled);
}

wxString wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteStart()
{
    return wxRichTextAutoReplaceDatabase::IntCharToUnicodeString(8216);
}

wxString wxRichTextAutoReplaceProperties::GetDefaultSingleQuoteEnd()
{
    return wxRichTextAutoReplaceDatabase::IntCharToUnicodeString(8217);
}

wxString wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteStart()
{
    return wxRichTextAutoReplaceDatabase::IntCharToUnicodeString(8220);
}

wxString wxRichTextAutoReplaceProperties::GetDefaultDoubleQuoteEnd()
{
    return wxRichTextAutoReplaceDatabase::IntCharToUnicodeString(8221);
}

wxChar wxRichTextAutoReplaceProperties::GetSingleQuoteStart() const
{
    if (m_singleQuoteStart.Length() > 0)
        return m_singleQuoteStart[0];
    else
        return GetDefaultSingleQuoteStart()[0];
}

wxChar wxRichTextAutoReplaceProperties::GetSingleQuoteEnd() const
{
    if (m_singleQuoteEnd.Length() > 0)
        return m_singleQuoteEnd[0];
    else
        return GetDefaultSingleQuoteEnd()[0];
}

wxChar wxRichTextAutoReplaceProperties::GetDoubleQuoteStart() const
{
    if (m_doubleQuoteStart.Length() > 0)
        return m_doubleQuoteStart[0];
    else
        return GetDefaultSingleQuoteStart()[0];
}

wxChar wxRichTextAutoReplaceProperties::GetDoubleQuoteEnd() const
{
    if (m_doubleQuoteEnd.Length() > 0)
        return m_doubleQuoteEnd[0];
    else
        return GetDefaultSingleQuoteEnd()[0];
}
