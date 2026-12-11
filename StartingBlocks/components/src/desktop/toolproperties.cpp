/////////////////////////////////////////////////////////////////////////////
// Name:        toolproperties.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/01/03 08:02:49
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/valgen.h"

#include "desktop/toolproperties.h"
#include "thumbnail/cachedimagebrowser.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxToolPropertiesDialog type definition
 */

IMPLEMENT_CLASS( wxToolPropertiesDialog, wxDialog )

/*!
 * wxToolPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxToolPropertiesDialog, wxDialog )

////@begin wxToolPropertiesDialog event table entries
    EVT_BUTTON( ID_TOOL_PROPERTIES_LOCATION_BROWSE, wxToolPropertiesDialog::OnToolPropertiesLocationBrowseClick )
    EVT_BUTTON( ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE, wxToolPropertiesDialog::OnToolPropertiesLargeIconBrowseClick )
#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_OK, wxToolPropertiesDialog::OnOkClick )
#endif

#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_HELP, wxToolPropertiesDialog::OnHelpClick )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_HELP, wxToolPropertiesDialog::OnHelpClick )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_OK, wxToolPropertiesDialog::OnOkClick )
#endif

////@end wxToolPropertiesDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxToolPropertiesDialog::sm_uiCustomization = NULL;
long wxToolPropertiesDialog::sm_helpId = -1;

/*!
 * wxToolPropertiesDialog constructors
 */

wxToolPropertiesDialog::wxToolPropertiesDialog( )
{
}

wxToolPropertiesDialog::wxToolPropertiesDialog( wxTool* tool, wxImageBrowserSettings* imageBrowserSettings, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(tool, imageBrowserSettings, parent, id, caption, pos, size, style);
}

/*!
 * wcToolPropertiesDialog creator
 */

bool wxToolPropertiesDialog::Create( wxTool* tool, wxImageBrowserSettings* imageBrowserSettings, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

    m_tool = tool;
    m_imageBrowserSettings = imageBrowserSettings;

////@begin wxToolPropertiesDialog member initialisation
    m_title = NULL;
    m_location = NULL;
    m_description = NULL;
    m_largeIconLocation = NULL;
    m_showInCafe = NULL;
////@end wxToolPropertiesDialog member initialisation

////@begin wxToolPropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxToolPropertiesDialog creation
    return TRUE;
}

/*!
 * Control creation for wcToolPropertiesDialog
 */

