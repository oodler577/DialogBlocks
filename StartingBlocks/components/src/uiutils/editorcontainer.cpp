/////////////////////////////////////////////////////////////////////////////
// Name:        editorcontainer.cpp
// Purpose:     Contains an editor, and can resize its control for
//              comfortable editing width. Also manages toolbars and
//              a pane at the bottom to be used for e.g. search.
// Author:      Julian Smart
// Modified by:
// Created:     2006-11-27
// RCS-ID:      $Id: editorcontainer.cpp,v 1.12 2007/11/19 07:07:06 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/aui/auibar.h"

#if !wxCHECK_VERSION(2,9,0)
#include "wx/effects.h"
#endif

#include "uiutils/uiutils.h"
#include "uiutils/dropshadow.h"
#include "uiutils/editorcontainer.h"

/*
 * wxEditorContainerWindow implementation
 */

IMPLEMENT_CLASS(wxEditorContainerWindow, wxPanel)

BEGIN_EVENT_TABLE(wxEditorContainerWindow, wxPanel)
    EVT_PAINT(wxEditorContainerWindow::OnPaint)
    EVT_SIZE(wxEditorContainerWindow::OnSize)
    EVT_ERASE_BACKGROUND(wxEditorContainerWindow::OnEraseBackground)
END_EVENT_TABLE()

wxEditorContainerWindow::wxEditorContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, int extraStyle)
{
    Init();
    Create(parent, id, pos, size, style, extraStyle);
}

bool wxEditorContainerWindow::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, int extraStyle)
{
    m_containerExtraStyle = extraStyle;

    if ((m_containerExtraStyle & wxEDITOR_EXTRA_STYLE_ALWAYS_FULL) == 0)
        style |= wxFULL_REPAINT_ON_RESIZE;

    wxPanel::Create(parent, id, pos, size, style);

    return true;
}

wxEditorContainerWindow::~wxEditorContainerWindow()
{
}

void wxEditorContainerWindow::Init()
{
    m_containerExtraStyle = 0;

    m_contentBorderStyle = 0;
    m_contentBorderColour = UIUtilities::GetSuitableThemedBorderColour();
    m_colour = *wxWHITE;
    m_toolbarRuleColour = wxColour(172, 168, 153); // Dark grey
    m_useColour = true;
    m_contentWindow = NULL;
    m_lowerWindow = NULL;
    m_fullSize = false;
    m_useBestSize = false;
    m_contentIsMaximized = true;
    m_dropShadow = NULL;

    m_minMarginLeftRight = wxEDITOR_CONTAINER_DEFAULT_LEFT_RIGHT_MARGIN;
    m_minMarginTopBottom = wxEDITOR_CONTAINER_DEFAULT_TOP_BOTTOM_MARGIN;
    m_maxContentWidth = wxEDITOR_CONTAINER_DEFAULT_TOP_MAX_CONTENT_WIDTH;
}

/// Set content border style and colour according to current platform
void wxEditorContainerWindow::SetAppropriateContentBorderStyleAndColour()
{
    if (UIUtilities::GetControlBorderStyle() == wxBORDER_SIMPLE)
        m_contentBorderStyle = wxEDITOR_STYLE_THIN_BORDER;
    else
        m_contentBorderStyle = wxEDITOR_STYLE_SUNKEN_BORDER;
    m_contentBorderColour = UIUtilities::GetSuitableThemedBorderColour();
}

// Define the repainting behaviour
void wxEditorContainerWindow::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    wxRect rect(GetClientRect());

    if (!IsContentWindowMaximized())
    {
        wxRect contentRect(m_currentContentRect);
        contentRect.x -= 1;
        contentRect.y -= 1;
        contentRect.width += 2;
        contentRect.height += 2;

        if (GetUseColour() || !GetBackgroundBitmap().Ok())
        {
            if (GetUseColour())
            {
                dc.SetPen(wxPen(GetColour()));
                dc.SetBrush(wxBrush(GetColour()));
                dc.DrawRectangle(GetClientRect());
            }
        }
        else
        {
            wxEffects effects;
#if wxCHECK_VERSION(2,8,0)
            effects.TileBitmap(rect, dc, GetBackgroundBitmap());
#else
            wxBitmap bitmap(GetBackgroundBitmap());
            effects.TileBitmap(rect, dc, bitmap);
#endif
        }

        if (m_dropShadow && m_dropShadow->IsValid())
        {
            m_dropShadow->Draw(m_currentContentRect, dc);
        }
        else if ((GetContentBorderStyle() & wxEDITOR_STYLE_THIN_BORDER) || (GetContentBorderStyle() & wxEDITOR_STYLE_SUNKEN_BORDER))
        {
            wxColour borderColour = m_contentBorderColour;
            if (!borderColour.Ok())
                borderColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);

            wxPen pen(borderColour);
            dc.SetPen(pen);
            dc.SetBrush(*wxTRANSPARENT_BRUSH);

            dc.DrawRectangle(contentRect);
        }
