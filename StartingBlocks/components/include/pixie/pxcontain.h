/////////////////////////////////////////////////////////////////////////////
// Name:        pxcontain.h
// Purpose:     Container window class: contains header, toolbar,
//              content window. Also defines the toolbar container window.
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxcontain.h,v 1.4 2007/04/29 00:06:50 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

/*

Current situation:

Each view is associated with a pxViewContainerWindow.
pxContainerWindow contains the pxViewContainerWindow,
and there are multiple pxContainerWindow windows in a 
pxMultiDocumentContainerWindow. An undocked frame also has
a pxMultiDocumentContainerWindow for consistency, but I think
only one document at a time is shown in an undocked frame.

In the main window, the pxMultiDocumentContainerWindow is a child
of a splitter (if using splitter, with workspace on left).

  */

#ifndef _UI_CONTAIN_H_
#define _UI_CONTAIN_H_

#include "wx/dynarray.h"

#if pxUSE_AUI_TABS
#include "wx/aui/auibook.h"
#else
#include "wx/tabctrl.h"
#endif

#include "uiutils/tags.h"

#include "pixie/pxsymbols.h"
#include "pixie/pxtabctrl.h"

class pxDocument;
class pxView;
class pxContainerWindow;
class pxDocumentNavigationBar;
class pxFrame;
class pxMultiDocumentContainerWindow;

#if pxUSE_AUI_TABS
class pxContainerTabWindow;
class pxContainerTabWindowPtrArray;
#endif

class pxContainerAuiNotebook: public wxAuiNotebook
{
    DECLARE_CLASS(pxContainerAuiNotebook)
    DECLARE_EVENT_TABLE()
public:
    pxContainerAuiNotebook(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long flags = wxAUI_NB_DEFAULT_STYLE): wxAuiNotebook(parent, id, pos, sz, flags)
    {
        m_mgr.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
    }

    static int CmpPageAge(pxContainerTabWindow** page1, pxContainerTabWindow** page2);
    int GetPageToRemove(int maxNumberTabs) const;
    void GetPages(pxContainerTabWindowPtrArray& pages) const;
    void SortPagesByAge(pxContainerTabWindowPtrArray& pages) const;

    bool IsSplit();

    void OnContextMenu(wxContextMenuEvent& event);
};

/*!
 * pxTitleTextCtrl implements the title control for a document view.
 */

class pxTitleTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pxTitleTextCtrl)
public:
    /// Constructor.
    pxTitleTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_PROCESS_ENTER):
       wxTextCtrl(parent, id, value, pos, size, style)
    {
    }

    /// For when the focus leaves the edit control: hide the edit control.
    void OnKillFocus(wxFocusEvent& event);

    /// For when Return is pressed in the edit control
    void OnEnterKey(wxCommandEvent& event);
protected:

DECLARE_EVENT_TABLE()
};

#define pxHEADER_DRAG_NONE      0
#define pxHEADER_DRAG_START     1
#define pxHEADER_DRAG_DRAGGING  2

/*!
 * Draws a nice header for the content, and also acts as a draggable handler.
 * May also have buttons e.g. for splitting/unsplitting.
 */

class pxHeaderWindow: public wxPanel
{
    DECLARE_CLASS(pxHeaderWindow)
public:
    /// Constructor.
    pxHeaderWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

    /// Sets the text for this header.
    void SetText(const wxString& text) { m_text = text; }

    /// Returns the header text.
    const wxString& GetText() const { return m_text; }

    /// Shows the header edit control.
    void ShowEditCtrl();

    /// Hides the header edit control.
    void HideEditCtrl();

    /// Sizes and positions the header edit control.
    void SizeEditCtrl();

    /// Shows the tag strip
    void ShowTagStrip(bool show);

    /// Get rects
    void GetRects(wxRect& editRect, wxRect& toolbarRect, wxRect& tagRect);

// Event handling

