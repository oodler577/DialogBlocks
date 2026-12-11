/////////////////////////////////////////////////////////////////////////////
// Name:        pxcontain.cpp
// Purpose:     Splitter window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxcontain.cpp,v 1.13 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/dcbuffer.h"
#include "uiutils/uiutils.h"

#include "pixie/pxdocview.h"
#include "pixie/pxcontain.h"
#include "pixie/pxframe.h"
#include "pixie/pxprojman.h"
//#include "pixie/bitmaps/smalldelete.xpm"
#include "pixie/pxmodule.h"

#include "uiutils/uitheme.h"

IMPLEMENT_CLASS(pxContainerAuiNotebook, wxAuiNotebook)

BEGIN_EVENT_TABLE(pxContainerAuiNotebook, wxAuiNotebook)
    EVT_CONTEXT_MENU(pxContainerAuiNotebook::OnContextMenu)
END_EVENT_TABLE()

bool pxContainerAuiNotebook::IsSplit()
{
    // return m_mgr.GetAllPanes().GetCount() > 1;
    size_t i;
    wxAuiTabCtrl *lastTabCtrl = NULL;
    for (i = 0; i < GetPageCount(); i++)
    {
        int src_idx = -1;
        wxAuiTabCtrl *thisTabCtrl = NULL;
        if (FindTab(GetPage(i), &thisTabCtrl, &src_idx))
        {
            if (lastTabCtrl && thisTabCtrl != lastTabCtrl)
                return true;

            lastTabCtrl = thisTabCtrl;
        }
    }
    return false;
}

int pxContainerAuiNotebook::CmpPageAge(pxContainerTabWindow** page1, pxContainerTabWindow** page2)
{
    if ((*page1)->GetCreationTime() > (*page2)->GetCreationTime())
        return 1;
    else if ((*page1)->GetCreationTime() < (*page2)->GetCreationTime())
        return -1;
    else
        return 0;
}

int pxContainerAuiNotebook::GetPageToRemove(int maxNumberTabs) const
{
    if (maxNumberTabs == -1)
        return -1;

    pxContainerTabWindowPtrArray pages;
    GetPages(pages);
    if ((int) pages.GetCount() < maxNumberTabs)
        return -1;
    else
    {
        SortPagesByAge(pages);
        size_t i;
        // First try saved documents
        for (i = 0; i < pages.GetCount(); i++)
        {
            pxContainerTabWindow* win = pages[i];
            if (win && win->GetContainerWindow() && !win->GetSticky() && win->GetContainerWindow()->GetView() && win->GetContainerWindow()->GetView()->GetDocument())
            {
                if (!win->GetContainerWindow()->GetView()->GetDocument()->IsModified())
                    return UIUtilities::FindNotebookPage((wxAuiNotebook*) this, win);
            }
        }

        // Failing that, save a document.
        for (i = 0; i < pages.GetCount(); i++)
        {
            pxContainerTabWindow* win = pages[i];
            if (win && win->GetContainerWindow() && !win->GetSticky() && win->GetContainerWindow()->GetView() && win->GetContainerWindow()->GetView()->GetDocument())
            {
                return UIUtilities::FindNotebookPage((wxAuiNotebook*) this, win);
            }
        }
    }
    return -1;
}

void pxContainerAuiNotebook::GetPages(pxContainerTabWindowPtrArray& pages) const
{
    size_t i;
    for (i = 0; i < GetPageCount(); i++)
    {
        pxContainerTabWindow* win = wxDynamicCast(GetPage(i), pxContainerTabWindow);
        if (win && win->GetContainerWindow() && win->GetContainerWindow()->GetView() && win->GetContainerWindow()->GetView()->CanCloseAutomatically())
        {
            pages.Add(win);
        }
    }
}

void pxContainerAuiNotebook::SortPagesByAge(pxContainerTabWindowPtrArray& pages) const
{
    pages.Sort(CmpPageAge);
}

void pxContainerAuiNotebook::OnContextMenu(wxContextMenuEvent& event)
{
    if (event.GetEventObject() != this)
    {
        event.Skip();
        return;
    }

    if (pxGetProjectManager().GetTabContextMenu())
    {
        wxPoint pos = wxDefaultPosition;
        if (event.GetPosition() != wxDefaultPosition)
        {
            pos = ScreenToClient(event.GetPosition());
        }

#ifdef __WXMAC__
        if (pos == wxDefaultPosition)
        {
            // On Mac, the menu won't be intelligently positioned,
            // so estimate a better one.
            pos = ScreenToClient(wxGetMousePosition());
        }        
        UIUtilities::EnsureMenuPositionValid(this, pos, pxGetProjectManager().GetTabContextMenu());
#endif

        PopupMenu(pxGetProjectManager().GetTabContextMenu(), pos);
    }
}

/*
* Container window
*/

IMPLEMENT_CLASS(pxContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pxContainerWindow, wxWindow)
    EVT_SIZE(pxContainerWindow::OnSize)
    //EVT_ERASE_BACKGROUND(pxContainerWindow::OnEraseBackground)
END_EVENT_TABLE()

pxContainerWindow::pxContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                                     long style):
wxWindow(parent, id, pos, size, style)
{
    m_view = (pxView*) NULL;
    m_sharedContainer = false;
}

pxContainerWindow::~pxContainerWindow()
{
    ClearViewCache();
}

void pxContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    wxRect clientRect(0, 0, sz.x, sz.y);
    if (GetView() && GetView()->GetWindow())
    {
        GetView()->GetWindow()->SetSize(clientRect.x, clientRect.y, clientRect.width, clientRect.height);
    }
}

/// Handles erase background events.
void pxContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
}

// Finds all the views associated with this container.
bool pxContainerWindow::FindAllViews(wxList& views)
{
    wxList::compatibility_iterator node = pxGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        if (view->GetContainerWindow() == this)
            views.Append(view);

        node = node->GetNext();
    }
    return true;
}


//// View-caching operations

// If a view of viewIn's type is already present,
// return the old view. The calling app must then delete
// viewIn and use the old view instead.
// If a view of this type is _not_ found, this function
// caches viewIn and then returns it (so return value == viewIn).
pxView* pxContainerWindow::FindCachedView(pxView* viewIn)
{
    wxObjectList::compatibility_iterator node = m_viewCache.GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        if (view->GetClassInfo() == viewIn->GetClassInfo())
            return view;
        node = node->GetNext();
    }
    m_viewCache.Append(viewIn);
    
    return viewIn;
}

// Clears deletes) all views from cache. Problem: what if the
// view has been destroyed elsewhere? Hopefully, this won't happen.
void pxContainerWindow::ClearViewCache()
{
    wxObjectList::compatibility_iterator node = m_viewCache.GetFirst();
    while (node)
    {
        pxView* view = (pxView*) node->GetData();
        if (!pxGetProjectManager().GetViews().Member(view))
            delete view;
        node = node->GetNext();
    }
    m_viewCache.Clear();
}

// Find the multi-document container for this container
pxMultiDocumentContainerWindow* pxContainerWindow::FindMultiDocContainer() const
{
    wxWindow* p = GetParent();
    while (p)
    {
        pxMultiDocumentContainerWindow* w = wxDynamicCast(p, pxMultiDocumentContainerWindow);
        if (w)
            return w;
        p = p->GetParent();
    }
    return NULL;
}


/// Find the frame the container is in
wxFrame* pxContainerWindow::FindFrame()
{
    return wxDynamicCast(wxGetTopLevelParent(this), wxFrame);
}

// Update tab label for this container
bool pxContainerWindow::UpdateContainerLabel()
{
#if pxUSE_AUI_TABS
    pxMultiDocumentContainerWindow* multiDocContainer = FindMultiDocContainer();
    if (multiDocContainer)
    {
        int idx = multiDocContainer->GetContainerWindowIndex(this);
        if (idx != -1)
        {
            pxView* view = GetView();
            if (view && view->GetDocument())
                multiDocContainer->GetNotebook()->SetPageText(idx, view->GetDocument()->GetName());
            else
            {
                multiDocContainer->GetNotebook()->SetPageText(idx, _("(untitled)"));
                multiDocContainer->GetNotebook()->SetPageBitmap(idx, wxBitmap());
            }
            return true;
        }
    }
    return false;
#else
    // TODO
    return false;
#endif
}

void pxContainerWindow::SetFocus()
{
    if (GetView())
        GetView()->SetFocus();
    else
        wxWindow::SetFocus();
}

/*
* Header window
*/

IMPLEMENT_CLASS(pxHeaderWindow, wxPanel)

BEGIN_EVENT_TABLE(pxHeaderWindow, wxPanel)
    EVT_PAINT(pxHeaderWindow::OnPaint)
    // TODO: only erase a small portion
    //EVT_ERASE_BACKGROUND(pxHeaderWindow::OnErase)
    EVT_LEFT_DOWN(pxHeaderWindow::OnLeftClick)
    EVT_LEFT_UP(pxHeaderWindow::OnLeftUp)
    EVT_MOTION(pxHeaderWindow::OnMouseMove)
    EVT_SIZE(pxHeaderWindow::OnSize)
#if 0
    EVT_MENU_RANGE(pxID_TAG_FIRST, pxID_TAG_LAST, pxHeaderWindow::OnTagMenuCommand)
    EVT_MENU(pxID_TAG_CLEAR, pxHeaderWindow::OnTagClear)
    EVT_MENU(pxID_TAG_EDIT, pxHeaderWindow::OnTagEdit)
#endif
    EVT_LISTBOX(wxID_ANY, pxHeaderWindow::OnClickTag)
END_EVENT_TABLE()