#if 0
        else if (GetContentBorderStyle() & wxEDITOR_STYLE_SUNKEN_BORDER)
        {
            wxEffects effects;
            effects.DrawSunkenEdge(dc, contentRect);
        }
#endif
    }

    wxWindow* lastToolBar = NULL;
    wxList::compatibility_iterator node = m_toolbars.GetFirst();
    while (node)
    {
        wxWindow* toolbar = (wxWindow*) node->GetData();
        if (toolbar->IsShown())
        {
            lastToolBar = toolbar;
        }
        node = node->GetNext();
    }

    if ((GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS) ||
        ((GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ON_DEMAND) && !IsContentWindowMaximized()))
    {
        if (lastToolBar)
        {
            dc.SetPen(wxPen(GetToolBarRuleColour()));
            dc.SetLogicalFunction(wxCOPY);
            if (GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_TOOLBARS_AT_BOTTOM)
            {
                int y = lastToolBar->GetRect().GetTop()-1;
                dc.DrawLine(rect.GetLeft(), y, rect.GetRight()+1, y);
            }
            else
            {
                int y = lastToolBar->GetRect().GetBottom()+1;
                dc.DrawLine(rect.GetLeft(), y, rect.GetRight()+1, y);
            }
        }
    }
    if (GetContentBorderStyle() & wxEDITOR_STYLE_THIN_CONTAINER_BORDER)
    {
        wxRect borderRect(0, 0, rect.GetWidth(), rect.GetHeight());
        if (lastToolBar)
        {
            if (GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_TOOLBARS_AT_BOTTOM)
            {
                int y = lastToolBar->GetRect().GetTop();
                borderRect.height -= (rect.GetHeight() - y);
            }
            else
            {
                int y = lastToolBar->GetRect().GetBottom()+1;
                borderRect.y = y;
                borderRect.height -= y;
            }
        }
        // TODO: specify internal border colour
        dc.SetPen(wxPen(GetToolBarRuleColour()));
        dc.SetLogicalFunction(wxCOPY);
        dc.SetBrush(* wxTRANSPARENT_BRUSH);
        dc.DrawRectangle(borderRect);
    }
}

void wxEditorContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
}

void wxEditorContainerWindow::OnSize(wxSizeEvent& event)
{
    PositionWindows();

#ifdef __WXMAC__
    // 2020-10-16 Only for Mac since sizing doesn't generate a refresh

    Refresh(true);
#endif
}

