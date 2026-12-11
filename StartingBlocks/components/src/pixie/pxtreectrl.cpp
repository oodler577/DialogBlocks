/////////////////////////////////////////////////////////////////////////////
// Name:        pxtreectrl.cpp
// Purpose:     Tree control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxtreectrl.cpp,v 1.8 2008/01/25 14:25:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/dnd.h"

#ifdef __WXMSW__
#include "wx/msw/private.h"
#endif

#include "pixie/pxtreectrl.h"
#include "pixie/pxproject.h"
#include "pixie/pxroot.h"
#include "pixie/pxfolder.h"
#include "pixie/pxprojman.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxframe.h"
#include "pixie/pxnavigator_tree.h"

#include "uiutils/uiutils.h"

IMPLEMENT_CLASS(pxTreeCtrl, wxTreeCtrl)

BEGIN_EVENT_TABLE(pxTreeCtrl, wxTreeCtrl)
    EVT_TREE_SEL_CHANGED(pxID_WINDOW_PROJECT_TOOLS, pxTreeCtrl::OnSelChanged)
    EVT_ERASE_BACKGROUND(pxTreeCtrl::OnEraseBackground)
    EVT_LEFT_UP(pxTreeCtrl::OnLeftUp)
    EVT_LEFT_DOWN(pxTreeCtrl::OnLeftDown)
    EVT_RIGHT_DOWN(pxTreeCtrl::OnRightDown)
    EVT_MOTION(pxTreeCtrl::OnMouseMove)
    EVT_TREE_BEGIN_DRAG(pxID_WINDOW_PROJECT_TOOLS, pxTreeCtrl::OnBeginDrag)
    EVT_TREE_END_DRAG(pxID_WINDOW_PROJECT_TOOLS, pxTreeCtrl::OnEndDrag)
    EVT_TREE_KEY_DOWN(pxID_WINDOW_PROJECT_TOOLS, pxTreeCtrl::OnKeyDown)
    EVT_CONTEXT_MENU(pxTreeCtrl::OnContextMenu)
    EVT_TREE_ITEM_ACTIVATED(pxID_WINDOW_PROJECT_TOOLS, pxTreeCtrl::OnItemActivated)
    EVT_IDLE(pxTreeCtrl::OnIdle)
END_EVENT_TABLE()

class pxDnDText : public wxTextDropTarget
{
public:
  pxDnDText() { }

  virtual bool OnDropText(long x, long y, const wxChar *psz );

private:
};

// Define my frame constructor
pxTreeCtrl::pxTreeCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxTreeCtrl(parent, id, pos, size, style)
{
#ifndef __WXMSW__
    SetDropEffectAboveItem(true);
#endif

    m_pendingFocus = wxTreeItemId();
    m_dragMode = pxTREE_DRAG_NONE;
    m_isCaptured = false;
    m_draggedItem = NULL;
    m_lastHighlighted = wxTreeItemId();
    m_dragImage = (wxDragImage*) NULL;
    m_treeMenu = (wxMenu*) NULL;
    m_currentProject = NULL;
    m_controlDown = false;
    m_shiftDown = false;
    m_suppressDisplay = false;

    wxString projectsName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_PROJECTS);
    wxString documentsName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENTS);

    SetHelpText(wxString::Format(_("Manage your %s and %s here."), (const wxChar*) projectsName, (const wxChar*) documentsName));

    // Ensure the image list has been created in the correct size
    //pxGetProjectManager().GetImageListManager().CreateImageList(GetImageListSize());
    //SetImageList(pxGetProjectManager().GetImageList(GetImageListSize()));

    pxGetProjectManager().GetImageStore().Populate(& m_namedImageList, GetImageListSize());
    SetImageList(m_namedImageList.GetImageList());

//    SetDropTarget(new pxDnDText()); // Causes weird OLE errors (not enough storage)

    // Why did we do this?
    //UIUtilities::SetStandardWindowVariant(this);

    //pxApplyCustomForegroundColour(this);
}

pxTreeCtrl::~pxTreeCtrl()
{
    SetImageList(NULL /*, wxIMAGE_LIST_SMALL */);

    if (m_dragImage)
        delete m_dragImage;
    if (m_treeMenu)
        delete m_treeMenu;
}

