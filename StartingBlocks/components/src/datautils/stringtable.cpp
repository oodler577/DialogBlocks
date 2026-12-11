////////////////////////////////////////////////////
// Name:        stringtable.cpp
// Purpose:     Manages a table of strings, e.g. alternative translations
// Author:      Julian Smart
// Modified by:
// Created:     2008-02-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/valgen.h"
#include "wx/fileconf.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "variantutils/variantutils.h"
#include "datautils/stringtable.h"
#include "uiutils/uiutils.h"

WX_DEFINE_OBJARRAY(wxStringTableArray)

/*
 * wxStringTable holds an arbitrary set of strings and associated
 * translations/alternatives.
 */

void wxStringTable::Copy(const wxStringTable& table)
{
    m_tableName = table.m_tableName;
    m_sortable = table.m_sortable;
    m_stringNames = table.m_stringNames;
    m_stringValues = table.m_stringValues;
}

// Add a string
void wxStringTable::AddString(const wxString& name, const wxString& value)
{
    int idx = m_stringNames.Index(name);
    if (idx == -1)
    {
        m_stringNames.Add(name);
        m_stringValues.Add(value);
    }
    else
    {
        m_stringValues[idx] = value;
    }
}

// Remove a string
void wxStringTable::RemoveString(const wxString& name)
{
    int idx = m_stringNames.Index(name);
    if (idx != -1)
    {
        m_stringNames.RemoveAt(idx);
        m_stringValues.RemoveAt(idx);
    }
}

void wxStringTable::RemoveString(int idx)
{
    m_stringNames.RemoveAt(idx);
    m_stringValues.RemoveAt(idx);
}

// Find a string index
int wxStringTable::FindString(const wxString& name) const
{
    return m_stringNames.Index(name);
}

// Get the string for the given string, or the value of name if not found or empty
wxString wxStringTable::GetString(const wxString& name, bool returnNameIfNoValue) const
{
    int idx = m_stringNames.Index(name);
    if (idx == -1)
        return name;
    else
    {
        if (m_stringValues[idx].IsEmpty() && returnNameIfNoValue)
            return name;
        else
            return m_stringValues[idx];
    }
}

// Get the string at the given index
wxString wxStringTable::GetString(size_t i, bool returnNameIfNoValue) const
{
    if (m_stringValues[i].IsEmpty() && returnNameIfNoValue)
        return m_stringNames[i];
    else
        return m_stringValues[i];
}

// Get the string pointer at the given index
wxString* wxStringTable::GetStringPtr(size_t i) /* const */
{
    return & m_stringValues[i];
}

// Get the string at the given index, without substituting the name for an empty string
wxString wxStringTable::GetStringRaw(size_t i) const
{
    return m_stringValues[i];
}

// Get the name at the given index
wxString wxStringTable::GetName(size_t i) const
{
    return m_stringNames[i];
}

// Set the name at the given index
void wxStringTable::SetName(size_t i, const wxString& name)
{
    m_stringNames[i] = name;
}

// Set the value at the given index
void wxStringTable::SetString(size_t i, const wxString& value)
{
    m_stringValues[i] = value;
}

// Set the value for the given name, adding if not found.
void wxStringTable::SetString(const wxString& name, const wxString& value)
{
    AddString(name, value);
}

// Just clear the values
void wxStringTable::ClearValues()
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        m_stringValues[i] = wxEmptyString;
    }
}

// Load from file
bool wxStringTable::LoadFile(const wxString& filename)
{
    if (wxFileExists(filename))
    {
        ClearValues();
        wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

        config.Read(wxT("Table/TableName"), & m_tableName);

        config.SetPath(wxT("Strings"));

        int i = 0;
        while (true)
        {
            wxString key1(wxString::Format(wxT("String%d_Name"), i));
            wxString key2(wxString::Format(wxT("String%d_Value"), i));
            wxString name, value;
            if (config.Read(key1, & name))
            {
                config.Read(key2, & value);
                SetString(name, value);

                i ++;
            }
            else
                break;
        }

        return true;
    }

    return false;
}

// Save to file
bool wxStringTable::SaveFile(const wxString& filename)
{
    if (wxFileExists(filename))
        wxRemoveFile(filename);

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    
    config.Write(wxT("Table/TableName"), m_tableName);
    
    config.SetPath(wxT("Strings"));
    
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxString key1(wxString::Format(wxT("String%d_Name"), i));
        wxString key2(wxString::Format(wxT("String%d_Value"), i));
        wxString name = GetName(i);
        wxString value = GetStringRaw(i);
        config.Write(key1, name);
        config.Write(key2, value);
    }

    return true;
}