void wxEditorContainerWindow::PositionWindows()
{
    wxRect clientRect = GetClientRect();
    wxRect contentClientRect;
    if (GetContentWindow())
        contentClientRect = GetContentWindow()->GetClientRect();

    //    printf("There are %d toolbars.\n", (int) m_toolbars.GetCount());

    // Position toolbars
    wxWindow* lastToolBar = NULL;

    bool hasToolbars = false;

    wxList::compatibility_iterator node = m_toolbars.GetFirst();
    while (node)
    {
        wxWindow* toolbar = (wxWindow*) node->GetData();
        if (toolbar->IsShown())
        {
            hasToolbars = true;

            if (toolbar->GetParent() == GetContentWindow())
            {
                // If the toolbar's parent is actually the content window, it means
                // we're floating the toolbar over the content window to save space and
                // cause less jerkiness when showing and hiding the toolbar frequently.
                wxSize sz = toolbar->GetSize();
                toolbar->SetSize(0, contentClientRect.y, contentClientRect.width, sz.y);
                contentClientRect.y += sz.y;
                contentClientRect.height -= sz.y;
            }
            else
            {
                lastToolBar = toolbar;

                wxSize sz;

                if (toolbar->IsKindOf(CLASSINFO(wxAuiToolBar)))
                    sz = toolbar->GetSize();
                else
                {

#if wxCHECK_VERSION(2,9,0) && (defined(__WXGTK__) || defined(__WXMAC__))
                    sz = toolbar->GetBestSize();
#elif defined(__WXMAC__)
                    sz = toolbar->GetBestSize();
#else
                    sz = toolbar->GetSize();
#endif
                }

                if (GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_TOOLBARS_AT_BOTTOM)
                {
                    clientRect.height -= sz.y;
                    toolbar->SetSize(0, clientRect.y+clientRect.height, clientRect.width, sz.y);
                }
                else
                {
                    toolbar->SetSize(0, clientRect.y, clientRect.width, sz.y);
                    clientRect.y += sz.y;
                    clientRect.height -= sz.y;
                }
            }
        }

        node = node->GetNext();
    }

    int containerBorderSize = 0;
    if (GetContentBorderStyle() & wxEDITOR_STYLE_THIN_CONTAINER_BORDER)
        containerBorderSize = 2;

    bool isMaximized = (m_fullSize || ((clientRect.width - containerBorderSize) <= m_maxContentWidth));

    if (hasToolbars && lastToolBar && ((GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS) ||
                ((GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ON_DEMAND) && !isMaximized)))

    {
        // Allow room for a rule under the last toolbar
        if (GetContainerExtraStyle() & wxEDITOR_EXTRA_STYLE_TOOLBARS_AT_BOTTOM)
        {
            clientRect.height -= 1;
        }
        else
        {
            clientRect.y ++;
            clientRect.height -= 1;
        }
    }

    // Deal with the lower window
    if (IsLowerWindowShown())
    {
        wxSize sz = GetLowerWindow()->GetSize();
        if (sz.y > clientRect.height)
            sz.y = clientRect.height;

        GetLowerWindow()->SetSize(0, clientRect.y, clientRect.width, sz.y);
        clientRect.height -= sz.y;
    }

    // Finally position the content window
    if (GetContentWindow())
    {
        int contentWidth;
        int contentHeight;
        int contentX;
        int contentY;

        wxSize reservedLeftSpace = ReserveLeftAreaSpace();

        // Don't maximize if we have widgets
        if (reservedLeftSpace.x <= 0 && (m_fullSize || ((clientRect.width - containerBorderSize) <= m_maxContentWidth)))
        {
            int availableWidth = clientRect.width;
            int availableHeight = wxMax(1, clientRect.height);
            contentWidth = availableWidth;
            contentHeight = availableHeight;
            contentX = 0;
            contentY = clientRect.y;
            m_contentIsMaximized = true;

            if (GetContentBorderStyle() & wxEDITOR_STYLE_THIN_CONTAINER_BORDER)
            {
                contentX ++;
                contentY ++;
                contentWidth -= containerBorderSize;
                contentHeight -= containerBorderSize;
            }
        }
        else
        {
            int numberOfMargins = 2;
            if (reservedLeftSpace.x > 0)
                numberOfMargins = 3;
                
            // Calculate space available for content area
            int availableWidth = clientRect.width - m_minMarginLeftRight*numberOfMargins - containerBorderSize - reservedLeftSpace.x;
            int availableHeight = wxMax(1, (clientRect.height - m_minMarginTopBottom*2 - containerBorderSize));
                
            if (m_useBestSize)
            {
                wxSize bestSize = GetContentBestSize();
                
                contentWidth = wxMin(bestSize.x, availableWidth);
                contentHeight = wxMin(bestSize.y, availableHeight);
                
            }
            else
            {
                contentWidth = wxMin(availableWidth, m_maxContentWidth);
                contentHeight = availableHeight;
            }
            int widthForMargins = (clientRect.width - contentWidth - containerBorderSize - reservedLeftSpace.x)/numberOfMargins;
            
            //contentX = (int)((clientRect.width - contentWidth)/2) + reservedLeftSpace.x;
            //contentX = (int)((availableWidth - contentWidth)/numberOfMargins) + reservedLeftSpace.x;
            contentX = widthForMargins*(numberOfMargins-1) + reservedLeftSpace.x;
            contentY = clientRect.y + (int)((clientRect.height - contentHeight)/2);
            m_contentIsMaximized = false;

            SetLeftAreaRect(wxRect(wxPoint(widthForMargins, contentY), reservedLeftSpace));
        }

        m_currentContentRect = wxRect(contentX, contentY, contentWidth, contentHeight);

        wxRect oldRect = GetContentWindow()->GetRect();
        if (oldRect != m_currentContentRect)
        {
	    //wxPrintf(wxT("Setting content %s to %d, %d\n"), GetContentWindow()->GetClassInfo()->m_className, (int) contentWidth, (int) contentHeight);
            //wxPrintf(wxT("Container client size is %d, %d\n"), (int) clientRect.width, (int) clientRect.height);
            GetContentWindow()->SetSize(contentX, contentY, contentWidth, contentHeight);
            //wxSize sz = GetContentWindow()->GetSize();
            //wxPrintf(wxT("Actual content window size: %d, %d\n"), (int) sz.x, (int) sz.y);
        }
        else
        {
	    //wxPrintf(wxT("Container client size is %d, %d\n"), (int) clientRect.width, (int) clientRect.height);
            //wxPrintf(wxT("Avoiding a resize\n"));
        }
    }
    else
        m_contentIsMaximized = false;
}

