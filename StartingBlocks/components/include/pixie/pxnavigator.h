/////////////////////////////////////////////////////////////////////////////
// Name:        pxnavigator.h
// Purpose:     UI framework general project navigator base class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-23
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXNAVIGATOR_H_
#define _PX_PXNAVIGATOR_H_

#include "pixie/pxsymbols.h"
#include "pixie/pxdocview.h"

#include "wx/dynarray.h"

/**
    @class pxCustomNavigatorData

    A base class that applications can use for storing custom data in outline nodes.
    Derive and override pure virtual functions.
 **/

class pxCustomNavigatorData: public wxEvtHandler
{
    DECLARE_CLASS(pxCustomNavigatorData)
public:
    pxCustomNavigatorData(pxNavigatorItem* item = NULL) { Init(); m_navigatorItem = item; }

    void Init() { m_navigatorItem = NULL; }

    /// Get the item's name for display in the tree.
    virtual wxString GetItemName() const = 0;

    /// Get the name of the icon to be shown next to the item name.
    virtual wxString GetIconName() const = 0;

    /// Get the id of the icon to be shown next to the item name,
    /// if not using a name.
    virtual int GetIconId() const { return -1; }

    /// Make bold
    virtual bool MakeBold() const { return false; }

    /// Called when the item is selected in the navigator.
    virtual void OnSelection(pxView* WXUNUSED(view)) {}

    /// Called when the context menu is invoked for this item.
    virtual void OnContextMenu(pxView* WXUNUSED(view), wxContextMenuEvent& WXUNUSED(event)) {}

    pxNavigatorItem* GetNavigatorItem() const { return m_navigatorItem; }
    void SetNavigatorItem(pxNavigatorItem* item) { m_navigatorItem = item; }
protected:

    pxNavigatorItem* m_navigatorItem;
};

/**
    @class pxNavigatorItem

    A base class providing item functionality. Derive to provide
    an appropriate item for the actual navigator control.
 **/

class pxNavigatorItem: public wxObject
{
    DECLARE_CLASS(pxNavigatorItem)
public:
    pxNavigatorItem(pxDocument* doc = NULL, pxCustomNavigatorData* data = NULL);
    ~pxNavigatorItem();

    /// Initialisation
    void Init() { m_doc = NULL; m_customData = NULL; }

    /// Set document
    void SetDocument(pxDocument* doc) { m_doc = doc; }

    /// Get document
    pxDocument* GetDocument() const { return m_doc; }

    /// Set custom data
    void SetCustomData(pxCustomNavigatorData* data) { m_customData = data; }

    /// Get document
    pxCustomNavigatorData* GetCustomData() const { return m_customData; }

protected:
    pxDocument*             m_doc;
    pxCustomNavigatorData*  m_customData; // only if a custom outline item
};

WX_DEFINE_ARRAY_PTR(pxNavigatorItem*, pxNavigatorItemArray);

/**
    @class pxProjectNavigator

    A base class providing functionality for project navigation.
 **/

class pxProjectNavigator: public wxObject
{
    DECLARE_CLASS(pxProjectNavigator)
public:
    pxProjectNavigator() { Init(); }

    /// Initialisation
    void Init() { m_navigatorWindow = NULL; }

    /// Creates the navigator window.
    virtual wxWindow* CreateNavigatorWindow(wxWindow* parent) = 0;

    /// Inserts the given document into the navigation control,
    /// creating the navigation items.
    virtual bool InsertDocument(pxDocument* doc, pxDocument* parent) = 0;

    /// Inserts a custom item into the navigation control.
    virtual pxNavigatorItem* InsertCustomItem(pxDocument* doc, pxCustomNavigatorData* data, pxNavigatorItem* parent, pxNavigatorItem* relativeTo = NULL, bool insertAfter = true) = 0;

    /// Gets the selected document.
    /// Pass pxSELECTED_PARENT_DOCUMENT_ONLY or pxSELECTED_DOCUMENT_OR_CHILD
    virtual pxDocument* GetSelectedDocument(int which) = 0;

    /// Select the given document
    virtual bool SelectDocument(pxDocument* doc);

    /// Ensure the given document is visible in the project navigator
    virtual bool EnsureDocumentVisible(pxDocument* doc);

    /// Expand the document children to the given max. number of levels (-1 = any number)
    virtual bool ExpandDocument(pxDocument* doc, int noLevels) = 0;

    /// Update the text and/or icon for the document in the navigator
    virtual bool UpdateDocumentLabel(pxDocument* doc) = 0;

    /// Unselect item
    virtual bool UnselectItem() = 0;

    /// Gets the selected item.
    virtual pxNavigatorItem* GetSelectedItem() = 0;

    /// Delete the item
    virtual bool DeleteItem(pxNavigatorItem* item) = 0;

    /// Delete all items
    virtual bool DeleteAllItems() = 0;

    /// Select the given item
    virtual bool SelectItem(pxNavigatorItem* item) = 0;

    /// Expand the given item
    virtual bool ExpandItem(pxNavigatorItem* item) = 0;

    /// Is the given item expanded?
    virtual bool IsItemExpanded(pxNavigatorItem* item) = 0;

    /// Update the text and image in the given item
    virtual bool UpdateItemLabel(pxNavigatorItem* item) = 0;

    /// Update the text and image in the given item and all of its children
    virtual bool UpdateItemLabels(pxNavigatorItem* item);

    /// Ensure the given item is visible in the project navigator
    virtual bool EnsureItemVisible(pxNavigatorItem* item) = 0;

    /// Get the parent item
    virtual pxNavigatorItem* GetParent(pxNavigatorItem* item) = 0;

    /// Get the children
    virtual pxNavigatorItemArray GetChildren(pxNavigatorItem* item) = 0;

    /// Get the child count
    virtual int GetChildrenCount(pxNavigatorItem* item) = 0;

    /// Refresh the underlying window
    virtual void Refresh() = 0;

    /// Called when the navigator window is touched, i.e. clicking on the item.
    /// The navigator should call pxProjectManager::OnNavigatorTouched.
    virtual void TouchNavigator(wxEvent& event) = 0;

    /// Suppress reaction from selection events
    virtual void SetSuppressDisplay(bool suppress) = 0;

    /// Set navigator window
    void SetNavigatorWindow(wxWindow* win) { m_navigatorWindow = win; }

    /// Get navigation window
    wxWindow* GetNavigatorWindow() const { return m_navigatorWindow; }

protected:
    wxWindow* m_navigatorWindow;
};

#endif
  // _PX_PXNAVIGATOR_H_

