/////////////////////////////////////////////////////////////////////////////
// Name:        pxnavigator_tree.h
// Purpose:     UI framework general project navigator tree class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-23
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXNAVIGATORTREE_H_
#define _PX_PXNAVIGATORTREE_H_

#include "pixie/pxnavigator.h"
#include "pixie/pxtreectrl.h"

/**
    @class pxNavigatorItemTree

    Tree item.
 **/

class pxNavigatorItemTree: public pxNavigatorItem
{
    DECLARE_CLASS(pxNavigatorItemTree)
public:
    pxNavigatorItemTree(pxDocument* doc = NULL, pxCustomNavigatorData* data = NULL);
    ~pxNavigatorItemTree();

    /// Initialisation
    void Init() { m_id = wxTreeItemId(); }

    /// Set tree item id
    void SetTreeItem(wxTreeItemId& id) { m_id = id; }

    /// Get tree item id
    wxTreeItemId GetTreeItem() const { return m_id; }

protected:
    wxTreeItemId m_id;
};

/**
    @class pxProjectNavigatorTree

    Provides tree control navigation.
 **/

class pxProjectNavigatorTree: public pxProjectNavigator
{
    DECLARE_CLASS(pxProjectNavigatorTree)
public:
    pxProjectNavigatorTree();
    ~pxProjectNavigatorTree();

    /// Initialisation
    void Init() { }

    /// Creates the navigator window.
    virtual wxWindow* CreateNavigatorWindow(wxWindow* parent);

    /// Inserts the given document into the navigation control,
    /// creating the navigation items.
    virtual bool InsertDocument(pxDocument* doc, pxDocument* parent);

    /// Inserts a custom item into the navigation control.
    virtual pxNavigatorItem* InsertCustomItem(pxDocument* doc, pxCustomNavigatorData* data, pxNavigatorItem* parent, pxNavigatorItem* relativeTo = NULL, bool insertAfter = true);

    /// Gets the selected document.
    /// Pass pxSELECTED_PARENT_DOCUMENT_ONLY or pxSELECTED_DOCUMENT_OR_CHILD
    virtual pxDocument* GetSelectedDocument(int which);

    /// Expand the document children to the given max. number of levels (-1 = any number)
    virtual bool ExpandDocument(pxDocument* doc, int noLevels);

    /// Update the text and/or icon for the document in the navigator
    virtual bool UpdateDocumentLabel(pxDocument* doc);

    /// Ensure the given item is visible in the project navigator
    virtual bool EnsureItemVisible(pxNavigatorItem* item);

    /// Unselect item
    virtual bool UnselectItem();

    /// Gets the selected item.
    virtual pxNavigatorItem* GetSelectedItem();

    /// Delete the item
    virtual bool DeleteItem(pxNavigatorItem* item);

    /// Delete all items
    virtual bool DeleteAllItems();

    /// Select the given item
    virtual bool SelectItem(pxNavigatorItem* item);

    /// Expand the given item
    virtual bool ExpandItem(pxNavigatorItem* item);

    /// Is the given item expanded?
    virtual bool IsItemExpanded(pxNavigatorItem* item);

    /// Update the text in the given item
    virtual bool UpdateItemLabel(pxNavigatorItem* item);

    /// Get the parent item
    virtual pxNavigatorItem* GetParent(pxNavigatorItem* item);

    /// Get the children
    virtual pxNavigatorItemArray GetChildren(pxNavigatorItem* item);

    /// Get the child count
    virtual int GetChildrenCount(pxNavigatorItem* item);

    /// Refresh the underlying window
    virtual void Refresh();

    /// Called when the navigator window is touched, i.e. clicking on the item.
    /// The navigator should call pxProjectManager::OnNavigatorTouched.
    virtual void TouchNavigator(wxEvent& event);

    /// Suppress reaction from selection events
    virtual void SetSuppressDisplay(bool suppress);

// IMPLEMENTATION

    /// Get tree control
    pxTreeCtrl* GetTreeCtrl() const { return wxDynamicCast(m_navigatorWindow, pxTreeCtrl); }

    /// Get the tree navigation item, if any
    pxNavigatorItemTree* GetDocumentItem(pxDocument* doc) const;

    /// Get the tree item, if any
    wxTreeItemId GetDocumentTreeItemId(pxDocument* doc) const;

    /// Get the tree item, if any
    wxTreeItemId GetTreeItemId(pxNavigatorItem* item) const;

protected:
};

#endif
  // _PX_PXNAVIGATORTREE_H_

