///////////////////////////////////////////////////////////////////////////////
// Name:        tabctrl.cpp
// Purpose:     Generic/universal implementation of wxTabCtrl
// Author:      Julian Smart (based on work by Vadim Zeitlin)
// Modified by:
// Created:     2002-11-22
// RCS-ID:      $Id: pxtabctrl.cpp,v 1.4 2007/10/17 12:13:16 anthemion Exp $
// Copyright:   (c) Julian Smart, Vadim Zeitlin
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif


#include "wx/wx.h"

#if 1 // wxUSE_TABCTRL

// #include "wx/tabctrl.h"
#include "wx/imaglist.h"
#include "wx/spinbutt.h"
#include "wx/dcmemory.h"
// #include "wx/generic/tabctrl.h"

#include "pixie/pxtabctrl.h"

#ifdef __WXUNIVERSAL__
#include "wx/univ/renderer.h"
#endif

// ----------------------------------------------------------------------------
// macros
// ----------------------------------------------------------------------------

#define IS_VALID_PAGE(nPage) (((nPage) >= 0) && ((nPage) < GetItemCount()))

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

static const size_t INVALID_PAGE = (size_t)-1;

DEFINE_EVENT_TYPE(pxEVT_COMMAND_TAB_SEL_CHANGED)
DEFINE_EVENT_TYPE(pxEVT_COMMAND_TAB_SEL_CHANGING)

// ----------------------------------------------------------------------------
// private classes
// ----------------------------------------------------------------------------

class wxTabSpinBtn : public wxSpinButton
{
public:
    wxTabSpinBtn(pxTabCtrl *tabCtrl)
        : wxSpinButton(tabCtrl, -1,
                       wxDefaultPosition, wxDefaultSize,
                       tabCtrl->IsVertical() ? wxSP_VERTICAL : wxSP_HORIZONTAL)
    {
        m_tabCtrl = tabCtrl;
    }

protected:
    void OnSpin(wxSpinEvent& event)
    {
#ifdef __WXUNIVERSAL__
        m_tabCtrl->PerformAction(wxACTION_TABCTRL_GOTO, event.GetPosition());
#else
        m_tabCtrl->ChangeItem((int)event.GetPosition());
#endif
    }

private:
    pxTabCtrl *m_tabCtrl;

    DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(wxTabSpinBtn, wxSpinButton)
    EVT_SPIN(-1, wxTabSpinBtn::OnSpin)
END_EVENT_TABLE()

// ============================================================================
// implementation
// ============================================================================

IMPLEMENT_DYNAMIC_CLASS(pxTabCtrl, wxControl)

IMPLEMENT_DYNAMIC_CLASS(pxTabCtrlEvent, wxNotifyEvent)

BEGIN_EVENT_TABLE(pxTabCtrl, wxControl)
#ifndef __WXUNIVERSAL__
    EVT_LEFT_DOWN(pxTabCtrl::OnLeftDown)
    EVT_PAINT(pxTabCtrl::OnPaint)
#endif
END_EVENT_TABLE()


// ----------------------------------------------------------------------------
// pxTabCtrl creation
// ----------------------------------------------------------------------------

void pxTabCtrl::Init()
{
    m_sel = INVALID_PAGE;
    m_imageList = NULL;
    m_ownsImageList = FALSE;

    m_heightTab =
    m_widthMax = 0;

    m_firstVisible =
    m_lastVisible =
    m_lastFullyVisible = 0;

    m_offset = 0;

    m_spinbtn = NULL;
}

bool pxTabCtrl::Create(wxWindow *parent,
                        wxWindowID id,
                        const wxPoint& pos,
                        const wxSize& size,
                        long style,
                        const wxString& name)
{
    if ( !wxControl::Create(parent, id, pos, size, style,
                            wxDefaultValidator, name) )
        return FALSE;

#ifdef __WXUNIVERSAL__
    m_sizePad = GetRenderer()->GetTabPadding();
#else
    m_sizePad = GetTabPadding();
#endif

    SetInitialSize(size);

#ifdef __WXUNIVERSAL__
    CreateInputHandler(wxINP_HANDLER_NOTEBOOK);
#endif

    return TRUE;
}

wxSize pxTabCtrl::DoGetBestSize() const
{
    wxSize size;
    if (GetItemCount() == 0)
    {
        wxSize windowSize = GetClientSize();

        size.y = CalcTabSize(-1).y + 4;
        size.x = windowSize.x;
    }
    else
    {
        wxRect rectTabs = GetAllTabsRect();
        size.x = rectTabs.GetWidth();
        size.y = rectTabs.GetBottom() + 1;
    }

    return size;
}

// ----------------------------------------------------------------------------
// pxTabCtrl page titles and images
// ----------------------------------------------------------------------------

wxString pxTabCtrl::GetItemText(int nPage) const
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), wxEmptyString, _T("invalid tab control page") );

    return m_titles[nPage];
}

bool pxTabCtrl::SetItemText(int nPage, const wxString& strText)
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), FALSE, _T("invalid tab control page") );

    if ( strText != m_titles[nPage] )
    {
//        m_accels[nPage] = FindAccelIndex(strText, &m_titles[nPage]);
        m_titles[nPage] = strText;

        if ( FixedSizeTabs() )
        {
            // it's enough to just reresh this one
            RefreshTab(nPage);
        }
        else // var width tabs
        {
            // we need to resize the tab to fit the new string
            ResizeTab(nPage);
        }
    }

    return TRUE;
}

int pxTabCtrl::GetItemImage(int nPage) const
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), -1, _T("invalid tab control page") );

    return m_images[nPage];
}

bool pxTabCtrl::SetItemImage(int nPage, int nImage)
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), FALSE, _T("invalid tab control page") );

    wxCHECK_MSG( m_imageList && nImage < m_imageList->GetImageCount(), FALSE,
                 _T("invalid image index in SetItemImage()") );

    if ( nImage != m_images[nPage] )
    {
        // if the item didn't have an icon before or, on the contrary, did have
        // it but has lost it now, its size will change - but if the icon just
        // changes, it won't
        bool tabSizeChanges = nImage == -1 || m_images[nPage] == -1;
        m_images[nPage] = nImage;

        if ( tabSizeChanges )
            RefreshAllTabs();
        else
            RefreshTab(nPage);
    }

    return TRUE;
}

pxTabCtrl::~pxTabCtrl()
{
    if ( m_ownsImageList )
    {
        // may be NULL, ok
        delete m_imageList;
    }
}

