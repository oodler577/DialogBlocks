///////////////////////////////////////////////////////////////////////////////
// Name:        wbwizard.cpp
// Purpose:     emulation of generic implementation of wxWizard class
// Author:      Vadim Zeitlin
// Modified by: Robert Cavanaugh
//              1) Added capability for wbWizardPage to accept resources
//              2) Added "Help" button handler stub
//              3) Fixed ShowPage() bug on displaying bitmaps
// Created:     15.08.99
// RCS-ID:      $Id: wbwizard.cpp,v 1.5 2007/12/21 08:40:46 anthemion Exp $
// Copyright:   (c) 1999 Vadim Zeitlin <zeitlin@dptmaths.ens-cachan.fr>
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "dbprec.h"

#include "wx/dynarray.h"
#include "wx/intl.h"
#include "wx/statbmp.h"
#include "wx/button.h"
#include "wx/statline.h"
#include "wx/wizard.h"
#include "wx/sizer.h"

#include "symbols.h"

#if wbUSE_WIZARD

#include "wbproxy.h"
#include "wbwizard.h"

// ----------------------------------------------------------------------------
// event tables and such
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wbWizard, wxPanel)
    EVT_BUTTON(wxID_CANCEL, wbWizard::OnCancel)
    EVT_BUTTON(wxID_BACKWARD, wbWizard::OnBackOrNext)
    EVT_BUTTON(wxID_FORWARD, wbWizard::OnBackOrNext)
    EVT_BUTTON(wxID_HELP, wbWizard::OnHelp)

    EVT_WIZARD_PAGE_CHANGED(-1, wbWizard::OnWizEvent)
    EVT_WIZARD_PAGE_CHANGING(-1, wbWizard::OnWizEvent)
    EVT_WIZARD_CANCEL(-1, wbWizard::OnWizEvent)
    EVT_WIZARD_FINISHED(-1, wbWizard::OnWizEvent)
    EVT_WIZARD_HELP(-1, wbWizard::OnWizEvent)
END_EVENT_TABLE()

IMPLEMENT_DYNAMIC_CLASS(wbWizard, wxPanel)

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// generic wxWizard implementation
// ----------------------------------------------------------------------------

void wbWizard::Init()
{
    m_posWizard = wxDefaultPosition;
    m_page = (wbWizardPage *)NULL;
    m_btnPrev = m_btnNext = NULL;
    m_statbmp = NULL;
}

bool wbWizard::Create(wxWindow *parent,
                   int id,
                   const wxString& title,
                   const wxBitmap& bitmap,
                   const wxPoint& pos,
                   long style)
{
    m_posWizard = pos;
    m_bitmap = bitmap ;

    // just create the dialog itself here, the controls will be created in
    // DoCreateControls() called later when we know our final size
    m_page = (wbWizardPage *)NULL;
    m_btnPrev = m_btnNext = NULL;
    m_statbmp = NULL;

    if (!wxPanel::Create(parent, id, pos, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRAISED_BORDER))
        return false;

#ifdef __WXMSW__
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
#endif
    return true;
}

#define ID_STATICLINE 999

