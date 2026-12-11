/////////////////////////////////////////////////////////////////////////////
// Name:        pmcontain.h
// Purpose:     Container window class: contains header, toolbar,
//              content window. Also defines the toolbar container window.
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmcontain.h,v 1.4 2007/04/29 00:06:50 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _UI_CONTAIN_H_
#define _UI_CONTAIN_H_

#include "guide/pmtabctrl.h"

class pmDocument;
class pmView;
class pmContainerWindow;
class pmDocumentNavigationBar;
class pmFrame;

/*!
 * pmTitleTextCtrl implements the title control for a document view.
 */

class pmTitleTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmTitleTextCtrl)
public:
    /// Constructor.
    pmTitleTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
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

#define pmHEADER_DRAG_NONE      0
#define pmHEADER_DRAG_START     1
#define pmHEADER_DRAG_DRAGGING  2

/*!
 * Draws a nice header for the content, and also acts as a draggable handler.
 * May also have buttons e.g. for splitting/unsplitting.
 */

class pmHeaderWindow: public wxPanel
{
    DECLARE_CLASS(pmHeaderWindow)
public:
    /// Constructor.
    pmHeaderWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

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

// Helpers

    /// Draws the drag rectangle.
    void DrawDragRectangle(wxRect& rect);

    /// Returns a pointer to the text control.
    wxTextCtrl* GetTextCtrl() const { return m_textCtrl; }

    /// Returns a pointer to the associated container window.
    pmContainerWindow* GetContainerWindow();

DECLARE_EVENT_TABLE()

private:
    wxString        m_text;
    wxTextCtrl*     m_textCtrl;
    int             m_dragMode;
    wxPoint         m_initialMousePos;
    wxPoint         m_lastMousePos;
    wxRect          m_initialDragRect;
};

/*!
 * The window that contains one or more view container windows,
 * which each manage the view-specific windows.
 */

class pmContainerWindow: public wxWindow
{
    DECLARE_CLASS(pmContainerWindow)
public:

    /// Constructor.
    pmContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

    /// Destructor.
    ~pmContainerWindow();

// Event handlers

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

    /// Handles erase background events.
    void OnEraseBackground(wxEraseEvent& event);

// Operations

    // View-caching operations

    /// If a view of viewIn's type is already present,
    /// return the old view. The calling app must then delete
    /// viewIn and use the old view instead.
    /// If a view of this type is <i>not</i> found, this function
    /// caches viewIn and then returns it (so return value == viewIn).
    pmView* FindCachedView(pmView* viewIn);

    /// Clears (deletes) all views from cache. Problem: what if the
    /// view has been destroyed elsewhere? Hopefully, this won't happen.
    void ClearViewCache();

	/// Find the frame the container is in
	wxFrame* FindFrame();

// Accessors

    /// Sets the view for this container window.
    void SetView(pmView* view) { m_view = view; }

    /// Returns the associated view.
    pmView* GetView() const { return m_view; }

    /// Returns the view cache.
    wxList& GetViewCache() { return m_viewCache; }

DECLARE_EVENT_TABLE()

private:
    pmView*                     m_view;

    wxList                      m_viewCache; /// Stores an instance of each view that's been displayed
                                             /// displayed in this container, so we don't have to
                                             /// keep recreating the windows.
};

/*!
 * A ready-made window for containing common elements,
 * such as header and main content window. A more sophisticated
 * view might roll its own view container window, e.g.
 * with a custom header window with further controls.
 */

class pmViewContainerWindow: public wxPanel
{
    DECLARE_CLASS(pmViewContainerWindow)
public:

    /// Constructor.
    pmViewContainerWindow(wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    /// Destructor.
    ~pmViewContainerWindow();

// Event handlers

    /// Handles size events.
    void OnSize(wxSizeEvent& event);

// Operations

    /// Shows the header.
    void ShowHeader(const wxString& text);

    /// Hides the header.
    void HideHeader();

// Accessors

    /// Sets the associated view.
    void SetView(pmView* view) { m_view = view; }

    /// Returns the associated view.
    pmView* GetView() const { return m_view; }

    /// Sets the associated header window.
    void SetHeaderWindow(pmHeaderWindow* win) { m_headerWindow = win; }

    /// Returns the associated header window.
    pmHeaderWindow* GetHeaderWindow() const { return m_headerWindow; }

    /// Sets the window associated with this container.
    void SetContainerClientWindow(wxWindow* win) { m_containerClientWindow = win; }

    /// Returns the window associated with this container.
    wxWindow* GetContainerClientWindow() const { return m_containerClientWindow; }

    // can this window have focus?
    virtual bool AcceptsFocus() const { return false; }

DECLARE_EVENT_TABLE()

protected:
    pmHeaderWindow*             m_headerWindow;
    wxWindow*                   m_containerClientWindow;
    pmView*                     m_view;
};

/*!
 * The window that manages zero or more container windows,
 * each showing a single document. We need multiple
 * container windows when we have several document windows
 * active in a frame (multi-document mode).
 *
 * The active container window can be controlled by
 * e.g. a drop-down list in pmHeaderWindow.
 *
 * For now, only one of the child container windows will
 * be viewed at a time. Later, we may wish to use a splitter
 * window to show several at a time.
 */

class pmMultiDocumentContainerWindow: public wxPanel
{
    DECLARE_CLASS(pmMultiDocumentContainerWindow)
public:
    