pxHeaderWindow::pxHeaderWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                               long style):
wxPanel(parent, id, pos, size, style)
{
    m_toolBar = NULL;
    m_tagStrip = NULL;
    m_toolBarSize = wxSize(-1, -1);

    int titleStyle = pxGetProjectManager().GetTitleStyle();
    if ((titleStyle & pxTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    {
        if (pxGetProjectManager().GetUITheme() && pxGetProjectManager().GetUITheme()->IsEnabled())
            pxGetProjectManager().GetUITheme()->SetPanelBackground(this);
        else
        {
            SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
            SetBackgroundStyle(wxBG_STYLE_CUSTOM);
        }
    }

    //    SetBackgroundColour(wxColour(140, 172, 179)); // blue-grey
    
    m_textCtrl = new pxTitleTextCtrl(this, pxID_TITLE_EDIT_WINDOW, wxEmptyString, wxPoint(0, 0), wxSize(400, -1), wxSUNKEN_BORDER|wxTE_PROCESS_ENTER);
    m_textCtrl->Show(false);

    // Work around a bug inw wxGTK1
#if !defined(__WXGTK__) || defined(__WXGTK20__)
    m_textCtrl->SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
#endif
    m_dragMode = pxHEADER_DRAG_NONE;

    m_tagStrip = new wxTagStrip(this, pxID_TAB_STRIP);
    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
        SetBackgroundColour(pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE));
    else
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));

    m_tagStrip->Show(false);

    SetHelpText(_("Click to edit this title."));
}

pxContainerWindow* pxHeaderWindow::GetContainerWindow()
{
    wxWindow* containerWin = GetParent();
    while (containerWin && !containerWin->IsKindOf(CLASSINFO(pxContainerWindow)))
        containerWin = containerWin->GetParent();
    
    if (containerWin && containerWin->IsKindOf(CLASSINFO(pxContainerWindow)))
        return (pxContainerWindow*) containerWin;
    else
        return NULL;
}

void pxHeaderWindow::OnLeftClick(wxMouseEvent& event)
{
#if pxUSE_GUIDELIB_DOCKING
    pxContainerWindow* container = GetContainerWindow();
    if (!container)
        return;
    
    m_dragMode = pxHEADER_DRAG_START;
    m_initialMousePos = event.GetPosition();
    m_lastMousePos = event.GetPosition();
    
    wxSize sz = GetParent()->GetSize();
    wxPoint pt = GetParent()->ClientToScreen(wxPoint(0, 0));
    
    if (!container->GetView()->GetDocked() && container->GetView()->GetUndockedFrame())
    {
        sz = container->GetView()->GetUndockedFrame()->GetSize();
        pt = container->GetView()->GetUndockedFrame()->GetPosition();
    }
    
    m_initialDragRect.x = pt.x;
    m_initialDragRect.y = pt.y;
    m_initialDragRect.width = sz.x;
    m_initialDragRect.height = sz.y;
    
    CaptureMouse();
#endif
}

void pxHeaderWindow::OnLeftUp(wxMouseEvent& event)
{
    pxContainerWindow* container = GetContainerWindow();
    if (!container)
        return;

#if pxUSE_GUIDELIB_DOCKING
    if (m_dragMode == pxHEADER_DRAG_NONE)
        return;

    int x = event.GetPosition().x;
    int y = event.GetPosition().y;
    int tolerance = 2;
    
    if (GetCapture() == this)
        ReleaseMouse();
    
    if (m_dragMode == pxHEADER_DRAG_DRAGGING)
    {
        // Draw new drag rect
        
        wxRect rect = m_initialDragRect;
        rect.x += (event.GetPosition().x - m_initialMousePos.x);
        rect.y += (event.GetPosition().y - m_initialMousePos.y);
        
        DrawDragRectangle(rect);
        
        wxScreenDC::EndDrawingOnTop();
        SetCursor(wxCursor(wxCURSOR_ARROW));
    }
    
    if (pxGetProjectManager().GetDockingAllowed() && container->GetView() && pxGetProjectManager().CanToggleDocking(container->GetView()) &&
        ((abs(x - m_initialMousePos.x) > tolerance) ||
         (abs(y - m_initialMousePos.y) > tolerance)))
    {
        m_dragMode = pxHEADER_DRAG_NONE;
        
        // Undock
        if (container->GetView()->GetDocked())
        {
            wxRect rect = m_initialDragRect;
            rect.x += (event.GetPosition().x - m_initialMousePos.x);
            rect.y += (event.GetPosition().y - m_initialMousePos.y);
            
            pxGetProjectManager().Undock(container->GetView()->GetDocument(), & rect);
            return;
        }
        else if (container->GetView()->GetUndockedFrame())
        {
            wxPoint screenPos = ClientToScreen(wxPoint(x, y));
            wxPoint initialScreenMousePos = ClientToScreen(m_initialMousePos);
            wxPoint framePos = container->GetView()->GetUndockedFrame()->GetPosition();
            container->GetView()->GetUndockedFrame()->Move(
                screenPos.x + (framePos.x - initialScreenMousePos.x),
                screenPos.y + (framePos.y - initialScreenMousePos.y));
            
            // Check if we should dock now
            pxFrame* mainFrame = (pxFrame*) wxTheApp->GetTopWindow();
            pxContainerWindow* mainContainerWindow = mainFrame->GetContainerWindow();

            wxASSERT ( mainContainerWindow != NULL );
            if (mainContainerWindow)
            {
                wxPoint cPos = mainContainerWindow->ClientToScreen(wxPoint(0, 0));
                wxSize cSize = mainContainerWindow->GetSize();
                
                wxRect rect(cPos, cSize);
                if (rect.Contains(screenPos))
                {
                    // Dock the frame
                    pxGetProjectManager().Dock(container->GetView()->GetDocument());
                }
            }
        }
    }
    else
#endif
    {
        m_dragMode = pxHEADER_DRAG_NONE;
        if (!container->GetView()->GetDocument()->GetProject()->IsReadOnly() &&
            !container->GetView()->GetDocument()->GetLocked() &&
            !(container->GetView()->GetDocument()->GetTitleMode() & pxTITLE_MODE_READONLY))
        {
            ShowEditCtrl();
        }
    }
}

void pxHeaderWindow::OnMouseMove(wxMouseEvent& event)
{
    if (!pxGetProjectManager().GetDockingAllowed())
        return;

    pxContainerWindow* container = GetContainerWindow();
    if (!container)
        return;

    if (!(container->GetView() && pxGetProjectManager().CanToggleDocking(container->GetView())))
        return;

#if pxUSE_GUIDELIB_DOCKING
    if (m_dragMode == pxHEADER_DRAG_START)
    {
        int tolerance = 2;

        if ((abs(event.GetX() - m_initialMousePos.x) > tolerance) ||
            (abs(event.GetY() - m_initialMousePos.y) > tolerance))
        {
            SetCursor(wxCursor(wxCURSOR_SIZING));
            m_dragMode = pxHEADER_DRAG_DRAGGING;
            wxScreenDC::StartDrawingOnTop();
            
            wxRect rect(m_initialDragRect);
            rect.x += (m_lastMousePos.x - m_initialMousePos.x);
            rect.y += (m_lastMousePos.y - m_initialMousePos.y);
            
            DrawDragRectangle(rect);
        }
    }
    
    if (m_dragMode == pxHEADER_DRAG_NONE || m_dragMode == pxHEADER_DRAG_START)
        return;
    
    // Erase last drag rect
    
    wxRect rect(m_initialDragRect);
    rect.x += (m_lastMousePos.x - m_initialMousePos.x);
    rect.y += (m_lastMousePos.y - m_initialMousePos.y);
    
    DrawDragRectangle(rect);
    
    // Draw new drag rect
    
    rect = m_initialDragRect;
    rect.x += (event.GetPosition().x - m_initialMousePos.x);
    rect.y += (event.GetPosition().y - m_initialMousePos.y);
    
    DrawDragRectangle(rect);
    
    m_lastMousePos = event.GetPosition();
#endif
}

void pxHeaderWindow::DrawDragRectangle(wxRect& rect)
{
    wxScreenDC dc;
    
    dc.SetLogicalFunction(wxINVERT);
    dc.SetPen(wxPen(wxColour(0, 0, 0), 2, wxPENSTYLE_LONG_DASH));
    dc.SetBrush(* wxTRANSPARENT_BRUSH);
    
    dc.DrawRectangle(rect);
}

/// Handles erase events.
void pxHeaderWindow::OnErase(wxEraseEvent& event)
{
}

