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

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxnavigator_tree.h"
#include "pixie/pxroot.h"

IMPLEMENT_CLASS(pxProjectNavigatorTree, pxProjectNavigator)
IMPLEMENT_CLASS(pxNavigatorItemTree, pxNavigatorItem)

pxNavigatorItemTree::pxNavigatorItemTree(pxDocument* doc, pxCustomNavigatorData* data): pxNavigatorItem(doc, data)
{
    Init();
}

pxNavigatorItemTree::~pxNavigatorItemTree()
{
}

pxProjectNavigatorTree::pxProjectNavigatorTree()
{
    Init();
}

pxProjectNavigatorTree::~pxProjectNavigatorTree()
{
}


/// Creates the navigator window.
wxWindow* pxProjectNavigatorTree::CreateNavigatorWindow(wxWindow* parent)
{
    pxTreeCtrl* treeCtrl = new pxTreeCtrl(parent, pxID_WINDOW_PROJECT_TOOLS, wxDefaultPosition,
        wxDefaultSize,
#if defined(__WXGTK20__) || defined(__WXMAC__)
        wxTR_HAS_BUTTONS|wxTR_NO_LINES|
#else
        wxTR_HAS_BUTTONS|
#endif
        wxTR_HIDE_ROOT|wxSUNKEN_BORDER|wxCLIP_CHILDREN);

#ifdef __WXMAC__
    //treeCtrl->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    //treeCtrl->SetBackgroundColour(*wxWHITE);
#endif

    m_navigatorWindow = treeCtrl;

    return treeCtrl;
}

#ifdef __WXMAC__
#define USE_BOLD 1
#else
#define USE_BOLD 1
#endif

/// Inserts the given document into the navigation control,
/// creating the navigation items.
bool pxProjectNavigatorTree::InsertDocument(pxDocument* doc, pxDocument* parent)
{
    if (GetDocumentTreeItemId(doc).IsOk())
        return true;

    pxTreeCtrl* treeCtrl = GetTreeCtrl();

    wxTreeItemId parentId;
    wxTreeItemId childId;
    wxTreeItemId previousId;

    pxDocument* previousSibling = doc->FindPreviousSibling();
    if (previousSibling && GetDocumentTreeItemId(previousSibling).IsOk())
        previousId = GetDocumentTreeItemId(previousSibling);

    if (parent && GetDocumentTreeItemId(parent).IsOk())
        parentId = GetDocumentTreeItemId(parent);

    wxString title(doc->GetName());

    int image = -1;
    if (!doc->GetStatusIconName().IsEmpty())
        image = treeCtrl->GetNamedImageList().FindIconIndex(doc->GetStatusIconName());
    if (image == -1)
        image = treeCtrl->GetNamedImageList().FindIconIndex(doc->GetIconName());

    bool makeBold = false;
    if (doc->IsKindOf(CLASSINFO(pxRootDocument)))
    {
        if (doc->GetParent())
        {
            title = doc->GetProject()->GetProjectName();
#if USE_BOLD
            makeBold = true;
#endif
        }
    }

    pxNavigatorItemTree* navigatorItem = new pxNavigatorItemTree(doc);

    if (!parentId.IsOk())
        childId = treeCtrl->AddRoot(title, image, -1, new pxTreeData(doc, navigatorItem));
    else
    {
        childId = treeCtrl->InsertItem(parentId, previousId, title, image, -1, new pxTreeData(doc, navigatorItem));
        // At least on Windows, the parent is not always updated
        // to reflect a new insertion.
#ifdef __WXMSW__
        wxRect rect;
        if ( treeCtrl->GetBoundingRect(parentId, rect) )
        {
            treeCtrl->RefreshRect(rect);
        }
#endif
    }

    if (makeBold)
        treeCtrl->SetItemBold(childId, true);

    navigatorItem->SetTreeItem(childId);
    doc->SetNavigatorItem(navigatorItem);

    return true;
}

