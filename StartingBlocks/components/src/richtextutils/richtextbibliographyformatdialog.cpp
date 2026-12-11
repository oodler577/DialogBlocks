/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographyformatdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     08/01/2015 22:09:24
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "uiutils/uiutils.h"
#include "wx/numdlg.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextbibliographyformatdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextBibliographyFormattingTemplateDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBibliographyFormattingTemplateDialog, wxDialog )

/*
 * wxRichTextBibliographyFormattingTemplateDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBibliographyFormattingTemplateDialog, wxDialog )

////@begin wxRichTextBibliographyFormattingTemplateDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NAMECTRL, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogNamectrlUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_TEST, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorTestClick )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorResetUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_GOTO_LINE, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogGotoLineClick )
    EVT_CHECKBOX( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesUpdate )
    EVT_BUTTON( ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_BUTTON, wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogTestButtonClick )
    EVT_BUTTON( wxID_HELP, wxRichTextBibliographyFormattingTemplateDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextBibliographyFormattingTemplateDialog::OnHelpUpdate )
////@end wxRichTextBibliographyFormattingTemplateDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextBibliographyFormattingTemplateDialog::sm_uiCustomization = NULL;
long               wxRichTextBibliographyFormattingTemplateDialog::sm_helpId = -1;

/*
 * wxRichTextBibliographyFormattingTemplateDialog constructors
 */

wxRichTextBibliographyFormattingTemplateDialog::wxRichTextBibliographyFormattingTemplateDialog()
{
    Init();
}

wxRichTextBibliographyFormattingTemplateDialog::wxRichTextBibliographyFormattingTemplateDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextBibliographyFormattingTemplateDialog creator
 */

bool wxRichTextBibliographyFormattingTemplateDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBibliographyFormattingTemplateDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBibliographyFormattingTemplateDialog creation
    return true;
}


/*
 * wxRichTextBibliographyFormattingTemplateDialog destructor
 */

