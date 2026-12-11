/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/htmllistboxex.h
// Purpose:     An HTML list box with extra functionality
// Author:      Julian Smart
// Modified by: 
// Created:     2019-10-22
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _HTMLLISTBOXEX_H_
#define _HTMLLISTBOXEX_H_

#include "wx/htmllbox.h"
#include "wx/dynarray.h"

/*!
    @class wxHtmlListBoxEx

    An enhanced HTML list box.
 */

class wxHtmlListBoxEx: public wxHtmlListBox
{
    DECLARE_CLASS(wxHtmlListBoxEx)
    DECLARE_EVENT_TABLE()

public:
    wxHtmlListBoxEx() { Init(); }

    wxHtmlListBoxEx(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxHtmlListBoxEx();

    void Init();

    virtual wxColour GetSelectedTextBgColour(const wxColour& bg) const;
    virtual wxColour GetSelectedTextColour(const wxColour& fg) const;
    virtual void OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const;

#if wxCHECK_VERSION(3,0,0)
    bool ScrollToLine(size_t idx) { return ScrollToRow(idx); }
#endif

    void OnLeftDown(wxMouseEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnLeftDoubleClick(wxMouseEvent& event);
    void OnChar(wxKeyEvent& event);
    
    static int GetFontSizeIncrement() { return sm_fontSizeIncrement; }
    static void SetFontSizeIncrement(int inc) { sm_fontSizeIncrement = inc; }

    /// Get the size attributes for a font tag, adding addSize in case there's
    /// an existing size to use.
    static wxString GetFontSizeSpec(int addSize = 0);

protected:

    bool                            m_doubleClickDetected;
    static int                      sm_fontSizeIncrement;
};

#endif
    // _HTMLLISTBOXEX_H_
