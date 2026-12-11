/////////////////////////////////////////////////////////////////////////////
// Name:        datedialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     12/08/03 20:27:56
// RCS-ID:
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/datedialog.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxDateChooserDialog type definition
 */

IMPLEMENT_CLASS( wxDateChooserDialog, wxDialog )

/*!
 * wxDateChooserDialog event table definition
 */

BEGIN_EVENT_TABLE( wxDateChooserDialog, wxDialog )

////@begin wxDateChooserDialog event table entries
#if defined(__WXGTK__) || defined(__WXMSW__)
    EVT_BUTTON( wxID_OK, wxDateChooserDialog::OnOkClick )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_OK, wxDateChooserDialog::OnOkClick )
#endif

////@end wxDateChooserDialog event table entries

END_EVENT_TABLE()

/*!
 * wxDateChooserDialog constructors
 */

wxDateChooserDialog::wxDateChooserDialog( )
{
    m_calCtrl = NULL;
}

wxDateChooserDialog::wxDateChooserDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wxDateChooserDialog creator
 */

bool wxDateChooserDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxDateChooserDialog member initialisation
    m_calCtrl = NULL;
////@end wxDateChooserDialog member initialisation

////@begin wxDateChooserDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxDateChooserDialog creation
    return TRUE;
}

/*!
 * Control creation for wxDateChooserDialog
 */

void wxDateChooserDialog::CreateControls()
{
    int scaledSpacing = HiDPI::Scale(5, this);

    // For some reason, the calendar control as constructed via DB doesn't size
    // correctly. So for now, hand-construct it
    wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer* paddingSizer = new wxBoxSizer(wxVERTICAL);
    wxStaticText* msg = new wxStaticText(this, wxID_STATIC, _T("Please pick a date."));
    wxCalendarCtrl* itemCalendar = new wxCalendarCtrl( this, ID_DATE_PICKER_CALCTRL, wxDateTime(), wxDefaultPosition, wxDefaultSize, wxCAL_SUNDAY_FIRST/*|wxSUNKEN_BORDER*/ );
    m_calCtrl = itemCalendar;
    topSizer->Add(paddingSizer, 1, wxALL|wxGROW, 5);
    paddingSizer->Add(msg, 0, wxALL, scaledSpacing);
    paddingSizer->Add(itemCalendar, 0, wxALL, scaledSpacing);
    wxBoxSizer* sizer2 = new wxBoxSizer(wxHORIZONTAL);
    paddingSizer->Add(sizer2, 1, wxALL|wxALIGN_CENTER_HORIZONTAL, 0);

#ifdef __WXMAC__
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, _T("&Cancel"));
    wxButton* okButton = new wxButton(this, wxID_OK, _T("&OK"));
    sizer2->Add(cancelButton, 0, wxALL, scaledSpacing);
    sizer2->Add(okButton, 0, wxALL, scaledSpacing);
#else
    wxButton* okButton = new wxButton(this, wxID_OK, _T("&OK"));
    wxButton* cancelButton = new wxButton(this, wxID_CANCEL, _T("&Cancel"));
    sizer2->Add(okButton, 0, wxALL, scaledSpacing);
    sizer2->Add(cancelButton, 0, wxALL, scaledSpacing);
#endif

    okButton->SetDefault();
    okButton->SetHelpText(_("Click to choose the currently selected date."));
    if (ShowToolTips())
        okButton->SetToolTip(_("Click to choose the currently selected date."));
    cancelButton->SetHelpText(_("Click to cancel this operation."));
    if (ShowToolTips())
        cancelButton->SetToolTip(_("Click to cancel this operation."));

    SetSizer(topSizer);

#if 0
////@begin wxDateChooserDialog content construction
    wxDateChooserDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please pick a date."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    m_calCtrl = new wxCalendarCtrl( itemDialog1, ID_DATE_PICKER_CALCTRL, wxDateTime(), wxDefaultPosition, wxDefaultSize, wxCAL_SUNDAY_FIRST );
    itemBoxSizer3->Add(m_calCtrl, 1, wxGROW|wxALL, 5);

#if defined(__WXGTK__) || defined(__WXMSW__)
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxButton* itemButton7 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetDefault();
    itemButton7->SetHelpText(_("Click to choose the currently selected date."));
    if (wxDateChooserDialog::ShowToolTips())
        itemButton7->SetToolTip(_("Click to choose the currently selected date."));
    itemBoxSizer6->Add(itemButton7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Click to cancel this operation."));
    if (wxDateChooserDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Click to cancel this operation."));
    itemBoxSizer6->Add(itemButton8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

#if defined(__WXMAC__)
    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to cancel this operation."));
    if (wxDateChooserDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Click to cancel this operation."));
    itemBoxSizer9->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemButton11->SetHelpText(_("Click to choose the currently selected date."));
    if (wxDateChooserDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Click to choose the currently selected date."));
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

////@end wxDateChooserDialog content construction
#endif

    if (m_currentDate.IsValid())
    {
        m_calCtrl->SetDate(m_currentDate);
    }
}

/*!
 * Should we show tooltips?
 */

bool wxDateChooserDialog::ShowToolTips()
{
    return TRUE;
}

/// Sets the selected date
void wxDateChooserDialog::SetDate(const wxDateTime& date)
{
    m_currentDate = date;
    if (m_calCtrl)
    {
        m_calCtrl->SetDate(date);
    }
}

/// Gets the selected date
wxDateTime wxDateChooserDialog::GetDate()
{
    if (m_calCtrl)
        return m_calCtrl->GetDate();
    else
        return m_currentDate;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxDateChooserDialog::OnOkClick( wxCommandEvent& event )
{
    // Insert custom code here
    event.Skip();
}



/*!
 * Get bitmap resources
 */

wxBitmap wxDateChooserDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxDateChooserDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxDateChooserDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxDateChooserDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxDateChooserDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxDateChooserDialog icon retrieval
}
