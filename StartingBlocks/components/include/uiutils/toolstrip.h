/////////////////////////////////////////////////////////////////////////////
// Name:        toolstrip.h
// Purpose:     Toolbar-like control using parent window
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _TOOLSTRIP_H_
#define _TOOLSTRIP_H_

#include "wx/toolbar.h"

/*
 * wxToolStrip is a bit like a toolbar, but uses the parent
 * for painting and directing events to it, so it can be
 * drawn transparently.
 */

class wxToolStripTool;
class wxToolStrip: public wxEvtHandler
{
    DECLARE_CLASS(wxToolStrip)
public:
    wxToolStrip(wxWindow* parent, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTB_HORIZONTAL);
    wxToolStrip() { Init(); }
    ~wxToolStrip() { ClearTools(); }

    bool Create(wxWindow* parent, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTB_HORIZONTAL);
    void Init();

    virtual void Paint(wxDC& dc);
    virtual bool ProcessMouseEvent(wxMouseEvent& event);

    long GetStyle() const { return m_style; }
    void SetStyle(long style) { m_style = style; }

    int GetSeparatorSize() const { return m_separatorSize; }
    void SetSeparatorSize(int separatorSize) { m_separatorSize = separatorSize; }

    int GetToolSpacing() const { return m_toolSpacing; }
    void GetToolSpacing(int toolSpacing) { m_toolSpacing = toolSpacing; }

    wxList& GetTools() { return m_tools; }

    virtual void SetToolBitmapSize(const wxSize& toolBitmapSize) { m_bitmapSize = toolBitmapSize; }
    virtual wxSize GetToolBitmapSize() const { return m_bitmapSize ; }

    virtual void AddTool(wxToolStripTool* tool);
    virtual void AddTool(int id, const wxBitmap& bitmap, const wxString& helpString = wxEmptyString);
    virtual void AddSeparator();
    virtual void RemoveTool(wxToolStripTool* tool);
    virtual void ClearTools();
    virtual void Realize();

    virtual void SetSize(int x, int y, int width, int height);
    virtual void SetPosition(const wxPoint& pos) { m_position = pos; }
    virtual void SetSize(const wxSize& size) { m_size = size; }
    virtual const wxPoint& GetPosition() const { return m_position; }
    virtual const wxSize& GetSize() const { return m_size; }
    virtual wxRect GetRect() const { return wxRect(m_position, m_size); }

    // Event handling

    virtual wxToolStripTool* HitTest(const wxPoint& pos);
    virtual void OnLeftClick(int id);

    virtual wxWindow* GetParent() { return m_parent; }

protected:
    long        m_style;
    wxPoint     m_position;
    wxSize      m_size;
    wxWindow*   m_parent;
    wxList      m_tools;
    wxSize      m_bitmapSize;
    int         m_separatorSize;
    int         m_toolSpacing;


// DECLARE_EVENT_TABLE()
};

// Reuse the toolbar tool class
class wxToolStripTool : public wxToolBarToolBase
{
public:
    wxToolStripTool (wxToolBarBase *tbar,
                  int id,
                  const wxString& label,
                  const wxBitmap& bmpNormal,
                  const wxBitmap& bmpDisabled,
                  wxItemKind kind,
                  wxObject *clientData,
                  const wxString& shortHelp,
                  const wxString& longHelp)
        : wxToolBarToolBase (tbar, id, label, bmpNormal, bmpDisabled, kind,
                            clientData, shortHelp, longHelp)
    {
    }

    wxToolStripTool(wxToolBar *tbar, wxControl *control)
        : wxToolBarToolBase(tbar, control
#if wxCHECK_VERSION(2,9,0)
        , wxEmptyString
#endif
        )
    {
    }

    // Position relative to top-left of parent
    wxPoint m_position;
};

#endif
    // _TOOLSTRIP_H_

