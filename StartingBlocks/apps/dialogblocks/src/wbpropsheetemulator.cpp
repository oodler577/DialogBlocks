///////////////////////////////////////////////////////////////////////////////
// Name:        wbpropsheetemulator.h
// Purpose:     Emulation of wxPropertySheetDialog for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2006-02-22
// RCS-ID:      $Id: wbpropsheetemulator.cpp,v 1.6 2007/11/07 08:01:09 anthemion Exp $
// Copyright:   (c) Julian Smart, 2006
// Licence:
///////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#include "guide/pmroot.h"
#include "guide/pmproject.h"
#include "wbproxy.h"
#include "wbpropsheetemulator.h"
#include "wbutils.h"
#include "wx/propdlg.h"

#if wbUSE_NONSCROLLING_PANEL
BEGIN_EVENT_TABLE(wbPropertySheetEmulator, wbNonscrollingDialogPanel)
#else
BEGIN_EVENT_TABLE(wbPropertySheetEmulator, wbDialogPanel)
#endif
    EVT_SIZE(wbPropertySheetEmulator::OnSize)
END_EVENT_TABLE()

#if wbUSE_NONSCROLLING_PANEL
IMPLEMENT_CLASS(wbPropertySheetEmulator, wbNonscrollingDialogPanel)
#else
IMPLEMENT_CLASS(wbPropertySheetEmulator, wbDialogPanel)
#endif

wbPropertySheetEmulator::wbPropertySheetEmulator(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style, long sheetStyle)
{
    Init();
    SetSheetStyle(sheetStyle);

    Create(parent, id, title, pt, size, style) ;
}

bool wbPropertySheetEmulator::Create(wxWindow* parent, wxWindowID id, const wxString& title,
                const wxPoint& pt, const wxSize& size,
                long style)
{
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel::Create(parent, id, pt, size, style);
#else
    wbDialogPanel::Create(parent, id, pt, size, style);
#endif

    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );
    SetSizer(topSizer);

    // This gives more space around the edges
    m_innerSizer = new wxBoxSizer( wxVERTICAL );

    int extraSpace = 2;
#if defined(__SMARTPHONE__) || defined(__POCKETPC__)
    extraSpace=0;
#endif
    topSizer->Add(m_innerSizer, 1, wxGROW|wxALL, extraSpace);

    m_bookCtrl = CreateBookCtrl();
    AddBookCtrl(m_innerSizer);

    return true;
}

void wbPropertySheetEmulator::Init()
{
    m_innerSizer = NULL;
    m_bookCtrl = NULL;
#if wxCHECK_VERSION(2,8,0)
    m_sheetStyle = wxPROPSHEET_DEFAULT;
#else
    m_sheetStyle = 0;
#endif
}

void wbPropertySheetEmulator::OnSize(wxSizeEvent& event)
{
    // DoResize();
    event.Skip();
}

void wbPropertySheetEmulator::DoResize()
{
}

// Layout the dialog, to be called after pages have been created
void wbPropertySheetEmulator::LayoutDialog()
{
#if !defined(__SMARTPHONE__) && !defined(__POCKETPC__)
    GetSizer()->Fit(this);
    // GetSizer()->SetSizeHints(this);
    // Centre(wxBOTH);
#endif
#if defined(__SMARTPHONE__)
    if (m_bookCtrl)
        m_bookCtrl->SetFocus();
#endif
}

// Creates the buttons, if any
void wbPropertySheetEmulator::CreateButtons(int flags)
{
#if defined(__SMARTPHONE__)
    // TODO: create a right-click menu with all the other IDs available.
    // Perhaps that could be embedded in CreateButtonSizer() directly.
    SetRightMenu(wxID_CANCEL);
    SetLeftMenu(wxID_OK);
    wxUnusedVar(flags);
#elif defined(__POCKETPC__)
    // Do nothing
    wxUnusedVar(flags);
#else
    wxSizer* sizer = CreateStdDialogButtonSizer(flags);
    m_innerSizer->Add( sizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxLEFT|wxRIGHT, 2);
    m_innerSizer->AddSpacer(2);
#endif
}

wxStdDialogButtonSizer *wbPropertySheetEmulator::CreateStdDialogButtonSizer( long flags )
{
    wxStdDialogButtonSizer *sizer = new wxStdDialogButtonSizer();
    wxButton *ok = NULL;
    wxButton *yes = NULL;
    wxButton *no = NULL;

    if (flags & wxOK){
        ok = new wxButton(this, wxID_OK);
        sizer->AddButton(ok);
    }

    if (flags & wxCANCEL){
        wxButton *cancel = new wxButton(this, wxID_CANCEL);
        sizer->AddButton(cancel);
    }

    if (flags & wxYES){
        yes = new wxButton(this, wxID_YES);
        sizer->AddButton(yes);
    }

    if (flags & wxNO){
        no = new wxButton(this, wxID_NO);
        sizer->AddButton(no);
    }

    if (flags & wxHELP){
        wxButton *help = new wxButton(this, wxID_HELP);
        sizer->AddButton(help);
    }

    // Setting the default button/focus can cause problems when switching away
#if 0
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
#endif

    sizer->Realize();

    return sizer;
}

// Creates the book control
wxBookCtrlBase* wbPropertySheetEmulator::CreateBookCtrl()
{
    int style = wxCLIP_CHILDREN;
#if defined(__POCKETPC__) && wxUSE_NOTEBOOK
    style |= wxNB_BOTTOM|wxNB_FLAT;
#else
    style |= wxBK_DEFAULT;
#endif
    return new wxBookCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, style );
}

// Adds the book control to the inner sizer.
void wbPropertySheetEmulator::AddBookCtrl(wxSizer* sizer)
{
#if defined(__POCKETPC__) && wxUSE_NOTEBOOK
    // The book control has to be sized larger than the dialog because of a border bug
    // in WinCE
    int borderSize = -2;
    sizer->Add( m_bookCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxRIGHT, borderSize );
#else
    sizer->Add( m_bookCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif
}