// Inserts a custom item into the navigation control.
pxNavigatorItem* pxProjectNavigatorTree::InsertCustomItem(pxDocument* doc, pxCustomNavigatorData* data, pxNavigatorItem* parent, pxNavigatorItem* relativeTo, bool insertAfter)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();

    wxTreeItemId parentId = GetTreeItemId(parent);
    wxTreeItemId childId;
    wxTreeItemId previousId;

    int nextPosition = -1;

    if (relativeTo)
    {
        if (insertAfter)
        {
            previousId = GetTreeItemId(relativeTo);
        }
        else
        {
            // Find the position to insert in front of
            pxNavigatorItemArray children = GetChildren(parent);
            nextPosition = children.Index(relativeTo);
        }
    }

    wxString title(data->GetItemName());

    int image = -1;
    
    if (!data->GetIconName().IsEmpty())
        image = treeCtrl->GetNamedImageList().FindIconIndex(data->GetIconName());
    else
        image = data->GetIconId();

#if USE_BOLD
    bool makeBold = data->MakeBold();
#else
    bool makeBold = false;
#endif
    pxNavigatorItemTree* navigatorItem = new pxNavigatorItemTree(doc, data);

    if (!parentId.IsOk())
    {
        childId = treeCtrl->AddRoot(title, image, -1, new pxTreeData(doc, navigatorItem));
    }
    else if (relativeTo && (insertAfter || nextPosition != -1))
    {
        if (insertAfter)
            childId = treeCtrl->InsertItem(parentId, previousId, title, image, -1, new pxTreeData(doc, navigatorItem));
        else
            childId = treeCtrl->InsertItem(parentId, (size_t) nextPosition, title, image, -1, new pxTreeData(doc, navigatorItem));
    }
    else
        childId = treeCtrl->AppendItem(parentId, title, image, -1, new pxTreeData(doc, navigatorItem));

    if (makeBold)
        treeCtrl->SetItemBold(childId, true);

    // At least on Windows, the parent is not always updated
    // to reflect a new insertion.
#ifdef __WXMSW__
    wxRect rect;
    if ( treeCtrl->GetBoundingRect(parentId, rect) )
    {
        treeCtrl->RefreshRect(rect);
    }
#endif

    navigatorItem->SetTreeItem(childId);
    data->SetNavigatorItem(navigatorItem);

    return navigatorItem;
}

// Select the given item
bool pxProjectNavigatorTree::SelectItem(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();

    /// Get the tree item, if any
    wxTreeItemId id = GetTreeItemId(item);
    
    if (id.IsOk() && !(treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT)))
    {
        treeCtrl->SelectItem(id);
        return true;
    }
    else
        return false;
}

// Gets the selected document.
// Pass pxSELECTED_PARENT_DOCUMENT_ONLY or pxSELECTED_DOCUMENT_OR_CHILD
pxDocument* pxProjectNavigatorTree::GetSelectedDocument(int which)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();

    if (treeCtrl && treeCtrl->GetSelection())
    {
        pxTreeData* treeData = (pxTreeData*) treeCtrl->GetItemData(treeCtrl->GetSelection());
        if (treeData && treeData->GetDocument())
        {
            pxDocument* doc = treeData->GetDocument();
            if (which == pxSELECTED_PARENT_DOCUMENT_ONLY)
                doc = doc->GetViewableDocument();
            return doc;
        }
    }

    return NULL;
}

#if 0
// Select the given document
bool pxProjectNavigatorTree::SelectDocument(pxDocument* doc)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    wxTreeItemId id = GetDocumentTreeItemId(doc);
    if (id.IsOk() && !(treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT)))
    {
        treeCtrl->SelectItem(id);
        return true;
    }
    else
        return false;
}
#endif

// Ensure the given document is visible in the project navigator
bool pxProjectNavigatorTree::EnsureItemVisible(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    wxTreeItemId id = GetTreeItemId(item);
    if (id.IsOk() && !(treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT)))
    {
        treeCtrl->EnsureVisible(id);
        return true;
    }
    else
        return false;
}

// Unselect item
bool pxProjectNavigatorTree::UnselectItem()
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    treeCtrl->Unselect();
    return true;
}

