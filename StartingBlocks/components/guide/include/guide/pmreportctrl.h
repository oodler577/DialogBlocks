/////////////////////////////////////////////////////////////////////////////
// Name:        pmreportctrl.h
// Purpose:     UI framework report list control class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmreportctrl.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMREPORTCTRL_H_
#define _PM_PMREPORTCTRL_H_

#include "wx/listctrl.h"
#include "wx/imaglist.h"

/*!
 * This is the search report control.
 */

class pmSearchReportCtrl: public wxListCtrl
{

DECLARE_CLASS(pmSearchReportCtrl)
public:

    pmSearchReportCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
       long style = 0);

    ~pmSearchReportCtrl();

    void OnSelChanged(wxListEvent& event);
    void OnColClick(wxListEvent& event);

    void SetSelection(long sel);

    // After a sort has occurred, the pmDocument::m_listItems will have the wrong value.
    void ResetDocuments();
protected:

DECLARE_EVENT_TABLE()
};

#endif
  // _PM_PMREPORTCTRL_H_

