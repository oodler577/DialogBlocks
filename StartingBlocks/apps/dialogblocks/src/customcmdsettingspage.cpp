/////////////////////////////////////////////////////////////////////////////
// Name:        customcmdsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/05 14:14:33
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "symbols.h"

////@end includes
#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"

#if wbUSE_CUSTOM_COMMANDS

#include "dialogblocks.h"
#include "wbutils.h"

#include "customcmdsettingspage.h"
#include "customcmddlg.h"

////@begin XPM images
////@end XPM images

/*!
 * wbCustomCommandSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbCustomCommandSettingsPage, pmSettingsPage )

/*!
 * wbCustomCommandSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbCustomCommandSettingsPage, pmSettingsPage )

////@begin wbCustomCommandSettingsPage event table entries
    EVT_UPDATE_UI( wxID_STATIC, wbCustomCommandSettingsPage::OnStaticUpdate )

    EVT_LISTBOX( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS, wbCustomCommandSettingsPage::OnCustomCommandSettingsDefinitionsSelected )
    EVT_UPDATE_UI( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS, wbCustomCommandSettingsPage::OnCustomCommandSettingsDefinitionsUpdate )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_ADD, wbCustomCommandSettingsPage::OnCustomCommandSettingsAddClick )
    EVT_UPDATE_UI( ID_CUSTOM_COMMAND_SETTINGS_ADD, wbCustomCommandSettingsPage::OnCustomCommandSettingsAddUpdate )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_EDIT, wbCustomCommandSettingsPage::OnCustomCommandSettingsEditClick )
    EVT_UPDATE_UI( ID_CUSTOM_COMMAND_SETTINGS_EDIT, wbCustomCommandSettingsPage::OnCustomCommandSettingsEditUpdate )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_DELETE, wbCustomCommandSettingsPage::OnCustomCommandSettingsDeleteClick )
    EVT_UPDATE_UI( ID_CUSTOM_COMMAND_SETTINGS_DELETE, wbCustomCommandSettingsPage::OnCustomCommandSettingsDeleteUpdate )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_RENAME, wbCustomCommandSettingsPage::OnCustomCommandSettingsRenameClick )
    EVT_UPDATE_UI( ID_CUSTOM_COMMAND_SETTINGS_RENAME, wbCustomCommandSettingsPage::OnCustomCommandSettingsRenameUpdate )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_LOAD, wbCustomCommandSettingsPage::OnCustomCommandSettingsLoadClick )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_MERGE, wbCustomCommandSettingsPage::OnCustomCommandSettingsMergeClick )

    EVT_BUTTON( ID_CUSTOM_COMMAND_SETTINGS_SAVEAS, wbCustomCommandSettingsPage::OnCustomCommandSettingsSaveasClick )

////@end wbCustomCommandSettingsPage event table entries

END_EVENT_TABLE()

/*!
 * wbCustomCommandSettingsPage constructors
 */

wbCustomCommandSettingsPage::wbCustomCommandSettingsPage( )
{
}

wbCustomCommandSettingsPage::wbCustomCommandSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Create(parent, id, pos, size, style);
}

/*!
 * wbCustomCommandSettingsPage creator
 */

bool wbCustomCommandSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    // This might get a bit time-intensive for a big list of definitions.
    m_definitions = wxGetApp().GetCustomCommandDefinitions();

////@begin wbCustomCommandSettingsPage member initialisation
////@end wbCustomCommandSettingsPage member initialisation

//// @begin wbCustomCommandSettingsPage creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
//// @end wbCustomCommandSettingsPage creation
    return true;
}

/*!
 * Control creation for wbCustomCommandSettingsPage
 */

