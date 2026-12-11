///////////////////////////////////////////////////////////////////////////////
// Name:        wbframeemulator.h
// Purpose:     Emulation of frame for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2003-08-07
// RCS-ID:      $Id: wbframeemulator.h,v 1.3 2007/01/17 08:38:52 anthemion Exp $
// Copyright:   (c) Julian Smart, 2003
// Licence:     
///////////////////////////////////////////////////////////////////////////////

#ifndef __WBFRAMEEMULATOR_H_
#define __WBFRAMEEMULATOR_H_

// For wbDialogPanel
#include "wbdocview.h"

#include "wx/statusbr.h"
#include "uiutils/besttoolbar.h"

class wbMenuBar;
// class wbStatusBar;
class wbFrameClientWindow;
class wbMenuBarProxy;
class wbMenuProxy;
class wbFrameProxy;

/*
 * wbFrameEmulator emulates a frame
 */

#if wbUSE_NONSCROLLING_PANEL
class wbFrameEmulator : public wbNonscrollingDialogPanel
#else
class wbFrameEmulator : public wbDialogPanel
#endif
{
public:
    wbFrameEmulator() { Init(); }

    wbFrameEmulator(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    /// Resizes the elements of the frame.
    void OnSize(wxSizeEvent& event);

    /// Does the resize
    void DoResize();

    /// Creates the simulated menubar
    wbMenuBar* CreateMenuBar(wbMenuBarProxy* menuBarProxy);

    /// Destroys the simulated menubar
    void DestroyMenuBar();

    // same as DoSetSize() for the client size
    virtual void DoSetClientSize(int width, int height) ;
    virtual void DoGetClientSize( int *width, int *height ) ;

// Accessors

    /// Gets the menubar
    wbMenuBar* GetMenuBar() const { return m_menuBar; }

    /// Sets the toolbar
    void SetToolBar(wxBestToolBar* toolBar) { m_toolBar = toolBar; }

    /// Gets the toolbar
    wxBestToolBar* GetToolBar() const { return m_toolBar; }

    /// Sets the statusbar
    void SetStatusBar(wxStatusBar* statusBar) { m_statusBar = statusBar; }

    /// Gets the status bar
    wxStatusBar* GetStatusBar() const { return m_statusBar; }

    /// Gets the client window
    wbFrameClientWindow* GetClientWindow() const { return m_clientWindow; }

    /// Do we have a menubar?
    bool HasMenuBar() const { return m_menuBar != NULL; }

    /// Do we have a toolbar?
    bool HasToolBar() const { return m_toolBar != NULL; }

    /// Do we have a statusbar?
    bool HasStatusBar() const { return m_statusBar != NULL; }

protected:
    void Init();

    wbMenuBar*              m_menuBar;
    wxBestToolBar*          m_toolBar;
    wxStatusBar*            m_statusBar;
    wbFrameClientWindow*    m_clientWindow;

private:
    DECLARE_CLASS(wbFrameEmulator)
    DECLARE_EVENT_TABLE()
};

/*
 * wbMenuBar emulates a menubar
 */

class wbStandaloneMenuProxy;
class wbMenuBar : public wbDialogPanel
{
public:
    wbMenuBar() { Init(); }
    ~wbMenuBar() ;

    wbMenuBar(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    wxMenuBar* GetMenuBar() const { return m_menuBar; }
    void SetMenuBar(wxMenuBar* menuBar) { m_menuBar = menuBar; }

    // If using for editing a menubar
    wbMenuBarProxy* GetMenuBarProxy() const { return m_menuBarProxy; }
    void SetMenuBarProxy(wbMenuBarProxy* proxy) { m_menuBarProxy = proxy; }

    // If using for editing a single menu
    wbStandaloneMenuProxy* GetMenuProxy() const { return m_menuProxy; }
    void SetMenuProxy(wbStandaloneMenuProxy* proxy) { m_menuProxy = proxy; }

    // Get the number of menus
    int GetMenuCount();

    // Find the given menu.
    wbMenuProxy* GetMenu(int menuPos);

    // Find the rectangle enclosing the given menu
    wxRect GetMenuRect(int menuPos);

    // Find the rectangle enclosing the given menu
    wxRect GetMenuRect(wbMenuProxy* menuProxy);

    // Find the menu clicked on (if any)
    wbMenuProxy* HitTest(const wxPoint& pt);

    // Construct a menu for the given wbMenuProxy
    wxMenu* CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor);

    void OnPaint(wxPaintEvent& event);
    void OnLeftClick(wxMouseEvent& event);

    // Set an appropriate size for a single menu
    void SetMenuSize(const wxString& label);

    // Set an appropriate size for a standalone menubar
    void SetMenuBarSize();

protected:
    void Init();
private:
    DECLARE_CLASS(wbMenuBar)
    DECLARE_EVENT_TABLE()

    wxMenuBar* m_menuBar;
    wxMenu* m_tempMenu;
    wbMenuBarProxy* m_menuBarProxy;
    wbStandaloneMenuProxy* m_menuProxy;
};

#if 0
/*
 * wbStatusBar is a real status bar
 */

class wbStatusBar : public wxStatusBar
{
public:
    wbStatusBar() { Init(); }

    wbStatusBar(wxWindow* parent, wxWindowID id = -1,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1,
                long style = 0);

protected:
    void Init();
private:
    DECLARE_CLASS(wbStatusBar)
    DECLARE_EVENT_TABLE()
};
#endif

/*
 * wbFrameClientWindow emulates the client area of a frame
 */

#if wbUSE_NONSCROLLING_PANEL
class wbFrameClientWindow : public wbNonscrollingDialogPanel
#else
class wbFrameClientWindow : public wbDialogPanel
#endif
{
public:
    wbFrameClientWindow() { Init(); }

    wbFrameClientWindow(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    // this is the virtual function to be overriden in any derived class which
    // wants to change how SetSize() or Move() works - it is called by all
    // versions of these functions in the base class
    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO) ;

    void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);

protected:
    void Init();
private:
    DECLARE_CLASS(wbFrameClientWindow)
    DECLARE_EVENT_TABLE()
};

