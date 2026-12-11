/////////////////////////////////////////////////////////////////////////////
// Name:        richtextstyleselectiondialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/04/2013 16:43:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtextstyleselectiondialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextStyleSelectionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextStyleSelectionDialog, wxScrollingDialog )


/*
 * wxRichTextStyleSelectionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextStyleSelectionDialog, wxScrollingDialog )

////@begin wxRichTextStyleSelectionDialog event table entries
    EVT_LISTBOX( ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES, wxRichTextStyleSelectionDialog::OnRichtextstyleselectiondialogStylesSelected )
    EVT_LISTBOX_DCLICK( ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES, wxRichTextStyleSelectionDialog::OnRichtextstyleselectiondialogStylesDoubleClicked )
    EVT_UPDATE_UI( wxID_OK, wxRichTextStyleSelectionDialog::OnOkUpdate )
////@end wxRichTextStyleSelectionDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextStyleSelectionDialog constructors
 */

wxRichTextStyleSelectionDialog::wxRichTextStyleSelectionDialog()
{
    Init();
}

wxRichTextStyleSelectionDialog::wxRichTextStyleSelectionDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextStyleSelectionDialog creator
 */

bool wxRichTextStyleSelectionDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextStyleSelectionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextStyleSelectionDialog creation
    return true;
}


/*
 * wxRichTextStyleSelectionDialog destructor
 */

wxRichTextStyleSelectionDialog::~wxRichTextStyleSelectionDialog()
{
////@begin wxRichTextStyleSelectionDialog destruction
////@end wxRichTextStyleSelectionDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextStyleSelectionDialog::Init()
{
////@begin wxRichTextStyleSelectionDialog member initialisation
    m_stylesCtrl = NULL;
    m_styleCtrl = NULL;
////@end wxRichTextStyleSelectionDialog member initialisation
}


/*
 * Control creation for wxRichTextStyleSelectionDialog
 */

void wxRichTextStyleSelectionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextStyleSelectionDialog content construction
    wxRichTextStyleSelectionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Select or type a style name. You can use wildcards such as '*'."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_stylesCtrlStrings;
    m_stylesCtrl = new wxListBox( itemDialog1, ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 123)), m_stylesCtrlStrings, wxLB_SINGLE );
    itemBoxSizer3->Add(m_stylesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_styleCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTSTYLESELECTIONDIALOG_STYLE_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_styleCtrl->SetHelpText(_("Enter a style name, optionally including wildcards such as '*'."));
    if (wxRichTextStyleSelectionDialog::ShowToolTips())
        m_styleCtrl->SetToolTip(_("Enter a style name, optionally including wildcards such as '*'."));
    itemBoxSizer3->Add(m_styleCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine7 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine7, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer8 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer8, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton9 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetDefault();
    itemButton9->SetHelpText(_("Confirms your choices."));
    if (wxRichTextStyleSelectionDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Confirms your choices."));
    itemStdDialogButtonSizer8->AddButton(itemButton9);

    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Cancels this operation."));
    if (wxRichTextStyleSelectionDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer8->AddButton(itemButton10);

    itemStdDialogButtonSizer8->Realize();

////@end wxRichTextStyleSelectionDialog content construction

    m_styleCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextStyleSelectionDialog::ShowToolTips()
{
    return true;
}

bool wxRichTextStyleSelectionDialog::TransferDataToWindow()
{
    m_stylesCtrl->Freeze();
    m_stylesCtrl->Clear();
    m_stylesCtrl->Append(m_styleNames);
    m_stylesCtrl->Thaw();

    m_styleCtrl->SetValue(m_styleName);
    int idx = m_stylesCtrl->FindString(m_styleName);
    if (idx != -1)
        m_stylesCtrl->SetSelection(idx);
    
    return wxScrollingDialog::TransferDataToWindow();
}

bool wxRichTextStyleSelectionDialog::TransferDataFromWindow()
{
    m_styleName = m_styleCtrl->GetValue();
    
    return wxScrollingDialog::TransferDataFromWindow();
}


/*
 * Get bitmap resources
 */

wxBitmap wxRichTextStyleSelectionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextStyleSelectionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextStyleSelectionDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextStyleSelectionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextStyleSelectionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextStyleSelectionDialog icon retrieval
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES
 */

void wxRichTextStyleSelectionDialog::OnRichtextstyleselectiondialogStylesSelected( wxCommandEvent& event )
{
    int idx = event.GetSelection();
    if (idx != -1)
        m_styleCtrl->SetValue(m_stylesCtrl->GetStringSelection());
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wxRichTextStyleSelectionDialog::OnOkUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_styleCtrl->GetValue().IsEmpty());
}


/*
 * wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES
 */

void wxRichTextStyleSelectionDialog::OnRichtextstyleselectiondialogStylesDoubleClicked( wxCommandEvent& event )
{
    int idx = event.GetSelection();
    if (idx != -1)
        m_styleCtrl->SetValue(m_stylesCtrl->GetStringSelection());
    if (!m_styleCtrl->GetValue().IsEmpty())
    {
        TransferDataFromWindow();
        EndModal(wxID_OK);
    }
}

