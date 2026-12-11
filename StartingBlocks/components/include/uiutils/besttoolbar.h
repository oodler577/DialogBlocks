/////////////////////////////////////////////////////////////////////////////
// Name:        besttoolbar.h
// Purpose:     A class derived from wxToolBar or wxAuiToolBar depending on
//              which is better for a given platform.
// Author:      Julian Smart
// Modified by:
// Created:     2014-09-11
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BESTTOOLBAR_H_
#define _BESTTOOLBAR_H_

#if wxCHECK_VERSION(2,9,0) && defined(__WXMAC__)
#define BESTTOOLBAR_ISAUI 1
#else
#define BESTTOOLBAR_ISAUI 0
#endif

#define BESTTOOLBARDEFAULTSTYLE_AUI 0
#define BESTTOOLBARDEFAULTSTYLE_NORMAL wxTB_FLAT|wxTB_HORIZONTAL|wxTB_NODIVIDER|wxTB_NOALIGN

#if BESTTOOLBAR_ISAUI
#include "wx/aui/auibar.h"
#define BESTTOOLBARCLASS wxAuiToolBar
#define BESTTOOLBARDEFAULTSTYLE BESTTOOLBARDEFAULTSTYLE_AUI
#else
#include "wx/toolbar.h"
#define BESTTOOLBARCLASS wxToolBar
#define BESTTOOLBARDEFAULTSTYLE BESTTOOLBARDEFAULTSTYLE_NORMAL
#endif

/**
    @class wxBestToolBar
 */

class wxBestToolBar: public BESTTOOLBARCLASS
{
    DECLARE_CLASS(wxBestToolBar)
public:

#if !BESTTOOLBAR_ISAUI
    wxBestToolBar()
    {
        Init();
    }
#endif

    wxBestToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long style = BESTTOOLBARDEFAULTSTYLE);

    virtual ~wxBestToolBar();

    bool Create(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long style = BESTTOOLBARDEFAULTSTYLE);

    void Init() {}

    void AddTool(int tool_id,
                 const wxString& label,
                 const wxBitmap& bitmap,
                 const wxBitmap& disabled_bitmap,
                 wxItemKind kind,
                 const wxString& short_help_string,
                 const wxString& long_help_string = wxEmptyString);

    void AddTool(int toolId, const wxString& label, const wxBitmap& bitmap1, const wxString& shortHelpString = wxEmptyString,
        wxItemKind kind = wxITEM_NORMAL);

    virtual wxSize DoGetBestSize() const;

#if 0
    void AddSeparator();
    void ClearTools();
    bool DeleteTool(long id);
    void EnableTool(int toolId, const bool enable);
    int GetToolsCount() const;
    bool GetToolEnabled(int toolId) const;
#endif
};

#endif
    // _BESTTOOLBAR_H_
