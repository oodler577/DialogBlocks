///////////////////////////////////////////////////////////////////////////////
// Name:        wbframeemulator.cpp
// Purpose:     Emulation of frame for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2003-08-07
// RCS-ID:      $Id: wbframeemulator.cpp,v 1.9 2007/12/21 08:40:42 anthemion Exp $
// Copyright:   (c) Julian Smart, 2003
// Licence:     
///////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_FRAME_EDITOR

#include "guide/pmroot.h"
#include "guide/pmproject.h"
#include "wbproxy.h"
#include "wbproxyframe.h"
#include "wbproxytoolbar.h"
#include "wbframeemulator.h"
#include "wbutils.h"

#if wbUSE_NONSCROLLING_PANEL
BEGIN_EVENT_TABLE(wbFrameEmulator, wbNonscrollingDialogPanel)
#else
BEGIN_EVENT_TABLE(wbFrameEmulator, wbDialogPanel)
#endif
    EVT_SIZE(wbFrameEmulator::OnSize)
END_EVENT_TABLE()

#if wbUSE_NONSCROLLING_PANEL
IMPLEMENT_CLASS(wbFrameEmulator, wbNonscrollingDialogPanel)
#else
IMPLEMENT_CLASS(wbFrameEmulator, wbDialogPanel)
#endif

void wbFrameEmulator::Init()
{
    m_statusBar = NULL;
    m_menuBar = NULL;
    m_toolBar = NULL;
    m_clientWindow = NULL;
}

wbFrameEmulator::wbFrameEmulator(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style)
{
    Init();
    Create(parent, id, title, pt, size, style) ;
}

bool wbFrameEmulator::Create(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style)
{
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel::Create(parent, id, pt, size, style & ~(wxVSCROLL|wxHSCROLL));
#else
    wbDialogPanel::Create(parent, id, pt, size, style & ~(wxVSCROLL|wxHSCROLL));
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
    SetScrollbars(0, 0, 0, 0);
#endif
#endif

    SetName(wxT("Frame window"));
    m_clientWindow = new wbFrameClientWindow(this, -1, wxDefaultPosition, wxDefaultSize, wxNO_BORDER /* wxSUNKEN_BORDER */);
    m_clientWindow->SetName(wxT("Client window"));
    // m_clientWindow->SetBackgroundColour(*wxRED);
    return TRUE;
}

void wbFrameEmulator::OnSize(wxSizeEvent& event)
{
    DoResize();
}

void wbFrameEmulator::DoResize()
{
    wxSize sz = GetClientSize();
    wxSize clientSize = sz;
    wxPoint clientPos = wxPoint(0, 0);

    if (m_menuBar && m_menuBar->IsShown())
    {
        clientSize.y -= m_menuBar->GetSize().y;
        // wxLogDebug(wxT("Setting menubar to %d, %d"), 0, 0);
        m_menuBar->SetSize(0, 0, sz.x, m_menuBar->GetSize().y);
        clientPos.y += m_menuBar->GetSize().y;
    }

    if (m_toolBar && m_toolBar->IsShown())
    {
        long toolBarStyle = m_toolBar->GetWindowStyle();
        if (toolBarStyle & wxTB_VERTICAL)
        {
            clientSize.x -= m_toolBar->GetSize().x;
            m_toolBar->SetSize(0, clientPos.y, m_toolBar->GetSize().x, sz.y);
            clientPos.x += m_toolBar->GetSize().x;
        }
        else
        {
            clientSize.y -= m_toolBar->GetSize().y;

            //wxLogDebug(wxT("Setting toolbar to %d, %d"), 0, clientPos.y);
            m_toolBar->SetSize(0, clientPos.y, sz.x, m_toolBar->GetSize().y);

            // DEBUG. Seems to be a bug on Windows such that if there is tool
            // on the toolbar, it's set to 0, 0 but still reports that it's
            // at 0, 19
#if 0
            wxPoint currentPos = m_toolBar->GetPosition();
            if (currentPos != wxPoint(0, clientPos.y))
            {
                wxLogDebug(wxT("Toolbar position not set correct!"));
            }
#endif
            clientPos.y += m_toolBar->GetSize().y;
        }
    }

    if (m_statusBar && m_statusBar->IsShown())
    {
        clientSize.y -= m_statusBar->GetSize().y;
        m_statusBar->SetSize(0, clientPos.y + clientSize.y, sz.x, m_statusBar->GetSize().y);
    }
    
    if (m_clientWindow)
    {
        // Workaround for size being optimised too much by wxWidgets
#if defined(__WXMSW__) || defined(__WXMAC__)
        m_clientWindow->DoSetSize(clientPos.x, clientPos.y, clientSize.x-1, clientSize.y-1, wxSIZE_USE_BASE|wxSIZE_AUTO);
#endif
        m_clientWindow->DoSetSize(clientPos.x, clientPos.y, clientSize.x, clientSize.y, wxSIZE_USE_BASE|wxSIZE_AUTO);
#if 0
        wxSizeEvent event(clientSize, m_clientWindow->GetId());
        m_clientWindow->ProcessEvent(event);
#endif
    }
}


