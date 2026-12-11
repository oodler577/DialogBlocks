/////////////////////////////////////////////////////////////////////////////
// Name:        richtextstylesheetdb.cpp
// Purpose:     Style sheet database class
// Author:      Julian Smart
// Modified by:
// Created:     2011-11-12
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/sstream.h"
#include "wx/datstrm.h"
#include "wx/mstream.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/tokenzr.h"

#include "variantutils/variantutils.h"

#if wxUSE_RICHTEXT
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextstylesheetdb.h"

WX_DEFINE_OBJARRAY(wxRichTextStyleSheetArray)

IMPLEMENT_CLASS(wxStyleSheetDatabase, wxObject)

wxStyleSheetDatabase::~wxStyleSheetDatabase()
{
}

void wxStyleSheetDatabase::Init()
{
}

void wxStyleSheetDatabase::Copy(const wxStyleSheetDatabase& stylesheets)
{
    m_stylesheets = stylesheets.m_stylesheets;
}

bool wxStyleSheetDatabase::operator==(const wxStyleSheetDatabase& stylesheets) const
{
    if (GetCount() != stylesheets.GetCount())
        return false;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        // Must use this as equality not implemented in wxRTC
        if (!(RichTextUtilities::StyleSheetEq(& m_stylesheets[i], & stylesheets.m_stylesheets[i])))
            return false;
    }

    return true;
}

// Find a stylesheet
wxRichTextStyleSheet* wxStyleSheetDatabase::FindStyleSheet(const wxString& name)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_stylesheets[i].GetName() == name)
            return & m_stylesheets[i];
    }
    return NULL;
}

// Add a stylesheet
wxRichTextStyleSheet& wxStyleSheetDatabase::Add(const wxRichTextStyleSheet& stylesheet)
{
    m_stylesheets.Add(stylesheet);
    return m_stylesheets[m_stylesheets.GetCount()-1];
}

// Delete a stylesheet
bool wxStyleSheetDatabase::Delete(size_t i)
{
    m_stylesheets.RemoveAt(i);
    return true;
}

// Save stylesheets
bool wxStyleSheetDatabase::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    dataStream << (int) GetCount();

    // Write properties after style sheets, for backward compatibility.
    bool haveShortcuts = (m_shortcuts.GetCount() > 0) && (GetCount() > 0);

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxRichTextStyleSheet* sheet = GetStyleSheet(i);
        // So as to identify the file (see Load)
        helper.Write(wxString(wxT("string")), wxString(wxT("dummy")));

        // Have to put this into the style sheet properties because we didn't originally
        // have any for the overall stylesheet database.
        helper.Write(haveShortcuts, wxT("have-shortcuts"));
        helper.WriteEnd();

        stWriteRichTextStyleSheet(sheet, stream, dataStream);
    }

    if (haveShortcuts)
        m_shortcuts.Save(stream, dataStream);

    return true;
}

// Load stylesheets
bool wxStyleSheetDatabase::Load(wxInputStream& stream, wxStringTable* fontSubstitutions)
{
    m_stylesheets.Clear();
    m_shortcuts.Clear();

    wxDataInputStreamEx dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant variant;
    dataStream >> count;

    // If more than 10,000 styles, likely to be a bad style sheet file.
    if (count > 10000)
        return false;

    bool haveShortcuts = false;

    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        // For future use if we add information to the style sheet.
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();

            // Have to put this into the style sheet properties because we didn't originally
            // have any for the overall stylesheet database.
            if (name == wxT("have-shortcuts"))
                haveShortcuts = variant.GetBool();

            variant.MakeNull();
        }
        wxRichTextStyleSheet sheet;
        stReadRichTextStyleSheet(& sheet, stream, dataStream, true, fontSubstitutions);

        if (sheet.GetName().IsEmpty())
            sheet.SetName(_("Unnamed style sheet"));

        m_stylesheets.Add(sheet);
    }

    if (haveShortcuts)
    {
        // This is backwards compatible for standalone stylesheet databases, because
        // it comes at the end and older applications will simply ignore it.
        // For where the database is written in the middle of other data,
        // we'll be dealing with shortcuts separately so there won't be any extra shortcut
        // data saved.
        m_shortcuts.Load(stream, dataStream);
    }

    return true;
}

/// Save stylesheets
bool wxStyleSheetDatabase::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return Save(stream);
    else
        return false;
}

/// Load stylesheets
bool wxStyleSheetDatabase::Load(const wxString& filename, wxStringTable* fontSubstitutions)
{
#if 1
    {
        wxFileInputStream stream(filename);
        if (!stream.IsOk())
            return false;

        // At position 8 (counting from zero), there is the string "string".
        if (stream.GetSize() < 20)
            return false;

        char buf[20];
        stream.Read(buf, 20);
        if (strncmp(buf+8,"string",6) != 0)
            return false;
    }
#endif
    wxFileInputStream stream(filename);
    if (stream.IsOk())
        return Load(stream, fontSubstitutions);
    else
        return false;
}

// Filter shortcuts - only set the shortcuts that are relevant to any of the current style sheets.
void wxStyleSheetDatabase::AssignStyleShortcuts(const wxShortcuts& shortcuts)
{
    m_shortcuts.Clear();
    m_shortcuts.CreateHashMap();

    wxString paragraphCategory = wxT("Styles/Paragraph Styles");
    wxString characterCategory = wxT("Styles/Character Styles");

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxRichTextStyleSheet* sheet = GetStyleSheet(i);
        wxRichTextFastStyleSheet fastSheet(sheet);

        int j;
        for (j = 0; j < shortcuts.GetCount(); j++)
        {
            // Check they are style shortcuts and represented in the style sheet

            const wxShortcut& shortcut = shortcuts.GetShortcuts()[j];
            if (shortcut.GetPrimaryShortcut().IsEnabled() || shortcut.GetSecondaryShortcut().IsEnabled() || shortcut.IsFavourite())
            {
                if ((shortcut.GetCategory() == paragraphCategory) && fastSheet.FindParagraphStyle(shortcut.GetName()))
                {
                    int idx = m_shortcuts.FindByCategoryAndName(paragraphCategory, shortcut.GetName());
                    if (idx == wxNOT_FOUND)
                        m_shortcuts.AddShortcut(shortcut);
                }
                else if ((shortcut.GetCategory() == characterCategory) && fastSheet.FindCharacterStyle(shortcut.GetName()))
                {
                    int idx = m_shortcuts.FindByCategoryAndName(characterCategory, shortcut.GetName());
                    if (idx == wxNOT_FOUND)
                        m_shortcuts.AddShortcut(shortcut);
                }
            }
        }
    }

    m_shortcuts.DeleteHashMap();
}

// Get the index of a stylesheet
int wxStyleSheetDatabase::GetStyleSheetIndex(const wxString& name) const
{
    int i;
    for (i = 0; i < (int) m_stylesheets.GetCount(); i++)
        if (m_stylesheets[i].GetName() == name)
            return i;
    return -1;
}

#endif
    // wxUSE_RICHTEXT