void pxHeaderWindow::OnPaint(wxPaintEvent& event)
{
#ifdef __WXMAC__
    wxPaintDC dc(this);
#else
    wxBufferedPaintDC dc(this);
#endif

    int titleStyle = pxGetProjectManager().GetTitleStyle();
    
    wxSize sz = GetClientSize();

    if ((titleStyle & pxTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    {
        dc.SetBrush(wxBrush(GetBackgroundColour()));
        dc.SetPen(wxPen(GetBackgroundColour()));
        dc.DrawRectangle(wxRect(0, 0, sz.x, sz.y));
    }
    
    bool showToolBar = (GetToolBar() != NULL) && GetToolBar()->IsShown();
    if (showToolBar)
    {
        wxSize toolBarSize = GetToolBarSize();
        if (toolBarSize.x == -1)
            toolBarSize.x = GetToolBar()->GetSize().x;
        if (toolBarSize.y == -1)
            toolBarSize.y = GetToolBar()->GetSize().y;

        sz.x -= toolBarSize.x;
        sz.x -= 4;
    }

    wxRect shadowArea(2, 2, sz.x - 2, sz.y - 4);
    
    if ((titleStyle & pxTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    {
        wxColour colour;
        if (pxGetProjectManager().GetUITheme() && pxGetProjectManager().GetUITheme()->IsEnabled())
            colour = pxGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE);
        else
            colour = pxGetProjectManager().GetDocumentTitleColour();

        wxBrush brush(colour, wxBRUSHSTYLE_SOLID);
        dc.SetBrush(brush);
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.DrawRectangle(shadowArea);
    }
    
    // Draw panel
//    wxPen panelPen(wxColour(255, 222, 181), 1, wxSOLID);
    
//    dc.SetPen(panelPen);
//    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    
    int margin = 3;
    
    wxFont font = pxGetProjectManager().GetStandardFont(pxFONT_TITLE);
    if (titleStyle & pxTITLE_STYLE_BOLD)
        font.SetWeight(wxFONTWEIGHT_BOLD);
    
    dc.SetFont(font);
    dc.SetBackgroundMode(wxTRANSPARENT);
    
    wxString text(GetText());
    
    wxCoord w, h;
    dc.GetTextExtent(text, & w, & h);
    
    // int marginX = 5;
    
    int x, y;
    if (titleStyle & pxTITLE_STYLE_CENTRE)
    {
        x = wxMax(margin, (sz.x - w)/2);
        y = wxMax(margin, (sz.y - h)/2);
    }
    else
    {
        x = margin + 4;
        y = wxMax(margin, (sz.y - h)/2);
    }

    wxColour backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    wxColour foregroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    
    if (titleStyle & pxTITLE_STYLE_SHADOW)
    {
        dc.SetTextForeground(foregroundColour);        
        dc.DrawText(text, x+1, y+1);
        
        dc.SetTextForeground(backgroundColour);
        dc.DrawText(text, x, y);
    }
    else
    {
        dc.SetTextForeground(foregroundColour);
        dc.DrawText(text, x, y);
    }
    
    if (titleStyle & pxTITLE_STYLE_BORDERS)
    {
        // Draw a 3D sunken effect
        wxPen mediumShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW), 1, wxPENSTYLE_SOLID);
        wxPen darkShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW), 1, wxPENSTYLE_SOLID);
        wxPen shadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DLIGHT), 1, wxPENSTYLE_SOLID);
        wxPen lightShadowPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DHILIGHT), 1, wxPENSTYLE_SOLID);
        
        dc.SetPen(mediumShadowPen);
        dc.DrawLine(shadowArea.GetX(), shadowArea.GetY(),
            shadowArea.GetX(), shadowArea.GetBottom());
        dc.DrawLine(shadowArea.GetX(), shadowArea.GetY(),
            shadowArea.GetRight(), shadowArea.GetY());
        
        dc.SetPen(darkShadowPen);
        dc.DrawLine(shadowArea.GetX()+1, shadowArea.GetY()+1,
            shadowArea.GetX()+1, shadowArea.GetBottom()-1);
        dc.DrawLine(shadowArea.GetX()+1, shadowArea.GetY()+1,
            shadowArea.GetRight()-1, shadowArea.GetY()+1);
        
        dc.SetPen(lightShadowPen);
        dc.DrawLine(shadowArea.GetX(), shadowArea.GetBottom(),
            shadowArea.GetRight()+1, shadowArea.GetBottom());
        dc.DrawLine(shadowArea.GetRight(), shadowArea.GetY(),
            shadowArea.GetRight(), shadowArea.GetBottom()+1);
        
        dc.SetPen(shadowPen);
        dc.DrawLine(shadowArea.GetX()+1, shadowArea.GetBottom()-1,
            shadowArea.GetRight()-1, shadowArea.GetBottom()-1);
        dc.DrawLine(shadowArea.GetRight()-1, shadowArea.GetY()+1,
            shadowArea.GetRight()-1, shadowArea.GetBottom());
    }
}

/// Get rects
void pxHeaderWindow::GetRects(wxRect& editRect, wxRect& toolbarRect, wxRect& tagRect)
{
    wxSize editSize(0, 0);
    wxPoint editPos(0, 0);

    wxSize tagStripSize(0, 0);
    wxPoint tagStripPos(0, 0);

    wxSize toolBarSize(0, 0);
    wxPoint toolBarPos(0, 0);

    bool showToolBar = (GetToolBar() != NULL) && GetToolBar()->IsShown();
    bool showTagStrip = (GetTagStrip() != NULL) && GetTagStrip()->IsShown();
    
    wxSize sz = GetClientSize();
    editSize = sz;

    if (showToolBar)
    {
        toolBarSize = GetToolBarSize();
        if (toolBarSize.x == -1)
            toolBarSize.x = GetToolBar()->GetBestSize().x;
        if (toolBarSize.y == -1)
            toolBarSize.y = GetToolBar()->GetBestSize().y;

        editSize.x -= toolBarSize.x;
        editSize.x -= 4;

        toolBarPos = wxPoint(sz.x - toolBarSize.x, int(float((sz.y - toolBarSize.y))/2.0 + 0.5));
    }
    if (showTagStrip)
    {
        tagStripSize = GetTagStrip()->GetBestSize();
        tagStripPos = wxPoint(sz.x - toolBarSize.x - tagStripSize.x, (sz.y - tagStripSize.y)/2);

        editSize.x -= tagStripSize.x;
    }
    editRect = wxRect(editPos, editSize);
    toolbarRect = wxRect(toolBarPos, toolBarSize);
    tagRect = wxRect(tagStripPos, tagStripSize);
}

void pxHeaderWindow::SizeEditCtrl()
{
    if (!m_textCtrl->IsShown())
        return;

    wxClientDC dc(this);
    
    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    
    dc.SetFont(font);
    wxString text(GetText());
    if (text.IsEmpty())
        text = _T("X");
    
    wxCoord w, h;
    dc.GetTextExtent(text, & w, & h);

    wxSize clientSize = GetClientSize();
    
    h = long(h * 1.6);
    if (h > clientSize.y)
        h = clientSize.y;
    
    wxSize sz = GetClientSize();
    wxRect editRect, toolBarRect, tagStripRect;
    GetRects(editRect, toolBarRect, tagStripRect);

    int x, y;
    x = 0;
    y = wxMax(0, (sz.y - h)/2);
    
    m_textCtrl->SetSize(x, y, editRect.width, h);        
}

void pxHeaderWindow::OnSize(wxSizeEvent& event)
{
    ResizeWindow(true);
}

// Shows the tag strip
void pxHeaderWindow::ShowTagStrip(bool show)
{
    if (m_tagStrip)
    {
        m_tagStrip->Show(show);
        ResizeWindow(true);
    }
}

// Resize the window contents
void pxHeaderWindow::ResizeWindow(bool refresh)
{
    bool showToolBar = (GetToolBar() != NULL) && GetToolBar()->IsShown();
    bool showTagStrip = (GetTagStrip() != NULL) && GetTagStrip()->IsShown();

    wxRect editRect, toolBarRect, tagStripRect;
    GetRects(editRect, toolBarRect, tagStripRect);

    if (showToolBar)
        GetToolBar()->SetSize(toolBarRect);
    if (showTagStrip)
        GetTagStrip()->SetSize(tagStripRect);

    // Refresh();
    SizeEditCtrl();
}

void pxHeaderWindow::ShowEditCtrl()
{
    wxString text;
    pxViewContainerWindow* container = wxDynamicCast(GetParent(), pxViewContainerWindow);
    if (container && container->GetView() && container->GetView()->GetDocument())
        text = container->GetView()->GetDocument()->GetEffectiveName();
    else
        text = GetText();

    m_textCtrl->SetValue(text);
    m_textCtrl->Show(true);
    m_textCtrl->SetFocus();
    m_textCtrl->SetInsertionPointEnd();
    m_textCtrl->SetSelection(0, m_textCtrl->GetLastPosition());
    SizeEditCtrl();
#ifdef __WXMAC__
    // Possibly needed?
    m_textCtrl->Refresh();
#endif
}

void pxHeaderWindow::HideEditCtrl()
{
    if (!m_textCtrl->IsShown())
        return;
    
    pxViewContainerWindow* container = wxDynamicCast(GetParent(), pxViewContainerWindow);
    if (!container)
        return;
    
    m_textCtrl->Show(false);

    if (container->GetView() && container->GetView()->GetDocument())
        container->GetView()->GetDocument()->OnChangeTitle(m_textCtrl->GetValue());

#if 0
    if (container->GetView()->OnChangeTitle(m_textCtrl->GetValue()))
        SetText(m_textCtrl->GetValue());
#endif
    
    container->GetView()->SetFocus();
    
    Refresh();
}

void pxHeaderWindow::OnClickTag(wxCommandEvent& event)
{
    if (GetTagStrip() && event.GetEventObject() == GetTagStrip())
    {
        int idx = event.GetInt();
        if (GetTagStrip()->GetShowTagButton() && idx == (int) GetTagStrip()->GetTags().GetCount())
        {
            if (GetContainerWindow() && GetContainerWindow()->GetView() && !GetContainerWindow()->GetView()->GetDocument()->IsTagSupplierActive())
                return;

            // Show menu
            if (GetContainerWindow() && GetContainerWindow()->GetView() && GetContainerWindow()->GetView()->GetDocument())
            {
                GetContainerWindow()->GetView()->ShowTagMenu();
            }
        }
        else
        {
            if (idx < (int) GetTagStrip()->GetTags().GetCount())
            {
                wxString tag = GetTagStrip()->GetTags()[idx];
                // Maybe remove tag?
                wxString msg = wxString::Format(_("Remove tag %s?"), tag.c_str());
                int ans = pxGetProjectManager().MsgBox(msg, _("Tag"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
                if (ans == wxYES)
                {
                    if (GetContainerWindow() && GetContainerWindow()->GetView())
                        GetContainerWindow()->GetView()->OnRemoveTag(tag);
                }

            }
        }
    }
    else
        event.Skip();
}

// Reset tags and resize the whole header
void pxHeaderWindow::RefreshTags(const wxArrayString& tags, const wxTagColourArray& colours, bool refresh)
{
    if (GetTagStrip())
    {
        GetTagStrip()->SetTags(tags, colours);
        if (refresh)
            ResizeWindow();
    }
}

IMPLEMENT_CLASS(pxTitleTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxTitleTextCtrl, wxTextCtrl)
EVT_KILL_FOCUS(pxTitleTextCtrl::OnKillFocus)
EVT_TEXT_ENTER(pxID_TITLE_EDIT_WINDOW, pxTitleTextCtrl::OnEnterKey)
END_EVENT_TABLE()

// For when the focus leaves the edit control: hide the edit control.
void pxTitleTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    pxHeaderWindow* parent = (pxHeaderWindow*) GetParent();
    parent->HideEditCtrl();
    
    // Allow the edit control to process this event too
    event.Skip();
}

void pxTitleTextCtrl::OnEnterKey(wxCommandEvent& event)
{
    pxHeaderWindow* parent = (pxHeaderWindow*) GetParent();
    parent->HideEditCtrl();
}

/*
* Simple view container window - may or may not be used
* by a view.
*/

IMPLEMENT_CLASS(pxViewContainerWindow, wxPanel)

BEGIN_EVENT_TABLE(pxViewContainerWindow, wxPanel)
EVT_SIZE(pxViewContainerWindow::OnSize)
END_EVENT_TABLE()

pxViewContainerWindow::pxViewContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                                             long style):
wxPanel(parent, id, pos, size, style)
{
    m_headerWindow = (pxHeaderWindow*) NULL;
    m_view = (pxView*) NULL;
    m_containerClientWindow = NULL;

    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
        SetBackgroundColour(pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE));
}

