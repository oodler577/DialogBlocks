///////////////////////////////////////////////////////////////////////////////
// Name:        wbwizard.h
// Purpose:     declaration of panel-based emulation of generic wxWizard class
// Author:      Vadim Zeitlin
// Modified by: Julian Smart
// Created:     28.09.99
// RCS-ID:      $Id: wbwizard.h,v 1.2 2007/01/16 01:48:24 anthemion Exp $
// Copyright:   (c) 1999 Vadim Zeitlin <zeitlin@dptmaths.ens-cachan.fr>
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// wxWizard
// ----------------------------------------------------------------------------

#ifndef __WBWIZARD_H_
#define __WBWIZARD_H_

class WXDLLEXPORT wxButton;
class WXDLLEXPORT wxStaticBitmap;
class WXDLLEXPORT wxWizardEvent;
class wbWizard;
class wbWizardPageProxy;

// For wbDialogPanel
#include "wbdocview.h"

// ----------------------------------------------------------------------------
// wbWizardPage is one of the wizards screen: it must know what are the
// following and preceding pages (which may be NULL for the first/last page).
//
// Other than GetNext/Prev() functions, wbWizardPage is just a panel and may be
// used as such (i.e. controls may be placed directly on it &c).
// ----------------------------------------------------------------------------

class WXDLLEXPORT wbWizardPage : public wbDialogPanel
{
public:
    wbWizardPage() { Init(); }
    ~wbWizardPage() ;

    // ctor accepts an optional bitmap which will be used for this page instead
    // of the default one for this wizard (should be of the same size). Notice
    // that no other parameters are needed because the wizard will resize and
    // reposition the page anyhow
    wbWizardPage(wbWizardPageProxy* proxy, wbWizard *parent,
                 const wxBitmap& bitmap = wxNullBitmap,
                 const wxChar* resource = NULL);

    bool Create(wbWizardPageProxy* proxy, wbWizard *parent,
                const wxBitmap& bitmap = wxNullBitmap,
                const wxChar* resource = NULL);

    // these functions are used by the wizard to show another page when the
    // user chooses "Back" or "Next" button
    virtual wbWizardPage *GetPrev() const = 0;
    virtual wbWizardPage *GetNext() const = 0;

    // default GetBitmap() will just return m_bitmap which is ok in 99% of
    // cases - override this method if you want to create the bitmap to be used
    // dynamically or to do something even more fancy. It's ok to return
    // wxNullBitmap from here - the default one will be used then.
    virtual wxBitmap GetBitmap() const { return m_bitmap; }

    // Added JACS: sets the bitmap
    virtual void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }
//    wbWizardPageProxy* GetProxy() { return m_proxy; }

protected:
    // common part of ctors:
    void Init();

    wxBitmap m_bitmap;
//    wbWizardPageProxy*    m_proxy;

private:
    DECLARE_ABSTRACT_CLASS(wbWizardPage)
};

// ----------------------------------------------------------------------------
// wbWizardPageSimple just returns the pointers given to the ctor and is useful
// to create a simple wizard where the order of pages never changes.
//
// OTOH, it is also possible to dynamicly decide which page to return (i.e.
// depending on the user's choices) as the wizard sample shows - in order to do
// this, you must derive from wbWizardPage directly.
// ----------------------------------------------------------------------------

class WXDLLEXPORT wbWizardPageSimple : public wbWizardPage
{
public:
    wbWizardPageSimple() { Init(); }

    // ctor takes the previous and next pages
    wbWizardPageSimple(wbWizardPageProxy* proxy, wbWizard *parent,
                       wbWizardPage *prev = (wbWizardPage *)NULL,
                       wbWizardPage *next = (wbWizardPage *)NULL,
                       const wxBitmap& bitmap = wxNullBitmap,
                       const wxChar* resource = NULL)
    {
        Create(proxy, parent, prev, next, bitmap, resource);
    }

    bool Create(wbWizardPageProxy* proxy = NULL, wbWizard *parent = NULL, // let it be default ctor too
                wbWizardPage *prev = (wbWizardPage *)NULL,
                wbWizardPage *next = (wbWizardPage *)NULL,
                const wxBitmap& bitmap = wxNullBitmap,
                const wxChar* resource = NULL)
    {
        m_prev = prev;
        m_next = next;
        return wbWizardPage::Create(proxy, parent, bitmap, resource);
    }

    // the pointers may be also set later - but before starting the wizard
    void SetPrev(wbWizardPage *prev) { m_prev = prev; }
    void SetNext(wbWizardPage *next) { m_next = next; }

    // a convenience function to make the pages follow each other
    static void Chain(wbWizardPageSimple *first, wbWizardPageSimple *second)
    {
        wxCHECK_RET( first && second,
                     wxT("NULL passed to wbWizardPageSimple::Chain") );

        first->SetNext(second);
        second->SetPrev(first);
    }

    // base class pure virtuals
    virtual wbWizardPage *GetPrev() const;
    virtual wbWizardPage *GetNext() const;

private:
    // common part of ctors:
    void Init()
    {
        m_prev = m_next = NULL;
    }

    // pointers are private, the derived classes shouldn't mess with them -
    // just derive from wbWizardPage directly to implement different behaviour
    wbWizardPage *m_prev,
                 *m_next;

