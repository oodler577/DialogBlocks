/////////////////////////////////////////////////////////////////////////////
// Name:        multiplechoicedlg.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     11/03/2008 11:22:22
// RCS-ID:
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/multiplechoicedlg.h"
#include "uiutils/checklistbox.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxMultipleChoiceDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMultipleChoiceDialog, wxDialog )


/*!
 * wxMultipleChoiceDialog event table definition
 */

BEGIN_EVENT_TABLE( wxMultipleChoiceDialog, wxDialog )

////@begin wxMultipleChoiceDialog event table entries
    EVT_BUTTON( ID_MULTIPLECHOICE_CHECKALL, wxMultipleChoiceDialog::OnMultiplechoiceCheckallClick )
    EVT_BUTTON( ID_MULTIPLECHOICE_CLEARALL, wxMultipleChoiceDialog::OnMultiplechoiceClearallClick )
////@end wxMultipleChoiceDialog event table entries

END_EVENT_TABLE()


/*!
 * wxMultipleChoiceDialog constructors
 */

wxMultipleChoiceDialog::wxMultipleChoiceDialog()
{
    Init();
}

wxMultipleChoiceDialog::wxMultipleChoiceDialog( wxWindow* parent, const wxString& message, const wxString& caption, const wxArrayString& choices, long style, const wxPoint& pos )
{
    Init();
    Create(parent, message, caption, choices, style, pos);
}


/*!
 * wxMultipleChoiceDialog creator
 */

bool wxMultipleChoiceDialog::Create( wxWindow* parent, const wxString& message, const wxString& caption, const wxArrayString& choices, long style, const wxPoint& pos  )
{
    wxSize size = wxDefaultSize;
    wxWindowID id = wxID_ANY;
    m_choices = choices;
    m_message = message;

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();

    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}


/*!
 * wxMultipleChoiceDialog destructor
 */

wxMultipleChoiceDialog::~wxMultipleChoiceDialog()
{
////@begin wxMultipleChoiceDialog destruction
////@end wxMultipleChoiceDialog destruction
}


/*!
 * Member initialisation
 */

void wxMultipleChoiceDialog::Init()
{
////@begin wxMultipleChoiceDialog member initialisation
    m_promptCtrl = NULL;
    m_listBox = NULL;
    m_listOperationSizer = NULL;
////@end wxMultipleChoiceDialog member initialisation
}


/*!
 * Control creation for wxMultipleChoiceDialog
 */

void wxMultipleChoiceDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxMultipleChoiceDialog content construction
    wxMultipleChoiceDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_promptCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_promptCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_listBoxStrings;
    m_listBox = new wxCheckListBoxEx( itemDialog1, ID_MULTIPLECHOICE_CHECKLISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, 135)), m_listBoxStrings, wxLB_SINGLE|wxLB_HSCROLL );
    itemBoxSizer5->Add(m_listBox, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_listOperationSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(m_listOperationSizer, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemDialog1, ID_MULTIPLECHOICE_CHECKALL, _("Check &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Click to check all selections."));
    if (wxMultipleChoiceDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Click to check all selections."));
    m_listOperationSizer->Add(itemButton8, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_MULTIPLECHOICE_CLEARALL, _("C&lear All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to clear all selections."));
    if (wxMultipleChoiceDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Click to clear all selections."));
    m_listOperationSizer->Add(itemButton9, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer10 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer10, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemButton11->SetHelpText(_("Click to confirm your selections."));
    if (wxMultipleChoiceDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Click to confirm your selections."));
    itemStdDialogButtonSizer10->AddButton(itemButton11);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Click to cancel this operation."));
    if (wxMultipleChoiceDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Click to cancel this operation."));
    itemStdDialogButtonSizer10->AddButton(itemButton12);

    itemStdDialogButtonSizer10->Realize();

////@end wxMultipleChoiceDialog content construction

    m_listBox->Append(m_choices);
    m_promptCtrl->SetLabel(m_message);
}

/// Gets the selections
wxArrayInt wxMultipleChoiceDialog::GetSelections() const
{
    wxArrayInt selections;
    size_t count = m_listBox->GetCount();
    for ( size_t n = 0; n < count; n++ )
    {
        if ( m_listBox->IsChecked(n) )
            selections.Add(n);
    }
    return selections;
}

/// Sets the selections
void wxMultipleChoiceDialog::SetSelections(wxArrayInt& selections)
{
    // first clear all currently selected items
    size_t n,
        count = m_listBox->GetCount();
    for ( n = 0; n < count; ++n )
    {
        if (m_listBox->IsChecked(n))
            m_listBox->Check(n, false);
    }

    // now select the ones which should be selected
    count = selections.GetCount();
    for ( n = 0; n < count; n++ )
    {
        m_listBox->Check(selections[n], true);
    }
}

/// Sets all the selections
void wxMultipleChoiceDialog::SelectAll(bool select)
{
    size_t count = m_listBox->GetCount();
    size_t n;
    for ( n = 0; n < count; n++ )
    {
        m_listBox->Check(n, select);
    }
}

/*!
 * Should we show tooltips?
 */

bool wxMultipleChoiceDialog::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxMultipleChoiceDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxMultipleChoiceDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxMultipleChoiceDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxMultipleChoiceDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxMultipleChoiceDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxMultipleChoiceDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLECHOICE_CHECKALL
 */

void wxMultipleChoiceDialog::OnMultiplechoiceCheckallClick( wxCommandEvent& WXUNUSED(event) )
{
    size_t n,
        count = m_listBox->GetCount();
    for ( n = 0; n < count; ++n )
    {
        m_listBox->Check(n, true);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLECHOICE_CLEARALL
 */

void wxMultipleChoiceDialog::OnMultiplechoiceClearallClick( wxCommandEvent& WXUNUSED(event) )
{
    size_t n,
        count = m_listBox->GetCount();
    for ( n = 0; n < count; ++n )
    {
        m_listBox->Check(n, false);
    }
}

