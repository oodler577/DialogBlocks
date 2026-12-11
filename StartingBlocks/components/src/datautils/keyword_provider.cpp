/////////////////////////////////////////////////////////////////////////////
// Name:        keyword_provider.cpp
// Purpose:     Keyword substitution class
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"

#include "datautils/keyword_provider.h"

WX_DEFINE_OBJARRAY(wxKeywordEntryArray)

/*!
 * The keyword/substitution provider.
 */

/// Override to get the value for a keyword.
wxString wxKeywordProvider::GetKeywordValue(const wxString& keyword) const
{
    size_t i;
    for (i = 0; i < m_entryArray.GetCount(); i++)
        if (m_entryArray[i].m_keyword == keyword)
            return * m_entryArray[i].m_value;

    return wxEmptyString;
}

///  wxnvenient way of doing substitutions
bool wxKeywordProvider::DoKeywordSubstitutions(wxString& value) const
{
    size_t i;
    for (i = 0; i < m_entryArray.GetCount(); i++)
        value.Replace(m_entryArray[i].m_keyword, * (m_entryArray[i].m_value));
    return true;
}

///  Convenient way of doing enumeration
wxArrayString wxKeywordProvider::DoKeywordEnumeration() const
{
    wxArrayString keywords;
    size_t i;
    for (i = 0; i < m_entryArray.GetCount(); i++)
        keywords.Add(m_entryArray[i].m_keyword);
    keywords.Sort();
    return keywords;
}