// Use DPI-appropriate size, adjusted for user settings for scaling UI icons
// and availability of appropriate image lists.
wxSize pxTreeCtrl::GetImageListSize() const
{
    return pxGetProjectManager().GetImageStore().DetermineImageListSize(wxSize(16,16), this);
}


void pxTreeCtrl::OnSelChanged(wxTreeEvent& event)
{
    pxFocusSuppressor suppress;
    m_pendingFocus = wxTreeItemId();

    wxTreeItemId itemId = event.GetItem();
    if (!itemId.IsOk())
        return;

    if (itemId == GetRootItem())
        return;

    if (GetSuppressDisplay())
        return;

    pxTreeData* data = (pxTreeData*) GetItemData(itemId);
    if (data)
    {
        pxDocument* doc = data->GetDocument();
        pxDocument* viewableDoc = doc->GetViewableDocument();
        pxProject* oldProject = GetCurrentProject();
        if (!viewableDoc)
            return;

        pxDocument* childDoc = NULL;
        if (doc != viewableDoc)
            childDoc = doc;

        wxTreeItemId oldId = event.GetOldItem();

        if (!viewableDoc->GetProject() || !viewableDoc->GetProject()->IsClosing())
        {
            if (!pxGetProjectManager().ShowDocument(viewableDoc, false, childDoc))
            {
                bool oldSuppress = GetSuppressDisplay();
                SetSuppressDisplay(true);
                SelectItem(oldId);
                SetSuppressDisplay(oldSuppress);

                return;
            }
        }

        pxProject* newProject = pxGetProjectManager().GetSelectedProject();
        if (oldProject != newProject)
            pxGetProjectManager().OnSelProject(newProject);

        m_currentProject = newProject;

        // If the document views are in a tab to separate them
        // from other application functionality, show the tab.
        pxFrame* frame = wxDynamicCast(wxTheApp->GetTopWindow(), pxFrame);
        if (frame && frame->GetClientAreaNotebook())
        {
            size_t i = 0;
            for (i = 0; i < (size_t) frame->GetClientAreaNotebook()->GetPageCount(); i++)
            {
                wxWindow* win = frame->GetClientAreaNotebook()->GetPage(i);
                if (win == frame->GetMultiDocumentContainerWindow() &&
                    frame->GetClientAreaNotebook()->GetSelection() != (int) i)
                {
                    frame->GetClientAreaNotebook()->SetSelection(i);
                    break;
                }
            }
        }

        if (data->GetItem() && data->GetItem()->GetCustomData())
        {
            if (viewableDoc)
                data->GetItem()->GetCustomData()->OnSelection(viewableDoc->GetView());
        }
    }
}

void pxTreeCtrl::OnEraseBackground(wxEraseEvent& event)
{
    if (0) // pxGetApp().GetProjectManager().GetHeaderBackground().Ok())
    {
        if (event.GetDC())
            TileBitmap(pxGetProjectManager().GetHeaderBackground(), * (event.GetDC()));
        else
        {
            wxClientDC dc(this);
            TileBitmap(pxGetProjectManager().GetHeaderBackground(), dc);
        }
    }
    else
        event.Skip();
}

void pxTreeCtrl::OnLeftUp(wxMouseEvent& event)
{
    m_controlDown = event.ControlDown();
    m_shiftDown = event.ShiftDown();
    event.Skip();
}

void pxTreeCtrl::OnKeyDown(wxTreeEvent& event)
{
    if (event.GetKeyCode() == WXK_DELETE) // || event.GetKeyCode() == WXK_NUMPAD_DELETE)
    {
        wxCommandEvent commandEvent(wxEVT_COMMAND_MENU_SELECTED, pxID_TREE_DELETE);
        commandEvent.SetEventObject(this);
        GetEventHandler()->ProcessEvent(commandEvent);
    }
    else
        event.Skip();
}

void pxTreeCtrl::OnItemActivated(wxTreeEvent& event)
{
    // Can't immediately set the focus because double-click sets the
    // the focus back to the project tree.
    m_pendingFocus = event.GetItem();
    event.Skip();
}

void pxTreeCtrl::OnIdle(wxIdleEvent& event)
{
    if (m_pendingFocus.IsOk())
    {
        pxTreeData* data = (pxTreeData*) GetItemData(m_pendingFocus);
        if (data && data->GetDocument() && data->GetDocument()->GetView() && data->GetDocument()->GetChildren().GetCount() == 0)
        {
            data->GetDocument()->GetView()->SetFocus();
        }
        else
            event.Skip();
        m_pendingFocus = wxTreeItemId();
    }
    else
        event.Skip();
}

