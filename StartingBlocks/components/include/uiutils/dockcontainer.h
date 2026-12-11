/////////////////////////////////////////////////////////////////////////////
// Name:        dockcontainer.h
// Purpose:     Contains a window that can be undocked from this one.
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-12
// RCS-ID:      $Id: dockcontainer.h,v 1.1 2007/09/11 09:41:04 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_DOCKCONTAINER_H_
#define _ANTHEMION_DOCKCONTAINER_H_

#include "wx/panel.h"

class wxDockContainerFrame;

/*!
 * The dock container
 */

class wxDockContainerWindow: public wxWindow
{
 public:
    /// Ctors
    wxDockContainerWindow() { Init(); }
    wxDockContainerWindow(wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxDockContainerWindow();

    bool Create(wxWindow *parent, wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

/// Overrides

    /// Optionally create a menubar for the undocked frame
    virtual wxMenuBar* CreateMenuBar() { return NULL; }

    /// Provide a title
    virtual wxString GetUndockedFrameTitle();

    /// Optionally create a different kind of frame
    virtual wxDockContainerFrame* CreateUndockedFrame(wxWindow* parent);

//// Event handlers
    
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);

//// Accessors

    /// Set/get window to dock
    void SetDockWindow(wxWindow* win) { m_dockWindow = win; }
    wxWindow* GetDockWindow() const { return m_dockWindow; }

    bool IsDocked() const { return m_docked; }
    void SetDocked(bool docked) { m_docked = docked; }

    bool IsFullScreen() const { return m_fullScreen; }
    void SetFullScreen(bool b) { m_fullScreen = b; }

    wxDockContainerFrame* GetUndockedFrame() const { return m_undockedFrame; }
    void SetUndockedFrame(wxDockContainerFrame* frame) { m_undockedFrame = frame; }

    static wxDockContainerWindow* GetCurrentFullScreenContainer() { return sm_currentFullScreenContainer; }
    static void SetCurrentFullScreenContainer(wxDockContainerWindow* win) { sm_currentFullScreenContainer = win; }

/// Operations

    /// Make full screen or normal
    virtual bool ToggleFullScreen();

    /// Make full screen
    virtual bool MakeFullScreen();

    /// Dock the child window to the parent window
    virtual bool Dock();

    /// Undock the child window from the parent window
    virtual bool Undock(bool makeFullScreen = false);

//// Implementation

    DECLARE_CLASS(wxDockContainerWindow)
    DECLARE_EVENT_TABLE()

protected:
    wxWindow*                   m_dockWindow;
    bool                        m_docked;
    bool                        m_fullScreen;
    wxDockContainerFrame*       m_undockedFrame;
    static wxDockContainerWindow*  sm_currentFullScreenContainer;
};

/*!
 * The dock frame
 */

class wxDockContainerFrame: public wxFrame
{
    DECLARE_CLASS(wxDockContainerFrame)
    DECLARE_EVENT_TABLE()
 public:
    /// Ctors
    wxDockContainerFrame() { Init(); }
    wxDockContainerFrame(wxWindow *parent, wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_FRAME_STYLE);
    ~wxDockContainerFrame();

    bool Create(wxWindow *parent, wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_FRAME_STYLE);

    void Init();

    wxDockContainerWindow* GetDockContainerWindow() const { return m_containerWindow; }
    void SetDockContainerWindow(wxDockContainerWindow* win) { m_containerWindow = win; }

    wxWindow* GetContentWindow() const { return m_contentWindow; }
    void SetContentWindow(wxWindow* win) { m_contentWindow = win ; }

    void OnClose(wxCloseEvent& event);

 protected:

    wxDockContainerWindow*  m_containerWindow;
    wxWindow*               m_contentWindow;

};

#endif
    // _ANTHEMION_DOCKCONTAINER_H_