void wxToolPropertiesDialog::CreateControls()
{    
////@begin wxToolPropertiesDialog content construction
    wxToolPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Tool Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_title = new wxTextCtrl( itemDialog1, ID_TOOL_PROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_title->SetHelpText(_("Give the tool a helpful, unique title."));
    if (wxToolPropertiesDialog::ShowToolTips())
        m_title->SetToolTip(_("Give the tool a helpful, unique title."));
    itemBoxSizer3->Add(m_title, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Location:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer8, 0, wxGROW, 5);

    m_location = new wxTextCtrl( itemDialog1, ID_TOOL_PROPERTIES_LOCATION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_location->SetHelpText(_("The location of the application."));
    if (wxToolPropertiesDialog::ShowToolTips())
        m_location->SetToolTip(_("The location of the application."));
    itemBoxSizer8->Add(m_location, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_TOOL_PROPERTIES_LOCATION_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to browse for an application."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Click to browse for an application."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_description = new wxTextCtrl( itemDialog1, ID_TOOL_PROPERTIES_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(400, 70), wxTE_MULTILINE|wxTE_RICH );
    m_description->SetHelpText(_("A description, optionally with HTML tags."));
    if (wxToolPropertiesDialog::ShowToolTips())
        m_description->SetToolTip(_("A description, optionally with HTML tags."));
    itemBoxSizer3->Add(m_description, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Icon:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer14, 0, wxGROW, 5);

    m_largeIconLocation = new wxTextCtrl( itemDialog1, ID_TOOL_PROPERTIES_LARGE_ICON, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_largeIconLocation->SetHelpText(_("The location of an image about 100 pixels wide."));
    if (wxToolPropertiesDialog::ShowToolTips())
        m_largeIconLocation->SetToolTip(_("The location of an image about 100 pixels wide."));
    itemBoxSizer14->Add(m_largeIconLocation, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton16 = new wxButton( itemDialog1, ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Click to browse for a large icon."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Click to browse for a large icon."));
    itemBoxSizer14->Add(itemButton16, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer17, 0, wxGROW|wxALL, 5);

    m_showInCafe = new wxCheckBox( itemDialog1, ID_TOOL_PROPERTIES_SHOW_IN_MENU, _("&Show on Desktop"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    m_showInCafe->SetValue(false);
    m_showInCafe->SetHelpText(_("Check to show the tool on the desktop."));
    if (wxToolPropertiesDialog::ShowToolTips())
        m_showInCafe->SetToolTip(_("Check to show the tool on the desktop."));
    itemBoxSizer17->Add(m_showInCafe, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#if defined(__WXMSW__) || defined(__WXGTK__)
    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer19, 0, wxGROW, 5);

    itemBoxSizer19->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetDefault();
    itemButton21->SetHelpText(_("Click to confirm your changes."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Click to confirm your changes."));
    itemBoxSizer19->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton22 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Click to cancel your changes."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Click to cancel your changes."));
    itemBoxSizer19->Add(itemButton22, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton23 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton23->SetHelpText(_("Click to get more help on this dialog."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Click to get more help on this dialog."));
    itemBoxSizer19->Add(itemButton23, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

#if defined(__WXMAC__)
    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer24, 0, wxGROW, 5);

    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Click to get more help on this dialog."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Click to get more help on this dialog."));
    itemBoxSizer24->Add(itemButton25, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer24->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton27 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetHelpText(_("Click to cancel your changes."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Click to cancel your changes."));
    itemBoxSizer24->Add(itemButton27, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton28 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton28->SetDefault();
    itemButton28->SetHelpText(_("Click to confirm your changes."));
    if (wxToolPropertiesDialog::ShowToolTips())
        itemButton28->SetToolTip(_("Click to confirm your changes."));
    itemBoxSizer24->Add(itemButton28, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

////@end wxToolPropertiesDialog content construction


    // Add validators
    m_title->SetValidator(wxGenericValidator(& m_tool->m_title));
    m_location->SetValidator(wxGenericValidator(& m_tool->m_location));
    m_description->SetValidator(wxGenericValidator(& m_tool->m_description));
//    m_smallIconLocation->SetValidator(wxGenericValidator(& m_tool->m_smallIconLocation));
    m_largeIconLocation->SetValidator(wxGenericValidator(& m_tool->m_largeIconLocation));
    m_showInCafe->SetValidator(wxGenericValidator(& m_tool->m_showInCafe));
//    m_showInToolBar->SetValidator(wxGenericValidator(& m_tool->m_showInToolBar));

    m_title->SetFocus();
}

/*!
 * Should we show tooltips?
 */

bool wxToolPropertiesDialog::ShowToolTips()
{
    if (sm_uiCustomization)
        return sm_uiCustomization->UseToolTips();
    else
        return true;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxToolPropertiesDialog::OnOkClick( wxCommandEvent& event )
{
    // Do some checking

    if (!TransferDataFromWindow())
        return;

    if (m_title->GetValue().IsEmpty())
    {
        if (m_location->GetValue().IsEmpty())
        {
            wxMessageBox(_("Please enter a title."), _("Tool Properties"), wxICON_INFORMATION|wxOK, this);
            return;
        }
        else
        {
            wxString location = wxFileNameFromPath(m_location->GetValue());
            if (location.IsEmpty())
                location = m_location->GetValue();

            m_title->SetValue(location);
            m_tool->m_title = location;
        }
    }

    if (m_location->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a location."), _("Tool Properties"), wxICON_INFORMATION|wxOK, this);
        return;
    }

    if (m_tool->m_untranslatedLocation.IsEmpty())
        m_tool->m_untranslatedLocation = m_tool->m_location;


#if 0
    if (m_description->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a description."), _("Tool Properties"), wxICON_INFORMATION|wxOK, this);
        return;
    }
#endif

    // Close the dialog
    event.Skip();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LOCATION_BROWSE
 */

void wxToolPropertiesDialog::OnToolPropertiesLocationBrowseClick( wxCommandEvent& event )
{
    wxString filename = m_location->GetValue();

#ifdef __WXMSW__
    wxString filter = _("Program files (*.exe)|*.exe|All files (*.*)|*.*");
#else
    wxString filter = _("All files (*)|*");
#endif

    wxFileDialog dialog(this,
                _("Choose an application or document"),
                wxPathOnly(filename),
                wxFileNameFromPath(filename),
                filter,
                wxFD_OPEN);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString newFilename = dialog.GetPath();

        m_location->SetValue(newFilename);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LARGE_ICON_BROWSE
 */

void wxToolPropertiesDialog::OnToolPropertiesLargeIconBrowseClick( wxCommandEvent& event )
{
    wxString defaultFilename = m_largeIconLocation->GetValue();
    
    // Mac can't cope with complex filespec
    // HOWEVER, wildcard isn't used here...
#if 0
#ifdef __WXMAC__
    wxString wildcard = wxT("JPEG files (*.jpg)|*.jpg|PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|BMP files (*.bmp)|*.bmp|All files (*.*)|*.*");
#else
    wxString wildcard = wxT("JPEG files (*.jpg)|*.jp*|PNG files (*.png)|*.png|GIF files (*.gif)|*.gif|BMP files (*.bmp)|*.bmp|All files (*.*)|*.*");
#endif
#endif

    wxString browserPath = m_imageBrowserSettings->GetImageDir();
    wxRect rect = m_imageBrowserSettings->GetImageBrowserRect();

    wxCachedImageBrowserDialog dlg;
    dlg.SetSashSize(m_imageBrowserSettings->GetImageBrowserSashSize());
    dlg.Create(m_imageBrowserSettings->GetImageCache(), this, wxID_ANY, _("Select Picture"), rect.GetPosition(), rect.GetSize());
    if (!defaultFilename.IsEmpty())
        dlg.SetSelection(defaultFilename);
    else
        dlg.SetSelection(browserPath);

    bool success = (dlg.ShowModal() == wxID_OK);

    if (success)
    {
        browserPath = dlg.GetSelection();
        wxString sel = dlg.GetSelection();
        m_largeIconLocation->SetValue(sel);
    }
    dlg.StoreSettings(* m_imageBrowserSettings);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxToolPropertiesDialog::OnHelpClick( wxCommandEvent& event )
{
    if (sm_helpId != -1)
        sm_uiCustomization->ShowHelp(sm_helpId, this);
}

/*!
 * Get bitmap resources
 */

wxBitmap wxToolPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxToolPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxToolPropertiesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxToolPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxToolPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxToolPropertiesDialog icon retrieval
}
