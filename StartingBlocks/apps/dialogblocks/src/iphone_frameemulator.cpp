///////////////////////////////////////////////////////////////////////////////
// Name:        iphone_frameemulator.cpp
// Purpose:     Emulation of iPhone frame for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart, 2003
// Licence:     
///////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_IPHONE

#include "guide/pmroot.h"
#include "guide/pmproject.h"

#include "wbproxy.h"
#include "iphone_frame.h"
#include "iphone_frameemulator.h"
#include "wbutils.h"

BEGIN_EVENT_TABLE(wbIPhoneFrameEmulator, wbDialogPanel)
    EVT_SIZE(wbIPhoneFrameEmulator::OnSize)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbIPhoneFrameEmulator, wbDialogPanel)

void wbIPhoneFrameEmulator::Init()
{
    m_clientWindow = NULL;
}

wbIPhoneFrameEmulator::wbIPhoneFrameEmulator(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style)
{
    Init();
    Create(parent, id, title, pt, size, style) ;
}

bool wbIPhoneFrameEmulator::Create(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style)
{
    wbDialogPanel::Create(parent, id, pt, size, style & ~(wxVSCROLL|wxHSCROLL));
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
    SetScrollbars(0, 0, 0, 0);
#endif

    SetName(wxT("Frame window"));
    m_clientWindow = new wbIPhoneFrameClientWindow(this, -1, wxDefaultPosition, wxDefaultSize, wxNO_BORDER /* wxSUNKEN_BORDER */);
    m_clientWindow->SetName(wxT("Client window"));
    // m_clientWindow->SetBackgroundColour(*wxRED);
    return TRUE;
}

void wbIPhoneFrameEmulator::OnSize(wxSizeEvent& event)
{
    DoResize();
}

void wbIPhoneFrameEmulator::DoResize()
{
    wxSize sz = GetClientSize();
    wxSize clientSize = sz;
    wxPoint clientPos = wxPoint(0, 0);

#if 0
    if (m_menuBar && m_menuBar->IsShown())
    {
        clientSize.y -= m_menuBar->GetSize().y;
        // wxLogDebug(wxT("Setting menubar to %d, %d"), 0, 0);
        m_menuBar->SetSize(0, 0, sz.x, m_menuBar->GetSize().y);
        clientPos.y += m_menuBar->GetSize().y;
    }
#endif

    if (m_clientWindow)
    {
        // Workaround for size being optimised too much by wxWidgets
#if defined(__WXMSW__) || defined(__WXMAC__)
        m_clientWindow->DoSetSize(clientPos.x, clientPos.y, clientSize.x-1, clientSize.y-1, wxSIZE_USE_BASE|wxSIZE_AUTO);
#endif
        m_clientWindow->DoSetSize(clientPos.x, clientPos.y, clientSize.x, clientSize.y, wxSIZE_USE_BASE|wxSIZE_AUTO);
    }
}


// Expand the frame to fit all components
void wbIPhoneFrameEmulator::DoSetClientSize(int width, int height)
{
    wxSize totalSize;
    totalSize.x = width;
    totalSize.y = height;

#if 0
    if (m_menuBar && m_menuBar->IsShown())
    {
        totalSize.y += m_menuBar->GetSize().y;
    }
#endif

    // Does this cause OnSize to be called? Hopefully.
    wxPanel::DoSetClientSize(totalSize.x, totalSize.y);
}

void wbIPhoneFrameEmulator::DoGetClientSize( int *width, int *height )
{
    wxPanel::DoGetClientSize(width, height);
    wxSize totalSize;
    totalSize.x = *width;
    totalSize.y = *height;

#if 0
    if (m_menuBar && m_menuBar->IsShown())
    {
        totalSize.y -= m_menuBar->GetSize().y;
    }
#endif

    *width = totalSize.x;
    *height = totalSize.y;
}

/*
 * wbIPhoneFrameClientWindow
 */

BEGIN_EVENT_TABLE(wbIPhoneFrameClientWindow, wxMoSimulatorScreenWindow)
    EVT_LEFT_DOWN(wbIPhoneFrameClientWindow::OnLeftClick)
    EVT_SIZE(wbIPhoneFrameClientWindow::OnSize)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbIPhoneFrameClientWindow, wxMoSimulatorScreenWindow)

void wbIPhoneFrameClientWindow::Init()
{
    m_proxy = NULL;
}

wbIPhoneFrameClientWindow::wbIPhoneFrameClientWindow(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style)
                
{
    Init();
    Create(parent, id, pt, size, style & ~(wxVSCROLL|wxHSCROLL));
}

bool wbIPhoneFrameClientWindow::Create(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style)
{
    wxMoSimulatorScreenWindow::Create(parent, id, pt, size, style);
    //SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_APPWORKSPACE));
    return TRUE;
}

