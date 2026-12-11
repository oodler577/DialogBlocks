/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmlchecklistbox.h
// Purpose:     A fancy checklistbox class
// Author:      Julian Smart
// Modified by: 
// Created:     11/29/2006 10:15:46 AM
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLCHECKLISTBOX_H_
#define _HTMLCHECKLISTBOX_H_

#include "wx/htmllbox.h"
#include "wx/dynarray.h"

/*
    @class wxHtmlCheckListBoxItem
    Defines the data for a single HTML check list box item.
 */

class wxHtmlCheckListBoxItem
{
public:
    wxHtmlCheckListBoxItem() { Init(); }
    wxHtmlCheckListBoxItem(const wxHtmlCheckListBoxItem& item) { Copy(item); }
    
    void Init() { m_checked = false; }
    void Copy(const wxHtmlCheckListBoxItem& item);
    void operator=(const wxHtmlCheckListBoxItem& item) { Copy(item); }
    bool operator==(const wxHtmlCheckListBoxItem& item) const;

    bool        m_checked;
    wxString    m_id; // an optional string id
    wxString    m_label; // the label
    wxString    m_description; // a further description
    wxColour    m_keyColour; // optional colour for a key swatch
};

WX_DECLARE_OBJARRAY(wxHtmlCheckListBoxItem, wxHtmlCheckListBoxItemArray);

/*
    @class wxHtmlCheckListBoxData
    Defines the data for the HTML check list box.
 */

class wxHtmlCheckListBoxData
{
public:
    wxHtmlCheckListBoxData(const wxHtmlCheckListBoxData& data) { Copy(data); }
    wxHtmlCheckListBoxData() {}

    void Copy(const wxHtmlCheckListBoxData& data) { m_items = data.m_items; }
    void operator=(const wxHtmlCheckListBoxData& data) { Copy(data); }
    bool operator==(const wxHtmlCheckListBoxData& data) const;

    void Append(const wxString& label, const wxString& id = wxEmptyString, const wxString& descr = wxEmptyString, bool checked = false, const wxColour& keyColour = wxColour());
    void Clear() { m_items.Clear(); }
    size_t GetCount() const { return m_items.GetCount(); }
    
    wxHtmlCheckListBoxItemArray& GetItems() { return m_items; }
    
    wxHtmlCheckListBoxItem* GetItem(size_t idx) const;
    wxHtmlCheckListBoxItem* FindItem(const wxString& id) const;
    
    bool IsChecked(size_t idx) const;
    bool IsChecked(const wxString& id) const;
    void SetChecked(size_t idx, bool checked);
    void SetChecked(const wxString& id, bool checked);
    
    wxString GetId(size_t idx) const;
    wxString GetLabel(size_t idx) const;
    wxString GetDescription(size_t idx) const;
    wxColour GetKeyColour(size_t idx) const;

    void SetId(size_t idx, const wxString& id);
    void SetLabel(size_t idx, const wxString& label);
    void SetDescription(size_t idx, const wxString& descr);
    void SetKeyColour(size_t idx, const wxColour& col);

    wxHtmlCheckListBoxItemArray m_items;
};

/*
    @class wxHtmlCheckListBox
    wxHtmlCheckListBox class declaration
 */

class wxHtmlCheckListBox: public wxHtmlListBox
{
    DECLARE_CLASS(wxHtmlCheckListBox)
    DECLARE_EVENT_TABLE()

public:
    wxHtmlCheckListBox() { Init(); }
    wxHtmlCheckListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxHtmlCheckListBox();

    void Init();

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    /// Associates the control with data
    void SetData(const wxHtmlCheckListBoxData& data) { m_data = data; }
    const wxHtmlCheckListBoxData& GetData() const { return m_data; }

    void Append(const wxString& label, const wxString& id = wxEmptyString, const wxString& descr = wxEmptyString, bool checked = false, const wxColour& keyColour = wxColour())
    {
        m_data.Append(label, id, descr, checked, keyColour);
        if (!IsFrozen()) UpdateList();
    }

    virtual void Thaw();
    
    void Clear() { m_data.Clear(); if (!IsFrozen()) UpdateList(); }
    size_t GetCount() const { return m_data.GetCount(); }
    