// Expand the frame to fit all components
void wbFrameEmulator::DoSetClientSize(int width, int height)
{
    wxSize totalSize;
    totalSize.x = width;
    totalSize.y = height;

    if (m_menuBar && m_menuBar->IsShown())
    {
        totalSize.y += m_menuBar->GetSize().y;
    }

    if (m_toolBar && m_toolBar->IsShown())
    {
        long toolBarStyle = m_toolBar->GetWindowStyle();
        if (toolBarStyle & wxTB_VERTICAL)
        {
            totalSize.x += m_toolBar->GetSize().x;
        }
        else
        {
            totalSize.y += m_toolBar->GetSize().y;
        }
    }

    if (m_statusBar && m_statusBar->IsShown())
    {
        totalSize.y += m_statusBar->GetSize().y;
    }

    // Does this cause OnSize to be called? Hopefully.
    wxPanel::DoSetClientSize(totalSize.x, totalSize.y);
}

void wbFrameEmulator::DoGetClientSize( int *width, int *height )
{
    wxPanel::DoGetClientSize(width, height);
    wxSize totalSize;
    totalSize.x = *width;
    totalSize.y = *height;

    if (m_menuBar && m_menuBar->IsShown())
    {
        totalSize.y -= m_menuBar->GetSize().y;
    }

    if (m_toolBar && m_toolBar->IsShown())
    {
        long toolBarStyle = m_toolBar->GetWindowStyle();
        if (toolBarStyle & wxTB_VERTICAL)
        {
            totalSize.x -= m_toolBar->GetSize().x;
        }
        else
        {
            totalSize.y -= m_toolBar->GetSize().y;
        }
    }

    if (m_statusBar && m_statusBar->IsShown())
    {
        totalSize.y -= m_statusBar->GetSize().y;
    }

    *width = totalSize.x;
    *height = totalSize.y;
}

/// Creates the simulated menubar
wbMenuBar* wbFrameEmulator::CreateMenuBar(wbMenuBarProxy* menuBarProxy)
{
    if (m_menuBar)
        return m_menuBar;
    m_menuBar = new wbMenuBar(this, -1, wxDefaultPosition, wxSize(100, 25));

    {
        wxClientDC dc(m_menuBar);
        
        wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        dc.SetFont(standardFont);
        dc.SetBackgroundMode(wxTRANSPARENT);
        dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
        
        wxCoord w, h;
        dc.GetTextExtent(wxT("X"), & w, & h);
        int menuBarHeight = (int) (1.5 * (double) h );
        m_menuBar->SetSize(0, 0, 100, menuBarHeight);
    }
    
    m_menuBar->SetMenuBarProxy(menuBarProxy);

    DoResize();
    return m_menuBar;
}