// Expand the given item
bool pxProjectNavigatorTree::ExpandItem(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    wxTreeItemId id = GetTreeItemId(item);
    if (id.IsOk() && !(treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT)))
    {
        treeCtrl->Expand(id);
        return true;
    }
    else
        return false;
}

// Is the given item expanded?
bool pxProjectNavigatorTree::IsItemExpanded(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    wxTreeItemId id = GetTreeItemId(item);
    if (id.IsOk() && !(treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT)))
    {
        return treeCtrl->IsExpanded(id);
    }
    else
        // A hidden root is always considered expanded
        return true;
}

// Gets the selected item.
pxNavigatorItem* pxProjectNavigatorTree::GetSelectedItem()
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    wxTreeItemId id = treeCtrl->GetSelection();
    if (id.IsOk())
    {
        pxTreeData* treeData = (pxTreeData*) treeCtrl->GetItemData(id);
        if (treeData)
            return treeData->GetItem();
    }
    return NULL;
}

// Update the text in the given item
bool pxProjectNavigatorTree::UpdateItemLabel(pxNavigatorItem* item)
{
    if (item->GetDocument() && item->GetDocument()->GetNavigatorItem() == item)
        return UpdateDocumentLabel(item->GetDocument());
    else if (item->GetCustomData())
    {
        pxTreeCtrl* treeCtrl = GetTreeCtrl();
        wxTreeItemId id = GetTreeItemId(item);
        if (id.IsOk())
        {
            wxString title(item->GetCustomData()->GetItemName());
            
            int image = -1;
            
            if (!item->GetCustomData()->GetIconName().IsEmpty())
                image = treeCtrl->GetNamedImageList().FindIconIndex(item->GetCustomData()->GetIconName());
            else
                image = item->GetCustomData()->GetIconId();

            treeCtrl->SetItemText(id, title);
            treeCtrl->SetItemImage(id, image);
            
#if USE_BOLD
            bool makeBold = item->GetCustomData()->MakeBold();
#else
            bool makeBold = false;
#endif
            if (makeBold)
                treeCtrl->SetItemBold(id, true);

            return true;
        }
    }
    return false;
}

// Expand the document children to the given max. number of levels (-1 = any number)
bool pxProjectNavigatorTree::ExpandDocument(pxDocument* doc, int noLevels)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();

    if (noLevels == -1)
        noLevels = 10000;
    if (noLevels == 0)
        return true;

    wxTreeItemId id = GetDocumentTreeItemId(doc);

    if (id.IsOk() && treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT))
    {
        // TODO: expand children individually
        return true;
    }


    if (id.IsOk() && treeCtrl->GetChildrenCount(id) > 0)
        treeCtrl->Expand(id);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        ExpandDocument(child, noLevels - 1);
        node = node->GetNext();
    }

    return true;
}

// Update the text and/or icon for the navigator item
bool pxProjectNavigatorTree::UpdateDocumentLabel(pxDocument* doc)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    int imageIndex = -1;

    if (!doc->GetStatusIconName().IsEmpty())
        imageIndex = treeCtrl->GetNamedImageList().FindIconIndex(doc->GetStatusIconName());

    if (imageIndex == -1)
        imageIndex = treeCtrl->GetNamedImageList().FindIconIndex(doc->GetIconName());

    wxTreeItemId id = GetDocumentTreeItemId(doc);

    if (id.IsOk() && treeCtrl->GetRootItem() == id && treeCtrl->HasFlag(wxTR_HIDE_ROOT))
        return true;

    if (id.IsOk())
    {
        treeCtrl->SetItemImage(id, imageIndex, wxTreeItemIcon_Normal);
        treeCtrl->SetItemImage(id, imageIndex, wxTreeItemIcon_Selected);
        treeCtrl->SetItemText(id, doc->GetEffectiveName());

        return true;
    }
    else
        return false;
}

