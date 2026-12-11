/////////////////////////////////////////////////////////////////////////////
// Name:        htmlformatter.cpp
// Purpose:     HTML formatting class
// Author:      Julian Smart
// Modified by:
// Created:     2007-11-27
// RCS-ID:      $Id: htmlformatter.cpp,v 1.1 2007/11/27 15:26:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "datautils/htmlformatter.h"

void wxHtmlFormatter::ConvertTextToHTML(wxString& str)
{
    str.Replace(wxT("&"), wxT("&amp;"));
    str.Replace(wxT("<"), wxT("&lt;"));
    str.Replace(wxT(">"), wxT("&gt;"));

    // Characters that can be pasted from Word

    wxString toReplace(wxT(" "));

#if wxUSE_UNICODE
    // Inverted comma
    toReplace[0] = (wxChar) 8220;
    str.Replace(toReplace, wxT("'"));

    toReplace[0] = (wxChar) 8221;
    str.Replace(toReplace, wxT("'"));

    // Double inverted comma
    toReplace[0] = (wxChar) 8216;
    str.Replace(toReplace, wxT("\""));

    toReplace[0] = (wxChar) 8217;
    str.Replace(toReplace, wxT("\""));

    // Hyphen
    toReplace[0] = (wxChar) 8211;
    str.Replace(toReplace, wxT("-"));
#else
    // Inverted comma
    toReplace[0] = (wxChar) 0x92;
    str.Replace(toReplace, wxT("'"));

    toReplace[0] = (wxChar) 0x91;
    str.Replace(toReplace, wxT("'"));

    // Double inverted comma
    toReplace[0] = (wxChar) 0x93;
    str.Replace(toReplace, wxT("\""));

    toReplace[0] = (wxChar) 0x94;
    str.Replace(toReplace, wxT("\""));

    // Hyphen
    toReplace[0] = (wxChar) 0x96;
    str.Replace(toReplace, wxT("-"));
#endif
}

wxHtmlFormatter& wxHtmlFormatter::Text(const wxString& text)
{
    wxString s(text);
    ConvertTextToHTML(s);
    return WriteHtml(s);
}
