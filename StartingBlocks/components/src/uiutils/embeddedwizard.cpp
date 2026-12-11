///////////////////////////////////////////////////////////////////////////////
// Name:        embeddedwizard.cpp
// Purpose:     Embedded wizard
// Author:      Vadim Zeitlin and Julian Smart
// Modified by: Robert Cavanaugh
//              1) Added capability for wxEmbeddedWizardPage to accept resources
//              2) Added "Help" button handler stub
//              3) Fixed ShowPage() bug on displaying bitmaps
//              Robert Vazan (sizers)
// Created:     15.08.99
// Copyright:   (c) 1999 Vadim Zeitlin <zeitlin@dptmaths.ens-cachan.fr>
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

// For compilers that support precompilation, includes "wx.h".
#include "pch/pch.h"

#ifndef WX_PRECOMP
    #include "wx/dynarray.h"
    #include "wx/intl.h"
    #include "wx/statbmp.h"
    #include "wx/button.h"
    #include "wx/settings.h"
    #include "wx/sizer.h"
#endif //WX_PRECOMP

#include "wx/statline.h"

#include "wx/dialog.h"
#include "wx/scrolwin.h"
#include "uiutils/embeddedwizard.h"
#include "uiutils/uiutils.h"
#include "wx/dcmemory.h"

// For layout adapter
#if !wxCHECK_VERSION(3,0,0)
#include "uiutils/scrollingdialog.h"
#endif

// ----------------------------------------------------------------------------
// wxEmbeddedWizardSizer
// ----------------------------------------------------------------------------

class wxEmbeddedWizardSizer : public wxSizer
{
public:
    wxEmbeddedWizardSizer(wxEmbeddedWizard *owner);

    virtual wxSizerItem *Insert(size_t index, wxSizerItem *item) wxOVERRIDE;

    virtual void RecalcSizes() wxOVERRIDE;
    virtual wxSize CalcMin() wxOVERRIDE;

    // get the max size of all wizard pages
    wxSize GetMaxChildSize();

    // return the border which can be either set using wxEmbeddedWizard::SetBorder() or
    // have default value
    int GetBorder() const;

    // hide the pages which we temporarily "show" when they're added to this
    // sizer (see Insert())
    void HidePages();

private:
    wxSize SiblingSize(wxSizerItem *child);

    wxEmbeddedWizard *m_owner;
    wxSize m_childSize;
};

// ----------------------------------------------------------------------------
// event tables and such
// ----------------------------------------------------------------------------

#if wxCHECK_VERSION(3,0,0)

wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_PAGE_CHANGED, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_PAGE_CHANGING, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_CANCEL, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_FINISHED, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_HELP, wxEmbeddedWizardEvent );
wxDEFINE_EVENT( wxEVT_EMBEDDED_WIZARD_PAGE_SHOWN, wxEmbeddedWizardEvent );

#else

DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_PAGE_CHANGED)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_PAGE_CHANGING)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_CANCEL)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_FINISHED)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_HELP)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_PAGE_SHOWN)
DEFINE_EVENT_TYPE(wxEVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED)

#endif

BEGIN_EVENT_TABLE(wxEmbeddedWizard, wxPanel)
    EVT_BUTTON(wxID_CANCEL, wxEmbeddedWizard::OnCancel)
    EVT_BUTTON(wxID_BACKWARD, wxEmbeddedWizard::OnBackOrNext)
    EVT_BUTTON(wxID_FORWARD, wxEmbeddedWizard::OnBackOrNext)
    EVT_BUTTON(wxID_HELP, wxEmbeddedWizard::OnHelp)

    EVT_EMBEDDED_WIZARD_PAGE_CHANGED(wxID_ANY, wxEmbeddedWizard::OnWizEvent)
    EVT_EMBEDDED_WIZARD_PAGE_CHANGING(wxID_ANY, wxEmbeddedWizard::OnWizEvent)
    EVT_EMBEDDED_WIZARD_CANCEL(wxID_ANY, wxEmbeddedWizard::OnWizEvent)
    EVT_EMBEDDED_WIZARD_FINISHED(wxID_ANY, wxEmbeddedWizard::OnWizEvent)
    EVT_EMBEDDED_WIZARD_HELP(wxID_ANY, wxEmbeddedWizard::OnWizEvent)
END_EVENT_TABLE()

