/////////////////////////////////////////////////////////////////////////////
// Name:        fixedsearchctrl.cpp
// Purpose:     A class overcoming some bugs in the wxWidgets 2.8 search control.
// Author:      
// Modified by: 
// Created:     05/04/2013 11:58:58
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "uiutils/fixedsearchctrl.h"

wxFixedSearchCtrl::wxFixedSearchCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
        const wxPoint& pos, const wxSize& size,
        long style, const wxValidator& validator,
        const wxString& name):
    wxSearchCtrl(parent, id, value, pos, size, style, validator, name)
{
    m_fixedBestHeight = -1;
    wxTextCtrl* textCtrl = FindTextCtrl();
    if (textCtrl)
        textCtrl->Connect(textCtrl->GetId(), wxEVT_KEY_DOWN, wxKeyEventHandler(wxFixedSearchCtrl::OnKeyDown), NULL, this);
}

wxFixedSearchCtrl::~wxFixedSearchCtrl()
{
    wxTextCtrl* textCtrl = FindTextCtrl();
    if (textCtrl)
        textCtrl->Disconnect(textCtrl->GetId(), wxEVT_KEY_DOWN, wxKeyEventHandler(wxFixedSearchCtrl::OnKeyDown), NULL, this);
}

wxTextCtrl* wxFixedSearchCtrl::FindTextCtrl() const
{
    wxWindowList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = node->GetData();
        wxTextCtrl* ctrl = wxDynamicCast(child, wxTextCtrl);
        if (ctrl)
            return ctrl;
        node = node->GetNext();
    }
    return NULL;
}

void wxFixedSearchCtrl::OnKeyDown(wxKeyEvent& event)
{
    int keycode = event.GetKeyCode();

    if (keycode == WXK_TAB)
    {
        wxNavigationKeyEvent evt;

        evt.SetFlags(wxNavigationKeyEvent::FromTab|
                     (!event.ShiftDown() ? wxNavigationKeyEvent::IsForward
                                         : wxNavigationKeyEvent::IsBackward));
        evt.SetEventObject(this);
        evt.SetCurrentFocus(this);
        GetParent()->GetEventHandler()->ProcessEvent(evt);
        return;
    }
    event.Skip();
}

wxSize wxFixedSearchCtrl::DoGetBestSize() const
{
    wxSize bestSize = wxSearchCtrl::DoGetBestSize();
    if (m_fixedBestHeight != -1)
        return wxSize(bestSize.x, m_fixedBestHeight);
    else
        return bestSize;
}

// On Mac, best height seems to jump between values causing layout problems, so fix it.
void wxFixedSearchCtrl::SetFixedBestHeight(int bestHeight)
{
    m_fixedBestHeight = bestHeight;
    InvalidateBestSize();
}
