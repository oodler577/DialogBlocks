/////////////////////////////////////////////////////////////////////////////
// Name:        docselection.cpp
// Purpose:     Parser for specification of section or page numbers when
//              printing, exporting, etc.
//              NOT CURRENTLY USED
// Author:      Julian Smart
// Modified by:
// Created:     2009-02-23
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/tokenzr.h"
#include "wx/arrimpl.cpp"

#include "datautils/docselection.h"

WX_DEFINE_OBJARRAY(wxDocSelectionArray)

/// Is this value in the given range?
bool wxDocSelection::Includes(const wxDocSelection& selection) const
{
    // Can't match against a range - only test for inclusion of a selectionific section.
    wxCHECK_MSG( !selection.IsRange(), false , wxT("Check against specific value only"));

    if ((IsNumber() || IsQualifiedNumber()) &&
        (selection.IsNumber() || selection.IsQualifiedNumber()))
    {
        wxArrayInt values1 = GetValues(), values2 = selection.GetValues();
        size_t maxDepth = wxMax((selection.GetValues().GetCount()), (GetValues().GetCount()));
        NormalizeArray(values1, maxDepth);
        NormalizeArray(values2, maxDepth);
        size_t i;
        for (i = 0; i < maxDepth; i++)
        {
            int a = values1[i];
            int b = values2[i];
            if (a == 0 || b == 0)
            {
                // Match, if either are zero
            }
            else if (a != b)
                return false;
        }
        return true;
    }
    else if (IsRange() && (selection.IsNumber() || selection.IsQualifiedNumber()))
    {
        wxArrayInt valuesStart = GetRangeStart().GetValues(), valuesEnd = GetRangeEnd().GetValues(), values = selection.GetValues();
        size_t maxDepth = wxMax(wxMax((valuesStart.GetCount()), (valuesEnd.GetCount())), values.GetCount());
        NormalizeArray(valuesStart, maxDepth);
        NormalizeArray(valuesEnd, maxDepth);
        NormalizeArray(values, maxDepth);

        return (GtEq(values, valuesStart) && GtEq(valuesEnd, values));
    }

    return false;
}

/// Is the first number greater or equal?
bool wxDocSelection::GtEq(const wxArrayInt& value1, const wxArrayInt& value2)
{
    if (value1.GetCount() != value2.GetCount())
        return false;

    size_t i;
    for (i = 0; i < value1.GetCount(); i++)
    {
        int v1 = value1[i];
        int v2 = value2[i];

        if (v1 == 0 || v2 == 0)
        {
            // Match, if either are zero
        }
        else if (v1 < v2)
            return false;
        else if (v1 > v2)
            return true;

        // only continue through the loop if value is the same.
        // otherwise, we know it's true or false.
    }

    return true;
}

/// Normalize an array to the selectionified depth, so that e.g. 1.2 becomes 1.2.0.0 if the deoth is 4.
/// Zero will match as either start or end of the section.
void wxDocSelection::NormalizeArray(wxArrayInt& arr, int depth)
{
    while (arr.GetCount() < (size_t) depth)
    {
        arr.Add(0);
    }
}

/// Parse a selectionification
bool wxDocSelections::Parse(const wxString& s)
{
    Clear();

    wxArrayString selections;

    wxStringTokenizer tkz(s, wxT(","));
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        selections.Add(token);
    }

    size_t i;
    for (i = 0; i < selections.GetCount(); i++)
    {
        wxString s(selections[i]);
        int pos = s.Find(wxT('-'));
        if (pos != wxNOT_FOUND)
        {
            // A range
            wxString left = s.Left(pos-1);
            left.Trim(true);
            left.Trim(false);

            wxString right = s.Mid(pos+1);
            right.Trim(true);
            right.Trim(false);

            wxDocSelection from, to;
            if (ParseNumber(left, from) && ParseNumber(right, to))
            {
                wxDocSelection range(from, to);
                m_selections.Add(range);
            }
        }
        else
        {
            // Not a range
            wxDocSelection selection;
            s.Trim(true);
            s.Trim(false);
            if (ParseNumber(s, selection))
            {
                m_selections.Add(selection);
            }
        }
    }

    return true;
}

/// Parse a (possibly qualified) number
bool wxDocSelections::ParseNumber(const wxString& s, wxDocSelection& selection)
{
    wxArrayInt values;
    wxStringTokenizer tkz(s, wxT(":"));
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        int n = wxAtoi(token);
        values.Add(n);
    }

    if (values.GetCount() == 0)
        return false;
    else if (values.GetCount() == 1)
        selection.SetNumber(values[0]);
    else
        selection.SetValues(values);

    return true;
}

/// Is this section selectionification in the user-defined selectionification?
bool wxDocSelections::Includes(const wxDocSelection& selection) const
{
    // If there are no selections defined, then we include everything
    if (GetCount() == 0)
        return true;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        const wxDocSelection& s = GetSelection(i);

        if (s.Includes(selection))
            return true;
    }
    return false;
}
