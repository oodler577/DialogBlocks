/////////////////////////////////////////////////////////////////////////////
// Name:        htmlhelpprovider.cpp
// Purpose:     HTML help provider
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-19
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLHELPPROVIDER_H_
#define _HTMLHELPPROVIDER_H_

#include "wx/cshelp.h"
#include "wx/html/htmlwin.h"

/*!
 * A help provider implementation that shows HTML help if appropriate.
 */

class wxHtmlHelpProvider: public wxSimpleHelpProvider
{
public:
    wxHtmlHelpProvider();
    ~wxHtmlHelpProvider();

    // implement wxHelpProvider methods
    virtual wxString GetHelp(const wxWindowBase *window);

    // override ShowHelp() and not ShowHelpAtPoint() as explained above
    virtual bool ShowHelp(wxWindowBase *window);

    // override this to determine whether the app is currently showing tooltips,
    // so we can disable and (if necessary) enable them again.
    virtual bool GetToolTipsEnabled() = 0;

    // override to process link clicks
    virtual bool OnLinkClicked(wxWindow* tip, const wxHtmlLinkInfo& info) = 0;

    // Set help window
    static void SetHelpWindow(wxWindow* helpWindow) { sm_helpWindow = helpWindow; }

    /// Clean up dialog
    static void CleanUp();

    static wxWindow* sm_helpWindow;
    static wxWindow* sm_invokedFrom;
};

#endif
    // _HTMLHELPPROVIDER_H_
