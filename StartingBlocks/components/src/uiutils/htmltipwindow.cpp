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

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "pch/pch.h"

#include "wx/dcbuffer.h"
#include "wx/display.h"

#include "uiutils/htmltipwindow.h"
#include "uiutils/uiutils.h"

/*!
 * Floating 'tooltip' window
 */

#if wxUSE_POPUPWIN
IMPLEMENT_CLASS(wxToolTipWindowBase, wxPopupWindow)
#else
IMPLEMENT_CLASS(wxToolTipWindowBase, wxFrame)
#endif

#if wxUSE_POPUPWIN
BEGIN_EVENT_TABLE(wxToolTipWindowBase, wxPopupWindow)
#else
BEGIN_EVENT_TABLE(wxToolTipWindowBase, wxFrame)
#endif
    EVT_CLOSE(wxToolTipWindowBase::OnCloseWindow)
    EVT_TIMER(wxID_ANY, wxToolTipWindowBase::OnTimeout)
    EVT_CHAR(wxToolTipWindowBase::OnChar)
END_EVENT_TABLE()

wxToolTipWindowBase::wxToolTipWindowBase(wxWindow* window)
{
    Init();

    m_callingWindow = window;

    CreateWindow();
}

bool wxToolTipWindowBase::CreateWindow()
{
    // Must be stay on top of frame, because we set the focus back to the old window
    // and that would hide the tip window.
    // Check that wxFRAME_FLOAT_ON_PARENT works on other platforms.

#if wxUSE_POPUPWIN
    Create(wxGetTopLevelParent(m_callingWindow), wxSIMPLE_BORDER);
#else
    // long windowStyle = wxFRAME_NO_TASKBAR|wxSTAY_ON_TOP;
    long windowStyle = wxFRAME_NO_TASKBAR|wxFRAME_FLOAT_ON_PARENT;
#if defined(__WXMAC__)
    windowStyle |= wxFRAME_TOOL_WINDOW;
#endif
    Create(wxGetTopLevelParent(m_callingWindow), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, windowStyle);
#endif

    return true;
}

void wxToolTipWindowBase::Init()
{
    m_autoDestroy = false;
    m_callingWindow = NULL;
    m_tipWidth = 150;
    m_margin = 10;
    m_showDuration = 5000; // 5 seconds
    m_timer.SetOwner(this);
}

wxToolTipWindowBase::~wxToolTipWindowBase()
{
    //m_htmlWindow->Disconnect(m_htmlWindow->GetId(), wxEVT_CHAR, wxKeyEventHandler(wxToolTipWindowBase::OnChar));
    if (m_timer.IsRunning())
        m_timer.Stop();
}

void wxToolTipWindowBase::OnTimeout(wxTimerEvent& event)
{
    if (IsShown())
    {
        HideTip();
    }
}

// Use this to start showing the tip
void wxToolTipWindowBase::StartShowing()
{
    if (m_timer.IsRunning())
        m_timer.Stop();
    m_timer.Start(m_showDuration, true /* oneShot */);
    Show(true);
    SetFocus();
}

// Hide tip
void wxToolTipWindowBase::HideTip()
{
    if (m_timer.IsRunning())
        m_timer.Stop();

    Hide();

    if (GetAutoDestroy())
        Destroy();
}

void wxToolTipWindowBase::OnCloseWindow(wxCloseEvent& event)
{
    HideTip();
}

void wxToolTipWindowBase::OnChar(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_ESCAPE)
    {
        HideTip();
    }
    else
        event.Skip();
}

