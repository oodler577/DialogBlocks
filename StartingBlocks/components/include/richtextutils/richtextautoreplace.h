/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautoreplace.h
// Purpose:     Auto-replace classes
// Author:      Julian Smart
// Modified by:
// Created:     2010-03-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTAUTOREPLACE_H_
#define _RICHTEXTAUTOREPLACE_H_

#include "wx/dynarray.h"

class wxRichTextCtrl;
class wxRichTextParagraph;

/*!
  @class wxRichTextAutoReplaceItem

  Defines one auto-replace instance

  */

class wxRichTextAutoReplaceItem: public wxObject
{
    DECLARE_CLASS(wxRichTextAutoReplaceItem)
public:

    wxRichTextAutoReplaceItem(const wxString& replace, const wxString& replaceWith) { Init(); m_textTarget = replace; m_textReplacement = replaceWith; }
    wxRichTextAutoReplaceItem() { Init(); }
    wxRichTextAutoReplaceItem(const wxRichTextAutoReplaceItem& item) { Copy(item); }
    ~wxRichTextAutoReplaceItem();

    // typedef enum { wxRichTextAutoReplaceWithinWord, wxRichTextAutoReplaceSeparateWord, wxRichTextAutoReplaceStartOfWord, wxRichTextAutoReplaceEndOfWord } wxRichTextAutoReplaceType;

    void Init();

    void Copy(const wxRichTextAutoReplaceItem& item);
    void operator=(const wxRichTextAutoReplaceItem& item) { Copy(item); }
    bool operator==(const wxRichTextAutoReplaceItem& item) const;

#if 0
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }
#endif

    const wxString& GetTextTarget() const { return m_textTarget; }
    void SetTextTarget(const wxString& target) { m_textTarget = target; }

    const wxString& GetTextReplacement() const { return m_textReplacement; }
    void SetTextReplacement(const wxString& replacement) { m_textReplacement = replacement; }

#if 0
    wxRichTextAutoReplaceType GetType() const { return m_type; }
    void SetType(wxRichTextAutoReplaceType type) { m_type = type; }
#endif
    bool IsEnabled() const { return m_enabled; }
    void Enable(bool enable) { m_enabled = enable; }
public:

#if 0
    wxString            m_name;
    wxString            m_description;
    wxRichTextAutoReplaceType   m_type;
#endif
    wxString            m_textTarget;
    wxString            m_textReplacement;
    bool                m_enabled;
    
};

WX_DEFINE_ARRAY_PTR(wxRichTextAutoReplaceItem*, wxRichTextAutoReplaceItemPtrArray);

WX_DECLARE_OBJARRAY(wxRichTextAutoReplaceItem, wxRichTextAutoReplaceItemArray);

class wxRichTextAutoReplaceProperties: wxObject
{
    DECLARE_CLASS(wxRichTextAutoReplaceProperties)
public:

    wxRichTextAutoReplaceProperties() { Init(); }
    wxRichTextAutoReplaceProperties(const wxRichTextAutoReplaceProperties& properties) { Copy(properties); }

    void Init();

    void Copy(const wxRichTextAutoReplaceProperties& properties);
    void operator=(const wxRichTextAutoReplaceProperties& properties) { Copy(properties); }
    bool operator==(const wxRichTextAutoReplaceProperties& properties) const;

    wxChar GetSingleQuoteStart() const;
    wxChar GetSingleQuoteEnd() const;

    wxChar GetDoubleQuoteStart() const;
    wxChar GetDoubleQuoteEnd() const;

    static wxString GetDefaultSingleQuoteStart();
    static wxString GetDefaultSingleQuoteEnd();

    static wxString GetDefaultDoubleQuoteStart();
    static wxString GetDefaultDoubleQuoteEnd();

    bool        m_autoReplaceEnabled;
    wxString    m_singleQuoteStart;
    wxString    m_singleQuoteEnd;
    wxString    m_doubleQuoteStart;
    wxString    m_doubleQuoteEnd;
    bool        m_singleQuoteReplacementEnabled;
    bool        m_doubleQuoteReplacementEnabled;
};

/*!
  @class wxRichTextAutoReplaceDatabase

  Defines a set of items

  */

class wxRichTextAutoReplaceDatabase: public wxObject
{
    DECLARE_CLASS(wxRichTextAutoReplaceDatabase)
public:

    wxRichTextAutoReplaceDatabase() { Init(); }
    wxRichTextAutoReplaceDatabase(const wxRichTextAutoReplaceDatabase& items) { Copy(items); }
    ~wxRichTextAutoReplaceDatabase();

    void Init();

    void Copy(const wxRichTextAutoReplaceDatabase& items);
    void operator=(const wxRichTextAutoReplaceDatabase& items) { Copy(items); }
    bool operator==(const wxRichTextAutoReplaceDatabase& items) const;

    /// Find a item
    wxRichTextAutoReplaceItem* FindItem(const wxString& name);

    /// Save items
    bool Save(wxOutputStream& stream);
    bool Save(const wxString& filename);

    /// Load items
    bool Load(wxInputStream& stream);
    bool Load(const wxString& filename);

    /// Get a item
    wxRichTextAutoReplaceItem* GetItem(size_t i) { return & m_items[i]; }
    wxRichTextAutoReplaceItem* GetItem(size_t i) const { return & m_items[i]; }

    /// Add a item
    wxRichTextAutoReplaceItem& Add(const wxRichTextAutoReplaceItem& item);

    /// Delete a item
    bool Delete(size_t i);

    /// Get item count
    size_t GetCount() const { return m_items.GetCount(); }

    /// Add default items
    bool AddDefaultItems();

    /// Call this from within your OnCharacter function to apply the auto-replace and
    /// quotation mark replacement.
    bool ApplyAutoReplace(wxRichTextCtrl* ctrl, long pos, wxChar charPressed);

    /// Replace quotes in paragraph, returning the number of replacments.
    int ReplaceQuotesInParagraph(wxRichTextParagraph* para);

// Accessors

    const wxRichTextAutoReplaceItemArray& GetItems() const { return m_items; }
    wxRichTextAutoReplaceItemArray& GetItems() { return m_items; }

    wxRichTextAutoReplaceProperties& GetProperties() { return m_properties; }
    const wxRichTextAutoReplaceProperties& GetProperties() const { return m_properties; }
    void SetProperties(const wxRichTextAutoReplaceProperties& properties) { m_properties = properties; }

    static wxString IntCharToUnicodeString(int d);

    static wxRichTextAutoReplaceDatabase* Get() { return sm_autoReplaceDatabase; }
    static void Set(wxRichTextAutoReplaceDatabase* db) { sm_autoReplaceDatabase = db; }

protected:
    wxRichTextAutoReplaceItemArray              m_items;
    wxRichTextAutoReplaceProperties             m_properties;
    static wxRichTextAutoReplaceDatabase*       sm_autoReplaceDatabase;
};

#endif
    // _RICHTEXTAUTOREPLACE_H_