void wbWizard::DoCreateControls()
{
    // do nothing if the controls were already created
    if ( WasCreated() )
        return;

    // constants defining the dialog layout
    // ------------------------------------

    // these constants define the position of the upper left corner of the
    // bitmap or the page in the wizard
    static const int X_MARGIN = 10;
    static const int Y_MARGIN = 10;

    // margin between the bitmap and the panel
    static const int BITMAP_X_MARGIN = 15;

    // margin between the bitmap and the static line
    static const int BITMAP_Y_MARGIN = 15;

    // margin between the static line and the buttons
    static const int SEPARATOR_LINE_MARGIN = 15;

    // margin between "Next >" and "Cancel" buttons
    static const int BUTTON_MARGIN = 10;

    // margin between Back and Next buttons
#ifdef __WXMAC__
    static const int BACKNEXT_MARGIN = 10;
#else
    static const int BACKNEXT_MARGIN = 0;
#endif

    // default width and height of the page
    static const int DEFAULT_PAGE_WIDTH = 270;
    static const int DEFAULT_PAGE_HEIGHT = 290;

    // create controls
    // ---------------

    wxSize sizeBtn = wxButton::GetDefaultSize();

    // the global dialog layout is: a row of buttons at the bottom (aligned to
    // the right), the static line above them, the bitmap (if any) on the left
    // of the upper part of the dialog and the panel in the remaining space
    m_x = X_MARGIN;
    m_y = Y_MARGIN;

    int defaultHeight;
    if ( m_bitmap.Ok() )
    {
        m_statbmp = new wxStaticBitmap(this, -1, m_bitmap, wxPoint(m_x, m_y));

        m_x += m_bitmap.GetWidth() + BITMAP_X_MARGIN;

        defaultHeight = m_bitmap.GetHeight();
    }
    else
    {
        m_statbmp = (wxStaticBitmap *)NULL;

        defaultHeight = DEFAULT_PAGE_HEIGHT;
    }

    // use default size if none given and also make sure that the dialog is
    // not less than the default size
    m_height = m_sizePage.y == -1 ? defaultHeight : m_sizePage.y;
    m_width = m_sizePage.x == -1 ? DEFAULT_PAGE_WIDTH : m_sizePage.x;
    if ( m_height < defaultHeight )
        m_height = defaultHeight;
    if ( m_width < DEFAULT_PAGE_WIDTH )
        m_width = DEFAULT_PAGE_WIDTH;

    int x = X_MARGIN;
    int y = m_y + m_height + BITMAP_Y_MARGIN;

#if wxUSE_STATLINE
    (void)new wxStaticLine(this, ID_STATICLINE, wxPoint(x, y),
                           wxSize(m_x + m_width - x, 2));
#endif // wxUSE_STATLINE

    x = m_x + m_width - 3*sizeBtn.x - BUTTON_MARGIN - BACKNEXT_MARGIN;
    y += SEPARATOR_LINE_MARGIN;

    if (GetExtraStyle() & wxWIZARD_EX_HELPBUTTON)
    {
        x -= sizeBtn.x;
        x -= BUTTON_MARGIN ;

        (void)new wxButton(this, wxID_HELP, _("&Help"), wxPoint(x, y), sizeBtn);
        x += sizeBtn.x;
        x += BUTTON_MARGIN ;
    }

    m_btnPrev = new wxButton(this, wxID_BACKWARD, _("< &Back"), wxPoint(x, y), sizeBtn);

    x += sizeBtn.x;
    x += BACKNEXT_MARGIN;

    m_btnNext = new wxButton(this, wxID_FORWARD, _("&Next >"), wxPoint(x, y), sizeBtn);

    x += sizeBtn.x + BUTTON_MARGIN;
    (void)new wxButton(this, wxID_CANCEL, _("&Cancel"), wxPoint(x, y), sizeBtn);

    // position and size the dialog
    // ----------------------------

    SetClientSize(m_x + m_width + X_MARGIN,
                  m_y + m_height + BITMAP_Y_MARGIN +
                    SEPARATOR_LINE_MARGIN + sizeBtn.y + Y_MARGIN);

    // In this emulation, we may have existing pages
    // so we need to resize them back to fill the
    // wizard area.
/*
    if (m_page)
    {
        m_page->SetSize(m_x, m_y, m_width, m_height);
    }
*/

    if ( m_posWizard == wxDefaultPosition )
    {
//        CentreOnScreen();
    }
}

// Added JACS: this is to allow resetting of the
// wizard when we add controls in a page.
void wbWizard::ClearControls()
{
    if (m_statbmp)
    {
        delete m_statbmp;
        m_statbmp = NULL;
    }
    if (m_btnPrev)
    {
        delete m_btnPrev;
        m_btnPrev = NULL;
    }
    if (m_btnNext)
    {
        delete m_btnNext;
        m_btnNext = NULL;
    }
    if (FindWindow(wxID_HELP))
    {
        delete FindWindow(wxID_HELP);
    }
    if (FindWindow(wxID_CANCEL))
    {
        delete FindWindow(wxID_CANCEL);
    }
    if (FindWindow(ID_STATICLINE))
    {
        delete FindWindow(ID_STATICLINE);
    }
}

