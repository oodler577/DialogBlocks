/////////////////////////////////////////////////////////////////////////////
// Name:        clipview.cpp
// Purpose:     wxClipboardViewer implementation
// Author:      Julian Smart
// Modified by:
// Created:     09/08/99
// RCS-ID:      $Id: clipview.cpp,v 1.1 2007/01/28 12:59:53 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/window.h"
#include "wx/msw/private.h"
#include "wx/intl.h"
#include "wx/log.h"

#include "uiutils/clipview.h"

// ----------------------------------------------------------------------------
// private functions
// ----------------------------------------------------------------------------

wxList wxClipboardViewerList(wxKEY_INTEGER);
UINT WINAPI /* _EXPORT */ wxClipboardViewerProc(HWND hwnd, UINT msg, WORD wParam, DWORD lParam);

// ----------------------------------------------------------------------------
// macros
// ----------------------------------------------------------------------------

#ifdef __WIN32__
    #define _EXPORT /**/
#else
    #define _EXPORT _export
#endif

#if !USE_SHARED_LIBRARY
    IMPLEMENT_ABSTRACT_CLASS(wxClipboardViewer, wxObject)
#endif

#if !wxCHECK_VERSION(2,9,0)
extern const wxChar* wxCanvasClassName;
#endif

// ============================================================================
// implementation
// ============================================================================

// ----------------------------------------------------------------------------
// wxClipboardViewer class
// ----------------------------------------------------------------------------
wxClipboardViewer::wxClipboardViewer()
{
    m_hWnd = (WXHWND) 0;
    m_nextInChain = (WXHWND) 0;
    m_oldWndProc = 0;
}

wxClipboardViewer::~wxClipboardViewer()
{
    Unregister();

    wxClipboardViewerList.DeleteObject(this);
}

bool wxClipboardViewer::Register(wxWindow* parent)
{
    wxClipboardViewerList.DeleteObject(this);

#if wxCHECK_VERSION(2,9,0)
    const wxChar* className = wxApp::GetRegisteredClassName(wxT("wxWindow"), COLOR_BTNFACE);
#else
    const wxChar* className = wxCanvasClassName;
#endif

    m_hWnd = (WXHWND)CreateWindowEx(0,
                                        className,
                                        _T("Dummy frame"),
                                        WS_OVERLAPPED,
                                        0, 0,
                                        0, 0,
                                        parent ? (HWND) parent->GetHWND() : (HWND) wxTheApp->GetTopWindow()->GetHWND(), (HMENU) NULL,
                                        wxGetInstance(),
                                        NULL);

    if (m_hWnd)
    {
        wxClipboardViewerList.Append((long) m_hWnd, this);
        SubclassWin();
        m_nextInChain = (WXHWND) ::SetClipboardViewer((HWND) m_hWnd);

        return TRUE;
    }
    else
    {
        wxLogSysError(_("Couldn't create a clipboard viewer window"));

        return FALSE;
    }
    return FALSE;
}

void wxClipboardViewer::Unregister()
{
    if (m_hWnd) {
        UnsubclassWin();
        ::ChangeClipboardChain((HWND) m_hWnd, (HWND) m_nextInChain);
        if (m_hWnd && ::IsWindow((HWND) m_hWnd))
            ::DestroyWindow((HWND) m_hWnd);

        wxClipboardViewerList.DeleteObject(this);
    }
    m_hWnd = 0 ;
    m_nextInChain = (WXHWND) 0;
    m_oldWndProc = 0;
}

void wxClipboardViewer::SubclassWin()
{
    wxASSERT_MSG( !m_oldWndProc, _T("subclassing window twice?") );

    HWND hwnd = (HWND)m_hWnd;
    wxCHECK_RET( ::IsWindow(hwnd), _T("invalid HWND in SubclassWin") );

    //m_oldWndProc = (WXFARPROC) GetWindowLong(hwnd, GWL_WNDPROC);
    //SetWindowLong(hwnd, GWL_WNDPROC, (LONG) wxClipboardViewerProc);

    // 64-bit compatibility
    m_oldWndProc = (WXFARPROC) GetWindowLongPtr(hwnd, GWLP_WNDPROC);
    SetWindowLongPtr(hwnd, GWLP_WNDPROC, (LONG_PTR) wxClipboardViewerProc);
}

void wxClipboardViewer::UnsubclassWin()
{
    // Restore old Window proc
    if ( m_hWnd && m_oldWndProc)
    {
        if (::IsWindow((HWND) m_hWnd))
        {
            // wxCHECK_RET( ::IsWindow((HWND) m_hWnd), _T("invalid HWND in UnsubclassWin") );
            //FARPROC farProc = (FARPROC) GetWindowLong((HWND) m_hWnd, GWL_WNDPROC);
            FARPROC farProc = (FARPROC) GetWindowLongPtr((HWND) m_hWnd, GWLP_WNDPROC);
            if ( (m_oldWndProc != 0) && (farProc != (FARPROC) m_oldWndProc) )
            {
                //SetWindowLong((HWND) m_hWnd, GWL_WNDPROC, (LONG) m_oldWndProc);
                SetWindowLongPtr((HWND) m_hWnd, GWLP_WNDPROC, (LONG_PTR) m_oldWndProc);
                m_oldWndProc = 0;
                m_hWnd = 0;
            }
        }
    }
}

// ----------------------------------------------------------------------------
// private functions
// ----------------------------------------------------------------------------
void wxProcessClipboardEvent(wxClipboardViewer& viewer, WXUINT msg, WXWPARAM wParam, WXLPARAM lParam)
{
    // Avoid processing spurious events
    if ( viewer.m_hWnd == 0)
        return;

    switch (msg)
    {
        case WM_CHANGECBCHAIN:
        {
            HWND toRemove = (HWND) (WPARAM) wParam;
            HWND nextInChain = (HWND) (LPARAM) lParam;

            if (toRemove == (HWND) viewer.m_nextInChain)
                viewer.m_nextInChain = (WXHWND) nextInChain;
            else
            {
                if (viewer.m_nextInChain)
                    ::SendMessage((HWND) viewer.m_nextInChain, WM_CHANGECBCHAIN, (WPARAM) wParam, (LPARAM) lParam);
            }
            break;
        }
        case WM_DRAWCLIPBOARD:
        {
            viewer.OnClipboardChange();
            if ((HWND) viewer.m_nextInChain)
                ::SendMessage((HWND) viewer.m_nextInChain, WM_DRAWCLIPBOARD, 0, 0);
            break;
        }
        default:
        {
            break;
        }
    }
}

UINT WINAPI _EXPORT wxClipboardViewerProc(HWND hwnd, UINT msg, WORD wParam, DWORD lParam)
{
    wxNode *node = wxClipboardViewerList.Find((long) hwnd);

    if (node)
    {
        wxProcessClipboardEvent(*(wxClipboardViewer *)node->GetData(), (WXUINT) msg, (WXWPARAM) wParam, (WXLPARAM) lParam);
    }

    return 0;
}
