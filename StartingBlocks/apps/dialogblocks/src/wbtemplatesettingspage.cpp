/////////////////////////////////////////////////////////////////////////////
// Name:        wbtemplatesettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     08/22/04 16:41:27
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "wbmodule.h"
#include "wbutils.h"

#include "wbtemplatesettingspage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbTemplateSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbTemplateSettingsPage, pmSettingsPage )

/*!
 * wbTemplateSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbTemplateSettingsPage, pmSettingsPage )

////@begin wbTemplateSettingsPage event table entries
    EVT_UPDATE_UI( ID_TEMPLATE_SETTINGS_STATIC, wbTemplateSettingsPage::OnTemplateSettingsStaticUpdate )

    EVT_CHOICE( ID_TEMPLATE_SETTINGS_CHOICE, wbTemplateSettingsPage::OnTemplateSettingsChoiceSelected )
    EVT_UPDATE_UI( ID_TEMPLATE_SETTINGS_CHOICE, wbTemplateSettingsPage::OnTemplateSettingsChoiceUpdate )

    EVT_UPDATE_UI( ID_TEMPLATE_SETTINGS_TEMPLATE, wbTemplateSettingsPage::OnTemplateSettingsTemplateUpdate )

    EVT_UPDATE_UI( ID_TEMPLATE_SETTINGS_KEYWORDS, wbTemplateSettingsPage::OnTemplateSettingsKeywordsUpdate )

    EVT_BUTTON( ID_TEMPLATE_SETTINGS_INSERT_KEYWORD, wbTemplateSettingsPage::OnTemplateSettingsInsertKeywordClick )
    EVT_UPDATE_UI( ID_TEMPLATE_SETTINGS_INSERT_KEYWORD, wbTemplateSettingsPage::OnTemplateSettingsInsertKeywordUpdate )

////@end wbTemplateSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbTemplateSettingsPage constructors
 */

wbTemplateSettingsPage::wbTemplateSettingsPage( )
{
    m_currentTemplate = wbTEMPLATE_CPP_HEADER_COMMENT;
}

wbTemplateSettingsPage::wbTemplateSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_currentTemplate = wbTEMPLATE_CPP_HEADER_COMMENT;
    Create(parent, id, pos, size, style);
}

/*!
 * wbTemplateSettingsPage creator
 */

bool wbTemplateSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbTemplateSettingsPage member initialisation
////@end wbTemplateSettingsPage member initialisation

//// @begin wbTemplateSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbTemplateSettingsPage creation

    SetHelpText(_("This dialog allows you to edit boiler-plate templates."));
    return TRUE;
}

/*!
 * Control creation for wbTemplateSettingsPage
 */

