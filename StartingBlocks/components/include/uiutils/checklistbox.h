/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/checklistbox.h
// Purpose:     A fixed version of wxCheckListBox: text colour set correctly
//              on Windows.
// Author:      Julian Smart
// Modified by: 
// Created:     2020-04-27
// Copyright:   (c) Anthemion Software Ltd.
/////////////////////////////////////////////////////////////////////////////

#ifndef _UIUTILS_CHECKLISTBOX_H_
#define _UIUTILS_CHECKLISTBOX_H_

#include "wx/checklst.h"

/*
    @class wxCheckListBoxEx
 */

class wxCheckListBoxEx: public wxCheckListBox
{
    DECLARE_CLASS(wxCheckListBoxEx)

public:
    wxCheckListBoxEx() { Init(); }
    wxCheckListBoxEx(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0);

    void Init();

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0);

#ifdef __WXMSW__
    virtual wxOwnerDrawn *CreateLboxItem(size_t n);
#endif
};

#endif
    // _UIUTILS_CHECKLISTBOX_H_