pxViewContainerWindow::~pxViewContainerWindow()
{
    delete m_headerWindow;
}

void pxViewContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    wxRect clientRect(0, 0, sz.x, sz.y);
    
    if (GetView() && GetView()->GetToolbar() && GetView()->GetToolbar()->IsShown())
    {
        wxSize tbSz = GetView()->GetToolbar()->GetSize();
        GetView()->GetToolbar()->SetSize(clientRect.x, clientRect.y, sz.x, tbSz.y);
        
        clientRect.height -= tbSz.y;
        clientRect.y += tbSz.y;
    }
    
    if (m_headerWindow && m_headerWindow->IsShown())
    {
        // Calculate a suitable height for the header control, based on the
        // system font.
        wxClientDC dc(this);

        const float scaleFactor = float(1.8);
        
        wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        dc.SetFont(font);
        
        wxString text(m_headerWindow->GetText());
        
        wxCoord w, h;
        dc.GetTextExtent(text, & w, & h);
        
        int headerHeight = int(float(h) * scaleFactor);
        if (m_headerWindow->GetToolBar())
        {
            int toolbarHeight = m_headerWindow->GetToolBarSize().y;
            if (headerHeight < toolbarHeight)
                headerHeight = toolbarHeight;
        }
        int headerWidth = sz.x;
        
        m_headerWindow->SetSize(clientRect.x, clientRect.y, headerWidth, headerHeight);
        clientRect.height -= headerHeight;
        clientRect.y += headerHeight;
    }
    
    if (m_containerClientWindow && m_containerClientWindow->IsShown())
    {
        // Take remaining space
#if 1 // def __WXMAC__
        if (m_containerClientWindow->IsKindOf(CLASSINFO(wxTextCtrl)))
        {
            clientRect.x += 5;
            clientRect.y += 5;
            clientRect.width -= 10;
            clientRect.height -= 10;
        }
#endif
        m_containerClientWindow->SetSize(clientRect.x, clientRect.y, clientRect.width, clientRect.height);
    }
}

void pxViewContainerWindow::CreateHeader(int flags)
{
    if (!m_headerWindow)
    {
        m_headerWindow = new pxHeaderWindow(this, pxID_HEADER_WINDOW, wxDefaultPosition, wxSize(10, 10), wxBORDER_NONE|wxFULL_REPAINT_ON_RESIZE);

        if (m_headerWindow->GetTagStrip())
            m_headerWindow->GetTagStrip()->ShowTagButton((flags & pxHEADER_OPTION_SHOW_TAG_BUTTON) != 0);
    }
}

void pxViewContainerWindow::ShowHeader(const wxString& text)
{
    CreateHeader();

    if (!m_headerWindow->IsShown())
        m_headerWindow->Show(true);
    m_headerWindow->SetText(text);
    m_headerWindow->Refresh();
}

void pxViewContainerWindow::HideHeader()
{
    if (m_headerWindow)
        m_headerWindow->Show(false);
}

/*
* There is one pxMultiDocumentContainerWindow per frame, to
* manage the view containers.
*/

IMPLEMENT_CLASS(pxMultiDocumentContainerWindow, wxPanel)

BEGIN_EVENT_TABLE(pxMultiDocumentContainerWindow, wxPanel)

EVT_SIZE(pxMultiDocumentContainerWindow::OnSize)
#if pxUSE_AUI_TABS
    EVT_AUINOTEBOOK_PAGE_CLOSE(wxID_ANY, pxMultiDocumentContainerWindow::OnTabClose)
    EVT_AUINOTEBOOK_TAB_RIGHT_DOWN(wxID_ANY, pxMultiDocumentContainerWindow::OnTabRightClick)
    EVT_AUINOTEBOOK_PAGE_CHANGED(wxID_ANY, pxMultiDocumentContainerWindow::OnSelectionChanged)
#endif
END_EVENT_TABLE()

/// Constructor.
pxMultiDocumentContainerWindow::pxMultiDocumentContainerWindow(bool multipleDocuments, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style):
wxPanel(parent, id, pos, size, style)
{
#ifdef __WXMSW__
#ifdef __WXMSW__
    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
        SetBackgroundColour(pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE));
    else
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
#endif

#endif

#if !pxUSE_AUI_TABS
    m_currentContainerWindow = NULL;
#endif

    m_transientContainerWindow = NULL;
    m_multipleDocuments = multipleDocuments;

#if pxUSE_AUI_TABS
    m_notebook = new pxContainerAuiNotebook(this, wxID_ANY, wxPoint(0, 0), wxSize(100, 30),
        wxNO_BORDER|wxAUI_NB_TAB_SPLIT|wxAUI_NB_TAB_MOVE|wxAUI_NB_SCROLL_BUTTONS|
        wxAUI_NB_WINDOWLIST_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_BOTTOM
        |wxAUI_NB_TAB_EXTERNAL_MOVE
        );

    if (pxGetProjectManager().GetUITheme() && pxGetProjectManager().GetUITheme()->IsEnabled())
    {
        m_notebook->SetArtProvider(pxGetProjectManager().GetUITheme()->GetAuiTabArt());
    }

#ifdef __WXMAC__
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    m_notebook->SetFont(normalFont);
#endif

#else
    m_navigationBar = new pxDocumentNavigationBar(this, wxID_ANY,
        wxPoint(0, 0), wxSize(100, 30), wxNO_BORDER);
    if (!multipleDocuments)
        m_navigationBar->Show(false);
#endif

    wxRect rect = GetContainerArea();
        
    m_transientContainerWindow = new pxContainerWindow(this, -1,
            rect.GetPosition(), rect.GetSize(),
            wxCLIP_CHILDREN
            |wxNO_FULL_REPAINT_ON_RESIZE
            );
}

/// Destructor.
pxMultiDocumentContainerWindow::~pxMultiDocumentContainerWindow()
{
}

/// Returns the current container, or NULL.
pxContainerWindow* pxMultiDocumentContainerWindow::GetCurrentContainer() const
{
#if !pxUSE_AUI_TABS
    return m_currentContainerWindow;
#else
    if (m_transientContainerWindow->IsShown())
        return m_transientContainerWindow;
    else if (GetNotebook() && GetNotebook()->GetSelection() != -1)
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(GetNotebook()->GetSelection()), pxContainerTabWindow);
        if (tabWindow)
            return tabWindow->GetContainerWindow();
    }
    return NULL;
#endif
}

/// Returns the area available for child containers.
wxRect pxMultiDocumentContainerWindow::GetContainerArea() const
{
    wxRect rect = wxRect(wxPoint(0, 0), GetClientSize());
#if !pxUSE_AUI_TABS
    if (GetMultipleDocumentMode() && m_navigationBar && m_navigationBar->IsShown())
    {
        wxSize navSize = m_navigationBar->GetSize();
        // rect.y = navSize.y;
        rect.y = 0;
        rect.height -= navSize.y;
    }
#endif
    return rect;
}
    

/// Handles size events.
void pxMultiDocumentContainerWindow::OnSize(wxSizeEvent& event)
{
    ResizeContents();
}

/// Resizes the contents.
void pxMultiDocumentContainerWindow::ResizeContents()
{
#if !pxUSE_AUI_TABS
    if (m_currentContainerWindow)
    {
        wxSize sz = GetClientSize();
        wxRect rect = GetContainerArea();
        if (GetMultipleDocumentMode() && m_navigationBar && m_navigationBar->IsShown())
        {
            wxSize navSize = m_navigationBar->GetSize();
            // m_navigationBar->SetSize(0, 0, sz.x, navSize.y);

            m_navigationBar->SetSize(0, rect.height, sz.x, navSize.y);
        }
        m_currentContainerWindow->SetSize(rect);
    }
#else
    if (m_notebook && m_notebook->IsShown())
    {
        m_notebook->SetSize(GetClientSize());
    }
    else if (m_transientContainerWindow && m_transientContainerWindow->IsShown())
    {
        m_transientContainerWindow->SetSize(GetClientSize());

        // Have to do this, since setting the container's size may not trigger
        // a resize if it's the same as it was.
        if (m_transientContainerWindow->GetView() && m_transientContainerWindow->GetView()->GetWindow())
            m_transientContainerWindow->GetView()->GetWindow()->SetSize(m_transientContainerWindow->GetClientSize());
    }
#endif
}
    

/// Shows the given container.
bool pxMultiDocumentContainerWindow::ShowContainer(int nContainer, bool selectTab, bool forceSize)
{
    pxContainerWindow* container =
        nContainer == -1 ? m_transientContainerWindow : GetContainerWindow(nContainer);
    if (!container)
        return false;
    
    return ShowContainer(container, selectTab, forceSize);
}