/// Destroys the simulated menubar
void wbFrameEmulator::DestroyMenuBar()
{
    if (m_menuBar)
    {
        delete m_menuBar;
        m_menuBar = NULL;
        DoResize();
    }
}

/*
 * wbMenuBar
 */

BEGIN_EVENT_TABLE(wbMenuBar, wbDialogPanel)
    EVT_PAINT(wbMenuBar::OnPaint)
    EVT_LEFT_DOWN(wbMenuBar::OnLeftClick)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbMenuBar, wbDialogPanel)

void wbMenuBar::Init()
{
    m_menuBar = NULL;
    m_menuBarProxy = NULL;
    m_menuProxy = NULL;
    m_tempMenu = NULL;
}

wbMenuBar::~wbMenuBar()
{
    if (m_tempMenu)
        delete m_tempMenu;
    m_tempMenu = NULL;
}

wbMenuBar::wbMenuBar(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style): wbDialogPanel(parent, id, pt, size, style)
{
    Init();
}

bool wbMenuBar::Create(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style)
{
    return wbDialogPanel::Create(parent, id, pt, size, style);
}

void wbMenuBar::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);

    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    dc.SetFont(standardFont);
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));

    wxCoord w, h;
    dc.GetTextExtent(wxT("X"), & w, & h);

    if (GetMenuBarProxy())
    {
        int spacing = 10;
        int x = 5;
        wxSize sz = GetClientSize();

        wxObjectList::compatibility_iterator node = GetMenuBarProxy()->GetChildren().GetFirst();
        while (node)
        {
            wbMenuProxy* menuProxy = wxDynamicCast(node->GetData(), wbMenuProxy);
            if (menuProxy)
            {
                wxCoord labelWidth, labelHeight;
                wxString label = menuProxy->GetPropertyString(wxT("Label"));
                label = wxStripMenuCodes(label);
                if (label.IsEmpty())
                    label = wxT("Menu");

                dc.GetTextExtent(label, & labelWidth, & labelHeight);
                int y = (sz.y - h)/2;
                dc.DrawText(label, x, y);
                x += labelWidth;
                x += spacing;
            }
            node = node->GetNext();
        }
    }
    else if (GetMenuProxy())
    {
        int spacing = 10;
        int x = 5;
        wxSize sz = GetClientSize();

        wxCoord labelWidth, labelHeight;
        wxString label = GetMenuProxy()->GetPropertyString(wxT("Label"));
        if (label.IsEmpty())
            label = wxT("Menu");

        label = wxStripMenuCodes(label);
        dc.GetTextExtent(label, & labelWidth, & labelHeight);
        int y = (sz.y - h)/2;
        dc.DrawText(label, x, y);
        x += labelWidth;
        x += spacing;
    }
}

// Set an appropriate the size for a single menu
void wbMenuBar::SetMenuSize(const wxString& label)
{
    wxClientDC dc(this);
    
    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    dc.SetFont(standardFont);
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    
    wxCoord w, h;
    dc.GetTextExtent(label, & w, & h);
    int menuBarHeight = (int) (1.5 * (double) h );
    int menuBarWidth = w + 10;
    
    SetSize(wxSize(menuBarWidth, menuBarHeight));
}

