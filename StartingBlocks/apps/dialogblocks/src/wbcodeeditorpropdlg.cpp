/////////////////////////////////////////////////////////////////////////////
// Name:        wbcodeditorpropdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/27/04 11:17:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbcodeeditorpropdlg.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbCodeEditorPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbCodeEditorPropertiesDialog, wxDialog )

/*!
 * wbCodeEditorPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wbCodeEditorPropertiesDialog, wxDialog )

////@begin wbCodeEditorPropertiesDialog event table entries
    EVT_CHOICE( ID_CODE_EDITOR_LANGUAGE, wbCodeEditorPropertiesDialog::OnCodeEditorLanguageSelected )

////@end wbCodeEditorPropertiesDialog event table entries

END_EVENT_TABLE()

/*!
 * wbCodeEditorPropertiesDialog constructors
 */

wbCodeEditorPropertiesDialog::wbCodeEditorPropertiesDialog( )
{
}

wbCodeEditorPropertiesDialog::wbCodeEditorPropertiesDialog( const wbCodeEditorData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(data, parent, id, caption, pos, size, style);
}

/*!
 * wbCodeEditorPropertiesDialog creator
 */

bool wbCodeEditorPropertiesDialog::Create( const wbCodeEditorData& data, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_data = data;

////@begin wbCodeEditorPropertiesDialog member initialisation
////@end wbCodeEditorPropertiesDialog member initialisation

////@begin wbCodeEditorPropertiesDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbCodeEditorPropertiesDialog creation
    return TRUE;
}

/*!
 * Control creation for wbCodeEditorPropertiesDialog
 */

void wbCodeEditorPropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbCodeEditorPropertiesDialog content construction
    wbCodeEditorPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl5 = new wxTextCtrl( itemDialog1, ID_CODE_EDITOR_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(300, -1), wxTE_READONLY );
    itemTextCtrl5->SetHelpText(_("The name of the file. This field is not editable."));
    if (wbCodeEditorPropertiesDialog::ShowToolTips())
        itemTextCtrl5->SetToolTip(_("The name of the file. This field is not editable."));
    itemBoxSizer3->Add(itemTextCtrl5, 0, wxGROW|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer7 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer7, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer7->Add(itemBoxSizer8, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice10Strings;
    wxChoice* itemChoice10 = new wxChoice( itemDialog1, ID_CODE_EDITOR_LANGUAGE, wxDefaultPosition, wxDefaultSize, itemChoice10Strings, 0 );
    itemChoice10->SetHelpText(_("Choose the programming language for this file."));
    if (wbCodeEditorPropertiesDialog::ShowToolTips())
        itemChoice10->SetToolTip(_("Choose the programming language for this file."));
    itemBoxSizer8->Add(itemChoice10, 0, wxALIGN_LEFT|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer11 = new wxFlexGridSizer(2, 2, 0, 0);
    itemFlexGridSizer7->Add(itemFlexGridSizer11, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("Current line:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, ID_CODE_EDITOR_CURRENT_LINE, _("XXXX"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText13, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("Number of lines:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, ID_CODE_EDITOR_LINE_COUNT, _("XXXX"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText15, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer7->AddGrowableCol(0);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer17 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer17, 0, wxGROW|wxALL, 5);
    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetDefault();
    itemButton18->SetHelpText(_("Click to confirm any edits and close the dialog."));
    if (wbCodeEditorPropertiesDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Click to confirm any edits and close the dialog."));
    itemStdDialogButtonSizer17->AddButton(itemButton18);

    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Click to cancel any edits and close the dialog."));
    if (wbCodeEditorPropertiesDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Click to cancel any edits and close the dialog."));
    itemStdDialogButtonSizer17->AddButton(itemButton19);

    itemStdDialogButtonSizer17->Realize();

    // Set validators
    itemTextCtrl5->SetValidator( wxGenericValidator(& m_data.m_filename) );
    itemChoice10->SetValidator( wxGenericValidator(& m_data.m_language) );
////@end wbCodeEditorPropertiesDialog content construction

    FillData();
}

/*!
 * Should we show tooltips?
 */

bool wbCodeEditorPropertiesDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/// Fill data
void wbCodeEditorPropertiesDialog::FillData()
{
    wxChoice* languageChoice = (wxChoice*) FindWindow(ID_CODE_EDITOR_LANGUAGE);
    //wxTextCtrl* filenameControl = (wxTextCtrl*) FindWindow(ID_CODE_EDITOR_FILENAME);
    wxStaticText* lineCountControl = (wxStaticText*) FindWindow(ID_CODE_EDITOR_LINE_COUNT);
    wxStaticText* currentLineControl = (wxStaticText*) FindWindow(ID_CODE_EDITOR_CURRENT_LINE);

    size_t i;
    for (i = 0; i < wxGetApp().GetEditorSettings().GetLanguageCount(); i++)
    {
        wbEditorLanguage* lang = wxGetApp().GetEditorSettings().GetLanguage(i);
        languageChoice->Append(lang->m_name);
    }
#if 0
    if (languageChoice->FindString(m_data.m_language))
        languageChoice->SetStringSelection(m_data.m_language);
    else
        languageChoice->SetStringSelection(wxT("Default"));
#endif

    wxString lineCountStr, currentLineStr;
    lineCountStr.Printf(wxT("%d"), m_data.m_lineCount);
    lineCountControl->SetLabel(lineCountStr);

    currentLineStr.Printf(wxT("%d"), m_data.m_currentLine);
    currentLineControl->SetLabel(currentLineStr);

    // filenameControl->SetValue(data.m_filename);
}


/*!
 * Get bitmap resources
 */

wxBitmap wbCodeEditorPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbCodeEditorPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbCodeEditorPropertiesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbCodeEditorPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbCodeEditorPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbCodeEditorPropertiesDialog icon retrieval
}
/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE
 */

void wbCodeEditorPropertiesDialog::OnCodeEditorLanguageSelected( wxCommandEvent& event )
{
}