// Import from text file
bool wxStringTable::ImportFile(const wxString& filename, const wxString& sep, const wxString& encoding)
{
    wxCSConv conv(encoding);
    wxTextFile textFile;
    if (textFile.Open(filename, conv))
    {
        ClearValues();

        bool isName = true;
        wxString name;
        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            const wxString& line = textFile[i];
            if (encoding == wxT('\n'))
            {
                if (isName)
                {
                    name = line;
                    isName = false; // flip
                }
                else
                {
                    wxString value = line;
                    name.Trim(true); name.Trim(false);
                    value.Trim(true); value.Trim(false);
                    SetString(name, line);
                    isName = true; // flip
                }
            }
            else
            {
                int pos = line.Find(sep);
                if (sep.IsEmpty() || (pos == wxNOT_FOUND))
                {
                    name = line;
                    name.Trim(true); name.Trim(false);
                    SetString(name, wxEmptyString);
                }
                else
                {
                    name = line.Mid(0, pos);
                    wxString value = line.Mid(pos+1);
                    name.Trim(true); name.Trim(false);
                    value.Trim(true); value.Trim(false);
                    SetString(name, value);
                }
            }
        }
        return true;
    }
    return false;
}

// Export to text file
bool wxStringTable::ExportFile(const wxString& filename, const wxString& sep, const wxString& encoding)
{
    wxCSConv conv(encoding);
    wxFileOutputStream stream(filename);
    if (!stream.IsOk())
        return false;

    wxTextOutputStream textStream(stream, wxEOL_NATIVE, conv);
    size_t i;
    for (i = 0; i < m_stringNames.GetCount(); i++)
    {
        if (sep.IsEmpty())
        {
            if (!m_stringValues[i].IsEmpty())
                textStream << m_stringNames[i] << wxT(" ") << m_stringValues[i] << wxT("\n");
            else
                textStream << m_stringNames[i] << wxT("\n");
        }
        else
            textStream << m_stringNames[i] << sep << m_stringValues[i] << wxT("\n");
    }

    return true;
}

// Merge
bool wxStringTable::Merge(const wxStringTable& table, bool overrideExisting)
{
    size_t i;
    for (i = 0; i < table.GetCount(); i++)
    {
        const wxString& name = table.GetName(i);
        const wxString& value = table.GetStringRaw(i);

        int idx = FindString(name);
        if (idx != wxNOT_FOUND)
        {
            if (overrideExisting)
            {
                SetString(idx, value);
            }
        }
        else
            AddString(name, value);
    }

    return true;
}

// Sort alphabetically
bool wxStringTable::Sort()
{
    wxArrayString sortedStrings = m_stringNames;
    wxArrayString sortedValues;
    sortedStrings.Sort();
    size_t i;
    for (i = 0; i < sortedStrings.GetCount(); i++)
    {
        int j = FindString(sortedStrings[i]);
        if (j != -1)
            sortedValues.Add(GetString(j, false));
        else
            sortedValues.Add(wxEmptyString);
    }

    m_stringNames = sortedStrings;
    m_stringValues = sortedValues;

    return true;
}

bool wxStringTable::operator==(const wxStringTable& table) const
{
    if (GetCount() != table.GetCount())
        return false;

    if (table.GetTableName() != GetTableName())
        return false;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_stringNames[i] != table.m_stringNames[i])
            return false;
        if (m_stringValues[i] != table.m_stringValues[i])
            return false;
    }
    
    return true;
}

IMPLEMENT_CLASS(wxStringTables, wxObject)

wxStringTables::~wxStringTables()
{
}

void wxStringTables::Init()
{
    m_modified = false;
}

void wxStringTables::Copy(const wxStringTables& tables)
{
    m_tables = tables.m_tables;
    m_modified = tables.m_modified;
}

bool wxStringTables::operator==(const wxStringTables& tables) const
{
    if (GetCount() != tables.GetCount())
        return false;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!(m_tables[i] == tables.m_tables[i]))
            return false;
    }
    return true;
}

// Find a table
wxStringTable* wxStringTables::FindTable(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_tables[i].GetTableName() == name)
            return & m_tables[i];
    }
    return NULL;
}

