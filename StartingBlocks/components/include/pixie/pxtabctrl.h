///////////////////////////////////////////////////////////////////////////////
// Name:        tabctrl.h
// Purpose:     Generic/universal implementation of wxTabCtrl
// Author:      Julian Smart (based on work by Vadim Zeitlin)
// Modified by:
// Created:     2002-11-22
// RCS-ID:      $Id: pxtabctrl.h,v 1.4 2007/01/16 01:49:57 anthemion Exp $
// Copyright:   (c) Julian Smart, Vadim Zeitlin
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_UNIV_TABCTRL_H_
#define _WX_UNIV_TABCTRL_H_

class WXDLLEXPORT wxSpinButton;
class WXDLLEXPORT wxImageList;

// ----------------------------------------------------------------------------
// the actions supported by this control
// ----------------------------------------------------------------------------

// change the page: to the next/previous/given one
#define wxACTION_TABCTRL_NEXT      _T("nexttab")
#define wxACTION_TABCTRL_PREV      _T("prevtab")
#define wxACTION_TABCTRL_GOTO      _T("gototab")

// ----------------------------------------------------------------------------
// pxTabCtrl
// ----------------------------------------------------------------------------

class WXDLLEXPORT pxTabCtrl : public wxControl
{
public:
    // ctors and such
    // --------------

    pxTabCtrl() { Init(); }

    pxTabCtrl(wxWindow *parent,
               wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               long style = 0,
               const wxString& name = wxT("tabCtrl"))
    {
        Init();

        (void)Create(parent, id, pos, size, style, name);
    }

    // quasi ctor
    bool Create(wxWindow *parent,
                wxWindowID id,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                long style = 0,
                const wxString& name = wxT("tabCtrl"));

    // dtor
    virtual ~pxTabCtrl();

    // implement pxTabCtrlBase pure virtuals
    // --------------------------------------

    virtual int SetSelection(int nPage);
    virtual int GetSelection() const { return (int) m_sel; }

    // Get the tab with the current keyboard focus
    // TODO
    int GetCurFocus() const { return -1; }

    // Get the rect corresponding to the tab
    virtual bool GetItemRect(int item, wxRect& rect) const { rect = GetTabRect(item); return TRUE; }

    // Get the number of rows
    virtual int GetRowCount() const { return 1; }

    virtual bool SetItemText(int nPage, const wxString& strText);
    virtual wxString GetItemText(int nPage) const;

    virtual int GetItemImage(int nPage) const;
    virtual bool SetItemImage(int nPage, int nImage);

//    virtual void SetPageSize(const wxSize& size);
    virtual void SetPadding(const wxSize& padding);
    virtual void SetItemSize(const wxSize& sz);

//    virtual wxSize CalcSizeFromPage(const wxSize& sizePage);

    // image list stuff: each page may have an image associated with it (all
    // images belong to the same image list)
    virtual void SetImageList(wxImageList* imageList);

    // as SetImageList() but we will delete the image list ourselves
    void AssignImageList(wxImageList* imageList);

    // get pointer (may be NULL) to the associated image list
    wxImageList* GetImageList() const { return m_imageList; }

    virtual bool DeleteAllItems();

    // Insert an item
    virtual bool InsertItem(int item, const wxString& text, int imageId = -1, void* data = NULL);

#if 0
    virtual bool InsertPage(int nPage,
                            pxTabCtrlPage *pPage,
                            const wxString& strText,
                            bool bSelect = FALSE,
                            int imageId = -1);
#endif

    // get number of items in the control
    int GetItemCount() const { return (int) m_titles.GetCount(); }

    virtual bool DeleteItem(int nPage);

    // style tests
    // -----------

    // return TRUE if all tabs have the same width
    bool FixedSizeTabs() const
    { return (GetWindowStyle() & wxTC_FIXEDWIDTH) != 0; }

    // return wxTOP/wxBOTTOM/wxRIGHT/wxLEFT
    wxDirection GetTabOrientation() const;

    // return TRUE if the notebook has tabs at the sidesand not at the top (or
    // bottom) as usual
    bool IsVertical() const;

    // hit testing
    // -----------

    // return the tab at this position or -1 if none
    int HitTest(const wxPoint& pt) const;

    // input handling
    // --------------
#ifdef __WXUNIVERSAL__
    virtual bool PerformAction(const wxControlAction& action,
                               long numArg = 0l,
                               const wxString& strArg = wxEmptyString);
#else
    void OnLeftDown(wxMouseEvent& event);
    // TODO: keyboard interface
#endif

    // refresh the currently selected tab
    void RefreshCurrent();

    // change the tab and send events about it (can be vetoed by user code)
    void ChangeItem(int nPage);