IMPLEMENT_DYNAMIC_CLASS(wxEmbeddedWizard, wxPanel);

/*
    TODO PROPERTIES :
    wxEmbeddedWizard
        extstyle
        title
*/

IMPLEMENT_ABSTRACT_CLASS(wxEmbeddedWizardPage, wxPanel);
IMPLEMENT_DYNAMIC_CLASS(wxEmbeddedWizardPageSimple, wxEmbeddedWizardPage);
IMPLEMENT_DYNAMIC_CLASS(wxEmbeddedWizardEvent, wxNotifyEvent);

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// wxEmbeddedWizardPage
// ----------------------------------------------------------------------------

void wxEmbeddedWizardPage::Init()
{
    m_bitmap = wxNullBitmap;
    //m_customPreviousPage = NULL;
}

wxEmbeddedWizardPage::wxEmbeddedWizardPage(wxEmbeddedWizard *parent,
                           const wxBitmap& bitmap)
{
    Create(parent, bitmap);
}

bool wxEmbeddedWizardPage::Create(wxEmbeddedWizard *parent,
                          const wxBitmap& bitmap)
{
    if ( !wxPanel::Create(parent, wxID_ANY) )
        return false;

    m_bitmap = bitmap;

    // initially the page is hidden, it's shown only when it becomes current
    Hide();

    return true;
}

// ----------------------------------------------------------------------------
// wxEmbeddedWizardPageSimple
// ----------------------------------------------------------------------------

wxEmbeddedWizardPage *wxEmbeddedWizardPageSimple::GetPrev() const
{
    return m_prev;
}

wxEmbeddedWizardPage *wxEmbeddedWizardPageSimple::GetNext() const
{
    return m_next;
}

// ----------------------------------------------------------------------------
// wxEmbeddedWizardSizer
// ----------------------------------------------------------------------------

wxEmbeddedWizardSizer::wxEmbeddedWizardSizer(wxEmbeddedWizard *owner)
             : m_owner(owner),
               m_childSize(wxDefaultSize)
{
}

wxSizerItem *wxEmbeddedWizardSizer::Insert(size_t index, wxSizerItem *item)
{
    m_owner->m_usingSizer = true;

    if ( item->IsWindow() )
    {
        // we must pretend that the window is shown as otherwise it wouldn't be
        // taken into account for the layout -- but avoid really showing it, so
        // just set the internal flag instead of calling wxWindow::Show()
        item->GetWindow()->wxWindowBase::Show();
    }

    return wxSizer::Insert(index, item);
}

void wxEmbeddedWizardSizer::HidePages()
{
    for ( wxSizerItemList::compatibility_iterator node = GetChildren().GetFirst();
          node;
          node = node->GetNext() )
    {
        wxSizerItem * const item = node->GetData();
        if ( item->IsWindow() )
            item->GetWindow()->wxWindowBase::Show(false);
    }
}

void wxEmbeddedWizardSizer::RecalcSizes()
{
    // Effect of this function depends on m_owner->m_page and
    // it should be called whenever it changes (wxEmbeddedWizard::ShowPage)
    if ( m_owner->m_page )
    {
        m_owner->m_page->SetSize(wxRect(m_position, m_size));
    }
}

wxSize wxEmbeddedWizardSizer::CalcMin()
{
    return m_owner->GetPageSize();
}

wxSize wxEmbeddedWizardSizer::GetMaxChildSize()
{
    wxSize maxOfMin;

    for ( wxSizerItemList::compatibility_iterator childNode = m_children.GetFirst();
          childNode;
          childNode = childNode->GetNext() )
    {
        wxSizerItem *child = childNode->GetData();
        maxOfMin.IncTo(child->CalcMin());
        maxOfMin.IncTo(SiblingSize(child));
    }

    if ( m_owner->m_started )
    {
        m_childSize = maxOfMin;
    }

    return maxOfMin;
}

int wxEmbeddedWizardSizer::GetBorder() const
{
    return m_owner->m_border;
}

wxSize wxEmbeddedWizardSizer::SiblingSize(wxSizerItem *child)
{
    wxSize maxSibling;

    if ( child->IsWindow() )
    {
        wxEmbeddedWizardPage *page = wxDynamicCast(child->GetWindow(), wxEmbeddedWizardPage);
        if ( page )
        {
            for ( wxEmbeddedWizardPage *sibling = page->GetNext();
                  sibling;
                  sibling = sibling->GetNext() )
            {
                if ( sibling->GetSizer() )
                {
                    maxSibling.IncTo(sibling->GetSizer()->CalcMin());
                }
            }
        }
    }

    return maxSibling;
}

