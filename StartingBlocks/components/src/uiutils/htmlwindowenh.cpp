/////////////////////////////////////////////////////////////////////////////
// Name:        htmlwindowenh.h
// Purpose:     Enhanced HTML window
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id: stcontrols.cpp,v 1.12 2007/11/12 05:45:00 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/tokenzr.h"

#include "uiutils/htmlwindowenh.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"

wxEnhancedHtmlWindow::wxEnhancedHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wxHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(10);

#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

bool wxEnhancedHtmlWindow::ScrollToAnchor(const wxString& anchor)
{
    wxLogNull logNull;

    bool success = wxHtmlWindow::ScrollToAnchor(anchor);
    if (success)
    {
        // Scroll to 1 unit before, since it seems to be 1 out
        int viewX, viewY;
        GetViewStart(& viewX, & viewY);
        if (viewY > 0)
        {
            Scroll(viewX, viewY-1);
        }
    }
    return success;
}

void wxEnhancedHtmlWindow::ShowDisabled()
{
    wxColour backgroundColourRGB = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE) ;
    wxString colourStr(DataUtilities::ColourToHexString(backgroundColourRGB));

    wxString htmlStr;
    htmlStr << wxT("<HTML><HEAD></HEAD><BODY BGCOLOR=\"#") << colourStr << wxT("\">");
    htmlStr << wxT("</BODY></HTML>");
    SetPage(htmlStr);
}

void wxEnhancedHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();
    wxStringTokenizer tok(url, wxT(":"));
    if (tok.HasMoreTokens())
    {
        wxString tok1 = tok.GetNextToken();
        wxString tok2 = tok.GetNextToken();
        if (tok1 == wxT("http") || tok1 == wxT("externalhttp"))
        {
            wxString url(wxT("http:") + tok2);
            UIUtilities::ViewHTMLFile(url);
        }
        else
        {
            wxHtmlWindow::OnLinkClicked(info);
        }
    }
}

void wxEnhancedHtmlWindow::SetFontSize(int size)
{
#ifdef __WXMSW__
    static int f_sizes[5][7] =
        {
            { 5,  6, 8, 9, 10, 12, 16},
            { 6,  7, 9, 10, 12, 14, 18},
            { 7,  8, 10, 12, 16, 22, 30},
            { 9, 10, 12, 14, 18, 20, 34},
            { 10, 12, 14, 16, 20, 24, 38}
        };
#elif defined(__WXMAC__)
    static int f_sizes[5][7] =
        {
            { 6,  7,  9, 12, 14, 16, 19},
            { 8,  9, 12, 14, 16, 19, 22},
            { 9, 12, 14, 18, 24, 30, 36},
            {14, 16, 18, 24, 32, 38, 45},
            {16, 20, 24, 32, 38, 45, 50}
        };
#else
    static int f_sizes[5][7] =
        {
            { 6,  7,  9, 12, 14, 16, 19},
            { 8,  9, 12, 14, 16, 19, 22},
            {10, 12, 14, 16, 19, 24, 32},
            {14, 16, 18, 24, 32, 38, 45},
            {16, 20, 24, 32, 38, 45, 50}
        };
#endif

    SetFonts(wxEmptyString, wxEmptyString, f_sizes[size]);
}
