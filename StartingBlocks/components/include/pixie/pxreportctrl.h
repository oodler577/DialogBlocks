/////////////////////////////////////////////////////////////////////////////
// Name:        pxreportctrl.h
// Purpose:     UI framework report list control class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxreportctrl.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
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

class pxSearchReportCtrl: public wxListCtrl
{

DECLARE_CLASS(pxSearchReportCtrl)
public:

    pxSearchReportCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
       long style = 0);

    ~pxSearchReportCtrl();

    void OnSelChanged(wxListEvent& event);
    void OnColClick(wxListEvent& event);

    void SetSelection(long sel);

    // After a sort has occurred, the pxDocument::m_listItems will have the wrong value.
    void ResetDocuments();

    wxNamedImageList& GetNamedImageList() { return m_namedImageList; }
protected:
    wxNamedImageList m_namedImageList;

DECLARE_EVENT_TABLE()
};

#endif
  // _PM_PMREPORTCTRL_H_