// ----------------------------------------------------------------------------
// generic wxEmbeddedWizard implementation
// ----------------------------------------------------------------------------

void wxEmbeddedWizard::Init()
{
    m_posWizard = wxDefaultPosition;
    m_page = NULL;
    m_firstpage = NULL;
    m_btnPrev = m_btnNext = NULL;
    m_btnCancel = NULL;
    m_statbmp = NULL;
    m_sizerBmpAndPage = NULL;
    m_sizerPage = NULL;
    m_border = HiDPI::Scale(5, NULL);
    m_started = false;
    m_wasModal = false;
    m_usingSizer = false;
    m_bitmapBackgroundColour = *wxWHITE;
    m_bitmapPlacement = 0;
    m_bitmapMinimumWidth = HiDPI::Scale(115, NULL);

    m_returnCode = -1;
    m_cancelButtonLabel = _("&Cancel");
}

bool wxEmbeddedWizard::Create(wxWindow *parent,
                      int id,
                      const wxPoint& pos,
                      const wxSize& sz,
                      long style)
{
    bool result = wxPanel::Create(parent,id,pos,sz,style);

    m_posWizard = pos;

    DoCreateControls();

    return result;
}

wxEmbeddedWizard::~wxEmbeddedWizard()
{
    // normally we don't have to delete this sizer as it's deleted by the
    // associated window but if we never used it or didn't set it as the window
    // sizer yet, do delete it manually
    if ( !m_usingSizer || !m_started )
        delete m_sizerPage;
}

void wxEmbeddedWizard::AddBitmapRow(wxBoxSizer *mainColumn)
{
    m_sizerBmpAndPage = new wxBoxSizer(wxHORIZONTAL);
    mainColumn->Add(
        m_sizerBmpAndPage,
        1, // Vertically stretchable
        wxEXPAND // Horizontal stretching, no border
    );
    mainColumn->Add(0,5,
        0, // No vertical stretching
        wxEXPAND // No border, (mostly useless) horizontal stretching
    );

#if wxUSE_STATBMP
    if ( m_bitmap.IsOk() )
    {
        wxSize bitmapSize(wxDefaultSize);
        if (GetBitmapPlacement())
            bitmapSize.x = GetMinimumBitmapWidth();

        m_statbmp = new wxStaticBitmap(this, wxID_ANY, m_bitmap, wxDefaultPosition, bitmapSize);
        m_sizerBmpAndPage->Add(
            m_statbmp,
            0, // No horizontal stretching
            wxALL, // Border all around, top alignment
            HiDPI::Scale(5, this) // Border width
        );
        m_sizerBmpAndPage->Add(
            HiDPI::Scale(5, this),0,
            0, // No horizontal stretching
            wxEXPAND // No border, (mostly useless) vertical stretching
        );
    }
#endif

    // Added to m_sizerBmpAndPage later
    m_sizerPage = new wxEmbeddedWizardSizer(this);
}

void wxEmbeddedWizard::AddStaticLine(wxBoxSizer *mainColumn)
{
#if wxUSE_STATLINE
    mainColumn->Add(
        new wxStaticLine(this, wxID_ANY),
        0, // Vertically unstretchable
        wxEXPAND | wxALL, // Border all around, horizontally stretchable
        HiDPI::Scale(5, this) // Border width
    );
    mainColumn->Add(0,5,
        0, // No vertical stretching
        wxEXPAND // No border, (mostly useless) horizontal stretching
    );
#else
    (void)mainColumn;
#endif // wxUSE_STATLINE
}

void wxEmbeddedWizard::AddBackNextPair(wxBoxSizer *buttonRow)
{
    wxASSERT_MSG( m_btnNext && m_btnPrev,
                  wxT("You must create the buttons before calling ")
                  wxT("wxEmbeddedWizard::AddBackNextPair") );

    wxBoxSizer *backNextPair = new wxBoxSizer(wxHORIZONTAL);
    buttonRow->Add(
        backNextPair,
        0, // No horizontal stretching
        wxALL, // Border all around
        HiDPI::Scale(5, this) // Border width
    );

    backNextPair->Add(m_btnPrev);
    backNextPair->Add(HiDPI::Scale(10, this), 0,
        0, // No horizontal stretching
        wxEXPAND // No border, (mostly useless) vertical stretching
    );
    backNextPair->Add(m_btnNext);
}