    // get the next page wrapping if we reached the end
    int GetNextPage(bool forward) const;

protected:
    // drawing
#ifdef __WXUNIVERSAL__
    virtual void DoDraw(wxControlRenderer *renderer);
#else
    void OnPaint(wxPaintEvent& event);
#endif

    void DoDrawTab(wxDC& dc, const wxRect& rect, size_t n);
    void DrawTabBorder(wxDC& dc);

    // resizing
    virtual wxSize DoGetBestClientSize() const;
    virtual wxSize DoGetBestSize() const;
    virtual void DoMoveWindow(int x, int y, int width, int height);
    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

    // common part of all ctors
    void Init();

    // resize the tab to fit its title (and icon if any)
    void ResizeTab(int page);

    // recalculate the geometry of the notebook completely
    void Relayout();

    // is the spin button currently shown?
    bool HasSpinBtn() const;

    // calculate last (fully) visible tab: updates m_lastVisible
    void CalcLastVisibleTab();

    // show or hide the spin control for tabs scrolling depending on whether it
    // is needed or not
    void UpdateSpinBtn();

    // position the spin button
    void PositionSpinBtn();

    // refresh the given tab only
    void RefreshTab(int page, bool forceSelected = FALSE);

    // refresh all tabs
    void RefreshAllTabs();

    // get the tab rect (inefficient, don't use this in a loop)
    wxRect GetTabRect(int page) const;

    // get the rectangle containing all tabs
    wxRect GetAllTabsRect() const;

    // get the part occupied by the tabs - slightly smaller than
    // GetAllTabsRect() because the tabs may be indented from it
    wxRect GetTabsPart() const;

    // calculate the tab size (without padding)
    wxSize CalcTabSize(int page) const;

    // get the (cached) size of a tab
    void GetTabSize(int page, wxCoord *w, wxCoord *h) const;

    // get the (cached) width of the tab
    wxCoord GetTabWidth(int page) const
        { return FixedSizeTabs() ? m_widthMax : m_widths[page]; }

    // return TRUE if the tab has an associated image
    bool HasImage(int page) const
        { return m_imageList && m_images[page] != -1; }

#if 0
    // get the part of the notebook reserved for the pages (slightly larger
    // than GetPageRect() as we draw a border and leave marginin between)
    wxRect GetPagePart() const;

    // get the page rect in our client coords
    wxRect GetPageRect() const;

    // get our client size from the page size
    wxSize GetSizeForPage(const wxSize& size) const;
#endif

    // scroll the tabs so that the first page shown becomes the given one
    void ScrollTo(int page);

    // scroll the tabs so that the first page shown becomes the given one
    void ScrollLastTo(int page);

#ifndef __WXUNIVERSAL__
    virtual wxSize GetTabIndent() const { return wxSize(2, 2); }
    virtual wxSize GetTabPadding() const { return wxSize(6, 4); }

    // Draw the tab
    virtual void DrawTab(wxDC& dc,
                         const wxRect& rect,
                         wxDirection dir,
                         const wxString& label,
                         const wxBitmap& bitmap = wxNullBitmap,
                         int flags = 0,
                         int indexAccel = -1);

    virtual void DrawButtonLabel(wxDC& dc,
                                 const wxString& label,
                                 const wxBitmap& image,
                                 const wxRect& rect,
                                 int flags = 0,
                                 int alignment = wxALIGN_LEFT | wxALIGN_TOP,
                                 int indexAccel = -1,
                                 wxRect *rectBounds = NULL);
    // common part of DrawLabel() and DrawItem()
    void DrawFocusRect(wxDC& dc, const wxRect& rect);

    // DrawLabel() and DrawButtonLabel() helper
    void DrawLabelShadow(wxDC& dc,
                         const wxString& label,
                         const wxRect& rect,
                         int alignment,
                         int indexAccel);

#endif

    // the pages titles
    wxArrayString m_titles;

    // the current selection
    size_t m_sel;

    // the spin button to change the pages
    wxSpinButton *m_spinbtn;

    // the offset of the first page shown (may be changed with m_spinbtn)
    wxCoord m_offset;

    // the first and last currently visible tabs: the name is not completely
    // accurate as m_lastVisible is, in fact, the first tab which is *not*
    // visible: so the visible tabs are those with indexes such that
    // m_firstVisible <= n < m_lastVisible
    size_t m_firstVisible,
           m_lastVisible;

    // the last fully visible item, usually just m_lastVisible - 1 but may be
    // different from it
    size_t m_lastFullyVisible;

    // the height of tabs in a normal notebook or the width of tabs in a
    // notebook with tabs on a side
    wxCoord m_heightTab;

    // the biggest height (or width) of a notebook tab (used only if
    // FixedSizeTabs()) or -1 if not calculated yet
    wxCoord m_widthMax;

