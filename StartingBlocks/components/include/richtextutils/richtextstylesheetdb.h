/////////////////////////////////////////////////////////////////////////////
// Name:        richtextstylesheetdb.h
// Purpose:     Style sheet database class
// Author:      Julian Smart
// Modified by:
// Created:     2011-11-12
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTSTYLESHEETDB_H_
#define _RICHTEXTSTYLESHEETDB_H_

#include "wx/richtext/richtextstyles.h"
#include "shortcuts/shortcuts.h"
#include "wx/dynarray.h"

class wxDataInputStreamEx;
class wxStringTable;

WX_DECLARE_OBJARRAY(wxRichTextStyleSheet, wxRichTextStyleSheetArray);

/*!
  @class wxStyleSheetDatabase

  Defines a set of stylesheets

  */

class wxStyleSheetDatabase: public wxObject
{
    DECLARE_CLASS(wxStyleSheetDatabase)
public:

    wxStyleSheetDatabase() { Init(); }
    wxStyleSheetDatabase(const wxStyleSheetDatabase& stylesheet) { Copy(stylesheet); }
    ~wxStyleSheetDatabase();

    void Init();

    void Copy(const wxStyleSheetDatabase& stylesheets);
    void operator=(const wxStyleSheetDatabase& stylesheets) { Copy(stylesheets); }
    bool operator==(const wxStyleSheetDatabase& stylesheets) const;

    /// Clear the stylesheets
    void Clear() { m_stylesheets.Clear(); }

    /// Find a stylesheet
    wxRichTextStyleSheet* FindStyleSheet(const wxString& name);

    /// Save stylesheets
    bool Save(wxOutputStream& stream);

    /// Save stylesheets
    bool Save(const wxString& filename);

    /// Load stylesheets
    bool Load(wxInputStream& stream, wxStringTable* fontSubstitutions);

    /// Load stylesheets
    bool Load(const wxString& filename, wxStringTable* fontSubstitutions);

    /// Get a stylesheet
    wxRichTextStyleSheet* GetStyleSheet(size_t i) { return & m_stylesheets[i]; }
    wxRichTextStyleSheet* GetStyleSheet(size_t i) const { return & m_stylesheets[i]; }

    /// Add a stylesheet
    wxRichTextStyleSheet& Add(const wxRichTextStyleSheet& stylesheet);

    /// Delete a stylesheet
    bool Delete(size_t i);

    /// Filter shortcuts - only set the shortcuts that are relevant to any of the current style sheets.
    void AssignStyleShortcuts(const wxShortcuts& shortcuts);

// Accessors

    /// Get stylesheet count
    size_t GetCount() const { return m_stylesheets.GetCount(); }

    /// Get the index of a stylesheet
    int GetStyleSheetIndex(const wxString& name) const;

    const wxRichTextStyleSheetArray& GetStyleSheets() const { return m_stylesheets; }
    wxRichTextStyleSheetArray& GetStyleSheets() { return m_stylesheets; }

    const wxShortcuts& GetShortcuts() const { return m_shortcuts; }
    wxShortcuts& GetShortcuts() { return m_shortcuts; }
    void SetShortcuts(const wxShortcuts& shortcuts) { m_shortcuts = shortcuts; }

protected:
    wxRichTextStyleSheetArray   m_stylesheets;
    wxShortcuts                 m_shortcuts;
};

#endif
    // _RICHTEXTSTYLESHEETDB_H_
