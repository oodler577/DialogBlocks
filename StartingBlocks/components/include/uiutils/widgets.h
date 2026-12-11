/////////////////////////////////////////////////////////////////////////////
// Name:        widgets.h
// Purpose:     Manages windows or rendering that may or not may have a window;
//              they are arranged in a vertical strip.
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_WIDGETS_H_
#define _ANTHEMION_WIDGETS_H_

#include "wx/dynarray.h"

/*!
 * A widget
 */

class wxWidget: public wxEvtHandler
{
    DECLARE_CLASS(wxWidget)
public:

    /// Ctors
    wxWidget() { Init(); }
    void Init();

    wxString GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    wxString GetDisplayName() const { return m_displayName; }
    void SetDisplayName(const wxString& displayName) { m_displayName = displayName; }

    bool IsShown() const { return m_shown; }
    virtual void Show(bool show) { m_shown = show; }

    virtual bool HasStretchableWidth() const { return m_stretchableWidth; }
    void SetStretchableWidth(bool stretch) { m_stretchableWidth = stretch; }

    virtual wxSize GetBestSize() const = 0;
    virtual wxSize GetMinSize() const = 0;

    virtual wxSize GetSize() const { return m_size; }
    virtual void SetSize(const wxSize& sz) { m_size = sz; }
    
    virtual wxPoint GetPosition() const { return m_position; }
    virtual void SetPosition(const wxPoint& pt) { m_position = pt; }

    virtual void Move(const wxPoint& pt) { SetPosition(pt); }

    virtual bool PaintsDirectly() const = 0;
    virtual bool Paint(const wxRect& availableRect, wxDC& dc) { return false; }

protected:
    wxString    m_name;
    wxString    m_displayName;
    wxSize      m_size;
    wxPoint     m_position;
    bool        m_shown;
    bool        m_stretchableWidth;
};

WX_DEFINE_ARRAY_PTR(wxWidget*, wxWidgetPtrArray);

/*!
 * The widget manager
 */

class wxWidgetManager: public wxEvtHandler
{
    DECLARE_CLASS(wxWidgetManager)
 public:
    /// Ctors
    wxWidgetManager() { Init(); }
    ~wxWidgetManager() { Clear(); }

    void Init();

/// Overrides

//// Event handlers
    
//// Accessors

    const wxWidgetPtrArray& GetWidgets() const { return m_widgets; }
    wxWidgetPtrArray& GetWidgets() { return m_widgets; }

    // Spacing between items
    int GetPadding() const { return m_padding; }
    void SetPadding(int padding) { m_padding = padding; }

    // Spacing between edge of window and items
    int GetBorder() const { return m_border; }
    void SetBorder(int border) { m_border = border; }

    // Enabled
    bool IsEnabled() const { return m_enabled; }
    void SetEnabled(bool enabled) { m_enabled = enabled; }

    virtual wxRect GetRect() const { return m_rect; }
    virtual void SetRect(const wxRect& rect) { m_rect = rect; }
    
/// Operations

    // Do the layout within the given rect
    bool Layout(const wxRect& rect, bool doMove = true);

    // Find the largest minimum size for all widgets.
    virtual int FindLargestMinWidth() const;

    // Find the largest best size for all widgets.
    virtual int FindLargestBestWidth() const;

    // Delete all widgets
    void Clear();

    // Add a widget
    void AddWidget(wxWidget* widget) { m_widgets.Add(widget); }
    
    // Remove a widget
    void RemoveWidget(wxWidget* widget, bool deleteWidget = false);
    
    // Find a widget
    wxWidget* FindWidget(const wxString& name);

//// Implementation

protected:
    wxWidgetPtrArray m_widgets;

    // Spacing between items
    int m_padding;

    // Spacing between edge of window and items
    int m_border;

    // Enabled
    bool m_enabled;

    // Overall size and position
    wxRect m_rect;
};

class wxWindowWidget: public wxWidget
{
public:
    wxWindowWidget();
    wxWindowWidget(const wxString& name, wxWindow* window = NULL, wxWindow* parent = NULL);

    void Init();

    virtual wxSize GetBestSize() const;
    virtual wxSize GetMinSize() const { return GetBestSize(); }

    virtual void SetSize(const wxSize& sz);    
    virtual void Move(const wxPoint& pt);
    virtual void Show(bool show);
    virtual bool PaintsDirectly() const { return false; }

    void SetWindow(wxWindow* win) { m_window = win; }
    wxWindow* GetWindow() const;

    void SetParent(wxWindow* parent) { m_parent = parent; }
    wxWindow*   GetParent() const { return m_parent; }

    /// In case window creation is delayed
    virtual bool CreateWindow() { return false; }

    /// Called before first Show(true)
    virtual void FirstTimeInitialization() {}

    wxWindow*   m_window;
    wxWindow*   m_parent;
};

#endif
    // _ANTHEMION_WIDGETS_H_

