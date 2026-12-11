/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindbulkexceptiondialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/28/18 14:35:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextadvancedfindbulkexceptiondialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextAdvancedFindBulkExceptionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindBulkExceptionDialog, wxScrollingDialog )

/*
 * wxRichTextAdvancedFindBulkExceptionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindBulkExceptionDialog, wxScrollingDialog )

////@begin wxRichTextAdvancedFindBulkExceptionDialog event table entries
    EVT_COMBOBOX( ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_LIBRARYCTRL, wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogLibraryctrlSelected )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CHECKALL, wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogCheckallClick )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CLEARALL, wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogClearallClick )
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindBulkExceptionDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAdvancedFindBulkExceptionDialog::OnHelpUpdate )
////@end wxRichTextAdvancedFindBulkExceptionDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAdvancedFindBulkExceptionDialog::sm_uiCustomization = NULL;
long wxRichTextAdvancedFindBulkExceptionDialog::sm_helpId = -1;

/*
 * wxRichTextAdvancedFindBulkExceptionDialog constructors
 */

wxRichTextAdvancedFindBulkExceptionDialog::wxRichTextAdvancedFindBulkExceptionDialog()
{
    Init();
}

wxRichTextAdvancedFindBulkExceptionDialog::wxRichTextAdvancedFindBulkExceptionDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAdvancedFindBulkExceptionDialog creator
 */

bool wxRichTextAdvancedFindBulkExceptionDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedFindBulkExceptionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindBulkExceptionDialog creation
    return true;
}

/*
 * wxRichTextAdvancedFindBulkExceptionDialog destructor
 */