void wbWizard::SetPageSize(const wxSize& size)
{
    // otherwise it will have no effect now as it's too late...
    wxASSERT_MSG( !WasCreated(), _T("should be called before RunWizard()!") );

    m_sizePage = size;
}

void wbWizard::FitToPage(const wbWizardPage *page)
{
    // otherwise it will have no effect now as it's too late...
//    wxASSERT_MSG( !WasCreated(), _T("should be called before RunWizard()!") );
    bool alreadyCreated = WasCreated();
    wxSize oldPageSize = m_sizePage;

    wxSize sizeMax;
    const wbWizardPage* p = page;
    while ( p )
    {
        wxSize size = p->GetBestSize();

        if ( size.x > sizeMax.x )
            sizeMax.x = size.x;

        if ( size.y > sizeMax.y )
            sizeMax.y = size.y;

        p = p->GetNext();
    }

    if ( sizeMax.x > m_sizePage.x )
        m_sizePage.x = sizeMax.x;

    if ( sizeMax.y > m_sizePage.y )
        m_sizePage.y = sizeMax.y;

    if (alreadyCreated && oldPageSize != m_sizePage)
    {
        ClearControls();
        DoCreateControls();

//        if (m_page)
//            ShowPage(m_page, TRUE /* forward */);
    }
    // Size the pages back to fill the wizard
    p = page;
    while ( p )
    {
        ((wbWizardPage*) p)->SetSize(m_x, m_y, m_width, m_height);
        p = p->GetNext();
    }
}

bool wbWizard::ShowPage(wbWizardPage *page, bool goingForward, bool force)
{
    if (!WasCreated())
        return FALSE;

    if (page == m_page && !force)
        return TRUE;
    if (!page)
        return TRUE;

//    wxASSERT_MSG( page != m_page, wxT("this is useless") );

    // we'll use this to decide whether we have to change the label of this
    // button or not (initially the label is "Next")
    bool btnLabelWasNext = TRUE;

    // Modified 10-20-2001 Robert Cavanaugh.
    // Fixed bug for displaying a new bitmap
    // in each *consecutive* page

    // flag to indicate if this page uses a new bitmap
    bool bmpIsDefault = TRUE;

    // use these labels to determine if we need to change the bitmap
    // for this page
    wxBitmap bmpPrev, bmpCur;

    // check for previous page
    if ( m_page )
    {
        // send the event to the old page
        wxWizardEvent event(wxEVT_WIZARD_PAGE_CHANGING, GetId(), goingForward, (wxWizardPage*) m_page);
        if ( m_page->GetEventHandler()->ProcessEvent(event) &&
             !event.IsAllowed() )
        {
            // vetoed by the page
            return FALSE;
        }

        m_page->Hide();

        btnLabelWasNext = HasNextPage(m_page);

        // Get the bitmap of the previous page (if it exists)
        if ( m_page->GetBitmap().Ok() )
        {
            bmpPrev = m_page->GetBitmap();
        }
    }

    // set the new page
    m_page = page;

    // is this the end?
    if ( !m_page )
    {
        // terminate successfully
//        EndModal(wxID_OK);
         {
           wxWizardEvent event(wxEVT_WIZARD_FINISHED, GetId(),FALSE, 0);
           (void)GetEventHandler()->ProcessEvent(event);
         }
        return TRUE;
    }

    // position and show the new page
    (void)m_page->TransferDataToWindow();
    m_page->SetSize(m_x, m_y, m_width, m_height);

    // check if bitmap needs to be updated
    // update default flag as well
    if ( m_page->GetBitmap().Ok() )
    {
        bmpCur = m_page->GetBitmap();
        bmpIsDefault = FALSE;
    }

    // change the bitmap if:
    // 1) a default bitmap was selected in constructor
    // 2) this page was constructed with a bitmap
    // 3) this bitmap is not the previous bitmap
#if wxCHECK_VERSION(2,7,2)
    if ( m_statbmp && (!bmpCur.IsSameAs(bmpPrev) || force))
#else
    if ( m_statbmp && ((bmpCur != bmpPrev) || force))
#endif
    {
        wxBitmap bmp;
        if ( bmpIsDefault )
            bmp = m_bitmap;
        else
            bmp = m_page->GetBitmap();
        m_statbmp->SetBitmap(bmp);
    }

    // and update the buttons state
    m_btnPrev->Enable(HasPrevPage(m_page));

    bool hasNext = HasNextPage(m_page);
    if ( btnLabelWasNext != hasNext )
    {
        // need to update
        if (btnLabelWasNext)
            m_btnNext->SetLabel(_("&Finish"));
        else
            m_btnNext->SetLabel(_("&Next >"));
    }
    // nothing to do: the label was already correct

    // send the change event to the new page now
    wxWizardEvent event(wxEVT_WIZARD_PAGE_CHANGED, GetId(), goingForward, (wxWizardPage*) m_page);
    (void)m_page->GetEventHandler()->ProcessEvent(event);

    // and finally show it
    m_page->Show();

    // In DialogBlocks, don't want to lose the focus from the tree.
    // m_page->SetFocus();

    return TRUE;
}

