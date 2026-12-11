/////////////////////////////////////////////////////////////////////////////
// Name:        htmlinfodialog.cpp
// Purpose:     A generic HTML information dialog
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-26
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/valgen.h"

#include "uiutils/htmlinfodialog.h"
#include "uiutils/htmlwindowenh.h"
#include "uiutils/uiutils.h"

//----------------------------------------------------------------------------
// wxHtmlInfoDialog
//----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wxHtmlInfoDialog, wxDialog)
    EVT_BUTTON(wxID_CANCEL, wxHtmlInfoDialog::OnClickClose)
END_EVENT_TABLE()

wxHtmlInfoDialog::wxHtmlInfoDialog( wxWindow *parent, wxWindowID id, const wxString &title,
    const wxPoint &position, const wxSize& size, long style )
{
    Init();

    Create(parent, id, title, position, size, style);

}

bool wxHtmlInfoDialog::Create( wxWindow *parent, wxWindowID id, const wxString &title,
    const wxPoint &position, const wxSize& size, long style )
{
    wxDialog::Create(parent, id, title, position, size, style);

    AddControls(this);

    Centre(wxBOTH);

    return true;
}

void wxHtmlInfoDialog::Init()
{
    m_htmlCtrl = NULL;
}

// Set the HTML text
void wxHtmlInfoDialog::SetPage(const wxString& html)
{
    m_htmlCtrl->SetPage(html);
}

bool wxHtmlInfoDialog::AddControls(wxWindow* parent)
{
    int scaledSpacing = HiDPI::Scale(5, this);

    CreateHtmlCtrl(this);

    //// Start of sizer-based control creation

    wxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    item0->Add( m_htmlCtrl, 1, wxGROW|wxALL, scaledSpacing );

    wxBoxSizer* horizSizer = new wxBoxSizer(wxHORIZONTAL);
    item0->Add(horizSizer, 0, wxGROW, 0);

    if (m_enableShowNextTime)
    {
        wxCheckBox *checkBox = new wxCheckBox( parent, wxID_ANY, _("&Show next time"), wxDefaultPosition, wxDefaultSize, 0 );
        checkBox->SetValidator(wxGenericValidator(& m_showNextTimeValue));
        horizSizer->Add( checkBox, 0, wxALL, 2*scaledSpacing );
        horizSizer->AddStretchSpacer();
    }

    wxButton *item2 = new wxButton( parent, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->SetDefault();
    item2->SetFocus();

    horizSizer->Add( item2, 0, wxALL, 2*scaledSpacing );

#ifdef __WXMAC__
    item0->AddSpacer(scaledSpacing);
#endif

    parent->SetAutoLayout( true );
    parent->SetSizer( item0 );
    parent->Layout();
    return true;
}

void wxHtmlInfoDialog::OnClickClose(wxCommandEvent& event)
{
    TransferDataFromWindow();
    EndModal(wxID_CANCEL);
}

// Fit the HTML content
bool wxHtmlInfoDialog::FitToHtml(int controlWidth, int maxHeight)
{
    m_htmlCtrl->SetSize(controlWidth, 100);

    wxSize actualSize = wxSize(m_htmlCtrl->GetInternalRepresentation()->GetWidth(), m_htmlCtrl->GetInternalRepresentation()->GetHeight());

    // Why necessary?
    actualSize.x += 10;
    actualSize.y += 25;
    
    if (actualSize.y > maxHeight)
        actualSize.y = maxHeight;
    if (actualSize.y < 50)
        actualSize.y = 50;

    m_htmlCtrl->SetSize(actualSize);
    m_htmlCtrl->SetInitialSize(actualSize);

    GetSizer()->Fit(this);
    Centre(wxBOTH);

    return true;
}

wxHtmlWindow* wxHtmlInfoDialog::CreateHtmlCtrl(wxWindow* parent, int borderStyle)
{
    wxSize htmlSize(100, 100);

    // Note: in later versions of wxWin this will be fixed so wxRAISED_BORDER
    // does the right thing. Meanwhile, this is a workaround.
    if (borderStyle == wxBORDER_DEFAULT)
    {
#ifdef __WXMSW__
        borderStyle = wxBORDER_THEME;
#else
        borderStyle = wxBORDER_SUNKEN;
#endif
    }

    m_htmlCtrl = new wxEnhancedHtmlWindow(parent, wxID_ANY, wxDefaultPosition, htmlSize, borderStyle);
    m_htmlCtrl->SetBorders(10);

    return m_htmlCtrl;
}