wxRichTextBibliographyFormattingTemplateDialog::~wxRichTextBibliographyFormattingTemplateDialog()
{
////@begin wxRichTextBibliographyFormattingTemplateDialog destruction
////@end wxRichTextBibliographyFormattingTemplateDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextBibliographyFormattingTemplateDialog::Init()
{
    m_disableUpdates = false;
    m_readOnly = false;
    m_editorSettings = NULL;
    m_data.SetDialog(this);
    m_styleSheet = NULL;
    m_info = NULL;

////@begin wxRichTextBibliographyFormattingTemplateDialog member initialisation
    m_notebookCtrl = NULL;
    m_editorPage = NULL;
    m_nameCtrl = NULL;
    m_xmlCtrl = NULL;
    m_testPage = NULL;
    m_propertyGrid = NULL;
    m_showAllPropertiesCtrl = NULL;
    m_testButton = NULL;
    m_textCtrl = NULL;
    m_errorsCtrl = NULL;
////@end wxRichTextBibliographyFormattingTemplateDialog member initialisation
}


/*
 * Control creation for wxRichTextBibliographyFormattingTemplateDialog
 */

void wxRichTextBibliographyFormattingTemplateDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextBibliographyFormattingTemplateDialog content construction
    wxRichTextBibliographyFormattingTemplateDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_notebookCtrl = new wxNotebook( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    m_editorPage = new wxPanel( m_notebookCtrl, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_editorPage->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText8 = new wxStaticText( m_editorPage, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( m_editorPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NAMECTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_editorPage, wxSize(187, -1)), 0 );
    m_nameCtrl->SetHelpText(_("The formatting template name."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_nameCtrl->SetToolTip(_("The formatting template name."));
    itemBoxSizer7->Add(m_nameCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( m_editorPage, wxID_STATIC, _("Template &XML:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer11, 1, wxGROW, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);
    m_xmlCtrl = new wxRichTextBibCodeEditorCtrl( m_editorPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITORCTRL, wxDefaultPosition, wxDLG_UNIT(m_editorPage, wxSize(400, 234)), UIUtilities::GetControlBorderStyle() );
    m_xmlCtrl->SetHelpText(_("The template XML."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_xmlCtrl->SetToolTip(_("The template XML."));
    itemBoxSizer11->Add(m_xmlCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer13, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);
    wxButton* itemButton14 = new wxButton( m_editorPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_TEST, _("&Test"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Tests the template on a sample citation."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Tests the template on a sample citation."));
    itemBoxSizer13->Add(itemButton14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( m_editorPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET, _("&Reset to Default"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Replaces the XML with the standard XML."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Replaces the XML with the standard XML."));
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    wxButton* itemButton16 = new wxButton( m_editorPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_GOTO_LINE, _("&Go to Line"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Goes to the specified line in the XML."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Goes to the specified line in the XML."));
    itemBoxSizer13->Add(itemButton16, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_editorPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_editorPage, _("Editor"));

    m_testPage = new wxPanel( m_notebookCtrl, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    m_testPage->SetSizer(itemBoxSizer18);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer18->Add(itemBoxSizer19, 1, wxGROW, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);
    wxStaticText* itemStaticText20 = new wxStaticText( m_testPage, wxID_STATIC, _("Sample &bibliographic item:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer19->Add(itemBoxSizer21, 1, wxGROW, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer21->Add(itemBoxSizer22, 1, wxGROW, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);
    m_propertyGrid = new wxPropertyEditorCtrl( m_testPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_DATA, wxDefaultPosition, wxDLG_UNIT(m_testPage, wxSize(200, 111)), wxPE_NO_MARGINS );
    m_propertyGrid->SetHelpText(_("A sample item. Editing this will not change your project."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_propertyGrid->SetToolTip(_("A sample item. Editing this will not change your project."));
    itemBoxSizer22->Add(m_propertyGrid, 1, wxGROW|wxALL, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    m_showAllPropertiesCtrl = new wxCheckBox( m_testPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES, _("&Show all properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showAllPropertiesCtrl->SetValue(false);
    m_showAllPropertiesCtrl->SetHelpText(_("Check to show all available properties, clear to show only the important properties."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_showAllPropertiesCtrl->SetToolTip(_("Check to show all available properties, clear to show only the important properties."));
    itemBoxSizer22->Add(m_showAllPropertiesCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer21->Add(itemBoxSizer25, 0, wxALIGN_TOP, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);
    m_testButton = new wxButton( m_testPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_BUTTON, _("&Test"), wxDefaultPosition, wxDefaultSize, 0 );
    m_testButton->SetHelpText(_("Tests the template on a sample item."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_testButton->SetToolTip(_("Tests the template on a sample item."));
    itemBoxSizer25->Add(m_testButton, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText27 = new wxStaticText( m_testPage, wxID_STATIC, _("&Output:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemStaticText27, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    m_textCtrl = new wxRichTextCtrl( m_testPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_testPage, wxSize(60, 62)), wxTE_READONLY|wxWANTS_CHARS );
    m_textCtrl->SetHelpText(_("Shows the formatted item."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_textCtrl->SetToolTip(_("Shows the formatted item."));
    itemBoxSizer19->Add(m_textCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( m_testPage, wxID_STATIC, _("&Errors:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer19->Add(itemStaticText29, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    m_errorsCtrl = new wxTextCtrl( m_testPage, ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_ERRORSCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_testPage, wxSize(133, 43)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    m_errorsCtrl->SetHelpText(_("Shows errors in the XML specification."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        m_errorsCtrl->SetToolTip(_("Shows errors in the XML specification."));
    itemBoxSizer19->Add(m_errorsCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_testPage, wxSize(3, -1)).x);

    m_notebookCtrl->AddPage(m_testPage, _("Test This Template"));

    itemBoxSizer3->Add(m_notebookCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer31 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer31, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetDefault();
    itemButton32->SetHelpText(_("Confirms your changes."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer31->AddButton(itemButton32);

    wxButton* itemButton33 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton33->SetHelpText(_("Cancels this operation."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton33->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer31->AddButton(itemButton33);

    wxButton* itemButton34 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips())
        itemButton34->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer31->AddButton(itemButton34);

    itemStdDialogButtonSizer31->Realize();

    // Set validators
    m_nameCtrl->SetValidator( wxGenericValidator(& m_template.m_name) );
////@end wxRichTextBibliographyFormattingTemplateDialog content construction

    m_xmlCtrl->SetEditorSettings(GetEditorSettings());    
}

bool wxRichTextBibliographyFormattingTemplateDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();

    ShowItem();

    m_xmlCtrl->SetLanguage(wxT("XML"), true);
    m_xmlCtrl->SetValue(m_template.GetXML());
    m_xmlCtrl->AdjustHorizontalScrolling();
    m_xmlCtrl->SetReadOnly(IsReadOnly());
    
    return true;
}

bool wxRichTextBibliographyFormattingTemplateDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    m_template.SetXML(m_xmlCtrl->GetValue());

    return true;
}

// Show the test item
void wxRichTextBibliographyFormattingTemplateDialog::ShowItem()
{
    m_propertyGrid->SaveCurrentValue();

    wbProperties properties;

    bool showAll = m_showAllPropertiesCtrl->GetValue();

    wxRichTextBibRefFieldTemplate::GetFieldProperties(m_testItem.GetProperties(), properties, & m_bibliographyTemplate, showAll, wxEmptyString);

    size_t i;
    for (i = 0; i < m_testItem.GetProperties().GetCount(); i++)
    {
        wxString name = m_testItem.GetProperties().GetProperties()[i].GetName();            
        wxString value = m_testItem.GetProperties().GetProperties()[i].GetString();
        if (!value.IsEmpty())
            properties.SetProperty(name, value);
    }

    m_data.GetProperties() = properties;
    m_propertyGrid->ShowData(& m_data);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextBibliographyFormattingTemplateDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextBibliographyFormattingTemplateDialog::Test()
{
    TransferDataFromWindow();

    GetInterpreter().ClearLog();
    GetInterpreter().GetBuffer().SetStyleSheet(NULL);
    GetInterpreter().GetBuffer().Clear();
    GetInterpreter().GetBuffer().SetStyleSheet(GetStyleSheet());
    GetInterpreter().SetStyleSheet(GetStyleSheet());
    GetInterpreter().SetProperties(m_testItem.GetProperties());
    m_errorsCtrl->Clear();
    m_textCtrl->Clear();
    if (!GetInterpreter().LoadFromString(m_template.GetXML()))
    {
        m_errorsCtrl->WriteText(_("Could not load XML."));
        return;
    }

    GetInterpreter().SetInfo(GetInfo());
    GetInterpreter().SetExtraProperties();

    if (GetInterpreter().Execute())
    {
        if (GetInterpreter().GetInfo())
        {
            wxRichTextIterator it(& GetInterpreter().GetBuffer());
            it.FirstParagraph();    
            while (it.HasParagraph())
            {
                wxRichTextParagraph* para = it.GetCurrentParagraph();
                if (para)
                {
                    para->GetAttributes().SetParagraphStyleName(GetInterpreter().GetInfo()->GetEntryStyle());

                    if (GetInterpreter().GetInfo()->GetUseList() && !GetInterpreter().GetInfo()->GetEntryListStyle().IsEmpty() && (GetInterpreter().GetInfo()->GetEntryListStyle() != wxT("(none)")))
                    {
                        para->GetAttributes().SetListStyleName(GetInterpreter().GetInfo()->GetEntryListStyle());
                        para->GetAttributes().SetOutlineLevel(0);
                        para->GetAttributes().SetBulletNumber(1);
                    }
                }
                it.NextParagraph();
            }
        }

        m_textCtrl->Freeze();
        m_textCtrl->GetBuffer().wxRichTextParagraphLayoutBox::Copy(GetInterpreter().GetBuffer());
        m_textCtrl->SetStyleSheet(GetStyleSheet());
        m_textCtrl->Thaw();
        wxAutomaticStylesHelper helper(m_textCtrl);
        helper.ApplyStyleSheet(GetStyleSheet());
        m_textCtrl->Invalidate();
        m_textCtrl->Refresh();
    }
    m_errorsCtrl->WriteText(GetInterpreter().GetLog());
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextBibliographyFormattingTemplateDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBibliographyFormattingTemplateDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBibliographyFormattingTemplateDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextBibliographyFormattingTemplateDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBibliographyFormattingTemplateDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBibliographyFormattingTemplateDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_TEST_BUTTON
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogTestButtonClick( wxCommandEvent& event )
{
    Test();
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesClick( wxCommandEvent& event )
{
    ShowItem();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_SHOW_ALL_PROPERTIES
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogShowAllPropertiesUpdate( wxUpdateUIEvent& event )
{
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_TEST
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorTestClick( wxCommandEvent& event )
{
    m_notebookCtrl->SetSelection(1);
    Test();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorResetClick( wxCommandEvent& event )
{
    if (wxYES == wxMessageBox(_("Are you sure?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, this))
    {
        m_template.InitDefaultTemplate();        
        m_xmlCtrl->SetValue(m_template.GetXML());
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_EDITOR_RESET
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogEditorResetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_GOTO_LINE
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogGotoLineClick( wxCommandEvent& event )
{
    static long s_lastNumber = 1;
    long line = wxGetNumberFromUser(_("Please enter a line number."), _("Line: "), _("Go to line"),
        s_lastNumber, 1, 999999, this);
    if (line > 0)
    {
        s_lastNumber = line;
        m_xmlCtrl->GotoLine (line - 1);
        line = m_xmlCtrl->GetCurrentLine() - (m_xmlCtrl->GetFirstVisibleLine()+2);
        if (line > 0)
            m_xmlCtrl->LineScroll (0, line);
        m_xmlCtrl->SetFocus();
    }
}

/*!
 * wxRichTextBibCodeEditorCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBibCodeEditorCtrl, wxCodeEditorCtrl )


/*!
 * wxRichTextBibCodeEditorCtrl event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBibCodeEditorCtrl, wxCodeEditorCtrl )

END_EVENT_TABLE()

/*!
 * wxRichTextBibCodeEditorCtrl constructors
 */

wxRichTextBibCodeEditorCtrl::wxRichTextBibCodeEditorCtrl()
{
    Init();
}

wxRichTextBibCodeEditorCtrl::wxRichTextBibCodeEditorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * joCodeEditorCtrl creator
 */

bool wxRichTextBibCodeEditorCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxCodeEditorCtrl::Create(parent, id, pos, size, style);

    return true;
}

/*!
 * wxRichTextBibCodeEditorCtrl destructor
 */

wxRichTextBibCodeEditorCtrl::~wxRichTextBibCodeEditorCtrl()
{
}

/*!
 * Member initialisation
 */

void wxRichTextBibCodeEditorCtrl::Init()
{
    m_editorSettings = NULL;
}

// Override to provide storage for editor settings
wxCodeEditorSettings* wxRichTextBibCodeEditorCtrl::GetEditorSettings()
{
    return m_editorSettings;
}

// Editing notification
void wxRichTextBibCodeEditorCtrl::OnModify()
{
}

// wxRichTextBibliographyTestData

wxRichTextBibliographyTestData::wxRichTextBibliographyTestData(wxRichTextBibliographyFormattingTemplateDialog* dialog)
{
    m_dialog = dialog;
}

wxRichTextBibliographyTestData::~wxRichTextBibliographyTestData()
{
}

void wxRichTextBibliographyTestData::Copy(const wxRichTextBibliographyTestData& data)
{
    m_properties = data.m_properties;
    m_dialog = data.m_dialog;
}

/// Apply the property.
bool wxRichTextBibliographyTestData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    if (m_dialog)
    {
        wxRichTextBibRef& ref = m_dialog->m_testItem;
        ref.GetProperties().SetProperty(property->GetName(), property->GetValue());

        // TODO: update preview
        if (property->GetName() == wxT("Type"))
        {
            m_dialog->ShowItem();
        }

        m_dialog->Test();
    }

    return true;
}

/// Can we edit this property?
bool wxRichTextBibliographyTestData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// Can we edit this property with a detailed editor?
bool wxRichTextBibliographyTestData::CanEditPropertyDetails(wbProperty* prop)
{
#if 0
    if (m_dialog && m_dialog->m_template->CanEditPropertyDetails(prop))
        return true;
#endif
    return wxPropertyEditorData::CanEditPropertyDetails(prop);
}

/// Edit property details
bool wxRichTextBibliographyTestData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
#if 0
    if (m_dialog && m_dialog->m_template->EditPropertyDetails(parentWindow, m_properties, prop, oldValue, newValue))
        return true;
#endif
    return wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
}

/// The default property
wxString wxRichTextBibliographyTestData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wxRichTextBibliographyTestData::Modify()
{
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYFORMATTINGTEMPLATEDIALOG_NAMECTRL
 */

void wxRichTextBibliographyFormattingTemplateDialog::OnRichtextbibliographyformattingtemplatedialogNamectrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#endif
    // wxHAVE_RICHTEXT2
