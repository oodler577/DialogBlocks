/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmlwriter.h
// Purpose:     Constructs HTML suitable for a wxHtmlWindow
// Author:      Julian Smart
// Modified by:
// Created:     2017-04-06
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLWRITER_H_
#define _HTMLWRITER_H_

/*
 * Builds an HTML string suitable for setting as help text
 */

class wxHtmlWriter
{
public:
    wxHtmlWriter();

    // Initialisation
    void Init();

    // Returns the complete HTML string
    const wxString& GetHtml() const { return m_html; }

    // HTML
    wxHtmlWriter& BeginHtml();
    wxHtmlWriter& EndHtml();

    // Body
    wxHtmlWriter& BeginBody();
    wxHtmlWriter& EndBody();

    // Writes a heading
    wxHtmlWriter& Heading(const wxString& heading, int level = 1);

    // Begins a heading
    wxHtmlWriter& BeginHeading(int level = 1);

    // Ends a heading
    wxHtmlWriter& EndHeading(int level = 1);

    // Writes text - converts to HTML
    wxHtmlWriter& Text(const wxString& text);
    
    // Inserts a space
    wxHtmlWriter& Space() { return Text(wxT(" ")); }

    // Writes text - without converting HTML
    wxHtmlWriter& HTML(const wxString& text);

    // New paragraph
    wxHtmlWriter& Paragraph();

    // Line break
    wxHtmlWriter& LineBreak();

    // Adds a link to the manual
    wxHtmlWriter& HelpLink(const wxString& linkTarget, const wxString& linkTitle = wxEmptyString);

    // Adds a link to the manual
    wxHtmlWriter& HelpLink(int topicId, const wxString& linkTitle = wxEmptyString);

    // Sets link
    wxHtmlWriter& BeginLink(const wxString& url);
    wxHtmlWriter& EndLink();

    // Sets bookmark
    wxHtmlWriter& BeginBookmark(const wxString& id);
    wxHtmlWriter& EndBookmark();

    // Sets text size
    wxHtmlWriter& BeginTextSize(int textSize);
    wxHtmlWriter& EndTextSize();

    // Sets text colour
    wxHtmlWriter& BeginTextColour(const wxColour& colour);
    wxHtmlWriter& EndTextColour();

    // Sets bold
    wxHtmlWriter& BeginBold();
    wxHtmlWriter& EndBold();

    // Sets italic
    wxHtmlWriter& BeginItalic();
    wxHtmlWriter& EndItalic();

    // Sets teletype
    wxHtmlWriter& BeginTeletype();
    wxHtmlWriter& EndTeletype();

    // Set the overall text colour
    wxHtmlWriter& SetTextColour(const wxColour& colour) { m_textColour = colour; return *this; }

    // Set the overall background colour
    wxHtmlWriter& SetBackgroundColour(const wxColour& colour) { m_backgroundColour = colour; return *this; }

    // Set the overall text size
    wxHtmlWriter& SetTextSize(int sz) { m_textSize = sz; return *this; }

    // Converts to HTML
    wxString ToHTML(const wxString& text) const;

protected:

    wxString    m_html;
    wxColour    m_textColour;
    wxColour    m_backgroundColour;
    int         m_textSize;
};

#endif
 // _HTMLWRITER_H_

