/////////////////////////////////////////////////////////////////////////////
// Name:        pmtree.cpp
// Purpose:     Tree control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmtreectrl.cpp,v 1.8 2008/01/25 14:25:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/dnd.h"

#ifdef __WXMSW__
#include "wx/msw/private.h"
#endif

#include "guide/pmtreectrl.h"
#include "guide/pmproject.h"
#include "guide/pmroot.h"
#include "guide/pmfolder.h"
#include "guide/pmprojman.h"
#include "guide/pmdoctemplate.h"
#include "guide/pmframe.h"

IMPLEMENT_CLASS(pmTreeCtrl, wxTreeCtrl)

BEGIN_EVENT_TABLE(pmTreeCtrl, wxTreeCtrl)
    EVT_TREE_SEL_CHANGED(pmID_WINDOW_PROJECT_TOOLS, pmTreeCtrl::OnSelChanged)
    EVT_ERASE_BACKGROUND(pmTreeCtrl::OnEraseBackground)
    // EVT_RIGHT_DOWN(pmTreeCtrl::OnRightDown)
    EVT_LEFT_UP(pmTreeCtrl::OnLeftUp)
    EVT_MOTION(pmTreeCtrl::OnMouseMove)
    EVT_TREE_BEGIN_DRAG(pmID_WINDOW_PROJECT_TOOLS, pmTreeCtrl::OnBeginDrag)
    EVT_TREE_END_DRAG(pmID_WINDOW_PROJECT_TOOLS, pmTreeCtrl::OnEndDrag)
    EVT_TREE_KEY_DOWN(pmID_WINDOW_PROJECT_TOOLS, pmTreeCtrl::OnKeyDown)
    EVT_CONTEXT_MENU(pmTreeCtrl::OnContextMenu)
END_EVENT_TABLE()

class pmDnDText : public wxTextDropTarget
{
public:
  pmDnDText() { }

  virtual bool OnDropText(long x, long y, const wxChar *psz );

private:
};


// Define my frame constructor
pmTreeCtrl::pmTreeCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
    long style):
  wxTreeCtrl(parent, id, pos, size, style)
{
#ifndef __WXMSW__
    SetDropEffectAboveItem(true);
#endif

    m_dragMode = pmTREE_DRAG_NONE;
    m_isCaptured = FALSE;
    m_draggedNote = (pmDocument*) NULL;
    m_lastHighlighted = wxTreeItemId();
    m_dragImage = (wxDragImage*) NULL;
    m_treeMenu = (wxMenu*) NULL;
    m_currentProject = NULL;
    m_controlDown = FALSE;
    m_shiftDown = FALSE;
    m_suppressDisplay = FALSE;

    m_doubleEventChecking = false;
    m_doubleEventCounter = 0;
    m_doubleEventItem = wxTreeItemId();

    wxString projectsName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECTS);
    wxString documentsName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENTS);

    SetHelpText(wxString::Format(_("Manage your %s and %s here."), (const wxChar*) projectsName, (const wxChar*) documentsName));

    SetImageList(& pmGetProjectManager().GetImageList() /* , wxIMAGE_LIST_SMALL */);

//    SetDropTarget(new pmDnDText()); // Causes weird OLE errors (not enough storage)

#ifdef __WXMAC__
    SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif
}

pmTreeCtrl::~pmTreeCtrl()
{
    SetImageList(NULL /*, wxIMAGE_LIST_SMALL */);

    if (m_dragImage)
        delete m_dragImage;
    if (m_treeMenu)
        delete m_treeMenu;
}

void pmTreeCtrl::SetDoubleEventChecking(bool checking, const wxTreeItemId& id)
{
    m_doubleEventChecking = checking;
    m_doubleEventCounter = 0;
    m_doubleEventItem = id;
}

