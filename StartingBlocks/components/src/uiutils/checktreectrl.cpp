/////////////////////////////////////////////////////////////////////////////
// Name:        checktreectrl.cpp
// Purpose:     Checkable tree control
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-04
// RCS-ID:      $Id: checktreectrl.cpp,v 1.5 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/imaglist.h"

// Include XPM icons

#include "uiutils/bitmaps/checked_win_plain.xpm"
#include "uiutils/bitmaps/checked_dis_win_plain.xpm"
#include "uiutils/bitmaps/unchecked_win_plain.xpm"
#include "uiutils/bitmaps/unchecked_dis_win_plain.xpm"

#include "uiutils/checktreectrl.h"
#include "uiutils/uiutils.h"

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#endif

// Get a reasonable themed border style
static wxBorder GetSuitableThemedBorderStyle()
{
#if defined(__WXMSW__)
#if wxUSE_UXTHEME
    // If on Windows XP/Vista, use more appropriate colours.
#if wxCHECK_VERSION(3,0,0)
    if (wxUxThemeIsActive())
#else
    if (wxUxThemeEngine::GetIfActive())
#endif
    {
#if wxCHECK_VERSION(2,8,4)
        return wxBORDER_THEME;
#else
        return wxBORDER_SIMPLE;
#endif
    }
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
}

/*
 * wxCheckTreeCtrl
 */

IMPLEMENT_CLASS(wxCheckTreeCtrl, wxTreeCtrl)

BEGIN_EVENT_TABLE(wxCheckTreeCtrl, wxTreeCtrl)
    EVT_MOUSE_EVENTS(wxCheckTreeCtrl::OnMouseEvent)
    EVT_CHAR(wxCheckTreeCtrl::OnKeyDown)
END_EVENT_TABLE()

DEFINE_EVENT_TYPE(wxEVT_COMMAND_CHECKTREECTRL_TOGGLED)
IMPLEMENT_DYNAMIC_CLASS(wxCheckTreeEvent, wxNotifyEvent)

wxCheckTreeCtrl::wxCheckTreeCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pt,
                                   const wxSize& sz, long style)
{
    wxBorder borderStyle = (wxBorder) (style & wxBORDER_MASK);
    if (borderStyle == wxBORDER_DEFAULT)
        style |= GetSuitableThemedBorderStyle();

    wxTreeCtrl::Create(parent, id, pt, sz, style);

    LoadIcons();
}

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)

/// Load the icons
bool wxCheckTreeCtrl::LoadIcons()
{
    wxSize sz;
    if (HiDPI::GetHQArtwork())
        sz = HiDPI::FindNearestStandardSize(HiDPI::Scale(wxSize(16,16), this));
    else
        sz = wxSize(16,16);

    m_namedImageList.CreateImageList(sz);

    SetImageList(m_namedImageList.GetImageList());

#if defined(__WXOSX__) && wxCHECK_VERSION(3,2,9)
    GetImageList()->SetApplicationManaged(true);
#endif

    if (HiDPI::GetHQArtwork())
    {
        m_namedImageList.AddBitmap(wxT("checked"), ART_BITMAP(wxART_CHECKBOX_CHECKED));
        m_namedImageList.AddBitmap(wxT("checked_disabled"), ART_BITMAP(wxART_CHECKBOX_CHECKED_DISABLED));
        m_namedImageList.AddBitmap(wxT("unchecked"), ART_BITMAP(wxART_CHECKBOX_UNCHECKED));
        m_namedImageList.AddBitmap(wxT("unchecked_disabled"), ART_BITMAP(wxART_CHECKBOX_UNCHECKED_DISABLED));
    }
    else
    {
        m_namedImageList.AddBitmap(wxT("checked"), wxBitmap(checked_win_plain_xpm));
        m_namedImageList.AddBitmap(wxT("checked_disabled"), wxBitmap(checked_dis_win_plain_xpm));
        m_namedImageList.AddBitmap(wxT("unchecked"), wxBitmap(unchecked_win_plain_xpm));
        m_namedImageList.AddBitmap(wxT("unchecked_disabled"), wxBitmap(unchecked_dis_win_plain_xpm));
    }
    
    return true;
}

wxCheckTreeCtrl::~wxCheckTreeCtrl()
{
    SetImageList(NULL);
}

/// Set the appropriate icon
bool wxCheckTreeCtrl::SetIcon(const wxTreeItemId& item)
{
    wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);
    if (data)
    {
        wxString imageName;
        int imageIndex = 0;
        if (data->GetChecked())
        {
            if (data->GetEnabled())
                imageName = wxT("checked");
            else
                imageName = wxT("checked_disabled");
        }
        else
        {
            if (data->GetEnabled())
                imageName = wxT("unchecked");
            else
                imageName = wxT("unchecked_disabled");
        }
        imageIndex = m_namedImageList.FindIconIndex(imageName);

        SetItemImage(item, imageIndex);

        return true;
    }
    else
        return false;
}