    /// Constructor.
    pmMultiDocumentContainerWindow(bool multipleDocuments, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    
    /// Destructor.
    ~pmMultiDocumentContainerWindow();
    
// Event handlers
    
    /// Handles size events.
    void OnSize(wxSizeEvent& event);
    
// Operations
    
    /// Shows the given container.
    bool ShowContainer(int nContainer, bool selectTab = TRUE, bool forceSize = FALSE);
    
    /// Shows the given container.
    bool ShowContainer(pmContainerWindow* container, bool selectTab = TRUE, bool forceSize = FALSE);
    
    /// Closes the given container, returning the new current container window
    /// if there is one.
    pmContainerWindow* CloseContainer(int nContainer);
    
    /// Closes the given container, returning the new current container window
    /// if there is one.
    pmContainerWindow* CloseContainer(pmContainerWindow* container);
    
    /// Adds a container for a view, or reuses the
    /// single container for this view.
    //bool AddView(pmView* view, bool multiDoc = TRUE);
    
    /// Adds a container if necessary, showing and returning the container.
    pmContainerWindow* NewContainer(bool multiDoc = TRUE);

    /// Resizes the contents.
    void ResizeContents();
    
    // can this window have focus?
    virtual bool AcceptsFocus() const { return false; }

// Accessors
    
    /// Returns the child container count, excluding the transient container.
    int GetContainerCount() const { return m_childContainers.GetCount(); }
    
    /// Returns the list of containers.
    wxList& GetContainers() { return m_childContainers; }
    
    /// Returns the current container, or NULL.
    pmContainerWindow* GetCurrentContainer() const { return m_currentContainerWindow; }
    
    /// Returns the transient container.
    pmContainerWindow* GetTransientContainer() const { return m_transientContainerWindow; }
    
    /// Returns the container window at this position.
    pmContainerWindow* GetContainerWindow(int i) const ;
    
    /// Returns the index of the container window.
    int GetContainerWindowIndex(pmContainerWindow* container) const ;
    
    /// Returns the navigation bar.
    pmDocumentNavigationBar* GetNavigationBar() const { return m_navigationBar; }

    /// Returns the area available for child containers.
    wxRect GetContainerArea() const;

    /// Sets the multidoc mode, redisplaying documents if need be.
    void SetMultipleDocumentMode(bool multiDoc) ;
    
    /// Gets the multidoc mode
    bool GetMultipleDocumentMode() const { return m_multipleDocuments ; }
    
    DECLARE_EVENT_TABLE()
        
private:
    wxList					m_childContainers;
    pmContainerWindow*		m_currentContainerWindow;
    pmContainerWindow*		m_transientContainerWindow;
    pmDocumentNavigationBar* m_navigationBar;
    bool                    m_multipleDocuments;
};

/*! A tab control for the multiple document bar; adds context menu
 */

class pmDocumentTabCtrl : public pmTabCtrl
{
    DECLARE_DYNAMIC_CLASS(pmDocumentTabCtrl)
    DECLARE_EVENT_TABLE()
public:
    pmDocumentTabCtrl() { Init(); }

    pmDocumentTabCtrl(wxWindow *parent,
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
    ~pmDocumentTabCtrl();

protected:
    wxMenu* m_tabContextMenu;
};


/*!
 * Allows navigation of multiple container windows.
 * It's created as a child of the pmMultiDocumentContainerWindow,
 * and shown/hidden as specified by the user.
 */

#define PMTABCTRL pmDocumentTabCtrl

class pmDocumentNavigationBar: public wxWindow
{
    DECLARE_CLASS(pmDocumentNavigationBar)
public:
    /// Constructor.
    pmDocumentNavigationBar(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);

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
    void OnTabSelected(pmTabCtrlEvent& event);

// Helpers

    /// Draws the drag rectangle.
    void DrawDragRectangle(wxRect& rect);

    /// Returns a pointer to the associated multidoc container window
    /// (the parent).
    pmMultiDocumentContainerWindow* GetMultiDocumentContainerWindow();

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
  // _UI_CONTAIN_H_

