/////////////////////////////////////////////////////////////////////////////
// Name:        regdialog.h
// Purpose:     Registration dialog class
// Author:      Julian Smart
// Modified by:
// Created:     2002-10-09
// RCS-ID:      $Id: regdialog.h,v 1.2 2007/01/16 01:48:14 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_REGDIALOG_H_
#define _WB_REGDIALOG_H_

/*!
 * wbRegistrationDialog
 */

class wbRegistrationDialog: public wxDialog
{
DECLARE_CLASS(wbRegistrationDialog)
public:
    wbRegistrationDialog(wxWindow* parent, const wxString& caption);

    void CreateControls();

    void OnOK(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnHelp(wxCommandEvent& event);
    void OnWebSite(wxCommandEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

// Registration dialog
#define wbID_REG_DIALOG                     1590
#define wbID_REG_USERNAME                   1592
#define wbID_REG_KEY                        1593
#define wbID_REG_WEBSITE                    1589


#endif
    // _WB_REGDIALOG_H_
