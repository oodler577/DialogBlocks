/////////////////////////////////////////////////////////////////////////////
// Name:        switcherdlg.h
// Purpose:     Pane switcher dialog
// Author:      Julian Smart
// Modified by:
// Created:     2007-08-19
// RCS-ID:      $Id: switcherdlg.cpp,v 1.6 2007/08/20 17:38:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/settings.h"
#include "wx/dcbuffer.h"

#if defined(__WXMSW__) && wxUSE_UXTHEME
#include "wx/msw/uxtheme.h"
#endif

#include "uiutils/switcherdlg.h"
#include "uiutils/uiutils.h"

#define wxSWITCHER_TEXT_MARGIN_X  4
#define wxSWITCHER_TEXT_MARGIN_Y  2
#define wxSWITCHER_USE_BUFFERED_PAINTING 1

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wxSwitcherItemArray);

/*!
 * An object containing information about one item
 */

IMPLEMENT_CLASS(wxSwitcherItem, wxObject)

void wxSwitcherItem::Init()
{
    m_id = 0;
    m_isGroup = false;
    m_isScrollingColumn = false;
    m_breakColumn = false;
    m_scrollingOffset = 0;
    m_isShown = true;
    m_rowPos = 0;
    m_colPos = 0;
    m_window = NULL;
}

void wxSwitcherItem::Copy(const wxSwitcherItem& item)
{
    m_id = item.m_id;
    m_name = item.m_name;
    m_title = item.m_title;
    m_isGroup = item.m_isGroup;
    m_isScrollingColumn = item.m_isScrollingColumn;
    m_breakColumn = item.m_breakColumn;
    m_scrollingOffset = item.m_scrollingOffset;
    m_isShown = item.m_isShown;
    m_rect = item.m_rect;
    m_font = item.m_font;
    m_textColour = item.m_textColour;
    m_bitmap = item.m_bitmap;
    m_description = item.m_description;
    m_rowPos = item.m_rowPos;
    m_colPos = item.m_colPos;
    m_window = item.m_window;
}

bool wxSwitcherItem::operator== (const wxSwitcherItem& item) const
{
    return (
    m_id == item.m_id &&
    m_name == item.m_name &&
    m_title == item.m_title &&
    m_description == item.m_description &&
    m_isGroup == item.m_isGroup &&
    m_isScrollingColumn == item.m_isScrollingColumn &&
    m_scrollingOffset == item.m_scrollingOffset &&
    m_isShown == item.m_isShown &&
    m_breakColumn == item.m_breakColumn &&
    m_rect == item.m_rect &&
    m_font == item.m_font &&
    m_textColour == item.m_textColour &&
    m_colPos == item.m_colPos &&
    m_rowPos == item.m_rowPos &&
    m_window == item.m_window
        );
}

/*!
 * wxSwitcherItems
 * An object containing switcher items
 */

IMPLEMENT_CLASS(wxSwitcherItems, wxObject)

bool wxSwitcherItems::operator== (const wxSwitcherItems& items) const
{
    if (m_items.GetCount() != items.m_items.GetCount())
        return false;

    if (m_selection != items.m_selection || m_rowCount != items.m_rowCount || m_columnCount != items.m_columnCount)
        return false;

    if (m_backgroundColour != items.m_backgroundColour || m_textColour != items.m_textColour ||
        m_selectionColour != items.m_selectionColour || m_selectionOutlineColour != items.m_selectionOutlineColour ||
        m_itemFont != items.m_itemFont)
        return false;

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == items.m_items[i]))
            return false;
    }

    return true;
}

void wxSwitcherItems::Init()
{
    m_selection = -1;
    m_rowCount = 10;
    m_columnCount = 0;

#if defined(__WXMSW__) && wxUSE_UXTHEME
    // If on Windows XP/Vista, use more appropriate colours.
#if wxCHECK_VERSION(3,0,0)
    if (wxUxThemeIsActive())
#else
    if (wxUxThemeEngine::GetIfActive())
#endif
    {
        SetSelectionOutlineColour(wxColour(49, 106, 197));
        SetSelectionColour(wxColour(193,210, 238));
    }
#endif
}