    /// Handles paint events.
    void OnPaint(wxPaintEvent& event);

    /// Handles erase events.
    void OnErase(wxEraseEvent& event);

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

    /// Handles left click events.
    void OnLeftClick(wxMouseEvent& event);

    /// Handles left up events.
    void OnLeftUp(wxMouseEvent& event);
    
    /// Handles mouse move events.
    void OnMouseMove(wxMouseEvent& event);

    void OnClickTag(wxCommandEvent& event);

// Helpers

    // Resize the window contents
    void ResizeWindow(bool refresh = true);

    /// Draws the drag rectangle.
    void DrawDragRectangle(wxRect& rect);

    /// Returns a pointer to the text control.
    wxTextCtrl* GetTextCtrl() const { return m_textCtrl; }

    /// Returns the optional toolbar to show alongside the title
    wxWindow* GetToolBar() const { return m_toolBar; }

    /// Sets the optional toolbar to show alongside the title
    void SetToolBar(wxWindow* win) { m_toolBar = win; }

    /// Returns the optional toolbar size
    const wxSize& GetToolBarSize() const { return m_toolBarSize; }

    /// Sets the optional toolbar size
    void SetToolBarSize(const wxSize& sz) { m_toolBarSize = sz; }

    /// Optional strip for showing and editing tags
    wxTagStrip* GetTagStrip() const { return m_tagStrip; }
    void SetTagStrip(wxTagStrip* strip) { m_tagStrip = strip; }

    /// Reset tags and resize the whole header
    void RefreshTags(const wxArrayString& tags, const wxTagColourArray& colours, bool refresh = true);

    /// Returns a pointer to the associated container window.
    pxContainerWindow* GetContainerWindow();

DECLARE_EVENT_TABLE()

private:
    wxString        m_text;
    wxTextCtrl*     m_textCtrl;
    int             m_dragMode;
    wxPoint         m_initialMousePos;
    wxPoint         m_lastMousePos;
    wxRect          m_initialDragRect;
    wxWindow*       m_toolBar;
    wxSize          m_toolBarSize; // optional specification
    wxTagStrip*     m_tagStrip; // optional strip for showing and editing tags
};

/*!
 * The window that contains one or more view container windows,
 * which each manage the view-specific windows.
 */

class pxContainerWindow: public wxWindow
{
    DECLARE_CLASS(pxContainerWindow)
public:

    /// Constructor.
    pxContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

    /// Destructor.
    ~pxContainerWindow();

// Event handlers

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

    /// Handles erase background events.
    void OnEraseBackground(wxEraseEvent& event);

// Operations

    /// Sets the focus to the view
    virtual void SetFocus();

    /// Finds all the views associated with this container.
    bool FindAllViews(wxList& views);

    // View-caching operations

    /// If a view of viewIn's type is already present,
    /// return the old view. The calling app must then delete
    /// viewIn and use the old view instead.
    /// If a view of this type is <i>not</i> found, this function
    /// caches viewIn and then returns it (so return value == viewIn).
    pxView* FindCachedView(pxView* viewIn);

    /// Clears (deletes) all views from cache. Problem: what if the
    /// view has been destroyed elsewhere? Hopefully, this won't happen.
    void ClearViewCache();

	/// Find the frame the container is in
	wxFrame* FindFrame();

	/// Find the multi-document container for this container
	pxMultiDocumentContainerWindow* FindMultiDocContainer() const;

    /// Update tab label for this container
    virtual bool UpdateContainerLabel();

// Accessors

    /// Sets the view for this container window.
    void SetView(pxView* view) { m_view = view; }

    /// Returns the associated view.
    pxView* GetView() const { return m_view; }

    /// Returns the view cache.
    wxList& GetViewCache() { return m_viewCache; }

    /// Get/set whether shared between documents that don't need separate tabs
    bool GetSharedContainer() const { return m_sharedContainer; }
    void SetSharedContainer(bool shared) { m_sharedContainer = shared; }

DECLARE_EVENT_TABLE()

private:
    pxView*                     m_view;

