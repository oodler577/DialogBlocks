/////////////////////////////////////////////////////////////////////////////
// Name:        docselection.h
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

#ifndef __DOCSECTIONSPEC_H__
#define __DOCSECTIONSPEC_H__

#include "wx/dynarray.h"

enum wxDocSelectionType
{
    wxSectionSpecNumber,
    wxSectionSpecRange,
    wxSectionSpecQualifiedNumber /* e.g. 1:2:4 meaning part 1, chapter 2, section 4 */
};

/*!
 * A class representing a single part of the selectionification
 */

class wxDocSelection;

WX_DECLARE_OBJARRAY(wxDocSelection, wxDocSelectionArray);

// 4717 - 'function' : recursive on all control paths, function will cause runtime stack overflow
// Seems to be spurious warning for Copy function, since recursion only happens on m_start and m_end.
#pragma warning( disable : 4717 )

class wxDocSelection
{
public:

    wxDocSelection() { Init(); }
    virtual ~wxDocSelection() { delete m_start; delete m_end; }
    wxDocSelection(int n) { Init(); SetNumber(n); }
    wxDocSelection(const wxDocSelection& selection) { Init(); Copy(selection); }
    wxDocSelection(const wxDocSelection& start, const wxDocSelection& end) { Init(); (*m_start) = start; (*m_end) = end; }

    void Init() { m_type = wxSectionSpecNumber; m_start = new wxDocSelection(); m_end = new wxDocSelection(); }
    void Copy(const wxDocSelection& selection) { m_type = selection.m_type; m_values = selection.m_values; (*m_start) = (*selection.m_start); (*m_end) = (*selection.m_end); }
    void operator=(const wxDocSelection& selection) { Copy(selection); }

    /// Set/get type
    void SetType(wxDocSelectionType type) { m_type = type; }
    wxDocSelectionType GetType() const { return m_type; }

    /// Set/get raw values
    void SetValues(const wxArrayInt& values) { m_values = values; }
    wxArrayInt& GetValues() { return m_values; }
    const wxArrayInt& GetValues() const { return m_values; }

    /// Set/get range
    void SetRange(const wxDocSelection& a, const wxDocSelection& b) { (*m_start) = a; (*m_end) = b; m_type = wxSectionSpecRange; }
    const wxDocSelection& GetRangeStart() const { return * m_start; }
    const wxDocSelection& GetRangeEnd() const { return * m_end; }

    /// Set/get qualified value
    void SetQualifiedValue(const wxArrayInt& values) { m_values = values; m_type = wxSectionSpecQualifiedNumber; }
    const wxArrayInt& GetQualifiedValue() const { return GetValues(); }

    /// Set/get simple number
    int GetNumber() const { return m_values[0]; }
    void SetNumber(int n) { m_values.Clear(); m_values.Add(n); }

    /// Is it a simple number?
    bool IsNumber() const { return m_type == wxSectionSpecNumber; }

    /// Is it a qualified number?
    bool IsQualifiedNumber() const { return m_type == wxSectionSpecQualifiedNumber; }

    /// Is it a range?
    bool IsRange() const { return m_type == wxSectionSpecRange; }

    /// Is this value in the given range?
    bool Includes(const wxDocSelection& selection) const;

    /// Is the first number greater or equal?
    static bool GtEq(const wxArrayInt& value1, const wxArrayInt& value2);

    /// Normalize an array to the selectionified depth, so that e.g. 1.2 becomes 1.2.0.0 if the deoth is 4.
    static void NormalizeArray(wxArrayInt& arr, int depth);

protected:
    wxArrayInt              m_values;
    wxDocSelection*       m_start;
    wxDocSelection*       m_end;
    wxDocSelectionType    m_type;
};

/*!
 * A class to parse a page or section range description, e.g. 1,2,3-9,5:10
 */

class wxDocSelections
{
public:

    wxDocSelections() { Init(); }
    wxDocSelections(const wxDocSelections& selections) { Init(); Copy(selections); }

    /// Copy
    void Copy(const wxDocSelections& selections) { m_selections = selections.m_selections; }
    void operator=(const wxDocSelections& selections) { Copy(selections); }

    /// Initialize
    void Init() {}

    /// Get array of selections
    wxDocSelectionArray& GetSelections() { return m_selections; }
    const wxDocSelectionArray& GetSelections() const { return m_selections; }

    /// Get the number of selections
    size_t GetCount() const { return m_selections.GetCount(); }

    /// Get the given selection
    const wxDocSelection& GetSelection(size_t i) const { return m_selections[i]; }
    wxDocSelection& GetSelection(size_t i) { return m_selections[i]; }

    /// Clear the selections
    void Clear() { m_selections.Clear(); }

    /// Parse a specification
    bool Parse(const wxString& s);

    /// Parse a (possibly qualified) number
    bool ParseNumber(const wxString& s, wxDocSelection& selection);

    /// Is this section specification in the user-defined selectionification?
    bool Includes(const wxDocSelection& selection) const;

protected:

    wxDocSelectionArray   m_selections;
};

#endif
    // __DOCSECTIONSPEC_H__