/// Shows the given container.
bool pxMultiDocumentContainerWindow::ShowContainer(pxContainerWindow* container, bool selectTab, bool forceSize)
{
#if pxUSE_AUI_TABS
    if (container == m_transientContainerWindow)
    {
        if (!m_transientContainerWindow->IsShown())
            m_transientContainerWindow->Show(true);
        if (GetNotebook() && GetNotebook()->IsShown())
            GetNotebook()->Show(false);
        ResizeContents();
        //pxGetProjectManager().RefreshTitles();
        return true;
    }
    else if (GetMultipleDocumentMode() && GetNotebook() && selectTab)
    {
        int idx = GetContainerWindowIndex(container);

        // If last focus was the navigator, set the focus back to it.
        wxWindow* lastFocus = wxWindow::FindFocus();
        if (idx != -1 && (GetNotebook()->GetSelection() != idx))
            GetNotebook()->SetSelection(idx);

        if (lastFocus && lastFocus == pxGetProjectManager().GetNavigator()->GetNavigatorWindow())
            lastFocus->SetFocus();

        if (m_transientContainerWindow->IsShown())
            m_transientContainerWindow->Show(false);
        if (!container->IsShown())
            container->Show(true);

        if (!GetNotebook()->IsShown())
            GetNotebook()->Show(true);
    }

    ResizeContents();

#else
    if (!container)
        return false;
    
    pxContainerWindow* current = GetCurrentContainerWindow();
    if (current == container && !forceSize)
        return true;
    
    if (current && (current != container))
        m_currentContainerWindow->Show(false);

    wxRect rect = GetContainerArea();

    container->SetSize(rect.x, rect.y, rect.width, rect.height);
    container->Show(true);

    // Make sure the frame title is updated so it shows the currently active view.
    if (container->GetView())
    {
        if (pxGetProjectManager().GetAutoSetFrameTitle())
            container->FindFrame()->SetTitle(pxGetProjectManager().GetFrameTitle(container->GetView()->GetDocument()));
    }

    m_currentContainerWindow = container;

    if (GetMultipleDocumentMode() && GetNavigationBar() && selectTab &&
        (container != m_transientContainerWindow))
    {
        GetNavigationBar()->OnShowDocument(GetContainerWindowIndex(container));
    }

    ResizeContents();
#endif

    return true;
}

/// Closes the given container.
bool pxMultiDocumentContainerWindow::CloseContainer(int nContainer, bool destroyWindow)
{
    pxContainerWindow* container = GetContainerWindow(nContainer);

    if (container)
        return CloseContainer(container, destroyWindow);
    else
        return false;
}

bool pxMultiDocumentContainerWindow::CloseTabIfNecessary(int maxNumberTabs)
{
    int idx = GetNotebook()->GetPageToRemove(maxNumberTabs);
    if (idx != -1)
    {
        pxContainerTabWindow* win = wxDynamicCast(GetNotebook()->GetPage(idx), pxContainerTabWindow);
        if (win && win->GetContainerWindow())
        {
            pxView* view = win->GetContainerWindow()->GetView();
            if (view && !view->OnCloseContainer())
                return false;
            if (view && view->GetDocument() && view->GetDocument()->IsModified())
            {
                if (!view->GetDocument()->Save(pxSAVE_QUIET))
                    return false;
            }

            return pxGetProjectManager().UndisplayDocument(view->GetDocument(), this, pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
        }
    }
    return true;
}

/// Closes the given container.
/// Removes the tab unless it's the last one and we're not switching
/// to single-doc mode, in which case we just blank it.
bool pxMultiDocumentContainerWindow::CloseContainer(pxContainerWindow* container, bool destroyWindow)
{
#if pxUSE_AUI_TABS
    if (container == m_transientContainerWindow)
        return true;

    if (GetNotebook() && GetMultipleDocumentMode())
    {
        int i;
        for (i = 0; i < (int) GetNotebook()->GetPageCount(); i++)
        {
            pxContainerWindow* c = GetContainerWindow(i);
            if (c && (c == container))
            {
                if ((GetNotebook()->GetPageCount() == 1) || !destroyWindow)
                {
                    GetNotebook()->SetPageText(i, _("(untitled)"));
                    GetNotebook()->SetPageBitmap(i, wxBitmap());
                    return true;
                }
                else
                {
                    // Check there are no other views with this container
                    wxObjectList::compatibility_iterator node = pxView::GetViews().GetFirst();
                    while (node)
                    {
                        pxView* view = (pxView*) node->GetData();
                        if (view->GetContainerWindow() == c)
                        {
                            wxASSERT_MSG(false, wxT("Another view was pointing to a container being deleted."));
                            if (view->GetWindow())
                                view->DestroyWindows(c);

                            view->SetContainerWindow(NULL);
                        }

                        node = node->GetNext();
                    }

                    GetNotebook()->DeletePage(i);
                    int sel = GetNotebook()->GetSelection();
                    if (sel == -1)
                    {
                        sel = 0;
                        GetNotebook()->SetSelection(sel);
                    }
                    return true;
                }
            }
        }
    }
    return false;
#else
    int id = -1;
        
    if (container != m_transientContainerWindow)
    {
        wxASSERT( m_childContainers.Member(container) != NULL );
        
        id = GetContainerWindowIndex(container) ; 
        
        container->Show(false);
        m_childContainers.DeleteObject(container);
    }

    bool containerIsCurrent = (container == m_currentContainerWindow);
    
    if (containerIsCurrent)
        m_currentContainerWindow = NULL;

    if (container != m_transientContainerWindow)
    {
        container->Destroy();
      
        if (id != -1 && GetMultipleDocumentMode() && GetNavigationBar())
            GetNavigationBar()->OnCloseDocument(id);
    }

    if (containerIsCurrent)
    {
        if (GetContainerCount() > 0)
        {
            pxContainerWindow* newCurrent = GetContainerWindow((size_t) 0);
            ShowContainer(newCurrent);
            return newCurrent;
        }
        else
        {
            m_currentContainerWindow = NULL;
            return NULL;
        }
    }
    return m_currentContainerWindow;
#endif
}

/// Adds a container if necessary, returning the container.
pxContainerWindow* pxMultiDocumentContainerWindow::AllocateContainer(pxDocument* doc, bool multiDoc, pxContainerTabWindow** tabWin)
{
    if (tabWin)
        *tabWin = NULL;

    if (!multiDoc)
    {
        return m_transientContainerWindow;
    }

#if pxUSE_AUI_TABS
    wxWindow* lastFocus = wxWindow::FindFocus();

    if (!GetNotebook())
        return NULL;

    bool needsUniqueTab = true;
    if (doc)
        needsUniqueTab = doc->HasUniqueTab();

    // First see if we can find a shared container
    size_t i;
    if (!needsUniqueTab)
    {
        for (i = 0; i < GetNotebook()->GetPageCount(); i++)
        {
            pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(i), pxContainerTabWindow);
            if (tabWindow && tabWindow->GetContainerWindow())
            {
                // Reuse container if either it doesn't have a view, or if it's a shared container and we don't need a separate tab
                if (tabWindow->GetContainerWindow()->GetSharedContainer())
                {
                    return tabWindow->GetContainerWindow();
                }
            }
        }
    }

    // Next see if we can find an unused container
    for (i = 0; i < GetNotebook()->GetPageCount(); i++)
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(i), pxContainerTabWindow);
        if (tabWindow && tabWindow->GetContainerWindow())
        {
            // Reuse container if either it doesn't have a view, or if it's a shared container and we don't need a separate tab
            if (!tabWindow->GetContainerWindow()->GetView())
            {
                if (!needsUniqueTab)
                    tabWindow->GetContainerWindow()->SetSharedContainer(true);

                return tabWindow->GetContainerWindow();
            }
        }
    }

    CloseTabIfNecessary(pxGetProjectManager().GetMaxTabs());

    pxContainerTabWindow* tabWindow = new pxContainerTabWindow(GetNotebook(), wxID_ANY,
        wxPoint(-100, -100), wxSize(80, 80), wxBORDER_NONE);

    pxContainerWindow* newContainer = NULL;
    wxRect rect = GetContainerArea();
    
    newContainer = new pxContainerWindow(tabWindow, wxID_ANY,
        rect.GetPosition(), rect.GetSize(),
        wxNO_FULL_REPAINT_ON_RESIZE);
    tabWindow->SetContainerWindow(newContainer);
    newContainer->Show(false);

    tabWindow->SetSuppressFocus(true);
    
    if (tabWin)
    {
        * tabWin = tabWindow;
    }
    else
    {
        GetNotebook()->AddPage(tabWindow, _("(untitled)"), true);
        GetNotebook()->Update();
    }

    if (lastFocus && lastFocus == pxGetProjectManager().GetNavigator()->GetNavigatorWindow())
        lastFocus->SetFocus();

    tabWindow->SetSuppressFocus(false);

    if (!needsUniqueTab)
        newContainer->SetSharedContainer(true);

    return newContainer;
#else
    pxContainerWindow* newContainer = NULL;
    wxRect rect = GetContainerArea();
    
    newContainer = new pxContainerWindow(this, wxID_ANY,
        rect.GetPosition(), rect.GetSize(),
        wxCLIP_CHILDREN
        |wxNO_FULL_REPAINT_ON_RESIZE
        );
    m_childContainers.Append(newContainer);
    return newContainer;
#endif
}

/// Returns the container window at this position.
pxContainerWindow* pxMultiDocumentContainerWindow::GetContainerWindow(int i) const
{
#if pxUSE_AUI_TABS
    if (GetNotebook() && (i < (int) GetNotebook()->GetPageCount()))
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(i), pxContainerTabWindow);
        if (tabWindow)
            return tabWindow->GetContainerWindow();
    }
    return NULL;
#else
    wxASSERT ( i < GetContainerCount() );
    
    if (i >= GetContainerCount())
        return NULL;
    
    return (pxContainerWindow*) m_childContainers.Item(i)->GetData();
#endif
}

/// Returns the index of the container window.
int pxMultiDocumentContainerWindow::GetContainerWindowIndex(pxContainerWindow* container) const
{
    int i;
#if pxUSE_AUI_TABS
    if (GetMultipleDocumentMode() && GetNotebook())
    {
        for (i = 0; i < (int) GetNotebook()->GetPageCount(); i++)
        {
            wxWindow* page = GetNotebook()->GetPage(i);
            if (page == container || page == container->GetParent())
                return i;
        }
    }
#else
    for (i = 0; i < GetContainerCount(); i++)
    {
        pxContainerWindow* c = GetContainerWindow(i);
        if (c == container)
            return i;
    }
#endif
    return -1;
}

