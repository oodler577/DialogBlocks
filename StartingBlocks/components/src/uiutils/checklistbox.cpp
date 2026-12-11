/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/checklistbox.cpp
// Purpose:     A fixed version of wxCheckListBox: text colour set correctly
//              on Windows.
// Author:      Julian Smart
// Modified by: 
// Created:     2020-04-27
// Copyright:   (c) Anthemion Software Ltd.
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/checklistbox.h"

IMPLEMENT_CLASS(wxCheckListBoxEx, wxCheckListBox)

wxCheckListBoxEx::wxCheckListBoxEx(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style):
    wxCheckListBox(parent, id, pos, size, choices, style)
{
#ifdef __WXMSW__
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif
}

bool wxCheckListBoxEx::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style)
{
    wxCheckListBox::Create(parent, id, pos, size, choices, style);

#ifdef __WXMSW__
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif

    return true;
}

#ifdef __WXMSW__
wxOwnerDrawn *wxCheckListBoxEx::CreateLboxItem(size_t n)
{
    wxOwnerDrawn* od = wxCheckListBox::CreateLboxItem(n);
    od->SetTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    od->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    return od;
}
#endif
