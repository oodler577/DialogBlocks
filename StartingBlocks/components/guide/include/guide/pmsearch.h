/////////////////////////////////////////////////////////////////////////////
// Name:        pmsearch.h
// Purpose:     UI framework search window/functionality
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmsearch.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSEARCH_H_
#define _PM_PMSEARCH_H_

class pmDocument;
class pmView;

/*!
 * pmSearchTextCtrl: a kind of wxTextCtrl
 */

class pmSearchTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(pmSearchTextCtrl)
public:
    pmSearchTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_PROCESS_ENTER);
/*
    // For when the focus leaves the edit control: hide the edit control.
    void OnKillFocus(wxFocusEvent& event);
*/
    // For when Return is pressed in the edit control
    void OnEnterKey(wxCommandEvent& event);
protected:

DECLARE_EVENT_TABLE()
};


/*!
 * Acts as a container for the seach edit control, and other search controls.
 */

class pmSearchContainerWindow: public wxWindow
{
    DECLARE_CLASS(pmSearchContainerWindow)
public:
    pmSearchContainerWindow(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    ~pmSearchContainerWindow();

    //// Event handling

    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);

    void OnSearchEnter(wxCommandEvent& event);
    void OnSearchGo(wxCommandEvent& event);
    void OnSearchFirst(wxCommandEvent& event);
    void OnSearchLast(wxCommandEvent& event);
    void OnSearchPrevious(wxCommandEvent& event);
    void OnSearchNext(wxCommandEvent& event);
    void OnSearchOptions(wxCommandEvent& event);

    void OnUpdateSearchFirst(wxUpdateUIEvent& event);
    void OnUpdateSearchLast(wxUpdateUIEvent& event);
    void OnUpdateSearchPrevious(wxUpdateUIEvent& event);
    void OnUpdateSearchNext(wxUpdateUIEvent& event);

    inline pmSearchTextCtrl* GetEditCtrl() { return m_editCtrl; }

DECLARE_EVENT_TABLE()

private:
    pmSearchTextCtrl*   m_editCtrl;
    wxButton*       m_goButton;
    wxButton*       m_firstButton;
    wxButton*       m_lastButton;
    wxButton*       m_previousButton;
    wxButton*       m_nextButton;
    wxButton*       m_optionsButton;
};

#endif
  // _PM_PMSEARCH_H_

