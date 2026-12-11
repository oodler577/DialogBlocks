/////////////////////////////////////////////////////////////////////////////
// Name:        pmcontain.cpp
// Purpose:     Splitter window
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmcontain.cpp,v 1.13 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/dcbuffer.h"

#include "guide/pmcontain.h"
#include "guide/pmframe.h"
#include "guide/pmtreectrl.h"

#include "guide/bitmaps/smalldelete.xpm"

#include "uiutils/uitheme.h"

/*
* Container window
*/

IMPLEMENT_CLASS(pmContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pmContainerWindow, wxWindow)
    EVT_SIZE(pmContainerWindow::OnSize)
    EVT_ERASE_BACKGROUND(pmContainerWindow::OnEraseBackground)
END_EVENT_TABLE()

pmContainerWindow::pmContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                                     long style):
wxWindow(parent, id, pos, size, style)
{
    m_view = (pmView*) NULL;
}

pmContainerWindow::~pmContainerWindow()
{
    ClearViewCache();
}

void pmContainerWindow::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    wxRect clientRect(0, 0, sz.x, sz.y);
    if (GetView() && GetView()->GetWindow())
    {
        GetView()->GetWindow()->SetSize(clientRect.x, clientRect.y, clientRect.width, clientRect.height);
    }
}

/// Handles erase background events.
void pmContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
}

//// View-caching operations

// If a view of viewIn's type is already present,
// return the old view. The calling app must then delete
// viewIn and use the old view instead.
// If a view of this type is _not_ found, this function
// caches viewIn and then returns it (so return value == viewIn).
pmView* pmContainerWindow::FindCachedView(pmView* viewIn)
{
    wxObjectList::compatibility_iterator node = m_viewCache.GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        if (view->GetClassInfo() == viewIn->GetClassInfo())
            return view;
        node = node->GetNext();
    }
    m_viewCache.Append(viewIn);
    
    return viewIn;
}

// Clears deletes) all views from cache. Problem: what if the
// view has been destroyed elsewhere? Hopefully, this won't happen.
void pmContainerWindow::ClearViewCache()
{
    wxObjectList::compatibility_iterator node = m_viewCache.GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        if (!pmGetProjectManager().GetViews().Member(view))
            delete view;
        node = node->GetNext();
    }
    m_viewCache.Clear();
}

/// Find the frame the container is in
wxFrame* pmContainerWindow::FindFrame()
{
    wxWindow* parent = this;
    while (parent && !parent->IsKindOf(CLASSINFO(wxFrame)))
    {
        parent = parent->GetParent();
    }
    if (parent)
        return wxDynamicCast(parent, wxFrame);
    else
        return NULL;
}


/*
* Header window
*/

IMPLEMENT_CLASS(pmHeaderWindow, wxPanel)

BEGIN_EVENT_TABLE(pmHeaderWindow, wxPanel)
EVT_PAINT(pmHeaderWindow::OnPaint)
// TODO: only erase a small portion
//EVT_ERASE_BACKGROUND(pmHeaderWindow::OnErase)
EVT_LEFT_DOWN(pmHeaderWindow::OnLeftClick)
EVT_LEFT_UP(pmHeaderWindow::OnLeftUp)
EVT_MOTION(pmHeaderWindow::OnMouseMove)
EVT_SIZE(pmHeaderWindow::OnSize)
END_EVENT_TABLE()