/// Sets the multidoc mode
void pxMultiDocumentContainerWindow::SetMultipleDocumentMode(bool multiDoc)
{
    if (m_multipleDocuments == multiDoc)
        return;

    // Save the current document, if there is one.
    pxContainerWindow* currentContainer = GetCurrentContainer();
    pxDocument* currentDoc = NULL;
    if (currentContainer)
    {
        pxView* view = currentContainer->GetView();
        if (view)
            currentDoc = view->GetDocument();
    }
    bool redisplayDocument = false;

#if pxUSE_AUI_TABS
    if (!multiDoc && m_multipleDocuments)
    {
        m_transientContainerWindow->SetSize(GetClientSize());

        // TODO
        // 0) Hide existing windows
        // 1) Move all views to transient container
        // 2) Show current doc
        wxList views;
        m_transientContainerWindow->FindAllViews(views);

        wxList::compatibility_iterator node = views.GetFirst();
        while (node)
        {
            pxView* view = (pxView*) node->GetData();
            if (view->GetWindow())
            {
                view->ShowWindows(false);
            }
            node = node->GetNext();
        }

        while (GetNotebook()->GetPageCount() > 0)
        {
            pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(0), pxContainerTabWindow);
            if (tabWindow && tabWindow->GetContainerWindow())
            {
                wxList views;
                tabWindow->GetContainerWindow()->FindAllViews(views);

                /*
                Currently, when we are in non-tabbed mode and we show a document,
                we deactivate the previous document in order not to have an arbitrary
                number of views in memory (the user may not be aware of how it's stacking
                up, compared with managing tabs).
                
                However, when we convert from tabs to single-doc mode and move the
                windows to the transient container, we don't deactivate all but one
                view because we reckon we have a reasonable number of tabs
                (because of the ease of tab management above) and we allow
                the multi-window-ness. This is OK, but we need to make sure
                that the current container view pointer is set to the one
                that's displayed - and that we don't reuse the same view
                without first undisplaying it for the current document.
                */

                wxList::compatibility_iterator node = views.GetFirst();
                while (node)
                {
                    pxView* view = (pxView*) node->GetData();
                    if (view->GetDocument() && /* !view->GetDocument()->IsTransient() && */ view->GetWindow())
                    {
                        if (!m_transientContainerWindow->GetViewCache().Find(view))
                            m_transientContainerWindow->GetViewCache().Append(view);

                        view->ShowWindows(false);
                        view->GetWindow()->Reparent(m_transientContainerWindow);
                        view->SetContainerWindow(m_transientContainerWindow);
                        view->ShowWindows(false);

                        if (view->GetWindow())
                            view->GetWindow()->SetSize(m_transientContainerWindow->GetClientSize());
                    }
                    else
                    {
                        // Should it get here?
                        view->SetContainerWindow(NULL);
                    }
                    node = node->GetNext();
                }
            }
            GetNotebook()->DeletePage(0);
        }
        GetNotebook()->Show(false);
        m_transientContainerWindow->Show(true);

        if (currentDoc)
            m_transientContainerWindow->SetView(currentDoc->GetView());

        redisplayDocument = true;
    }
    else if (multiDoc && !m_multipleDocuments)
    {
        // TODO:
        // 1) Move all non-transient in-use views to separate tabs
        // 2) Create at least one tab, if there was none
        // Finds all the views associated with this container.

        wxList views;
        m_transientContainerWindow->FindAllViews(views);
        m_transientContainerWindow->SetView(NULL);

        wxList::compatibility_iterator node = views.GetFirst();
        while (node)
        {
            pxView* view = (pxView*) node->GetData();
            if (view->GetDocument() && !view->GetDocument()->IsTransient() && view->GetWindow())
            {
                m_transientContainerWindow->GetViewCache().DeleteObject(view);

                // Create a new tab

                pxContainerTabWindow* tabWindow = new pxContainerTabWindow(GetNotebook(), wxID_ANY,
                    wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
                
                wxRect rect = GetContainerArea();                
                pxContainerWindow* newContainer = new pxContainerWindow(tabWindow, wxID_ANY,
                    rect.GetPosition(), rect.GetSize(),
                    wxNO_FULL_REPAINT_ON_RESIZE);
                tabWindow->SetContainerWindow(newContainer);
                GetNotebook()->AddPage(tabWindow, view->GetDocument()->GetName(), false);

                // Reparent the view window
                view->GetWindow()->Reparent(newContainer);
                view->SetContainerWindow(newContainer);
                view->ShowWindows(true);
            }
            else
            {
                // Transient?
                // bool isTransient = view->GetDocument()->IsTransient();
            }

            node = node->GetNext();
        }
        m_transientContainerWindow->Show(false);
        GetNotebook()->Show(true);
        redisplayDocument = true;
    }
#else

    if (!multiDoc && m_multipleDocuments)
    {
        wxList containers;
        int i;
        for (i = 0; i < GetContainerCount(); i++)
        {
            pxContainerWindow* c = GetContainerWindow(i);
            containers.Append(c);
        }
        wxObjectList::compatibility_iterator node = containers.GetFirst();
        while (node)
        {
            pxContainerWindow* c = (pxContainerWindow*) node->GetData();
            pxView* view = c->GetView();
            pxDocument* doc = view->GetDocument();

            pxGetProjectManager().UndisplayDocument(doc, this);

            node = node->GetNext();
        }

        wxASSERT( GetContainerCount() == 0 );

        if (GetNavigationBar())
            GetNavigationBar()->Show(false);

        redisplayDocument = true;
    }
    else if (multiDoc && !m_multipleDocuments)
    {
        if (currentDoc)
            pxGetProjectManager().UndisplayDocument(currentDoc, this);

        if (GetNavigationBar())
            GetNavigationBar()->Show(true);

        redisplayDocument = true;
    }
#endif

    m_multipleDocuments = multiDoc;

    ResizeContents();

    if (redisplayDocument && currentDoc)
        pxGetProjectManager().DisplayDocument(currentDoc, this, true);
}

#if pxUSE_AUI_TABS
void pxMultiDocumentContainerWindow::OnSelectionChanged(wxAuiNotebookEvent& event)
{
    if (GetNotebook() != event.GetEventObject())
    {
        event.Skip();
        return;
    }

    pxContainerWindow* container = GetContainerWindow(event.GetSelection());
    if (container)
    {
        pxView* view = container->GetView();
        if (view && view->GetDocument())
        {
            wxString name = view->GetDocument()->GetName();

            //wxLogInfo(wxT("pxMultiDocumentContainerWindow::OnSelectionChanged: %s"), name.c_str());

            pxGetProjectManager().GetNavigator()->SetSuppressDisplay(true);
            pxGetProjectManager().GetNavigator()->SelectDocument(view->GetDocument());
            pxGetProjectManager().GetNavigator()->SetSuppressDisplay(false);

            view->RefreshTitle();

            wxWindow* lastFocus = wxWindow::FindFocus();

            if (!lastFocus ||
                (lastFocus != pxGetProjectManager().GetNavigator()->GetNavigatorWindow() &&
                 !lastFocus->IsKindOf(CLASSINFO(wxAuiTabCtrl))))
                view->SetFocus();

            pxModuleList::Node *node;
            for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
            {
                node->GetData()->OnActivateView(view);
            }

            pxGetProjectManager().CheckActiveProjectChange(view->GetDocument()->GetProject());
        }
    }
}