void wxEmbeddedWizard::AddButtonRow(wxBoxSizer *mainColumn)
{
    // the order in which the buttons are created determines the TAB order - at least under MSWindows...
    // although the 'back' button appears before the 'next' button, a more userfriendly tab order is
    // to activate the 'next' button first (create the next button before the back button).
    // The reason is: The user will repeatedly enter information in the wizard pages and then wants to
    // press 'next'. If a user uses mostly the keyboard, he would have to skip the 'back' button
    // every time. This is annoying. There is a second reason: RETURN acts as TAB. If the 'next'
    // button comes first in the TAB order, the user can enter information very fast using the RETURN
    // key to TAB to the next entry field and page. This would not be possible, if the 'back' button
    // was created before the 'next' button.

    bool isPda = (wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA);
    int buttonStyle = isPda ? wxBU_EXACTFIT : 0;

    wxBoxSizer *buttonRow = new wxBoxSizer(wxHORIZONTAL);
#ifdef __WXMAC__
    if (GetExtraStyle() & wxWIZARD_EX_HELPBUTTON)
        mainColumn->Add(
            buttonRow,
            0, // Vertically unstretchable
            wxEXPAND
            );
    else
#endif
    mainColumn->Add(
        buttonRow,
        0, // Vertically unstretchable
        wxALIGN_RIGHT // Right aligned, no border
    );

    // Desired TAB order is 'next', 'cancel', 'help', 'back'. This makes the 'back' button the last control on the page.
    // Create the buttons in the right order...
    wxButton *btnHelp=0;
#ifdef __WXMAC__
    if (GetExtraStyle() & wxWIZARD_EX_HELPBUTTON)
        btnHelp=new wxButton(this, wxID_HELP, wxEmptyString, wxDefaultPosition, wxDefaultSize, buttonStyle);
#endif

    m_btnNext = new wxButton(this, wxID_FORWARD, _("&Next >"));
    m_btnCancel =new wxButton(this, wxID_CANCEL, m_cancelButtonLabel, wxDefaultPosition, wxDefaultSize, buttonStyle);
#ifndef __WXMAC__
    if (GetExtraStyle() & wxWIZARD_EX_HELPBUTTON)
        btnHelp=new wxButton(this, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, buttonStyle);
#endif
    m_btnPrev = new wxButton(this, wxID_BACKWARD, _("< &Back"), wxDefaultPosition, wxDefaultSize, buttonStyle);

    if (btnHelp)
    {
        buttonRow->Add(
            btnHelp,
            0, // Horizontally unstretchable
            wxALL, // Border all around, top aligned
            HiDPI::Scale(5, this) // Border width
            );
#ifdef __WXMAC__
        // Put stretchable space between help button and others
        buttonRow->Add(0, 0, 1, wxALIGN_CENTRE, 0);
#endif
    }

    AddBackNextPair(buttonRow);

    buttonRow->Add(
        m_btnCancel,
        0, // Horizontally unstretchable
        wxALL, // Border all around, top aligned
        HiDPI::Scale(5, this) // Border width
    );
}

void wxEmbeddedWizard::DoCreateControls()
{
    // do nothing if the controls were already created
    if ( WasCreated() )
        return;

    bool isPda = (wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA);

    // Horizontal stretching, and if not PDA, border all around
    int mainColumnSizerFlags = isPda ? wxEXPAND : wxALL|wxEXPAND ;

    // wxWindow::SetSizer will be called at end
    wxBoxSizer *windowSizer = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer *mainColumn = new wxBoxSizer(wxVERTICAL);
    windowSizer->Add(
        mainColumn,
        1, // Vertical stretching
        mainColumnSizerFlags,
        HiDPI::Scale(5, this) // Border width
    );

    AddBitmapRow(mainColumn);

    if (!isPda)
        AddStaticLine(mainColumn);

    AddButtonRow(mainColumn);

    SetSizer(windowSizer);
}

