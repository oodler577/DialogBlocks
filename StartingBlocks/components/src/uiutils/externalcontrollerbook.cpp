///////////////////////////////////////////////////////////////////////////////
// Name:        externalcontrollerbook.cpp
// Purpose:     wxExternalControllerBook: a book with no built-in controller
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-29
// RCS-ID:      $$
// Copyright:   (c) 2008 Julian Smart
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "pch/pch.h"

#include "wx/settings.h"

#include "uiutils/externalcontrollerbook.h"

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// event table
// ----------------------------------------------------------------------------

IMPLEMENT_ABSTRACT_CLASS(wxExternalControllerBook, wxControl)

BEGIN_EVENT_TABLE(wxExternalControllerBook, wxControl)
    EVT_SIZE(wxExternalControllerBook::OnSize)
    EVT_PAINT(wxExternalControllerBook::OnPaint)
    EVT_ERASE_BACKGROUND(wxExternalControllerBook::OnEraseBackground)
#if wxUSE_HELP
    EVT_HELP(wxID_ANY, wxExternalControllerBook::OnHelp)
#endif // wxUSE_HELP
END_EVENT_TABLE()

// ----------------------------------------------------------------------------
// constructors and destructors
// ----------------------------------------------------------------------------

void wxExternalControllerBook::Init()
{
    m_fitToCurrentPage = false;

    m_internalBorder = 0;
    m_controlMargin = 0;
    m_controlSizer = NULL;
    m_selection = -1;
    m_topRuleSize = 2;
    m_drawTopRule = false;
    m_imageList = NULL;
}

bool
wxExternalControllerBook::Create(wxWindow *parent,
                       wxWindowID id,
                       const wxPoint& pos,
                       const wxSize& size,
                       long style,
                       const wxString& name)
{
    if (!wxControl::Create
                     (
                        parent,
                        id,
                        pos,
                        size,
                        style,
                        wxDefaultValidator,
                        name
                     ))
        return false;

    SetBackgroundStyle(wxBG_STYLE_CUSTOM);

    return true;
}

wxExternalControllerBook::~wxExternalControllerBook()
{
}


bool wxExternalControllerBook::AcceptsFocus() const
{
    return true;
}

// ----------------------------------------------------------------------------
// geometry
// ----------------------------------------------------------------------------

void wxExternalControllerBook::DoInvalidateBestSize()
{
    wxControl::InvalidateBestSize();
}

void wxExternalControllerBook::SetPageSize(const wxSize& size)
{
    SetClientSize(CalcSizeFromPage(size));
}

wxSize wxExternalControllerBook::CalcSizeFromPage(const wxSize& sizePage) const
{
    wxSize size = sizePage;
#if 0
    if ( IsVertical() )
    {
        size.y += GetInternalBorder();
    }
    else // left/right aligned
    {
        size.x += GetInternalBorder();
    }
#endif

    if (GetDrawTopRule())
        size.y += GetTopRuleSize();

    return size;
}

wxSize wxExternalControllerBook::DoGetBestSize() const
{
    wxSize bestSize;

    // iterate over all pages, get the largest width and height
    const size_t nCount = m_pages.size();
    for ( size_t nPage = 0; nPage < nCount; nPage++ )
    {
        const wxWindow * const pPage = m_pages[nPage];
        if( pPage )
        {
            wxSize childBestSize(pPage->GetBestSize());

            if ( childBestSize.x > bestSize.x )
                bestSize.x = childBestSize.x;

            if ( childBestSize.y > bestSize.y )
                bestSize.y = childBestSize.y;
        }
    }

    if (m_fitToCurrentPage && GetCurrentPage())
        bestSize = GetCurrentPage()->GetBestSize();

    // convert display area to window area, adding the size necessary for the
    // tabs
    wxSize best = CalcSizeFromPage(bestSize);
    CacheBestSize(best);
    return best;
}

