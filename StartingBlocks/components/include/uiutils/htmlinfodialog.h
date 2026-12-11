/////////////////////////////////////////////////////////////////////////////
// Name:        htmlinfodialog.h
// Purpose:     A generic HTML information dialog
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-26
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLINFODIALOG_H_
#define _HTMLINFODIALOG_H_

//----------------------------------------------------------------------------
// wxHtmlInfoDialog
//----------------------------------------------------------------------------

class wxHtmlWindow;

class wxHtmlInfoDialog: public wxDialog
{
public:
    // constructors and destructors
    wxHtmlInfoDialog() { Init(); }
    wxHtmlInfoDialog( wxWindow *parent, wxWindowID id = -1, const wxString &title = _("Properties"),
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxSize(500, 400),
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

    bool Create( wxWindow *parent, wxWindowID id = -1, const wxString &title = _("Properties"),
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxSize(500, 400),
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

    /// Initialisation
    void Init();
    
    /// Adds the controls
    virtual bool AddControls(wxWindow* parent);

    /// Fit the HTML content
    virtual bool FitToHtml(int controlWidth = 450, int maxHeight = 500);

    /// Set the HTML text
    virtual void SetPage(const wxString& html);

    /// Gets the HTML control
    wxHtmlWindow* GetHtmlCtrl() const { return m_htmlCtrl; }

    /// Creates the HTML control
    virtual wxHtmlWindow* CreateHtmlCtrl(wxWindow* parent, int borderStyle = wxBORDER_DEFAULT);

    /// Determine whether we should have a "Show next time" control
    bool GetShowNextTimeEnabled() const { return m_enableShowNextTime; }
    void EnableShowNextTime(bool enable) { m_enableShowNextTime = enable; }

    /// Set the initla value of "Show next time", or return the current value.
    bool GetShowNextTime() const { return m_showNextTimeValue; }
    void SetShowNextTime(bool b) { m_showNextTimeValue = b; }

    void OnClickClose(wxCommandEvent& event);

protected:

    wxHtmlWindow*   m_htmlCtrl;
    bool            m_enableShowNextTime;
    bool            m_showNextTimeValue;

    DECLARE_EVENT_TABLE()
};

#endif
    // _HTMLINFODIALOG_H_