void wxEmbeddedWizard::SetPageSize(const wxSize& size)
{
    wxCHECK_RET(!m_started, wxT("wxEmbeddedWizard::SetPageSize after RunWizard"));
    m_sizePage = size;
}

void wxEmbeddedWizard::SetCancelButtonLabel(const wxString& label)
{
    m_cancelButtonLabel = label;
    if (m_btnCancel)
        m_btnCancel->SetLabel(label);
}

void wxEmbeddedWizard::FitToPage(const wxEmbeddedWizardPage *page)
{
    wxCHECK_RET(!m_started, wxT("wxEmbeddedWizard::FitToPage after RunWizard"));

    while ( page )
    {
        wxSize size = page->GetBestSize();

        m_sizePage.IncTo(size);

        page = page->GetNext();
    }
}

bool wxEmbeddedWizard::ShowPage(wxEmbeddedWizardPage *page, bool goingForward)
{
    wxASSERT_MSG( page != m_page, wxT("this is useless") );

    wxSizerFlags flags(1);
    flags.Border(wxALL, m_border).Expand();

    if ( !m_started )
    {
        if ( m_usingSizer )
        {
            m_sizerBmpAndPage->Add(m_sizerPage, flags);

            // now that our layout is computed correctly, hide the pages
            // artificially shown in wxEmbeddedWizardSizer::Insert() back again
            m_sizerPage->HidePages();
        }
    }


    // remember the old bitmap (if any) to compare with the new one later
    wxBitmap bmpPrev;

    // check for previous page
    if ( m_page )
    {
        // send the event to the old page
        wxEmbeddedWizardEvent event(wxEVT_EMBEDDED_WIZARD_PAGE_CHANGING, GetId(),
                            goingForward, m_page);
        if ( m_page->GetEventHandler()->ProcessEvent(event) &&
             !event.IsAllowed() )
        {
            // vetoed by the page
            return false;
        }

        m_page->Hide();

        bmpPrev = m_page->GetBitmap();

        if ( !m_usingSizer )
            m_sizerBmpAndPage->Detach(m_page);
    }

    // is this the end?
    if ( !page )
    {
        // terminate successfully
#if 0
        if ( IsModal() )
        {
            EndModal(wxID_OK);
        }
        else
#endif
        {
            // JACS TODO: what behaviour when we've finished?
            SetReturnCode(wxID_OK);
            //Hide();
        }

        // and notify the user code (this is especially useful for modeless
        // wizards)
        wxEmbeddedWizardEvent event(wxEVT_EMBEDDED_WIZARD_FINISHED, GetId(), false, m_page);
        (void)GetEventHandler()->ProcessEvent(event);

        m_page = NULL;

        return true;
    }

    // notice that we change m_page only here so that wxEVT_EMBEDDED_WIZARD_FINISHED
    // event above could still use the correct (i.e. old) value of m_page
    m_page = page;

    // position and show the new page
    (void)m_page->TransferDataToWindow();

    if ( m_usingSizer )
    {
        // wxEmbeddedWizardSizer::RecalcSizes wants to be called when m_page changes
        m_sizerPage->RecalcSizes();
    }
    else // pages are not managed by the sizer
    {
        m_sizerBmpAndPage->Add(m_page, flags);
        m_sizerBmpAndPage->SetItemMinSize(m_page, GetPageSize());
    }

#if wxUSE_STATBMP
    // update the bitmap if:it changed
    wxBitmap bmp;
    if ( m_statbmp )
    {
        bmp = m_page->GetBitmap();
        if ( !bmp.IsOk() )
            bmp = m_bitmap;

        if ( !bmpPrev.IsOk() )
            bmpPrev = m_bitmap;

        if (!GetBitmapPlacement())
        {
            if ( !bmp.IsSameAs(bmpPrev) )
                m_statbmp->SetBitmap(bmp);
        }
    }
#endif // wxUSE_STATBMP


    // and update the buttons state
    m_btnPrev->Enable(m_page != m_firstpage);

    const bool hasNext = HasNextPage(m_page);
    const wxString label = hasNext ? _("&Next >") : _("&Finish");
    if ( label != m_btnNext->GetLabel() )
        m_btnNext->SetLabel(label);

    m_btnNext->SetDefault();


    // send the change event to the new page now
    wxEmbeddedWizardEvent event(wxEVT_EMBEDDED_WIZARD_PAGE_CHANGED, GetId(), goingForward, m_page);
    (void)m_page->GetEventHandler()->ProcessEvent(event);

    // and finally show it
    m_page->Show();
    m_page->SetFocus();

    if ( !m_usingSizer )
        m_sizerBmpAndPage->Layout();

    if ( !m_started )
    {
        m_started = true;

        DoWizardLayout();
    }

    if (GetBitmapPlacement() && m_statbmp)
    {
        ResizeBitmap(bmp);

        if ( !bmp.IsSameAs(bmpPrev) )
            m_statbmp->SetBitmap(bmp);

        if (m_usingSizer)
            m_sizerPage->RecalcSizes();
    }

    wxEmbeddedWizardEvent pageShownEvent(wxEVT_EMBEDDED_WIZARD_PAGE_SHOWN, GetId(),
        goingForward, m_page);
    m_page->GetEventHandler()->ProcessEvent(pageShownEvent);

    return true;
}

