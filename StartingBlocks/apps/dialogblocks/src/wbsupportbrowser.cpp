/////////////////////////////////////////////////////////////////////////////
// Name:        wbsupportbrowser.cpp
// Purpose:     wxWidgets support web browser
// Author:      Julian Smart
// Modified by:
// Created:     2004-12-18
// RCS-ID:      $Id: wbsupportbrowser.cpp,v 1.4 2007/10/17 08:44:33 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_SUPPORT_WINDOW

#include "dialogblocks.h"
#include "wbutils.h"
#include "wbsupportbrowser.h"

#if wbUSE_SUPPORT_BROWSER

/*
 * wbSupportBrowserWindow
 */

IMPLEMENT_CLASS(wbSupportBrowserWindow, wbWebBrowserWindow)

BEGIN_EVENT_TABLE(wbSupportBrowserWindow, wbWebBrowserWindow)
    EVT_COMBOBOX(wbID_BROWSER_QUICK_LINKS, wbSupportBrowserWindow::OnSelectQuickLink)
END_EVENT_TABLE()

wbSupportBrowserWindow::wbSupportBrowserWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wbWebBrowserWindow(parent, id, pos, size, style)
{
    // TODO
    AddQuickLink(_("Choose a link..."), wxT(""));
    AddQuickLink(wxT("--------------------"), wxT(""));
    AddQuickLink(wxT("DialogBlocks Home"), wxT("http://www.dialogblocks.com"));
    AddQuickLink(wxT("DialogBlocks List"), wxT("http://groups.yahoo.com/group/anthemion-devtools/"));
    AddQuickLink(wxT("wxWidgets Home"), wxT("http://www.wxwidgets.org"));
    AddQuickLink(wxT("wxWidgets List"), wxT("http://news.gmane.org/gmane.comp.lib.wxwindows.general"));
    AddQuickLink(wxT("wxWidgets Forum"), wxT("http://www.solidsteel.nl/users/wxwidgets/"));
    AddQuickLink(wxT("wxWiki"), wxT("http://wiki.wxwidgets.org/"));
    AddQuickLink(wxT("Google"), wxT("http://www.google.com/"));

    wxString url = wxGetApp().GetFullAppPath(wxT("support.htm"));
    if (wxFileExists(url))
    {
        SetInitialPage(url);
    }
}

/// Add toolbar tools
void wbSupportBrowserWindow::AddToolBarTools(wxBestToolBar* toolBar)
{
    wbWebBrowserWindow::AddToolBarTools(toolBar);

    toolBar->AddSeparator();

    int comboStyle = wxCB_DROPDOWN;

    // On Mac, a read-only combo is a choice, which can look ugly on a toolbar (not centred vertically).
#ifndef __WXMAC__
    comboStyle |= wxCB_READONLY;
#endif
    wxComboBox* quickLinkCombo = new wxComboBox(toolBar, wbID_BROWSER_QUICK_LINKS,
                                                wxEmptyString,
                                                wxDefaultPosition, wxSize(120, -1), 0, NULL, comboStyle);

    toolBar->AddControl(quickLinkCombo);

#if defined(__WXMSW__) && !wxCHECK_VERSION_FULL(2,5,3,3)
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxNotebook)))
        p = p->GetParent();

    if (p && wxWinXPThemesEnabled())
    {
#if wxCHECK_VERSION(2,5,0)
        wxColour backColour = ((wxNotebook*) p)->GetThemeBackgroundColour();
#else
        wxColour backColour = wxNotebookGetThemeBackgroundColour((wxNotebook*) p);
#endif
        toolBar->SetBackgroundColour(backColour);
    }
#endif
}

/// View in a separate web browser
void wbSupportBrowserWindow::ViewInBrowser(const wxString& url)
{
    heViewHTMLFile(url);
}

/// Add quick links to quick link combobox
void wbSupportBrowserWindow::AddQuickLinks()
{
    wxComboBox* quickLinkCombo = wxDynamicCast(GetToolBar()->FindWindow(wbID_BROWSER_QUICK_LINKS), wxComboBox);
    if (quickLinkCombo)
    {
        size_t i;
        for (i = 0; i < m_quickLinkNames.GetCount(); i++)
            quickLinkCombo->Append(m_quickLinkNames[i]);

        if (m_quickLinkNames.GetCount())
            quickLinkCombo->SetSelection(0);
    }
}

/// Add a quick link
void wbSupportBrowserWindow::AddQuickLink(const wxString& name, const wxString& url)
{
    m_quickLinkNames.Add(name);
    m_quickLinkURLs.Add(url);
}

/// Intercept combobox selection
void wbSupportBrowserWindow::OnSelectQuickLink(wxCommandEvent& event)
{
    wxString name = event.GetString();
    int pos = m_quickLinkNames.Index(name);
    if (pos != wxNOT_FOUND)
    {
        wxString url = m_quickLinkURLs[pos];
        if (!url.IsEmpty())
            LoadPage(url);
    }
}

#endif
    // wbUSE_SUPPORT_BROWSER

/*
 * wbSupportHtmlWindow
 */

IMPLEMENT_CLASS(wbSupportHtmlWindow, wxHtmlWindow)

BEGIN_EVENT_TABLE(wbSupportHtmlWindow, wxHtmlWindow)
END_EVENT_TABLE()

wbSupportHtmlWindow::wbSupportHtmlWindow(wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(10);
#if wxCHECK_VERSION(2,5,3) // && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
    wxString htmlText;
    wxGetApp().GetAppResources().LoadTextResource(htmlText, _T("support.htm"));

    // Customize the HTML
    wxString verString;
    wxString date(wxString::FromAscii(__DATE__));
    verString.Printf(_T("%.2f"), wbVERSION_NUMBER);
    htmlText.Replace(_T("$VERSION$"), verString);
    htmlText.Replace(_T("$DATE$"), date);

    htmlText.Replace(_T("\"dialogblockslogo.png\""), _T("\"dialogblocks.bin#zip:dialogblockslogo.png\""));

    SetPage(htmlText);
}

void wbSupportHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();

    wxString filename = url.BeforeFirst(wxT('#'));

    heViewHTMLFile(filename);
}
#endif
    // wbUSE_SUPPORT_WINDOW
