/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_htmlview.h
// Purpose:     Book player framework - HTML view class
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_HTMLVIEW_H_
#define _BKP_HTMLVIEW_H_

/*
 * Includes
 */

#include "bookplayer/bkp_view.h"

/*
 * Styles and types
 */

/**
    @class wxBookPlayerHtmlView
    The view which coordinates navigation, page loading etc.
 */

class wxBookPlayerHtmlCtrl;

class wxBookPlayerHtmlView: public wxBookPlayerView
{
    DECLARE_CLASS(wxBookPlayerHtmlView)
public:
    wxBookPlayerHtmlView() { Init(); }

    /// Set HTML page in the appropriate window
    bool SetHtmlPage(const wxString& htmlPage);

    /// Load HTML page in the appropriate window
    bool LoadHtmlPage(const wxString& htmlPage);

    /// Get suitable HTML window
    wxBookPlayerHtmlCtrl* GetHtmlCtrl();

    void Init() { }

protected:
};

#endif
    // _BKP_HTMLVIEW_H_
