/////////////////////////////////////////////////////////////////////////////
// Name:        fixedsearchctrl.h
// Purpose:     A class overcoming some bugs in the wxWidgets 2.8 search control.
// Author:      
// Modified by: 
// Created:     05/04/2013 11:58:58
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _FIXEDSEARCHCTRL_H_
#define _FIXEDSEARCHCTRL_H_


/*!
 * Includes
 */

#include "wx/srchctrl.h"

/*!
    @class wxFixedSearchCtrl
    Works around a problem in tab traversal for wxWidgets 2.8
 */

class wxFixedSearchCtrl: public wxSearchCtrl
{
public:
    wxFixedSearchCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = 0, const wxValidator& validator = wxDefaultValidator,
        const wxString& name = wxSearchCtrlNameStr);

    ~wxFixedSearchCtrl();

    wxTextCtrl* FindTextCtrl() const;

    void OnKeyDown(wxKeyEvent& event);

    virtual wxSize DoGetBestSize() const;
    
    // On Mac, best height seems to jump between values causing layout problems, so fix it.
    void SetFixedBestHeight(int bestHeight);
    int GetFixedBestHeight() const { return m_fixedBestHeight; }
    
    int m_fixedBestHeight;
};
#endif
    // _FIXEDSEARCHCTRL_H_
