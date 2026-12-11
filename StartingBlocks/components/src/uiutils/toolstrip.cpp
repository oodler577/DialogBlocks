/////////////////////////////////////////////////////////////////////////////
// Name:        toolstrip.cpp
// Purpose:     Toolbar-like control using parent window
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/toolstrip.h"

/*
 * wxToolStrip is a bit like a toolbar, but uses the parent
 * for painting and directing events to it, so it can be
 * drawn transparently.
 */

IMPLEMENT_CLASS(wxToolStrip, wxEvtHandler)

wxToolStrip::wxToolStrip(wxWindow* parent, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, pos, size, style);
}

bool wxToolStrip::Create(wxWindow* parent, const wxPoint& pos, const wxSize& size, long style)
{
    m_style = style;
    m_position = pos;
    m_size = size;
    m_parent = parent;

    return true;
}

void wxToolStrip::Init()
{
    m_style = 0;
    m_parent = NULL;
    m_bitmapSize = wxSize(16, 16);
    m_separatorSize = 5;
    m_toolSpacing = 2;
}

void wxToolStrip::Paint(wxDC& dc)
{
    wxList::compatibility_iterator node = m_tools.GetFirst();
    while (node)
    {
        wxToolStripTool* tool = (wxToolStripTool*) node->GetData();
        if (tool->GetId() == wxID_SEPARATOR)
        {
        }
        else
        {
            wxPoint pos = tool->m_position + m_position;
            if (tool->GetNormalBitmap().Ok())
            {
                dc.DrawBitmap(tool->GetNormalBitmap(),
                    pos.x, pos.y, TRUE);
            }
        }

        node = node->GetNext();
    }
}

bool wxToolStrip::ProcessMouseEvent(wxMouseEvent& event)
{
    if (event.LeftDown())
    {
        wxRect rect(GetRect());
        if (rect.Contains(event.GetPosition()))
        {
            wxToolStripTool* tool = HitTest(event.GetPosition());
            if (tool)
            {
                OnLeftClick(tool->GetId());
                return TRUE;
            }
        }
    }

    return FALSE;
}

void wxToolStrip::AddTool(wxToolStripTool* tool)
{
    m_tools.Append(tool);
}

void wxToolStrip::AddTool(int id, const wxBitmap& bitmap, const wxString& helpString)
{
    AddTool(new wxToolStripTool(NULL, id, wxEmptyString, bitmap, wxNullBitmap,
        wxITEM_NORMAL, NULL, helpString, wxEmptyString));
}

void wxToolStrip::AddSeparator()
{
    AddTool(wxID_SEPARATOR, wxNullBitmap, wxEmptyString);
}

void wxToolStrip::RemoveTool(wxToolStripTool* tool)
{
    m_tools.DeleteObject(tool);
}

void wxToolStrip::ClearTools()
{
    m_tools.DeleteContents(TRUE);
    m_tools.Clear();
    m_tools.DeleteContents(FALSE);
}

void wxToolStrip::Realize()
{
    int x = 0;
    int y = 0;

    wxList::compatibility_iterator node = m_tools.GetFirst();
    while (node)
    {
        wxToolStripTool* tool = (wxToolStripTool*) node->GetData();
        tool->m_position = wxPoint(x, y);

        if (tool->GetId() == wxID_SEPARATOR)
        {
            if (GetStyle() & wxTB_HORIZONTAL)
            {
                x += m_separatorSize;
            }
            else
            {
                y += m_separatorSize;
            }
        }
        else
        {
            if (GetStyle() & wxTB_HORIZONTAL)
            {
                x += m_toolSpacing + tool->GetNormalBitmap().GetWidth();
            }
            else
            {
                y += m_toolSpacing + tool->GetNormalBitmap().GetHeight();
            }
        }

        node = node->GetNext();
    }
    if (GetStyle() & wxTB_HORIZONTAL)
    {
        m_size = wxSize(x, m_bitmapSize.y);
    }
    else
    {
        m_size = wxSize(m_bitmapSize.x, y);
    }
}


void wxToolStrip::SetSize(int x, int y, int width, int height)
{
    m_position = wxPoint(x, y);
    m_size = wxSize(width, height);
}

void wxToolStrip::OnLeftClick(int id)
{
    wxCommandEvent event(wxEVT_COMMAND_TOOL_CLICKED, id);
    event.SetEventObject(this);

    if (!ProcessEvent(event))
#if wxCHECK_VERSION(2,9,0)
        m_parent->ProcessWindowEvent(event);
#else
        m_parent->ProcessEvent(event);
#endif
}

wxToolStripTool* wxToolStrip::HitTest(const wxPoint& pt)
{
    wxList::compatibility_iterator node = m_tools.GetFirst();
    while (node)
    {
        wxToolStripTool* tool = (wxToolStripTool*) node->GetData();
        if (tool->GetId() == wxID_SEPARATOR)
        {
        }
        else
        {
            wxPoint pos = tool->m_position + m_position;
            if (tool->GetNormalBitmap().Ok())
            {
                wxSize size(tool->GetNormalBitmap().GetWidth(), tool->GetNormalBitmap().GetHeight());
                wxRect rect(pos, size);
                if (rect.Contains(pt))
                    return tool;
            }
        }

        node = node->GetNext();
    }
    return NULL;
}