// Set an appropriate size for a standalone menubar
void wbMenuBar::SetMenuBarSize()
{
    wxClientDC dc(this);
    
    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    dc.SetFont(standardFont);
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    
    wxCoord w, h;
    dc.GetTextExtent(wxT("X"), & w, & h);

    int menuBarHeight = (int) (1.5 * (double) h );
    int menuBarWidth = w + 10;

    int spacing = 10;
    int x = 5;
    wxSize sz = GetClientSize();
    
    wxObjectList::compatibility_iterator node = GetMenuBarProxy()->GetChildren().GetFirst();
    while (node)
    {
        wbMenuProxy* menuProxy = wxDynamicCast(node->GetData(), wbMenuProxy);
        if (menuProxy)
        {
            wxCoord labelWidth, labelHeight;
            wxString label = menuProxy->GetPropertyString(wxT("Label"));
            label = wxStripMenuCodes(label);
            if (label.IsEmpty())
                label = wxT("Menu");
            
            dc.GetTextExtent(label, & labelWidth, & labelHeight);
            x += labelWidth;
            x += spacing;
        }
        node = node->GetNext();
    }
    
    menuBarWidth = x;

    SetSize(wxSize(menuBarWidth, menuBarHeight));
}

// Get the number of menus
int wbMenuBar::GetMenuCount()
{
    if (GetMenuBarProxy())
        return GetMenuBarProxy()->GetChildren().GetCount();
    else if (GetMenuProxy())
        return 1;
    else
        return 0;
}

// Find the given menu.
wbMenuProxy* wbMenuBar::GetMenu(int menuPos)
{
    if (GetMenuBarProxy())
    {
#ifdef __WXDEBUG__
        int count = GetMenuCount();
#endif
        
        wxASSERT( menuPos < count );
        
        wxObjectList::compatibility_iterator node = GetMenuBarProxy()->GetChildren().Item(menuPos);
        wbMenuProxy* menuProxy = wxDynamicCast(node->GetData(), wbMenuProxy);
        return menuProxy;
    }
    else if (GetMenuProxy() && menuPos == 0)
    {
        return GetMenuProxy();
    }
    return NULL;
}

// Find the rectangle enclosing the given menu
wxRect wbMenuBar::GetMenuRect(int menuPos)
{
#ifdef __WXDEBUG__
    int count = GetMenuCount();
#endif
    
    wxASSERT( menuPos < count );

    int spacing = 10;
    wxRect rect;
    rect.x = 5;
    rect.y = 0;
    rect.height = GetClientSize().y;

    wxClientDC dc(this);

    wxFont standardFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    dc.SetFont(standardFont);
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));

    int i;
    for (i = 0; i <= menuPos; i++)
    {
        wbMenuProxy* menuProxy = GetMenu(i);
        if (menuProxy)
        {
            wxString label = menuProxy->GetPropertyString(wxT("Label"));
            label = wxStripMenuCodes(label);
            if (label.IsEmpty())
                label = wxT("Menu");
            wxCoord w, h;
            dc.GetTextExtent(label, & w, & h);

            rect.width = w;

            if (i != menuPos)
            {
                rect.x += w;
                rect.x += spacing;
            }
        }
    }
    return rect;
}

// Find the rectangle enclosing the given menu
wxRect wbMenuBar::GetMenuRect(wbMenuProxy* menuProxy)
{
    int i = 0;
    for (i = 0; i < GetMenuCount(); i++)
    {
        wbMenuProxy* m = GetMenu(i);
        if (m == menuProxy)
            return GetMenuRect(i);
    }
    return wxRect();
}

// Find the menu clicked on (if any)
wbMenuProxy* wbMenuBar::HitTest(const wxPoint& pt)
{
    int i;
    int count = GetMenuCount();
    for (i = 0; i < count; i++)
    {
        wxRect rect = GetMenuRect(i);
        if (rect.Contains(pt))
        {
            return GetMenu(i);
#if 0
            wxObjectList::compatibility_iterator node = GetMenuBarProxy()->GetChildren().Item(i);
            wbMenuProxy* menuProxy = wxDynamicCast(node->GetData(), wbMenuProxy);
            return menuProxy;
#endif
        }
    }
    return NULL;
}

