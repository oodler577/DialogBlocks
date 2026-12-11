/////////////////////////////////////////////////////////////////////////////
// Name:        stringtable.h
// Purpose:     Manages a table of strings, e.g. alternative translations
// Author:      Julian Smart
// Modified by:
// Created:     2008-02-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _STRINGTABLE_H_
#define _STRINGTABLE_H_

#include "wx/wx.h"

/*!
 * wxStringTable holds an arbitrary set of strings and associated
 * translations/alternatives.
 */

class wxStringTable: public wxObject
{
public:
    wxStringTable(const wxString& tableName = wxEmptyString) { Init(); m_tableName = tableName; }
    wxStringTable(const wxStringTable& table) { Copy(table); }

    void Init() { m_sortable = true; }

    void Copy(const wxStringTable& table);
    void operator=(const wxStringTable& table) { Copy(table); }
    bool operator==(const wxStringTable& table) const;

    /// Add a string
    void AddString(const wxString& name, const wxString& value = wxEmptyString);

    /// Remove a string
    void RemoveString(const wxString& name);
    void RemoveString(int idx);

    /// Get string count
    size_t GetCount() const { return m_stringNames.GetCount(); }

    /// Clear the table
    void Clear() { m_stringNames.Clear(); m_stringValues.Clear(); }

    /// Just clear the values
    void ClearValues();

    /// Find a string index
    int FindString(const wxString& name) const;

    /// Get the string for the given string, or the value of name if not found or empty
    wxString GetString(const wxString& name, bool returnNameIfNoValue = true) const;

    /// Get the string at the given index
    wxString GetString(size_t i, bool returnNameIfNoValue = true) const;

    /// Get the string pointer at the given index
    wxString* GetStringPtr(size_t i) /* const */;

    /// Get the string at the given index, without substituting the name for an empty string
    wxString GetStringRaw(size_t i) const;

    /// Get the name at the given index
    wxString GetName(size_t i) const;

    /// Set the name at the given index
    void SetName(size_t i, const wxString& name);

    /// Set the value at the given index
    void SetString(size_t i, const wxString& value);

    /// Set the value for the given name, adding if not found.
    void SetString(const wxString& name, const wxString& value);

    /// Get the table name
    const wxString& GetTableName() const { return m_tableName; }

    /// Set the table name
    void SetTableName(const wxString& name) { m_tableName = name; }

    /// Load from file
    bool LoadFile(const wxString& filename);

    /// Save to file
    bool SaveFile(const wxString& filename);

    /// Import from text file
    bool ImportFile(const wxString& filename, const wxString& sep, const wxString& encoding = wxT("UTF-8"));

    /// Export to text file
    bool ExportFile(const wxString& filename, const wxString& sep, const wxString& encoding = wxT("UTF-8"));

    /// Merge
    bool Merge(const wxStringTable& table, bool overrideExisting = true);

    /// Sort alphabetically
    bool Sort();

    /// Is this table sortable?
    bool GetSortable() const { return m_sortable; }

    /// Make this table sortable, or not.
    void SetSortable(bool b) { m_sortable = b; }

protected:

    wxArrayString m_stringNames;
    wxArrayString m_stringValues;

    wxString      m_tableName;
    bool          m_sortable;
};

WX_DEFINE_ARRAY_PTR(wxStringTable*, wxStringTablePtrArray);

WX_DECLARE_OBJARRAY(wxStringTable, wxStringTableArray);

/*!
  @class wxStringTables

  Defines a set of string tables

  */

class wxStringTables: public wxObject
{
    DECLARE_CLASS(wxStringTables)
public:

    wxStringTables() { Init(); }
    wxStringTables(const wxStringTables& tables) { Copy(tables); }
    ~wxStringTables();

    void Init();

    void Copy(const wxStringTables& tables);
    void operator=(const wxStringTables& tables) { Copy(tables); }
    bool operator==(const wxStringTables& tables) const;

    /// Find a table
    wxStringTable* FindTable(const wxString& name) const;
    int FindTableIndex(const wxString& name) const;

    /// Save tables
    bool Save(wxOutputStream& stream);
    bool Save(const wxString& filename);

    /// Load tables
    bool Load(wxInputStream& stream);
    bool Load(const wxString& filename);

    /// Add a table
    wxStringTable& Add(const wxStringTable& table);

    /// Delete a table
    bool Delete(size_t i);

// Accessors

    /// Get a table
    wxStringTable* GetTable(size_t i) { return & m_tables[i]; }
    wxStringTable* GetTable(size_t i) const { return & m_tables[i]; }

    /// Get table count
    size_t GetCount() const { return m_tables.GetCount(); }

    /// Returns the table array
    const wxStringTableArray& GetTables() const { return m_tables; }
    wxStringTableArray& GetTables() { return m_tables; }

    /// Returns an array of the tables' names
    wxArrayString GetTableNames() const;

    bool IsModified() const { return m_modified; }
    void SetModified(bool b = true) { m_modified = true; }

protected:
    wxStringTableArray  m_tables;
    bool                m_modified;
};

WX_DEFINE_ARRAY_PTR(wxStringTables*, wxStringTablesPtrArray);

/*!
 * wxStringTablePanel class declaration
 */

class wxStringTablePanel: public wxScrolledWindow
{
    DECLARE_DYNAMIC_CLASS( wxStringTablePanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxStringTablePanel();
    wxStringTablePanel( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 )
    {
        Create(NULL, parent, id, pos, size, style);
    }
    wxStringTablePanel( wxStringTable* table, wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );

    /// Creation
    bool Create( wxStringTable* table, wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );

    /// Destructor
    ~wxStringTablePanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Refresh table
    void ShowTable();

    /// Rebuild and refresh table
    void RebuildTable(wxStringTable* table = NULL);

    /// Get/set table
    wxStringTable* GetTable() const { return m_table; }
    void SetTable(wxStringTable* table) { m_table = table; }

protected:

    wxStringTable* m_table;
};

#endif
    // _STRINGTABLE_H_