bool wbWizard::RunWizard(wbWizardPage *firstPage)
{
//    wxCHECK_MSG( firstPage, FALSE, wxT("can't run empty wizard") );

    DoCreateControls();

    if (firstPage)
    // can't return FALSE here because there is no old page
        (void)ShowPage(firstPage, TRUE /* forward */);

    return TRUE;
//    return ShowModal() == wxID_OK;
}

wbWizardPage *wbWizard::GetCurrentPage() const
{
    return m_page;
}

wxSize wbWizard::GetPageSize() const
{
    // make sure that the controls are created because otherwise m_width and
    // m_height would be both still -1
    wxConstCast(this, wbWizard)->DoCreateControls();

    return wxSize(m_width, m_height);
}

void wbWizard::OnCancel(wxCommandEvent& WXUNUSED(eventUnused))
{
    // this function probably can never be called when we don't have an active
    // page, but a small extra check won't hurt
    wxWindow *win = m_page ? (wxWindow *)m_page : (wxWindow *)this;

    wxWizardEvent event(wxEVT_WIZARD_CANCEL, GetId(), FALSE, (wxWizardPage*) m_page);
    if ( !win->GetEventHandler()->ProcessEvent(event) || event.IsAllowed() )
    {
        // no objections - close the dialog
//        EndModal(wxID_CANCEL);
    }
    //else: request to Cancel ignored
}

void wbWizard::OnBackOrNext(wxCommandEvent& event)
{
    wxASSERT_MSG( (event.GetEventObject() == m_btnNext) ||
                  (event.GetEventObject() == m_btnPrev),
                  wxT("unknown button") );

    // ask the current page first: notice that we do it before calling
    // GetNext/Prev() because the data transfered from the controls of the page
    // may change the value returned by these methods
    if ( m_page && (!m_page->Validate() || !m_page->TransferDataFromWindow()) )
    {
        // the page data is incorrect, don't do anything
        return;
    }

    if (!m_page)
        return;

    bool forward = event.GetEventObject() == m_btnNext;

    wbWizardPage *page;
    if ( forward )
    {
        page = m_page->GetNext();
    }
    else // back
    {
        page = m_page->GetPrev();

        // wxASSERT_MSG( page, wxT("\"<Back\" button should have been disabled") );
    }

    // just pass to the new page (or may be not - but we don't care here)
    (void)ShowPage(page, forward);

    if (page && page->GetProxy())
    {
        ((wbWizardPageProxy*) page->GetProxy())->Select();
    }
}