/// Do fit, and adjust to screen size if necessary
void wxEmbeddedWizard::DoWizardLayout()
{
    // JACS TODO
    Layout();
#if 0
    if ( wxSystemSettings::GetScreenType() > wxSYS_SCREEN_PDA )
    {
        if (CanDoLayoutAdaptation())
            DoLayoutAdaptation();
        else
            GetSizer()->SetSizeHints(this);
#if 0
        if ( m_posWizard == wxDefaultPosition )
            CentreOnScreen();
#endif
    }

    SetLayoutAdaptationDone(true);
#endif
}

bool wxEmbeddedWizard::RunWizard(wxEmbeddedWizardPage *firstPage)
{
    wxCHECK_MSG( firstPage, false, wxT("can't run empty wizard") );

    m_firstpage = firstPage;

    // can't return false here because there is no old page
    (void)ShowPage(firstPage, true /* forward */);

    //m_wasModal = true;
    m_wasModal = false;

    SetReturnCode(-1);

    // JACS TODO
    Show();
    return true;
    //return ShowModal() == wxID_OK;
}

wxEmbeddedWizardPage *wxEmbeddedWizard::GetCurrentPage() const
{
    return m_page;
}

wxSize wxEmbeddedWizard::GetPageSize() const
{
    // default width and height of the page
    int DEFAULT_PAGE_WIDTH,
        DEFAULT_PAGE_HEIGHT;
    if ( wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA )
    {
        // Make the default page size small enough to fit on screen
        DEFAULT_PAGE_WIDTH = wxSystemSettings::GetMetric(wxSYS_SCREEN_X) / 2;
        DEFAULT_PAGE_HEIGHT = wxSystemSettings::GetMetric(wxSYS_SCREEN_Y) / 2;
    }
    else // !PDA
    {
        DEFAULT_PAGE_WIDTH =
        DEFAULT_PAGE_HEIGHT = 270;
    }

    // start with default minimal size
    wxSize pageSize(DEFAULT_PAGE_WIDTH, DEFAULT_PAGE_HEIGHT);

    // make the page at least as big as specified by user
    pageSize.IncTo(m_sizePage);

    if ( m_statbmp )
    {
        // make the page at least as tall as the bitmap
        pageSize.IncTo(wxSize(0, HiDPI::GetScaledBitmapHeight(m_bitmap)));
    }

    if ( m_usingSizer )
    {
        // make it big enough to contain all pages added to the sizer
        pageSize.IncTo(m_sizerPage->GetMaxChildSize());
    }

    return pageSize;
}

wxSizer *wxEmbeddedWizard::GetPageAreaSizer() const
{
    return m_sizerPage;
}

void wxEmbeddedWizard::SetBorder(int border)
{
    wxCHECK_RET(!m_started, wxT("wxEmbeddedWizard::SetBorder after RunWizard"));

    m_border = border;
}

void wxEmbeddedWizard::OnCancel(wxCommandEvent& WXUNUSED(eventUnused))
{
    // this function probably can never be called when we don't have an active
    // page, but a small extra check won't hurt
    wxWindow *win = m_page ? (wxWindow *)m_page : (wxWindow *)this;

    wxEmbeddedWizardEvent event(wxEVT_EMBEDDED_WIZARD_CANCEL, GetId(), false, m_page);
    if ( !win->GetEventHandler()->ProcessEvent(event) || event.IsAllowed() )
    {
        // no objections - close the dialog
#if 0
        if(IsModal())
        {
            EndModal(wxID_CANCEL);
        }
        else
#endif
        {
            // JACS TODO
            SetReturnCode(wxID_CANCEL);
            //Hide();
        }
    }
    //else: request to Cancel ignored
}

