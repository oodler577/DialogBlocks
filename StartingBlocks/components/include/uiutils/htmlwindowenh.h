/////////////////////////////////////////////////////////////////////////////
// Name:        htmlwindowenh.h
// Purpose:     Enhanced HTML window
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLWINDOWENH_H_
#define _HTMLWINDOWENH_H_

#include "wx/html/htmlwin.h"

// An HTML window with enhancements
class wxEnhancedHtmlWindow: public wxHtmlWindow
{
public:
    wxEnhancedHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style = wxHW_SCROLLBAR_AUTO);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void ShowDisabled();

    bool ScrollToAnchor(const wxString& anchor);

    // Set font size to very small, small, normal, large, very large
    // (0 -> 6)
    void SetFontSize(int size);

protected:
};

#endif
    // _HTMLWINDOWENH_H_

