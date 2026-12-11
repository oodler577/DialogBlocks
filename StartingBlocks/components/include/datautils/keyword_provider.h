/////////////////////////////////////////////////////////////////////////////
// Name:        keyword_provider.h
// Purpose:     Keyword substitution class
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_KEYWORD_PROVIDER_H_
#define _WX_KEYWORD_PROVIDER_H_

#include "wx/dynarray.h"

/*!
 * The keyword/substitution provider.
 */

class wxKeywordEntry: public wxObject
{
public:
    wxKeywordEntry()
    {
        Init();
    }

    wxKeywordEntry(const wxKeywordEntry& entry) { Copy(entry); }

    wxKeywordEntry(const wxString& keyword, wxString* value)
    {
        m_keyword = keyword;
        m_value = value;
    }

    void Init()
    {
        m_value = NULL;
    }

    void operator=(const wxKeywordEntry& entry) { Copy(entry); }
    void Copy(const wxKeywordEntry& entry) { m_keyword = entry.m_keyword; m_value = entry.m_value; }

    wxString    m_keyword;
    wxString*   m_value;
};

WX_DECLARE_OBJARRAY(wxKeywordEntry, wxKeywordEntryArray);

class wxKeywordProvider: public wxObject
{
public:
    wxKeywordProvider() { Init(); }
    wxKeywordProvider(const wxKeywordProvider& provider) { Copy(provider); }

    void Init() {}
    void operator=(const wxKeywordProvider& provider) { Copy(provider); }
    void Copy(const wxKeywordProvider& provider)  { m_entryArray = provider.m_entryArray; }

    /// Override to do subtitutions. By default, uses the built-in keyword table.
    virtual bool PerformSubstitutions(wxString& value) const { return DoKeywordSubstitutions(value); }

    /// Override to list the available keywords. By default, uses the built-in keyword table.
    virtual wxArrayString EnumerateKeywords() const { return DoKeywordEnumeration(); }

    /// Override to get the value for a keyword.
    virtual wxString GetKeywordValue(const wxString& keyword) const;

    /// Convenient way of mapping keywords to values - we don't have to use it though.
    virtual void AddKeyword(const wxString& keyword, wxString* value) { m_entryArray.Add(wxKeywordEntry(keyword, value)); }

    ///  Convenient way of doing substitutions
    virtual bool DoKeywordSubstitutions(wxString& value) const;

    ///  Convenient way of doing enumeration
    virtual wxArrayString DoKeywordEnumeration() const;

    wxKeywordEntryArray m_entryArray;
};

#endif
    // _WX_KEYWORD_PROVIDER_H_