void wbMenuBar::OnLeftClick(wxMouseEvent& event)
{
    if (GetMenuBarProxy() || GetMenuProxy())
    {
        // Make sure this element is selected

        wbDialogDocument* selDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
        pmDocument* childDoc = NULL;
        if (GetMenuBarProxy())
            childDoc = GetMenuBarProxy()->GetDocument();
        else if (GetMenuProxy())
            childDoc = GetMenuProxy()->GetDocument();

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

    wbMenuProxy* menuProxy = HitTest(event.GetPosition());
    if (menuProxy)
    {
        int id = 50000;
        wxMenu* menu = CreateMenu(menuProxy, id, true);
        if (menu)
        {
            if (m_tempMenu)
                delete m_tempMenu;
            m_tempMenu = menu;
            wxWindow* parent = GetParent();
            
            wxRect rect = GetMenuRect(menuProxy);
            wxPoint pt = wxPoint(rect.GetLeft(), rect.GetBottom());
            
            pt = ClientToScreen(pt);
            pt = parent->ScreenToClient(pt);
            
            parent->PopupMenu(menu, pt);
        }

#if 0
        wxString label = menuProxy->GetPropertyString(wxT("Label"));
        wxString msg;
        msg.Printf(wxT("Clicked on %s"), (const wxChar*) label);
        wxMessageBox(msg);
#endif
    }
}

// Construct a menu for the given wbMenuProxy
wxMenu* wbMenuBar::CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor)
{
    return menuProxy->CreateMenu(id, inEditor);
}

#if 0
/*
 * wbStatusBar
 */

BEGIN_EVENT_TABLE(wbStatusBar, wxStatusBar)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbStatusBar, wxStatusBar)

void wbStatusBar::Init()
{
}

wbStatusBar::wbStatusBar(wxWindow* parent, wxWindowID id,
                long style): wxStatusBar(parent, id, style)
{
    Init();
}

bool wbStatusBar::Create(wxWindow* parent, wxWindowID id,
                         long style)
{
    return wxStatusBar::Create(parent, id, style);
}
#endif

/*
 * wbFrameClientWindow
 */

#if wbUSE_NONSCROLLING_PANEL
BEGIN_EVENT_TABLE(wbFrameClientWindow, wbNonscrollingDialogPanel)
#else
BEGIN_EVENT_TABLE(wbFrameClientWindow, wbDialogPanel)
#endif
    EVT_LEFT_DOWN(wbFrameClientWindow::OnLeftClick)
    EVT_SIZE(wbFrameClientWindow::OnSize)
END_EVENT_TABLE()

#if wbUSE_NONSCROLLING_PANEL
IMPLEMENT_CLASS(wbFrameClientWindow, wbNonscrollingDialogPanel)
#else
IMPLEMENT_CLASS(wbFrameClientWindow, wbDialogPanel)
#endif

void wbFrameClientWindow::Init()
{
}

wbFrameClientWindow::wbFrameClientWindow(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style)
                
{
    Init();
    Create(parent, id, pt, size, style & ~(wxVSCROLL|wxHSCROLL));
}

bool wbFrameClientWindow::Create(wxWindow* parent, wxWindowID id,
                const wxPoint& pt, const wxSize& size,
                long style)
{
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel::Create(parent, id, pt, size, style);
#else
    wbDialogPanel::Create(parent, id, pt, size, style);
#endif
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_APPWORKSPACE));
    return TRUE;
}

// this is the virtual function to be overriden in any derived class which
// wants to change how SetSize() or Move() works - it is called by all
// versions of these functions in the base class
void wbFrameClientWindow::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    static bool inSetSize = FALSE;
    if ((sizeFlags & wxSIZE_USE_BASE) || inSetSize || (width == -1) || (height == -1))
    {
        wxPanel::DoSetSize(x, y, width, height, sizeFlags);
        return;
    }

    inSetSize = TRUE;
    wbFrameEmulator* frame = (wbFrameEmulator*) GetParent();
    if (frame)
    {
        frame->SetClientSize(width, height);
    }
    inSetSize = FALSE;
}