// this is the virtual function to be overriden in any derived class which
// wants to change how SetSize() or Move() works - it is called by all
// versions of these functions in the base class
void wbIPhoneFrameClientWindow::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    static bool inSetSize = FALSE;
    if ((sizeFlags & wxSIZE_USE_BASE) || inSetSize || (width == -1) || (height == -1))
    {
        wxMoSimulatorScreenWindow::DoSetSize(x, y, width, height, sizeFlags);
        return;
    }

    inSetSize = TRUE;
    wbIPhoneFrameEmulator* frame = wxDynamicCast(GetParent(), wbIPhoneFrameEmulator);
    if (frame)
    {
        frame->SetClientSize(width, height);
    }
    inSetSize = FALSE;
}

void wbIPhoneFrameClientWindow::OnLeftClick(wxMouseEvent& event)
{
    wbIPhoneFrameEmulator* frame = wxDynamicCast(GetParent(), wbIPhoneFrameEmulator);

    if (frame && GetProxy())
    {
        wbDialogDocument* selDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
        pmDocument* childDoc = GetProxy()->GetDocument();
        if (!selDoc || selDoc != childDoc)
        {
            if (childDoc)
            {
                pmDocument* doc = childDoc->GetViewableDocument();
                if (doc == childDoc)
                    childDoc = NULL;
                
                pmGetProjectManager().ShowDocument(doc, TRUE, childDoc);
            }
        }
    }
}

void wbIPhoneFrameClientWindow::OnSize(wxSizeEvent& event)
{
    event.Skip();
#if 0
    // Emulate frame's behaviour: size single window to
    // client area if no sizer.
    // Since wxMac currently stores wxScrollBars in the child
    // list, we have to check for a non-scrollbar window.
    wxWindow* clientSingleChild = NULL;
    wxWindowList::Node* node = GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = (wxWindow*) node->GetData();
        if (!child->IsKindOf(CLASSINFO(wxScrollBar)))
        {
            clientSingleChild = child;
            break;
        }
        node = node->GetNext();
    }
    
    if (!GetSizer() && clientSingleChild)
    {
        wxSize clientSize = GetClientSize() ;
        clientSingleChild->SetSize(0, 0, clientSize.x, clientSize.y);
    }
    else
        event.Skip();
#endif
}

/*
 * Frame preview
 */

BEGIN_EVENT_TABLE(wbIPhonePreviewFrame, wxMoSimulatorFrame)
    EVT_CLOSE(wbIPhonePreviewFrame::OnCloseWindow)
    EVT_SIZE(wbIPhonePreviewFrame::OnSize)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbIPhonePreviewFrame, wxMoSimulatorFrame)

void wbIPhonePreviewFrame::Init()
{
    m_originalProxy = NULL;
    m_clonedProxy = NULL;
}

wbIPhonePreviewFrame::wbIPhonePreviewFrame(wbIPFrameProxy* clonedProxy, wbIPFrameProxy* originalProxy, wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style, long extraStyle)
{
    Init();
    Create(clonedProxy, originalProxy, parent, id, title, pt, size, style, extraStyle) ;
}

bool wbIPhonePreviewFrame::Create(wbIPFrameProxy* clonedProxy, wbIPFrameProxy* originalProxy, wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style, long extraStyle)
{
    wxMoSimulatorFrame::Create(parent, id, title, pt, size, style);
    SetExtraStyle(extraStyle);

    m_clonedProxy = clonedProxy;
    m_originalProxy = originalProxy;

    return TRUE;
}

wbIPhonePreviewFrame::~wbIPhonePreviewFrame()
{
    if (m_originalProxy)
    {
        if (m_originalProxy->GetDocument())
            m_originalProxy->GetDocument()->RemovePreviewProxy(m_clonedProxy);

        m_originalProxy->SetPreviewFrame(NULL);
    }

    // Make sure we don't NULL the proxy pointer
    // in the document.
    if (m_clonedProxy)
    {
        m_clonedProxy->SetDocument(NULL);
        m_clonedProxy->ResetElements();
        m_clonedProxy->Destroy();
        m_clonedProxy = NULL;
    }
}

void wbIPhonePreviewFrame::OnSize(wxSizeEvent& event)
{
    event.Skip();
}

void wbIPhonePreviewFrame::OnCloseWindow(wxCloseEvent& event)
{
    Show(FALSE);
    if (m_clonedProxy)
    {
        m_clonedProxy->PopMouseHandler();
        m_clonedProxy->NullDocuments();
        m_clonedProxy->DestroyElements();
        //m_clonedProxy->ResetElements();
    }


    event.Skip();

    // Destroy();
}

IMPLEMENT_DYNAMIC_CLASS( wbIPFrame, wxMoFrame )

BEGIN_EVENT_TABLE( wbIPFrame, wxMoFrame)
    EVT_PAINT(wbIPFrame::OnPaint)
END_EVENT_TABLE()

wbIPFrame::wbIPFrame(wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

wbIPFrame::~wbIPFrame()
{
}

void wbIPFrame::Init()
{
    SetWindow(this);
}

bool wbIPFrame::Create(wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style)
{
    return wxMoFrame::Create(parent, id, caption, pos, size, style);
}

void wbIPFrame::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    PrepareDC(dc);

    PaintPanel(dc);
}

#endif
    // wbUSE_IPHONE