void pmTreeCtrl::OnSelChanged(wxTreeEvent& event)
{
    wxTreeItemId itemId = event.GetItem();
    if (!itemId.IsOk())
        return;

    if (GetSuppressDisplay())
        return;

    if (m_doubleEventChecking && itemId == m_doubleEventItem)
    {
        if (m_doubleEventCounter > 0)
            return;
        m_doubleEventCounter ++;
    }

    pmTreeData* data = (pmTreeData*) GetItemData(itemId);
    if (data)
    {
        pmDocument* doc = data->GetDocument();
        pmDocument* viewableDoc = doc->GetViewableDocument();
        pmProject* oldProject = GetCurrentProject();
        if (!viewableDoc)
            return;

        pmDocument* childDoc = NULL;
        if (doc != viewableDoc)
            childDoc = doc;

        wxTreeItemId oldId = event.GetOldItem();

        if (!viewableDoc->GetProject() || !viewableDoc->GetProject()->IsClosing())
        {
            if (!pmGetProjectManager().ShowDocument(viewableDoc, FALSE, childDoc))
            {
                bool oldSuppress = GetSuppressDisplay();
                SetSuppressDisplay(true);
                SelectItem(oldId);
                SetSuppressDisplay(oldSuppress);

                return;
            }
        }

        pmProject* newProject = pmGetProjectManager().GetSelectedProject();
        if (oldProject != newProject)
            pmGetProjectManager().OnSelProject(newProject);

        m_currentProject = newProject;

        // If the document views are in a tab to separate them
        // from other application functionality, show the tab.
        pmFrame* frame = wxDynamicCast(wxTheApp->GetTopWindow(), pmFrame);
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
    }
}

void pmTreeCtrl::OnEraseBackground(wxEraseEvent& event)
{
    if (0) // pmGetApp().GetProjectManager().GetHeaderBackground().Ok())
    {
        if (event.GetDC())
            TileBitmap(pmGetProjectManager().GetHeaderBackground(), * (event.GetDC()));
        else
        {
            wxClientDC dc(this);
            TileBitmap(pmGetProjectManager().GetHeaderBackground(), dc);
        }
    }
    else
        event.Skip();
}

void pmTreeCtrl::OnLeftUp(wxMouseEvent& event)
{
    m_controlDown = event.ControlDown();
    m_shiftDown = event.ShiftDown();
    event.Skip();
}

void pmTreeCtrl::OnKeyDown(wxTreeEvent& event)
{
    if (event.GetKeyCode() == WXK_DELETE) // || event.GetKeyCode() == WXK_NUMPAD_DELETE)
    {
        wxCommandEvent commandEvent(wxEVT_COMMAND_MENU_SELECTED, pmID_TREE_DELETE);
        commandEvent.SetEventObject(this);
        GetEventHandler()->ProcessEvent(commandEvent);
    }
    else
        event.Skip();
}

void pmTreeCtrl::OnMouseMove(wxMouseEvent& event)
{
    m_controlDown = event.ControlDown();
    m_shiftDown = event.ShiftDown();
    event.Skip();
}

// void pmTreeCtrl::OnRightDown(wxMouseEvent& event)

