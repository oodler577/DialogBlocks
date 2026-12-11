///////////////////////////////////////////////////////////////////////////////
// Name:        iphone_frameemulator.h
// Purpose:     Emulation of iPhone frame for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart, 2003
// Licence:     
///////////////////////////////////////////////////////////////////////////////

#ifndef _WB_IPHONE_FRAMEEMULATOR_H_
#define _WB_IPHONE_FRAMEEMULATOR_H_

// For wbDialogPanel
#include "wbdocview.h"

#include "wx/mobile/simulator.h"
#include "wx/mobile/frame.h"

class wbIPhoneFrameClientWindow;

/*
 * wbIPhoneFrameEmulator emulates an iPhone frame
 */

class wbIPhoneFrameEmulator: public wbDialogPanel
{
public:
    wbIPhoneFrameEmulator() { Init(); }

    wbIPhoneFrameEmulator(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    /// Resizes the elements of the frame.
    void OnSize(wxSizeEvent& event);

    /// Does the resize
    void DoResize();

    // same as DoSetSize() for the client size
    virtual void DoSetClientSize(int width, int height) ;
    virtual void DoGetClientSize( int *width, int *height ) ;

// Accessors

    /// Gets the client window
    wbIPhoneFrameClientWindow* GetClientWindow() const { return m_clientWindow; }

protected:
    void Init();

    wbIPhoneFrameClientWindow*    m_clientWindow;

private:
    DECLARE_CLASS(wbFrameEmulator)
    DECLARE_EVENT_TABLE()
};

/*
 * wbFrameClientWindow emulates the client area of a frame
 */

class wbIPhoneFrameClientWindow: public wxMoSimulatorScreenWindow
{
public:
    wbIPhoneFrameClientWindow() { Init(); }

    wbIPhoneFrameClientWindow(wxWindow* parent, wxWindowID id = -1,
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

    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProxy() const { return m_proxy; }

protected:
    void Init();

    wbProxy*    m_proxy;
private:
    DECLARE_CLASS(wbIPhoneFrameClientWindow)
    DECLARE_EVENT_TABLE()
};

/**
    @class wbIPFrame

    A specialisation of wxMoFrame, with the ability to draw selections.
 */

class wbIPFrame: public wxMoFrame, public wbEditorPanelHelper
{    
    DECLARE_DYNAMIC_CLASS( wbIPFrame )
    DECLARE_EVENT_TABLE( )

public:
    /// Default constructor.
    wbIPFrame() { Init(); }

    /// Constructor. You can pass NULL for the parent.
    wbIPFrame(wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style = 0);

    /// Creation function. You can pass NULL for the parent.
    bool Create(wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style = 0 );

    ~wbIPFrame();

    void Init();

protected:

    /// Paint the selection boxes.
    void OnPaint(wxPaintEvent& event);
};

/*
 * wbIPhonePreviewFrame: a frame used for frame previews.
 */

class wbIPhonePreviewFrame : public wxMoSimulatorFrame
{
public:
    wbIPhonePreviewFrame() { Init(); }

    ~wbIPhonePreviewFrame();

    wbIPhonePreviewFrame(wbIPFrameProxy* clonedProxy, wbIPFrameProxy* originalProxy, wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0, long extraStyle = 0);

    bool Create(wbIPFrameProxy* clonedProxy, wbIPFrameProxy* originalProxy, wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0, long extraStyle = 0);

// Operations

// Accessors
    void SetOriginalProxy(wbIPFrameProxy* proxy) { m_originalProxy = proxy; }

// Event handlers

    void OnCloseWindow(wxCloseEvent& event);
    void OnSize(wxSizeEvent& event);

protected:
    void Init();

private:
    DECLARE_CLASS(wbIPhonePreviewFrame)
    DECLARE_EVENT_TABLE()

    wbIPFrameProxy* m_originalProxy;
    wbIPFrameProxy* m_clonedProxy;
};

#endif
    // _WB_IPHONE_FRAMEEMULATOR_H_