void pxMultiDocumentContainerWindow::OnTabClose(wxAuiNotebookEvent& event)
{
    if (GetNotebook() != event.GetEventObject())
    {
        event.Skip();
        return;
    }

    // Either the tab will either have been destroyed implicitly, or the
    // close will have been vetoed, so don't carry on and destroy the tab.
    event.Veto();

    //if (GetNotebook()->GetPageCount() == 1)
    //    return;

    // We're assuming one tab only has one view. Otherwise,
    // we'd have to close all views first.
    pxContainerWindow* container = GetContainerWindow(event.GetSelection());
    if (container)
    {
        pxView* view = container->GetView();

        if (view && !view->OnCloseContainer())
            return;

        if (view && view->GetDocument())
        {
            pxGetProjectManager().UndisplayDocument(view->GetDocument(), this, pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
        }
        else
        {
            // Blank tab
            if (GetNotebook()->GetPageCount() > 1)
                CloseContainer(container);
        }
    }
}

void pxMultiDocumentContainerWindow::OnTabRightClick(wxAuiNotebookEvent& event)
{
    if (GetNotebook() != event.GetEventObject())
    {
        event.Skip();
        return;
    }

    if (pxGetProjectManager().GetTabContextMenu())
    {
        GetNotebook()->SetSelection(event.GetSelection());
        wxPoint pos = wxDefaultPosition;

        // On Mac, the menu won't be intelligently positioned,
        // so estimate a better one.
        UIUtilities::EnsureMenuPositionValid(GetNotebook(), pos, pxGetProjectManager().GetTabContextMenu());

        GetNotebook()->PopupMenu(pxGetProjectManager().GetTabContextMenu(), pos);
    }
}

#endif

/// Called when a document is closed.
void pxMultiDocumentContainerWindow::OnCloseDocument(pxContainerWindow* container, pxDocument* doc)
{
#if pxUSE_AUI_TABS
#endif
    //m_tabCtrl->DeleteItem(docId);
    //if (m_tabCtrl->GetItemCount() == 0)
    //    m_tabCtrl->Show(false);
}

/// Called when a new document is created.
void pxMultiDocumentContainerWindow::OnNewDocument(pxContainerWindow* container, pxDocument* doc)
{
#if pxUSE_AUI_TABS
    if (GetMultipleDocumentMode())
    {
    }
#endif
}

/// Called when the document title changes.
void pxMultiDocumentContainerWindow::OnChangeDocumentTitle(pxDocument* doc)
{
#if pxUSE_AUI_TABS
    if (doc && doc->GetView() && doc->GetView()->GetContainerWindow())
    {
        pxContainerWindow* container = doc->GetView()->GetContainerWindow();
        int idx = GetContainerWindowIndex(container);
        if (idx != -1)
        {
            GetNotebook()->SetPageText(idx, doc->GetName());

            // This should find a suitably-sized bitmap for the current DPI if available.
            if (pxGetProjectManager().GetDocumentIcons())
            {
                wxBitmap bitmap = pxGetProjectManager().FindBitmap(doc->GetIconName(), HiDPI::Scale(wxSize(16,16), GetNotebook()));
    #if 0
                int imageIdx = pxGetProjectManager().FindIconIndex(doc->GetIconName(), HiDPI::Scale(wxSize(16,16), GetNotebook()));
                if (imageIdx != -1)
                    bitmap = pxGetProjectManager().GetImageList(HiDPI::Scale(wxSize(16,16), GetNotebook()))->GetBitmap(imageIdx);
    #endif

                GetNotebook()->SetPageBitmap(idx, bitmap);
            }
        }
    }
#endif
}

/// Called when the document already exists, but is shown again
void pxMultiDocumentContainerWindow::OnShowDocument(pxDocument* doc)
{
#if pxUSE_AUI_TABS
    if (doc && doc->GetView() && doc->GetView()->GetContainerWindow())
    {
        pxContainerWindow* container = doc->GetView()->GetContainerWindow();
        int idx = GetContainerWindowIndex(container);
        if (idx != -1)
        {
            GetNotebook()->SetSelection(idx);
        }
    }
#endif
}

/// Close the selected tab
bool pxMultiDocumentContainerWindow::CloseTab()
{
    if (!GetMultipleDocumentMode())
        return false;
    
    pxContainerWindow* container = GetCurrentContainer();
    // We're assuming one tab only has one view. Otherwise,
    // we'd have to close all views first.
    if (container)
    {
        pxView* view = container->GetView();

        if (view && !view->OnCloseContainer())
            return false;

        if (view && view->GetDocument())
        {
            pxGetProjectManager().UndisplayDocument(view->GetDocument(), this, pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
        }
        else
        {
            // Blank tab
            if (GetNotebook()->GetPageCount() > 1)
                CloseContainer(container);
        }
    }
#if 0
        return pxGetProjectManager().UndisplayDocument(container->GetView()->GetDocument(),
            this, pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
#endif

    return false;
}

/// Create a new blank tab
bool pxMultiDocumentContainerWindow::CreateNewTab()
{
    if (!GetMultipleDocumentMode())
    {
        SetMultipleDocumentMode(true);
    }

    pxContainerTabWindow* tabWindow = new pxContainerTabWindow(GetNotebook(), wxID_ANY,
        wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);

    pxContainerWindow* newContainer = NULL;
    wxRect rect = GetContainerArea();
    
    newContainer = new pxContainerWindow(tabWindow, wxID_ANY,
        rect.GetPosition(), rect.GetSize(),
        wxNO_FULL_REPAINT_ON_RESIZE);
    tabWindow->SetContainerWindow(newContainer);
    newContainer->Show(false);
    GetNotebook()->AddPage(tabWindow, _("(untitled)"), true);

    return true;
}

/// Close all tabs except selection
bool pxMultiDocumentContainerWindow::CloseOtherTabs()
{
    if (!GetMultipleDocumentMode())
        return false;
    
    pxContainerWindow* container = GetCurrentContainer();
    if (container)
    {
        int sel = GetContainerWindowIndex(container);
        if (sel != -1)
        {
            wxList otherContainers;
            size_t count = GetNotebook()->GetPageCount();
            size_t i;
            for (i = 0; i < count; i++)
            {
                pxContainerWindow* c = GetContainerWindow(i);
                pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(i), pxContainerTabWindow);
                if (c != container && (tabWindow && !tabWindow->GetSticky()))
                {
                    otherContainers.Append(c);
                }
            }

            wxList::compatibility_iterator node = otherContainers.GetFirst();
            while (node)
            {
                pxContainerWindow* c = (pxContainerWindow*) node->GetData();
                pxView* view = c->GetView();
                if (view && view->GetDocument() && view->CanCloseAutomatically() && view->OnCloseContainer())
                {
                    int flags = pxUNDISPLAY_DEFAULTS|pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS;
                    flags = flags & ~pxUNDISPLAY_REUSE_VIEW;
                    if (!pxGetProjectManager().UndisplayDocument(c->GetView()->GetDocument(), this,
                            flags))
                        return false; // might have cancelled the operation
                }
                else if (!view)
                {
                    if (GetNotebook()->GetPageCount() > 1)
                        CloseContainer(c);
                }

#if 0
                if (c->GetView() && c->GetView()->GetDocument() && c->GetView()->CanCloseAutomatically())
                {
                    int flags = pxUNDISPLAY_DEFAULTS|pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS;
                    flags = flags & ~pxUNDISPLAY_REUSE_VIEW;
                    if (!pxGetProjectManager().UndisplayDocument(c->GetView()->GetDocument(), this,
                            flags))
                        return false; // might have cancelled the operation
                }
#endif

                node = node->GetNext();
            }
        }
    }

    return true;
}

/// Close the document without removing the tab
bool pxMultiDocumentContainerWindow::CloseDocumentOnly()
{
    if (!GetMultipleDocumentMode())
        return false;
    
    pxContainerWindow* container = GetCurrentContainer();
    if (container && container->GetView() && container->GetView()->GetDocument())
    {
        return pxGetProjectManager().UndisplayDocument(container->GetView()->GetDocument(),
            this, pxUNDISPLAY_HIDE_WINDOWS);
    }

    return false;
}

bool pxMultiDocumentContainerWindow::CanCloseTab()
{
    return (GetMultipleDocumentMode() && (GetNotebook()->GetSelection() != -1));
}

bool pxMultiDocumentContainerWindow::CanCreateNewTab()
{
    return true;
}

bool pxMultiDocumentContainerWindow::CanCloseOtherTabs()
{
    return (GetMultipleDocumentMode() && (GetNotebook()->GetSelection() != -1) && (GetNotebook()->GetPageCount() > 1));
}

bool pxMultiDocumentContainerWindow::CanCloseDocumentOnly()
{
    if (GetMultipleDocumentMode() && (GetNotebook()->GetSelection() != -1))
    {
        pxContainerWindow* container = GetCurrentContainer();
        if (container && container->GetView() && container->GetView()->GetDocument())
        {
            return true;
        }
    }

    return false;
}

// Toggle tab stickiness (whether it can be close automatically)
bool pxMultiDocumentContainerWindow::StickyTab()
{
#if !pxUSE_AUI_TABS
    return false;
#else
    if (GetMultipleDocumentMode() && (GetNotebook()->GetSelection() != -1))
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(GetNotebook()->GetSelection()), pxContainerTabWindow);
        if (tabWindow)
        {
            tabWindow->SetSticky(!tabWindow->GetSticky());
        }
    }
    return true;
#endif
}

bool pxMultiDocumentContainerWindow::IsStickyTab()
{
#if !pxUSE_AUI_TABS
    return false;
#else
    if (GetMultipleDocumentMode() && (GetNotebook()->GetSelection() != -1))
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(GetNotebook()->GetPage(GetNotebook()->GetSelection()), pxContainerTabWindow);
        if (tabWindow)
        {
            return tabWindow->GetSticky();
        }
    }
    return false;
#endif
}

/// Find the frame the container is in
wxFrame* pxMultiDocumentContainerWindow::FindFrame()
{
    return wxDynamicCast(wxGetTopLevelParent(this), wxFrame);
}

#if !pxUSE_AUI_TABS

/*
* Navigation window
*/

IMPLEMENT_CLASS(pxDocumentNavigationBar, wxWindow)

BEGIN_EVENT_TABLE(pxDocumentNavigationBar, wxWindow)
    EVT_LEFT_DOWN(pxDocumentNavigationBar::OnLeftClick)
    EVT_LEFT_UP(pxDocumentNavigationBar::OnLeftUp)
    EVT_MOTION(pxDocumentNavigationBar::OnMouseMove)
    EVT_SIZE(pxDocumentNavigationBar::OnSize)
    EVT_PMTABCTRL_SEL_CHANGED(-1, pxDocumentNavigationBar::OnTabSelected)
END_EVENT_TABLE()

pxDocumentNavigationBar::pxDocumentNavigationBar(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                               long style):
    wxWindow(parent, id, pos, size, style)
{
    m_tabCtrl = NULL;
    m_navigateLeftButton = NULL;
    m_navigateRightButton = NULL;
    m_closeButton = NULL;


    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    m_dragMode = pxHEADER_DRAG_NONE;
    SetHelpText(_("Document navigation bar"));

    // wxBitmap closeBitmap(smalldelete_xpm);

    m_tabCtrl = new PMTABCTRL(this, pxID_DOCNAV_DOCLIST, wxDefaultPosition, wxDefaultSize,
        wxNO_BORDER|wxTC_BOTTOM|wxCLIP_CHILDREN);
    
    m_tabCtrl->SetBackgroundColour(GetBackgroundColour());
    //m_tabCtrl->SetBackgroundColour(*wxWHITE);
    //wxColour bgCol(202, 234, 250);
    //m_tabCtrl->SetBackgroundColour(bgCol);

    wxSize tabSize = m_tabCtrl->GetSize();
    wxSize thisSize = GetClientSize();

    SetSize(0, 0, thisSize.x, tabSize.y);
}

pxMultiDocumentContainerWindow* pxDocumentNavigationBar::GetMultiDocumentContainerWindow()
{
    wxWindow* containerWin = this->GetParent();
    while (containerWin && !containerWin->IsKindOf(CLASSINFO(pxMultiDocumentContainerWindow)))
        containerWin = containerWin->GetParent();
    
    if (containerWin)
        return (pxMultiDocumentContainerWindow*) containerWin;
    else
        return NULL;
}

