/////////////////////////////////////////////////////////////////////////////
// Name:        wbhelpsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/17/04 08:23:40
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

#include "wbhelpsettingspage.h"

////@begin XPM images
////@end XPM images

/*!
 * wbHelpSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbHelpSettingsPage, pmSettingsPage )

/*!
 * wbHelpSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbHelpSettingsPage, pmSettingsPage )

////@begin wbHelpSettingsPage event table entries
    EVT_BUTTON( ID_HELP_SETTINGS_WXWIDGETS_HELP_BROWSE, wbHelpSettingsPage::OnHelpSettingsWxwidgetsHelpBrowseClick )

////@end wbHelpSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbHelpSettingsPage constructors
 */

wbHelpSettingsPage::wbHelpSettingsPage( )
{
}

wbHelpSettingsPage::wbHelpSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbHelpSettingsPage creator
 */

bool wbHelpSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbHelpSettingsPage member initialisation
////@end wbHelpSettingsPage member initialisation

//// @begin wbHelpSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbHelpSettingsPage creation
    return TRUE;
}

/*!
 * Control creation for wbHelpSettingsPage
 */

void wbHelpSettingsPage::CreateControls()
{    
////@begin wbHelpSettingsPage content construction
    wbHelpSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Help settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 0, wxGROW|wxALL, 5);

    wxCheckBox* itemCheckBox5 = new wxCheckBox( itempmSettingsPage1, ID_HELP_SETTINGS_USE_TOOLTIPS, _("&Use tooltips"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox5->SetValue(false);
    itemCheckBox5->SetHelpText(_("If checked, DialogBlocks will show tooltips when hovering over controls."));
    if (wbHelpSettingsPage::ShowToolTips())
        itemCheckBox5->SetToolTip(_("If checked, DialogBlocks will show tooltips when hovering over controls."));
    itemStaticBoxSizer4->Add(itemCheckBox5, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox6 = new wxCheckBox( itempmSettingsPage1, ID_HELP_SETTINGS_LOAD_HELP_ON_DEMAND, _("&Load help on demand"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox6->SetValue(false);
    itemCheckBox6->SetHelpText(_("If checked, DialogBlocks will load help files only when needed."));
    if (wbHelpSettingsPage::ShowToolTips())
        itemCheckBox6->SetToolTip(_("If checked, DialogBlocks will load help files only when needed."));
    itemStaticBoxSizer4->Add(itemCheckBox6, 0, wxALIGN_LEFT|wxALL, 5);

#if defined(__NONE__)
    wxCheckBox* itemCheckBox7 = new wxCheckBox( itempmSettingsPage1, ID_HELP_SETTINGS_USE_WEB_BROWSER, _("Use &embedded web browser in support tab"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox7->SetValue(false);
    itemCheckBox7->SetHelpText(_("Restart the application for this setting to take effect."));
    if (wbHelpSettingsPage::ShowToolTips())
        itemCheckBox7->SetToolTip(_("Restart the application for this setting to take effect."));
    itemStaticBoxSizer4->Add(itemCheckBox7, 0, wxALIGN_LEFT|wxALL, 5);

#endif

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("wxWidgets help &file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer10, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl11 = new wxTextCtrl( itempmSettingsPage1, ID_HELP_SETTINGS_WXWIDGETS_HELP, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl11->SetHelpText(_("The wxWidgets help file to load. Can be relative to the DialogBlocks installation."));
    if (wbHelpSettingsPage::ShowToolTips())
        itemTextCtrl11->SetToolTip(_("The wxWidgets help file to load. Can be relative to the DialogBlocks installation."));
    itemBoxSizer10->Add(itemTextCtrl11, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton12 = new wxButton( itempmSettingsPage1, ID_HELP_SETTINGS_WXWIDGETS_HELP_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Click to browse for the wxWidgets help file to use."));
    if (wbHelpSettingsPage::ShowToolTips())
        itemButton12->SetToolTip(_("Click to browse for the wxWidgets help file to use."));
    itemBoxSizer10->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Extra help files:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl14 = new wxTextCtrl( itempmSettingsPage1, ID_HELP_SETTINGS_EXTRA_FILES, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemTextCtrl14, 0, wxGROW|wxALL, 5);

////@end wbHelpSettingsPage content construction

    wxConfigBase* c = pmGetProjectManager().GetConfig();

    FindWindow( ID_HELP_SETTINGS_USE_TOOLTIPS )->SetValidator(
            wxConfigValidator(_T("General/UseToolTips"), wxVAL_BOOL, c));

    FindWindow( ID_HELP_SETTINGS_WXWIDGETS_HELP )->SetValidator(
            wxConfigValidator(_T("Files/FrameworkHelpFile"), wxVAL_STRING, c));

    FindWindow( ID_HELP_SETTINGS_EXTRA_FILES )->SetValidator(
            wxConfigValidator(_T("Files/ExtraHelpFiles"), wxVAL_STRING, c));

    FindWindow( ID_HELP_SETTINGS_LOAD_HELP_ON_DEMAND )->SetValidator(
            wxConfigValidator(_T("General/LoadHelpOnDemand"), wxVAL_BOOL, c));

#if wbUSE_SUPPORT_WINDOW
    FindWindow( ID_HELP_SETTINGS_USE_WEB_BROWSER )->SetValidator(
            wxConfigValidator(_T("General/UseWebBrowser"), wxVAL_BOOL, c));
#endif
}

/*!
 * Should we show tooltips?
 */

bool wbHelpSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbHelpSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbHelpSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbHelpSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbHelpSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbHelpSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbHelpSettingsPage icon retrieval
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_HELP_SETTINGS_WXWIDGETS_HELP_BROWSE
 */

void wbHelpSettingsPage::OnHelpSettingsWxwidgetsHelpBrowseClick( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_HELP_SETTINGS_WXWIDGETS_HELP );

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    // Need to translate from relative to absolute path
    if (!filename.IsEmpty())
    {
        if (!wxIsAbsolutePath(filename))
        {
            filename = wxGetApp().GetAppDir() + wxFILE_SEP_PATH + filename;
            wxFileName fn(filename);
            fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
            filename = fn.GetFullPath();
        }
        file = wxFileNameFromPath(filename);
        path = wxPathOnly(filename);
    }

    wxString filter = wxT("HTB files (*.htb)|*.htb");

    wxFileDialog dialog(GetParent(),
                _("Choose a help file"),
                path,
                file,
                filter,
                wxFD_OPEN);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        // wxFileName::MakeRelativeTo doesn't seem to work properly,
        // so do it ourselves.
        if (filename.Mid(0, wxGetApp().GetAppDir().Length()) == wxGetApp().GetAppDir())
            filename = filename.Mid(wxGetApp().GetAppDir().Length() + 1);

        textCtrl->SetValue(filename);
    }

}