wxRichTextAdvancedFindBulkExceptionDialog::~wxRichTextAdvancedFindBulkExceptionDialog()
{
////@begin wxRichTextAdvancedFindBulkExceptionDialog destruction
////@end wxRichTextAdvancedFindBulkExceptionDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindBulkExceptionDialog::Init()
{
    m_disableUpdates = false;
    m_presets = NULL;
    m_wholeParagraphText = false;
    m_matchCase = false;

////@begin wxRichTextAdvancedFindBulkExceptionDialog member initialisation
    m_presetLibraryCtrl = NULL;
    m_matchesCtrl = NULL;
    m_matchCaseCtrl = NULL;
    m_wholeParaCtrl = NULL;
////@end wxRichTextAdvancedFindBulkExceptionDialog member initialisation
}

/*
 * Control creation for wxRichTextAdvancedFindBulkExceptionDialog
 */

void wxRichTextAdvancedFindBulkExceptionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAdvancedFindBulkExceptionDialog content construction
    wxRichTextAdvancedFindBulkExceptionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("This adds exceptions so that these matches will not be shown again during compilation.\n\nPlease ensure that you have not made significant edits since the last time you compiled, so that the text is in sync with the errors. Otherwise the wrong exception text may be used. If in doubt, compile again before using this feature.\n\nThe exceptions will be added to the preset library that you specify. If you wish to add to a project or global preset that is not shown, please close the dialog and create a new preset library via Project Properties/Find && Replace or Preferences/Find && Replace."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->Wrap(wxDLG_UNIT(itemDialog1, wxSize(300, -1)).x);
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(5, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Preset library:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_presetLibraryCtrlStrings;
    m_presetLibraryCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_LIBRARYCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(140, -1)), m_presetLibraryCtrlStrings, wxCB_READONLY );
    m_presetLibraryCtrl->SetHelpText(_("The preset library to use."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        m_presetLibraryCtrl->SetToolTip(_("The preset library to use."));
    itemBoxSizer3->Add(m_presetLibraryCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Matches:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchesCtrl = new wxHtmlCheckListBox( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_MATCHESCTRL, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(180, 160)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer9->Add(m_matchesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer11, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CHECKALL, _("Check &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Click to check all selections."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Click to check all selections."));
    itemBoxSizer11->Add(itemButton12, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CLEARALL, _("C&lear All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Click to clear all selections."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Click to clear all selections."));
    itemBoxSizer11->Add(itemButton13, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchCaseCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_MATCHCASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchCaseCtrl->SetValue(false);
    m_matchCaseCtrl->SetHelpText(_("Check to match case."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        m_matchCaseCtrl->SetToolTip(_("Check to match case."));
    itemBoxSizer14->Add(m_matchCaseCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_wholeParaCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_WHOLEPARA, _("&Exception text is whole paragraph"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wholeParaCtrl->SetValue(false);
    m_wholeParaCtrl->SetHelpText(_("Check to match against the whole paragraph."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        m_wholeParaCtrl->SetToolTip(_("Check to match against the whole paragraph."));
    itemBoxSizer14->Add(m_wholeParaCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine17 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine17, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer18 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer18, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetDefault();
    itemButton19->SetHelpText(_("Confirms your changes."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer18->AddButton(itemButton19);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Cancels this operation."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer18->AddButton(itemButton20);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer18->AddButton(itemButton21);

    itemStdDialogButtonSizer18->Realize();

    // Set validators
    m_matchCaseCtrl->SetValidator( wxGenericValidator(& m_matchCase) );
    m_wholeParaCtrl->SetValidator( wxGenericValidator(& m_wholeParagraphText) );
////@end wxRichTextAdvancedFindBulkExceptionDialog content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindBulkExceptionDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedFindBulkExceptionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedFindBulkExceptionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedFindBulkExceptionDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindBulkExceptionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindBulkExceptionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindBulkExceptionDialog icon retrieval
}

bool wxRichTextAdvancedFindBulkExceptionDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    FillErrors();
    FillLibraries(m_presets);
    
    return true;
}

bool wxRichTextAdvancedFindBulkExceptionDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    return true;
}

void wxRichTextAdvancedFindBulkExceptionDialog::SetCustomErrorsOnly(const ebEpubErrorArray& arr)
{
    m_errors.Clear();
    
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        if (arr[i].GetErrorSource() == ebEpubError::ErrorSource_Custom)
            m_errors.Add(arr[i]);
    }
}

wxArrayInt wxRichTextAdvancedFindBulkExceptionDialog::GetSelections() const
{
    wxArrayInt arr;

    size_t i;
    for (i = 0; i < m_matchesCtrl->GetCount(); i++)
    {
        if (m_matchesCtrl->IsChecked(i))
            arr.Add((int) i);
    }
    return arr;
}

void wxRichTextAdvancedFindBulkExceptionDialog::FillErrors()
{
    m_matchesCtrl->Freeze();
    m_matchesCtrl->Clear();

    size_t i;
    for (i = 0; i < m_errors.GetCount(); i++)
    {
        m_matchesCtrl->Append(m_errors[i].GetErrorMessage(), wxEmptyString, m_errors[i].GetHint());
    }
    m_matchesCtrl->SelectAll();
    m_matchesCtrl->Thaw();
}

void wxRichTextAdvancedFindBulkExceptionDialog::FillLibraries(wxRichTextAdvancedFindPresets* libraryToSelect)
{
    m_disableUpdates = true;

    m_presets = m_source->FillLibraries(m_presetLibraryCtrl, libraryToSelect);

    m_disableUpdates = false;
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindBulkExceptionDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAdvancedFindBulkExceptionDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDBULDEXCEPTIONDIALOG_LIBRARYCTRL
 */

void wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogLibraryctrlSelected( wxCommandEvent& event )
{
    if (!m_disableUpdates)
    {
        if (event.GetSelection() != wxNOT_FOUND)
            m_presets = m_source->FindLibrary(event.GetSelection());
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CHECKALL
 */

void wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogCheckallClick( wxCommandEvent& event )
{
    m_matchesCtrl->Freeze();
    m_matchesCtrl->SelectAll();
    m_matchesCtrl->Thaw();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CLEARALL
 */

void wxRichTextAdvancedFindBulkExceptionDialog::OnRichtextadvancedfindbulkexceptiondialogClearallClick( wxCommandEvent& event )
{
    m_matchesCtrl->Freeze();
    m_matchesCtrl->SelectNone();
    m_matchesCtrl->Thaw();
}

#endif
    // wxHAVE_RICHTEXT2