    wxList                      m_viewCache; /// Stores an instance of each view that's been displayed
                                             /// displayed in this container, so we don't have to
                                             /// keep recreating the windows.

    bool                        m_sharedContainer; /// Shared between documents that don't
                                                   /// need a separate tab
};

/*!
 * A ready-made window for containing common elements,
 * such as header and main content window. A more sophisticated
 * view might roll its own view container window, e.g.
 * with a custom header window with further controls.
 */

#define pxHEADER_OPTION_SHOW_TAG_BUTTON     0x01
#define pxHEADER_OPTION_HIDE_TAG_BUTTON     0x02

class pxViewContainerWindow: public wxPanel
{
    DECLARE_CLASS(pxViewContainerWindow)
public:

    /// Constructor.
    pxViewContainerWindow(wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    /// Destructor.
    ~pxViewContainerWindow();

// Event handlers

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

// Operations

    // Creates the header window
    virtual void CreateHeader(int flags = pxHEADER_OPTION_HIDE_TAG_BUTTON);

    /// Shows the header.
    virtual void ShowHeader(const wxString& text);

    /// Hides the header.
    virtual void HideHeader();

// Accessors

    /// Sets the current view.
    void SetView(pxView* view) { m_view = view; }

    /// Returns the current view.
    pxView* GetView() const { return m_view; }

    /// Sets the associated header window.
    void SetHeaderWindow(pxHeaderWindow* win) { m_headerWindow = win; }

    /// Returns the associated header window.
    pxHeaderWindow* GetHeaderWindow() const { return m_headerWindow; }

    /// Sets the window associated with this container.
    void SetContainerClientWindow(wxWindow* win) { m_containerClientWindow = win; }

    /// Returns the window associated with this container.
    wxWindow* GetContainerClientWindow() const { return m_containerClientWindow; }

    /// can this window have focus?
    virtual bool AcceptsFocus() const { return false; }

DECLARE_EVENT_TABLE()

protected:
    pxHeaderWindow*             m_headerWindow;
    wxWindow*                   m_containerClientWindow;
    pxView*                     m_view;
};

/*!
 * The window that manages zero or more container windows,
 * each showing a single document. We need multiple
 * container windows when we have several document windows
 * active in a frame (multi-document mode).
 *
 * The active container window can be controlled by
 * e.g. a drop-down list in pxHeaderWindow.
 *
 * For now, only one of the child container windows will
 * be viewed at a time. Later, we may wish to use a splitter
 * window to show several at a time.
 */

class pxMultiDocumentContainerWindow: public wxPanel
{
    DECLARE_CLASS(pxMultiDocumentContainerWindow)
public:
    
