///////////////////////////////////////////////////////////////////////////////
// Name:        wx/wizard.h
// Purpose:     wxEmbeddedWizard class: a GUI control presenting the user with a
//              sequence of dialogs which allows to simply perform some task
// Author:      Vadim Zeitlin (partly based on work by Ron Kuris and Kevin B.
//              Smith)
// Modified by: Robert Cavanaugh
//              Added capability to use .WXR resource files in Wizard pages
//              Added wxWIZARD_HELP event
//              Robert Vazan (sizers)
// Created:     15.08.99
// Copyright:   (c) 1999 Vadim Zeitlin <zeitlin@dptmaths.ens-cachan.fr>
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_EMBEDDEDWIZARD_H_
#define _WX_EMBEDDEDWIZARD_H_

#include "wx/defs.h"

// ----------------------------------------------------------------------------
// headers and other simple declarations
// ----------------------------------------------------------------------------

#include "wx/panel.h"
#include "wx/event.h"       // wxEVT_XXX constants
#include "wx/bitmap.h"

// Extended style to specify a help button
#define wxWIZARD_EX_HELPBUTTON   0x00000010

// Placement flags
#define wxWIZARD_VALIGN_TOP       0x01
#define wxWIZARD_VALIGN_CENTRE    0x02
#define wxWIZARD_VALIGN_BOTTOM    0x04
#define wxWIZARD_HALIGN_LEFT      0x08
#define wxWIZARD_HALIGN_CENTRE    0x10
#define wxWIZARD_HALIGN_RIGHT     0x20
#define wxWIZARD_TILE             0x40

// forward declarations
class WXDLLIMPEXP_FWD_ADV wxEmbeddedWizard;

#if !wxCHECK_VERSION(3,0,0)
#define wxOVERRIDE
#endif

// ----------------------------------------------------------------------------
// wxEmbeddedWizardPage is one of the wizards screen: it must know what are the
// following and preceding pages (which may be NULL for the first/last page).
//
// Other than GetNext/Prev() functions, wxEmbeddedWizardPage is just a panel and may be
// used as such (i.e. controls may be placed directly on it &c).
// ----------------------------------------------------------------------------

class WXDLLIMPEXP_ADV wxEmbeddedWizardPage : public wxPanel
{
public:
    wxEmbeddedWizardPage() { Init(); }

    // ctor accepts an optional bitmap which will be used for this page instead
    // of the default one for this wizard (should be of the same size). Notice
    // that no other parameters are needed because the wizard will resize and
    // reposition the page anyhow
    wxEmbeddedWizardPage(wxEmbeddedWizard *parent,
                 const wxBitmap& bitmap = wxNullBitmap);

    bool Create(wxEmbeddedWizard *parent,
                const wxBitmap& bitmap = wxNullBitmap);

    // these functions are used by the wizard to show another page when the
    // user chooses "Back" or "Next" button
    virtual wxEmbeddedWizardPage *GetPrev() const = 0;
    virtual wxEmbeddedWizardPage *GetNext() const = 0;

    //virtual void SetCustomPreviousPage(wxEmbeddedWizardPage* page) { m_customPreviousPage = gae; }
    //virtual wxEmbeddedWizardPage* GetCustomPreviousPage() const { return m_customPreviousPage; }

    // default GetBitmap() will just return m_bitmap which is ok in 99% of
    // cases - override this method if you want to create the bitmap to be used
    // dynamically or to do something even more fancy. It's ok to return
    // wxNullBitmap from here - the default one will be used then.
    virtual wxBitmap GetBitmap() const { return m_bitmap; }

#if wxUSE_VALIDATORS
    // Override the base functions to allow a validator to be assigned to this page.
    virtual bool TransferDataToWindow() wxOVERRIDE
    {
        return GetValidator() ? GetValidator()->TransferToWindow()
                              : wxPanel::TransferDataToWindow();
    }

    virtual bool TransferDataFromWindow() wxOVERRIDE
    {
        return GetValidator() ? GetValidator()->TransferFromWindow()
                              : wxPanel::TransferDataFromWindow();
    }

    virtual bool Validate() wxOVERRIDE
    {
        return GetValidator() ? GetValidator()->Validate(this)
                              : wxPanel::Validate();
    }
#endif // wxUSE_VALIDATORS

protected:
    // common part of ctors:
    void Init();