void pxDocumentNavigationBar::OnLeftClick(wxMouseEvent& event)
{
    pxMultiDocumentContainerWindow* multiDocContainer = GetMultiDocumentContainerWindow();
    if (!multiDocContainer)
        return;

    pxContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (!container)
        return;
    
    m_dragMode = pxHEADER_DRAG_START;
    m_initialMousePos = event.GetPosition();
    m_lastMousePos = event.GetPosition();
    
    wxSize sz = GetParent()->GetSize();
    wxPoint pt = GetParent()->ClientToScreen(wxPoint(0, 0));
    
    if (!container->GetView()->GetDocked() && container->GetView()->GetUndockedFrame())
    {
        sz = container->GetView()->GetUndockedFrame()->GetSize();
        pt = container->GetView()->GetUndockedFrame()->GetPosition();
    }
    
    m_initialDragRect.x = pt.x;
    m_initialDragRect.y = pt.y;
    m_initialDragRect.width = sz.x;
    m_initialDragRect.height = sz.y;
    
    CaptureMouse();
}

void pxDocumentNavigationBar::OnLeftUp(wxMouseEvent& event)
{
    pxMultiDocumentContainerWindow* multiDocContainer = GetMultiDocumentContainerWindow();
    if (!multiDocContainer)
        return;

    pxContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (!container)
        return;
    
    if (m_dragMode == pxHEADER_DRAG_NONE)
        return;
    
    int x = event.GetPosition().x;
    int y = event.GetPosition().y;
    int tolerance = 2;
    
    if (GetCapture() == this)
        ReleaseMouse();
    
    if (m_dragMode == pxHEADER_DRAG_DRAGGING)
    {
        // Draw new drag rect
        
        wxRect rect = m_initialDragRect;
        rect.x += (event.GetPosition().x - m_initialMousePos.x);
        rect.y += (event.GetPosition().y - m_initialMousePos.y);
        
        DrawDragRectangle(rect);
        
        wxScreenDC::EndDrawingOnTop();
        SetCursor(wxCursor(wxCURSOR_ARROW));
    }
    
    if ((abs(x - m_initialMousePos.x) > tolerance) ||
        (abs(y - m_initialMousePos.y) > tolerance))
    {
        m_dragMode = pxHEADER_DRAG_NONE;
        
        // Undock
        if (container->GetView()->GetDocked())
        {
            wxRect rect = m_initialDragRect;
            rect.x += (event.GetPosition().x - m_initialMousePos.x);
            rect.y += (event.GetPosition().y - m_initialMousePos.y);
            
            pxGetProjectManager().Undock(container->GetView()->GetDocument(), & rect);
            return;
        }
        else if (container->GetView()->GetUndockedFrame())
        {
            wxPoint screenPos = ClientToScreen(wxPoint(x, y));
            wxPoint initialScreenMousePos = ClientToScreen(m_initialMousePos);
            wxPoint framePos = container->GetView()->GetUndockedFrame()->GetPosition();
            container->GetView()->GetUndockedFrame()->Move(
                screenPos.x + (framePos.x - initialScreenMousePos.x),
                screenPos.y + (framePos.y - initialScreenMousePos.y));
            
            // Check if we should dock now
            pxFrame* mainFrame = (pxFrame*) wxTheApp->GetTopWindow();
            pxContainerWindow* mainContainerWindow = mainFrame->GetContainerWindow();
            
            wxPoint cPos = mainContainerWindow->ClientToScreen(wxPoint(0, 0));
            wxSize cSize = mainContainerWindow->GetSize();
            
            wxRect rect(cPos, cSize);
            if (rect.Contains(screenPos))
            {
                // Dock the frame
                pxGetProjectManager().Dock(container->GetView()->GetDocument());
            }
        }
    }
}

void pxDocumentNavigationBar::OnMouseMove(wxMouseEvent& event)
{
    if (m_dragMode == pxHEADER_DRAG_START)
    {
        SetCursor(wxCursor(wxCURSOR_SIZING));
        m_dragMode = pxHEADER_DRAG_DRAGGING;
        wxScreenDC::StartDrawingOnTop();
        
        wxRect rect(m_initialDragRect);
        rect.x += (m_lastMousePos.x - m_initialMousePos.x);
        rect.y += (m_lastMousePos.y - m_initialMousePos.y);
        
        DrawDragRectangle(rect);
    }
    
    if (m_dragMode == pxHEADER_DRAG_NONE)
        return;
    
    // Erase last drag rect
    
    wxRect rect(m_initialDragRect);
    rect.x += (m_lastMousePos.x - m_initialMousePos.x);
    rect.y += (m_lastMousePos.y - m_initialMousePos.y);
    
    DrawDragRectangle(rect);
    
    // Draw new drag rect
    
    rect = m_initialDragRect;
    rect.x += (event.GetPosition().x - m_initialMousePos.x);
    rect.y += (event.GetPosition().y - m_initialMousePos.y);
    
    DrawDragRectangle(rect);
    
    m_lastMousePos = event.GetPosition();
}

void pxDocumentNavigationBar::DrawDragRectangle(wxRect& rect)
{
    wxScreenDC dc;
    
    dc.SetLogicalFunction(wxINVERT);
    dc.SetPen(wxPen(wxColour(0, 0, 0), 2, wxPENSTYLE_LONG_DASH));
    dc.SetBrush(* wxTRANSPARENT_BRUSH);
    
    dc.DrawRectangle(rect);
}

void pxDocumentNavigationBar::OnTabSelected(pxTabCtrlEvent& event)
{
    static bool s_inTabSelected = false;

    if (s_inTabSelected)
        return;

    s_inTabSelected = true;

    int id = m_tabCtrl->GetSelection();

    pxContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(id);
    if (container)
    {
        GetMultiDocumentContainerWindow()->ShowContainer(container, false);

        if (container->GetView() && container->GetView()->GetDocument() && container->GetView()->GetDocument()->GetTreeItem().IsOk())
        {
            pxGetProjectManager().GetTreeCtrl()->SetSuppressDisplay(true);
            pxGetProjectManager().GetTreeCtrl()->SelectItem(container->GetView()->GetDocument()->GetTreeItem());
            pxGetProjectManager().GetTreeCtrl()->SetSuppressDisplay(false);
        }
    }

    s_inTabSelected = false;
}

void pxDocumentNavigationBar::OnSize(wxSizeEvent& event)
{
    // Refresh();
    SizeControls();
}

/// Sizes and positions the controls on this window.
void pxDocumentNavigationBar::SizeControls()
{
    wxSize sz = GetClientSize();

    if (m_tabCtrl)
    {
        wxSize tabCtrlSize = m_tabCtrl->GetSize();
        int margin = 0;

        m_tabCtrl->SetSize(margin-2, 0, sz.x + 4, tabCtrlSize.y);
    }
}

/// Called when a document is closed.
void pxDocumentNavigationBar::OnCloseDocument(int docId)
{
    m_tabCtrl->DeleteItem(docId);
    if (m_tabCtrl->GetItemCount() == 0)
        m_tabCtrl->Show(false);
}

/// Called when a new document is created.
void pxDocumentNavigationBar::OnNewDocument(int docId)
{
    /// Returns the container window at this position.
    pxContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(docId);
    pxView* view = container->GetView();
    pxDocument* doc = view->GetDocument();

    m_tabCtrl->InsertItem(docId, doc->GetName());
    m_tabCtrl->SetSelection(docId);
    m_tabCtrl->Show(true);
}

/// Called when the document title changes.
void pxDocumentNavigationBar::OnChangeDocumentTitle(int docId)
{
    pxContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(docId);
    pxView* view = container->GetView();
    pxDocument* doc = view->GetDocument();

    if (docId < m_tabCtrl->GetItemCount())
    {
        m_tabCtrl->SetItemText(docId, doc->GetName());
    }
}

/// Called when the document already exists, but is shown again
void pxDocumentNavigationBar::OnShowDocument(int docId)
{
    m_tabCtrl->SetSelection(docId);
}

IMPLEMENT_DYNAMIC_CLASS(pxDocumentTabCtrl, pxTabCtrl)

BEGIN_EVENT_TABLE(pxDocumentTabCtrl, pxTabCtrl)
    EVT_RIGHT_DOWN(pxDocumentTabCtrl::OnRightClick)
END_EVENT_TABLE()

void pxDocumentTabCtrl::Init()
{
    m_tabContextMenu = NULL;
}

void pxDocumentTabCtrl::OnRightClick(wxMouseEvent& event)
{
    int page = HitTest(event.GetPosition());
    if ( page != -1 )
    {
        ChangeItem(page);
        
        if (!m_tabContextMenu)
        {
            m_tabContextMenu = new wxMenu;
            m_tabContextMenu->Append(pxID_CLOSE_DOCUMENT, _("&Close Document"));
        }

        PopupMenu(m_tabContextMenu, event.GetPosition());
    }
}

// dtor
pxDocumentTabCtrl::~pxDocumentTabCtrl()
{
    delete m_tabContextMenu;
}
#endif

#if pxUSE_AUI_TABS

IMPLEMENT_CLASS(pxContainerTabWindow, wxWindow)

BEGIN_EVENT_TABLE(pxContainerTabWindow, wxWindow)
    EVT_SIZE(pxContainerTabWindow::OnSize)
END_EVENT_TABLE()

pxContainerTabWindow::pxContainerTabWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();

    Create(parent, id, pos, size, style);

    m_creationTime = wxGetLocalTimeMillis();
}

void pxContainerTabWindow::Init()
{
    m_containerWindow = NULL;
    m_suppressFocus = false;
    m_creationTime = 0;
    m_sticky = false;
}

/// Handles paint events.
void pxContainerTabWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
}

/// Handles size events.
void pxContainerTabWindow::OnSize(wxSizeEvent& event)
{
    if (m_containerWindow)
        m_containerWindow->SetSize(GetClientSize());
}

void pxContainerTabWindow::SetFocus()
{
    if (m_suppressFocus)
        return;

    if (m_containerWindow && m_containerWindow->IsEnabled())
        m_containerWindow->SetFocus();
    else
        wxWindow::SetFocus();
}

#endif
    // pxUSE_AUI_TABS
