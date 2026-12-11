/////////////////////////////////////////////////////////////////////////////
// Name:        pxtreectrl.h
// Purpose:     UI framework project tree control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxtreectrl.h,v 1.2 2007/11/15 06:53:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXTREECTRL_H_
#define _PX_PXTREECTRL_H_

#include <wx/treectrl.h>
#include <wx/imaglist.h>
#include <wx/dragimag.h>

#define pxTREE_DRAG_NONE      0
#define pxTREE_DRAG_START     1
#define pxTREE_DRAG_DRAGGING  2

class pxProject;
class pxNavigatorItemTree;

/*!
 * This is the hierarchy control used to display and manipulate
 * the project tree.
 */

class pxTreeCtrl: public wxTreeCtrl
{

DECLARE_CLASS(pxTreeCtrl)
public:

    pxTreeCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
       long style = 0);

    ~pxTreeCtrl();

    void TileBitmap(wxBitmap& bitmap, wxDC& dc);

    void OnSelChanged(wxTreeEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnLeftDown(wxMouseEvent& event);
    void OnRightDown(wxMouseEvent& event);

    void OnContextMenu(wxContextMenuEvent& event);

//    void OnLeftClick(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnMouseMove(wxMouseEvent& event);
    void OnBeginDrag(wxTreeEvent& event);
    void OnEndDrag(wxTreeEvent& event);
    void OnKeyDown(wxTreeEvent& event);
    void OnItemActivated(wxTreeEvent& event);
    void OnIdle(wxIdleEvent& event);

    //// Helpers

    // Get the named image list
    wxNamedImageList& GetNamedImageList() { return m_namedImageList; }

    // Use DPI-appropriate size
    wxSize GetImageListSize() const;

    // Shows the context menu
    void ShowContextMenu(wxContextMenuEvent& event);

    // Return the document if the item under the cursor is valid for a drop
    pxNavigatorItemTree* FindDropItem(const wxPoint& pt);

    wxMenu* GetTreeMenu() const { return m_treeMenu; }
    void SetTreeMenu(wxMenu* menu) { m_treeMenu = menu; }

    pxProject* GetCurrentProject() { return m_currentProject; }

    // Suppress display to avoid recursion
    void SetSuppressDisplay(bool suppress) { m_suppressDisplay = suppress; }
    bool GetSuppressDisplay() const { return m_suppressDisplay ; }

    // Needed to prevent project tree growing with contents in wxWidgets 3.1.4+ on Mac
    virtual wxSize DoGetBestSize() const;

protected:
    int             m_dragMode;
    bool            m_isCaptured;
    wxCursor        m_dragCursor;
    pxNavigatorItemTree* m_draggedItem;
    wxTreeItemId    m_lastHighlighted;
    wxTreeItemId    m_pendingFocus;
    wxDragImage*    m_dragImage;
    wxMenu*         m_treeMenu;
    pxProject*      m_currentProject;
    bool            m_controlDown;
    bool            m_shiftDown;
    bool            m_suppressDisplay;
    wxNamedImageList m_namedImageList;

DECLARE_EVENT_TABLE()
};

class pxDocument;

/*!
 * This wraps up each pointer to the document
 */

class pxTreeData: public wxTreeItemData
{
public:
    pxTreeData(pxDocument* doc, pxNavigatorItemTree* item);
    ~pxTreeData();

    pxDocument* GetDocument() const { return m_document; }

    pxNavigatorItemTree* GetItem() const { return m_navigatorItem; }
    void SetItem(pxNavigatorItemTree* item) { m_navigatorItem = item; }

protected:
    pxDocument*             m_document;
    pxNavigatorItemTree*    m_navigatorItem;
};

#endif
  // _PX_PXTREECTRL_H_