void wbCustomCommandSettingsPage::CreateControls()
{    
////@begin wbCustomCommandSettingsPage content construction
    wbCustomCommandSettingsPage* itempmSettingsPage1 = this;

    this->SetHelpText(_("Edit your custom command definitions here."));
    if (ShowToolTips())
        this->SetToolTip(_("Edit your custom command definitions here."));
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("Custom command definitions"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Command definitions:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer6, 1, wxGROW, 5);

    wxArrayString itemListBox7Strings;
    wxListBox* itemListBox7 = new wxListBox( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS, wxDefaultPosition, wxSize(200, -1), itemListBox7Strings, wxLB_SINGLE|wxLB_SORT );
    itemListBox7->SetHelpText(_("The currently defined custom command definitions."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemListBox7->SetToolTip(_("The currently defined custom command definitions."));
    itemBoxSizer6->Add(itemListBox7, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer8, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxButton* itemButton9 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_ADD, _("&Add..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to add a new custom command definition."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton9->SetToolTip(_("Click to add a new custom command definition."));
    itemBoxSizer8->Add(itemButton9, 0, wxGROW|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_EDIT, _("&Edit..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to edit the selected custom command definition."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton10->SetToolTip(_("Click to edit the selected custom command definition."));
    itemBoxSizer8->Add(itemButton10, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton11 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_DELETE, _("&Delete..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Click to delete the selected custom command definition."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton11->SetToolTip(_("Click to delete the selected custom command definition."));
    itemBoxSizer8->Add(itemButton11, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton12 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_RENAME, _("&Rename..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Click to rename the selected custom command definition."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton12->SetToolTip(_("Click to rename the selected custom command definition."));
    itemBoxSizer8->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wbHtmlWindow* itemHtmlWindow14 = new wbHtmlWindow( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION, wxDefaultPosition, wxSize(200, 60), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    itemStaticBoxSizer4->Add(itemHtmlWindow14, 0, wxGROW|wxALL, 5);

    itemStaticBoxSizer4->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText16 = new wxStaticText( itempmSettingsPage1, wxID_STATIC, _("Definitions &filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticBoxSizer4->Add(itemStaticText16, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl17 = new wxTextCtrl( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl17->SetHelpText(_("The current custom command definitions filename."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemTextCtrl17->SetToolTip(_("The current custom command definitions filename."));
    itemStaticBoxSizer4->Add(itemTextCtrl17, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemStaticBoxSizer4->Add(itemBoxSizer18, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxButton* itemButton19 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_LOAD, _("&Load..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Click to load a custom command definitions file."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton19->SetToolTip(_("Click to load a custom command definitions file."));
    itemBoxSizer18->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton20 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_MERGE, _("&Merge..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Click to merge a different custom command definitions file with the current one."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton20->SetToolTip(_("Click to merge a different custom command definitions file with the current one."));
    itemBoxSizer18->Add(itemButton20, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itempmSettingsPage1, ID_CUSTOM_COMMAND_SETTINGS_SAVEAS, _("&Save As..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Click to save this custom command definitions file under a new name."));
    if (wbCustomCommandSettingsPage::ShowToolTips())
        itemButton21->SetToolTip(_("Click to save this custom command definitions file under a new name."));
    itemBoxSizer18->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Set validators
    itemTextCtrl17->SetValidator( wxGenericValidator(& wxGetApp().m_customCommandDefinitionsFilename) );
////@end wbCustomCommandSettingsPage content construction

    FillCommandList();
}

/// Fills the listbox
void wbCustomCommandSettingsPage::FillCommandList()
{
    wxListBox* listBox = (wxListBox*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS );
    listBox->Clear();
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        wbCustomCommandDefinition* def = m_definitions.GetDefinition(i);
        listBox->Append(def->m_name);
    }

    if (listBox->GetCount() > 0)
    {
        listBox->SetSelection(0);
    }
    wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION);
    wbCustomCommandDefinition* def = GetSelection();
    if (def)
        htmlWindow->SetPage(MakeHtml(def->m_description));
    else
        htmlWindow->SetPage(MakeHtml(wxEmptyString));
}

/// Get the selected definition
wbCustomCommandDefinition* wbCustomCommandSettingsPage::GetSelection()
{
    wxListBox* listBox = (wxListBox*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS );
    if (listBox->GetSelection() > -1)
    {
        wxString str = listBox->GetStringSelection();
        wbCustomCommandDefinition* def = m_definitions.FindDefinition(str);
        return def;
    }
    return NULL;
}

/// Make a suitable HTML page out of the string
wxString wbCustomCommandSettingsPage::MakeHtml(const wxString str)
{
    wxString bodyString = wbGetSystemColoursBodyTag();

    wxString html;
    html << wxT("<HTML>") << bodyString << str << wxT("</BODY></HTML>");
    return html;
}

/// Transfer the data (and save the config settings if need be)
bool wbCustomCommandSettingsPage::TransferDataFromWindow()
{
    pmSettingsPage::TransferDataFromWindow();

    if (!(m_definitions == wxGetApp().GetCustomCommandDefinitions()) && !wxGetApp().GetCustomCommandDefinitionsFilename().IsEmpty())
    {
        wxGetApp().GetCustomCommandDefinitions() = m_definitions;
        wxGetApp().GetCustomCommandDefinitions().SaveDefinitions(wxGetApp().GetCustomCommandDefinitionsFilename());

        int index = wxGetApp().GetMainFrame()->GetMenuBar()->FindMenu(_("Tools"));
        if (index >= 0)
        {
            wxMenu* toolMenu = wxGetApp().GetMainFrame()->GetMenuBar()->GetMenu(index);
            if (toolMenu)
                wxGetApp().GetCustomCommandDefinitions().CreateToolsMenu(toolMenu);
        }
    }

    return true;
}


/*!
 * wxEVT_UPDATE_UI event handler for wxID_STATIC
 */

void wbCustomCommandSettingsPage::OnStaticUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for wxID_STATIC in wbCustomCommandSettingsPage.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for wxID_STATIC in wbCustomCommandSettingsPage. 
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsDefinitionsSelected( wxCommandEvent& event )
{
    wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION);
    wbCustomCommandDefinition* def = GetSelection();
    if (def)
        htmlWindow->SetPage(MakeHtml(def->m_description));
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsDefinitionsUpdate( wxUpdateUIEvent& event )
{
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_ADD
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsAddClick( wxCommandEvent& event )
{
#if 1
    if (m_definitions.GetCount() > 0)
    {
        if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_CUSTOM_COMMANDS, wxEmptyString, wxGetApp().GetTopWindow()))
        {
            return;
        }
    }
#else
    if (!wxGetApp().GetShareware().IsRegistered() || wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL)
    {
        if (m_definitions.GetCount() > 0)
        {
            wxString msg;
            msg.Printf(_("Sorry, adding more than one custom command is only available in DialogBlocks Standard Edition or above."));
            wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION);
            return;
        }
    }
#endif

    wbCustomCommandDefinition* def = new wbCustomCommandDefinition;
    wbCustomCommandDialog dialog(& m_definitions, def, true, this);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_definitions.AddDefinition(def);
        wxListBox* listBox = (wxListBox*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS );
        int pos = listBox->Append(def->m_name);
        listBox->SetSelection(pos);
        wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION);
        wbCustomCommandDefinition* def = GetSelection();
        if (def)
            htmlWindow->SetPage(MakeHtml(def->m_description));
    }
    else
        delete def;
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_ADD
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable( true );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_EDIT
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsEditClick( wxCommandEvent& event )
{
    wbCustomCommandDefinition* def = GetSelection();
    if (def)
    {
        wbCustomCommandDefinition* copiedDef = new wbCustomCommandDefinition(*def);
        wbCustomCommandDialog dialog(& m_definitions, copiedDef, false, this);
        if (dialog.ShowModal() == wxID_OK)
        {
            *def = *copiedDef;
            wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_SETTINGS_DESCRIPTION);
            htmlWindow->SetPage(MakeHtml(def->m_description));
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_EDIT
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelection() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_DELETE
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsDeleteClick( wxCommandEvent& event )
{
    wbCustomCommandDefinition* def = GetSelection();
    if (def)
    {
        wxString msg;
        msg.Printf(_("Delete definition %s?"), (const wxChar*) def->m_name);
        if (wxYES == wxMessageBox(msg, _("Delete definition"), wxYES_NO|wxICON_QUESTION, this))
        {
            m_definitions.RemoveDefinition(def);
            delete def;

            FillCommandList();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_DELETE
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelection() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_RENAME
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsRenameClick( wxCommandEvent& event )
{
    wbCustomCommandDefinition* def = GetSelection();
    if (def)
    {
        wxString newName = wxGetTextFromUser(_("Choose a new name:"), _("Rename definition"), def->m_name, this);
        if (!newName.IsEmpty() && newName != def->m_name)
        {
            if (m_definitions.FindDefinition(newName))
            {
                wxMessageBox(_("Sorry, that name is already taken."), _("Rename definition"), wxOK|wxICON_INFORMATION, this);
            }
            else
            {
                def->m_name = newName;
                FillCommandList();
                wxListBox* listBox = (wxListBox*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_DEFINITIONS );
                listBox->SetStringSelection(newName);
            }
        }
    }    
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_COMMAND_SETTINGS_RENAME
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsRenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelection() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_LOAD
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsLoadClick( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_FILENAME );

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    file = wxFileNameFromPath(filename);
    path = wxPathOnly(filename);

    wxString filter = wxT("CCM file (*.ccm)|*.ccm|All files (*.*)|*.*");

    wxFileDialog dialog(this,
                _("Choose a custom command definitions file"),
                path,
                file,
                filter,
                wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        textCtrl->SetValue(filename);

        m_definitions.LoadDefinitions(filename);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_MERGE
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsMergeClick( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_FILENAME );

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    file = wxFileNameFromPath(filename);
    path = wxPathOnly(filename);

    wxString filter = wxT("CCM file (*.ccm)|*.ccm|All files (*.*)|*.*");

    wxFileDialog dialog(this,
                _("Choose a custom command definitions file to merge"),
                path,
                file,
                filter,
                wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();

        m_definitions.MergeDefinitions(filename);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_SETTINGS_SAVEAS
 */

void wbCustomCommandSettingsPage::OnCustomCommandSettingsSaveasClick( wxCommandEvent& event )
{
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow( ID_CUSTOM_COMMAND_SETTINGS_FILENAME );

    wxString filename = textCtrl->GetValue();
    wxString file, path;

    file = wxFileNameFromPath(filename);
    path = wxPathOnly(filename);

    wxString filter = wxT("CCM file (*.ccm)|*.ccm");

    wxFileDialog dialog(this,
                _("Choose a custom command definitions file"),
                path,
                file,
                filter,
                wxFD_SAVE);

    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        textCtrl->SetValue(filename);

        m_definitions.SaveDefinitions(filename);
    }
}

/*!
 * Should we show tooltips?
 */

bool wbCustomCommandSettingsPage::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbCustomCommandSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbCustomCommandSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbCustomCommandSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbCustomCommandSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbCustomCommandSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbCustomCommandSettingsPage icon retrieval
}

#endif
    // wbUSE_CUSTOM_COMMANDS