// ----------------------------------------------------------------------------
// pxTabCtrl page switching
// ----------------------------------------------------------------------------

int pxTabCtrl::SetSelection(int nPage)
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), -1, _T("invalid tab control page") );

    if ( (size_t)nPage == m_sel )
    {
        // don't do anything if there is nothing to do
        return m_sel;
    }

    // we need to change m_sel first, before calling RefreshTab() below as
    // otherwise the previously selected tab wouldn't be redrawn properly under
    // wxGTK which calls Refresh() immediately and not during the next event
    // loop iteration as wxMSW does and as it should
    size_t selOld = m_sel;

    m_sel = nPage;

    if ( selOld != INVALID_PAGE )
    {
        RefreshTab(selOld, TRUE /* this tab was selected */);

//        m_pages[selOld]->Hide();
    }

    if ( m_sel != INVALID_PAGE ) // this is impossible - but test nevertheless
    {
        if ( HasSpinBtn() )
        {
            // keep it in sync
            m_spinbtn->SetValue(m_sel);
        }

        if ( m_sel < m_firstVisible )
        {
            // selection is to the left of visible part of tabs
            ScrollTo(m_sel);
        }
        else if ( m_sel > m_lastFullyVisible )
        {
            // selection is to the right of visible part of tabs
            ScrollLastTo(m_sel);
        }
        else // we already see this tab
        {
            // no need to scroll
            RefreshTab(m_sel);
        }
#if 0
        m_pages[m_sel]->SetSize(GetPageRect());
        m_pages[m_sel]->Show();
#endif
    }

    return selOld;
}

void pxTabCtrl::ChangeItem(int nPage)
{
    wxCHECK_RET( IS_VALID_PAGE(nPage), _T("invalid tab control page") );

    if ( (size_t)nPage == m_sel )
    {
        // nothing to do
        return;
    }

    pxTabCtrlEvent event(pxEVT_COMMAND_TAB_SEL_CHANGING, m_windowId);
    event.SetSelection(nPage);
    event.SetOldSelection(m_sel);
    event.SetEventObject(this);
    if ( GetEventHandler()->ProcessEvent(event) && !event.IsAllowed() )
    {
        // program doesn't allow the page change
        return;
    }

    SetSelection(nPage);

    event.SetEventType(pxEVT_COMMAND_TAB_SEL_CHANGED);
    GetEventHandler()->ProcessEvent(event);
}

int pxTabCtrl::GetNextPage(bool forward) const
{
    int nPage;

    int nMax = GetItemCount();
    if ( nMax-- ) // decrement it to get the last valid index
    {
        int nSel = GetSelection();

        // change selection wrapping if it becomes invalid
        nPage = forward ? nSel == nMax ? 0
                                       : nSel + 1
                        : nSel == 0 ? nMax
                                    : nSel - 1;
    }
    else // notebook is empty, no next page
    {
        nPage = -1;
    }

    return nPage;
}

// ----------------------------------------------------------------------------
// pxTabCtrl pages adding/deleting
// ----------------------------------------------------------------------------

bool pxTabCtrl::InsertItem(int nPage, const wxString& strText, int imageId, void* WXUNUSED(data))
{
    // FIXME: implement client data storage

    int nPages = GetItemCount();
    wxCHECK_MSG( nPage == nPages || IS_VALID_PAGE(nPage), FALSE,
                 _T("invalid tab control page in InsertPage()") );

    // modify the data
//    m_pages.Insert(pPage, nPage);

    wxString label = strText;
//    m_accels.Insert(FindAccelIndex(strText, &label), nPage);
    m_titles.Insert(label, nPage);

    m_images.Insert(imageId, nPage);

    // cache the tab geometry here
    wxSize sizeTab = CalcTabSize(nPage);

    if ( sizeTab.y > m_heightTab )
        m_heightTab = sizeTab.y;

    if ( FixedSizeTabs() && sizeTab.x > m_widthMax )
        m_widthMax = sizeTab.x;

    m_widths.Insert(sizeTab.x, nPage);

    // spin button may appear if we didn't have it before - but even if we did,
    // its range should change, so update it unconditionally
    UpdateSpinBtn();

    bool bSelect = FALSE;

    // if the tab has just appeared, we have to relayout everything, otherwise
    // it's enough to just redraw the tabs
    if ( nPages == 0 )
    {
        // always select the first tab to have at least some selection
        bSelect = TRUE;

        Relayout();
    }
    else // not the first tab
    {
        RefreshAllTabs();
    }

    if ( bSelect )
    {
        SetSelection(nPage);
    }

    return TRUE;
}

bool pxTabCtrl::DeleteAllItems()
{
    m_titles.Clear();
    m_images.Clear();
//    m_accels.Clear();
    m_widths.Clear();

    // it is not valid any longer
    m_sel = INVALID_PAGE;

    // spin button is not needed any more
    UpdateSpinBtn();

    Relayout();

    return TRUE;
}

bool pxTabCtrl::DeleteItem(int nPage)
{
    wxCHECK_MSG( IS_VALID_PAGE(nPage), FALSE, _T("invalid tab control page") );

    m_titles.RemoveAt(nPage);
//    m_accels.RemoveAt(nPage);
    m_widths.RemoveAt(nPage);
    m_images.RemoveAt(nPage);

    // the spin button might not be needed any more
    // 2002-08-12 'if' commented out by JACS on behalf
    // of Hans Van Leemputten <Hansvl@softhome.net> who
    // points out that UpdateSpinBtn should always be called,
    // to ensure m_lastVisible is up to date.
    // if ( HasSpinBtn() )
    {
        UpdateSpinBtn();
    }

    int count = GetItemCount();
    if ( count )
    {
        if ( m_sel == (size_t)nPage )
        {
            // avoid sending event to this page which doesn't exist in the
            // tab control any more
            m_sel = INVALID_PAGE;

            SetSelection(nPage == count ? nPage - 1 : nPage);
        }
        else if ( m_sel > (size_t)nPage )
        {
            // no need to change selection, just adjust the index
            m_sel--;
        }
    }
    else // no more tabs left
    {
        m_sel = INVALID_PAGE;
    }

    // have to refresh everything
    Relayout();

    return TRUE;
}

// ----------------------------------------------------------------------------
// pxTabCtrl drawing
// ----------------------------------------------------------------------------