// Move the tip to a suitable position relative to the object whose size
// is defined by rect
void wxToolTipWindowBase::MoveToGoodPosition(const wxRect& rect)
{
    // Make sure the window doesn't go off the bottom or right of the screen
    int displayIdx = wxDisplay::GetFromWindow(m_callingWindow);
    wxDisplay display(displayIdx);

    wxRect currentRect = GetRect();

    wxPoint windowPosition;
    if (m_callingWindow)
        windowPosition = m_callingWindow->GetParent()->ClientToScreen(m_callingWindow->GetPosition());
    else
        windowPosition = wxPoint(0, 0);

    wxRect clientArea;
    if (m_callingWindow)
        clientArea = wxRect(windowPosition, m_callingWindow->GetSize());
    else
        clientArea = display.GetClientArea();

    if ((rect.GetRight() + currentRect.GetWidth() + m_margin) > clientArea.GetRight())
    {
        // Show to the left of the object
        currentRect.SetPosition(wxPoint(rect.GetX() - currentRect.GetWidth() - m_margin, rect.GetY()));
    }
    else
    {
        // Show to the right of the object
        currentRect.SetPosition(wxPoint(rect.GetRight() + m_margin, rect.GetY()));
    }

    // Now make sure it doesn't go off the display

    if (currentRect.GetBottom() > clientArea.GetBottom())
        currentRect.SetTop(clientArea.GetBottom() - currentRect.GetHeight());
    if (currentRect.GetRight() > clientArea.GetRight())
        currentRect.SetLeft(clientArea.GetRight() - currentRect.GetWidth());

    SetPosition(currentRect.GetPosition());
}

IMPLEMENT_CLASS(wxHtmlToolTip, wxToolTipWindowBase)

wxHtmlToolTip::wxHtmlToolTip(wxWindow* window): wxToolTipWindowBase(window)
{
    Init();

    m_htmlWindow = CreateHtmlWindow();

    //m_htmlWindow->Connect(m_htmlWindow->GetId(), wxEVT_CHAR, wxKeyEventHandler(wxHtmlToolTip::OnChar));
}

void wxHtmlToolTip::Init()
{
    m_htmlWindow = NULL;
}

wxHtmlToolTip::~wxHtmlToolTip()
{
}

wxHtmlWindow* wxHtmlToolTip::CreateHtmlWindow()
{
    wxHtmlWindow* htmlWindow = new wxHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(HiDPI::Scale(m_tipWidth, this), 100), wxHW_SCROLLBAR_NEVER|wxNO_BORDER);
    htmlWindow->SetBorders(4);
#if defined(__WXGTK20__)
    int fontSize = 11;
    htmlWindow->SetStandardFonts(fontSize);
#endif

    return htmlWindow;
}

void wxHtmlToolTip::SetTip(const wxString& tip)
{
#if 1
    // To find the minimum display size, we start off
    // with a maximum size and gradually reduce the window size until wrapping starts to change
    // the height. Then we know we've reached the mininum size to display the content.

    wxSize actualSize;
    m_htmlWindow->SetPage(tip);
    //m_htmlWindow->SetPage(wxT("<html><body>Sample</body></html>"));
    m_htmlWindow->SetSize(HiDPI::Scale(m_tipWidth, this), HiDPI::Scale(100, this));
    wxSize sampleSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());

    int w = HiDPI::Scale(m_tipWidth, this);
    int oldW = w;
    //m_htmlWindow->SetPage(tip);
    bool broke = false;
    while (w > 40)
    {
        m_htmlWindow->SetSize(w, HiDPI::Scale(100, this));
        actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());
        if (actualSize.y > (sampleSize.y + 6))
        {
            m_htmlWindow->SetSize(oldW, 100);
            broke = true;
            break;
        }

        oldW = w;
        w -= 5;
    }
    if (!broke)
    {
        // If it didn't wrap, can't tell how big it is, so use maximum
        m_htmlWindow->SetSize(HiDPI::Scale(m_tipWidth, this), HiDPI::Scale(100, this));
    }
    actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());
#else
    m_htmlWindow->SetPage(tip);

    m_htmlWindow->SetSize(HiDPI::Scale(m_tipWidth, this), HiDPI::Scale(100, this));

#endif

    if (actualSize.x <= m_tipWidth)
        actualSize.x = m_htmlWindow->GetSize().x;
    actualSize.y += 4;

    m_htmlWindow->SetSize(actualSize);
    m_htmlWindow->SetInitialSize(actualSize);
    SetClientSize(m_htmlWindow->GetSize());
}

// Plain text window

BEGIN_EVENT_TABLE(wxTextToolTipWindow, wxWindow)
    EVT_PAINT(wxTextToolTipWindow::OnPaint)
    EVT_SIZE(wxTextToolTipWindow::OnSize)