wxRect wxExternalControllerBook::GetPageRect() const
{
    wxRect rectPage(wxPoint(0,0), GetClientSize());

    if (GetDrawTopRule())
    {
        rectPage.y = GetTopRuleSize();
        rectPage.height -= GetTopRuleSize();
    }

    return rectPage;
}

// Lay out controls
void wxExternalControllerBook::DoSize()
{
    if (GetSizer())
        Layout();

    // resize all pages to fit the new control size
    const wxRect pageRect = GetPageRect();
    const unsigned pagesCount = m_pages.Count();
    for ( unsigned int i = 0; i < pagesCount; ++i )
    {
        wxWindow * const page = m_pages[i];
        if ( !page )
        {
            wxASSERT_MSG( AllowNullPage(),
                _T("Null page in a control that does not allow null pages?") );
            continue;
        }
        page->SetSize(pageRect);
    }
}

void wxExternalControllerBook::OnSize(wxSizeEvent& WXUNUSED(event))
{
    // event.Skip();

    DoSize();
}

void wxExternalControllerBook::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);
    if (GetPageCount() == 0)
    {
        wxBrush brush(GetBackgroundColour());
        dc.SetBackground(brush);
        dc.Clear();
    }

    if (GetDrawTopRule())
    {
        wxSize clientSize(GetClientSize());
        wxPen pen1(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW));
        wxPen pen2(wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW));

        dc.SetPen(pen1);
        dc.DrawLine(0, 0, clientSize.x, 0);

        dc.SetPen(pen2);
        dc.DrawLine(0, 1, clientSize.x, 1);
    }
}

void wxExternalControllerBook::OnEraseBackground(wxEraseEvent& WXUNUSED(event))
{
}

// ----------------------------------------------------------------------------
// miscellaneous stuff
// ----------------------------------------------------------------------------

#if wxUSE_HELP

void wxExternalControllerBook::OnHelp(wxHelpEvent& event)
{
    // determine where does this even originate from to avoid redirecting it
    // back to the page which generated it (resulting in an infinite loop)

    // notice that we have to check in the hard(er) way instead of just testing
    // if the event object == this because the book control can have other
    // subcontrols inside it (e.g. wxSpinButton in case of a notebook in wxUniv)
    wxWindow *source = wxStaticCast(event.GetEventObject(), wxWindow);
    while ( source && source != this && source->GetParent() != this )
    {
        source = source->GetParent();
    }

    if ( source && m_pages.Index(source) == wxNOT_FOUND )
    {
        // this event is for the book control itself, redirect it to the
        // corresponding page
        wxWindow *page = NULL;

        if ( event.GetOrigin() == wxHelpEvent::Origin_HelpButton )
        {
            // show help for the page under the mouse
            const int pagePos = HitTest(ScreenToClient(event.GetPosition()));

            if ( pagePos != wxNOT_FOUND)
            {
                page = GetPage((size_t)pagePos);
            }
        }
        else // event from keyboard or unknown source
        {
            // otherwise show the current page help
            page = GetCurrentPage();
        }

        if ( page )
        {
            // change event object to the page to avoid infinite recursion if
            // we get this event ourselves if the page doesn't handle it
            event.SetEventObject(page);

            if ( page->GetEventHandler()->ProcessEvent(event) )
            {
                // don't call event.Skip()
                return;
            }
        }
    }
    //else: event coming from one of our pages already

    event.Skip();
}

#endif // wxUSE_HELP

// ----------------------------------------------------------------------------
// pages management
// ----------------------------------------------------------------------------

bool
wxExternalControllerBook::InsertPage(size_t nPage,
                           wxWindow *page,
                           const wxString& text,
                           bool bSelect,
                           int WXUNUSED(imageId))
{
    wxCHECK_MSG( page || AllowNullPage(), false,
                 _T("NULL page in wxExternalControllerBook::InsertPage()") );
    wxCHECK_MSG( nPage <= m_pages.size(), false,
                 _T("invalid page index in wxExternalControllerBook::InsertPage()") );

    m_pageLabels.Insert(text, nPage);
    m_pages.Insert(page, nPage);

    if ( page )
        page->SetSize(GetPageRect());

    if (bSelect)
    {
        // m_selection = nPage;
        SetSelection(nPage);
    }
    else
        page->Hide();

    DoInvalidateBestSize();

    return true;
}