void pxTabCtrl::RefreshCurrent()
{
    if ( m_sel != INVALID_PAGE )
    {
        RefreshTab(m_sel);
    }
}

void pxTabCtrl::RefreshTab(int page, bool forceSelected)
{
    wxCHECK_RET( IS_VALID_PAGE(page), _T("invalid tab control page") );

    wxRect rect = GetTabRect(page);
    if ( forceSelected || ((size_t)page == m_sel) )
    {
#ifdef __WXUNIVERSAL__
        const wxSize indent = GetRenderer()->GetTabIndent();
#else
        const wxSize indent = GetTabIndent();
#endif
        rect.Inflate(indent.x, indent.y);
    }

    RefreshRect(rect);
}

void pxTabCtrl::RefreshAllTabs()
{
    wxRect rect = GetAllTabsRect();
    // Unfortunately we have to add a bit
    // or the white line won't get refreshed
    rect.height += 1;
    if ( rect.width || rect.height )
    {
        RefreshRect(rect);
    }
    //else: we don't have tabs at all
}

void pxTabCtrl::DoDrawTab(wxDC& dc, const wxRect& rect, size_t n)
{
    wxBitmap bmp;
    if ( HasImage(n) )
    {
        int image = m_images[n];

        // Not needed now that wxGenericImageList is being
        // used for wxUniversal under MSW
        // Needed now???
#if defined(__WXMSW__) && !defined(__WXUNIVERSAL__)
        int w, h;
        m_imageList->GetSize(n, w, h);
        bmp.Create(w, h);
        wxMemoryDC dc;
        dc.SelectObject(bmp);
        dc.SetBackground(wxBrush(GetBackgroundColour(), wxBRUSHSTYLE_SOLID));
        m_imageList->Draw(image, dc, 0, 0, wxIMAGELIST_DRAW_NORMAL, TRUE);
        dc.SelectObject(wxNullBitmap);
#else
#if wxCHECK_VERSION(2,5,5)
        bmp = m_imageList->GetBitmap(image);
#else
        bmp = *m_imageList->GetBitmap(image);
#endif
#endif
    }

    int flags = 0;
    if ( n == m_sel )
    {
        flags |= wxCONTROL_SELECTED;

        // We don't have a concept of focused tab
        // at present in wxTabCtrl.
#if 0
#ifdef __WXUNIVERSAL__
        if ( IsFocused() )
#else
        if ( FindFocus() == this )
#endif
            flags |= wxCONTROL_FOCUSED;
#endif
    }

#ifdef __WXUNIVERSAL__
    GetRenderer()->DrawTab
                   (
                     dc,
                     rect,
                     GetTabOrientation(),
                     m_titles[n],
                     bmp,
                     flags,
                     /* m_accels[n] */ -1
                   );
#else
    DrawTab
                   (
                     dc,
                     rect,
                     GetTabOrientation(),
                     m_titles[n],
                     bmp,
                     flags,
                     /* m_accels[n] */ -1
                   );
#endif
}

#ifdef __WXUNIVERSAL__
void pxTabCtrl::DoDraw(wxControlRenderer *renderer)
{
    wxDC& dc = renderer->GetDC();
#else
void pxTabCtrl::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
#endif
    dc.SetFont(GetFont());
    dc.SetTextForeground(GetForegroundColour());

    DrawTabBorder(dc);

#ifdef __WXUNIVERSAL__
    // redraw the border - it's simpler to always do it instead of checking
    // whether this needs to be done
//    GetRenderer()->DrawBorder(dc, wxBORDER_RAISED, GetPagePart());
#else
//    DrawBorder(dc, wxBORDER_RAISED, GetPagePart());
#endif

    // avoid overwriting the spin button
    if ( HasSpinBtn() )
    {
        wxRect rectTabs = GetAllTabsRect();
        wxSize sizeSpinBtn = m_spinbtn->GetSize();

        if ( IsVertical() )
            rectTabs.height -= sizeSpinBtn.y;
        else
            rectTabs.width -= sizeSpinBtn.x;

        dc.SetClippingRegion(rectTabs);
    }

    wxRect rect = GetTabsPart();
    bool isVertical = IsVertical();

    wxRect rectSel;
    for ( size_t n = m_firstVisible; n < m_lastVisible; n++ )
    {
        GetTabSize(n, &rect.width, &rect.height);

        if ( n == m_sel )
        {
            // don't redraw it now as this tab has to be drawn over the other
            // ones as it takes more place and spills over to them
            rectSel = rect;
        }
        else // not selected tab
        {
            // unfortunately we can't do this because the selected tab hangs
            // over its neighbours and so we might need to refresh more tabs -
            // of course, we could still avoid rereshing some of them with more
            // complicated checks, but it doesn't seem too bad to refresh all
            // of them, I still don't see flicker, so leaving as is for now

            //if ( rectUpdate.Intersects(rect) )
            {
                DoDrawTab(dc, rect, n);
            }
            //else: doesn't need to be refreshed
        }

        // move the rect to the next tab
        if ( isVertical )
            rect.y += rect.height;
        else
            rect.x += rect.width;
    }

    // now redraw the selected tab
    if ( rectSel.width )
    {
        DoDrawTab(dc, rectSel, m_sel);
    }
    dc.DestroyClippingRegion();
}

void pxTabCtrl::DrawTabBorder(wxDC& dc)
{
    if (GetItemCount() == 0)
        return;

    wxColour colHighlight = wxSystemSettings::GetColour(wxSYS_COLOUR_3DHIGHLIGHT);
    wxPen penHighlight(colHighlight, 1, wxPENSTYLE_SOLID);

    wxSize sz = GetClientSize();
    wxRect rectTabs = GetAllTabsRect();
    dc.SetPen(penHighlight);

    dc.DrawLine(rectTabs.GetLeft(), rectTabs.GetBottom() + 1,
        sz.x, rectTabs.GetBottom() + 1);
}


// ----------------------------------------------------------------------------
// pxTabCtrl geometry
// ----------------------------------------------------------------------------