void pxTreeCtrl::OnMouseMove(wxMouseEvent& event)
{
    m_controlDown = event.ControlDown();
    m_shiftDown = event.ShiftDown();
    event.Skip();
}

void pxTreeCtrl::OnLeftDown(wxMouseEvent& event)
{
    if (event.AltDown())
    {
        wxPoint mousePos = event.GetPosition();

        int flags = 0;
        wxTreeItemId item = HitTest(mousePos, flags);

        if ((flags & wxTREE_HITTEST_ONITEMBUTTON) ||
            (flags & wxTREE_HITTEST_ONITEMICON) ||
            (flags & wxTREE_HITTEST_ONITEMINDENT) ||
            (flags & wxTREE_HITTEST_ONITEMLABEL))
        {
            SelectItem(item);
            pxTreeData* data = (pxTreeData*) GetItemData(item);
            if (data && data->GetDocument())
            {
                pxDocument* doc = data->GetDocument();
                pxDocument* viewableDoc = doc->GetViewableDocument();

                if (viewableDoc && viewableDoc->GetView() && viewableDoc->CanShowProperties())
                {
                    viewableDoc->GetView()->ShowProperties(wxGetTopLevelParent(this));
                }
            }
        }                
    }
    else
    {
        event.Skip();

        pxGetProjectManager().GetNavigator()->TouchNavigator(event);
    }
}

void pxTreeCtrl::OnRightDown(wxMouseEvent& event)
{
    pxGetProjectManager().GetNavigator()->TouchNavigator(event);

#ifdef __WXMSW__
    event.Skip();
#else
    // On platforms that use the generic tree control, we must handle right-down
    // ourselves in order to not select the item, but only temporarily
    // highlight it.
    wxContextMenuEvent contextEvent;
    contextEvent.SetPosition(ClientToScreen(event.GetPosition()));
    contextEvent.SetId(event.GetId());
    contextEvent.SetEventObject(event.GetEventObject());

    ShowContextMenu(contextEvent);
#endif
}

void pxTreeCtrl::OnContextMenu(wxContextMenuEvent& event)
{
    if (event.GetEventObject() != this)
    {
        event.Skip();
        return;
    }

    ShowContextMenu(event);
}

/// Shows the context menu
void pxTreeCtrl::ShowContextMenu(wxContextMenuEvent& event)
{
    wxPoint mousePos;
    int flags = 0;
    wxTreeItemId item = HitTest(mousePos, flags);
    if (event.GetPosition() == wxDefaultPosition)
    {
        // We used the context menu key
        mousePos = wxDefaultPosition;
        item = GetSelection();
        if (item.IsOk())
            flags = wxTREE_HITTEST_ONITEMLABEL;
    }
    else
    {
        mousePos = ScreenToClient(event.GetPosition());
        item = HitTest(mousePos, flags);
    }

    if ((flags & wxTREE_HITTEST_ONITEMBUTTON) ||
        (flags & wxTREE_HITTEST_ONITEMICON) ||
        (flags & wxTREE_HITTEST_ONITEMINDENT) ||
        (flags & wxTREE_HITTEST_ONITEMLABEL))
    {
#if pxUSE_CONTEXT_MENU_SELECT_DOCUMENT
        SelectItem(item);
#endif
        pxTreeData* data = (pxTreeData*) GetItemData(item);
        if (data && data->GetDocument())
        {
            pxDocument* doc = data->GetDocument();
            pxProject* project = doc->GetProject();
            pxDocument* viewableDoc = doc->GetViewableDocument();

#if !defined(__WXMSW__) && !pxUSE_CONTEXT_MENU_SELECT_DOCUMENT
            long id = doc->GetId();

            // Don't add a highlight if the item is already selected.
            if (pxGetProjectManager().GetSelectedDocument() && pxGetProjectManager().GetSelectedDocument() == doc)
                id = -1;

            if (id != -1)
                SetItemDropHighlight(item, true);
#endif

            pxGetProjectManager().SetContextDocument(doc);

            if (data->GetItem() && data->GetItem()->GetCustomData() && viewableDoc->GetView())
            {
                data->GetItem()->GetCustomData()->OnContextMenu(viewableDoc->GetView(), event);
            }
            else
            {
                // Generate menu dynamically, according to the document's needs
                pxDocumentTemplate* t = pxGetProjectManager().FindTemplateByInfo(doc->GetClassInfo());
                
                wxMenu* menu ;
                if (t)
                    menu = t->CreateMenu(doc);
                else
                    menu = doc->CreateMenu();
                
                // Delete the old menu, and remember the old menu for
                // future deletion.
                if (m_treeMenu)
                    delete m_treeMenu;
                m_treeMenu = menu;
                
                if (menu)
                    PopupMenu(menu, mousePos);
            }

            pxGetProjectManager().SetContextDocument(NULL);

#if !defined(__WXMSW__) && !pxUSE_CONTEXT_MENU_SELECT_DOCUMENT
            if (id != -1 && project && pxGetProjectManager().GetProjects().Member(project) && project->FindDocumentForId(id))
                SetItemDropHighlight(item, false);
#endif
        }
    }
}

