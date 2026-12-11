/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/helpwindowenh.h
// Purpose:     wxHtmlHelpWindowEnh
// Notes:       Help window with better scaling.
// Author:      Julian Smart, Harm van der Heijden, Vaclav Slavik
// Copyright:   (c) Julian Smart, Harm van der Heijden and Vaclav Slavik
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_HELPWINDOWENH_H_
#define _WX_HELPWINDOWENH_H_

#include "wx/defs.h"

#if wxUSE_WXHTML_HELP

#include "wx/html/helpwnd.h"
#include "wx/html/helpctrl.h"
#include "wx/html/helpdlg.h"

/*!
 * A class for preprocessing HTML just before it's displayed.
 */

class wxHtmlWindowPreprocessor
{
public:
    wxHtmlWindowPreprocessor() {}
    virtual ~wxHtmlWindowPreprocessor() {}

    virtual wxString OnSetPage(const wxString& page) = 0;
};

/*!
 * A class for preprocessing HTML that sets the correct text colours if it finds a "body" tag (lower case)
 */

class wxHtmlWindowColoursPreprocessor: public wxHtmlWindowPreprocessor
{
public:
    wxHtmlWindowColoursPreprocessor() {}

    virtual wxString OnSetPage(const wxString& page);
    
    wxString m_bodyTagReplacement;
};


/*!
 * Help window
 */

class WXDLLIMPEXP_HTML wxHtmlHelpWindowEnh: public wxHtmlHelpWindow
{
    DECLARE_DYNAMIC_CLASS(wxHtmlHelpWindowEnh);

public:
    wxHtmlHelpWindowEnh(wxHtmlHelpData* data = NULL): wxHtmlHelpWindow(data) { }
    wxHtmlHelpWindowEnh(wxWindow* parent, wxWindowID wxWindowID,
                    const wxPoint& pos = wxDefaultPosition,
                    const wxSize& size = wxDefaultSize,
                    int style = wxTAB_TRAVERSAL|wxNO_BORDER,
                    int helpStyle = wxHF_DEFAULT_STYLE,
                    wxHtmlHelpData* data = NULL);
    bool Create(wxWindow* parent, wxWindowID id,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                int style = wxTAB_TRAVERSAL|wxNO_BORDER,
                int helpStyle = wxHF_DEFAULT_STYLE);

    wxTreeCtrl* GetContentsTreeCtrl() { return m_ContentsBox; }

    void SetConfig(wxConfigBase* config) { m_Config = config; }
    wxConfigBase* GetConfig() const { return m_Config; }

    static wxHtmlWindowPreprocessor* GetHtmlWindowPreprocessor() { return sm_htmlWindowPreprocessor; }
    static void SetHtmlWindowPreprocessor(wxHtmlWindowPreprocessor* pre);

protected:

    static wxHtmlWindowPreprocessor* sm_htmlWindowPreprocessor;

    DECLARE_NO_COPY_CLASS(wxHtmlHelpWindowEnh);
};

/*!
 * Help controller
 */

class wxHtmlHelpControllerEnh: public wxHtmlHelpController
{
public:
    wxHtmlHelpControllerEnh(int style = wxHF_DEFAULT_STYLE, wxWindow* parentWindow = NULL):
      wxHtmlHelpController(style, parentWindow)
    {
        m_requestExpandContents = false;
    }

    // Expand the contents of the first book
    bool ExpandContents();

    // Request contents expansion
    void RequestExpandContents(bool expand = true) { m_requestExpandContents = expand; }

    wxConfigBase* GetConfig() const { return m_Config; }

protected:
    virtual wxWindow* CreateHelpWindow();
    virtual wxHtmlHelpFrame* CreateHelpFrame(wxHtmlHelpData *data);
    virtual wxHtmlHelpDialog* CreateHelpDialog(wxHtmlHelpData *data);

    bool    m_requestExpandContents;
};

/*!
 * Help dialog controller
 */

class WXDLLIMPEXP_HTML wxHtmlHelpDialogEnh: public wxHtmlHelpDialog
{
    DECLARE_DYNAMIC_CLASS(wxHtmlHelpDialogEnh);
    DECLARE_EVENT_TABLE();

public:
    wxHtmlHelpDialogEnh(wxHtmlHelpData* data = NULL) { Init(data); m_config = NULL; }
    wxHtmlHelpDialogEnh(wxHtmlHelpControllerEnh* controller, wxWindow* parent, wxWindowID wxWindowID,
                    const wxString& title = wxEmptyString,
                    int style = wxHF_DEFAULT_STYLE, wxHtmlHelpData* data = NULL);

    bool Create(wxHtmlHelpControllerEnh* controller, wxWindow* parent, wxWindowID id, const wxString& title = wxEmptyString,
                int style = wxHF_DEFAULT_STYLE);

    void OnCloseWindow(wxCloseEvent& evt);

    void SetConfig(wxConfigBase* config) { m_config = config; }
    wxConfigBase* GetConfig() const { return m_config; }

    DECLARE_NO_COPY_CLASS(wxHtmlHelpDialogEnh);

    wxConfigBase* m_config;
};


#endif // _WX_HELPWINDOWENH_H_

#endif
    // wxUSE_WXHTML_HELP
