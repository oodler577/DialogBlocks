/////////////////////////////////////////////////////////////////////////////
// Name:        wbformattingsettings.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     8/13/2006 10:09:05 AM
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
#include "dialogblocks.h"

#include "wbformattingsettings.h"

////@begin XPM images
////@end XPM images

/*!
 * wbFormattingSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbFormattingSettingsPage, pmSettingsPage )

/*!
 * wbFormattingSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbFormattingSettingsPage, pmSettingsPage )

    EVT_UPDATE_UI(ID_FORMATTING_SETTINGS_STATIC, wbFormattingSettingsPage::OnUpdateIfProjectPresent)

////@begin wbFormattingSettingsPage event table entries
    EVT_UPDATE_UI( ID_FORMATTING_SETTINGS_INDENT_SIZE, wbFormattingSettingsPage::OnFormattingSettingsIndentSizeUpdate )

    EVT_UPDATE_UI( ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS, wbFormattingSettingsPage::OnFormattingSettingsUseTabForIndentsUpdate )

////@end wbFormattingSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbFormattingSettingsPage constructors
 */

wbFormattingSettingsPage::wbFormattingSettingsPage( )
{
}

wbFormattingSettingsPage::wbFormattingSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbFormattingSettingsPage creator
 */

bool wbFormattingSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbFormattingSettingsPage member initialisation
////@end wbFormattingSettingsPage member initialisation

//// @begin wbFormattingSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbFormattingSettingsPage creation
    return true;
}

/*!
 * Control creation for wbFormattingSettingsPage
 */

void wbFormattingSettingsPage::CreateControls()
{    
////@begin wbFormattingSettingsPage content construction
    wbFormattingSettingsPage* itempmSettingsPage1 = this;

    this->SetHelpText(_("This dialog controls aspects of generated code formatting."));
    if (ShowToolTips())
        this->SetToolTip(_("This dialog controls aspects of generated code formatting."));
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Code formatting settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer5, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer6, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itempmSettingsPage1, ID_FORMATTING_SETTINGS_STATIC, _("&Indent size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxSpinCtrl* itemSpinCtrl8 = new wxSpinCtrl( itempmSettingsPage1, ID_FORMATTING_SETTINGS_INDENT_SIZE, _T("0"), wxDefaultPosition, wxSize(80, -1), wxSP_ARROW_KEYS, 0, 100, 0 );
    itemSpinCtrl8->SetHelpText(_("Specifies the number of spaces for an indent."));
    if (wbFormattingSettingsPage::ShowToolTips())
        itemSpinCtrl8->SetToolTip(_("Specifies the number of spaces for an indent."));
    itemBoxSizer6->Add(itemSpinCtrl8, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    itemBoxSizer5->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox10 = new wxCheckBox( itempmSettingsPage1, ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS, _("&Use tabs for indents"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox10->SetValue(false);
    itemCheckBox10->SetHelpText(_("Check to use tabs instead of spaces in generated code."));
    if (wbFormattingSettingsPage::ShowToolTips())
        itemCheckBox10->SetToolTip(_("Check to use tabs instead of spaces in generated code."));
    itemBoxSizer5->Add(itemCheckBox10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemStaticBoxSizer4->Add(itemBoxSizer11, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itempmSettingsPage1, ID_FORMATTING_SETTINGS_STATIC, _("&Whitespace after function return type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl13 = new wxTextCtrl( itempmSettingsPage1, ID_FORMATTING_SETTINGS_FUNCTION_TYPE_WHITESPACE, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    if (wbFormattingSettingsPage::ShowToolTips())
        itemTextCtrl13->SetToolTip(_("The text (usually a space) following the return type in a C++ function definition. Use \t for tabs."));
    itemBoxSizer11->Add(itemTextCtrl13, 0, wxGROW|wxALL, 5);

////@end wbFormattingSettingsPage content construction
    // These are project-wide settings
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (clientData)
    {
        FindWindow( ID_FORMATTING_SETTINGS_INDENT_SIZE )->SetValidator(
            wxGenericValidator(& clientData->m_indentSize));

        FindWindow( ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS )->SetValidator(
            wxGenericValidator(& clientData->m_useTabs));

        FindWindow( ID_FORMATTING_SETTINGS_FUNCTION_TYPE_WHITESPACE )->SetValidator(
            wxGenericValidator(& clientData->m_whiteSpaceAfterReturnType));
    }
}

/*!
 * Should we show tooltips?
 */

bool wbFormattingSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbFormattingSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbFormattingSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbFormattingSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbFormattingSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbFormattingSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbFormattingSettingsPage icon retrieval
}

void wbFormattingSettingsPage::OnUpdateIfProjectPresent(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(selProject != NULL);
}

wbDialogModuleClientData* wbFormattingSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}

bool wbFormattingSettingsPage::TransferDataFromWindow()
{
    if (!pmSettingsPage::TransferDataFromWindow())
        return false;

    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
    {
        project->SetModified(TRUE);
    }

    return true;
}

bool wbFormattingSettingsPage::TransferDataToWindow()
{
    return pmSettingsPage::TransferDataToWindow();

}

/*!
 * wxEVT_UPDATE_UI event handler for ID_FORMATTING_SETINGS_INDENT_SIZE
 */

void wbFormattingSettingsPage::OnFormattingSettingsIndentSizeUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FORMATTING_SETTINGS_USE_TAB_FOR_INDENTS
 */

void wbFormattingSettingsPage::OnFormattingSettingsUseTabForIndentsUpdate( wxUpdateUIEvent& event )
{
    OnUpdateIfProjectPresent(event);
}