void wxSwitcherItems::Copy(const wxSwitcherItems& items)
{
    Clear();

    size_t i;
    for (i = 0; i < items.m_items.GetCount(); i++)
    {
        m_items.Add(items.m_items[i]);
    }

    m_selection = items.m_selection;
    m_rowCount = items.m_rowCount;
    m_columnCount = items.m_columnCount;

    m_backgroundColour = items.m_backgroundColour;
    m_textColour = items.m_textColour;
    m_selectionColour = items.m_selectionColour;
    m_selectionOutlineColour = items.m_selectionOutlineColour;
    m_itemFont = items.m_itemFont;
}

wxSwitcherItem& wxSwitcherItems::AddItem(const wxString& title, const wxString& name, int id, const wxBitmap& bitmap)
{
    wxSwitcherItem item;
    item.SetTitle(title);
    item.SetName(name);
    item.SetId(id);
    item.SetBitmap(bitmap);

    return AddItem(item);
}

wxSwitcherItem& wxSwitcherItems::AddItem(const wxSwitcherItem& item)
{
    m_items.Add(item);
    return m_items[GetItemCount() - 1];
}

wxSwitcherItem& wxSwitcherItems::AddGroup(const wxString& title, const wxString& name, int id, const wxBitmap& bitmap)
{
    wxSwitcherItem& item = AddItem(title, name, id, bitmap);
    item.SetIsGroup(true);

    return item;
}

void wxSwitcherItems::Clear()
{
    m_items.Clear();
}

int wxSwitcherItems::FindItemByName(const wxString& name, wxWindow* win) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (m_items[i].GetName() == name && (!win || (m_items[i].GetWindow() == win)))
            return i;
    }

    return -1;
}

int wxSwitcherItems::FindItemById(int id) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (m_items[i].GetId() == id)
            return i;
    }

    return -1;
}

void wxSwitcherItems::SetSelection(int sel)
{
    m_selection = sel;
}

void wxSwitcherItems::SetSelection(const wxString& name)
{
    int idx = FindItemByName(name);
    if (idx != -1)
        SetSelection(idx);
}

const wxSwitcherItem& wxSwitcherItems::GetItem(int i) const
{
    return m_items[i];
}

wxSwitcherItem& wxSwitcherItems::GetItem(int i)
{
    return m_items[i];
}