/*
 * wbPreviewFrame: a frame used for frame previews.
 */

class wbPreviewFrame : public wxFrame
{
public:
    wbPreviewFrame() { Init(); }

    ~wbPreviewFrame();

    wbPreviewFrame(wbFrameProxy* clonedProxy, wbFrameProxy* originalProxy, wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0, long extraStyle = 0);

    bool Create(wbFrameProxy* clonedProxy, wbFrameProxy* originalProxy, wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0, long extraStyle = 0);

// Operations

    /// Constructs a menu for the given wbMenuProxy
    wxMenu* CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor);

    /// Creates the real menubar
    wxMenuBar* CreateMenuBar(wbMenuBarProxy* menuBarProxy);

// Accessors
    void SetOriginalProxy(wbFrameProxy* proxy) { m_originalProxy = proxy; }

// Event handlers

    void OnCloseWindow(wxCloseEvent& event);
    void OnSize(wxSizeEvent& event);

#if wbUSE_AUI_SUPPORT
    wxAuiManager* GetAuiManager() const { return m_auiManager; }

    bool AuiInit();
    bool AuiUninit();
    bool AuiIsInit() const { return m_auiInitialized; }
#endif

protected:
    void Init();

private:
    DECLARE_CLASS(wbPreviewFrame)
    DECLARE_EVENT_TABLE()

    wbFrameProxy* m_originalProxy;
    wbFrameProxy* m_clonedProxy;

#if wbUSE_AUI_SUPPORT
    wxAuiManager*   m_auiManager;
    bool            m_auiInitialized;
#endif

};

#endif
    // __WBFRAMEEMULATOR_H_