END_EVENT_TABLE()

wxTextToolTipWindow::wxTextToolTipWindow(wxTextToolTip* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long flags):
    wxWindow(parent, id, pos, sz, flags)
{
    m_tooltipWindow = parent;
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    if (!GetFont().IsOk())
        SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
    CreateBuffer();
}

void wxTextToolTipWindow::OnSize(wxSizeEvent& event)
{
    CreateBuffer();

    Refresh(false);
}

void wxTextToolTipWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this, m_buffer);

    wxRect rect = GetClientRect();
    wxBrush bgBrush(GetBackgroundColour());
    wxPen bgPen(GetBackgroundColour());
    dc.SetBrush(bgBrush);
    dc.SetPen(bgPen);
    dc.DrawRectangle(rect);

    if (m_tooltipWindow)
    {
        int margin = HiDPI::Scale(m_tooltipWindow->GetMargin(), this);
        dc.SetBackgroundMode(wxTRANSPARENT);
        dc.SetTextForeground(GetForegroundColour());
        dc.SetFont(GetFont());
        wxSize sz = dc.GetTextExtent(m_tooltipWindow->GetText());

        wxPoint pt(margin, (rect.height - sz.y)/2);
        dc.DrawText(m_tooltipWindow->GetText(), pt);
    }
}

void wxTextToolTipWindow::CreateBuffer()
{
    double scale = HiDPI::GetBitmapScale(this);
    wxSize sz = GetClientSize();
    if (sz.x >= 0 && sz.y >= 0 && (!m_buffer.IsOk() || (sz != wxSize(m_buffer.GetWidth(), m_buffer.GetHeight()))))
    {
        m_buffer = wxBitmap(int(scale*sz.x), int(scale*sz.y));
    }
}

IMPLEMENT_CLASS(wxTextToolTip, wxToolTipWindowBase)

BEGIN_EVENT_TABLE(wxTextToolTip, wxToolTipWindowBase)
    EVT_SIZE(wxTextToolTip::OnSize)
END_EVENT_TABLE()

wxTextToolTip::wxTextToolTip(wxWindow* window): wxToolTipWindowBase(window)
{
    Init();

    m_textWindow = CreateTextWindow();
}

void wxTextToolTip::Init()
{
    m_textWindow = NULL;
    m_margin = 3;
}

wxTextToolTip::~wxTextToolTip()
{
}

wxTextToolTipWindow* wxTextToolTip::CreateTextWindow()
{
    wxTextToolTipWindow* textWindow = new wxTextToolTipWindow(this, wxID_ANY, wxDefaultPosition, wxSize(HiDPI::Scale(m_tipWidth, this), 100), wxNO_BORDER|wxFULL_REPAINT_ON_RESIZE);

    return textWindow;
}

void wxTextToolTip::SetTip(const wxString& tip)
{
    m_text = tip;

    if (m_textWindow)
    {
        int margin = HiDPI::Scale(GetMargin(), this);
        wxClientDC dc(this);
        dc.SetFont(m_textWindow->GetFont());
        wxSize sz = dc.GetTextExtent(wxT("Xy"));

        wxSize windowSize(m_tipWidth, sz.y + 2*margin);
        if (GetSize() != windowSize)
            SetSize(windowSize);

        m_textWindow->Refresh(false);
    }
}

void wxTextToolTip::OnSize(wxSizeEvent& event)
{
    if (m_textWindow)
        m_textWindow->SetSize(GetClientRect().GetSize());
}

void wxTextToolTip::SetTipBackgroundColour(const wxColour& col)
{
    if (m_textWindow)
        m_textWindow->SetBackgroundColour(col);
}

void wxTextToolTip::SetTipForegroundColour(const wxColour& col)
{
    if (m_textWindow)
        m_textWindow->SetForegroundColour(col);
}

void wxTextToolTip::SetTipFont(const wxFont& font)
{
    if (m_textWindow)
        m_textWindow->SetFont(font);
}

void wxTextToolTip::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxToolTipWindowBase::DoSetSize(x, y, width, height);
}
