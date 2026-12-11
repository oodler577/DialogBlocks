/////////////////////////////////////////////////////////////////////////////
// Name:        richpanel.h
// Purpose:     Panel with HTML and/or wxRTC description part
// Author:      Julian Smart
// Modified by:
// Created:     2017-04-01
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHPANEL_H_
#define _RICHPANEL_H_

#include "wx/html/htmlwin.h"

// An HTML window with enhancements
class wxRichPanelHtmlWindow: public wxHtmlWindow
{
public:
    wxRichPanelHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void ShowDisabled();

    bool ScrollToAnchor(const wxString& anchor);

    // Set font size to very small, small, normal, large, very large
    // (0 -> 6)
    void SetFontSize(int size);

protected:
};

#endif
    // _RICHPANEL_H_

