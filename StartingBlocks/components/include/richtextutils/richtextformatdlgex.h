/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextformatdlgex.h
// Purpose:     Enhanced formatting dialog for wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2017-01-22
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTFORMATDLGEX_H_
#define _WX_RICHTEXTFORMATDLGEX_H_

/*!
 * Includes
 */

#include "wx/defs.h"

#if wxUSE_RICHTEXT

#include "wx/richtext/richtextformatdlg.h"
#include "richtextutils/richtextutils.h"

class WXDLLIMPEXP_FWD_RICHTEXT wxRichTextFormattingDialogEx;

/*!
 * Formatting dialog for a wxRichTextCtrl
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextFormattingDialogEx: public wxRichTextFormattingDialog
{
DECLARE_CLASS(wxRichTextFormattingDialogEx)

public:
    wxRichTextFormattingDialogEx() { Init(); }

    wxRichTextFormattingDialogEx(long flags, wxWindow* parent, const wxString& title = wxGetTranslation(wxT("Formatting")), wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE)
    {
        Init();
        Create(flags, parent, title, id, pos, sz, style);
    }

    void Init();

    bool Create(long flags, wxWindow* parent, const wxString& title = wxGetTranslation(wxT("Formatting")), wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE);

    /// Get attributes from the given range: include advanced attributes
    virtual bool GetStyle(wxRichTextCtrl* ctrl, const wxRichTextRange& range);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Set the attributes and optionally update the display
    virtual bool SetStyleEx(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, bool update = true);

    virtual bool SetAdvancedStyle(const wxRichTextAdvancedAttr& advancedStyle, bool update = true);

    /// Set the style definition and optionally update the display
    virtual bool SetStyleDefinition(const wxRichTextStyleDefinition& styleDef, wxRichTextStyleSheet* sheet, bool update = true);
#endif

    /// Apply attributes to the given range
    virtual bool ApplyStyle(wxRichTextCtrl* ctrl, const wxRichTextRange& range, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_OPTIMIZE);

#ifdef wxHAVE_RICHTEXT2
    /// Apply attributes to the object being edited, if any
    virtual bool ApplyStyle(wxRichTextCtrl* ctrl, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
#endif

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Gets and sets the advanced attributes
    const wxRichTextAdvancedAttr& GetAdvancedAttributes() const { return m_advancedAttributes; }
    wxRichTextAdvancedAttr& GetAdvancedAttributes() { return m_advancedAttributes; }
    void SetAdvancedAttributes(const wxRichTextAdvancedAttr& attr) { m_advancedAttributes = attr; }
#endif

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    /// Transfers the data and from to the window
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    /// Helper for pages to get the top-level dialog
    static wxRichTextFormattingDialogEx* GetDialog(wxWindow* win);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Helper for pages to get the attributes
    static wxRichTextAdvancedAttr* GetDialogAdvancedAttributes(wxWindow* win);
#endif

protected:

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr                      m_advancedAttributes;
#endif

    bool                                        m_readOnly;

DECLARE_EVENT_TABLE()
};

#endif
    // wxUSE_RICHTEXT

#endif
    // _WX_RICHTEXTFORMATDLGEX_H_
