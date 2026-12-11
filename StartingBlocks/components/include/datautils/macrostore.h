/////////////////////////////////////////////////////////////////////////////
// Name:        macrostore.h
// Purpose:     Manages a store of macros.
// Author:      Julian Smart
// Modified by:
// Created:     2011-02-21
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _MACROSTORE_H_
#define _MACROSTORE_H_

#include "wx/wx.h"
#include "wx/dynarray.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;

/**
    @class wxMacroBody

    wxMacroBody holds a name/value pair representing the macro body for a single target type.
 */

class wxMacroBody: public wxObject
{
public:
    wxMacroBody(const wxString& name = wxEmptyString, const wxString& value = wxEmptyString) { m_name = name; m_value = value; }
    wxMacroBody(const wxMacroBody& body) { Copy(body); }

    void Copy(const wxMacroBody& body) { m_name = body.m_name; m_value = body.m_value; }
    void operator=(const wxMacroBody& body) { Copy(body); }

    /// Get the body name (e.g. HTML, ODT)
    const wxString& GetName() const { return m_name; }

    /// Set the body name
    void SetName(const wxString& name) { m_name = name; }

    /// Get the macro body value
    wxString& GetValue() { return m_value; }
    const wxString& GetValue() const { return m_value; }

    void SetValue(const wxString& value) { m_value = value; }

protected:

    wxString            m_name;
    wxString            m_value;
};

WX_DECLARE_OBJARRAY(wxMacroBody, wxMacroBodyArray);


/**
    @class wxMacro

    wxMacro holds a single macro, with multiple bodies for different targets.
 */

class wxMacro: public wxObject
{
public:
    wxMacro() {}
    wxMacro(const wxMacro& macro) { Copy(macro); }

    void Copy(const wxMacro& macro);
    void operator=(const wxMacro& macro) { Copy(macro); }

    /// Add a macro body
    void AddBody(const wxMacroBody& body) { m_bodies.Add(body); }

    /// Remove a macro body
    void RemoveBody(const wxString& name);
    void RemoveBody(int idx);

    /// Initialize the bodies with empty values from the given body names.
    /// If bodies are already present, don't clear them.
    void InitializeBodies(const wxArrayString& bodyNames);

    /// Get body count
    size_t GetBodyCount() const { return m_bodies.GetCount(); }

    /// Clear the macro
    void Clear();

    /// Find a macro body index
    int FindBody(const wxString& name) const;

    /// Get the macro body name
    const wxString& GetName() const { return m_name; }

    /// Set the macro name
    void SetName(const wxString& name) { m_name = name; }

    /// Get the macro bodies
    wxMacroBodyArray& GetBodies() { return m_bodies; }
    const wxMacroBodyArray& GetBodies() const { return m_bodies; }

    /// Get the parameter names
    const wxArrayString& GetParameters() const { return m_parameters; }
    wxArrayString& GetParameters() { return m_parameters; }

    /// Add the parameter names
    void SetParameters(const wxArrayString& params) { m_parameters = params; }

    /// Save macro
    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    /// Load macro
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

protected:

    wxMacroBodyArray    m_bodies;
    wxString            m_name;
    wxArrayString       m_parameters;
};

WX_DECLARE_OBJARRAY(wxMacro, wxMacroArray);

/**
    @class wxMacroStore

    wxMacroStore holds an arbitrary set of strings and associated
    translations/alternatives.
 */

class wxMacroStore: public wxObject
{
public:
    wxMacroStore() {}
    wxMacroStore(const wxMacroStore& store) { Copy(store); }

    void Copy(const wxMacroStore& store);
    void operator=(const wxMacroStore& store) { Copy(store); }

    /// Add a macro
    void AddMacro(const wxMacro& macro) { m_macros.Add(macro); }

    /// Remove a string
    void RemoveMacro(const wxString& name);
    void RemoveMacro(int idx);

    /// Get macro count
    size_t GetCount() const { return m_macros.GetCount(); }

    /// Clear the store
    void Clear();

    /// Find a macro index
    int FindMacro(const wxString& name) const;

    /// Get the macro store name
    const wxString& GetStoreName() const { return m_storeName; }

    /// Set the macro store name
    void SetStoreName(const wxString& name) { m_storeName = name; }

    /// Load from file
    bool LoadFile(const wxString& filename);

    /// Save to file
    bool SaveFile(const wxString& filename);

    /// Save macros
    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    /// Load macros
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Merge
    bool Merge(const wxMacroStore& store, bool overrideExisting = true);

    /// Sort alphabetically
    bool Sort();

protected:

    wxMacroArray    m_macros;
    wxString        m_storeName;
};

// WX_DEFINE_ARRAY_PTR(wxMacroStore*, wxMacroStorePtrArray);

WX_DECLARE_OBJARRAY(wxMacroStore, wxMacroStoreArray);

/**
    @class wxMacroStores

    Defines a set of macro stores

  */

class wxMacroStores: public wxObject
{
public:

    wxMacroStores() { Init(); }
    wxMacroStores(const wxMacroStores& stores) { Copy(stores); }
    ~wxMacroStores() {}

    void Init();

    void Copy(const wxMacroStores& stores) { m_stores = stores.m_stores; }
    void operator=(const wxMacroStores& stores) { Copy(stores); }

    /// Find a store
    wxMacroStore* FindStore(const wxString& name) const;

    /// Save stores
    bool Save(wxOutputStream& stream);
    bool Save(const wxString& filename);

    /// Load stores
    bool Load(wxInputStream& stream);
    bool Load(const wxString& filename);

    /// Get a store
    wxMacroStore* GetStore(size_t i) { return & m_stores[i]; }
    wxMacroStore* GetStore(size_t i) const { return & m_stores[i]; }

    /// Add a store
    wxMacroStore& Add(const wxMacroStore& store);

    /// Delete a store
    bool Delete(size_t i);

    /// Get store count
    size_t GetCount() const { return m_stores.GetCount(); }

// Accessors

    const wxMacroStoreArray& GetStores() const { return m_stores; }
    wxMacroStoreArray& GetStores() { return m_stores; }

protected:
    wxMacroStoreArray  m_stores;
};

#endif
    // _MACROSTORE_H_
