/////////////////////////////////////////////////////////////////////////////
// Name:        wbgeneralsettingspage.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     23/07/2011 10:29:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "guide/valconfig.h"

#include "wbgeneralsettingspage.h"
#include "wbpropeditor.h"

////@begin XPM images
////@end XPM images


/*!
 * wbGeneralSettingsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbGeneralSettingsPage, pmSettingsPage )


/*!
 * wbGeneralSettingsPage event table definition
 */

BEGIN_EVENT_TABLE( wbGeneralSettingsPage, pmSettingsPage )

////@begin wbGeneralSettingsPage event table entries
#if defined(__WXMSW__)
    EVT_BUTTON( ID_GENERAL_SETTINGS_RESTORE_FILE_ASSOCIATIONS, wbGeneralSettingsPage::OnGeneralSettingsRestoreFileAssociationsClick )
#endif

////@end wbGeneralSettingsPage event table entries

END_EVENT_TABLE()


/*!
 * wbGeneralSettingsPage constructors
 */

wbGeneralSettingsPage::wbGeneralSettingsPage()
{
    Init();
}

wbGeneralSettingsPage::wbGeneralSettingsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * wbGeneralSettingsPage creator
 */

bool wbGeneralSettingsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbGeneralSettingsPage creation
    pmSettingsPage::Create( parent, id, pos, size, style );

    CreateControls();
    Centre();
////@end wbGeneralSettingsPage creation
    return true;
}


/*!
 * wbGeneralSettingsPage destructor
 */

wbGeneralSettingsPage::~wbGeneralSettingsPage()
{
////@begin wbGeneralSettingsPage destruction
////@end wbGeneralSettingsPage destruction
}


/*!
 * Member initialisation
 */

void wbGeneralSettingsPage::Init()
{
////@begin wbGeneralSettingsPage member initialisation
    m_showEditorOnRight = true;
    m_scrolledWindow = NULL;
    m_autoSaveIntervalCtrl = NULL;
#if defined(__WXMSW__)
    m_fontScaleCtrl = NULL;
#endif
    m_languageCtrl = NULL;
////@end wbGeneralSettingsPage member initialisation
}


/*!
 * Control creation for wbGeneralSettingsPage
 */