    wxHtmlCheckListBoxItem* GetItem(size_t idx) const { return m_data.GetItem(idx); }
    wxHtmlCheckListBoxItem* FindItem(const wxString& id) const { return m_data.FindItem(id); }
    
    bool IsChecked(size_t idx) const { return m_data.IsChecked(idx); }
    bool IsChecked(const wxString& id) const { return m_data.IsChecked(id); }
    void SetChecked(size_t idx, bool checked) { m_data.SetChecked(idx, checked); }
    void SetChecked(const wxString& id, bool checked) { m_data.SetChecked(id, checked); }

    wxArrayInt GetSelections() const;
    
    wxString GetItemId(size_t idx) const { return m_data.GetId(idx); }
    wxString GetLabel(size_t idx) const { return m_data.GetLabel(idx); }
    wxString GetDescription(size_t idx) const { return m_data.GetDescription(idx); }
    wxColour GetKeyColour(size_t idx) const { return m_data.GetKeyColour(idx); }

    void SetId(size_t idx, const wxString& id) { m_data.SetId(idx, id); }
    void SetLabel(size_t idx, const wxString& label) { m_data.SetLabel(idx, label); if (!IsFrozen()) UpdateList(); }
    void SetDescription(size_t idx, const wxString& descr) { m_data.SetDescription(idx, descr); if (!IsFrozen()) UpdateList(); }
    void SetKeyColour(size_t idx, const wxColour& colour) { m_data.SetKeyColour(idx, colour); if (!IsFrozen()) UpdateList(); }

    void SelectNone();
    void SelectAll();

    /// Can just use the control as a fancy list if not showing checkboxes
    void SetShowCheckBoxes(bool show) { m_showCheckBoxes = show; }
    bool GetShowCheckBoxes() const { return m_showCheckBoxes; }

    /// Show a colour swatch next to each item
    void SetShowKeyColours(bool show) { m_showKeyColours = show; }
    bool GetShowKeyColours() const { return m_showKeyColours; }

    /// Convert label and description to HTML
    void SetConvertToHTML(bool b) { m_convertToHTML = b; }
    bool GetConvertToHTML() const { return m_convertToHTML; }

    /// Set an optional indent for the description, if not in checkbox mode.
    int GetDescriptionIndent() const { return m_descriptionIndent; }
    void SetDescriptionIndent(int indent) { m_descriptionIndent = indent; }

    /// Updates the list
    void UpdateList();

    /// Detect checkbox clicks
    void OnLeftDown(wxMouseEvent& event);

    /// Process space for toggling checkbox
    void OnChar(wxKeyEvent& event);

    virtual wxColour GetSelectedTextColour(const wxColour& colFg) const;
    virtual wxColour GetSelectedTextBgColour(const wxColour& colBg) const;
    virtual void OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const;

    void SetSelectedTextColour(const wxColour& colour) { m_selTextColour = colour; }

    // Set whether the selection will be highlighted clearly
    void SetIntrusiveSelection(bool isIntrusive);

    int GetLabelTextSizeIncrement() const { return m_labelTextSizeIncrement; }
    void SetLabelTextSizeIncrement(int inc) { m_labelTextSizeIncrement = inc; }

    int GetDescriptionTextSizeIncrement() const { return m_descriptionTextSizeIncrement; }
    void SetDescriptionTextSizeIncrement(int inc) { m_descriptionTextSizeIncrement = inc; }

    const wxColour& GetLabelTextColour() const { return m_labelTextColour; }
    void SetLabelTextColour(const wxColour& col) { m_labelTextColour = col; }

    const wxColour& GetDescriptionTextColour() const { return m_descriptionTextColour; }
    void SetDescriptionTextColour(const wxColour& col) { m_descriptionTextColour = col; }

private:

    wxHtmlCheckListBoxData  m_data;
    wxArrayString           m_memoryBitmaps;
    wxSize                  m_maxBitmapSize;
    bool                    m_showCheckBoxes;
    bool                    m_showKeyColours;
    bool                    m_convertToHTML;
    int                     m_descriptionIndent;

    int                     m_labelTextSizeIncrement;
    int                     m_descriptionTextSizeIncrement;

    wxColour                m_selTextColour;

    wxColour                m_labelTextColour;
    wxColour                m_descriptionTextColour;

    static int              sm_instanceCount;
};

#endif
    // _HTMLCHECKLISTBOX_H_