pmHeaderWindow::pmHeaderWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                               long style):
wxPanel(parent, id, pos, size, style)
{
    int titleStyle = pmGetProjectManager().GetTitleStyle();
    if ((titleStyle & pmTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    { 
        if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
            pmGetProjectManager().GetUITheme()->SetPanelBackground(this);
        else
        {
            SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
            SetBackgroundStyle(wxBG_STYLE_CUSTOM);
        }
    }

    //    SetBackgroundColour(wxColour(140, 172, 179)); // blue-grey
    m_textCtrl = new pmTitleTextCtrl(this, pmID_TITLE_EDIT_WINDOW, wxEmptyString, wxPoint(0, 0), wxSize(0, 0), wxSUNKEN_BORDER|wxTE_PROCESS_ENTER);
    m_textCtrl->Show(FALSE);

    // Work around a bug inw wxGTK1
#if !defined(__WXGTK__) || defined(__WXGTK20__)
    m_textCtrl->SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
#endif
    m_dragMode = pmHEADER_DRAG_NONE;
    SetHelpText(_("Click to edit this title."));
}

pmContainerWindow* pmHeaderWindow::GetContainerWindow()
{
    wxWindow* containerWin = GetParent();
    while (containerWin && !containerWin->IsKindOf(CLASSINFO(pmContainerWindow)))
        containerWin = containerWin->GetParent();
    
    if (containerWin && containerWin->IsKindOf(CLASSINFO(pmContainerWindow)))
        return (pmContainerWindow*) containerWin;
    else
        return NULL;
}

void pmHeaderWindow::OnLeftClick(wxMouseEvent& event)
{
#if pmUSE_GUIDELIB_DOCKING
    pmContainerWindow* container = GetContainerWindow();
    if (!container || !container->GetView())
        return;
    
    m_dragMode = pmHEADER_DRAG_START;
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

void pmHeaderWindow::OnLeftUp(wxMouseEvent& event)
{
    pmContainerWindow* container = GetContainerWindow();
    if (!container || !container->GetView())
        return;

#if pmUSE_GUIDELIB_DOCKING
    if (m_dragMode == pmHEADER_DRAG_NONE)
        return;

    int x = event.GetPosition().x;
    int y = event.GetPosition().y;
    int tolerance = 2;
    
    if (GetCapture() == this)
        ReleaseMouse();
    
    if (m_dragMode == pmHEADER_DRAG_DRAGGING)
    {
        // Draw new drag rect
        
        wxRect rect = m_initialDragRect;
        rect.x += (event.GetPosition().x - m_initialMousePos.x);
        rect.y += (event.GetPosition().y - m_initialMousePos.y);
        
        DrawDragRectangle(rect);
        
        wxScreenDC::EndDrawingOnTop();
        SetCursor(wxCursor(wxCURSOR_ARROW));
    }
    
    if (pmGetProjectManager().GetDockingAllowed() && container->GetView() && pmGetProjectManager().CanToggleDocking(container->GetView()) &&
        ((abs(x - m_initialMousePos.x) > tolerance) ||
         (abs(y - m_initialMousePos.y) > tolerance)))
    {
        m_dragMode = pmHEADER_DRAG_NONE;
        
        // Undock
        if (container->GetView()->GetDocked())
        {
            wxRect rect = m_initialDragRect;
            rect.x += (event.GetPosition().x - m_initialMousePos.x);
            rect.y += (event.GetPosition().y - m_initialMousePos.y);
            
            pmGetProjectManager().Undock(container->GetView()->GetDocument(), & rect);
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
            pmFrame* mainFrame = (pmFrame*) wxTheApp->GetTopWindow();
            pmContainerWindow* mainContainerWindow = mainFrame->GetContainerWindow();

            wxASSERT ( mainContainerWindow != NULL );
            if (mainContainerWindow)
            {
                wxPoint cPos = mainContainerWindow->ClientToScreen(wxPoint(0, 0));
                wxSize cSize = mainContainerWindow->GetSize();
                
                wxRect rect(cPos, cSize);
                if (rect.Contains(screenPos))
                {
                    // Dock the frame
                    pmGetProjectManager().Dock(container->GetView()->GetDocument());
                }
            }
        }
    }
    else
#endif
    {
        m_dragMode = pmHEADER_DRAG_NONE;
        if (!container->GetView()->GetDocument()->GetLocked() && !(container->GetView()->GetDocument()->GetTitleMode() & pmTITLE_MODE_READONLY))
            ShowEditCtrl();
    }
}

void pmHeaderWindow::OnMouseMove(wxMouseEvent& event)
{
    if (!pmGetProjectManager().GetDockingAllowed())
        return;

    pmContainerWindow* container = GetContainerWindow();
    if (!container || !container->GetView())
        return;

    if (!(container->GetView() && pmGetProjectManager().CanToggleDocking(container->GetView())))
        return;

#if pmUSE_GUIDELIB_DOCKING
    if (m_dragMode == pmHEADER_DRAG_START)
    {
        int tolerance = 2;

        if ((abs(event.GetX() - m_initialMousePos.x) > tolerance) ||
            (abs(event.GetY() - m_initialMousePos.y) > tolerance))
        {
            SetCursor(wxCursor(wxCURSOR_SIZING));
            m_dragMode = pmHEADER_DRAG_DRAGGING;
            wxScreenDC::StartDrawingOnTop();
            
            wxRect rect(m_initialDragRect);
            rect.x += (m_lastMousePos.x - m_initialMousePos.x);
            rect.y += (m_lastMousePos.y - m_initialMousePos.y);
            
            DrawDragRectangle(rect);
        }
    }
    
    if (m_dragMode == pmHEADER_DRAG_NONE || m_dragMode == pmHEADER_DRAG_START)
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

void pmHeaderWindow::DrawDragRectangle(wxRect& rect)
{
    wxScreenDC dc;
    
    dc.SetLogicalFunction(wxINVERT);
    dc.SetPen(wxPen(wxColour(0, 0, 0), 2, wxPENSTYLE_LONG_DASH));
    dc.SetBrush(* wxTRANSPARENT_BRUSH);
    
    dc.DrawRectangle(rect);
}

/// Handles erase events.
void pmHeaderWindow::OnErase(wxEraseEvent& event)
{
}

void pmHeaderWindow::OnPaint(wxPaintEvent& event)
{
#ifdef __WXMAC__
    wxPaintDC dc(this);
#else
    wxBufferedPaintDC dc(this);
#endif

    int titleStyle = pmGetProjectManager().GetTitleStyle();
    
    wxSize sz = GetClientSize();
    if ((titleStyle & pmTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    {
        dc.SetBrush(wxBrush(GetBackgroundColour()));
        dc.SetPen(wxPen(GetBackgroundColour()));
        dc.DrawRectangle(wxRect(0, 0, sz.x, sz.y));
    }
    
    wxRect shadowArea(2, 2, sz.x - 2, sz.y - 4);
    
    if ((titleStyle & pmTITLE_STYLE_NO_BACKGROUND_COLOUR) == 0)
    {
        wxColour colour;
        if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
            colour = pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE);
        else
            colour = pmGetProjectManager().GetDocumentTitleColour();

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
    
    wxFont font = pmGetProjectManager().GetStandardFont(pmFONT_TITLE);
    if (titleStyle & pmTITLE_STYLE_BOLD)
        font.SetWeight(wxFONTWEIGHT_BOLD);
    
    dc.SetFont(font);
    dc.SetBackgroundMode(wxTRANSPARENT);
    
    wxString text(GetText());
    
    wxCoord w, h;
    dc.GetTextExtent(text, & w, & h);
    
    // int marginX = 5;
    
    int x, y;
    if (titleStyle & pmTITLE_STYLE_CENTRE)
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
    
    if (titleStyle & pmTITLE_STYLE_SHADOW)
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
    
    if (titleStyle & pmTITLE_STYLE_BORDERS)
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

void pmHeaderWindow::SizeEditCtrl()
{
    if (m_textCtrl->IsShown())
    {
        wxClientDC dc(this);
        
        wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        
        dc.SetFont(font);
        wxString text(GetText());
        if (text.IsEmpty())
            text = _T("X");
        
        wxCoord w, h;
        dc.GetTextExtent(text, & w, & h);
        
        h = long(h * 1.8);
        
        wxSize sz = GetClientSize();
        
        int marginX = 0;
        
        int x, y;
        x = marginX;
        y = wxMax(0, (sz.y - h)/2);
        
        m_textCtrl->SetSize(x, y, sz.x - marginX, h);
        
    }
}

void pmHeaderWindow::OnSize(wxSizeEvent& event)
{
    // Refresh();
    SizeEditCtrl();
}

void pmHeaderWindow::ShowEditCtrl()
{
    m_textCtrl->SetValue(GetText());
    m_textCtrl->Show(TRUE);
    m_textCtrl->SetFocus();
    m_textCtrl->SetInsertionPointEnd();
    m_textCtrl->SetSelection(0, m_textCtrl->GetLastPosition());
    SizeEditCtrl();
#ifdef __WXMAC__
    // Possibly needed?
    m_textCtrl->Refresh();
#endif
}

void pmHeaderWindow::HideEditCtrl()
{
    if (!m_textCtrl->IsShown())
        return;
    
    pmViewContainerWindow* container = (pmViewContainerWindow*) GetParent();
    if (!container)
        return;
    
    m_textCtrl->Show(FALSE);
    
    if (container->GetView()->OnChangeTitle(m_textCtrl->GetValue()))
        SetText(m_textCtrl->GetValue());
    
    container->GetView()->SetFocus();
    
    Refresh();
}

IMPLEMENT_CLASS(pmTitleTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmTitleTextCtrl, wxTextCtrl)
EVT_KILL_FOCUS(pmTitleTextCtrl::OnKillFocus)
EVT_TEXT_ENTER(pmID_TITLE_EDIT_WINDOW, pmTitleTextCtrl::OnEnterKey)
END_EVENT_TABLE()

// For when the focus leaves the edit control: hide the edit control.
void pmTitleTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    pmHeaderWindow* parent = (pmHeaderWindow*) GetParent();
    parent->HideEditCtrl();
    
    // Allow the edit control to process this event too
    event.Skip();
}

void pmTitleTextCtrl::OnEnterKey(wxCommandEvent& event)
{
    pmHeaderWindow* parent = (pmHeaderWindow*) GetParent();
    parent->HideEditCtrl();
}

/*
* Simple view container window - may or may not be used
* by a view.
*/

IMPLEMENT_CLASS(pmViewContainerWindow, wxPanel)

BEGIN_EVENT_TABLE(pmViewContainerWindow, wxPanel)
EVT_SIZE(pmViewContainerWindow::OnSize)
END_EVENT_TABLE()

pmViewContainerWindow::pmViewContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                                             long style):
wxPanel(parent, id, pos, size, style)
{
    m_headerWindow = (pmHeaderWindow*) NULL;
    m_view = (pmView*) NULL;
    m_containerClientWindow = NULL;

    pmApplyThemeColours(this);
}

pmViewContainerWindow::~pmViewContainerWindow()
{
    delete m_headerWindow;
}

void pmViewContainerWindow::OnSize(wxSizeEvent& event)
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
        
        wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        dc.SetFont(font);
        
        wxString text(m_headerWindow->GetText());
        
        wxCoord w, h;
        dc.GetTextExtent(text, & w, & h);
        
        int headerHeight = h * 2;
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

void pmViewContainerWindow::ShowHeader(const wxString& text)
{
    if (!m_headerWindow)
        m_headerWindow = new pmHeaderWindow(this, pmID_HEADER_WINDOW, wxDefaultPosition, wxSize(10, 10), wxBORDER_NONE|wxFULL_REPAINT_ON_RESIZE);
    if (!m_headerWindow->IsShown())
        m_headerWindow->Show(TRUE);
    m_headerWindow->SetText(text);
    m_headerWindow->Refresh();
}

void pmViewContainerWindow::HideHeader()
{
    if (m_headerWindow)
        m_headerWindow->Show(FALSE);
}

/*
* There is one pmMultiDocumentContainerWindow per frame, to
* manage the view containers.
*/

IMPLEMENT_CLASS(pmMultiDocumentContainerWindow, wxPanel)

BEGIN_EVENT_TABLE(pmMultiDocumentContainerWindow, wxPanel)
EVT_SIZE(pmMultiDocumentContainerWindow::OnSize)
END_EVENT_TABLE()

/// Constructor.
pmMultiDocumentContainerWindow::pmMultiDocumentContainerWindow(bool multipleDocuments, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style):
wxPanel(parent, id, pos, size, style)
{
#ifdef __WXMSW__
    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
        SetBackgroundColour(pmGetProjectManager().GetUITheme()->GetColour(wxSYS_COLOUR_3DFACE));
    else
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
#endif

    m_currentContainerWindow = NULL;
    m_transientContainerWindow = NULL;
    m_multipleDocuments = multipleDocuments;

    m_navigationBar = new pmDocumentNavigationBar(this, -1,
        wxPoint(0, 0), wxSize(100, 30), wxNO_BORDER);
    if (!multipleDocuments)
        m_navigationBar->Show(FALSE);

    wxRect rect = GetContainerArea();
        
    m_transientContainerWindow = new pmContainerWindow(this, -1,
            rect.GetPosition(), rect.GetSize(),
            wxCLIP_CHILDREN
            |wxNO_FULL_REPAINT_ON_RESIZE
            );
}

/// Destructor.
pmMultiDocumentContainerWindow::~pmMultiDocumentContainerWindow()
{
}

/// Returns the area available for child containers.
wxRect pmMultiDocumentContainerWindow::GetContainerArea() const
{
    wxRect rect = wxRect(wxPoint(0, 0), GetClientSize());
    if (GetMultipleDocumentMode() && m_navigationBar && m_navigationBar->IsShown())
    {
        wxSize navSize = m_navigationBar->GetSize();
        // rect.y = navSize.y;
        rect.y = 0;
        rect.height -= navSize.y;
    }
    return rect;
}
    

/// Handles size events.
void pmMultiDocumentContainerWindow::OnSize(wxSizeEvent& event)
{
    ResizeContents();
}

/// Resizes the contents.
void pmMultiDocumentContainerWindow::ResizeContents()
{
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
}
    

/// Shows the given container.
bool pmMultiDocumentContainerWindow::ShowContainer(int nContainer, bool selectTab, bool forceSize)
{
    pmContainerWindow* container =
        nContainer == -1 ? m_transientContainerWindow : GetContainerWindow(nContainer);
    if (!container)
        return FALSE;
    
    return ShowContainer(container, selectTab, forceSize);
}

/// Shows the given container.
bool pmMultiDocumentContainerWindow::ShowContainer(pmContainerWindow* container, bool selectTab, bool forceSize)
{
    if (!container)
        return FALSE;
    
    if (m_currentContainerWindow == container && !forceSize)
        return TRUE;
    
    if (m_currentContainerWindow && (m_currentContainerWindow != container))
        m_currentContainerWindow->Show(FALSE);

    wxRect rect = GetContainerArea();

    container->SetSize(rect.x, rect.y, rect.width, rect.height);
    container->Show(TRUE);

    // Make sure the frame title is updated so it shows the currently active view.
    if (container->GetView())
    {
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            container->FindFrame()->SetTitle(pmGetProjectManager().GetFrameTitle(container->GetView()->GetDocument()));
    }

    m_currentContainerWindow = container;
    if (GetMultipleDocumentMode() && GetNavigationBar() && selectTab &&
        (container != m_transientContainerWindow))
    {
        GetNavigationBar()->OnShowDocument(GetContainerWindowIndex(container));
    }
    ResizeContents();

    return TRUE;
}

/// Closes the given container.
pmContainerWindow* pmMultiDocumentContainerWindow::CloseContainer(int nContainer)
{
    pmContainerWindow* container = GetContainerWindow(nContainer);
    if (!container)
        return m_currentContainerWindow;
    
    return CloseContainer(container);
}

/// Closes the given container, returning the new current container window
/// if there is one.
pmContainerWindow* pmMultiDocumentContainerWindow::CloseContainer(pmContainerWindow* container)
{
    int id = -1;
        
    if (container != m_transientContainerWindow)
    {
        wxASSERT( m_childContainers.Member(container) != NULL );
        
        id = GetContainerWindowIndex(container) ; 
        
        container->Show(FALSE);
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
            pmContainerWindow* newCurrent = GetContainerWindow((size_t) 0);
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
}

/// Adds a container if necessary, showing and returning the container.
pmContainerWindow* pmMultiDocumentContainerWindow::NewContainer(bool multiDoc)
{
    if (!multiDoc)
    {
        ShowContainer(m_transientContainerWindow, FALSE);
        return m_transientContainerWindow;
    }

    pmContainerWindow* newContainer = NULL;
    wxRect rect = GetContainerArea();
    
    newContainer = new pmContainerWindow(this, -1,
        rect.GetPosition(), rect.GetSize(),
        wxCLIP_CHILDREN
        |wxNO_FULL_REPAINT_ON_RESIZE
        );
    m_childContainers.Append(newContainer);
    return newContainer;
}

/// Returns the container window at this position.
pmContainerWindow* pmMultiDocumentContainerWindow::GetContainerWindow(int i) const
{
    wxASSERT ( i < GetContainerCount() );
    
    if (i >= GetContainerCount())
        return NULL;
    
    return (pmContainerWindow*) m_childContainers.Item(i)->GetData();
}

/// Returns the index of the container window.
int pmMultiDocumentContainerWindow::GetContainerWindowIndex(pmContainerWindow* container) const
{
    int i;
    for (i = 0; i < GetContainerCount(); i++)
    {
        pmContainerWindow* c = GetContainerWindow(i);
        if (c == container)
            return i;
    }
    return -1;
}

/// Sets the multidoc mode
void pmMultiDocumentContainerWindow::SetMultipleDocumentMode(bool multiDoc)
{
    // Save the current document, if there is one.
    pmContainerWindow* currentContainer = GetCurrentContainer();
    pmDocument* currentDoc = NULL;
    if (currentContainer)
    {
        pmView* view = currentContainer->GetView();
        if (view)
            currentDoc = view->GetDocument();
    }
    bool redisplayDocument = FALSE;

    if (!multiDoc && m_multipleDocuments)
    {
        // We need to close the containers and hide the navigation bar
        // (or -- TODO -- change the navigation bar to provide Back, Forward
        // buttons).

        // Make a separate list of the containers since the
        // child list will be modified by closing them.

        // [CodeDragon] Note: This implementation causes an application crash; 
        // the crash can be reproduced when a document note in any 
        // project is currently active... This is due to the fact that UndisplayDocument()
        // can lead to the deletion of the document referenced in the currentDoc variable!
        // A temporary workaround would be to make sure currentDoc == NULL always.

        wxList containers;
        int i;
        for (i = 0; i < GetContainerCount(); i++)
        {
            pmContainerWindow* c = GetContainerWindow(i);
            containers.Append(c);
        }
        wxObjectList::compatibility_iterator node = containers.GetFirst();
        while (node)
        {
            pmContainerWindow* c = (pmContainerWindow*) node->GetData();
            pmView* view = c->GetView();
            pmDocument* doc = view->GetDocument();

            pmGetProjectManager().UndisplayDocument(doc, this);

            node = node->GetNext();
        }

        wxASSERT( GetContainerCount() == 0 );

        if (GetNavigationBar())
            GetNavigationBar()->Show(FALSE);

        redisplayDocument = TRUE;
    }
    else if (multiDoc && !m_multipleDocuments)
    {
        if (currentDoc)
            pmGetProjectManager().UndisplayDocument(currentDoc, this);

        if (GetNavigationBar())
            GetNavigationBar()->Show(TRUE);

        redisplayDocument = TRUE;
    }

    m_multipleDocuments = multiDoc;

    ResizeContents();

    if (redisplayDocument && currentDoc)
        pmGetProjectManager().DisplayDocument(currentDoc, this, TRUE);
}


/*
* Header window
*/

IMPLEMENT_CLASS(pmDocumentNavigationBar, wxWindow)

BEGIN_EVENT_TABLE(pmDocumentNavigationBar, wxWindow)
    EVT_LEFT_DOWN(pmDocumentNavigationBar::OnLeftClick)
    EVT_LEFT_UP(pmDocumentNavigationBar::OnLeftUp)
    EVT_MOTION(pmDocumentNavigationBar::OnMouseMove)
    EVT_SIZE(pmDocumentNavigationBar::OnSize)
    EVT_PMTABCTRL_SEL_CHANGED(-1, pmDocumentNavigationBar::OnTabSelected)
END_EVENT_TABLE()

pmDocumentNavigationBar::pmDocumentNavigationBar(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
                               long style):
    wxWindow(parent, id, pos, size, style)
{
    m_tabCtrl = NULL;
    m_navigateLeftButton = NULL;
    m_navigateRightButton = NULL;
    m_closeButton = NULL;


    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    m_dragMode = pmHEADER_DRAG_NONE;
    SetHelpText(_("Document navigation bar"));

    wxBitmap closeBitmap(smalldelete_xpm);

    m_tabCtrl = new PMTABCTRL(this, pmID_DOCNAV_DOCLIST, wxDefaultPosition, wxDefaultSize,
        wxNO_BORDER|wxTC_BOTTOM|wxCLIP_CHILDREN);
    
    m_tabCtrl->SetBackgroundColour(GetBackgroundColour());
    //m_tabCtrl->SetBackgroundColour(*wxWHITE);
    //wxColour bgCol(202, 234, 250);
    //m_tabCtrl->SetBackgroundColour(bgCol);

    wxSize tabSize = m_tabCtrl->GetSize();
    wxSize thisSize = GetClientSize();

    SetSize(0, 0, thisSize.x, tabSize.y);
}

pmMultiDocumentContainerWindow* pmDocumentNavigationBar::GetMultiDocumentContainerWindow()
{
    wxWindow* containerWin = this->GetParent();
    while (containerWin && !containerWin->IsKindOf(CLASSINFO(pmMultiDocumentContainerWindow)))
        containerWin = containerWin->GetParent();
    
    if (containerWin)
        return (pmMultiDocumentContainerWindow*) containerWin;
    else
        return NULL;
}

void pmDocumentNavigationBar::OnLeftClick(wxMouseEvent& event)
{
    pmMultiDocumentContainerWindow* multiDocContainer = GetMultiDocumentContainerWindow();
    if (!multiDocContainer)
        return;

    pmContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (!container)
        return;
    
    m_dragMode = pmHEADER_DRAG_START;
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

void pmDocumentNavigationBar::OnLeftUp(wxMouseEvent& event)
{
    pmMultiDocumentContainerWindow* multiDocContainer = GetMultiDocumentContainerWindow();
    if (!multiDocContainer)
        return;

    pmContainerWindow* container = multiDocContainer->GetCurrentContainer();

    if (!container)
        return;
    
    if (m_dragMode == pmHEADER_DRAG_NONE)
        return;
    
    int x = event.GetPosition().x;
    int y = event.GetPosition().y;
    int tolerance = 2;
    
    if (GetCapture() == this)
        ReleaseMouse();
    
    if (m_dragMode == pmHEADER_DRAG_DRAGGING)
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
        m_dragMode = pmHEADER_DRAG_NONE;
        
        // Undock
        if (container->GetView()->GetDocked())
        {
            wxRect rect = m_initialDragRect;
            rect.x += (event.GetPosition().x - m_initialMousePos.x);
            rect.y += (event.GetPosition().y - m_initialMousePos.y);
            
            pmGetProjectManager().Undock(container->GetView()->GetDocument(), & rect);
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
            pmFrame* mainFrame = (pmFrame*) wxTheApp->GetTopWindow();
            pmContainerWindow* mainContainerWindow = mainFrame->GetContainerWindow();
            
            wxPoint cPos = mainContainerWindow->ClientToScreen(wxPoint(0, 0));
            wxSize cSize = mainContainerWindow->GetSize();
            
            wxRect rect(cPos, cSize);
            if (rect.Contains(screenPos))
            {
                // Dock the frame
                pmGetProjectManager().Dock(container->GetView()->GetDocument());
            }
        }
    }
}

void pmDocumentNavigationBar::OnMouseMove(wxMouseEvent& event)
{
    if (m_dragMode == pmHEADER_DRAG_START)
    {
        SetCursor(wxCursor(wxCURSOR_SIZING));
        m_dragMode = pmHEADER_DRAG_DRAGGING;
        wxScreenDC::StartDrawingOnTop();
        
        wxRect rect(m_initialDragRect);
        rect.x += (m_lastMousePos.x - m_initialMousePos.x);
        rect.y += (m_lastMousePos.y - m_initialMousePos.y);
        
        DrawDragRectangle(rect);
    }
    
    if (m_dragMode == pmHEADER_DRAG_NONE)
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

void pmDocumentNavigationBar::DrawDragRectangle(wxRect& rect)
{
    wxScreenDC dc;
    
    dc.SetLogicalFunction(wxINVERT);
    dc.SetPen(wxPen(wxColour(0, 0, 0), 2, wxPENSTYLE_LONG_DASH));
    dc.SetBrush(* wxTRANSPARENT_BRUSH);
    
    dc.DrawRectangle(rect);
}

void pmDocumentNavigationBar::OnTabSelected(pmTabCtrlEvent& event)
{
    static bool s_inTabSelected = FALSE;

    if (s_inTabSelected)
        return;

    s_inTabSelected = TRUE;

    int id = m_tabCtrl->GetSelection();

    pmContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(id);
    if (container)
    {
        GetMultiDocumentContainerWindow()->ShowContainer(container, FALSE);

        if (container->GetView() && container->GetView()->GetDocument() && container->GetView()->GetDocument()->GetTreeItem().IsOk())
        {
            pmGetProjectManager().GetTreeCtrl()->SetSuppressDisplay(true);
            pmGetProjectManager().GetTreeCtrl()->SelectItem(container->GetView()->GetDocument()->GetTreeItem());
            pmGetProjectManager().GetTreeCtrl()->SetSuppressDisplay(false);
        }
    }

    s_inTabSelected = FALSE;
}

void pmDocumentNavigationBar::OnSize(wxSizeEvent& event)
{
    // Refresh();
    SizeControls();
}

/// Sizes and positions the controls on this window.
void pmDocumentNavigationBar::SizeControls()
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
void pmDocumentNavigationBar::OnCloseDocument(int docId)
{
    m_tabCtrl->DeleteItem(docId);
    if (m_tabCtrl->GetItemCount() == 0)
        m_tabCtrl->Show(FALSE);
}

/// Called when a new document is created.
void pmDocumentNavigationBar::OnNewDocument(int docId)
{
    /// Returns the container window at this position.
    pmContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(docId);
    pmView* view = container->GetView();
    pmDocument* doc = view->GetDocument();

    m_tabCtrl->InsertItem(docId, doc->GetName());
    m_tabCtrl->SetSelection(docId);
    m_tabCtrl->Show(TRUE);
}

/// Called when the document title changes.
void pmDocumentNavigationBar::OnChangeDocumentTitle(int docId)
{
    pmContainerWindow* container = GetMultiDocumentContainerWindow()->GetContainerWindow(docId);
    pmView* view = container->GetView();
    pmDocument* doc = view->GetDocument();

    if (docId < m_tabCtrl->GetItemCount())
        m_tabCtrl->SetItemText(docId, doc->GetName());
}

/// Called when the document already exists, but is shown again
void pmDocumentNavigationBar::OnShowDocument(int docId)
{
    m_tabCtrl->SetSelection(docId);
}

IMPLEMENT_DYNAMIC_CLASS(pmDocumentTabCtrl, pmTabCtrl)

BEGIN_EVENT_TABLE(pmDocumentTabCtrl, pmTabCtrl)
    EVT_RIGHT_DOWN(pmDocumentTabCtrl::OnRightClick)
END_EVENT_TABLE()

void pmDocumentTabCtrl::Init()
{
    m_tabContextMenu = NULL;
}

void pmDocumentTabCtrl::OnRightClick(wxMouseEvent& event)
{
    int page = HitTest(event.GetPosition());
    if ( page != -1 )
    {
        ChangeItem(page);
        
        if (!m_tabContextMenu)
        {
            m_tabContextMenu = new wxMenu;
            m_tabContextMenu->Append(pmID_CLOSE_DOCUMENT, _("&Close Document"));
        }

        PopupMenu(m_tabContextMenu, event.GetPosition());
    }
}

// dtor
pmDocumentTabCtrl::~pmDocumentTabCtrl()
{
    delete m_tabContextMenu;
}