// Delete the item
bool pxProjectNavigatorTree::DeleteItem(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    pxNavigatorItemTree* treeItem = wxDynamicCast(item, pxNavigatorItemTree);
    if (!treeItem)
        return false;

    wxTreeItemId id = treeItem->GetTreeItem();
    if (id.IsOk())
    {
        if (item->GetDocument() && item->GetDocument()->GetNavigatorItem() == item)
            item->GetDocument()->SetNavigatorItem(NULL);
        treeCtrl->Delete(id); // will implicitly delete the navigator item object
    }
    return true;
}

// Delete all items
bool pxProjectNavigatorTree::DeleteAllItems()
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    if (treeCtrl)
        treeCtrl->DeleteAllItems();
    return true;
}

// Get the parent item
pxNavigatorItem* pxProjectNavigatorTree::GetParent(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    pxNavigatorItemTree* treeItem = wxDynamicCast(item, pxNavigatorItemTree);
    if (!treeItem)
        return NULL;

    wxTreeItemId id = treeItem->GetTreeItem();
    if (id.IsOk())
    {
        wxTreeItemId parentId = treeCtrl->GetItemParent(id);
        if (parentId.IsOk())
        {
            pxTreeData* treeData = (pxTreeData*) treeCtrl->GetItemData(parentId);
            if (treeData)
            {
                return treeData->GetItem();
            }
        }
    }
    return NULL;
}

// Refresh the underlying window
void pxProjectNavigatorTree::Refresh()
{
    GetTreeCtrl()->Refresh();
}


// Get the children
pxNavigatorItemArray pxProjectNavigatorTree::GetChildren(pxNavigatorItem* item)
{
    pxNavigatorItemArray arr;

    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    pxNavigatorItemTree* treeItem = wxDynamicCast(item, pxNavigatorItemTree);
    if (!treeItem)
        return arr;

    wxTreeItemId id = treeItem->GetTreeItem();
    if (id.IsOk())
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId childId = treeCtrl->GetFirstChild(id, cookie);
        while (childId.IsOk())
        {
            pxTreeData* treeData = (pxTreeData*) treeCtrl->GetItemData(childId);
            if (treeData && treeData->GetItem())
            {
                arr.Add(treeData->GetItem());
            }
            childId = treeCtrl->GetNextChild(id, cookie);
        }
    }

    return arr;
}

// Get the child count
int pxProjectNavigatorTree::GetChildrenCount(pxNavigatorItem* item)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    pxNavigatorItemTree* treeItem = wxDynamicCast(item, pxNavigatorItemTree);
    if (!treeItem)
        return 0;

    wxTreeItemId id = treeItem->GetTreeItem();
    if (id.IsOk())
    {
        return treeCtrl->GetChildrenCount(id);
    }
    return 0;
}


// Called when the navigator window is touched, i.e. clicking on the item.
// The navigator should call pxProjectManager::OnNavigatorTouched.
void pxProjectNavigatorTree::TouchNavigator(wxEvent& event)
{
    pxGetProjectManager().OnTouchNavigator(event);
}

// Suppress reaction from selection events
void pxProjectNavigatorTree::SetSuppressDisplay(bool suppress)
{
    pxTreeCtrl* treeCtrl = GetTreeCtrl();
    treeCtrl->SetSuppressDisplay(suppress);
}

// Get the tree navigation item, if any
pxNavigatorItemTree* pxProjectNavigatorTree::GetDocumentItem(pxDocument* doc) const
{
    return wxDynamicCast(doc->GetNavigatorItem(), pxNavigatorItemTree);
}

// Get the tree item, if any
wxTreeItemId pxProjectNavigatorTree::GetDocumentTreeItemId(pxDocument* doc) const
{
    pxNavigatorItemTree* item = GetDocumentItem(doc);
    if (item)
        return item->GetTreeItem();
    else
        return wxTreeItemId();
}

// Get the tree item, if any
wxTreeItemId pxProjectNavigatorTree::GetTreeItemId(pxNavigatorItem* item) const
{
    pxNavigatorItemTree* treeItem = wxDynamicCast(item, pxNavigatorItemTree);
    if (treeItem)
        return treeItem->GetTreeItem();
    else
        return wxTreeItemId();
}