    /// Constructor.
    pxMultiDocumentContainerWindow(bool multipleDocuments, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    
    /// Destructor.
    ~pxMultiDocumentContainerWindow();
    
// Event handlers
    
    /// Handles size events.
    void OnSize(wxSizeEvent& event);

#if pxUSE_AUI_TABS
    void OnSelectionChanged(wxAuiNotebookEvent& event);
    void OnTabClose(wxAuiNotebookEvent& event);
    void OnTabRightClick(wxAuiNotebookEvent& event);
#endif
    
// Operations
    
    /// Shows the given container.
    bool ShowContainer(int nContainer, bool selectTab = true, bool forceSize = false);
    
    /// Shows the given container.
    bool ShowContainer(pxContainerWindow* container, bool selectTab = true, bool forceSize = false);
    
    /// Closes the given container.
    bool CloseContainer(int nContainer, bool destroyWindow = true);
    
    /// Closes the given container.
    bool CloseContainer(pxContainerWindow* container, bool destroyWindow = true);

    /// Close a tab if we've reached the max number of tabs
    bool CloseTabIfNecessary(int maxNumberTabs);

    /// Adds a container for a view, or reuses the
    /// single container for this view.
    //bool AddView(pxView* view, bool multiDoc = true);
    
    /// Adds or finds a container as necessary, returning the container.
    pxContainerWindow* AllocateContainer(pxDocument* doc, bool multiDoc = true, pxContainerTabWindow** tabWin = NULL);

    /// Resizes the contents.
    void ResizeContents();
    
    // can this window have focus?
    virtual bool AcceptsFocus() const { return false; }

    /// Called when a document is closed.
    virtual void OnCloseDocument(pxContainerWindow* container, pxDocument* doc);

    /// Called when a new document is created.
    virtual void OnNewDocument(pxContainerWindow* container, pxDocument* doc);

    /// Called when the document title changes.
    virtual void OnChangeDocumentTitle(pxDocument* doc);

    /// Called when the document already exists, but is shown again
    virtual void OnShowDocument(pxDocument* doc);

    /// Close the selected tab
    bool CloseTab();

    /// Create a new blank tab
    bool CreateNewTab();

    /// Close all tabs except selection
    bool CloseOtherTabs();

    /// Close the document without removing the tab
    bool CloseDocumentOnly();

    /// Toggle tab stickiness (whether it can be close automatically)
    bool StickyTab();

    bool CanCloseTab();
    bool CanCreateNewTab();
    bool CanCloseOtherTabs();
    bool CanCloseDocumentOnly();
    bool IsStickyTab();

// Accessors
    
#if !pxUSE_AUI_TABS
    /// Returns the child container count, excluding the transient container.
    int GetContainerCount() const { return m_childContainers.GetCount(); }
    
    /// Returns the list of containers.
    wxList& GetContainers() { return m_childContainers; }
#endif
    
    /// Returns the current container, or NULL.
    pxContainerWindow* GetCurrentContainer() const;
    
    /// Returns the transient container.
    pxContainerWindow* GetTransientContainer() const { return m_transientContainerWindow; }
    
    /// Returns the container window at this position.
    pxContainerWindow* GetContainerWindow(int i) const ;
    
    /// Returns the index of the container window.
    int GetContainerWindowIndex(pxContainerWindow* container) const ;
    
#if pxUSE_AUI_TABS
    pxContainerAuiNotebook* GetNotebook() const { return m_notebook; }
#else
    /// Returns the navigation bar.
    pxDocumentNavigationBar* GetNavigationBar() const { return m_navigationBar; }
#endif

    /// Returns the area available for child containers.
    wxRect GetContainerArea() const;

    /// Sets the multidoc mode, redisplaying documents if need be.
    void SetMultipleDocumentMode(bool multiDoc) ;
    
    /// Gets the multidoc mode
    bool GetMultipleDocumentMode() const { return m_multipleDocuments ; }
    
	/// Find the frame the container is in
	wxFrame* FindFrame();

    DECLARE_EVENT_TABLE()
        
private:
#if !pxUSE_AUI_TABS
    wxList					m_childContainers;
    pxContainerWindow*		m_currentContainerWindow;
#endif
    pxContainerWindow*		m_transientContainerWindow;
#if pxUSE_AUI_TABS
    pxContainerAuiNotebook* m_notebook;
#else
    pxDocumentNavigationBar* m_navigationBar;
#endif
    bool                    m_multipleDocuments;
};

#if !pxUSE_AUI_TABS
/*! A tab control for the multiple document bar; adds context menu
 */

class pxDocumentTabCtrl : public pxTabCtrl
{
    DECLARE_DYNAMIC_CLASS(pxDocumentTabCtrl)
    DECLARE_EVENT_TABLE()
public:
    pxDocumentTabCtrl() { Init(); }

    pxDocumentTabCtrl(wxWindow *parent,
               wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               long style = 0,
               const wxString& name = wxT("tabCtrl"))
    {
        Init();

        (void)Create(parent, id, pos, size, style, name);
    }

    void Init();

    void OnRightClick(wxMouseEvent& event);

