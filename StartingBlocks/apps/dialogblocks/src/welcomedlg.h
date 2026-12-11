/////////////////////////////////////////////////////////////////////////////
// Name:        welcomedlg.h
// Purpose:     DialogBlocks welcome dialog
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: welcomedlg.h,v 1.5 2007/11/15 06:53:25 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WELCOMEDLG_H_
#define _WB_WELCOMEDLG_H_

#include "wbutils.h"

//----------------------------------------------------------------------------
// stWelcomeDialog
//----------------------------------------------------------------------------

class wbWelcomeDialog: public wxDialog
{
public:
    // constructors and destructors
    wbWelcomeDialog( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE );
    
    bool AddControls(wxWindow* parent);

    void OnOpenFile(wxCommandEvent& event);
    void OnOpenLastFile(wxCommandEvent& event);
    void OnOpenSampleFile(wxCommandEvent& event);
    void OnNewFile(wxCommandEvent& event);
    void OnBrowseHelp(wxCommandEvent& event);
    void OnTips(wxCommandEvent& event);
    void OnClose(wxCommandEvent& event);
    void OnRunSetupWizard(wxCommandEvent& event);

private:
    DECLARE_EVENT_TABLE()
};

// The specialised HTML window
class wbWelcomeHtmlWindow: public wbHtmlWindow
{
public:
    wbWelcomeHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
};

// Welcome dialog
#define wbID_WELCOME_HTML           1800
#define wbID_WELCOME_OPEN           1801
#define wbID_WELCOME_LAST           1802
#define wbID_WELCOME_NEW            1803
#define wbID_WELCOME_SAMPLE         1804
#define wbID_WELCOME_HELP           1805
#define wbID_WELCOME_SHOW_AGAIN     1806
#define wbID_WELCOME_TIPS           1807
#define wbID_WELCOME_SETUP_WIZARD   1808


#endif
    // _WB_WELCOMEDLG_H_
