/////////////////////////////////////////////////////////////////////////////
// Name:        wxrc.h
// Purpose:     Interface for wxrc
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-07
// RCS-ID:      $Id: wxrc.h,v 1.1 2006/02/09 09:15:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WXRC_H_
#define _WB_WXRC_H_

class XmlResApp;

class wbWXRC
{
public:
    wbWXRC();
    ~wbWXRC();

    // Compile an XRC file to a C++ file
    bool CompileXRCToCPP(const wxArrayString& xrcFiles, const wxString& cppFile, const wxString& handlerName, const wxString& inputPath,
        const wxArrayString& extraResourceFiles);

    XmlResApp*  m_app;
};

#endif
    // _WB_WXRC_H_