void wxCheckTreeCtrl::OnMouseEvent(wxMouseEvent& event)
{
    int flags = 0;
    wxTreeItemId item = HitTest(wxPoint(event.GetX(), event.GetY()), flags);
    
    if (event.LeftDown())
    {
        if (flags & wxTREE_HITTEST_ONITEMICON)
        {
            wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);

            if (data && data->GetEnabled())
            {
                data->SetChecked(!data->GetChecked());
                SetIcon(item);

                wxCheckTreeEvent commandEvent(wxEVT_COMMAND_CHECKTREECTRL_TOGGLED, GetId());
                commandEvent.SetEventObject(this);
                commandEvent.SetTreeItemId(item);
                commandEvent.SetChecked(data->GetChecked());
                commandEvent.SetData(data);
                GetEventHandler()->ProcessEvent(commandEvent);
            }
        }
    }

    event.Skip();
}

void wxCheckTreeCtrl::OnKeyDown(wxKeyEvent& event)
{
    wxTreeItemId item = GetSelection();
    if (event.GetKeyCode() == WXK_SPACE)
    {
        if (item.IsOk())
        {
            wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);

            if (data && data->GetEnabled())
            {
                data->SetChecked(!data->GetChecked());
                SetIcon(item);

                wxCheckTreeEvent commandEvent(wxEVT_COMMAND_CHECKTREECTRL_TOGGLED, GetId());
                commandEvent.SetEventObject(this);
                commandEvent.SetTreeItemId(item);
                commandEvent.SetChecked(data->GetChecked());
                commandEvent.SetData(data);
                GetEventHandler()->ProcessEvent(commandEvent);
            }
        }
    }
    else
    {
        event.Skip();
    }
}

/// Check/uncheck the item
bool wxCheckTreeCtrl::CheckItem(const wxTreeItemId& item, bool check)
{
    wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);
    
    if (data)
    {
        data->SetChecked(check);
        SetIcon(item);
    }
    return true;
}

/// Enable/disable the item
bool wxCheckTreeCtrl::EnableItem(const wxTreeItemId& item, bool enable)
{
    wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);
    
    if (data)
    {
        data->SetEnabled(enable);
        SetIcon(item);
    }
    return true;
}

/// Add a checked root
wxTreeItemId wxCheckTreeCtrl::AddCheckedRoot(const wxString& label, bool checked, wxCheckTreeItemData* data)
{
    if (!data)
        data = new wxCheckTreeItemData;
    data->SetChecked(checked);
    data->SetTranslatedLabel(label);
    data->SetUntranslatedLabel(label);
    wxTreeItemId id = AddRoot(label, -1, -1, data);
    SetIcon(id);
    return id;
}

/// Add a checked root with separate translated and untranslated labels
wxTreeItemId wxCheckTreeCtrl::AddCheckedRoot(const wxString& translatedLabel, const wxString& untranslatedLabel, bool checked, wxCheckTreeItemData* data)
{
    if (!data)
        data = new wxCheckTreeItemData;
    data->SetChecked(checked);
    data->SetTranslatedLabel(translatedLabel);
    data->SetUntranslatedLabel(untranslatedLabel);
    wxTreeItemId id = AddRoot(translatedLabel, -1, -1, data);
    SetIcon(id);
    return id;
}

/// Add an item
wxTreeItemId wxCheckTreeCtrl::AddCheckedItem(const wxTreeItemId& parent, const wxString& label, bool checked, wxCheckTreeItemData* data)
{
    if (!data)
        data = new wxCheckTreeItemData;
    data->SetChecked(checked);
    data->SetTranslatedLabel(label);
    data->SetUntranslatedLabel(label);
    wxTreeItemId id = AppendItem(parent, label, -1, -1, data);
    SetIcon(id);

    return id;
}

/// Add an item with separate translated and untranslated labels
wxTreeItemId wxCheckTreeCtrl::AddCheckedItem(const wxTreeItemId& parent, const wxString& translatedLabel, const wxString& untranslatedLabel, bool checked, wxCheckTreeItemData* data)
{
    if (!data)
        data = new wxCheckTreeItemData;
    data->SetChecked(checked);
    data->SetTranslatedLabel(translatedLabel);
    data->SetUntranslatedLabel(untranslatedLabel);
    wxTreeItemId id = AppendItem(parent, translatedLabel, -1, -1, data);
    SetIcon(id);

    return id;
}

/// Get the data for the item
wxCheckTreeItemData* wxCheckTreeCtrl::GetData(const wxTreeItemId& item)
{
    wxCheckTreeItemData* data = (wxCheckTreeItemData*) GetItemData(item);
    return data;
}

/// Check/uncheck all parent items
void wxCheckTreeCtrl::CheckParents(const wxTreeItemId& item, bool check)
{
    wxTreeItemId parentId = GetItemParent(item);

    while (parentId.IsOk())
    {
        wxCheckTreeItemData* data = GetData(parentId);
        if (data)
        {
            if (data->GetChecked() != check)
                CheckItem(parentId, check);
        }

        parentId = GetItemParent(parentId);
    }
}

/// Check/uncheck all child items
void wxCheckTreeCtrl::CheckChildren(const wxTreeItemId& item, bool check)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId childId = GetFirstChild(item, cookie);
    while (childId.IsOk())
    {
        wxCheckTreeItemData* data = GetData(childId);
        if (data)
        {
            if (data->GetChecked() != check)
                CheckItem(childId, check);
        }

        CheckChildren(childId, check);
        childId = GetNextChild(item, cookie);
    }
}