void wbFrameClientWindow::OnLeftClick(wxMouseEvent& event)
{
    wbFrameEmulator* frame = (wbFrameEmulator*) GetParent();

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

void wbFrameClientWindow::OnSize(wxSizeEvent& event)
{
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
}

/*
 * Frame preview
 */

BEGIN_EVENT_TABLE(wbPreviewFrame, wxFrame)
    EVT_CLOSE(wbPreviewFrame::OnCloseWindow)
    EVT_SIZE(wbPreviewFrame::OnSize)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wbPreviewFrame, wxFrame)

void wbPreviewFrame::Init()
{
    m_originalProxy = NULL;
    m_clonedProxy = NULL;
#if wbUSE_AUI_SUPPORT
    m_auiInitialized = false;
    m_auiManager = NULL;
#endif
}

wbPreviewFrame::wbPreviewFrame(wbFrameProxy* clonedProxy, wbFrameProxy* originalProxy, wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style, long extraStyle)
{
    Init();
    Create(clonedProxy, originalProxy, parent, id, title, pt, size, style, extraStyle) ;
}

bool wbPreviewFrame::Create(wbFrameProxy* clonedProxy, wbFrameProxy* originalProxy, wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style, long extraStyle)
{
    wxFrame::Create(parent, id, title, pt, size, style);
    SetExtraStyle(extraStyle);

    m_clonedProxy = clonedProxy;
    m_originalProxy = originalProxy;

    return TRUE;
}

wbPreviewFrame::~wbPreviewFrame()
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

#if wbUSE_AUI_SUPPORT
    AuiUninit();
#endif
}

void wbPreviewFrame::OnSize(wxSizeEvent& event)
{
#if wbUSE_AUI_SUPPORT
    if (!GetAuiManager())
#endif
    {
        event.Skip();
    }
}

void wbPreviewFrame::OnCloseWindow(wxCloseEvent& event)
{
    Show(FALSE);
    if (m_clonedProxy)
    {
        m_clonedProxy->PopMouseHandler();
        m_clonedProxy->NullDocuments();
        m_clonedProxy->DestroyElements();
        //m_clonedProxy->ResetElements();
    }
    // Destroy();
}

/// Creates the real menubar
wxMenuBar* wbPreviewFrame::CreateMenuBar(wbMenuBarProxy* menuBarProxy)
{
    wxMenuBar* menuBar = new wxMenuBar;

    int id = 50000;

    wxObjectList::compatibility_iterator node = menuBarProxy->GetChildren().GetFirst();
    while (node)
    {
        wbMenuProxy* child = wxDynamicCast(node->GetData(), wbMenuProxy);
        if (child)
        {
            wxMenu* menu = CreateMenu(child, id, false);
            wxString label = child->GetPropertyString(wxT("Label"));
            if (menu && !label.IsEmpty())
                menuBar->Append(menu, label);
        }

        node = node->GetNext();
    }

    return menuBar;
}

// Construct a menu for the given wbMenuProxy
wxMenu* wbPreviewFrame::CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor)
{
    if (m_clonedProxy->GetMenuBarProxy())
        return m_clonedProxy->GetMenuBarProxy()->CreateMenu(menuProxy, id, inEditor);
    else
        return NULL;
}

#if wbUSE_AUI_SUPPORT
bool wbPreviewFrame::AuiInit()
{
    if (!m_auiInitialized)
    {
        if (!m_auiManager)
            m_auiManager = new wxAuiManager;
        m_auiManager->SetManagedWindow(this);
#if defined(__WXMAC__)
        m_auiManager->SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
#endif
        m_auiInitialized = true;
    }
    return true;
}

bool wbPreviewFrame::AuiUninit()
{
    if (m_auiInitialized)
    {
        if (m_auiManager)
        {
            m_auiManager->UnInit();
            delete m_auiManager;
            m_auiManager = NULL;
        }
        m_auiInitialized = false;
    }
    return true;
}
#endif

#endif
    // __WBFRAMEEMULATOR_H_