int pxTabCtrl::HitTest(const wxPoint& pt) const
{
    // first check that it is in this window at all
    if ( !GetClientRect().Contains(pt) )
    {
        return -1;
    }

    wxRect rectTabs = GetAllTabsRect();

    switch ( GetTabOrientation() )
    {
        default:
            wxFAIL_MSG(_T("unknown tab orientation"));
            // fall through

        case wxTOP:
            if ( pt.y > rectTabs.GetBottom() )
                return -1;
            break;

        case wxBOTTOM:
            if ( pt.y < rectTabs.y )
                return -1;
            break;

        case wxLEFT:
            if ( pt.x > rectTabs.GetRight() )
                return -1;
            break;

        case wxRIGHT:
            if ( pt.x < rectTabs.x )
                return -1;
            break;
    }

    for ( size_t n = m_firstVisible; n < m_lastVisible; n++ )
    {
        GetTabSize(n, &rectTabs.width, &rectTabs.height);

        if ( rectTabs.Contains(pt) )
            return n;

        // move the rectTabs to the next tab
        if ( IsVertical() )
            rectTabs.y += rectTabs.height;
        else
            rectTabs.x += rectTabs.width;
    }

    return -1;
}

bool pxTabCtrl::IsVertical() const
{
    wxDirection dir = GetTabOrientation();

    return dir == wxLEFT || dir == wxRIGHT;
}

wxDirection pxTabCtrl::GetTabOrientation() const
{
    long style = GetWindowStyle();
    if ( style & wxTC_BOTTOM )
        return wxBOTTOM;
    else if ( style & wxTC_RIGHT )
        return wxRIGHT;
    else if ( style & wxTC_LEFT )
        return wxLEFT;

    // wxTC_TOP == 0 so we don't have to test for it
    return wxTOP;
}

wxRect pxTabCtrl::GetTabRect(int page) const
{
    wxRect rect;
    wxCHECK_MSG( IS_VALID_PAGE(page), rect, _T("invalid tab control page") );

    // calc the size of this tab and of the preceding ones
    wxCoord widthThis, widthBefore;
    if ( FixedSizeTabs() )
    {
        widthThis = m_widthMax;
        widthBefore = page*m_widthMax;
    }
    else
    {
        widthBefore = 0;
        for ( int n = 0; n < page; n++ )
        {
            widthBefore += m_widths[n];
        }

        widthThis = m_widths[page];
    }

    rect = GetTabsPart();
    if ( IsVertical() )
    {
        rect.y += widthBefore - m_offset;
        rect.height = widthThis;
    }
    else // horz
    {
        rect.x += widthBefore - m_offset;
        rect.width = widthThis;
    }

    return rect;
}

wxRect pxTabCtrl::GetAllTabsRect() const
{
    wxRect rect;

    if ( GetItemCount() )
    {
#ifdef __WXUNIVERSAL__
        const wxSize indent = GetRenderer()->GetTabIndent();
#else
        const wxSize indent = GetTabIndent();
#endif
        wxSize size = GetClientSize();

        if ( IsVertical() )
        {
            rect.width = m_heightTab + indent.x;
            rect.x = GetTabOrientation() == wxLEFT ? 0 : size.x - rect.width;
            rect.y = 0;
            rect.height = size.y;
        }
        else // horz
        {
            rect.x = 0;
            rect.width = size.x;
            rect.height = m_heightTab + indent.y;
            rect.y = GetTabOrientation() == wxTOP ? 0 : size.y - rect.height;
        }
    }
    //else: no pages

    return rect;
}

wxRect pxTabCtrl::GetTabsPart() const
{
    wxRect rect = GetAllTabsRect();

    wxDirection dir = GetTabOrientation();

#ifdef __WXUNIVERSAL__
    const wxSize indent = GetRenderer()->GetTabIndent();
#else
    const wxSize indent = GetTabIndent();
#endif

    if ( IsVertical() )
    {
        rect.x += indent.y;
        rect.y += indent.x;
    }
    else // horz
    {
        rect.x += indent.x;
        if ( dir == wxTOP )
        {
            rect.y += indent.y;
            rect.height -= indent.y;
        }
        else // wxBOTTOM
        {
            rect.height -= indent.y;
        }
    }

    return rect;
}

void pxTabCtrl::GetTabSize(int page, wxCoord *w, wxCoord *h) const
{
    wxCHECK_RET( w && h, _T("NULL pointer in GetTabSize") );

    if ( IsVertical() )
    {
        // width and height have inverted meaning
        wxCoord *tmp = w;
        w = h;
        h = tmp;
    }

    // height is always fixed
    *h = m_heightTab;

    // width may also be fixed and be the same for all tabs
    *w = GetTabWidth(page);
}

void pxTabCtrl::SetItemSize(const wxSize& sz)
{
    wxCHECK_RET( FixedSizeTabs(), _T("SetItemSize() ignored") );

    if ( IsVertical() )
    {
        m_heightTab = sz.x;
        m_widthMax = sz.y;
    }
    else // horz
    {
        m_widthMax = sz.x;
        m_heightTab = sz.y;
    }
}

wxSize pxTabCtrl::CalcTabSize(int page) const
{
    // NB: don't use m_widthMax, m_heightTab or m_widths here because this
    //     method is called to calculate them

    wxSize size;

    wxCHECK_MSG( (page == -1 || IS_VALID_PAGE(page)), size, _T("invalid tab control page") );

    if (page == -1)
        GetTextExtent(wxT("X"), &size.x, &size.y);
    else
        GetTextExtent(m_titles[page], &size.x, &size.y);

    if ( page != -1 && HasImage(page) )
    {
        wxSize sizeImage;
        m_imageList->GetSize(m_images[page], sizeImage.x, sizeImage.y);

        size.x += sizeImage.x + 5; // FIXME: hard coded margin

        if ( sizeImage.y > size.y )
            size.y = sizeImage.y;
    }

    size.x += 2*m_sizePad.x;
    size.y += 2*m_sizePad.y;

    return size;
}

void pxTabCtrl::ResizeTab(int page)
{
    wxSize sizeTab = CalcTabSize(page);

    // we only need full relayout if the page size changes
    bool needsRelayout = FALSE;

    if ( IsVertical() )
    {
        // swap coordinates
        wxCoord tmp = sizeTab.x;
        sizeTab.x = sizeTab.y;
        sizeTab.y = tmp;
    }

    if ( sizeTab.y > m_heightTab )
    {
        needsRelayout = TRUE;

        m_heightTab = sizeTab.y;
    }

    m_widths[page] = sizeTab.x;

    if ( sizeTab.x > m_widthMax )
        m_widthMax = sizeTab.x;

    // the total of the tabs has changed too
    UpdateSpinBtn();

    if ( needsRelayout )
        Relayout();
    else
        RefreshAllTabs();
}

void pxTabCtrl::SetPadding(const wxSize& padding)
{
    if ( padding != m_sizePad )
    {
        m_sizePad = padding;

        Relayout();
    }
}

