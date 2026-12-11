///////////////////////////////////////////////////////////////////////////////
// Name:        debugreport.h
// Purpose:     Anthemion preview report
// Author:      Julian Smart
// Modified by:
// Created:     
// RCS-ID:      $Id: debugreport.h,v 1.1 2007/11/26 12:36:34 anthemion Exp $
// Copyright:   
// License:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _DEBUGREPORT_H_
#define _DEBUGREPORT_H_

#include "wx/debugrpt.h"

#if wxUSE_DEBUGREPORT

class AnthemionDebugReportPreview : public wxDebugReportPreview
{
public:
    AnthemionDebugReportPreview() { }

    virtual bool Show(wxDebugReport& dbgrpt) const;
};

#endif

#endif
 // _DEBUGREPORT_H_
