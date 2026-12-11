///////////////////////////////////////////////////////////////////////////////
// Name:        htmltipwindow.h
// Purpose:     A wxHTML tip window
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-29
// RCS-ID:      $$
// Copyright:   (c) 2008 Julian Smart
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_HTMLTIPWINDOW_H_
#define _WX_HTMLTIPWINDOW_H_

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "wx/html/htmlwin.h"
#include "wx/timer.h"

#if wxUSE_POPUPWIN
#include "wx/popupwin.h"
#endif

// ----------------------------------------------------------------------------
// wxHtmlToolTip
// ----------------------------------------------------------------------------

/*!
 * Floating 'tooltip' window - base class
 */

#if wxUSE_POPUPWIN
class wxToolTipWindowBase: public wxPopupWindow
#else
class wxToolTipWindowBase: public wxFrame
#endif
{
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxToolTipWindowBase)
public:
    wxToolTipWindowBase(wxWindow* window);
    wxToolTipWindowBase() { Init(); }
    ~wxToolTipWindowBase();

    void Init();

    virtual bool CreateWindow();

    // Implement to set the plain text or HTML
    virtual void SetTip(const wxString& tip) = 0;

    // Use this to start showing the tip
    virtual void StartShowing();

    // Hide tip
    virtual void HideTip();

    // Move the tip to a suitable position relative to the object whose size
    // is defined by rect
    virtual void MoveToGoodPosition(const wxRect& rect);

    // Set width
    void SetWidth(int width) { m_tipWidth = width; }
    int GetWidth() const { return m_tipWidth; }

    // Set margin between object and tip
    void SetMargin(int margin) { m_margin = margin; }
    int GetMargin() const { return m_margin; }

    // Set show duration in milliseconds
    void SetShowDuration(int duration) { m_showDuration = duration; }
    int GetShowDuration() const { return m_showDuration; }

    // Set auto-destroy
    void SetAutoDestroy(bool autoDestroy) { m_autoDestroy = autoDestroy; }
    bool GetAutoDestroy() const { return m_autoDestroy; }

    // Set/get calling window
    void SetCallingWindow(wxWindow* callingWindow) { m_callingWindow = callingWindow; }
    wxWindow* GetCallingWindow() const { return m_callingWindow; }

    void OnTimeout(wxTimerEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnCloseWindow(wxCloseEvent& event);

    int             m_tipWidth;
    wxWindow*       m_callingWindow;
    int             m_margin;
    wxTimer         m_timer;
    int             m_showDuration;
    bool            m_autoDestroy; // destroy on timeout
};

class wxHtmlToolTip: public wxToolTipWindowBase
{
    DECLARE_CLASS(wxHtmlToolTip)
public:
    wxHtmlToolTip(wxWindow* window);
    wxHtmlToolTip() { Init(); }
    ~wxHtmlToolTip();

    void Init();

    // Set the HTML tip
    virtual void SetTip(const wxString& tip);

    virtual wxHtmlWindow* CreateHtmlWindow();

    // Set/get HTML window
    void SetHtmlWindow(wxHtmlWindow* win) { m_htmlWindow = win; }
    wxHtmlWindow* GetHtmlWindow() const { return m_htmlWindow; }

    wxHtmlWindow*   m_htmlWindow;
};

// Just a simple text tip

class wxTextToolTip;
class wxTextToolTipWindow: public wxWindow
{
    DECLARE_EVENT_TABLE()
public:
    wxTextToolTipWindow(wxTextToolTip* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long flags = 0);

    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);

    void CreateBuffer();

    wxBitmap        m_buffer;
    wxTextToolTip*  m_tooltipWindow;
};

class wxTextToolTip: public wxToolTipWindowBase
{
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxTextToolTip)
public:
    wxTextToolTip(wxWindow* window);
    wxTextToolTip() { Init(); }
    ~wxTextToolTip();

    void Init();

    /// Allow the application to change the appearance
    void SetTipBackgroundColour(const wxColour& col);
    void SetTipForegroundColour(const wxColour& col);
    void SetTipFont(const wxFont& font);

    /// Set the HTML tip
    virtual void SetTip(const wxString& tip);

    virtual wxTextToolTipWindow* CreateTextWindow();

    const wxString& GetText() const { return m_text; }

    // Set/get text window
    void SetTextWindow(wxTextToolTipWindow* win) { m_textWindow = win; }
    wxTextToolTipWindow* GetTextWindow() const { return m_textWindow; }

    void OnSize(wxSizeEvent& event);

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

    wxTextToolTipWindow*    m_textWindow;
    wxString                m_text;
};

#endif
  // _WX_HTMLTIPWINDOW_H_