    // dtor
    ~pxDocumentTabCtrl();

protected:
    wxMenu* m_tabContextMenu;
};


/*!
 * Allows navigation of multiple container windows.
 * It's created as a child of the pxMultiDocumentContainerWindow,
 * and shown/hidden as specified by the user.
 */

#define PMTABCTRL pxDocumentTabCtrl

class pxDocumentNavigationBar: public wxWindow
{
    DECLARE_CLASS(pxDocumentNavigationBar)
public:
    /// Constructor.
    pxDocumentNavigationBar(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

    /// Sizes and positions the controls on this window.
    void SizeControls();

// Event handling

    /// Handles paint events.
//    void OnPaint(wxPaintEvent& event);

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

    /// Handles left click events.
    void OnLeftClick(wxMouseEvent& event);

    /// Handles left up events.
    void OnLeftUp(wxMouseEvent& event);
    
    /// Handles mouse move events.
    void OnMouseMove(wxMouseEvent& event);

    /// Handles tab selection events.
    void OnTabSelected(pxTabCtrlEvent& event);

// Helpers

    /// Draws the drag rectangle.
    void DrawDragRectangle(wxRect& rect);

    /// Returns a pointer to the associated multidoc container window
    /// (the parent).
    pxMultiDocumentContainerWindow* GetMultiDocumentContainerWindow();

// Virtual functions notified by the container

    /// Called when a document is closed.
    virtual void OnCloseDocument(int docId);

    /// Called when a new document is created.
    virtual void OnNewDocument(int docId);

    /// Called when the document title changes.
    virtual void OnChangeDocumentTitle(int docId);

    /// Called when the document already exists, but is shown again
    virtual void OnShowDocument(int docId);

DECLARE_EVENT_TABLE()

private:
    int             m_dragMode;
    wxPoint         m_initialMousePos;
    wxPoint         m_lastMousePos;
    wxRect          m_initialDragRect;

    PMTABCTRL*      m_tabCtrl;
    wxBitmapButton* m_navigateLeftButton;
    wxBitmapButton* m_navigateRightButton;
    wxBitmapButton* m_closeButton;
};
#endif

#if pxUSE_AUI_TABS

class pxContainerTabWindow: public wxWindow
{
    DECLARE_CLASS(pxContainerTabWindow)
public:
    /// Constructor.
    pxContainerTabWindow(wxWindow *parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

// Event handling

    /// Handles paint events.
    void OnPaint(wxPaintEvent& event);

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

    /// Focus should go to next child
    virtual bool AcceptsFocus() const { return false; }

    /// Sets the focus to the container window
    virtual void SetFocus();

    /// Auto-focus suppression
    bool GetSuppressFocus() const { return m_suppressFocus; }
    void SetSuppressFocus(bool b) { m_suppressFocus = b; }

#if 0
    /// Handles left click events.
    void OnLeftClick(wxMouseEvent& event);

    /// Handles left up events.
    void OnLeftUp(wxMouseEvent& event);
    
    /// Handles mouse move events.
    void OnMouseMove(wxMouseEvent& event);
#endif

// Accessors

    void SetContainerWindow(pxContainerWindow* win) { m_containerWindow = win; }
    pxContainerWindow* GetContainerWindow() const { return m_containerWindow; }

    wxLongLong GetCreationTime() const { return m_creationTime; }

    // Don't close this when limiting number of tabs.
    bool GetSticky() const { return m_sticky; }
    void SetSticky(bool b) { m_sticky = b; }

// Helpers

DECLARE_EVENT_TABLE()

private:

    pxContainerWindow*  m_containerWindow;
    bool                m_suppressFocus;
    wxLongLong          m_creationTime;
    bool                m_sticky;
};

WX_DEFINE_ARRAY_PTR(pxContainerTabWindow*, pxContainerTabWindowPtrArray);

#endif

#endif
  // _UI_CONTAIN_H_

