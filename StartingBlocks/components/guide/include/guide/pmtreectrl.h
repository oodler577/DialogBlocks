/////////////////////////////////////////////////////////////////////////////
// Name:        pmtreectrl.h
// Purpose:     UI framework project tree control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmtreectrl.h,v 1.2 2007/11/15 06:53:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMTREECTRL_H_
#define _PM_PMTREECTRL_H_

#include "wx/treectrl.h"
#include "wx/imaglist.h"
#include "wx/dragimag.h"

#define pmTREE_DRAG_NONE      0
#define pmTREE_DRAG_START     1
#define pmTREE_DRAG_DRAGGING  2

class pmProject;

/*!
 * This is the hierarchy control used to display and manipulate
 * the project tree.
 */

class pmTreeCtrl: public wxTreeCtrl
{

DECLARE_CLASS(pmTreeCtrl)
public:

    pmTreeCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
       long style = 0);

    ~pmTreeCtrl();

    void TileBitmap(wxBitmap& bitmap, wxDC& dc);

    void OnSelChanged(wxTreeEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    // void OnRightDown(wxMouseEvent& event);

    void OnContextMenu(wxContextMenuEvent& event);

//    void OnLeftClick(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnMouseMove(wxMouseEvent& event);
    void OnBeginDrag(wxTreeEvent& event);
    void OnEndDrag(wxTreeEvent& event);
    void OnKeyDown(wxTreeEvent& event);

    //// Helpers

    // Return the document if the item under the cursor is valid for a drop
    pmDocument* FindDropItem(const wxPoint& pt);

    wxMenu* GetTreeMenu() const { return m_treeMenu; }
    void SetTreeMenu(wxMenu* menu) { m_treeMenu = menu; }

    pmProject* GetCurrentProject() { return m_currentProject; }

    // Suppress display to avoid recursion
    void SetSuppressDisplay(bool suppress) { m_suppressDisplay = suppress; }
    bool GetSuppressDisplay() const { return m_suppressDisplay ; }

    void SetDoubleEventChecking(bool checking, const wxTreeItemId& id = wxTreeItemId());

protected:
    int             m_dragMode;
    bool            m_isCaptured;
    wxCursor        m_dragCursor;
    pmDocument*     m_draggedNote;
    wxTreeItemId    m_lastHighlighted;
    wxDragImage*    m_dragImage;
    wxMenu*         m_treeMenu;
    pmProject*      m_currentProject;
    bool            m_controlDown;
    bool            m_shiftDown;
    bool            m_suppressDisplay;

    bool            m_doubleEventChecking;
    int             m_doubleEventCounter;
    wxTreeItemId    m_doubleEventItem;

DECLARE_EVENT_TABLE()
};

class pmDocument;

/*!
 * This wraps up each pointer to the document
 */

class pmTreeData: public wxTreeItemData
{
public:
    pmTreeData(pmDocument* doc);

    inline pmDocument* GetDocument() const { return m_document; }

protected:
    pmDocument* m_document;
};

#endif
  // _PM_PMTREECTRL_H_