    wxBitmap m_bitmap;

    // Optionally set this to change backward path
    //wxEmbeddedWizardPage* m_customPreviousPage;

private:
    DECLARE_DYNAMIC_CLASS_NO_COPY(wxEmbeddedWizardPage);
};

// ----------------------------------------------------------------------------
// wxEmbeddedWizardPageSimple just returns the pointers given to the ctor and is useful
// to create a simple wizard where the order of pages never changes.
//
// OTOH, it is also possible to dynamically decide which page to return (i.e.
// depending on the user's choices) as the wizard sample shows - in order to do
// this, you must derive from wxEmbeddedWizardPage directly.
// ----------------------------------------------------------------------------

class WXDLLIMPEXP_ADV wxEmbeddedWizardPageSimple : public wxEmbeddedWizardPage
{
public:
    wxEmbeddedWizardPageSimple() { Init(); }

    // ctor takes the previous and next pages
    wxEmbeddedWizardPageSimple(wxEmbeddedWizard *parent,
                       wxEmbeddedWizardPage *prev = NULL,
                       wxEmbeddedWizardPage *next = NULL,
                       const wxBitmap& bitmap = wxNullBitmap)
    {
        Create(parent, prev, next, bitmap);
    }

    bool Create(wxEmbeddedWizard *parent = NULL, // let it be default ctor too
                wxEmbeddedWizardPage *prev = NULL,
                wxEmbeddedWizardPage *next = NULL,
                const wxBitmap& bitmap = wxNullBitmap)
    {
        m_prev = prev;
        m_next = next;
        return wxEmbeddedWizardPage::Create(parent, bitmap);
    }

    // the pointers may be also set later - but before starting the wizard
    void SetPrev(wxEmbeddedWizardPage *prev) { m_prev = prev; }
    void SetNext(wxEmbeddedWizardPage *next) { m_next = next; }

    // Convenience functions to make the pages follow each other without having
    // to call their SetPrev() or SetNext() explicitly.
    wxEmbeddedWizardPageSimple& Chain(wxEmbeddedWizardPageSimple* next)
    {
        SetNext(next);
        next->SetPrev(this);
        return *next;
    }

    static void Chain(wxEmbeddedWizardPageSimple *first, wxEmbeddedWizardPageSimple *second)
    {
        wxCHECK_RET( first && second,
                     wxT("NULL passed to wxEmbeddedWizardPageSimple::Chain") );

        first->SetNext(second);
        second->SetPrev(first);
    }

    // base class pure virtuals
    virtual wxEmbeddedWizardPage *GetPrev() const wxOVERRIDE;
    virtual wxEmbeddedWizardPage *GetNext() const wxOVERRIDE;

private:
    // common part of ctors:
    void Init()
    {
        m_prev = m_next = NULL;
    }

    // pointers are private, the derived classes shouldn't mess with them -
    // just derive from wxEmbeddedWizardPage directly to implement different behaviour
    wxEmbeddedWizardPage *m_prev,
                 *m_next;

    DECLARE_DYNAMIC_CLASS_NO_COPY(wxEmbeddedWizardPageSimple);
};

// ----------------------------------------------------------------------------
// wxEmbeddedWizard
// ----------------------------------------------------------------------------

class WXDLLIMPEXP_ADV wxEmbeddedWizardBase : public wxPanel
{
public:
    /*
       The derived class (i.e. the real wxEmbeddedWizard) has a ctor and Create()
       function taking the following arguments:

        wxEmbeddedWizard(wxWindow *parent,
                 int id = wxID_ANY,
                 const wxString& title = wxEmptyString,
                 const wxBitmap& bitmap = wxNullBitmap,
                 const wxPoint& pos = wxDefaultPosition,
                 long style = wxDEFAULT_DIALOG_STYLE);
    */
    wxEmbeddedWizardBase() { }

    // executes the wizard starting from the given page, returns true if it was
    // successfully finished, false if user cancelled it
    virtual bool RunWizard(wxEmbeddedWizardPage *firstPage) = 0;

    // get the current page (NULL if RunWizard() isn't running)
    virtual wxEmbeddedWizardPage *GetCurrentPage() const = 0;

