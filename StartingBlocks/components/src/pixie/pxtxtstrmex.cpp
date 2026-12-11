/////////////////////////////////////////////////////////////////////////////
// Name:        txtstrmex.cpp
// Purpose:     Enhanced version of wxTextOutputStreamEx that does encoding
//              conversion in non-Unicode builds
// Author:      Julian Smart
// Modified by:
// Created:     2008-04-10
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#if wxUSE_STREAMS

#include "pixie/pxtxtstrmex.h"
#include <ctype.h>

wxTextOutputStreamEx::wxTextOutputStreamEx(wxOutputStream& s,
                                       wxEOL mode,
                                       const wxMBConv& conv)
  : m_output(s), m_conv(conv.Clone())
{
    m_mode = mode;
    if (m_mode == wxEOL_NATIVE)
    {
#if defined(__WXMSW__) || defined(__WXPM__)
        m_mode = wxEOL_DOS;
#elif defined(__WXMAC__) && !defined(__DARWIN__)
        m_mode = wxEOL_MAC;
#else
        m_mode = wxEOL_UNIX;
#endif
    }
}

wxTextOutputStreamEx::~wxTextOutputStreamEx()
{
    delete m_conv;
}

void wxTextOutputStreamEx::SetMode(wxEOL mode)
{
    m_mode = mode;
    if (m_mode == wxEOL_NATIVE)
    {
#if defined(__WXMSW__) || defined(__WXPM__)
        m_mode = wxEOL_DOS;
#elif defined(__WXMAC__) && !defined(__DARWIN__)
        m_mode = wxEOL_MAC;
#else
        m_mode = wxEOL_UNIX;
#endif
    }
}

void wxTextOutputStreamEx::Write32(wxUint32 i)
{
    wxString str;
    str.Printf(wxT("%u"), i);

    WriteString(str);
}

void wxTextOutputStreamEx::Write16(wxUint16 i)
{
    wxString str;
    str.Printf(wxT("%u"), (unsigned)i);

    WriteString(str);
}

void wxTextOutputStreamEx::Write8(wxUint8 i)
{
    wxString str;
    str.Printf(wxT("%u"), (unsigned)i);

    WriteString(str);
}

void wxTextOutputStreamEx::WriteDouble(double d)
{
    wxString str;

    str.Printf(wxT("%f"), d);
    WriteString(str);
}

void wxTextOutputStreamEx::WriteString(const wxString& string)
{
    size_t len = string.length();
    if (len == 0)
        return;

    wxString out;
    out.reserve(len);

    for ( size_t i = 0; i < len; i++ )
    {
        const wxChar c = string[i];
        if ( c == wxT('\n') )
        {
            switch ( m_mode )
            {
                case wxEOL_DOS:
                    out << _T("\r\n");
                    continue;

                case wxEOL_MAC:
                    out << _T('\r');
                    continue;

                default:
                    wxFAIL_MSG( _T("unknown EOL mode in wxTextOutputStreamEx") );
                    // fall through

                case wxEOL_UNIX:
                    // don't treat '\n' specially
                    ;
            }
        }

        out << c;
    }

#if wxUSE_UNICODE
    wxCharBuffer buffer = m_conv->cWC2MB(out, out.length(), &len);
    if (!buffer)
    {
        wxString s(out.Mid(0, 30));
        wxLogError(_("Could not convert %s to the requested conversion. Please check your encoding settings."), s.c_str());
    }
    else
        m_output.Write(buffer, len);
#else

    if ( m_conv == NULL )
        m_output.Write(out.mb_str(), out.Len());
    else
    {
        wxString str2(out.wc_str(wxConvLocal), *m_conv);
        const char* mb = str2.mb_str();
        if (mb)
            m_output.Write(mb, str2.Len());
    }

    // m_output.Write(out.c_str(), out.length() );
#endif
}

wxTextOutputStreamEx& wxTextOutputStreamEx::PutChar(wxChar c)
{
#if wxUSE_UNICODE
    WriteString( wxString(&c, *m_conv, 1) );
#else
    WriteString( wxString(&c, wxConvLocal, 1) );
#endif
    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(const wxChar *string)
{
    WriteString( wxString(string) );
    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(const wxString& string)
{
    WriteString( string );
    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(char c)
{
    WriteString( wxString::FromAscii(c) );

    return *this;
}

#if wxUSE_UNICODE && wxWCHAR_T_IS_REAL_TYPE

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(wchar_t wc)
{
    WriteString( wxString(&wc, *m_conv, 1) );

    return *this;
}

#endif // wxUSE_UNICODE

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(wxInt16 c)
{
    wxString str;
    str.Printf(wxT("%d"), (signed int)c);
    WriteString(str);

    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(wxInt32 c)
{
    wxString str;
    str.Printf(wxT("%ld"), (signed long)c);
    WriteString(str);

    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(wxUint16 c)
{
    wxString str;
    str.Printf(wxT("%u"), (unsigned int)c);
    WriteString(str);

    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(wxUint32 c)
{
    wxString str;
    str.Printf(wxT("%lu"), (unsigned long)c);
    WriteString(str);

    return *this;
}

wxTextOutputStreamEx &wxTextOutputStreamEx::operator<<(double f)
{
    WriteDouble(f);
    return *this;
}

wxTextOutputStreamEx& wxTextOutputStreamEx::operator<<(float f)
{
    WriteDouble((double)f);
    return *this;
}

wxTextOutputStreamEx &endl( wxTextOutputStreamEx &stream )
{
    return stream.PutChar(wxT('\n'));
}

#endif
  // wxUSE_STREAMS