void pmTreeCtrl::OnContextMenu(wxContextMenuEvent& event)
{
    if (event.GetEventObject() != this)
    {
        event.Skip();
        return;
    }

    wxPoint mousePos = ScreenToClient(event.GetPosition());

    int flags = 0;
    wxTreeItemId item = HitTest(mousePos, flags);

    if ((flags & wxTREE_HITTEST_ONITEMBUTTON) ||
        (flags & wxTREE_HITTEST_ONITEMICON) ||
        (flags & wxTREE_HITTEST_ONITEMINDENT) ||
        (flags & wxTREE_HITTEST_ONITEMLABEL))
    {
        SelectItem(item);
        pmTreeData* data = (pmTreeData*) GetItemData(item);
        if (data)
        {
            pmDocument* doc = data->GetDocument();

            // Generate menu dynamically, according to the document's needs
            pmDocumentTemplate* t = pmGetProjectManager().FindTemplateByInfo(doc->GetClassInfo());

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
    }
}

void pmTreeCtrl::OnEndDrag(wxTreeEvent& event)
{
    wxPoint pt = event.GetPoint();

    if (m_dragMode == pmTREE_DRAG_DRAGGING)
    {
        m_dragMode = pmTREE_DRAG_NONE;

        if (m_isCaptured && (GetCapture() == this))
        {
            ReleaseMouse();
            m_isCaptured = FALSE;
        }

        pmDocument* doc = FindDropItem(pt);

        if (!doc)
        {
            m_draggedNote = (pmDocument*) NULL;
            return;
        }

        bool pasteAsChild = FALSE;

        bool canPasteAsChild = m_draggedNote->CanPaste(doc, NULL);
        bool canPasteAsSibling = m_draggedNote->CanPaste(doc->GetParent(), doc);

        // Holding down control vetoes pasting as a child.
        if (m_controlDown)
        {
            pasteAsChild = FALSE;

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
            if (canPasteAsChild && canPasteAsSibling && doc->GetPastePreference(m_draggedNote) != pmPASTE_DONT_CARE)
            {
                pmPasteType pref = doc->GetPastePreference(m_draggedNote);
                if (pref == pmPASTE_AS_CHILD)
                    pasteAsChild = true;
                else
                    pasteAsChild = false;
            }
            // If it's a folder, more likely that we'll want
            // to drag into it.
            else if (doc->IsFolder() && canPasteAsChild)
            {
                pasteAsChild = TRUE;
            }
            else if (canPasteAsChild)
                pasteAsChild = TRUE;
            else if (canPasteAsSibling)
                pasteAsChild = FALSE;
            else
            {
                // Can do nothing
                m_draggedNote = (pmDocument*) NULL;
                return;
            }
        }

        pmDocument* pastedDoc = NULL;

        // Inform the pasting code that we shouldn't be
        // messing with the pasted object too much (it's
        // only being moved, not duplicated)
        pmGetProjectManager().SetPasteInDrag(true);

        if (pasteAsChild)
        {
            // Insert as child
            pmGetProjectManager().CutNote(m_draggedNote);
            pastedDoc = pmGetProjectManager().PasteNote(doc, NULL);
        }
        else
        {
            // Insert in front
            pmGetProjectManager().CutNote(m_draggedNote);
            pastedDoc = pmGetProjectManager().PasteNote(doc->GetParent(), doc);
        }

        pmGetProjectManager().SetPasteInDrag(false);

        m_draggedNote = (pmDocument*) NULL;

        if (pastedDoc)
            SelectItem(pastedDoc->GetTreeItem());
    }

    event.Skip();
}

void pmTreeCtrl::OnBeginDrag(wxTreeEvent& event)
{
    event.Allow();
    pmTreeData* data = (pmTreeData*) GetItemData(event.GetItem());
    if (data)
    {
        pmDocument* doc = data->GetDocument();
        if (pmGetProjectManager().CanCutNote(doc))
        {
            m_draggedNote = doc;
            m_dragMode = pmTREE_DRAG_DRAGGING;
        }
        else
            event.Veto();
    }

}

// Return the document if the item under the cursor is valid for a drop
pmDocument* pmTreeCtrl::FindDropItem(const wxPoint& pt)
{
    // Find item at this point
    int flags = 0;
    wxTreeItemId item = HitTest(pt, flags);

    if ((flags & wxTREE_HITTEST_ONITEMBUTTON) ||
        (flags & wxTREE_HITTEST_ONITEMICON) ||
        (flags & wxTREE_HITTEST_ONITEMINDENT) ||
        (flags & wxTREE_HITTEST_ONITEMLABEL))
    {
        pmTreeData* data = (pmTreeData*) GetItemData(item);
        if (data)
        {
            pmDocument* doc = data->GetDocument();
            if (doc == m_draggedNote)
            {
                return (pmDocument*) NULL;
            }

            if ((doc->GetClassInfo() == CLASSINFO(pmRootDocument)) ||
                 (doc->GetProject() != m_draggedNote->GetProject()))
            {
                return (pmDocument*) NULL;
            }

            return doc;
        }
    }
    return (pmDocument*) NULL;
}

void pmTreeCtrl::TileBitmap(wxBitmap& bitmap, wxDC& dc)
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

pmTreeData::pmTreeData(pmDocument* doc)
{
    m_document = doc;
}

/*
 * Drop notification
 */

bool pmDnDText::OnDropText(long x, long y, const wxChar *psz )
{
    wxString msg(_T("Dropped: "));
    msg += psz;
    wxMessageBox(msg);
    return TRUE;
}