bool wxExternalControllerBook::DeletePage(size_t nPage)
{
    wxWindow *page = DoRemovePage(nPage);
    if ( !(page || AllowNullPage()) )
        return false;

    // delete NULL is harmless
    delete page;

    return true;
}

wxWindow *wxExternalControllerBook::DoRemovePage(size_t nPage)
{
    wxCHECK_MSG( nPage < m_pages.size(), NULL,
                 _T("invalid page index in wxExternalControllerBook::DoRemovePage()") );

    wxWindow *pageRemoved = m_pages[nPage];
    m_pages.RemoveAt(nPage);
    m_pageLabels.RemoveAt(nPage);
    DoInvalidateBestSize();

    if (m_selection == (int) nPage)
    {
        m_selection = -1;
        if (GetPageCount() > 0)
            SetSelection(0);
    }

    return pageRemoved;
}

int wxExternalControllerBook::GetNextPage(bool forward) const
{
    int nPage;

    int nMax = GetPageCount();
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
        nPage = wxNOT_FOUND;
    }

    return nPage;
}

int wxExternalControllerBook::GetSelection() const
{
    return m_selection;
}


int wxExternalControllerBook::DoSetSelection(size_t n, int flags)
{
    wxCHECK_MSG( n < GetPageCount(), wxNOT_FOUND,
                 wxT("invalid page index in wxExternalControllerBook::DoSetSelection()") );

    const int oldSel = GetSelection();

    if ( n != (size_t)oldSel )
    {
        wxBookCtrlBaseEvent *event = CreatePageChangingEvent();
        bool allowed = false;

        if ( flags & SetSelection_SendEvent )
        {
            event->SetSelection(n);
            event->SetOldSelection(oldSel);
            event->SetEventObject(this);

            allowed = !GetEventHandler()->ProcessEvent(*event) || event->IsAllowed();
        }

        if ( !(flags & SetSelection_SendEvent) || allowed)
        {
            if ( oldSel != wxNOT_FOUND )
                m_pages[oldSel]->Hide();

            wxWindow *page = m_pages[n];
            page->SetSize(GetPageRect());
            page->Show();
            //page->SetFocus();

            // change selection now to ignore the selection change event
            UpdateSelectedPage(n);

            if ( flags & SetSelection_SendEvent )
            {
                // program allows the page change
                MakeChangedEvent(*event);
                (void)GetEventHandler()->ProcessEvent(*event);
            }
        }

        delete event;
    }

    return oldSel;
}

wxBookCtrlBaseEvent* wxExternalControllerBook::CreatePageChangingEvent() const
{
    return new wxNotebookEvent(wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGING, m_windowId);
}

void wxExternalControllerBook::MakeChangedEvent(wxBookCtrlBaseEvent &event)
{
    event.SetEventType(wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED);
}

void wxExternalControllerBook::UpdateSelectedPage(size_t newsel)
{
    m_selection = newsel;
}

bool wxExternalControllerBook::SetPageText(size_t n, const wxString& strText)
{
    m_pageLabels[n] = strText;
    return true;
}

wxString wxExternalControllerBook::GetPageText(size_t n)
{
    return m_pageLabels[n];
}

// Find the index for the given page (JACS)
int wxExternalControllerBook::FindPage(wxWindow* window) const
{
    for ( unsigned int i = 0; i < GetPageCount(); ++i )
    {
        wxWindow * const page = m_pages[i];
        if (page == window)
            return i;
    }
    return -1;
}

// Find the index for the given page label (JACS)
int wxExternalControllerBook::FindPage(const wxString& label) const
{
    for ( unsigned int i = 0; i < GetPageCount(); ++i )
    {
        if (m_pageLabels[i] == label)
            return i;
    }
    return -1;
}