void pxTreeCtrl::OnEndDrag(wxTreeEvent& event)
{
    wxPoint pt = event.GetPoint();

    if (m_dragMode == pxTREE_DRAG_DRAGGING)
    {
        m_dragMode = pxTREE_DRAG_NONE;

        if (m_isCaptured && (GetCapture() == this))
        {
            ReleaseMouse();
            m_isCaptured = false;
        }

        pxNavigatorItemTree* targetItem = FindDropItem(pt);

        if (!targetItem)
        {
            m_draggedItem = NULL;
            return;
        }

        pxDocument* targetDoc = targetItem->GetDocument();
        pxDocument* draggedDoc = m_draggedItem->GetDocument();

        // Restrict to dragging within the same project, or we get into problems with
        // dealing with underlying data within the files.
        if (!targetDoc || !draggedDoc || (targetDoc->GetProject() != draggedDoc->GetProject()))
        {
            m_draggedItem = NULL;
            return;
        }

        // Can't drag regular document to custom item
        if ((targetDoc && targetItem->GetCustomData()) && (draggedDoc && !m_draggedItem->GetCustomData()))
        {
            m_draggedItem = NULL;
            return;
        }
        else if (targetDoc && draggedDoc && (targetItem->GetCustomData() || m_draggedItem->GetCustomData()))
        {
            targetDoc->OnEndCustomItemDrag(m_draggedItem, targetItem);
            m_draggedItem = NULL;
        }
        else if (targetDoc && draggedDoc)
        {
            bool pasteAsChild = false;
            
            bool canPasteAsChild = draggedDoc->CanPaste(targetDoc, NULL);
            bool canPasteAsSibling = draggedDoc->CanPaste(targetDoc->GetParent(), targetDoc);
            
            // Holding down control vetoes pasting as a child.
            if (m_controlDown)
            {
                pasteAsChild = false;
                
                if (!canPasteAsSibling)
                    return;
            }
            // Holding down shift forces pasting as child
            else if (m_shiftDown)
            {
                if (canPasteAsChild)
                    pasteAsChild = true;
            }
            else
            {
                // Get a preference from the parent document
                if (canPasteAsChild && canPasteAsSibling && targetDoc->GetPastePreference(draggedDoc) != pxPASTE_DONT_CARE)
                {
                    pxPasteType pref = targetDoc->GetPastePreference(draggedDoc);
                    if (pref == pxPASTE_AS_CHILD)
                        pasteAsChild = true;
                    else
                        pasteAsChild = false;
                }
                // If it's a folder, more likely that we'll want
                // to drag into it.
                else if (targetDoc->IsFolder() && canPasteAsChild)
                {
                    pasteAsChild = true;
                }
                else if (canPasteAsChild)
                    pasteAsChild = true;
                else if (canPasteAsSibling)
                    pasteAsChild = false;
                else
                {
                    // Can do nothing
                    m_draggedItem = NULL;
                    return;
                }
            }
            
            pxDocument* pastedDoc = NULL;
            pxDocument* parentDoc = NULL;
            pxDocument* siblingDoc = NULL;

            if (pasteAsChild)
            {
                parentDoc = targetDoc;
                siblingDoc = NULL;
            }
            else
            {
                parentDoc = targetDoc->GetParent();
                siblingDoc = targetDoc;
            }

            if (pxGetProjectManager().GetProjectStructureUndo() && draggedDoc->GetProject()->GetCommandProcessor() && !pxProjectCommand::SuppressingUndo())
            {
                draggedDoc->GetProject()->GetCommandProcessor()->Submit(new pxProjectCommand(_("Move Document"), new pxProjectCommandState(pxProjectCommandState::Move, draggedDoc->GetProject(), draggedDoc, parentDoc, siblingDoc)));
            }
            else
            {            
                // Inform the pasting code that we shouldn't be
                // messing with the pasted object too much (it's
                // only being moved, not duplicated)
                pxGetProjectManager().SetPasteInDrag(true);

                SetSuppressDisplay(true);

                pxGetProjectManager().CutNote(draggedDoc);
                pastedDoc = pxGetProjectManager().PasteNote(parentDoc, siblingDoc);

                SetSuppressDisplay(false);

                pxGetProjectManager().SetPasteInDrag(false);

                m_draggedItem = NULL;

                if (pastedDoc && pastedDoc->GetNavigatorItem())
                {
                    pxNavigatorItemTree* item = wxDynamicCast(pastedDoc->GetNavigatorItem(), pxNavigatorItemTree);
                    if (item && item->GetTreeItem().IsOk())
                        SelectItem(item->GetTreeItem());
                }
            }
        }
    }

    event.Skip();
}