    // set the min size which should be available for the pages: a
    // wizard will take into account the size of the bitmap (if any)
    // itself and will never be less than some predefined fixed size
    virtual void SetPageSize(const wxSize& size) = 0;

    // get the size available for the page
    virtual wxSize GetPageSize() const = 0;

    // set the best size for the wizard, i.e. make it big enough to contain all
    // of the pages starting from the given one
    //
    // this function may be called several times and possible with different
    // pages in which case it will only increase the page size if needed (this
    // may be useful if not all pages are accessible from the first one by
    // default)
    virtual void FitToPage(const wxEmbeddedWizardPage *firstPage) = 0;

    // Adding pages to page area sizer enlarges wizard
    virtual wxSizer *GetPageAreaSizer() const = 0;

    // Set border around page area. Default is 0 if you add at least one
    // page to GetPageAreaSizer and 5 if you don't.
    virtual void SetBorder(int border) = 0;

    // the methods below may be overridden by the derived classes to provide
    // custom logic for determining the pages order

    virtual bool HasNextPage(wxEmbeddedWizardPage *page)
        { return page->GetNext() != NULL; }

    virtual bool HasPrevPage(wxEmbeddedWizardPage *page)
        { return page->GetPrev() != NULL; }

    /// Override these functions to stop InitDialog from calling TransferDataToWindow
    /// for _all_ pages when the wizard starts. Instead 'ShowPage' will call
    /// TransferDataToWindow for the first page only.
    bool TransferDataToWindow() wxOVERRIDE { return true; }
    bool TransferDataFromWindow() wxOVERRIDE { return true; }
    bool Validate() wxOVERRIDE { return true; }

private:
    DECLARE_NO_COPY_CLASS(wxEmbeddedWizardBase);
};

class WXDLLIMPEXP_FWD_CORE wxButton;
class WXDLLIMPEXP_FWD_CORE wxStaticBitmap;
class WXDLLIMPEXP_FWD_ADV wxEmbeddedWizardEvent;
class WXDLLIMPEXP_FWD_CORE wxBoxSizer;
class WXDLLIMPEXP_FWD_ADV wxEmbeddedWizardSizer;

class WXDLLIMPEXP_ADV wxEmbeddedWizard : public wxEmbeddedWizardBase
{
public:
    // ctor
    wxEmbeddedWizard() { Init(); }
    wxEmbeddedWizard(wxWindow *parent,
             int id = wxID_ANY,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& sz = wxDefaultSize,
             long style = wxDEFAULT_DIALOG_STYLE)
    {
        Init();
        Create(parent, id, pos, sz, style);
    }
    bool Create(wxWindow *parent,
             int id = wxID_ANY,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& sz = wxDefaultSize,
             long style = wxDEFAULT_DIALOG_STYLE);
    void Init();
    virtual ~wxEmbeddedWizard();

    // implement base class pure virtuals
    virtual bool RunWizard(wxEmbeddedWizardPage *firstPage) wxOVERRIDE;
    virtual wxEmbeddedWizardPage *GetCurrentPage() const wxOVERRIDE;
    virtual void SetPageSize(const wxSize& size) wxOVERRIDE;
    virtual wxSize GetPageSize() const wxOVERRIDE;
    virtual void FitToPage(const wxEmbeddedWizardPage *firstPage) wxOVERRIDE;
    virtual wxSizer *GetPageAreaSizer() const wxOVERRIDE;
    virtual void SetBorder(int border) wxOVERRIDE;

    /// set/get bitmap
    const wxBitmap& GetBitmap() const { return m_bitmap; }
    void SetBitmap(const wxBitmap& bitmap);

    // implementation only from now on
    // -------------------------------

    // is the wizard running?
    bool IsRunning() const { return m_page != NULL; }

    // JACS: get the current page
    wxEmbeddedWizardPage* GetPage() const { return m_page; }

    // show the prev/next page, but call TransferDataFromWindow on the current
    // page first and return false without changing the page if
    // TransferDataFromWindow() returns false - otherwise, returns true
    virtual bool ShowPage(wxEmbeddedWizardPage *page, bool goingForward = true);

    // do fill the dialog with controls
    // this is app-overridable to, for example, set help and tooltip text
    virtual void DoCreateControls();