/// Get uncached best size
wxSize wxEditorContainerWindow::GetContentBestSize()
{
    int ppuX = 0, ppuY = 0;
    wxScrolledWindow* scrolledWindow = wxDynamicCast(GetContentWindow(), wxScrolledWindow);
    if (scrolledWindow)
    {
        // Temporarily set scroll rate to zero in order to get correct best size
        scrolledWindow->GetScrollPixelsPerUnit(& ppuX, & ppuY);
        if (ppuX > 0 || ppuY > 0)
            scrolledWindow->SetScrollRate(0, 0);
    }

    GetContentWindow()->InvalidateBestSize();
    wxSize bestSize = GetContentWindow()->GetBestSize();

    if (scrolledWindow && (ppuX > 0 || ppuY > 0))
        scrolledWindow->SetScrollRate(ppuX, ppuY);

    return bestSize;
}

/// Show/hide lower window
void wxEditorContainerWindow::ShowLowerWindow(bool show)
{
    if (GetContentWindow())
        GetContentWindow()->Show(show);
    PositionWindows();
}

/// Add a toolbar to be managed by the container (could be any window,
// but in toolbar position)
bool wxEditorContainerWindow::AddToolBar(wxWindow* toolbar, bool layout)
{
    if (!m_toolbars.Member(toolbar))
        m_toolbars.Append(toolbar);

    if (layout)
        PositionWindows();

    return true;
}

/// Remove a toolbar
bool wxEditorContainerWindow::RemoveToolBar(wxWindow* toolbar, bool deleteWindow, bool layout)
{
    wxList::compatibility_iterator node = m_toolbars.Find(toolbar);
    if (node)
    {
        wxWindow* win = (wxWindow*) node->GetData();
        m_toolbars.DeleteNode(node);
        if (deleteWindow)
            win->Destroy();
        return true;
    }
    return false;
}

/// Has this toolbar
bool wxEditorContainerWindow::HasToolBar(wxWindow* toolbar) const
{
    return (m_toolbars.Find(toolbar) != NULL);
}

/// Clear toolbars
bool wxEditorContainerWindow::ClearToolBars(bool deleteWindows)
{
    // Position toolbars
    wxList::compatibility_iterator node = m_toolbars.GetFirst();
    while (node)
    {
        wxList::compatibility_iterator next = node->GetNext();
        wxWindow* toolbar = (wxWindow*) node->GetData();
        m_toolbars.DeleteNode(node);
        if (deleteWindows)
            toolbar->Destroy();

        node = next;
    }
    return true;
}

/// Get toolbar
wxWindow* wxEditorContainerWindow::GetToolBar(int n) const
{
    int count = GetToolBarCount();
    wxASSERT (n < count && n > -1);
    if (n < count && n > -1)
    {
        wxList::compatibility_iterator node = m_toolbars.Item(n);
        return (wxWindow*) node->GetData();
    }
    return NULL;
}

void wxEditorContainerWindow::SetFocus()
{
    if (IsShown())
    {
        if (GetContentWindow() && GetContentWindow()->IsEnabled())
            GetContentWindow()->SetFocus();
        else
            wxPanel::SetFocus();
    }
}