void pxTreeCtrl::OnBeginDrag(wxTreeEvent& event)
{
    // TODO: ask document/item whether can be dragged
    event.Allow();

    m_draggedItem = NULL;

    pxTreeData* data = (pxTreeData*) GetItemData(event.GetItem());
    if (data && data->GetItem())
    {
        pxDocument* doc = data->GetDocument();
        if (doc->GetProject() && (doc->GetProject()->IsReadOnly() || doc->GetLocked()))
        {
            event.Veto();
            return;
        }

        if (!data->GetItem()->GetCustomData() && pxGetProjectManager().CanCutNote(doc))
        {
            m_draggedItem = data->GetItem();
            m_dragMode = pxTREE_DRAG_DRAGGING;
        }
        else if (data->GetItem()->GetCustomData())
        {
            m_draggedItem = data->GetItem();
            m_dragMode = pxTREE_DRAG_DRAGGING;
        }
        else
            event.Veto();
    }
}

// Return the document if the item under the cursor is valid for a drop
pxNavigatorItemTree* pxTreeCtrl::FindDropItem(const wxPoint& pt)
{
    // Find item at this point
    int flags = 0;
    wxTreeItemId item = HitTest(pt, flags);

    if ((flags & wxTREE_HITTEST_ONITEMBUTTON) ||
        (flags & wxTREE_HITTEST_ONITEMICON) ||
        (flags & wxTREE_HITTEST_ONITEMINDENT) ||
        (flags & wxTREE_HITTEST_ONITEMLABEL))
    {
        pxTreeData* data = (pxTreeData*) GetItemData(item);
        if (data)
        {
            pxDocument* doc = data->GetDocument();
            if (data->GetItem() == m_draggedItem)
            {
                return NULL;
            }

            if (doc && ((doc->GetClassInfo() == CLASSINFO(pxRootDocument)) ||
                        (doc->GetProject() != m_draggedItem->GetDocument()->GetProject())))
            {
                return NULL;
            }

            return data->GetItem();
        }
    }
    return NULL;
}

void pxTreeCtrl::TileBitmap(wxBitmap& bitmap, wxDC& dc)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    wxSize sz = GetClientSize();

    int i, j;
    for (i = 0; i < sz.x; i += w)
    {
        for (j = 0; j < sz.y; j+= h)
            dc.DrawBitmap(bitmap, i, j);
    }
}

// Needed to prevent project tree growing with contents in wxWidgets 3.1.4+ on Mac
wxSize pxTreeCtrl::DoGetBestSize() const
{
    return wxSize(20, 20);
}

pxTreeData::~pxTreeData()
{
    if (m_navigatorItem)
    {
        if (m_document && (m_document->GetNavigatorItem() == m_navigatorItem))
            m_document->SetNavigatorItem(NULL);
        delete m_navigatorItem;
    }
}

pxTreeData::pxTreeData(pxDocument* doc, pxNavigatorItemTree* item)
{
    m_document = doc;
    m_navigatorItem = item;
}

/*
 * Drop notification
 */

bool pxDnDText::OnDropText(long x, long y, const wxChar *psz )
{
    wxString msg(_T("Dropped: "));
    msg += psz;
    wxMessageBox(msg);
    return true;
}

