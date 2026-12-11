/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmlwriter.cpp
// Purpose:     Constructs HTML suitable for a wxHtmlWindow
// Author:      Julian Smart
// Modified by:
// Created:     2017-04-06
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/htmlwriter.h"
#include "datautils/datautils.h"

/*
 * Builds an HTML string suitable for setting as help text
 */

wxHtmlWriter::wxHtmlWriter()
{
    Init();
}

// Initialisation
void wxHtmlWriter::Init()
{
    m_textSize = 0;
}

// HTML
wxHtmlWriter& wxHtmlWriter::BeginHtml()
{
    m_html << wxT("<html>");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndHtml()
{
    m_html << wxT("</html>");
    return *this;
}

// Body
wxHtmlWriter& wxHtmlWriter::BeginBody()
{
    m_html << wxT("<body");
    if (m_textColour.IsOk())
        m_html << wxT(" text=\"#") << DataUtilities::ColourToHexString(m_textColour) << wxT("\"");

    if (m_backgroundColour.IsOk())
        m_html << wxT(" bgcolor=\"#") << DataUtilities::ColourToHexString(m_backgroundColour) << wxT("\"");

    m_html << wxT(">\n");

    if (m_textSize > 0)
        m_html << wxT("<font size=\"") << m_textSize << wxT("\">");

    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndBody()
{
    if (m_textSize > 0)
        m_html << wxT("</font>");

    m_html << wxT("</body>");
    return *this;
}

// Sets text size
wxHtmlWriter& wxHtmlWriter::BeginTextSize(int textSize)
{
    m_html << wxT("<font size=\"") << textSize << wxT("\">");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndTextSize()
{
    m_html << wxT("</font>");
    return *this;
}


// Adds a link to the manual
wxHtmlWriter& wxHtmlWriter::HelpLink(const wxString& linkTarget, const wxString& linkTitle)
{
    m_html << wxT("<a href=\"") << wxString(wxT("help:")) + linkTarget << wxT("\">");
    m_html << ToHTML(linkTitle) << wxT("</a>");

    return *this;
}

// Adds a link to the manual
wxHtmlWriter& wxHtmlWriter::HelpLink(int topicId, const wxString& linkTitle)
{
    m_html << wxT("<a href=\"") << wxString::Format(wxT("helpid:%d"), topicId) << wxT("\">");
    m_html << ToHTML(linkTitle) << wxT("</a>");

    return *this;
}

// Sets link
wxHtmlWriter& wxHtmlWriter::BeginLink(const wxString& url)
{
    m_html << wxT("<a href=\"") << url << wxT("\">");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndLink()
{
    m_html << wxT("</a>");
    return *this;
}

// Sets bookmark
wxHtmlWriter& wxHtmlWriter::BeginBookmark(const wxString& id)
{
    m_html << wxT("<a name=\"") << id << wxT("\">");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndBookmark()
{
    m_html << wxT("</a>");
    return *this;
}

// Converts to HTML
wxString wxHtmlWriter::ToHTML(const wxString& text) const
{
    wxString str(text);
    str.Replace(wxT("&"), wxT("&amp;"));
    str.Replace(wxT("<"), wxT("&lt;"));
    str.Replace(wxT(">"), wxT("&gt;"));
    return str;
}

// Writes a heading
wxHtmlWriter& wxHtmlWriter::Heading(const wxString& heading, int level)
{
    m_html << wxString::Format(wxT("<h%d>"), level);
    m_html << ToHTML(heading);
    m_html << wxString::Format(wxT("</h%d>"), level);
    return *this;
}

// Begins a heading
wxHtmlWriter& wxHtmlWriter::BeginHeading(int level)
{
    m_html << wxString::Format(wxT("<h%d>"), level);
    return *this;
}

// Ends a heading
wxHtmlWriter& wxHtmlWriter::EndHeading(int level)
{
    m_html << wxString::Format(wxT("</h%d>"), level);
    return *this;
}

// Writes text - converts to HTML
wxHtmlWriter& wxHtmlWriter::Text(const wxString& text)
{
    m_html << ToHTML(text);
    return *this;
}

// Writes text - without converting HTML
wxHtmlWriter& wxHtmlWriter::HTML(const wxString& text)
{
    m_html << text;
    return *this;
}

// New paragraph
wxHtmlWriter& wxHtmlWriter::Paragraph()
{
    m_html << wxT("<p>");
    return *this;
}

// Line break
wxHtmlWriter& wxHtmlWriter::LineBreak()
{
    m_html << wxT("<br>");
    return *this;
}

// Sets text colour
wxHtmlWriter& wxHtmlWriter::BeginTextColour(const wxColour& colour)
{
    m_html << wxT("<font color=\"#") << DataUtilities::ColourToHexString(colour) << wxT("\">");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndTextColour()
{
    m_html << wxT("</font>");
    return *this;
}

// Sets bold
wxHtmlWriter& wxHtmlWriter::BeginBold()
{
    m_html << wxT("<b>");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndBold()
{
    m_html << wxT("</b>");
    return *this;
}

// Sets italic
wxHtmlWriter& wxHtmlWriter::BeginItalic()
{
    m_html << wxT("<i>");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndItalic()
{
    m_html << wxT("</i>");
    return *this;
}

// Sets teletype
wxHtmlWriter& wxHtmlWriter::BeginTeletype()
{
    m_html << wxT("<tt>");
    return *this;
}

wxHtmlWriter& wxHtmlWriter::EndTeletype()
{
    m_html << wxT("</tt>");
    return *this;
}