void pxTabCtrl::Relayout()
{
    if ( GetItemCount() )
    {
        {
            wxClientDC dc(this);
            DrawTabBorder(dc);
        }

        RefreshAllTabs();

        UpdateSpinBtn();

        if ( m_sel != INVALID_PAGE )
        {
#if 0
            // resize the currently shown page
            wxRect rectPage = GetPageRect();

            m_pages[m_sel]->SetSize(rectPage);
#endif

            // also scroll it into view if needed (note that m_lastVisible
            // was updated by the call to UpdateSpinBtn() above, this is why it
            // is needed here)
            if ( HasSpinBtn() )
            {
                if ( m_sel < m_firstVisible )
                {
                    // selection is to the left of visible part of tabs
                    ScrollTo(m_sel);
                }
                else if ( m_sel > m_lastFullyVisible )
                {
                    // selection is to the right of visible part of tabs
                    ScrollLastTo(m_sel);
                }
            }
        }
    }
    else // we have no pages
    {
        // just refresh everything
        Refresh();
    }
}

#if 0
wxRect pxTabCtrl::GetPagePart() const
{
    wxRect rectPage = GetClientRect();

    if ( GetItemCount() )
    {
        wxRect rectTabs = GetAllTabsRect();
        wxDirection dir = GetTabOrientation();
        if ( IsVertical() )
        {
            rectPage.width -= rectTabs.width;
            if ( dir == wxLEFT )
                rectPage.x += rectTabs.width;
        }
        else // horz
        {
            rectPage.height -= rectTabs.height;
            if ( dir == wxTOP )
                rectPage.y += rectTabs.height;
        }
    }
    //else: no pages at all

    return rectPage;
}

wxRect pxTabCtrl::GetPageRect() const
{
    wxRect rect = GetPagePart();

    // leave space for the border
    wxRect rectBorder = GetRenderer()->GetBorderDimensions(wxBORDER_RAISED);

    // FIXME: hardcoded +2!
    rect.Inflate(-(rectBorder.x + rectBorder.width + 2),
                 -(rectBorder.y + rectBorder.height + 2));

    return rect;
}

wxSize pxTabCtrl::GetSizeForPage(const wxSize& size) const
{
    wxSize sizeNb = size;
    wxRect rect = GetAllTabsRect();
    if ( IsVertical() )
        sizeNb.x += rect.width;
    else
        sizeNb.y += rect.height;

    return sizeNb;
}

void pxTabCtrl::SetPageSize(const wxSize& size)
{
    SetClientSize(GetSizeForPage(size));
}

wxSize pxTabCtrl::CalcSizeFromPage(const wxSize& sizePage)
{
    return AdjustSize(GetSizeForPage(sizePage));
}
#endif

// ----------------------------------------------------------------------------
// pxTabCtrl spin button
// ----------------------------------------------------------------------------

bool pxTabCtrl::HasSpinBtn() const
{
    return m_spinbtn && m_spinbtn->IsShown();
}

void pxTabCtrl::CalcLastVisibleTab()
{
    bool isVertical = IsVertical();

    wxCoord width = GetClientSize().x;

    wxRect rect = GetTabsPart();

    size_t count = GetItemCount();

    wxCoord widthLast = 0;
    size_t n;
    for ( n = m_firstVisible; n < count; n++ )
    {
        GetTabSize(n, &rect.width, &rect.height);
        if ( rect.GetRight() > width )
        {
            break;
        }

        // remember it to use below
        widthLast = rect.GetRight();

        // move the rect to the next tab
        if ( isVertical )
            rect.y += rect.height;
        else
            rect.x += rect.width;
    }

    if ( n == m_firstVisible )
    {
        // even the first tab isn't fully visible - but still pretend it is as
        // we have to show something
        m_lastFullyVisible = m_firstVisible;
    }
    else // more than one tab visible
    {
        m_lastFullyVisible = n - 1;

        // but is it really fully visible? it shouldn't overlap with the spin
        // button if it is present (again, even if the first button does
        // overlap with it, we pretend that it doesn't as there is not much
        // else we can do)
        if ( (m_lastFullyVisible > m_firstVisible) && HasSpinBtn() )
        {
            // adjust width to be the width before the spin button
            wxSize sizeSpinBtn = m_spinbtn->GetSize();
            if ( IsVertical() )
                width -= sizeSpinBtn.y;
            else
                width -= sizeSpinBtn.x;

            if ( widthLast > width )
            {
                // the last button overlaps with spin button, so take he
                // previous one
                m_lastFullyVisible--;
            }
        }
    }

    if ( n == count )
    {
        // everything is visible
        m_lastVisible = n;
    }
    else
    {
        // this tab is still (partially) visible, so m_lastVisible is the
        // next tab (remember, this is "exclusive" last)
        m_lastVisible = n + 1;

    }
}

void pxTabCtrl::UpdateSpinBtn()
{
    // first decide if we need a spin button
    bool allTabsShown;

    size_t count = (size_t)GetItemCount();
    if ( count == 0 )
    {
        // this case is special, get rid of it immediately: everything is
        // visible and we don't need any spin buttons
        allTabsShown = TRUE;

        // have to reset them manually as we don't call CalcLastVisibleTab()
        m_firstVisible =
        m_lastVisible =
        m_lastFullyVisible = 0;
    }
    else
    {
        CalcLastVisibleTab();

        // if all tabs after the first visible one are shown, it doesn't yet
        // mean that all tabs are shown - so we go backwards until we arrive to
        // the beginning (then all tabs are indeed shown) or find a tab such
        // that not all tabs after it are shown
        while ( (m_lastFullyVisible == count - 1) && (m_firstVisible > 0) )
        {
            // this is equivalent to ScrollTo(m_firstVisible - 1) but more
            // efficient
            m_offset -= GetTabWidth(m_firstVisible--);

            // reclaculate after m_firstVisible change
            CalcLastVisibleTab();
        }

        allTabsShown = m_lastFullyVisible == count - 1;
    }

    if ( !allTabsShown )
    {
        if ( !m_spinbtn )
        {
            // create it once only
            m_spinbtn = new wxTabSpinBtn(this);

            // set the correct value to keep it in sync
            m_spinbtn->SetValue(m_sel);
        }

        // position it correctly
        PositionSpinBtn();

        // and show it
        m_spinbtn->Show();

        // also set/update the range
        m_spinbtn->SetRange(0, count - 1);

        // update m_lastFullyVisible once again as it might have changed
        // because the spin button appeared
        //
        // FIXME: might do it more efficiently
        CalcLastVisibleTab();
    }
    else // all tabs are visible, we don't need spin button
    {
        // Note: we may need to add the following line to
        // wxUniv's wxNotebook, otherwise the offset can hang around
        // and cause display problems.
        m_offset = 0;

        if ( m_spinbtn )
        {
            m_spinbtn->Hide();
            //m_spinbtn->SetSize(5000, 100, -1, -1);
        }
    }
}