    // Do the adaptation
    // virtual bool DoLayoutAdaptation() wxOVERRIDE;

    // Set/get bitmap background colour
    void SetBitmapBackgroundColour(const wxColour& colour) { m_bitmapBackgroundColour = colour; }
    const wxColour& GetBitmapBackgroundColour() const { return m_bitmapBackgroundColour; }

    // Set/get bitmap placement (centred, tiled etc.)
    void SetBitmapPlacement(int placement) { m_bitmapPlacement = placement; }
    int GetBitmapPlacement() const { return m_bitmapPlacement; }

    // Set/get minimum bitmap width
    void SetMinimumBitmapWidth(int w) { m_bitmapMinimumWidth = w; }
    int GetMinimumBitmapWidth() const { return m_bitmapMinimumWidth; }

    // Set/get return code
    void SetReturnCode(int code) { m_returnCode = code; }
    int GetReturnCode() const { return m_returnCode; }

    // Text for the Cancel button, e.g. Start Again
    const wxString& GetCancelButtonLabel() const { return m_cancelButtonLabel; }
    void SetCancelButtonLabel(const wxString& label);

    // Tile bitmap
    static bool TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap);

    // Actual position and size of pages
    wxEmbeddedWizardSizer *GetSizerPage() const { return m_sizerPage; }

protected:
    // for compatibility only, doesn't do anything any more
    void FinishLayout() { }

    // Do fit, and adjust to screen size if necessary
    virtual void DoWizardLayout();

    // Resize bitmap if necessary
    virtual bool ResizeBitmap(wxBitmap& bmp);

    // was the dialog really created?
    bool WasCreated() const { return m_btnPrev != NULL; }

    // event handlers
    void OnCancel(wxCommandEvent& event);
    void OnBackOrNext(wxCommandEvent& event);
    void OnHelp(wxCommandEvent& event);

    void OnWizEvent(wxEmbeddedWizardEvent& event);

    void AddBitmapRow(wxBoxSizer *mainColumn);
    void AddStaticLine(wxBoxSizer *mainColumn);
    void AddBackNextPair(wxBoxSizer *buttonRow);
    void AddButtonRow(wxBoxSizer *mainColumn);

    // the page size requested by user
    wxSize m_sizePage;

    // the dialog position from the ctor
    wxPoint m_posWizard;

    // wizard state
    wxEmbeddedWizardPage *m_page;       // the current page or NULL
    wxEmbeddedWizardPage *m_firstpage;  // the page RunWizard started on or NULL
    wxBitmap      m_bitmap;     // the default bitmap to show

    // wizard controls
    wxButton    *m_btnPrev,     // the "<Back" button
                *m_btnNext,     // the "Next>" or "Finish" button
                *m_btnCancel;   // The Cancel button
    wxStaticBitmap *m_statbmp;  // the control for the bitmap

    // Border around page area sizer requested using SetBorder()
    int m_border;

    // Whether RunWizard() was called
    bool m_started;

    // Whether was modal (modeless has to be destroyed on finish or cancel)
    bool m_wasModal;

    // True if pages are laid out using the sizer
    bool m_usingSizer;

    // Page area sizer will be inserted here with padding
    wxBoxSizer *m_sizerBmpAndPage;

    // Actual position and size of pages
    wxEmbeddedWizardSizer *m_sizerPage;

    // Bitmap background colour if resizing bitmap
    wxColour    m_bitmapBackgroundColour;

    // Bitmap placement flags
    int         m_bitmapPlacement;

    // Minimum bitmap width
    int         m_bitmapMinimumWidth;

    // Return code
    int         m_returnCode;

    // Text for the Cancel button, e.g. Start Again
    wxString    m_cancelButtonLabel;

    friend class wxEmbeddedWizardSizer;

    DECLARE_DYNAMIC_CLASS(wxEmbeddedWizard);
    DECLARE_EVENT_TABLE();
    DECLARE_NO_COPY_CLASS(wxEmbeddedWizard);
};

// ----------------------------------------------------------------------------
// wxEmbeddedWizardEvent class represents an event generated by the wizard: this event
// is first sent to the page itself and, if not processed there, goes up the
// window hierarchy as usual
// ----------------------------------------------------------------------------