void wxEmbeddedWizard::OnBackOrNext(wxCommandEvent& event)
{
    wxASSERT_MSG( (event.GetEventObject() == m_btnNext) ||
                  (event.GetEventObject() == m_btnPrev),
                  wxT("unknown button") );

    wxCHECK_RET( m_page, wxT("should have a valid current page") );

    // ask the current page first: notice that we do it before calling
    // GetNext/Prev() because the data transferred from the controls of the page
    // may change the value returned by these methods
    if ( !m_page->Validate() || !m_page->TransferDataFromWindow() )
    {
        // the page data is incorrect, don't do anything
        return;
    }

    bool forward = event.GetEventObject() == m_btnNext;

    // Give the application a chance to set state which may influence GetNext()/GetPrev()
    wxEmbeddedWizardEvent eventPreChanged(wxEVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED, GetId(), forward, m_page);
    (void)m_page->GetEventHandler()->ProcessEvent(eventPreChanged);

    if (!eventPreChanged.IsAllowed())
        return;

    wxEmbeddedWizardPage *page;
    if ( forward )
    {
        page = m_page->GetNext();
    }
    else // back
    {
        page = m_page->GetPrev();

        wxASSERT_MSG( page, wxT("\"<Back\" button should have been disabled") );
    }

    // just pass to the new page (or maybe not - but we don't care here)
    (void)ShowPage(page, forward);
}

void wxEmbeddedWizard::OnHelp(wxCommandEvent& WXUNUSED(event))
{
    // this function probably can never be called when we don't have an active
    // page, but a small extra check won't hurt
    if(m_page != NULL)
    {
        // Create and send the help event to the specific page handler
        // event data contains the active page so that context-sensitive
        // help is possible
        wxEmbeddedWizardEvent eventHelp(wxEVT_EMBEDDED_WIZARD_HELP, GetId(), true, m_page);
        (void)m_page->GetEventHandler()->ProcessEvent(eventHelp);
    }
}

void wxEmbeddedWizard::OnWizEvent(wxEmbeddedWizardEvent& event)
{
    // the dialogs have wxWS_EX_BLOCK_EVENTS style on by default but we want to
    // propagate wxEVT_EMBEDDED_WIZARD_XXX to the parent (if any), so do it manually
    if ( !(GetExtraStyle() & wxWS_EX_BLOCK_EVENTS) )
    {
        // the event will be propagated anyhow
        event.Skip();
    }
    else
    {
        wxWindow *parent = GetParent();

        if ( !parent || !parent->GetEventHandler()->ProcessEvent(event) )
        {
            event.Skip();
        }
    }

    // TODO: what happens when finished? Leave to application?
#if 0
    if ( ( !m_wasModal ) &&
         event.IsAllowed() &&
         ( event.GetEventType() == wxEVT_EMBEDDED_WIZARD_FINISHED ||
           event.GetEventType() == wxEVT_EMBEDDED_WIZARD_CANCEL
         )
       )
    {
        Destroy();
    }
#endif
}

void wxEmbeddedWizard::SetBitmap(const wxBitmap& bitmap)
{
    m_bitmap = bitmap;
    if (m_statbmp)
        m_statbmp->SetBitmap(m_bitmap);
}

// ----------------------------------------------------------------------------
// wxEmbeddedWizardEvent
// ----------------------------------------------------------------------------

wxEmbeddedWizardEvent::wxEmbeddedWizardEvent(wxEventType type, int id, bool direction, wxEmbeddedWizardPage* page)
             : wxNotifyEvent(type, id)
{
    // Modified 10-20-2001 Robert Cavanaugh
    // add the active page to the event data
    m_direction = direction;
    m_page = page;
}

