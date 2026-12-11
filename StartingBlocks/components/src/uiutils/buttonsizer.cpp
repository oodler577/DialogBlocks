/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/buttonsizer.cpp
// Purpose:     Enhanced button sizer
// Author:      Julian Smart
// Modified by:
// Created:     2020-08-19
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/settings.h"
#include "uiutils/buttonsizer.h"

int wxStdDialogButtonSizerEx::sm_marginSize = 3;

IMPLEMENT_CLASS(wxStdDialogButtonSizerEx, wxStdDialogButtonSizer);

wxStdDialogButtonSizerEx::wxStdDialogButtonSizerEx()
/*    : wxBoxSizer(wxHORIZONTAL) */
{
#if 0
    bool is_pda = (wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA);
    // If we have a PDA screen, put yes/no button over
    // all other buttons, otherwise on the left side.
    if (is_pda)
        m_orient = wxVERTICAL;

    m_buttonAffirmative = NULL;
    m_buttonApply = NULL;
    m_buttonNegative = NULL;
    m_buttonCancel = NULL;
    m_buttonHelp = NULL;
#endif
}

#if 0
void wxStdDialogButtonSizerEx::AddButton(wxButton *mybutton)
{
    switch (mybutton->GetId())
    {
        case wxID_OK:
        case wxID_YES:
        case wxID_SAVE:
            m_buttonAffirmative = mybutton;
            break;
        case wxID_APPLY:
            m_buttonApply = mybutton;
            break;
        case wxID_NO:
            m_buttonNegative = mybutton;
            break;
        case wxID_CANCEL:
        case wxID_CLOSE:
            m_buttonCancel = mybutton;
            break;
        case wxID_HELP:
        case wxID_CONTEXT_HELP:
            m_buttonHelp = mybutton;
            break;
        default:
            break;
    }
}

void wxStdDialogButtonSizerEx::SetAffirmativeButton( wxButton *button )
{
    m_buttonAffirmative = button;
}

void wxStdDialogButtonSizerEx::SetNegativeButton( wxButton *button )
{
    m_buttonNegative = button;
}

void wxStdDialogButtonSizerEx::SetCancelButton( wxButton *button )
{
    m_buttonCancel = button;
}
#endif