    // the cached widths (or heights) of tabs
    wxArrayInt m_widths;

    // the icon indices
    wxArrayInt m_images;

    // the accel indexes for labels
//    wxArrayInt m_accels;

    // the padding
    wxSize m_sizePad;

    // Image list
    wxImageList *m_imageList;

    // Owns the image list?
    bool m_ownsImageList;

    DECLARE_DYNAMIC_CLASS(pxTabCtrl)
    DECLARE_EVENT_TABLE()
};

#ifdef __WXUNIVERSAL__

// ----------------------------------------------------------------------------
// pxTabCtrlInputHandler: translates SPACE and ENTER keys and the left mouse
// click into button press/release actions
// ----------------------------------------------------------------------------

class WXDLLEXPORT pxTabCtrlInputHandler : public wxStdInputHandler
{
public:
    pxTabCtrlInputHandler(wxInputHandler *inphand);

    virtual bool HandleKey(wxInputConsumer *consumer,
                           const wxKeyEvent& event,
                           bool pressed);
    virtual bool HandleMouse(wxInputConsumer *consumer,
                             const wxMouseEvent& event);
    virtual bool HandleMouseMove(wxInputConsumer *consumer, const wxMouseEvent& event);
    virtual bool HandleFocus(wxInputConsumer *consumer, const wxFocusEvent& event);
    virtual bool HandleActivation(wxInputConsumer *consumer, bool activated);

protected:
    void HandleFocusChange(wxInputConsumer *consumer);
};
#endif

class WXDLLEXPORT pxTabCtrlEvent: public wxNotifyEvent
{
public:
    pxTabCtrlEvent(wxEventType commandType = wxEVT_NULL, int id = 0,
                   int nSel = -1, int nOldSel = -1):
    wxNotifyEvent(commandType, id)
    {
        m_nSel = nSel;
        m_nOldSel = nOldSel;
    }
    // accessors
        // the currently selected page (-1 if none)
    int GetSelection() const { return m_nSel; }
    void SetSelection(int nSel) { m_nSel = nSel; }
        // the page that was selected before the change (-1 if none)
    int GetOldSelection() const { return m_nOldSel; }
    void SetOldSelection(int nOldSel) { m_nOldSel = nOldSel; }

private:
    int m_nSel,     // currently selected page
        m_nOldSel;  // previously selected page

    DECLARE_DYNAMIC_CLASS(pxTabCtrlEvent)
};

// Not defined in wxWidgets in 2.7
BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(pxEVT_COMMAND_TAB_SEL_CHANGED, 800)
    DECLARE_EVENT_TYPE(pxEVT_COMMAND_TAB_SEL_CHANGING, 801)
END_DECLARE_EVENT_TYPES()

typedef void (wxEvtHandler::*pxTabCtrlEventFunction)(pxTabCtrlEvent&);

#define EVT_PMTABCTRL_SEL_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY(pxEVT_COMMAND_TAB_SEL_CHANGED, \
  id, -1, (wxObjectEventFunction) (wxEventFunction) (pxTabCtrlEventFunction) & fn, NULL),
#define EVT_PMTABCTRL_SEL_CHANGING(id, fn) DECLARE_EVENT_TABLE_ENTRY(pxEVT_COMMAND_TAB_SEL_CHANGING, \
  id, -1, (wxObjectEventFunction) (wxEventFunction) (pxTabCtrlEventFunction) & fn, NULL),

#if !defined(__WXUNIVERSAL__) && !wxCHECK_VERSION(2,7,2)
// control state flags
enum
{
    wxCONTROL_DISABLED   = 0x00000001,  // control is disabled
    wxCONTROL_FOCUSED    = 0x00000002,  // currently has keyboard focus
    wxCONTROL_PRESSED    = 0x00000004,  // (button) is pressed
    wxCONTROL_ISDEFAULT  = 0x00000008,  // only applies to the buttons
    wxCONTROL_ISSUBMENU  = wxCONTROL_ISDEFAULT, // only for menu items
    wxCONTROL_CURRENT    = 0x00000010,  // mouse is currently over the control
    wxCONTROL_SELECTED   = 0x00000020,  // selected item in e.g. listbox
    wxCONTROL_CHECKED    = 0x00000040,  // (check/radio button) is checked
    wxCONTROL_CHECKABLE  = 0x00000080,  // (menu) item can be checked

    wxCONTROL_FLAGS_MASK = 0x000000ff,

    // this is a pseudo flag not used directly by wxRenderer but rather by some
    // controls internally
    wxCONTROL_DIRTY      = 0x80000000
};
#else
#include "wx/renderer.h"
#endif
    // __WXUNIVERSAL__


#endif // _WX_UNIV_TABCTRL_H_

