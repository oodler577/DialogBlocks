/////////////////////////////////////////////////////////////////////////////
// Name:        snippets.h
// Purpose:     Snippet management classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-28
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_SNIPPETS_H_
#define _WB_SNIPPETS_H_

#include "wx/dynarray.h"

#include "symbols.h"
#include "propertyeditor/wbproperty.h"

/*!
    @class wbSnippet
    Holds information about a single snippet.
 */

class wbSnippet: public wxObject
{
public:
    wbSnippet(const wbSnippet& snippet)
    {
        Copy(snippet);
    }
    wbSnippet(const wxString& name, const wxString& categories, const wxString& description,
        const wxString& codeTemplate);

    void Copy(const wbSnippet& snippet);

    void operator= (const wbSnippet& snippet)
    {
        Copy(snippet);
    }
    bool operator== (const wbSnippet& snippet) const;

    void Init();

    /// Get full HTML description
    wxString GetHTMLDescription(int fontSize = -1) const;

    /// Returns true if the snippet matches the match string.
    bool Matches(const wxString& str) const;

    /// Apply parameters to code
    wxString ApplyParametersToCode(const wbProperties& properties);

    wbSnippet& SetName(const wxString& name) { m_name = name; return *this; }
    wbSnippet& SetCategories(const wxString& categories) { m_categories = categories; return *this; }
    wbSnippet& SetDescription(const wxString& descr) { m_description = descr; return *this; }
    wbSnippet& SetCodeTemplate(const wxString& templ) { m_codeTemplate = templ; return *this; }
    wbSnippet& SetIncludeFile(const wxString& includeFile) { m_includeFile = includeFile; return *this; }

    const wxString& GetName() const { return m_name; }
    const wxString& GetCategories() const { return m_categories; }
    const wxString& GetDescription() const { return m_description; }
    const wxString& GetCodeTemplate() const { return m_codeTemplate; }
    const wxString& GetIncludeFile() const { return m_includeFile; }

    const wbProperties& GetProperties() const { return m_properties; }
    wbProperties& GetProperties() { return m_properties; }

    wxString        m_name;
    wxString        m_codeTemplate;
    wxString        m_description;
    wxString        m_categories;
    wxString        m_includeFile;
    wbProperties    m_properties;
};

WX_DEFINE_ARRAY_PTR(wbSnippet*, wbSnippetArray);

/*!
    @class wbSnippets
    A database of snippets.
 */

class wbSnippets: public wxObject
{
public:
    wbSnippets(const wbSnippets& snippets)
    {
        Copy(snippets);
    }

    wbSnippets();

    ~wbSnippets()
    {
        Clear();
    }

    /// Add all known elements
    void Initialize();

    void Clear();

    void operator= (const wbSnippets& snippets)
    {
        Copy(snippets);
    }

    bool operator== (const wbSnippets& snippets);

    void Copy(const wbSnippets& snippets);

    wbSnippet* FindSnippet(const wxString& snippet) const;

    /// Adds a snippet
    wbSnippet& AddSnippet(const wxString& snippetName, const wxString& categories,
        const wxString& description, const wxString& codeTemplate);
    wbSnippet& AddSnippet(wbSnippet* snippet);

    size_t GetCount() const { return m_snippets.GetCount(); }

    /// Get the ith snippet
    wbSnippet* GetSnippet(size_t i) const { return m_snippets[i]; }

    /// Get all the categories
    //bool GetCategories(wxArrayString& categories) const;

    /// Get snippets array
    const wbSnippetArray& GetSnippets() const { return m_snippets; }
    wbSnippetArray& GetSnippets() { return m_snippets; }

    /// Get found snippet files
    const wxArrayString& GetSnippetFiles() const { return m_snippetFiles; }
    wxArrayString& GetSnippetFiles() { return m_snippetFiles; }

    /// Set/get current snippet file
    const wxString& GetCurrentSnippetFile() const { return m_currentSnippetFile; }
    void SetCurrentSnippetFile(const wxString& filename) { m_currentSnippetFile = filename; }

    /// Load from XML
    bool LoadXML(const wxString& filename);

    /// Find available snippet files
    bool FindSnippetFiles();

private:
    wbSnippetArray  m_snippets;

    // Found at DB startup
    wxArrayString   m_snippetFiles;

    wxString        m_currentSnippetFile;
};

#endif
    // _WB_SNIPPETS_H_

