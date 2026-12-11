/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextformatdlgex.cpp
// Purpose:     Enhanced formatting dialog for wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2017-01-22
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if wxUSE_RICHTEXT

#include "richtextutils/richtextformatdlgex.h"
#include "richtextutils/richtextautostyles.h"

#ifndef WX_PRECOMP
    #include "wx/listbox.h"
    #include "wx/combobox.h"
    #include "wx/textctrl.h"
    #include "wx/sizer.h"
    #include "wx/stattext.h"
    #include "wx/statline.h"
    #include "wx/radiobut.h"
    #include "wx/icon.h"
    #include "wx/bitmap.h"
    #include "wx/dcclient.h"
    #include "wx/frame.h"
    #include "wx/checkbox.h"
    #include "wx/button.h"
#if wxCHECK_VERSION(3,0,0)
    #include "wx/wxcrtvararg.h"
#endif
#endif // WX_PRECOMP

#include "wx/bookctrl.h"
#include "wx/colordlg.h"
#include "wx/settings.h"
#include "wx/module.h"
#include "wx/imaglist.h"

#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtextstyles.h"

#ifdef GetObject
#undef GetObject
#endif

IMPLEMENT_CLASS(wxRichTextFormattingDialogEx, wxRichTextFormattingDialog)

BEGIN_EVENT_TABLE(wxRichTextFormattingDialogEx, wxRichTextFormattingDialog)
END_EVENT_TABLE()

void wxRichTextFormattingDialogEx::Init()
{
    m_readOnly = false;
}

bool wxRichTextFormattingDialogEx::Create(long flags, wxWindow* parent, const wxString& title, wxWindowID id,
        const wxPoint& pos, const wxSize& sz, long style)
{
    return wxRichTextFormattingDialog::Create(flags, parent, title, id, pos, sz, style);
}

/// Get attributes from the given range
bool wxRichTextFormattingDialogEx::GetStyle(wxRichTextCtrl* ctrl, const wxRichTextRange& range)
{
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (RichTextUtilities::GetAdvancedStyleForRange(* (ctrl->GetFocusObject()), range.ToInternal(), m_advancedAttributes))
        return UpdateDisplay();
    else
        return false;
#else
    return wxRichTextFormattingDialog::GetStyle(ctrl, range);
#endif
}

/// Apply attributes to the given range, only applying if necessary (wxRICHTEXT_SETSTYLE_OPTIMIZE)
bool wxRichTextFormattingDialogEx::ApplyStyle(wxRichTextCtrl* ctrl, const wxRichTextRange& range, int flags)
{
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxAutomaticStylesHelper helper(ctrl);
    return helper.SetStyle(range, m_attributes, m_advancedAttributes, flags);
#else
    return ctrl->SetStyleEx(range, m_attributes, flags);
#endif
}

#ifdef wxHAVE_RICHTEXT2
// Apply attributes to the object being edited, if any
bool wxRichTextFormattingDialogEx::ApplyStyle(wxRichTextCtrl* ctrl, int flags)
{
    if (this->GetObject())
    {
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        wxRichTextAdvancedAttr oldAttr;
        oldAttr.CopyFrom(GetObject()->GetProperties());

        if (!(m_advancedAttributes == oldAttr))
        {
            wxRichTextObject* newObj = GetObject()->Clone();
            newObj->GetAttributes() = m_attributes;
            m_advancedAttributes.CopyTo(newObj->GetProperties());

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), GetObject()->GetParentContainer(), ctrl);
            wxRichTextRange range(GetObject()->GetRange().FromInternal());
            action->SetOldAndNewObjects(GetObject(), newObj);
            action->SetPosition(range.GetStart());
            action->SetRange(range);
            ctrl->GetBuffer().SubmitAction(action);
        }
        else
#endif
        {
            ctrl->SetStyle(GetObject(), m_attributes, flags);
        }

        return true;
    }
    else
        return false;
}
#endif

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
/// Set the attributes and optionally update the display
bool wxRichTextFormattingDialogEx::SetStyleEx(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, bool update)
{
    m_attributes = style;
    m_advancedAttributes = advancedStyle;

    if (update)
        UpdateDisplay();
    return true;
}

bool wxRichTextFormattingDialogEx::SetAdvancedStyle(const wxRichTextAdvancedAttr& advancedStyle, bool update)
{
    m_advancedAttributes = advancedStyle;

    if (update)
        UpdateDisplay();
    return true;
}

// Set the style definition and optionally update the display
bool wxRichTextFormattingDialogEx::SetStyleDefinition(const wxRichTextStyleDefinition& styleDef, wxRichTextStyleSheet* sheet, bool update)
{
    m_styleSheet = sheet;

    if (m_styleDefinition)
        delete m_styleDefinition;
    m_styleDefinition = styleDef.Clone();

    wxRichTextAdvancedAttr advancedAttr;
    advancedAttr.CopyFrom(styleDef.GetProperties());
    return SetStyleEx(m_styleDefinition->GetStyle(), advancedAttr, update);
}

#endif

/// Transfers the data and from to the window
bool wxRichTextFormattingDialogEx::TransferDataToWindow()
{
    if (m_styleDefinition)
    {
        m_attributes = m_styleDefinition->GetStyle();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        m_advancedAttributes = RichTextUtilities::GetAdvancedAttributes(m_styleDefinition);
#endif
    }

    if (!wxPropertySheetDialog::TransferDataToWindow())
        return false;

    return true;
}

bool wxRichTextFormattingDialogEx::TransferDataFromWindow()
{
    if (!wxPropertySheetDialog::TransferDataFromWindow())
        return false;

    if (m_styleDefinition)
    {
        m_styleDefinition->GetStyle() = m_attributes;
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        RichTextUtilities::SetAdvancedAttributes(m_styleDefinition, m_advancedAttributes);
#endif
    }

    return true;
}

// Helper for pages to get the top-level dialog
wxRichTextFormattingDialogEx* wxRichTextFormattingDialogEx::GetDialog(wxWindow* win)
{
    wxWindow* p = win->GetParent();
    while (p && !wxDynamicCast(p, wxRichTextFormattingDialogEx))
        p = p->GetParent();
    wxRichTextFormattingDialogEx* dialog = wxDynamicCast(p, wxRichTextFormattingDialogEx);
    return dialog;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
// Helper for pages to get the attributes
wxRichTextAdvancedAttr* wxRichTextFormattingDialogEx::GetDialogAdvancedAttributes(wxWindow* win)
{
    wxRichTextFormattingDialogEx* dialog = GetDialog(win);
    if (dialog)
        return & dialog->GetAdvancedAttributes();
    else
        return NULL;
}
#endif

#endif
    // wxUSE_RICHTEXT