void pxTabCtrl::PositionSpinBtn()
{
    if ( !m_spinbtn )
        return;

    wxCoord wBtn, hBtn;
    m_spinbtn->GetSize(&wBtn, &hBtn);

    wxRect rectTabs = GetAllTabsRect();

    wxCoord x, y;
    switch ( GetTabOrientation() )
    {
        default:
            wxFAIL_MSG(_T("unknown tab orientation"));
            // fall through

        case wxTOP:
            x = rectTabs.GetRight() - wBtn;
            y = rectTabs.GetBottom() - hBtn;
            break;

        case wxBOTTOM:
            x = rectTabs.GetRight() - wBtn;
            y = rectTabs.GetTop();
            break;

        case wxLEFT:
            x = rectTabs.GetRight() - wBtn;
            y = rectTabs.GetBottom() - hBtn;
            break;

        case wxRIGHT:
            x = rectTabs.GetLeft();
            y = rectTabs.GetBottom() - hBtn;
            break;
    }

    m_spinbtn->Move(x, y);
}

// ----------------------------------------------------------------------------
// pxTabCtrl scrolling
// ----------------------------------------------------------------------------

void pxTabCtrl::ScrollTo(int page)
{
    wxCHECK_RET( IS_VALID_PAGE(page), _T("invalid tab control page") );

    // set the first visible tab and offset (easy)
    m_firstVisible = (size_t)page;
    m_offset = 0;
    for ( size_t n = 0; n < m_firstVisible; n++ )
    {
        m_offset += GetTabWidth(n);
    }

    // find the last visible tab too
    CalcLastVisibleTab();

    RefreshAllTabs();
}

void pxTabCtrl::ScrollLastTo(int page)
{
    wxCHECK_RET( IS_VALID_PAGE(page), _T("invalid tab control page") );

    // go backwards until we find the first tab which can be made visible
    // without hiding the given one
    wxSize size = GetClientSize();
    wxCoord widthAll = IsVertical() ? size.y : size.x,
            widthTabs = GetTabWidth(page);

    // the total width is less than the width of the window if we have the spin
    // button
    if ( HasSpinBtn() )
    {
        wxSize sizeSpinBtn = m_spinbtn->GetSize();
        if ( IsVertical() )
            widthAll -= sizeSpinBtn.y;
        else
            widthAll -= sizeSpinBtn.x;
    }

    m_firstVisible = page;
    while ( (m_firstVisible > 0) && (widthTabs <= widthAll) )
    {
        widthTabs += GetTabWidth(--m_firstVisible);
    }

    if ( widthTabs > widthAll )
    {
        // take one step back (that it is forward) if we can
        if ( m_firstVisible < (size_t)GetItemCount() - 1 )
            m_firstVisible++;
    }

    // go to it
    ScrollTo(m_firstVisible);

    // consistency check: the page we were asked to show should be shown
    wxASSERT_MSG( (size_t)page < m_lastVisible, _T("bug in ScrollLastTo") );
}

// ----------------------------------------------------------------------------
// pxTabCtrl sizing/moving
// ----------------------------------------------------------------------------

wxSize pxTabCtrl::DoGetBestClientSize() const
{
    // calculate the max page size
    wxSize size(0, 0);

    // TODO: leave a small margin under the tabs?

#if 0
    size_t count = GetItemCount();
    if ( count )
    {
        for ( size_t n = 0; n < count; n++ )
        {
            wxSize sizePage = m_pages[n]->GetSize();

            if ( size.x < sizePage.x )
                size.x = sizePage.x;
            if ( size.y < sizePage.y )
                size.y = sizePage.y;
        }
    }
    else // no pages
    {
        // use some arbitrary default size
        size.x =
        size.y = 100;
    }
#endif

    wxSize sizeNb = size;
    wxRect rect = GetAllTabsRect();
    if ( IsVertical() )
        sizeNb.x += rect.width;
    else
        sizeNb.y += rect.height;

    return sizeNb;
}

void pxTabCtrl::DoMoveWindow(int x, int y, int width, int height)
{
    wxControl::DoMoveWindow(x, y, width, height);

    // move the spin ctrl too (NOP if it doesn't exist)
    PositionSpinBtn();
}

void pxTabCtrl::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxSize old_client_size = GetClientSize();

    wxControl::DoSetSize(x, y, width, height, sizeFlags);

    wxSize new_client_size = GetClientSize();

    if (old_client_size != wxSize(width, height))
        Relayout();
}

// ----------------------------------------------------------------------------
// image list
// ----------------------------------------------------------------------------

void pxTabCtrl::SetImageList(wxImageList* imageList)
{
    if ( m_ownsImageList )
    {
        // may be NULL, ok
        delete m_imageList;

        m_ownsImageList = FALSE;
    }

    m_imageList = imageList;
}

void pxTabCtrl::AssignImageList(wxImageList* imageList)
{
    SetImageList(imageList);
    m_ownsImageList = TRUE;
}


#ifdef __WXUNIVERSAL__

// ----------------------------------------------------------------------------
// pxTabCtrl input processing
// ----------------------------------------------------------------------------

bool pxTabCtrl::PerformAction(const wxControlAction& action,
                               long numArg,
                               const wxString& strArg)
{
    if ( action == wxACTION_TABCTRL_NEXT )
        ChangeItem(GetNextPage(TRUE));
    else if ( action == wxACTION_TABCTRL_PREV )
        ChangeItem(GetNextPage(FALSE));
    else if ( action == wxACTION_TABCTRL_GOTO )
        ChangeItem((int)numArg);
    else
        return wxControl::PerformAction(action, numArg, strArg);

    return TRUE;
}

// ----------------------------------------------------------------------------
// pxTabCtrlInputHandler
// ----------------------------------------------------------------------------

pxTabCtrlInputHandler::pxTabCtrlInputHandler(wxInputHandler *inphand)
                     : wxStdInputHandler(inphand)
{
}

