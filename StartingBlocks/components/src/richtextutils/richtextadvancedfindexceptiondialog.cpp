/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindexceptiondialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/24/18 16:11:35
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextadvancedfindexceptiondialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextAdvancedFindExceptionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindExceptionDialog, wxScrollingDialog )

/*
 * wxRichTextAdvancedFindExceptionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindExceptionDialog, wxScrollingDialog )

////@begin wxRichTextAdvancedFindExceptionDialog event table entries
    EVT_COMBOBOX( ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_LIBRARY, wxRichTextAdvancedFindExceptionDialog::OnRichtextadvancedfindexceptiondialogLibrarySelected )
    EVT_CHECKBOX( ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_WHOLE_PARA, wxRichTextAdvancedFindExceptionDialog::OnRichtextadvancedfindexceptiondialogWholeParaClick )
    EVT_BUTTON( wxID_HELP, wxRichTextAdvancedFindExceptionDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextAdvancedFindExceptionDialog::OnHelpUpdate )
////@end wxRichTextAdvancedFindExceptionDialog event table entries

END_EVENT_TABLE()

wxUICustomization*  wxRichTextAdvancedFindExceptionDialog::sm_uiCustomization = NULL;
long                wxRichTextAdvancedFindExceptionDialog::sm_helpId = -1;
wxString            wxRichTextAdvancedFindExceptionDialog::sm_categoryName;
wxString            wxRichTextAdvancedFindExceptionDialog::sm_libraryName;

/*
 * wxRichTextAdvancedFindExceptionDialog constructors
 */

wxRichTextAdvancedFindExceptionDialog::wxRichTextAdvancedFindExceptionDialog()
{
    Init();
}

wxRichTextAdvancedFindExceptionDialog::wxRichTextAdvancedFindExceptionDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextAdvancedFindExceptionDialog creator
 */

bool wxRichTextAdvancedFindExceptionDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedFindExceptionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindExceptionDialog creation
    return true;
}

/*
 * wxRichTextAdvancedFindExceptionDialog destructor
 */