void wbTemplateSettingsPage::CreateControls()
{
    // NB: spaces introduced to stop this being regenerated, since we have
    // changed some _() -> wxT()

//// @begin wbTemplateSettingsPage content construction

    wbTemplateSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);
    itempmSettingsPage1->SetAutoLayout(TRUE);
    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);
    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Templates"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);
    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_STATIC, _("&Template:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP|wxADJUST_MINSIZE, 5);

    wxString itemChoice6Strings[] = {
        _("C++ header file comment"),
        _("C++ implementation file comment"),
        _("C++ symbols file comment"),
        _("C++ header file preamble"),
        _("C++ implementation file preamble"),
        _("C++ function declaration comment"),
        _("C++ function implementation comment")
    };
    wxChoice* itemChoice6 = new wxChoice( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_CHOICE, wxDefaultPosition, wxDefaultSize, 7, itemChoice6Strings, 0 );
    itemChoice6->SetStringSelection(_("C++ header file comment"));
    itemChoice6->SetHelpText(_("Select a template to edit."));
    if (ShowToolTips())
        itemChoice6->SetToolTip(_("Select a template to edit."));
    itemStaticBoxSizer4->Add(itemChoice6, 0, wxGROW|wxALL, 5);

    wxTextCtrl* itemTextCtrl7 = new wxTextCtrl( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_TEMPLATE, _T(""), wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE|wxTE_RICH );
    itemTextCtrl7->SetHelpText(_("Edit the current template here."));
    if (ShowToolTips())
        itemTextCtrl7->SetToolTip(_("Edit the current template here."));
    itemStaticBoxSizer4->Add(itemTextCtrl7, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_STATIC, _("&Keywords:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP|wxADJUST_MINSIZE, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer9, 0, wxGROW, 5);
    wxString itemChoice10Strings[] = {
        wxT("%DATE%"),
        wxT("%HEADER-FILENAME%"),
        wxT("%SOURCE-FILENAME%"),
        wxT("%SYMBOLS-FILENAME%"),
        wxT("%AUTHOR%"),
        wxT("%COPYRIGHT%"),
        wxT("%BODY%")
    };
    wxChoice* itemChoice10 = new wxChoice( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_KEYWORDS, wxDefaultPosition, wxDefaultSize, 7, itemChoice10Strings, 0 );
    itemChoice10->SetStringSelection(_("%DATE%"));
    itemChoice10->SetHelpText(_("Choose a keyword to insert."));
    if (ShowToolTips())
        itemChoice10->SetToolTip(_("Choose a keyword to insert."));
    itemBoxSizer9->Add(itemChoice10, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton11 = new wxButton( itempmSettingsPage1, ID_TEMPLATE_SETTINGS_INSERT_KEYWORD, _("&Insert"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Click to insert the selected keyword at the current insertion point."));
    if (ShowToolTips())
        itemButton11->SetToolTip(_("Click to insert the selected keyword at the current insertion point."));
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

//// @end wbTemplateSettingsPage content construction

    SetValidators();
}

/*!
 * Should we show tooltips?
 */

bool wbTemplateSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbTemplateSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbTemplateSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbTemplateSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbTemplateSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbTemplateSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbTemplateSettingsPage icon retrieval
}
/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEMPLATE_SETTINGS_CHOICE
 */

void wbTemplateSettingsPage::OnTemplateSettingsChoiceSelected( wxCommandEvent& event )
{
    TransferDataFromWindow();

    m_currentTemplate = event.GetSelection();
    SetValidators();

    TransferDataToWindow();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_CHOICE
 */

void wbTemplateSettingsPage::OnTemplateSettingsChoiceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetProjectClientData() != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_TEMPLATE
 */

void wbTemplateSettingsPage::OnTemplateSettingsTemplateUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetProjectClientData() != NULL);
}

/// Sets the validators according to the current template setting
void wbTemplateSettingsPage::SetValidators()
{
    wbDialogModuleClientData* clientData = GetProjectClientData();

    if (clientData)
    {
        wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_TEMPLATE_SETTINGS_TEMPLATE);
        if (m_currentTemplate == wbTEMPLATE_CPP_HEADER_COMMENT)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppHeaderComment));
        else if (m_currentTemplate == wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppImplementationComment));
        else if (m_currentTemplate == wbTEMPLATE_CPP_SYMBOLS_FILE_COMMENT)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppSymbolsFileComment));
        else if (m_currentTemplate == wbTEMPLATE_CPP_HEADER_PREAMBLE)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppHeaderPreamble));
        else if (m_currentTemplate == wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppImplementationPreamble));
        else if (m_currentTemplate == wbTEMPLATE_CPP_FUNCTION_DECLARATION_COMMENT)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppFunctionDeclarationComment));
        else if (m_currentTemplate == wbTEMPLATE_CPP_FUNCTION_IMPLEMENTATION_COMMENT)
            textCtrl->SetValidator(wxGenericValidator(& clientData->m_cppFunctionImplementationComment));
    }
}

wbDialogModuleClientData* wbTemplateSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}



/*!
 * wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_STATIC
 */

void wbTemplateSettingsPage::OnTemplateSettingsStaticUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetProjectClientData() != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_KEYWORDS
 */

void wbTemplateSettingsPage::OnTemplateSettingsKeywordsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetProjectClientData() != NULL);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEMPLATE_SETTINGS_INSERT_KEYWORD
 */

void wbTemplateSettingsPage::OnTemplateSettingsInsertKeywordClick( wxCommandEvent& event )
{
    wxChoice* keywordsChoice = (wxChoice*) FindWindow(ID_TEMPLATE_SETTINGS_KEYWORDS);
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_TEMPLATE_SETTINGS_TEMPLATE);

    if (keywordsChoice->GetSelection() != -1)
    {
        textCtrl->WriteText(keywordsChoice->GetStringSelection());
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_INSERT_KEYWORD
 */

void wbTemplateSettingsPage::OnTemplateSettingsInsertKeywordUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetProjectClientData() != NULL);
}

bool wbTemplateSettingsPage::TransferDataFromWindow()
{    
    wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();

    wxString str1, str2, str3, str4, str5, str6, str7;

    if (clientData)
    {
        str1 = clientData->m_cppHeaderComment;
        str2 = clientData->m_cppImplementationComment;
        str3 = clientData->m_cppSymbolsFileComment;
        str4 = clientData->m_cppHeaderPreamble;
        str5 = clientData->m_cppImplementationPreamble;
        str6 = clientData->m_cppFunctionDeclarationComment;
        str7 = clientData->m_cppFunctionImplementationComment;
    }

    pmSettingsPage::TransferDataFromWindow();

    // If something changed, mark the project as modified
    if (clientData && project)
    {

        if (str1 != clientData->m_cppHeaderComment ||
            str2 != clientData->m_cppImplementationComment ||
            str3 != clientData->m_cppSymbolsFileComment ||
            str4 != clientData->m_cppHeaderPreamble ||
            str5 != clientData->m_cppImplementationPreamble ||
            str6 != clientData->m_cppFunctionDeclarationComment ||
            str7 != clientData->m_cppFunctionImplementationComment)
        {
            project->SetModified(true);
        }
    }

    return true;
}