void wxSwitcherItems::PaintItems(wxDC& dc, wxMultiColumnListCtrl* win)
{
    wxColour backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
    wxColour standardTextColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    wxColour selectionColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
    wxColour selectionOutlineColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    wxFont groupFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    groupFont.SetWeight(wxFONTWEIGHT_BOLD);

// EXPERIMENTAL FOR MAC
#ifndef __WXMAC__
    if (GetBackgroundColour().Ok())
        backgroundColour = GetBackgroundColour();

    if (GetTextColour().Ok())
        standardTextColour = GetTextColour();

    if (GetSelectionColour().Ok())
        selectionColour = GetSelectionColour();

    if (GetSelectionOutlineColour().Ok())
        selectionOutlineColour = GetSelectionOutlineColour();
#endif

    if (GetItemFont().Ok())
    {
        standardFont = GetItemFont();   
        groupFont = wxFont(standardFont.GetPointSize(), standardFont.GetFamily(), standardFont.GetStyle(),
            wxFONTWEIGHT_BOLD, standardFont.GetUnderlined(), standardFont.GetFaceName());
    }

    int textMarginX = HiDPI::Scale(wxSWITCHER_TEXT_MARGIN_X, win);

    dc.SetLogicalFunction(wxCOPY);
    dc.SetBrush(wxBrush(backgroundColour));
    if (UIUtilities::UsingDarkTheme())
        dc.SetPen(*wxWHITE_PEN);
    else
        dc.SetPen(*wxTRANSPARENT_PEN);
    dc.DrawRectangle(win->GetClientRect());
    dc.SetBackgroundMode(wxTRANSPARENT);

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        wxSwitcherItem& item = m_items[i];
        if (win->IsItemVisible(item))
        {
            bool selected = ((int) i == m_selection);

            if (selected)
            {
                dc.SetPen(wxPen(selectionOutlineColour));
                dc.SetBrush(wxBrush(selectionColour));
                dc.DrawRectangle(item.GetRect());
            }

            wxRect clippingRect(item.GetRect());
            clippingRect.Deflate(1, 1);

            dc.SetClippingRegion(clippingRect);

            if (item.GetTextColour().Ok())
                dc.SetTextForeground(item.GetTextColour());
            else
                dc.SetTextForeground(standardTextColour);

            if (item.GetFont().Ok())
                dc.SetFont(item.GetFont());
            else
            {
                if (item.GetIsGroup())
                    dc.SetFont(groupFont);
                else
                    dc.SetFont(standardFont);
            }

            int w, h;
            dc.GetTextExtent(item.GetTitle(), & w, & h);

            int x = item.GetRect().x;

            x += textMarginX;

            if (!item.GetIsGroup())
            {
                wxSize targetIconSize(HiDPI::Scale(wxSize(16,16), win));

#if wxCHECK_VERSION(3,0,0)
                if (item.GetBitmap().Ok() && item.GetBitmap().GetScaledWidth() > targetIconSize.x)
#else
                if (item.GetBitmap().Ok() && item.GetBitmap().GetWidth() > targetIconSize.x)
#endif
                {
                    wxImage image(item.GetBitmap().ConvertToImage());
                    image.Rescale(targetIconSize.x, targetIconSize.y, wxIMAGE_QUALITY_HIGH);
                    item.SetBitmap(wxBitmap(image));
                }

#if wxCHECK_VERSION(3,0,0)
                if (item.GetBitmap().Ok() && item.GetBitmap().GetScaledWidth() <= targetIconSize.x && item.GetBitmap().GetScaledHeight() <= targetIconSize.y)
                {
                    dc.DrawBitmap(item.GetBitmap(), x, item.GetRect().y + (item.GetRect().height - item.GetBitmap().GetScaledHeight()) / 2, true);
                }
#else
                if (item.GetBitmap().Ok() && item.GetBitmap().GetWidth() <= targetIconSize.x && item.GetBitmap().GetHeight() <= targetIconSize.y)
                {
                    dc.DrawBitmap(item.GetBitmap(), x, item.GetRect().y + (item.GetRect().height - item.GetBitmap().GetHeight()) / 2, true);
                }
#endif

                x += targetIconSize.x;

                x += textMarginX;
            }

            int y = item.GetRect().y + (item.GetRect().height - h)/2;
            dc.DrawText(item.GetTitle(), x, y);

            dc.DestroyClippingRegion();
        }
    }
}

wxSize wxSwitcherItems::CalculateItemSize(wxDC& dc, wxWindow* win)
{
    // Start off allowing for an icon
    wxSize sz = HiDPI::Scale(wxSize(150, 16), win);
    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    wxFont groupFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    groupFont.SetWeight(wxFONTWEIGHT_BOLD);

    int textMarginX = HiDPI::Scale(wxSWITCHER_TEXT_MARGIN_X, win);
    int textMarginY = HiDPI::Scale(wxSWITCHER_TEXT_MARGIN_Y, win);
    int maxWidth = HiDPI::Scale(240, win);
    int maxHeight = HiDPI::Scale(40, win);

    if (GetItemFont().Ok())
        standardFont = GetItemFont();   

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        wxSwitcherItem& item = m_items[i];

        if (item.GetFont().Ok())
            dc.SetFont(item.GetFont());
        else
        {
            if (item.GetIsGroup())
                dc.SetFont(groupFont);
            else
                dc.SetFont(standardFont);
        }

        int w, h;
        dc.GetTextExtent(item.GetTitle(), & w, & h);

        w += HiDPI::Scale(16, win) + 2*textMarginX;

        if (w > sz.x)
            sz.x = wxMin(w, maxWidth);
        if (h > sz.y)
            sz.y = wxMin(h, maxHeight);
    }

    if (sz == HiDPI::Scale(wxSize(16, 16), win))
        sz = HiDPI::Scale(wxSize(100, 25), win);
    else
    {
        sz.x += textMarginX*2;
        sz.y += textMarginY*2;
    }

    return sz;
}

// Find the index for the item associated with the current focus
int wxSwitcherItems::GetIndexForFocus() const
{
    wxWindow* focusWin = wxWindow::FindFocus();
    if (!focusWin)
        return wxNOT_FOUND;
    return GetIndexForWindow(focusWin);
}