wxRichTextAdvancedFindExceptionDialog::~wxRichTextAdvancedFindExceptionDialog()
{
////@begin wxRichTextAdvancedFindExceptionDialog destruction
////@end wxRichTextAdvancedFindExceptionDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindExceptionDialog::Init()
{
    m_source = NULL;
    m_showLibrary = false;
    m_ignoreUpdates = false;
    m_fillContentAutomatically = false;
    
////@begin wxRichTextAdvancedFindExceptionDialog member initialisation
    m_gridSizer = NULL;
    m_libraryLabelCtrl = NULL;
    m_libraryCtrl = NULL;
    m_presetNameCtrl = NULL;
    m_textSizer = NULL;
    m_exceptionTextCtrl = NULL;
    m_textNoteCtrl = NULL;
    m_wholeParaCtrl = NULL;
////@end wxRichTextAdvancedFindExceptionDialog member initialisation
}

/*
 * Control creation for wxRichTextAdvancedFindExceptionDialog
 */

void wxRichTextAdvancedFindExceptionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAdvancedFindExceptionDialog content construction
    wxRichTextAdvancedFindExceptionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_gridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_gridSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_libraryLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Library:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_gridSizer->Add(m_libraryLabelCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_libraryCtrlStrings;
    m_libraryCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_LIBRARY, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_libraryCtrlStrings, wxCB_READONLY );
    m_libraryCtrl->SetHelpText(_("The preset library to use."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        m_libraryCtrl->SetToolTip(_("The preset library to use."));
    m_gridSizer->Add(m_libraryCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Preset:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_gridSizer->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_presetNameCtrlStrings;
    m_presetNameCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_PRESET_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_presetNameCtrlStrings, wxCB_DROPDOWN );
    m_presetNameCtrl->SetHelpText(_("The name of the preset associated with the exception."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        m_presetNameCtrl->SetToolTip(_("The name of the preset associated with the exception."));
    m_gridSizer->Add(m_presetNameCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_gridSizer->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_textSizer = new wxBoxSizer(wxVERTICAL);
    m_gridSizer->Add(m_textSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_exceptionTextCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(240, 80)), wxTE_MULTILINE|wxTE_RICH );
    m_exceptionTextCtrl->SetHelpText(_("The text fragment matched by the preset, or the whole paragraph text."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        m_exceptionTextCtrl->SetToolTip(_("The text fragment matched by the preset, or the whole paragraph text."));
    m_textSizer->Add(m_exceptionTextCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_textNoteCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_textNoteCtrl->Wrap(wxDLG_UNIT(itemDialog1, wxSize(240, -1)).x);
    m_textSizer->Add(m_textNoteCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_gridSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    m_gridSizer->Add(itemBoxSizer14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox15 = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_MATCH_CASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox15->SetValue(false);
    itemBoxSizer14->Add(itemCheckBox15, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_wholeParaCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_WHOLE_PARA, _("&Exception text is whole paragraph"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wholeParaCtrl->SetValue(true);
    m_wholeParaCtrl->SetHelpText(_("Check to match against the whole paragraph."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        m_wholeParaCtrl->SetToolTip(_("Check to match against the whole paragraph."));
    itemBoxSizer14->Add(m_wholeParaCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_gridSizer->AddGrowableRow(2);
    m_gridSizer->AddGrowableCol(1);

    wxStaticLine* itemStaticLine17 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine17, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer18 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer18, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetDefault();
    itemButton19->SetHelpText(_("Confirms your changes."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer18->AddButton(itemButton19);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Cancels this operation."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer18->AddButton(itemButton20);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextAdvancedFindExceptionDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer18->AddButton(itemButton21);

    itemStdDialogButtonSizer18->Realize();

    // Set validators
    m_presetNameCtrl->SetValidator( wxGenericValidator(& m_exception.m_presetName) );
    m_exceptionTextCtrl->SetValidator( wxGenericValidator(& m_exception.m_text) );
    itemCheckBox15->SetValidator( wxGenericValidator(& m_exception.m_matchCase) );
    m_wholeParaCtrl->SetValidator( wxGenericValidator(& m_exception.m_wholeParagraph) );
////@end wxRichTextAdvancedFindExceptionDialog content construction

    if (!GetShowLibrary())
    {
        m_gridSizer->Show(m_libraryCtrl, false);
        m_gridSizer->Show(m_libraryLabelCtrl, false);
    }
    
    if (GetTextNote().IsEmpty())
    {
        m_textSizer->Show(m_textNoteCtrl, false);
    }
    else
    {
        m_textNoteCtrl->SetLabel(GetTextNote());
        m_textNoteCtrl->Wrap(wxDLG_UNIT(itemDialog1, wxSize(240, -1)).x);
    }
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindExceptionDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindExceptionDialog::GetLibrary() const
{
    if (m_source)
        return m_source->FindLibrary(sm_categoryName, sm_libraryName);
    else
        return NULL;
}

bool wxRichTextAdvancedFindExceptionDialog::TransferDataToWindow()
{
    // If allowing selection from multiple libraries, don't allow
    // a choice for preset names since it's not appropriate at that point.
    // But when adding a new exception to a specific library, it might be appropriate.

    if (m_source && GetShowLibrary())
    {
        wxRichTextAdvancedFindPresets* library = NULL;
        if (!sm_categoryName.IsEmpty() && !sm_libraryName.IsEmpty())
        {
            library = m_source->FindLibrary(sm_categoryName, sm_libraryName);
        }
        m_ignoreUpdates = true;
        library = m_source->FillLibraries(m_libraryCtrl, library);
        m_ignoreUpdates = false;
#if 0
        if (library)
            m_presetNames = library->FindPresetNames();
#endif
    }
    else
    {
        m_presetNameCtrl->Freeze();
        m_presetNameCtrl->Clear();
        m_presetNameCtrl->Append(m_presetNames);
        m_presetNameCtrl->Thaw();
    }

    m_ignoreUpdates = true;
    
    wxScrollingDialog::TransferDataToWindow();
    
    if (GetFillContentAutomatically())
    {
        if (m_wholeParaCtrl->GetValue())
            m_exceptionTextCtrl->SetValue(m_originalWholeParagraphText);
        else
            m_exceptionTextCtrl->SetValue(m_originalMatchText);
    }

    m_ignoreUpdates = false;

    return true;
}

bool wxRichTextAdvancedFindExceptionDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    if (m_source && m_libraryCtrl->GetSelection() != wxNOT_FOUND)
    {
        int coll, lib;
        if (m_source->GetCollectionAndLibrary(m_libraryCtrl->GetSelection(), coll, lib))
        {
            wxRichTextAdvancedFindPresets* library = m_source->GetLibrary(coll, lib);
            if (library)
            {
                sm_categoryName = m_source->GetCollectionCategory(coll);
                sm_libraryName = library->GetName();
            }
        }
    }

    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedFindExceptionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedFindExceptionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedFindExceptionDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindExceptionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindExceptionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindExceptionDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextAdvancedFindExceptionDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization() && GetHelpId() != -1)
        GetCustomization()->ShowHelp(GetHelpId(), this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextAdvancedFindExceptionDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() && GetHelpId() != -1);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_LIBRARY
 */

void wxRichTextAdvancedFindExceptionDialog::OnRichtextadvancedfindexceptiondialogLibrarySelected( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
#if 0
    if (m_source && m_source->GetCollectionAndLibrary(event.GetSelection(), coll, lib))
    {
        wxRichTextAdvancedFindPresets* library = m_source->GetLibrary(coll, lib);
        if (library)
            m_presetNames = library->FindPresetNames();

        m_presetNameCtrl->Freeze();
        m_presetNameCtrl->Clear();
        m_presetNameCtrl->Append(m_presetNames);
        m_presetNameCtrl->Thaw();
    }
#endif
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_WHOLE_PARA
 */

void wxRichTextAdvancedFindExceptionDialog::OnRichtextadvancedfindexceptiondialogWholeParaClick( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    if (GetFillContentAutomatically())
    {
        if (m_wholeParaCtrl->GetValue())
            m_exceptionTextCtrl->SetValue(m_originalWholeParagraphText);
        else
            m_exceptionTextCtrl->SetValue(m_originalMatchText);
    }
}

#endif
    // wxHAVE_RICHTEXT2