void wbWizard::OnHelp(wxCommandEvent& WXUNUSED(event))
{
    // this function probably can never be called when we don't have an active
    // page, but a small extra check won't hurt
    if(m_page != NULL)
    {
        // Create and send the help event to the specific page handler
        // event data contains the active page so that context-sensitive
        // help is possible
        wxWizardEvent eventHelp(wxEVT_WIZARD_HELP, GetId(), TRUE, (wxWizardPage*) m_page);
        (void)m_page->GetEventHandler()->ProcessEvent(eventHelp);
    }
}

void wbWizard::OnWizEvent(wxWizardEvent& event)
{
    // the dialogs have wxWS_EX_BLOCK_EVENTS style on by default but we want to
    // propagate wxEVT_WIZARD_XXX to the parent (if any), so do it manually
    if ( !(GetExtraStyle() & wxWS_EX_BLOCK_EVENTS) )
    {
        // the event will be propagated anyhow
        return;
    }

    wxWindow *parent = GetParent();

    if ( !parent || !parent->GetEventHandler()->ProcessEvent(event) )
    {
        event.Skip();
    }
}


IMPLEMENT_ABSTRACT_CLASS(wbWizardPage, wbDialogPanel)
IMPLEMENT_DYNAMIC_CLASS(wbWizardPageSimple, wbWizardPage)

// ----------------------------------------------------------------------------
// wbWizardPage
// ----------------------------------------------------------------------------

void wbWizardPage::Init()
{
    m_bitmap = wxNullBitmap;
    m_proxy = NULL;
}

wbWizardPage::wbWizardPage(wbWizardPageProxy* proxy, wbWizard *parent,
                           const wxBitmap& bitmap,
                           const wxChar *resource)
{
    Create(proxy, parent, bitmap, resource);
}

wbWizardPage::~wbWizardPage()
{
    wbWizard* wiz = wxDynamicCast(GetParent(), wbWizard);
    if (wiz && wiz->GetCurrentPage() == this)
        wiz->SetCurrentPage(NULL);
}

bool wbWizardPage::Create(wbWizardPageProxy* proxy, wbWizard *parent,
                          const wxBitmap& bitmap,
                          const wxChar *resource)
{
    m_proxy = proxy;

    if ( !wbDialogPanel::Create(parent, -1) )
        return FALSE;
    // To show how panel is being sized
//    SetBackgroundColour(*wxWHITE);

    if ( resource != NULL )
    {
#if wxUSE_WX_RESOURCES
#if 0
       if ( !LoadFromResource(this, resource) )
        {
            wxFAIL_MSG(wxT("wbWizardPage LoadFromResource failed!!!!"));
        }
#endif
#endif // wxUSE_RESOURCES
    }

    m_bitmap = bitmap;

    // initially the page is hidden, it's shown only when it becomes current
    Hide();

    return TRUE;
}

// ----------------------------------------------------------------------------
// wbWizardPageSimple
// ----------------------------------------------------------------------------

wbWizardPage *wbWizardPageSimple::GetPrev() const
{
    if (m_proxy)
    {
        wbProxy* parent = m_proxy->GetParent();
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find(m_proxy);
        if (node)
        {
            wxObjectList::compatibility_iterator previous = node->GetPrevious();
            if (previous)
            {
                wbWizardPageProxy* previousProxy = wxDynamicCast(previous->GetData(), wbWizardPageProxy);
                if (previousProxy)
                    return wxDynamicCast(previousProxy->GetWindow(), wbWizardPage);
            }
        }
    }
    return NULL;
//    return m_prev;
}

wbWizardPage *wbWizardPageSimple::GetNext() const
{
    if (m_proxy)
    {
        wbProxy* parent = m_proxy->GetParent();
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find(m_proxy);
        if (node)
        {
            wxObjectList::compatibility_iterator next = node->GetNext();
            if (next)
            {
                wbWizardPageProxy* nextProxy = wxDynamicCast(next->GetData(), wbWizardPageProxy);
                if (nextProxy)
                    return wxDynamicCast(nextProxy->GetWindow(), wbWizardPage);
            }
        }
    }
    return NULL;

//    return m_next;
}


#endif // wbUSE_WIZARD