#if 0
/// Do the adaptation
bool wxEmbeddedWizard::DoLayoutAdaptation()
{
    wxWindowList windows;
    wxWindowList pages;

    // Make all the pages (that use sizers) scrollable
    for ( wxSizerItemList::compatibility_iterator node = m_sizerPage->GetChildren().GetFirst(); node; node = node->GetNext() )
    {
        wxSizerItem * const item = node->GetData();
        if ( item->IsWindow() )
        {
            wxEmbeddedWizardPage* page = wxDynamicCast(item->GetWindow(), wxEmbeddedWizardPage);
            if (page)
            {
                while (page)
                {
                    if (!pages.Find(page) && page->GetSizer())
                    {
                        // Create a scrolled window and reparent
                        wxScrolledWindow* scrolledWindow = new wxScrolledWindow(page, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL|wxVSCROLL|wxHSCROLL|wxBORDER_NONE);
                        wxSizer* oldSizer = page->GetSizer();

                        wxSizer* newSizer = new wxBoxSizer(wxVERTICAL);
                        newSizer->Add(scrolledWindow,1, wxEXPAND, 0);

                        page->SetSizer(newSizer, false /* don't delete the old sizer */);

                        scrolledWindow->SetSizer(oldSizer);

                        wxStandardDialogLayoutAdapter::DoReparentControls(page, scrolledWindow);

                        pages.Append(page);
                        windows.Append(scrolledWindow);
                    }
                    page = page->GetNext();
                }
            }
        }
    }

    wxStandardDialogLayoutAdapter::DoFitWithScrolling(this, windows);

    // Size event doesn't get sent soon enough on wxGTK
    DoLayout();

    SetLayoutAdaptationDone(true);

    return true;
}
#endif

bool wxEmbeddedWizard::ResizeBitmap(wxBitmap& bmp)
{
    if (!GetBitmapPlacement())
        return false;

    if (bmp.IsOk())
    {
        wxSize pageSize = m_sizerPage->GetSize();
        if (pageSize == wxSize(0,0))
            pageSize = GetPageSize();
        int bitmapWidth = wxMax(HiDPI::GetScaledBitmapWidth(bmp), GetMinimumBitmapWidth());
        int bitmapHeight = pageSize.y;

        if (!m_statbmp->GetBitmap().IsOk() || HiDPI::GetScaledBitmapHeight(m_statbmp->GetBitmap()) != bitmapHeight)
        {
            wxBitmap bitmap(bitmapWidth, bitmapHeight);
            {
                wxMemoryDC dc;
                dc.SelectObject(bitmap);
                dc.SetBackground(wxBrush(m_bitmapBackgroundColour));
                dc.Clear();

                if (GetBitmapPlacement() & wxWIZARD_TILE)
                {
                    TileBitmap(wxRect(0, 0, bitmapWidth, bitmapHeight), dc, bmp);
                }
                else
                {
                    int x, y;

                    if (GetBitmapPlacement() & wxWIZARD_HALIGN_LEFT)
                        x = 0;
                    else if (GetBitmapPlacement() & wxWIZARD_HALIGN_RIGHT)
                        x = bitmapWidth - HiDPI::GetScaledBitmapWidth(bmp);
                    else
                        x = (bitmapWidth - HiDPI::GetScaledBitmapWidth(bmp))/2;

                    if (GetBitmapPlacement() & wxWIZARD_VALIGN_TOP)
                        y = 0;
                    else if (GetBitmapPlacement() & wxWIZARD_VALIGN_BOTTOM)
                        y = bitmapHeight - HiDPI::GetScaledBitmapHeight(bmp);
                    else
                        y = (bitmapHeight - HiDPI::GetScaledBitmapHeight(bmp))/2;

                    dc.DrawBitmap(bmp, x, y, true);
                    dc.SelectObject(wxNullBitmap);
                }
            }

            bmp = bitmap;
        }
    }

    return true;
}

bool wxEmbeddedWizard::TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap)
{
    int w = HiDPI::GetScaledBitmapWidth(bitmap);
    int h = HiDPI::GetScaledBitmapHeight(bitmap);

    wxMemoryDC dcMem;

    dcMem.SelectObjectAsSource(bitmap);

    int i, j;
    for (i = rect.x; i < rect.x + rect.width; i += w)
    {
        for (j = rect.y; j < rect.y + rect.height; j+= h)
            dc.Blit(i, j, HiDPI::GetScaledBitmapWidth(bitmap), HiDPI::GetScaledBitmapHeight(bitmap), & dcMem, 0, 0);
    }
    dcMem.SelectObject(wxNullBitmap);

    return true;
}

