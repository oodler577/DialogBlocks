/////////////////////////////////////////////////////////////////////////////
// Name:        widgets.cpp
// Purpose:     Manages windows or rendering that may or not may have a window;
//              they are arranged in a vertical strip.
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/widgets.h"

IMPLEMENT_CLASS(wxWidget, wxEvtHandler)

void wxWidget::Init()
{
    m_shown = true;
    m_stretchableWidth = true;
}

void wxWidgetManager::Init()
{
    m_padding = 4;
    m_border = 0;
    m_enabled = true;
    m_rect = wxRect(0, 0, 0, 0);
}

IMPLEMENT_CLASS(wxWidgetManager, wxEvtHandler)

// Do the layout
bool wxWidgetManager::Layout(const wxRect& rect, bool doMove)
{
    int y = rect.y + m_border;

    // rect specifies available overall width, so find available for widgets.
    
    // Strategy: if rect.width <= 0, compute suitable width and set the client width from that.
    // Otherwise, fit the widgets to the specified rect.width.
    // Call AllocateSpace for each widget, and get actual size.

    //int largestMinWidth = FindLargestMinWidth();
    int largestBestWidth = FindLargestBestWidth();
    int clientWidth = 0;

    if (rect.width <= 0)
        clientWidth = largestBestWidth;
    else
        clientWidth = rect.width - 2*m_border;

    int shownCount = 0;

    size_t i;
    for (i = 0; i < m_widgets.GetCount(); i++)
    {
        wxWidget* widget = m_widgets[i];
        if (widget->IsShown())
        {
            wxSize sz = widget->GetBestSize();
            if (widget->HasStretchableWidth() && sz.x < clientWidth)
            {
                sz.x = clientWidth;
            }
            if (sz.x > clientWidth)
                sz.x = clientWidth;
            
            if (shownCount > 0)
                y += m_padding;
            
            wxPoint pos;
            pos.x = rect.x + m_border + ((clientWidth - sz.x)/2);
            pos.y = y;

            widget->SetSize(sz);
            if (doMove)
                widget->Move(pos);
            
            y += sz.y;

            shownCount ++;
        }
    }

    if (shownCount == 0)
    {
        m_rect = wxRect(0, 0, 0, 0);
    }
    else
    {
        m_rect = wxRect(rect.x, rect.y, clientWidth + 2*m_border, y);
    }

    return true;
}

// Find the largest minimum size for all widgets.
int wxWidgetManager::FindLargestMinWidth() const
{
    int minWidth = 0;
    size_t i;
    for (i = 0; i < m_widgets.GetCount(); i++)
    {
        if (m_widgets[i]->IsShown())
        {
            if (m_widgets[i]->GetMinSize().x > minWidth)
                minWidth = m_widgets[i]->GetMinSize().x;
        }
    }
    return minWidth;
}

// Find the largest best size for all widgets.
int wxWidgetManager::FindLargestBestWidth() const
{
    int bestWidth = 0;
    size_t i;
    for (i = 0; i < m_widgets.GetCount(); i++)
    {
        if (m_widgets[i]->IsShown())
        {
            if (m_widgets[i]->GetBestSize().x > bestWidth)
                bestWidth = m_widgets[i]->GetBestSize().x;
        }
    }
    return bestWidth;
}

// Delete all widgets
void wxWidgetManager::Clear()
{
    size_t i;
    for (i = 0; i < m_widgets.GetCount(); i++)
    {
        delete m_widgets[i];
    }
    m_widgets.Clear();
}

// Remove a widget
void wxWidgetManager::RemoveWidget(wxWidget* widget, bool deleteWidget)
{
    m_widgets.Remove(widget);
    if (deleteWidget)
        delete widget;
}

// Find a widget
wxWidget* wxWidgetManager::FindWidget(const wxString& name)
{
    size_t i;
    for (i = 0; i < m_widgets.GetCount(); i++)
    {
        if (m_widgets[i]->GetName() == name)
            return m_widgets[i];
    }
    return NULL;
}

wxWindowWidget::wxWindowWidget()
{
    Init();
}

wxWindowWidget::wxWindowWidget(const wxString& name, wxWindow* window, wxWindow* parent)
{
    Init();

    m_window = window;
    m_parent = parent;

    SetName(name);
    SetDisplayName(wxGetTranslation(name));
}

void wxWindowWidget::Init()
{
    m_window = NULL;
    m_parent = NULL;
}

wxSize wxWindowWidget::GetBestSize() const
{
    if (m_window)
        return m_window->GetBestSize();
    else
        return wxSize(0, 0);
}

void wxWindowWidget::SetSize(const wxSize& sz)
{
    wxWidget::SetSize(sz);
    if (m_window)
        m_window->SetSize(sz);
}

void wxWindowWidget::Move(const wxPoint& pt)
{
    wxWidget::Move(pt);
    if (m_window)
        m_window->Move(pt);
}

void wxWindowWidget::Show(bool show)
{
    wxWidget::Show(show);

    if (show && !m_window)
    {
        CreateWindow();
        FirstTimeInitialization();
    }

    if (m_window)
        m_window->Show(show);
}