bool pxTabCtrlInputHandler::HandleKey(wxInputConsumer *consumer,
                                      const wxKeyEvent& event,
                                      bool pressed)
{
    // ignore the key releases
    if ( pressed )
    {
        pxTabCtrl *notebook = wxStaticCast(consumer->GetInputWindow(), pxTabCtrl);

        int page = 0;
        wxControlAction action;
        switch ( event.GetKeyCode() )
        {
            case WXK_UP:
                if ( notebook->IsVertical() )
                    action = wxACTION_TABCTRL_PREV;
                break;

            case WXK_LEFT:
                if ( !notebook->IsVertical() )
                    action = wxACTION_TABCTRL_PREV;
                break;

            case WXK_DOWN:
                if ( notebook->IsVertical() )
                    action = wxACTION_TABCTRL_NEXT;
                break;

            case WXK_RIGHT:
                if ( !notebook->IsVertical() )
                    action = wxACTION_TABCTRL_NEXT;
                break;

            case WXK_HOME:
                action = wxACTION_TABCTRL_GOTO;
                // page = 0; -- already has this value
                break;

            case WXK_END:
                action = wxACTION_TABCTRL_GOTO;
                page = notebook->GetItemCount() - 1;
                break;
        }

        if ( !!action )
        {
            return consumer->PerformAction(action, page);
        }
    }

    return wxStdInputHandler::HandleKey(consumer, event, pressed);
}

bool pxTabCtrlInputHandler::HandleMouse(wxInputConsumer *consumer,
                                        const wxMouseEvent& event)
{
    if ( event.ButtonDown(1) )
    {
        pxTabCtrl *notebook = wxStaticCast(consumer->GetInputWindow(), pxTabCtrl);
        int page = notebook->HitTest(event.GetPosition());
        if ( page != -1 )
        {
            consumer->PerformAction(wxACTION_TABCTRL_GOTO, page);

            return FALSE;
        }
    }

    return wxStdInputHandler::HandleMouse(consumer, event);
}

bool pxTabCtrlInputHandler::HandleMouseMove(wxInputConsumer *consumer,
                                            const wxMouseEvent& event)
{
    return wxStdInputHandler::HandleMouseMove(consumer, event);
}

bool pxTabCtrlInputHandler::HandleFocus(wxInputConsumer *consumer,
                                        const wxFocusEvent& event)
{
    HandleFocusChange(consumer);

    return FALSE;
}

bool pxTabCtrlInputHandler::HandleActivation(wxInputConsumer *consumer,
                                             bool WXUNUSED(activated))
{
    // we react to the focus change in the same way as to the [de]activation
    HandleFocusChange(consumer);

    return FALSE;
}

void pxTabCtrlInputHandler::HandleFocusChange(wxInputConsumer *consumer)
{
    pxTabCtrl *notebook = wxStaticCast(consumer->GetInputWindow(), pxTabCtrl);
    notebook->RefreshCurrent();
}

#else

void pxTabCtrl::OnLeftDown(wxMouseEvent& event)
{
    int page = HitTest(event.GetPosition());
    if ( page != -1 )
    {
        ChangeItem(page);
    }
}

#endif
  // __WXUNIVERSAL__

#ifndef __WXUNIVERSAL__
void pxTabCtrl::DrawTab(wxDC& dc,
                              const wxRect& rectOrig,
                              wxDirection dir,
                              const wxString& label,
                              const wxBitmap& bitmap,
                              int flags,
                              int indexAccel)
{
    wxColour bgCol = GetBackgroundColour();

    wxColour colHighlight = wxSystemSettings::GetColour(wxSYS_COLOUR_3DHIGHLIGHT);
    wxColour colDarkGrey = wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW);
    wxColour colLightGrey = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);

    if (bgCol.Ok())
        colLightGrey = bgCol;

    wxPen penHighlight(colHighlight, 1, wxPENSTYLE_SOLID);
    wxPen penDarkGrey(colDarkGrey, 1, wxPENSTYLE_SOLID);
    wxPen penLightGrey(colLightGrey, 1, wxPENSTYLE_SOLID);
    wxPen penBlack(* wxBLACK, 1, wxPENSTYLE_SOLID);

    wxRect rect = rectOrig;

    dc.SetLogicalFunction(wxCOPY);

#if 0
    // the current tab is drawn indented (to the top for default case) and
    // bigger than the other ones
    const wxSize indent = GetTabIndent();

    if ( flags & wxCONTROL_SELECTED )
    {
        switch ( dir )
        {
            default:
                wxFAIL_MSG(_T("invalid tab orientation"));
                // fall through

            case wxTOP:
                rect.Inflate(indent.x, 0);
                rect.y -= indent.y;
                rect.height += indent.y;
                break;

            case wxBOTTOM:
                rect.Inflate(indent.x, 0);
                rect.height += indent.y;
                break;

            case wxLEFT:
            case wxRIGHT:
                wxFAIL_MSG(_T("TODO"));
                break;
        }
    }
#endif

    dc.SetPen(penDarkGrey);

    if (flags & wxCONTROL_SELECTED)
    {
        dc.SetBrush(wxBrush(colHighlight));
    }
    else
    {
        dc.SetBrush(wxBrush(colLightGrey));
    }
#if 0
    // now draw the tab border itself (maybe use DrawRoundedRectangle()?)
    static const wxCoord CUTOFF = 2; // radius of the rounded corner
    wxCoord x = rect.x,
            y = rect.y,
            x2 = rect.GetRight(),
            y2 = rect.GetBottom();
#endif

    switch (dir)
    {
        default:
        case wxTOP:
            dc.DrawRoundedRectangle(rect, 3);
            break;

        case wxBOTTOM:
            dc.DrawRoundedRectangle(rect, 3);
            break;

        case wxLEFT:
        case wxRIGHT:
            wxFAIL_MSG(_T("TODO"));
    }

    // draw the text, image and the focus around them (if necessary)
    wxRect rectLabel = rect;
    rectLabel.Deflate(1, 1);
    DrawButtonLabel(dc, label, bitmap, rectLabel,
                    flags, wxALIGN_CENTRE, indexAccel);