class WXDLLIMPEXP_ADV wxEmbeddedWizardEvent : public wxNotifyEvent
{
public:
    wxEmbeddedWizardEvent(wxEventType type = wxEVT_NULL,
                  int id = wxID_ANY,
                  bool direction = true,
                  wxEmbeddedWizardPage* page = NULL);

    // for EVT_EMBEDDED_WIZARD_PAGE_CHANGING, return true if we're going forward or
    // false otherwise and for EVT_EMBEDDED_WIZARD_PAGE_CHANGED return true if we came
    // from the previous page and false if we returned from the next one
    // (this function doesn't make sense for CANCEL events)
    bool GetDirection() const { return m_direction; }

    wxEmbeddedWizardPage*   GetPage() const { return m_page; }

    virtual wxEvent *Clone() const wxOVERRIDE { return new wxEmbeddedWizardEvent(*this); }

private:
    bool m_direction;
    wxEmbeddedWizardPage*    m_page;

    DECLARE_DYNAMIC_CLASS_NO_ASSIGN(wxEmbeddedWizardEvent);
};

// ----------------------------------------------------------------------------
// macros for handling wxEmbeddedWizardEvents
// ----------------------------------------------------------------------------

#if wxCHECK_VERSION(3,0,0)

wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_CHANGED, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_CHANGING, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_CANCEL, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_HELP, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_FINISHED, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_SHOWN, wxEmbeddedWizardEvent );
wxDECLARE_EXPORTED_EVENT( WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED, wxEmbeddedWizardEvent );

#else

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_CHANGED, 900)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_CHANGING, 901)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_CANCEL, 902)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_HELP, 903)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_FINISHED, 903)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_PAGE_SHOWN, 904)
    DECLARE_EXPORTED_EVENT_TYPE(WXDLLIMPEXP_ADV, wxEVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED, 905)
END_DECLARE_EVENT_TYPES()

#endif

typedef void (wxEvtHandler::*wxEmbeddedWizardEventFunction)(wxEmbeddedWizardEvent&);

#ifndef wxEVENT_HANDLER_CAST
#define wxEVENT_HANDLER_CAST(functype, func) ( wxObjectEventFunction )( wxEventFunction )wxStaticCastEvent( functype, &func )
#endif

#define wxEmbeddedWizardEventHandler(func) \
    wxEVENT_HANDLER_CAST(wxEmbeddedWizardEventFunction, func)

#define wx__DECLARE_EMBEDDEDWIZARDEVT(evt, id, fn) \
    wx__DECLARE_EVT1(wxEVT_EMBEDDED_WIZARD_ ## evt, id, wxEmbeddedWizardEventHandler(fn))

// notifies that the page has just been changed (can't be vetoed)
#define EVT_EMBEDDED_WIZARD_PAGE_CHANGED(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(PAGE_CHANGED, id, fn)

// the user pressed "<Back" or "Next>" button and the page is going to be
// changed - unless the event handler vetoes the event
#define EVT_EMBEDDED_WIZARD_PAGE_CHANGING(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(PAGE_CHANGING, id, fn)

// Called before GetNext/GetPrev is called, so that the handler can change state that will be
// used when GetNext/GetPrev is called. PAGE_CHANGING is called too late to influence GetNext/GetPrev.
#define EVT_EMBEDDED_WIZARD_BEFORE_PAGE_CHANGED(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(BEFORE_PAGE_CHANGED, id, fn)

// the user pressed "Cancel" button and the wizard is going to be dismissed -
// unless the event handler vetoes the event
#define EVT_EMBEDDED_WIZARD_CANCEL(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(CANCEL, id, fn)

// the user pressed "Finish" button and the wizard is going to be dismissed -
#define EVT_EMBEDDED_WIZARD_FINISHED(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(FINISHED, id, fn)

// the user pressed "Help" button
#define EVT_EMBEDDED_WIZARD_HELP(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(HELP, id, fn)

// the page was just shown and laid out
#define EVT_EMBEDDED_WIZARD_PAGE_SHOWN(id, fn) wx__DECLARE_EMBEDDEDWIZARDEVT(PAGE_SHOWN, id, fn)

#endif // _WX_EMBEDDEDWIZARD_H_