// Find the index for the item associated with the specified window
int wxSwitcherItems::GetIndexForWindow(wxWindow* win) const
{
    // First try non-frames, then try frames. Otherwise
    // we would always return the frame and not the more specific window.
    size_t j;
    for (j = 0; j < 2; j++)
    {
        for (size_t i = 0; i < m_items.GetCount(); i++)
        {
            wxSwitcherItem& item = m_items[i];
            if (item.GetWindow())
            {
                wxWindow* w = item.GetWindow();
                if (((j == 0) && !w->IsTopLevel()) || ((j == 1) && w->IsTopLevel()))
                {
                    if (IsDescendant(w, win))
                        return i;
                }
            }
        }
    }
    return wxNOT_FOUND;
}

// Is child a descendant of parent?
bool wxSwitcherItems::IsDescendant(wxWindow* parent, wxWindow* child)
{
    wxWindow* win = child;
    while (win)
    {
        if (win == parent)
            return true;
        win = win->GetParent();
    }
    return false;
}

// Hit test, returning an index or -1
int wxSwitcherItems::HitTest(const wxPoint& pt) const
{
    for (size_t i = 0; i < m_items.GetCount(); i++)
    {
        wxSwitcherItem& item = m_items[i];
        if (item.GetShown() && item.GetRect().Contains(pt))
            return (int) i;
    }

    return wxNOT_FOUND;
}

/*
 * A control for displaying several columns (not scrollable)
 */

BEGIN_EVENT_TABLE(wxMultiColumnListCtrl, wxControl)
    EVT_PAINT(wxMultiColumnListCtrl::OnPaint)
    EVT_ERASE_BACKGROUND(wxMultiColumnListCtrl::OnEraseBackground)
    EVT_MOUSE_EVENTS(wxMultiColumnListCtrl::OnMouseEvent)
    EVT_CHAR(wxMultiColumnListCtrl::OnChar)
    EVT_KEY_DOWN(wxMultiColumnListCtrl::OnKey)
    EVT_KEY_UP(wxMultiColumnListCtrl::OnKey)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wxMultiColumnListCtrl, wxControl)

wxMultiColumnListCtrl::wxMultiColumnListCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();

    Create(parent, id, pos, size, style);
}

bool wxMultiColumnListCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxControl::Create(parent, id, pos, size, style);

    SetInitialSize(size);

    return true;
}

// Overrides
wxSize wxMultiColumnListCtrl::DoGetBestSize() const
{
    return m_overallSize;
}

void wxMultiColumnListCtrl::SendCloseEvent()
{
    wxWindow* topLevel = GetParent();
    while (topLevel && !topLevel->IsTopLevel())
        topLevel = topLevel->GetParent();
    
    if (topLevel)
    {
        wxCloseEvent closeEvent(wxEVT_CLOSE_WINDOW, topLevel->GetId());
        closeEvent.SetEventObject(topLevel);
        closeEvent.SetCanVeto(false);
        
        topLevel->GetEventHandler()->ProcessEvent(closeEvent);
        return;
    }
}

void wxMultiColumnListCtrl::OnEraseBackground(wxEraseEvent& WXUNUSED(event))
{
    // Do nothing
}

void wxMultiColumnListCtrl::OnPaint(wxPaintEvent& WXUNUSED(event))
{
#if wxSWITCHER_USE_BUFFERED_PAINTING
    wxBufferedPaintDC dc(this);
#else
    wxPaintDC dc(this);
#endif

    //wxRect rect = GetClientRect();

    if (m_items.GetColumnCount() == 0)
        CalculateLayout(dc);

    if (m_items.GetColumnCount() == 0)
        return;

    m_items.PaintItems(dc, this);
}

void wxMultiColumnListCtrl::OnMouseEvent(wxMouseEvent& event)
{
    if (event.LeftDown())
    {
        SetFocus();

        int idx = m_items.HitTest(event.GetPosition());
        if (idx != wxNOT_FOUND)
        {
            m_items.SetSelection(idx);

            SendCloseEvent();
        }
    }
}

void wxMultiColumnListCtrl::OnChar(wxKeyEvent& WXUNUSED(event))
{
}