#if 0
    // FIXME: all this code will break if the tab indent or the border width,
    //        it is tied to the fact that both of them are equal to 2
    switch ( dir )
    {
        default:
        case wxTOP:
            dc.SetPen(penHighlight);
            dc.DrawLine(x, y2, x, y + CUTOFF);
            dc.DrawLine(x, y + CUTOFF, x + CUTOFF, y);
            dc.DrawLine(x + CUTOFF, y, x2 - CUTOFF + 1, y);
            dc.SetPen(penBlack);
            dc.DrawLine(x2, y2, x2, y + CUTOFF);
            dc.DrawLine(x2, y + CUTOFF, x2 - CUTOFF, y);

            dc.SetPen(penDarkGrey);
            dc.DrawLine(x2 - 1, y2, x2 - 1, y + CUTOFF - 1);

            if ( flags & wxCONTROL_SELECTED )
            {
                dc.SetPen(penLightGrey);

                // overwrite the part of the border below this tab
                dc.DrawLine(x + 1, y2 + 1, x2 - 1, y2 + 1);

                // and the shadow of the tab to the left of us
                dc.DrawLine(x + 1, y + CUTOFF + 1, x + 1, y2 + 1);
            }

            break;

        case wxBOTTOM:
            dc.SetPen(penHighlight);
            // we need to continue one pixel further to overwrite the corner of
            // the border for the selected tab
            dc.DrawLine(x, y - (flags & wxCONTROL_SELECTED ? 1 : 0),
                        x, y2 - CUTOFF);
            dc.DrawLine(x, y2 - CUTOFF, x + CUTOFF, y2);

            dc.SetPen(penBlack);
            dc.DrawLine(x + CUTOFF, y2, x2 - CUTOFF + 1, y2);
            dc.DrawLine(x2, y, x2, y2 - CUTOFF);
            dc.DrawLine(x2, y2 - CUTOFF, x2 - CUTOFF, y2);

            dc.SetPen(penDarkGrey);
            dc.DrawLine(x + CUTOFF, y2 - 1, x2 - CUTOFF + 1, y2 - 1);
            dc.DrawLine(x2 - 1, y, x2 - 1, y2 - CUTOFF + 1);

            if ( flags & wxCONTROL_SELECTED )
            {
                dc.SetPen(penLightGrey);

                // overwrite the part of the (double!) border above this tab
                dc.DrawLine(x + 1, y - 1, x2 - 1, y - 1);
                dc.DrawLine(x + 1, y - 2, x2 - 1, y - 2);

                // and the shadow of the tab to the left of us
                dc.DrawLine(x + 1, y2 - CUTOFF, x + 1, y - 1);
            }
            break;

        case wxLEFT:
        case wxRIGHT:
            wxFAIL_MSG(_T("TODO"));
    }
#endif
}

void pxTabCtrl::DrawButtonLabel(wxDC& dc,
                                      const wxString& label,
                                      const wxBitmap& image,
                                      const wxRect& rect,
                                      int flags,
                                      int alignment,
                                      int indexAccel,
                                      wxRect *rectBounds)
{
    // the underscores are not drawn for focused controls in wxMSW
    if ( flags & wxCONTROL_PRESSED )
    {
        indexAccel = -1;
    }

    wxRect rectLabel = rect;
    if ( !label.empty() )
    {
        // shift the label if a button is pressed
        if ( flags & wxCONTROL_PRESSED )
        {
            rectLabel.x++;
            rectLabel.y++;
        }

        if ( flags & wxCONTROL_DISABLED )
        {
            DrawLabelShadow(dc, label, rectLabel, alignment, indexAccel);
        }

        // leave enough space for the focus rectangle
        if ( flags & wxCONTROL_FOCUSED )
        {
            rectLabel.Inflate(-2);
        }
    }

    dc.DrawLabel(label, image, rectLabel, alignment, indexAccel, rectBounds);

    if ( !label.empty() && (flags & wxCONTROL_FOCUSED) )
    {
        if ( flags & wxCONTROL_PRESSED )
        {
            // the focus rectangle is never pressed, so undo the shift done
            // above
            rectLabel.x--;
            rectLabel.y--;
            rectLabel.width--;
            rectLabel.height--;
        }

        DrawFocusRect(dc, rectLabel);
    }
}

void pxTabCtrl::DrawFocusRect(wxDC& dc, const wxRect& rect)
{
    // VZ: this doesn't work under Windows, the dotted pen has dots of 3
    //     pixels each while we really need dots here... PS_ALTERNATE might
    //     work, but it is for NT 5 only
#if 0
    DrawRect(dc, &rect, wxPen(*wxBLACK, 0, wxPENSTYLE_DOT));
#else
    // draw the pixels manually: note that to behave in the same manner as
    // DrawRect(), we must exclude the bottom and right borders from the
    // rectangle
    wxCoord x1 = rect.GetLeft(),
            y1 = rect.GetTop(),
            x2 = rect.GetRight(),
            y2 = rect.GetBottom();

    dc.SetPen(wxPen(*wxBLACK, 0, wxPENSTYLE_SOLID));

    // this seems to be closer than what Windows does than wxINVERT although
    // I'm still not sure if it's correct
    dc.SetLogicalFunction(wxAND_REVERSE);

    wxCoord z;
    for ( z = x1 + 1; z < x2; z += 2 )
        dc.DrawPoint(z, rect.GetTop());

    wxCoord shift = z == x2 ? 0 : 1;
    for ( z = y1 + shift; z < y2; z += 2 )
        dc.DrawPoint(x2, z);

    shift = z == y2 ? 0 : 1;
    for ( z = x2 - shift; z > x1; z -= 2 )
        dc.DrawPoint(z, y2);

    shift = z == x1 ? 0 : 1;
    for ( z = y2 - shift; z > y1; z -= 2 )
        dc.DrawPoint(x1, z);

    dc.SetLogicalFunction(wxCOPY);
#endif // 0/1
}

void pxTabCtrl::DrawLabelShadow(wxDC& dc,
                                      const wxString& label,
                                      const wxRect& rect,
                                      int alignment,
                                      int indexAccel)
{
    wxColour colHighlight = wxSystemSettings::GetColour(wxSYS_COLOUR_3DHIGHLIGHT);
    wxColour colDarkGrey = wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW);

    // draw shadow of the text
    dc.SetTextForeground(colHighlight);
    wxRect rectShadow = rect;
    rectShadow.x++;
    rectShadow.y++;
    dc.DrawLabel(label, rectShadow, alignment, indexAccel);

    // make the text grey
    dc.SetTextForeground(colDarkGrey);
}


#endif

#endif // wxUSE_NOTEBOOK