    DECLARE_DYNAMIC_CLASS(wbWizardPageSimple)
    DECLARE_NO_COPY_CLASS(wbWizardPageSimple)
};


// ----------------------------------------------------------------------------
// wbWizard
// ----------------------------------------------------------------------------

class WXDLLEXPORT wbWizardBase : public wbDialogPanel
{
public:
    /*
       The derived class (i.e. the real wbWizard) has a ctor and Create()
       function taking the following arguments:

        wbWizard(wxWindow *parent,
                 int id = -1,
                 const wxString& title = wxEmptyString,
                 const wxBitmap& bitmap = wxNullBitmap,
                 const wxPoint& pos = wxDefaultPosition);
    */

    // executes the wizard starting from the given page, returns TRUE if it was
    // successfully finished, FALSE if user cancelled it
    virtual bool RunWizard(wbWizardPage *firstPage) = 0;

    // get the current page (NULL if RunWizard() isn't running)
    virtual wbWizardPage *GetCurrentPage() const = 0;

    // set the min size which should be available for the pages: a
    // wizard will take into account the size of the bitmap (if any)
    // itself and will never be less than some predefined fixed size
    virtual void SetPageSize(const wxSize& size) = 0;

    // get the size available for the page: the wizards are not resizeable, so
    // this size doesn't change
    virtual wxSize GetPageSize() const = 0;

    // set the best size for the wizard, i.e. make it big enough to contain all
    // of the pages starting from the given one
    //
    // this function may be called several times and possible with different
    // pages in which case it will only increase the page size if needed (this
    // may be useful if not all pages are accessible from the first one by
    // default)
    virtual void FitToPage(const wbWizardPage *firstPage) = 0;

    // the methods below may be overridden by the derived classes to provide
    // custom logic for determining the pages order

    virtual bool HasNextPage(wbWizardPage *page)
        { return page->GetNext() != NULL; }

    virtual bool HasPrevPage(wbWizardPage *page)
        { return page->GetPrev() != NULL; }
};


class WXDLLEXPORT wbWizard : public wbWizardBase
{
public:
    // ctor
    wbWizard() { Init(); }
    wbWizard(wxWindow *parent,
             int id = -1,
             const wxString& title = wxEmptyString,
             const wxBitmap& bitmap = wxNullBitmap,
             const wxPoint& pos = wxDefaultPosition,
             long style = wxDEFAULT_DIALOG_STYLE)
    {
        Init();
        Create(parent, id, title, bitmap, pos);
    }
    bool Create(wxWindow *parent,
             int id = -1,
             const wxString& title = wxEmptyString,
             const wxBitmap& bitmap = wxNullBitmap,
             const wxPoint& pos = wxDefaultPosition,
             long style = wxDEFAULT_DIALOG_STYLE);
    void Init();

    // implement base class pure virtuals
    virtual bool RunWizard(wbWizardPage *firstPage);
    virtual wbWizardPage *GetCurrentPage() const;
    virtual void SetPageSize(const wxSize& size);
    virtual wxSize GetPageSize() const;
    virtual void FitToPage(const wbWizardPage *firstPage);

    // implementation only from now on
    // -------------------------------

    // is the wizard running?
    bool IsRunning() const { return m_page != NULL; }

    // show the prev/next page, but call TransferDataFromWindow on the current
    // page first and return FALSE without changing the page if
    // TransferDataFromWindow() returns FALSE - otherwise, returns TRUE
    // If force is true, show page even if was shown before.
    bool ShowPage(wbWizardPage *page, bool goingForward = TRUE, bool force = FALSE);

    // do fill the dialog with controls
    // this is app-overridable to, for example, set help and tooltip text
    virtual void DoCreateControls();

    // Added JACS: this is to allow resetting of the
    // wizard when we add controls in a page.
    virtual void ClearControls();

    // Added JACS: sets the default bitmap
    virtual void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }

    // Added JACS: sets the current page
    virtual void SetCurrentPage(wbWizardPage* page) { m_page = page; }

private:
    // was the dialog really created?
    bool WasCreated() const { return m_btnPrev != NULL; }

    // event handlers
    void OnCancel(wxCommandEvent& event);
    void OnBackOrNext(wxCommandEvent& event);
    void OnHelp(wxCommandEvent& event);

    void OnWizEvent(wxWizardEvent& event);

    // the page size requested by user
    wxSize m_sizePage;

    // the dialog position from the ctor
    wxPoint m_posWizard;

    // wizard dimensions
    int          m_x, m_y;      // the origin for the pages
    int          m_width,       // the size of the page itself
                 m_height;      // (total width is m_width + m_x)

    // wizard state
    wbWizardPage *m_page;       // the current page or NULL
    wxBitmap      m_bitmap;     // the default bitmap to show

    // wizard controls
    wxButton    *m_btnPrev,     // the "<Back" button
                *m_btnNext;     // the "Next>" or "Finish" button
    wxStaticBitmap *m_statbmp;  // the control for the bitmap

    DECLARE_DYNAMIC_CLASS(wbWizard)
    DECLARE_EVENT_TABLE()
    DECLARE_NO_COPY_CLASS(wbWizard)
};

#endif
    // __WBWIZARD_H_