void wxStdDialogButtonSizerEx::Realize()
{
    // Helper used to move the most recently added button after the previously
    // added one in TAB order.
    class TabOrderUpdater
    {
    public:
        TabOrderUpdater()
            : m_lastAdded(NULL)
        {
        }

        void Add(wxButton* btn)
        {
            if ( m_lastAdded )
            {
                // Button should follow previous one in the keyboard navigation
                // order.
                btn->MoveAfterInTabOrder(m_lastAdded);
            }

            m_lastAdded = btn;
        }

    private:
        wxButton* m_lastAdded;
    };

    TabOrderUpdater tabOrder;

#ifdef __WXMAC__
    // JACS: why did we do this in the original button sizer?
    // Add(0, 0, 0, wxLEFT, 6);

    if (m_buttonHelp)
    {
        // Originally 6 pixels and no top or bottom margin.
        Add((wxWindow*)m_buttonHelp, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonHelp->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonHelp);
    }

    if (m_buttonNegative){
        // HIG POLICE BULLETIN - destructive buttons need extra padding
        // 24 pixels on either side
        // Originally 12 pixels
        Add((wxWindow*)m_buttonNegative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonNegative->ConvertDialogToPixels(wxSize(2*sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonNegative);
    }

    // extra whitespace between help/negative and cancel/ok buttons
    Add(0, 0, 1, wxEXPAND, 0);

    if (m_buttonCancel){
        // Originall 6 px
        Add((wxWindow*)m_buttonCancel, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonCancel->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        // Cancel or help should be default
        // m_buttonCancel->SetDefaultButton();

        tabOrder.Add(m_buttonCancel);
    }

    // Ugh, Mac doesn't really have apply dialogs, so I'll just
    // figure the best place is between Cancel and OK
    if (m_buttonApply)
    {
        // Originally 6 px
        Add((wxWindow*)m_buttonApply, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonApply->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonApply);
    }

    if (m_buttonAffirmative){
        // Originally 6 px and only wxLEFT
        Add((wxWindow*)m_buttonAffirmative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonAffirmative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);

        if (m_buttonAffirmative->GetId() == wxID_SAVE){
            // these buttons have set labels under Mac so we should use them
            m_buttonAffirmative->SetLabel(_("Save"));
            if (m_buttonNegative)
                m_buttonNegative->SetLabel(_("Don't Save"));
        }
        tabOrder.Add(m_buttonAffirmative);
    }

    // Extra space around and at the right
    // JACS: no longer add extra space since we want it to be even
    // Add(12, 40);
#elif defined(__WXGTK20__)
    // http://library.gnome.org/devel/hig-book/stable/windows-alert.html.en
    // says that the correct button order is
    //
    //      [Help]                  [Alternative] [Cancel] [Affirmative]

#if 0
    // Flags ensuring that margins between the buttons are 6 pixels.
    const wxSizerFlags
        flagsBtn = wxSizerFlags().Centre().Border(wxLEFT | wxRIGHT, 3);

    // Margin around the entire sizer button should be 12.
    AddSpacer(9);
#endif

    if (m_buttonHelp)
    {
        Add(m_buttonHelp, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonHelp->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonHelp);
    }

    // Align the rest of the buttons to the right.
    AddStretchSpacer();

    if (m_buttonNegative)
    {
        Add(m_buttonNegative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonNegative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonNegative);
    }

    if (m_buttonApply)
    {
        Add(m_buttonApply, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonApply->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonApply);
    }

    if (m_buttonCancel)
    {
        Add(m_buttonCancel, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonCancel->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonCancel);
    }

    if (m_buttonAffirmative)
    {
        Add(m_buttonAffirmative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonAffirmative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonAffirmative);
    }

    // Ensure that the right margin is 12 as well.
    // JACS: no, make even.
    // AddSpacer(9);
#elif defined(__WXMSW__)
    // Windows

    // right-justify buttons
    Add(0, 0, 1, wxEXPAND, 0);

    if (m_buttonAffirmative){
        Add((wxWindow*)m_buttonAffirmative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonAffirmative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonAffirmative);
    }

    if (m_buttonNegative){
        Add((wxWindow*)m_buttonNegative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonNegative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonNegative);
    }

    if (m_buttonCancel){
        Add((wxWindow*)m_buttonCancel, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonCancel->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonCancel);
    }

    if (m_buttonApply)
    {
        Add((wxWindow*)m_buttonApply, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonApply->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonApply);
    }

    if (m_buttonHelp)
    {
        Add((wxWindow*)m_buttonHelp, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonHelp->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonHelp);
    }
#else
    // GTK+1 and any other platform

    // Add(0, 0, 0, wxLEFT, 5); // Not sure what this was for but it unbalances the dialog
    if (m_buttonHelp)
    {
        Add((wxWindow*)m_buttonHelp, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonHelp->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonHelp);
    }

    // extra whitespace between help and cancel/ok buttons
    Add(0, 0, 1, wxEXPAND, 0);

    if (m_buttonApply)
    {
        Add((wxWindow*)m_buttonApply, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonApply->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonApply);
    }

    if (m_buttonAffirmative){
        Add((wxWindow*)m_buttonAffirmative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonAffirmative->ConvertDialogToPixels(wxSize(4, 0)).x);
        tabOrder.Add(m_buttonAffirmative);
    }

    if (m_buttonNegative){
        Add((wxWindow*)m_buttonNegative, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonNegative->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        tabOrder.Add(m_buttonNegative);
    }

    if (m_buttonCancel){
        Add((wxWindow*)m_buttonCancel, 0, wxALIGN_CENTRE | wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, m_buttonCancel->ConvertDialogToPixels(wxSize(sm_marginSize, 0)).x);
        // Cancel or help should be default
        // m_buttonCancel->SetDefaultButton();
        tabOrder.Add(m_buttonCancel);
    }
#endif
}

// Creates the buttons. Note that because wxStdDialogButtonSizer::Realize isn't
// virtual in standard wxWidgets, the old spacing may be used in certain circumstances.
wxSizer* wxStdDialogButtonSizerEx::CreateButtons(wxDialog* dialog, int flags)
{
    wxStdDialogButtonSizerEx *sizer = new wxStdDialogButtonSizerEx();

    wxButton *ok = NULL;
    wxButton *yes = NULL;
    wxButton *no = NULL;

    if (flags & wxOK)
    {
        ok = new wxButton(dialog, wxID_OK);
        sizer->AddButton(ok);
    }

    if (flags & wxCANCEL)
    {
        // Avoid Cmd+C closing dialog on Mac.
        wxString cancelLabel(_("&Cancel"));
#ifdef __WXMAC__
        cancelLabel.Replace(wxT("&"),wxEmptyString);
#endif
        wxButton *cancel = new wxButton(dialog, wxID_CANCEL, cancelLabel);
        sizer->AddButton(cancel);
    }

    if (flags & wxYES)
    {
        yes = new wxButton(dialog, wxID_YES);
        sizer->AddButton(yes);
    }

    if (flags & wxNO)
    {
        no = new wxButton(dialog, wxID_NO);
        sizer->AddButton(no);
    }

#if wxCHECK_VERSION(3,0,0)
    if (flags & wxAPPLY)
    {
        wxButton *apply = new wxButton(dialog, wxID_APPLY);
        sizer->AddButton(apply);
    }

    if (flags & wxCLOSE)
    {
        wxButton *close = new wxButton(dialog, wxID_CLOSE);
        sizer->AddButton(close);
    }
#endif

    if (flags & wxHELP)
    {
        wxButton *help = new wxButton(dialog, wxID_HELP);
        sizer->AddButton(help);
    }

    if (flags & wxNO_DEFAULT)
    {
        if (no)
        {
            no->SetDefault();
            no->SetFocus();
        }
    }
    else
    {
        if (ok)
        {
            ok->SetDefault();
            ok->SetFocus();
        }
        else if (yes)
        {
            yes->SetDefault();
            yes->SetFocus();
        }
    }

    if (flags & wxOK)
        dialog->SetAffirmativeId(wxID_OK);
    else if (flags & wxYES)
        dialog->SetAffirmativeId(wxID_YES);
#if wxCHECK_VERSION(3,0,0)
    else if (flags & wxCLOSE)
        dialog->SetAffirmativeId(wxID_CLOSE);
#endif

    sizer->Realize();

    return sizer;
}