void wxMultiColumnListCtrl::OnKey(wxKeyEvent& event)
{
    if (event.GetEventType() == wxEVT_KEY_UP)
    {
        if (event.GetKeyCode() == GetModifierKey())
        {
            SendCloseEvent();
        }
        event.Skip();
        return;
    }

    if (event.GetKeyCode() == WXK_ESCAPE || event.GetKeyCode() == WXK_RETURN)
    {
        if (event.GetKeyCode() == WXK_ESCAPE)
            m_items.SetSelection(-1);

        SendCloseEvent();
    }
    else if (event.GetKeyCode() == WXK_TAB || event.GetKeyCode() == GetExtraNavigationKey())
    {
        if (event.ShiftDown())
        {
            m_items.SetSelection(m_items.GetSelection() - 1);
            if (m_items.GetSelection() < 0)
                m_items.SetSelection(m_items.GetItemCount() - 1);

            AdvanceToNextSelectableItem(-1);
        }
        else
        {
            m_items.SetSelection(m_items.GetSelection() + 1);
            if (m_items.GetSelection() >= m_items.GetItemCount())
                m_items.SetSelection(0);

            AdvanceToNextSelectableItem(1);
        }

        GenerateSelectionEvent();

        Refresh();
    }
    else if (event.GetKeyCode() == WXK_DOWN || event.GetKeyCode() == WXK_NUMPAD_DOWN)
    {
        m_items.SetSelection(m_items.GetSelection() + 1);
        if (m_items.GetSelection() >= m_items.GetItemCount())
            m_items.SetSelection(0);
        
        AdvanceToNextSelectableItem(1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else if (event.GetKeyCode() == WXK_UP || event.GetKeyCode() == WXK_NUMPAD_UP)
    {
        m_items.SetSelection(m_items.GetSelection() - 1);
        if (m_items.GetSelection() < 0)
            m_items.SetSelection(m_items.GetItemCount() - 1);
        
        AdvanceToNextSelectableItem(-1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else if (event.GetKeyCode() == WXK_HOME || event.GetKeyCode() == WXK_NUMPAD_HOME)
    {
        m_items.SetSelection(0);
        
        AdvanceToNextSelectableItem(1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else if (event.GetKeyCode() == WXK_END || event.GetKeyCode() == WXK_NUMPAD_END)
    {
        m_items.SetSelection(m_items.GetItemCount() - 1);
        
        AdvanceToNextSelectableItem(-1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else if (event.GetKeyCode() == WXK_LEFT || event.GetKeyCode() == WXK_NUMPAD_LEFT)
    {
        wxSwitcherItem& item = m_items.GetItem(m_items.GetSelection());

        int row = item.GetRowPos();
        int newCol = item.GetColPos() - 1;
        if (newCol < 0)
            newCol = (m_items.GetColumnCount() - 1);

        // Find the first item from the end whose row matches and whose column is equal or lower
        int i;
        for (i = m_items.GetItemCount()-1; i >= 0; i--)
        {
            wxSwitcherItem& item2 = m_items.GetItem(i);
            if (item2.GetColPos() == newCol && item2.GetRowPos() <= row)
            {
                m_items.SetSelection(i);
                break;
            }
        }

        AdvanceToNextSelectableItem(-1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else if (event.GetKeyCode() == WXK_RIGHT || event.GetKeyCode() == WXK_NUMPAD_RIGHT)
    {
        wxSwitcherItem& item = m_items.GetItem(m_items.GetSelection());

        int row = item.GetRowPos();
        int newCol = item.GetColPos() + 1;
        if (newCol >= m_items.GetColumnCount())
            newCol = 0;

        // Find the first item from the end whose row matches and whose column is equal or lower
        int i;
        for (i = m_items.GetItemCount()-1; i >= 0; i--)
        {
            wxSwitcherItem& item2 = m_items.GetItem(i);
            if (item2.GetColPos() == newCol && item2.GetRowPos() <= row)
            {
                m_items.SetSelection(i);
                break;
            }
        }

        AdvanceToNextSelectableItem(1);

        GenerateSelectionEvent();
        
        Refresh();
    }
    else
        event.Skip();
}

// Advance to the next selectable item, in case we're in a group.
void wxMultiColumnListCtrl::AdvanceToNextSelectableItem(int direction)
{
    if (m_items.GetItemCount() < 2)
        return;

    if (m_items.GetSelection() == -1)
        m_items.SetSelection(0);

    int oldSel = m_items.GetSelection();

    while (true)
    {
        wxSwitcherItem& item(m_items.GetItem(m_items.GetSelection()));
        if (item.GetIsGroup())
        {
            m_items.SetSelection(m_items.GetSelection() + direction);
            if (m_items.GetSelection() == -1)
                m_items.SetSelection(m_items.GetItemCount()-1);
            else if (m_items.GetSelection() == m_items.GetItemCount())
                m_items.SetSelection(0);

            if (m_items.GetSelection() == oldSel)
                break;
        }
        else if (!IsItemVisible(item))
        {
            bool success = false;

            // Find group
            int groupIdx = -1;
            int sel = m_items.GetSelection();
            while (sel >= 0)
            {
                if (m_items.GetItem(sel).GetIsGroup())
                {
                    groupIdx = sel;
                    break;
                }
                sel --;
            }
            if (groupIdx != -1)
            {
                wxSwitcherItem& group(m_items.GetItem(groupIdx));
                if (group.GetIsScrollingColumn())
                {
                    if (!item.GetShown())
                    {
                        // We need to scroll up
                        if (group.GetScrollingOffset() > 0)
                        {
                            group.ScrollingOffset(group.GetScrollingOffset()-1);

                            CalculateLayout();

                            // We'll check whether we're visible now on the next iteration of the loop
                            success = true;
                        }
                    }
                    else if (item.GetRect().GetBottom() > GetClientSize().y)
                    {
                        group.ScrollingOffset(group.GetScrollingOffset()+1);

                        CalculateLayout();

                        // We'll check whether we're visible now on the next iteration of the loop
                        success = true;
                    }
                }
            }

            if (!success)
                break;
        }
        else
            break;
    }
}


void wxMultiColumnListCtrl::GenerateSelectionEvent()
{
    wxCommandEvent event(wxEVT_COMMAND_LISTBOX_SELECTED, GetId());
    event.SetEventObject(this);
    event.SetInt(m_items.GetSelection());

    GetEventHandler()->ProcessEvent(event);
}

void wxMultiColumnListCtrl::CalculateLayout()
{
    wxClientDC dc(this);
    CalculateLayout(dc);
}

void wxMultiColumnListCtrl::CalculateLayout(wxDC& dc)
{
    if (m_items.GetSelection() == -1)
        m_items.SetSelection(0);

    int columnCount = 1;

    // Spacing between edge of window or between columns
    int xMargin = HiDPI::Scale(4, this);
    int yMargin = HiDPI::Scale(4, this);

    // Inter-row spacing
    int rowSpacing = HiDPI::Scale(2, this);

    wxSize itemSize = m_items.CalculateItemSize(dc, this);
    m_overallSize = HiDPI::Scale(wxSize(350, 200), this);

    int maxHeight = m_items.GetRowCount() * (itemSize.y + yMargin) + yMargin;

    size_t i;
    int currentRow = 0;
    int x = xMargin;
    int y = yMargin;

    bool breaking = false;

    int groupOffset = 0;
    int groupItemCount = 0;
    bool isScrollingColumn = false;

    for (i = 0; i < (size_t) m_items.GetItemCount(); i++)
    {
        wxSwitcherItem& item(m_items.GetItem(i));

        if (item.GetIsGroup())
        {
            groupItemCount = -1;
            groupOffset = item.GetScrollingOffset();
            isScrollingColumn = item.GetIsScrollingColumn();
        }

        wxSize oldOverallSize = m_overallSize;

        item.SetRect(wxRect(x, y, itemSize.x, itemSize.y));
        item.SetColPos(columnCount-1);
        item.SetRowPos(currentRow);

        if ((item.GetRect().GetBottom() > m_overallSize.y) && (!isScrollingColumn || ((item.GetRect().GetBottom() + yMargin) < maxHeight)))
        {
            m_overallSize.y = item.GetRect().GetBottom() + yMargin;
        }

        if (item.GetRect().GetRight() > m_overallSize.x)
            m_overallSize.x = item.GetRect().GetRight() + xMargin;

        if (groupOffset > 0 && !item.GetIsGroup() && groupItemCount < groupOffset)
        {
            // Item is less than the offset, so it's hidden as we have scrolled the
            // items up. We don't increase the row count or move the y position.
            item.Shown(false);
            item.SetRowPos(-1);
        }
        else
        {
            item.Shown(true);

            currentRow ++;

            y += (rowSpacing + itemSize.y);
        }

        groupItemCount ++;

        bool stopBreaking = breaking;

        if ((!isScrollingColumn && (currentRow > m_items.GetRowCount())) || (item.GetBreakColumn() && !breaking && (currentRow != 1)))
        {
            currentRow = 0;
            columnCount ++;
            x += (xMargin + itemSize.x);
            y = yMargin;

            // Make sure we don't orphan a group
            if (item.GetIsGroup() || (item.GetBreakColumn() && !breaking))
            {
                m_overallSize = oldOverallSize;

                if (m_items.GetItem(i).GetBreakColumn())
                    breaking = true;

                // Repeat the last item, in the next column
                i --;
            }
        }

        if (stopBreaking)
            breaking = false;
    }

    m_items.SetColumnCount(columnCount);

    InvalidateBestSize();
}

void wxMultiColumnListCtrl::Init()
{
    m_overallSize = wxSize(200, 100);
    m_modifierKey = WXK_CONTROL;
    m_extraNavigationKey = 0;
}

bool wxMultiColumnListCtrl::IsItemVisible(const wxSwitcherItem& item) const
{
    return (item.GetShown() && item.GetRect().GetBottom() < GetClientSize().GetY());
}

/*!
 * wxSwitcherDialog shows a wxMultiColumnListCtrl with a list of panes
 * and tabs for the user to choose. Ctrl+Tab cycles through them.
 */

BEGIN_EVENT_TABLE(wxSwitcherDialog, wxDialog)
    EVT_CLOSE(wxSwitcherDialog::OnCloseWindow)
    EVT_ACTIVATE(wxSwitcherDialog::OnActivate)
    EVT_LISTBOX(wxID_ANY, wxSwitcherDialog::OnSelectItem)
    EVT_PAINT(wxSwitcherDialog::OnPaint)
END_EVENT_TABLE()

wxSwitcherDialog::wxSwitcherDialog( const wxSwitcherItems& items, wxWindow *parent, wxWindowID id,
        const wxString& title, const wxPoint &position, const wxSize& size, long style )
{
    Init();

    Create(items, parent, id, title, position, size, style);
}

bool wxSwitcherDialog::Create( const wxSwitcherItems& items, wxWindow *parent, wxWindowID id,
        const wxString& title, const wxPoint &position, const wxSize& size, long style )
{
    m_switcherBorderStyle = (style & wxBORDER_MASK);
    if (m_switcherBorderStyle == wxBORDER_NONE)
        m_switcherBorderStyle = wxBORDER_SIMPLE;

    style &= wxBORDER_MASK;
    style |= wxBORDER_NONE;

    wxDialog::Create( parent, id, title, position, size, style );

    m_listCtrl = new wxMultiColumnListCtrl();
    m_listCtrl->SetItems(items);
    m_listCtrl->Create(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxWANTS_CHARS|wxNO_BORDER);
    m_listCtrl->CalculateLayout();

    if (m_extraNavigationKey != -1)
        m_listCtrl->SetExtraNavigationKey(m_extraNavigationKey);

    if (m_modifierKey != -1)
        m_listCtrl->SetModifierKey(m_modifierKey);

    int borderStyle = wxSIMPLE_BORDER;

    borderStyle = wxBORDER_NONE;
#if defined(__WXMSW__) && wxCHECK_VERSION(2,8,5)
    // borderStyle = wxBORDER_THEME;
#endif

    m_descriptionCtrl = new wxHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(-1, 100), borderStyle);

    // NEW: not on Mac, just for an experiment
#ifndef __WXMAC__
    m_descriptionCtrl->SetHTMLBackgroundColour(GetBackgroundColour());
#endif

#ifdef __WXGTK20__
    int fontSize = 11;
    m_descriptionCtrl->SetStandardFonts(fontSize);
#endif

    wxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(sizer);

    sizer->Add(m_listCtrl, 1, wxALL|wxEXPAND, 10);
    sizer->Add(m_descriptionCtrl, 0, wxALL|wxEXPAND, 10);

    sizer->SetSizeHints(this);

    m_listCtrl->SetFocus();

    Centre(wxBOTH);

    if (m_listCtrl->GetItems().GetItemCount() > 0)
    {
        if (m_listCtrl->GetItems().GetSelection() == -1)
            m_listCtrl->GetItems().SetSelection(0);
        
        m_listCtrl->AdvanceToNextSelectableItem(1);
        
        ShowDescription(m_listCtrl->GetItems().GetSelection());
    }

    return true;
}

void wxSwitcherDialog::Init()
{
    m_listCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_closing = false;
    m_switcherBorderStyle = 0;

    m_modifierKey = -1;
    m_extraNavigationKey = -1;

#if defined(__WXMSW__) && wxUSE_UXTHEME
#if wxCHECK_VERSION(3,0,0)
    if (wxUxThemeIsActive())
#else
    if (wxUxThemeEngine::GetIfActive())
#endif
        m_borderColour = wxColour(49, 106, 197);
    else
#endif
    m_borderColour = *wxBLACK;
}

void wxSwitcherDialog::OnCloseWindow(wxCloseEvent& WXUNUSED(event))
{
    if (m_closing)
        return;

    if (IsModal())
    {
        m_closing = true;

        if (GetSelection() == -1)
            EndModal(wxID_CANCEL);
        else
            EndModal(wxID_OK);
    }
}

// Get the selected item
int wxSwitcherDialog::GetSelection() const
{
    return m_listCtrl->GetItems().GetSelection();
}

void wxSwitcherDialog::OnActivate(wxActivateEvent& event)
{
    if (!event.GetActive())
    {
        if (!m_closing)
        {
            m_closing = true;
            EndModal(wxID_CANCEL);
        }
    }
}

void wxSwitcherDialog::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    if (m_switcherBorderStyle == wxBORDER_SIMPLE)
    {
        dc.SetPen(wxPen(m_borderColour));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);

        wxRect rect(GetClientRect());
        dc.DrawRectangle(rect);

        // Draw border around the HTML control
        rect = m_descriptionCtrl->GetRect();
        rect.Inflate(1,1);
        dc.DrawRectangle(rect);
    }
}

void wxSwitcherDialog::OnSelectItem(wxCommandEvent& event)
{
    if (event.GetId() != m_listCtrl->GetId())
    {
        event.Skip();
        return;
    }

    ShowDescription(event.GetSelection());
}

// Convert a colour to a 6-digit hex string
static wxString ColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}


void wxSwitcherDialog::ShowDescription(int i)
{
    if ((i < 0) || (i >= (int) (m_listCtrl->GetItems().GetCount()-1)))
        return;

    wxSwitcherItem& item = m_listCtrl->GetItems().GetItem(i);

#ifdef __WXMAC__
    //wxColour colour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    wxColour colour = GetBackgroundColour();
#else
    wxColour colour = m_listCtrl->GetItems().GetBackgroundColour();
    if (!colour.Ok())
        colour = GetBackgroundColour();
#endif

    wxString backgroundColourHex = ColourToHexString(colour);

    wxString html;
    html << wxT("<html><body bgcolor=\"#") + backgroundColourHex + wxT("\"");
    html << wxT(" text=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"");
    html << wxT("><b>") + item.GetTitle() + wxT("</b>");

    if (!item.GetDescription().IsEmpty())
    {
        html += wxT("<p>");
        html += item.GetDescription();
    }

    html += wxT("</body></html>");

    m_descriptionCtrl->SetPage(html);
}

void wxSwitcherDialog::SetExtraNavigationKey(int keyCode)
{
    m_extraNavigationKey = keyCode;
    if (m_listCtrl)
        m_listCtrl->SetExtraNavigationKey(keyCode);
}

void wxSwitcherDialog::SetModifierKey(int modifierKey)
{
    m_modifierKey = modifierKey;
    if (m_listCtrl)
        m_listCtrl->SetModifierKey(modifierKey);
}
