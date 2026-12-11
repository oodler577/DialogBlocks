/////////////////////////////////////////////////////////////////////////////
// Name:        htmlformatter.h
// Purpose:     HTML formatting class
// Author:      Julian Smart
// Modified by:
// Created:     2007-11-27
// RCS-ID:      $Id: htmlformatter.h,v 1.1 2007/11/27 15:26:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_HTMLFORMATTER_H_
#define _WX_HTMLFORMATTER_H_

// Helper class to construct HTML
class wxHtmlFormatter
{
public:

    wxHtmlFormatter()
    {
    }

    wxHtmlFormatter& Header() { return WriteHtml(wxT("<html>")); }
    wxHtmlFormatter& Footer() { return WriteHtml(wxT("</html>")); }

    wxHtmlFormatter& BodyStart(const wxString& attributes = wxEmptyString) { return WriteHtml(wxT("<body ") + attributes + wxT(">")); }
    wxHtmlFormatter& BodyEnd() { return WriteHtml(wxT("</body>")); }

    wxHtmlFormatter& Text(const wxString& text);

    wxHtmlFormatter& TableStart(int border = 0) { return WriteHtml(wxString::Format(wxT("<table border=%d"), border)); }
    wxHtmlFormatter& TableEnd() { return WriteHtml(wxT("</table>")); }

    wxHtmlFormatter& RowStart() { return WriteHtml(wxT("<row>")); }
    wxHtmlFormatter& RowEnd() { return WriteHtml(wxT("</row>")); }

    wxHtmlFormatter& CellStart(const wxString& align = wxT("left")) { return WriteHtml(wxT("<td align=") + align + wxT(">")); }
    wxHtmlFormatter& CellEnd() { return WriteHtml(wxT("</td>")); }

    wxHtmlFormatter& CentreStart() { return WriteHtml(wxT("<center>")); }
    wxHtmlFormatter& CentreEnd() { return WriteHtml(wxT("</center>")); }

    wxHtmlFormatter& BoldStart()  { return WriteHtml(wxT("<b>")); }
    wxHtmlFormatter& BoldEnd() { return WriteHtml(wxT("</b>")); }

    wxHtmlFormatter& ItalicStart() { return WriteHtml(wxT("<i>")); }
    wxHtmlFormatter& ItalicEnd() { return WriteHtml(wxT("</i>")); }

    wxHtmlFormatter& Para() { return WriteHtml(wxT("<p>")); }
    wxHtmlFormatter& Line() { return WriteHtml(wxT("<br>")); }
    wxHtmlFormatter& Rule() { return WriteHtml(wxT("<hr>")); }

    wxHtmlFormatter& HeadingStart(int i) { return WriteHtml(wxString::Format(wxT("<h%d>"), i)); }
    wxHtmlFormatter& HeadingEnd(int i) { return WriteHtml(wxString::Format(wxT("</h%d>"), i)); }

    wxHtmlFormatter& URLStart(const wxString& anchor) { return WriteHtml(wxString::Format(wxT("<a href=\"%s\">"), anchor.c_str())); }
    wxHtmlFormatter& URLEnd() { return WriteHtml(wxString::Format(wxT("</a>"))); }

    wxHtmlFormatter& LargeStart(const wxString& anchor) { return WriteHtml(wxString::Format(wxT("<large>"))); }
    wxHtmlFormatter& LargeEnd() { return WriteHtml(wxString::Format(wxT("</large>"))); }

    wxHtmlFormatter& ImageStart(const wxString& img) { return WriteHtml(wxString::Format(wxT("<img src=\"%s\">"), img.c_str())); }
    wxHtmlFormatter& ImageEnd() { return WriteHtml(wxString::Format(wxT("</img>"))); }

    const wxString& GetHtml() const { return m_html; }

    wxHtmlFormatter& WriteHtml(const wxString& html) { m_html << html; return *this; }

    static void ConvertTextToHTML(wxString& str);

    wxString m_html;
};


#endif
    // _WX_HTMLFORMATTER_H_
