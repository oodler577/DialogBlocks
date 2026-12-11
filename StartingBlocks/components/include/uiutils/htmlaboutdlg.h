/////////////////////////////////////////////////////////////////////////////
// Name:        aboutdlg.h
// Purpose:     Generic HTML About dialog
// Author:      Julian Smart
// Modified by:
// Created:     2002-10-07
// RCS-ID:      $Id: htmlaboutdlg.h,v 1.2 2007/01/16 01:49:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_HTMLABOUTDLG_H_
#define _WX_HTMLABOUTDLG_H_

/*!
 * wxHtmlAboutDialog shows an HTML file.
 */

class wxHtmlAboutDialog: public wxDialog
{
    DECLARE_CLASS(wxHtmlAboutDialog)
public:
    // constructors and destructors
    wxHtmlAboutDialog() { Init(); }

    wxHtmlAboutDialog( const wxString& htmlText,  const wxString &title,
        wxWindow *parent,
        const wxSize& htmlSize = wxSize(400, 290),
        wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE )
    {
        Init();
        Create(htmlText, title, parent, htmlSize, id, pos, size, style);
    }

    bool Create( const wxString& htmlText,  const wxString &title,
        wxWindow *parent,
        const wxSize& htmlSize = wxSize(400, 290),
        wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE );

    void Init();
   
    bool AddControls(wxWindow* parent);

    // Override for better viewing capability
    virtual bool ViewHTMLFile(const wxString& url);

    wxHtmlWindow* GetHtmlWindow() const;

private:
    wxString    m_htmlText;
    wxSize      m_htmlSize;
    wxHtmlWindow* m_htmlWindow;

    DECLARE_EVENT_TABLE()
};

#endif
    // _WX_HTMLABOUTDLG_H_
