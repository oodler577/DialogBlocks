/////////////////////////////////////////////////////////////////////////////
// Name:        wbsupportbrowser.h
// Purpose:     A browser window class
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-03
// RCS-ID:      $Id: wbsupportbrowser.h,v 1.2 2007/01/16 01:48:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBSUPPORTBROWSER_H_
#define _WB_WBSUPPORTBROWSER_H_

#include "wx/html/htmlwin.h"

#if wbUSE_SUPPORT_BROWSER

#include "web/webbrowser.h"
#include "uiutils/besttoolbar.h"

/*!
 * wbSupportBrowserWindow
 */

class wbSupportBrowserWindow: public wbWebBrowserWindow
{
DECLARE_CLASS(wbSupportBrowserWindow)
public:
    wbSupportBrowserWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCLIP_CHILDREN);

// Overrides

    /// Add toolbar tools
    virtual void AddToolBarTools(wxBestToolBar* toolBar);

    /// View in a separate web browser
    virtual void ViewInBrowser(const wxString& url) ;

// Operations

    /// Add quick links to quick link combobox
    void AddQuickLinks();

    /// Add a quick link
    void AddQuickLink(const wxString& name, const wxString& url);

// Event handlers

    /// Intercept combobox selection
    void OnSelectQuickLink(wxCommandEvent& event);

protected:

    wxArrayString   m_quickLinkNames;
    wxArrayString   m_quickLinkURLs;

DECLARE_EVENT_TABLE()
};

#endif
    // wbUSE_SUPPORT_BROWSER

/*!
 * wbSupportHtmlWindow
 * This is a fallback in case the web browser is not available.
 */

class wbSupportHtmlWindow: public wxHtmlWindow
{
DECLARE_CLASS(wbSupportHtmlWindow)
public:
    wbSupportHtmlWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCLIP_CHILDREN);

// Overrides


// Operations

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);

// Event handlers

protected:

DECLARE_EVENT_TABLE()
};


#define wbID_BROWSER_QUICK_LINKS 6100


#endif
    // _WB_WBSUPPORTBROWSER_H_