void wbGeneralSettingsPage::CreateControls()
{    
    wxConfigBase* c = pmGetProjectManager().GetConfig();

////@begin wbGeneralSettingsPage content construction
    wbGeneralSettingsPage* itempmSettingsPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itempmSettingsPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticBox* itemStaticBoxSizer4Static = new wxStaticBox(itempmSettingsPage1, wxID_ANY, _("General settings"));
    wxStaticBoxSizer* itemStaticBoxSizer4 = new wxStaticBoxSizer(itemStaticBoxSizer4Static, wxVERTICAL);
    itemBoxSizer3->Add(itemStaticBoxSizer4, 1, wxGROW, 5);

    m_scrolledWindow = new wxScrolledWindow( itempmSettingsPage1, ID_SCROLLEDWINDOW, wxDefaultPosition, wxSize(100, 100), wxNO_BORDER|wxHSCROLL|wxVSCROLL );
    itemStaticBoxSizer4->Add(m_scrolledWindow, 1, wxGROW|wxALL, 5);
    m_scrolledWindow->SetScrollbars(1, 1, 0, 0);
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    m_scrolledWindow->SetSizer(itemBoxSizer6);

    wxStaticText* itemStaticText7 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("Project management"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText7->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer8, 0, wxGROW, 5);
    itemBoxSizer8->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer10 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer8->Add(itemFlexGridSizer10, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox11 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_LOAD_LAST_PROJECTS, _("&Load last projects on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox11->SetValue(false);
    itemCheckBox11->SetHelpText(_("If checked, the last saved project will be loaded on startup."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox11->SetToolTip(_("If checked, the last saved project will be loaded on startup."));
    itemFlexGridSizer10->Add(itemCheckBox11, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox12 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS, _("&View multiple projects"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox12->SetValue(false);
    itemCheckBox12->SetHelpText(_("If checked, you can open multiple projects simultaneously."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox12->SetToolTip(_("If checked, you can open multiple projects simultaneously."));
    itemFlexGridSizer10->Add(itemCheckBox12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox13 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_LEAVE_PROJECT_BACKUPS, _("&Leave project backups"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox13->SetValue(false);
    itemCheckBox13->SetHelpText(_("If checked, leaves the previous project file state as a .bak file."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox13->SetToolTip(_("If checked, leaves the previous project file state as a .bak file."));
    itemFlexGridSizer10->Add(itemCheckBox13, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox14 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_CREATE_IMAGE_PREVIEWS, _("Create image pre&views (.prv)"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox14->SetValue(false);
    itemCheckBox14->SetHelpText(_("If checked, creates .prv preview files for image folder thumbnails."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox14->SetToolTip(_("If checked, creates .prv preview files for image folder thumbnails."));
    itemFlexGridSizer10->Add(itemCheckBox14, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox15 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_RELOAD_MODIFIED_SOURCES, _("Reload &modified sources"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox15->SetValue(false);
    itemCheckBox15->SetHelpText(_("Check to reload files that have been modified externally."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox15->SetToolTip(_("Check to reload files that have been modified externally."));
    itemFlexGridSizer10->Add(itemCheckBox15, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox16 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_SUPPRESS_FILE_RECOVERY, _("&Suppress file recovery"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox16->SetValue(false);
    itemCheckBox16->SetHelpText(_("Check to avoid spurious auto-save warnings if another copy of DialogBlocks is running."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox16->SetToolTip(_("Check to avoid spurious auto-save warnings if another copy of DialogBlocks is running."));
    itemFlexGridSizer10->Add(itemCheckBox16, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox17 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIRECTORY, _("Use &local temporary directory"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox17->SetValue(false);
    itemCheckBox17->SetHelpText(_("If checked, DialogBlocks will write to a local temporary directory before writing to the network."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox17->SetToolTip(_("If checked, DialogBlocks will write to a local temporary directory before writing to the network."));
    itemFlexGridSizer10->Add(itemCheckBox17, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer10->Add(itemBoxSizer18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox19 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_AUTO_SAVE, _("&Auto-save every"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox19->SetValue(false);
    itemCheckBox19->SetHelpText(_("Check to auto-save every few minutes."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox19->SetToolTip(_("Check to auto-save every few minutes."));
    itemBoxSizer18->Add(itemCheckBox19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_autoSaveIntervalCtrl = new wxSpinCtrl( m_scrolledWindow, ID_GENERAL_SETTINGS_AUTO_SAVE_MINS, wxT("1"), wxDefaultPosition, wxSize(60, -1), wxSP_ARROW_KEYS, 1, 1000, 1 );
    m_autoSaveIntervalCtrl->SetHelpText(_("Enter the minutes between auto-saves."));
    if (wbGeneralSettingsPage::ShowToolTips())
        m_autoSaveIntervalCtrl->SetToolTip(_("Enter the minutes between auto-saves."));
    itemBoxSizer18->Add(m_autoSaveIntervalCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText21 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("minutes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText21, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#if defined(__WXMSW__)
    wxButton* itemButton22 = new wxButton( m_scrolledWindow, ID_GENERAL_SETTINGS_RESTORE_FILE_ASSOCIATIONS, _("&Restore File Associations"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Click to reassociate the .pjd extension with DialogBlocks."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemButton22->SetToolTip(_("Click to reassociate the .pjd extension with DialogBlocks."));
    itemFlexGridSizer10->Add(itemButton22, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);
#endif

    itemBoxSizer6->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText24 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("User interface customisation"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText24->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer6->Add(itemStaticText24, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer25, 0, wxGROW, 5);
    itemBoxSizer25->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer27 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer25->Add(itemFlexGridSizer27, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox28 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE, _("Clear &undo history on save"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox28->SetValue(false);
    itemCheckBox28->SetHelpText(_("If checked, clears the undo history after saving the project."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox28->SetToolTip(_("If checked, clears the undo history after saving the project."));
    itemFlexGridSizer27->Add(itemCheckBox28, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox29 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_EXPAND_ELEMENTS_WHEN_SELECTED, _("&Expand elements when selected"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox29->SetValue(false);
    itemCheckBox29->SetHelpText(_("If checked, an element's children will be shown on selection."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox29->SetToolTip(_("If checked, an element's children will be shown on selection."));
    itemFlexGridSizer27->Add(itemCheckBox29, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox30 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD, _("Show output window &during build"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox30->SetValue(false);
    itemCheckBox30->SetHelpText(_("Check to show the output window during builds."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox30->SetToolTip(_("Check to show the output window during builds."));
    itemFlexGridSizer27->Add(itemCheckBox30, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox31 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD, _("&Hide output window after build"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox31->SetValue(false);
    itemCheckBox31->SetHelpText(_("Check to hide the output window after a build."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox31->SetToolTip(_("Check to hide the output window after a build."));
    itemFlexGridSizer27->Add(itemCheckBox31, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox32 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_CLASSIC_ELEMENT_TOOLBARS, _("Use classic element &toolbars"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox32->SetValue(false);
    itemCheckBox32->SetHelpText(_("Check to use old-style element toolbars (requires restart)."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox32->SetToolTip(_("Check to use old-style element toolbars (requires restart)."));
    itemFlexGridSizer27->Add(itemCheckBox32, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox33 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_COMPACT_PALETTE, _("Use &compact palette"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox33->SetValue(false);
    itemCheckBox33->SetHelpText(_("Check to use a more compact palette to reclaim some vertical pixels (requires restart)."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox33->SetToolTip(_("Check to use a more compact palette to reclaim some vertical pixels (requires restart)."));
    itemFlexGridSizer27->Add(itemCheckBox33, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer27->Add(itemBoxSizer34, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxSpinCtrl* itemSpinCtrl35 = new wxSpinCtrl( m_scrolledWindow, ID_GENERAL_SETTINGS_PALETTE_TOOL_COUNT, wxT("20"), wxDefaultPosition, wxSize(65, -1), wxSP_ARROW_KEYS, 1, 1000, 20 );
    itemSpinCtrl35->SetHelpText(_("The maximum number of tools in a custom palette."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemSpinCtrl35->SetToolTip(_("The maximum number of tools in a custom palette."));
    itemBoxSizer34->Add(itemSpinCtrl35, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText36 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("tools per custom palette"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer34->Add(itemStaticText36, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxCheckBox* itemCheckBox37 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_TABBED_PROPERTY_EDITOR, _("Use ta&bbed property editor"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox37->SetValue(false);
    itemCheckBox37->SetHelpText(_("Check to use tabbed property editor (requires restart)."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox37->SetToolTip(_("Check to use tabbed property editor (requires restart)."));
    itemFlexGridSizer27->Add(itemCheckBox37, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox38 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_PROPERTY_COLOURING, _("Use property c&olouring"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox38->SetValue(false);
    itemCheckBox38->SetHelpText(_("Check to have properties coloured according to category."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox38->SetToolTip(_("Check to have properties coloured according to category."));
    itemFlexGridSizer27->Add(itemCheckBox38, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox39 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_SHOW_PROPERTY_EDITOR_ON_LEFT, _("Show property editor on right"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox39->SetValue(false);
    itemCheckBox39->SetHelpText(_("Choose the position of the property editor."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox39->SetToolTip(_("Choose the position of the property editor."));
    itemFlexGridSizer27->Add(itemCheckBox39, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

#if defined(__WXMSW__)
    wxBoxSizer* itemBoxSizer40 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer27->Add(itemBoxSizer40, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
#if defined(__WXMSW__)
    wxStaticText* itemStaticText41 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("&Display scale:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer40->Add(itemStaticText41, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);
#endif

#if defined(__WXMSW__)
    m_fontScaleCtrl = new wxTextCtrl( m_scrolledWindow, ID_GENERAL_SETTINGS_DISPLAY_SCALE, _("1.0"), wxDefaultPosition, wxSize(60, -1), 0 );
    m_fontScaleCtrl->SetHelpText(_("A scale factor to change the text size."));
    if (wbGeneralSettingsPage::ShowToolTips())
        m_fontScaleCtrl->SetToolTip(_("A scale factor to change the text size."));
    itemBoxSizer40->Add(m_fontScaleCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);
#endif

#endif

    itemBoxSizer6->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText44 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("Prompts"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText44->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer6->Add(itemStaticText44, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer45, 0, wxGROW, 5);
    itemBoxSizer45->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer47 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer45->Add(itemFlexGridSizer47, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox48 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG, _("Show &welcome dialog on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox48->SetValue(false);
    itemCheckBox48->SetHelpText(_("If checked, the welcome dialog will be shown on startup."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox48->SetToolTip(_("If checked, the welcome dialog will be shown on startup."));
    itemFlexGridSizer47->Add(itemCheckBox48, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox49 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_PROMPT_TO_BUILD_FRAMEWORK, _("&Prompt to build framework"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox49->SetValue(false);
    itemCheckBox49->SetHelpText(_("Check to verify if wxWidgets is built before building your project."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox49->SetToolTip(_("Check to verify if wxWidgets is built before building your project."));
    itemFlexGridSizer47->Add(itemCheckBox49, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox50 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_PROMPT_TO_RELOAD_MODIFIED_SOURCES, _("Prompt to &reload modified sources"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox50->SetValue(false);
    itemCheckBox50->SetHelpText(_("Check to prompt for source reloading, clear to reload quietly."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox50->SetToolTip(_("Check to prompt for source reloading, clear to reload quietly."));
    itemFlexGridSizer47->Add(itemCheckBox50, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox51 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_WARN_PROJECT_PROBLEMS, _("&Warn about project problems"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox51->SetValue(false);
    itemCheckBox51->SetHelpText(_("Check to prompt for miscellaneous project problems."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox51->SetToolTip(_("Check to prompt for miscellaneous project problems."));
    itemFlexGridSizer47->Add(itemCheckBox51, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer6->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText53 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("Code generation"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText53->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer6->Add(itemStaticText53, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer54 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer54, 0, wxGROW, 5);
    itemBoxSizer54->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer56 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer54->Add(itemFlexGridSizer56, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox57 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_USE_DIALOG_UNITS, _("Use &dialog units"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox57->SetValue(false);
    itemCheckBox57->SetHelpText(_("If checked, new and imported dialogs will use dialog units."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox57->SetToolTip(_("If checked, new and imported dialogs will use dialog units."));
    itemFlexGridSizer56->Add(itemCheckBox57, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox58 = new wxCheckBox( m_scrolledWindow, ID_GENERAL_SETTINGS_PRESERVE_GENERATE_FILENAME_CASE, _("Preserve &generated filename case"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox58->SetValue(false);
    itemCheckBox58->SetHelpText(_("Check to preserve generated filename case instead of converting to lower case."));
    if (wbGeneralSettingsPage::ShowToolTips())
        itemCheckBox58->SetToolTip(_("Check to preserve generated filename case instead of converting to lower case."));
    itemFlexGridSizer56->Add(itemCheckBox58, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer6->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText60 = new wxStaticText( m_scrolledWindow, wxID_STATIC, _("Language"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText60->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer6->Add(itemStaticText60, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer61 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer61, 0, wxGROW, 5);
    itemBoxSizer61->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer63 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer61->Add(itemFlexGridSizer63, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxArrayString m_languageCtrlStrings;
    m_languageCtrl = new wxComboBox( m_scrolledWindow, ID_GENERAL_SETTINGS_LANGUAGE, wxEmptyString, wxDefaultPosition, wxSize(250, -1), m_languageCtrlStrings, wxCB_DROPDOWN );
    m_languageCtrl->SetHelpText(_("Choose a language."));
    if (wbGeneralSettingsPage::ShowToolTips())
        m_languageCtrl->SetToolTip(_("Choose a language."));
    itemFlexGridSizer63->Add(m_languageCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_scrolledWindow->FitInside();

    // Set validators
    itemCheckBox11->SetValidator( wxConfigValidator(_T("General/LoadLastProject"), wxVAL_BOOL, c) );
    itemCheckBox12->SetValidator( wxConfigValidator(_T("General/ViewMultipleProjects"), wxVAL_BOOL, c) );
    itemCheckBox13->SetValidator( wxConfigValidator(_T("General/LeaveProjectBackups"), wxVAL_BOOL, c) );
    itemCheckBox14->SetValidator( wxConfigValidator(_T("General/UseImagePreviews"), wxVAL_BOOL, c) );
    itemCheckBox15->SetValidator( wxConfigValidator(_T("General/AutoReloadModifiedFiles"), wxVAL_BOOL, c) );
    itemCheckBox16->SetValidator( wxConfigValidator(_T("General/SuppressFileRecoveryForMultipleCopies"), wxVAL_BOOL, c) );
    itemCheckBox17->SetValidator( wxConfigValidator(_T("General/UseSystemTempDir"), wxVAL_BOOL, c) );
    itemCheckBox19->SetValidator( wxConfigValidator(_T("General/AutoSave"), wxVAL_BOOL, c) );
    m_autoSaveIntervalCtrl->SetValidator( wxConfigValidator(_T("General/AutoSaveInterval"), wxVAL_LONG, c) );
    itemCheckBox28->SetValidator( wxConfigValidator(_T("General/ClearUndoOnSave"), wxVAL_BOOL, c) );
    itemCheckBox29->SetValidator( wxConfigValidator(_T("General/ExpandElementsOnSelection"), wxVAL_BOOL, c) );
    itemCheckBox30->SetValidator( wxConfigValidator(_T("General/ShowOutputWindowDuringBuild"), wxVAL_BOOL, c) );
    itemCheckBox31->SetValidator( wxConfigValidator(_T("General/HideOutputWindowAfterBuild"), wxVAL_BOOL, c) );
    itemCheckBox32->SetValidator( wxConfigValidator(_T("General/UseClassicElementToolBars"), wxVAL_BOOL, c) );
    itemCheckBox33->SetValidator( wxConfigValidator(_T("General/UseCompactPalette"), wxVAL_BOOL, c) );
    itemSpinCtrl35->SetValidator( wxConfigValidator(_T("General/CustomPaletteToolCount"), wxVAL_LONG, c) );
    itemCheckBox37->SetValidator( wxConfigValidator(_T("General/UseTabbedPropertyEditor"), wxVAL_BOOL, c) );
    itemCheckBox38->SetValidator( wxConfigValidator(_T("General/ColourProperties"), wxVAL_BOOL, c) );
    itemCheckBox39->SetValidator( wxGenericValidator(& m_showEditorOnRight) );
#if defined(__WXMSW__)
    m_fontScaleCtrl->SetValidator( wxConfigValidator(_T("General/Custom display scale"), wxVAL_STRING, c) );
#endif
    itemCheckBox48->SetValidator( wxConfigValidator(_T("General/ShowWelcomeDialog"), wxVAL_BOOL, c) );
    itemCheckBox49->SetValidator( wxConfigValidator(_T("General/PromptToBuildFramework"), wxVAL_BOOL, c) );
    itemCheckBox50->SetValidator( wxConfigValidator(_T("General/PromptForReload"), wxVAL_BOOL, c) );
    itemCheckBox51->SetValidator( wxConfigValidator(_T("General/PromptForProjectProblems"), wxVAL_BOOL, c) );
    itemCheckBox57->SetValidator( wxConfigValidator(_T("General/UseDialogUnits"), wxVAL_BOOL, c) );
    itemCheckBox58->SetValidator( wxConfigValidator(_T("General/PreserveFilenameCase"), wxVAL_BOOL, c) );
    m_languageCtrl->SetValidator( wxConfigValidator(_T("General/Language"), wxVAL_STRING, c) );
////@end wbGeneralSettingsPage content construction

    m_scrolledWindow->SetScrollRate(0, 10);
    m_languageCtrl->Append(wxGetApp().GetLanguages());

    SetHelpText(_("The general settings dialog allows you to adjust a variety of settings."));
}


/*!
 * Should we show tooltips?
 */

bool wbGeneralSettingsPage::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbGeneralSettingsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbGeneralSettingsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbGeneralSettingsPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbGeneralSettingsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbGeneralSettingsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbGeneralSettingsPage icon retrieval
}

// Data transfer
bool wbGeneralSettingsPage::TransferDataToWindow()
{
    long propertyEditorPosition = 1;
    pmGetProjectManager().GetConfigValue(wxT("General/PropertyEditorPosition"), propertyEditorPosition);
    
    m_showEditorOnRight = (propertyEditorPosition == 1);

    pmSettingsPage::TransferDataToWindow();      
    
    return true;
}

bool wbGeneralSettingsPage::TransferDataFromWindow()
{
    bool oldColourPropertiesValue = pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties"));

    pmSettingsPage::TransferDataFromWindow();

    long propertyEditorPosition = 1;
    if (!m_showEditorOnRight)
        propertyEditorPosition = 0;

    pmGetProjectManager().SetConfigValue(wxT("General/PropertyEditorPosition"), propertyEditorPosition);
    
    bool saveAsXML = true;
    pmGetProjectManager().GetConfigValue(wxT("General/SaveAsXML"), saveAsXML);
    pmGetProjectManager().SetIOMethod(saveAsXML ? pmFILE_IO_ASCII : pmFILE_IO_BINARY);

    bool newColourPropertiesValue = pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties"));

    if (oldColourPropertiesValue != newColourPropertiesValue)
        wbPropertyEditor::SetupColours();

    return true;
}

#if defined(__WXMSW__)

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GENERAL_SETTINGS_RESTORE_FILE_ASSOCIATIONS
 */

void wbGeneralSettingsPage::OnGeneralSettingsRestoreFileAssociationsClick( wxCommandEvent& WXUNUSED(event) )
{
    int ans = wxMessageBox(_("This operation will reassociate the .pjd file extension with the current DialogBlocks executable.\n\nContinue?"),
        _("File Association"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
    if (ans == wxYES)
    {
        if (wxGetApp().RegisterDialogBlocksAssociation(wxGetApp().GetAppDir()))
        {
            wxMessageBox(_("File extension association succeeded."), _("File Association"), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        }
        else
        {
            wxMessageBox(_("Sorry, there was a problem associating the file extension."), _("File Association"), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        }
    }
}
#endif

