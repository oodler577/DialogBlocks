/////////////////////////////////////////////////////////////////////////////
// Name:        clipview.h
// Purpose:     wxClipboardViewer class
// Author:      Julian Smart
// Modified by:
// Created:     09/08/99
// RCS-ID:      $Id: clipview.h,v 1.1 2007/01/28 12:59:53 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_CLIPVIEW_H_
#define _WX_CLIPVIEW_H_

#include "wx/object.h"

class WXDLLEXPORT wxClipboardViewer : public wxObject
{
friend void wxProcessClipboardEvent(wxClipboardViewer& viewer, WXUINT msg, WXWPARAM wParam, WXLPARAM lParam);

public:
    wxClipboardViewer();
    ~wxClipboardViewer();

    virtual void OnClipboardChange() = 0;

    bool Register(wxWindow* parent = NULL);
    void Unregister();

    void SubclassWin();
    void UnsubclassWin();

protected:
    WXHWND          m_hWnd;
    WXHWND          m_nextInChain;
    WXFARPROC       m_oldWndProc;

private:
    DECLARE_ABSTRACT_CLASS(wxClipboardViewer)
};

#endif
    // _WX_CLIPVIEWH_
