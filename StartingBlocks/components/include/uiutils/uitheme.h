/////////////////////////////////////////////////////////////////////////////
// Name:        uitheme.h
// Purpose:     wxUITheme class for tweaking the UI appearance
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _UITHEME_H_
#define _UITHEME_H_

#include "wx/settings.h"
#include "wx/dynarray.h"

class WXDLLIMPEXP_AUI wxAuiDockArt;
class WXDLLIMPEXP_AUI wxAuiTabArt;


WX_DECLARE_EXPORTED_OBJARRAY(wxColour, wxColourArray);

/**
 @class wxUITheme
 **/

enum wxSystemColourEx {
    wxSYS_COLOUR_EX_START = wxSYS_COLOUR_MAX+1,
    wxSYS_COLOUR_AUI_TAB,
    wxSYS_COLOUR_AUI_BASE_COLOUR
};

class wxUITheme
{
public:
    wxUITheme(const wxUITheme& theme) { Init(); Copy(theme); }
    wxUITheme() { Init(); }
    virtual ~wxUITheme() {}

    void Init();

    void Copy(const wxUITheme& theme);
    void operator=(const wxUITheme& theme) { Copy(theme); }

    wxColour GetColour(wxSystemColour idx) const { return GetColour((int) idx); }
    wxColour GetColour(wxSystemColourEx idx) const { return GetColour((int) idx); }
    wxColour GetColour(int idx) const;

    void SetColour(wxSystemColour idx, const wxColour& colour) { SetColour((int) idx, colour); }
    void SetColour(wxSystemColourEx idx, const wxColour& colour) { SetColour((int) idx, colour); }
    void SetColour(int idx, const wxColour& colour);

    int FindColour(int idx) const { return m_ids.Index(idx); }

    bool IsEnabled() const { return m_enabled; }
    void Enable(bool enable) { m_enabled = enable; }

    /// Sets the panel packground if wxSYS_COLOUR_3DFACE has been set.
    bool SetPanelBackground(wxWindow* win);

    /// Returns dockart with the appropriate colours set, if wxSYS_COLOUR_AUI_BASE_COLOUR was set
    virtual wxAuiDockArt* GetAuiDockArt() const;

    /// Returns AUI tab art with appropriate colours set, if wxSYS_COLOUR_AUI_BASE_COLOUR was set
    wxAuiTabArt* GetAuiTabArt() const;

    /// Returns true if the Windows theme engine is active, false otherwise.
    bool IsThemeEngineActive() const;


    wxArrayInt      m_ids;
    wxColourArray   m_colours;
    bool            m_enabled;
};

// AUI art identifiers
#define wxART_AUI_CLOSE_INACTIVE            wxT("wxART_AUI_CLOSE_INACTIVE")
#define wxART_AUI_RESTORE_INACTIVE          wxT("wxART_AUI_RESTORE_INACTIVE")
#define wxART_AUI_MAXIMISE_INACTIVE         wxT("wxART_AUI_MAXIMISE_INACTIVE")
#define wxART_AUI_PIN_INACTIVE              wxT("wxART_AUI_PIN_INACTIVE")

#define wxART_TAB_AUI_CLOSE_ACTIVE          wxT("wxART_TAB_AUI_CLOSE_ACTIVE")
#define wxART_TAB_AUI_LEFTARROW_ACTIVE      wxT("wxART_TAB_AUI_LEFTARROW_ACTIVE")
#define wxART_TAB_AUI_RIGHTARROW_ACTIVE     wxT("wxART_TAB_AUI_RIGHTARROW_ACTIVE")
#define wxART_TAB_AUI_WINDOWLIST_ACTIVE     wxT("wxART_TAB_AUI_WINDOWLIST_ACTIVE")

#endif
 // _UITHEME_H_

