/////////////////////////////////////////////////////////////////////////////
// Name:        txtstrmex.h
// Purpose:     Enhanced version of wxTextOutputStream that does encoding
//              conversion in non-Unicode builds
// Author:      Julian Smart
// Modified by:
// Created:     2008-04-10
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TXTSTRMEX_
#define _WX_TXTSTRMEX_

#include "wx/txtstrm.h"

class WXDLLIMPEXP_BASE wxTextOutputStreamEx
{
public:
    wxTextOutputStreamEx(wxOutputStream& s,
                       wxEOL mode = wxEOL_NATIVE,
                       const wxMBConv& conv = wxConvAuto());
    virtual ~wxTextOutputStreamEx();

    void SetMode( wxEOL mode = wxEOL_NATIVE );
    wxEOL GetMode() { return m_mode; }

    void Write32(wxUint32 i);
    void Write16(wxUint16 i);
    void Write8(wxUint8 i);
    virtual void WriteDouble(double d);
    virtual void WriteString(const wxString& string);

    wxTextOutputStreamEx& PutChar(wxChar c);

    wxTextOutputStreamEx& operator<<(const wxChar *string);
    wxTextOutputStreamEx& operator<<(const wxString& string);
    wxTextOutputStreamEx& operator<<(char c);
#if wxUSE_UNICODE && wxWCHAR_T_IS_REAL_TYPE
    wxTextOutputStreamEx& operator<<(wchar_t wc);
#endif // wxUSE_UNICODE
    wxTextOutputStreamEx& operator<<(wxInt16 c);
    wxTextOutputStreamEx& operator<<(wxInt32 c);
    wxTextOutputStreamEx& operator<<(wxUint16 c);
    wxTextOutputStreamEx& operator<<(wxUint32 c);
    wxTextOutputStreamEx& operator<<(double f);
    wxTextOutputStreamEx& operator<<(float f);

    // wxTextOutputStream& operator<<( __wxTextOutputManip func) { return func(*this); }

protected:
    wxOutputStream &m_output;
    wxEOL           m_mode;

    wxMBConv *m_conv;

    DECLARE_NO_COPY_CLASS(wxTextOutputStreamEx)
};

#endif
	// _WX_TXTSTRMEX_