int wxStringTables::FindTableIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_tables[i].GetTableName() == name)
            return (int) i;
    }
    return -1;
}

// Add a table
wxStringTable& wxStringTables::Add(const wxStringTable& table)
{
    m_tables.Add(table);
    return m_tables[m_tables.GetCount()-1];
}

// Delete a table
bool wxStringTables::Delete(size_t i)
{
    m_tables.RemoveAt(i);
    return true;
}

// Save configurations
bool wxStringTables::Save(wxOutputStream& stream)
{
    m_modified = false;

    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    dataStream << (int) GetCount();

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxStringTable* t = GetTable(i);
        helper.Write(t->GetTableName(), wxT("_name"));
        helper.Write(t->GetSortable(), wxT("_sortable"));
        size_t j;
        for (j = 0; j < t->GetCount(); j++)
        {
            helper.Write(t->GetString(j, false /* don't use name if no value */), t->GetName(j));
        }

        helper.WriteEnd();
    }

    return true;
}

bool wxStringTables::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    return Save(stream);
}

// Load tables
bool wxStringTables::Load(wxInputStream& stream)
{
    m_tables.Clear();
    m_modified = false;

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant variant;
    dataStream >> count;
    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        wxStringTable t;

        while (helper.Read(variant))
        {
            if (variant.GetName() == wxT("_name"))
                t.SetTableName(variant.GetString());
            else if (variant.GetName() == wxT("_sortable"))
                t.SetSortable(variant.GetBool());
            else
            {
                wxString name(variant.GetName());
                wxString value(variant.GetString());
                t.AddString(name, value);
            }

            variant.MakeNull();
        }

        if (t.GetSortable())
            t.Sort();

        m_tables.Add(t);
    }

    return true;
}

bool wxStringTables::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    return Load(stream);
}

// Returns an array of the tables' names
wxArrayString wxStringTables::GetTableNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        arr.Add(m_tables[i].GetTableName());
    }
    return arr;
}

/*!
 * wxStringTablePanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxStringTablePanel, wxScrolledWindow )


/*!
 * wxStringTablePanel event table definition
 */

BEGIN_EVENT_TABLE( wxStringTablePanel, wxScrolledWindow )
END_EVENT_TABLE()


/*!
 * wxStringTablePanel constructors
 */

wxStringTablePanel::wxStringTablePanel()
{
    Init();
}

wxStringTablePanel::wxStringTablePanel( wxStringTable* table, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(table, parent, id, pos, size, style);
}


/*!
 * wxStringTablePanel creator
 */

bool wxStringTablePanel::Create( wxStringTable* table, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_table = table;

    wxScrolledWindow::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->Fit(this);
    }
    return true;
}


/*!
 * wxStringTablePanel destructor
 */

wxStringTablePanel::~wxStringTablePanel()
{
}


/*!
 * Member initialisation
 */

void wxStringTablePanel::Init()
{
    m_table = NULL;
}


/*!
 * Control creation for wxStringTablePanel
 */

void wxStringTablePanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

    RebuildTable();

    TransferDataToWindow();

    SetScrollbars(10, 10, 0, 0);
}

// Refresh table
void wxStringTablePanel::ShowTable()
{
    if (m_table)
    {
    }
}

// Rebuild and refresh table
void wxStringTablePanel::RebuildTable(wxStringTable* table)
{
    if (table)
        SetTable(table);
    else
        table = GetTable();

    // TODO: clear existing controls
    wxSizer* topSizer = GetSizer();
    if (!topSizer)
        topSizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(topSizer);

    if (table)
    {
        size_t i;
        for (i = 0; i < table->GetCount(); i++)
        {
            // 2025-04-25: we shouldn't translate the name. Is there any case where it would be appropriate?
            // Anyway, it causes Swiss to be translated and it's weird.
            //wxString name = wxGetTranslation(table->GetName(i));
            wxString name = table->GetName(i);
            wxString* value = table->GetStringPtr(i);

            wxStaticText* staticText = new wxStaticText(this, wxID_STATIC, name);
            topSizer->Add(staticText, 0, wxTOP|wxRIGHT|wxLEFT, 5);

            wxTextCtrl* textCtrl = new wxTextCtrl(this, wxID_STATIC, wxEmptyString);
            topSizer->Add(textCtrl, 0, wxEXPAND|wxTOP|wxBOTTOM|wxRIGHT|wxLEFT, 5);
            textCtrl->SetValidator(wxGenericValidator(value));
        }
    }
}

