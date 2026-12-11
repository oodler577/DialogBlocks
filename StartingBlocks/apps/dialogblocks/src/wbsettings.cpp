/////////////////////////////////////////////////////////////////////////////
// Name:        wbsettings.h
// Purpose:     DialogBlocks settings dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-20
// RCS-ID:      $Id: wbsettings.cpp,v 1.23 2007/12/21 08:40:46 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/valgen.h"
#include "wx/fileconf.h"
#include "wx/tokenzr.h"
#include "wx/spinctrl.h"

// Config validation
#include "guide/valconfig.h"
#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "guide/pmroot.h"

#include "wbsettings.h"
#include "wbdocview.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "wbpropeditor.h"
#include "wbtemplatesettingspage.h"
#include "wbreassigndialog.h"
#include "wbconfig.h"

// Project settings page.

IMPLEMENT_CLASS(wbProjectSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(wbProjectSettingsPage, pmSettingsPage)
    EVT_UPDATE_UI(ID_PROJECT_USER_NAME, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_COPYRIGHT, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_STATIC, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_SAVE_AS_XML, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_SOURCE_ENCODING, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_PROJECT_ENCODING, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_XRC_ENCODING, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_TEXT_FILE_TYPE, wbProjectSettingsPage::OnUpdateIfProjectPresent)
#if 0
    EVT_UPDATE_UI(ID_PROJECT_INDENT_SIZE, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_PROJECT_USE_TABS, wbProjectSettingsPage::OnUpdateIfProjectPresent)
#endif
    EVT_UPDATE_UI(ID_PROJECT_CLEAR_HISTORY, wbProjectSettingsPage::OnUpdateIfProjectPresent)
    EVT_BUTTON(ID_PROJECT_CLEAR_HISTORY, wbProjectSettingsPage::OnClearHistory)

    EVT_COMBOBOX(ID_PROJECT_APP_KIND, wbProjectSettingsPage::OnApplicationKind)
    EVT_UPDATE_UI(ID_PROJECT_APP_KIND, wbProjectSettingsPage::OnUpdateIfProjectPresent)
END_EVENT_TABLE()
    
wbProjectSettingsPage::wbProjectSettingsPage(wxWindow *parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
        long style):
        pmSettingsPage(parent, id, pos, size, style)
{
    m_saveAsXML = false;
    m_applicationKindCtrl = NULL;
    m_ignoreUpdates = false;

    CreateControls();
}

void wbProjectSettingsPage::CreateControls()
{
    // wxConfigBase* c = pmGetProjectManager().GetConfig();

    wxWindow* parent = this;

//////// BEGIN GENERATED CODE

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    /// PROJECT CODE GENERATION OPTIONS   

    wxStaticBox *item11 = new wxStaticBox( parent, -1, _("Project settings") );
    wxStaticBoxSizer *item12 = new wxStaticBoxSizer( item11, wxVERTICAL );

    wxBoxSizer *item13 = new wxBoxSizer( wxVERTICAL );

    wxStaticText* item17 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Author:"));
    item13->Add( item17, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxTextCtrl* item18 = new wxTextCtrl( parent, ID_PROJECT_USER_NAME, wxT(""), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item18, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText* item19 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Copyright:"));
    item13->Add( item19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxTextCtrl* item20 = new wxTextCtrl( parent, ID_PROJECT_COPYRIGHT, wxT(""), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item20, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

#if wbUSE_PALETTE_MODULES_IN_UI
    wxStaticText* kindLabel = new wxStaticText( parent, ID_PROJECT_STATIC, _("Application &kind:"));
    item13->Add( kindLabel, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    m_applicationKindCtrl = new wxComboBox( parent, ID_PROJECT_APP_KIND, wxT(""), wxDefaultPosition, wxDefaultSize, wxArrayString(), wxCB_READONLY );
    item13->Add( m_applicationKindCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    item13->Add( 5, 10, 0, wxGROW, 0);

    wxCheckBox *saveAsXMLCheckBox = new wxCheckBox( parent, ID_PROJECT_SAVE_AS_XML, _("Save as &XML"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( saveAsXMLCheckBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item13->Add( 5, 10, 0, wxGROW, 0);

    wxBoxSizer *encodingBoxSizer = new wxBoxSizer(wxHORIZONTAL);
    item13->Add(encodingBoxSizer, 1, wxGROW, 5);

    wxBoxSizer *sourceEncodingBoxSizer = new wxBoxSizer(wxVERTICAL);
    encodingBoxSizer->Add(sourceEncodingBoxSizer, 1, wxGROW, 5);

    wxStaticText* item21 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Source encoding:"));
    sourceEncodingBoxSizer->Add( item21, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxComboBox *sourceEncodingComboBox = new wxComboBox( parent, ID_PROJECT_SOURCE_ENCODING, wxEmptyString, wxDefaultPosition, wxSize(100,-1), 0, NULL, wxCB_READONLY );
    sourceEncodingBoxSizer->Add( sourceEncodingComboBox, 0, wxGROW|wxALL, 5 );

    wxBoxSizer *xrcEncodingBoxSizer = new wxBoxSizer(wxVERTICAL);
    encodingBoxSizer->Add(xrcEncodingBoxSizer, 1, wxGROW, 5);

    wxStaticText* item25 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&XRC encoding:"));
    xrcEncodingBoxSizer->Add( item25, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxComboBox *xrcEncodingComboBox = new wxComboBox( parent, ID_PROJECT_XRC_ENCODING, wxEmptyString, wxDefaultPosition, wxSize(100,-1), 0, NULL, wxCB_READONLY );
    xrcEncodingBoxSizer->Add( xrcEncodingComboBox, 0, wxGROW|wxALL, 5 );

    wxBoxSizer *projectEncodingBoxSizer = new wxBoxSizer(wxVERTICAL);
    encodingBoxSizer->Add(projectEncodingBoxSizer, 1, wxGROW, 5);

    //encodingBoxSizer->Add( 0, 0, 1, wxGROW, 0);

    wxStaticText* item22 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Project encoding:"));
    projectEncodingBoxSizer->Add( item22, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxComboBox *projectEncodingComboBox = new wxComboBox( parent, ID_PROJECT_PROJECT_ENCODING, wxEmptyString, wxDefaultPosition, wxSize(100,-1), 0, NULL, wxCB_READONLY );
    projectEncodingBoxSizer->Add( projectEncodingComboBox, 0, wxGROW|wxALL, 5 );

    //encodingBoxSizer->Add( 0, 0, 1, wxGROW, 0);

    item13->Add( 5, 10, 0, wxGROW, 0);

    /// NEW LINE
    wxBoxSizer *tabBoxSizer = new wxBoxSizer(wxHORIZONTAL);
    item13->Add(tabBoxSizer, 0, 0 /* wxGROW */, 5);

    wxBoxSizer *textFileTypeBoxSizer = new wxBoxSizer(wxVERTICAL);
    tabBoxSizer->Add(textFileTypeBoxSizer, 1, wxGROW, 5);

    wxStaticText* item23 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Text file type:"));
    textFileTypeBoxSizer->Add( item23, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxComboBox *textFileTypeComboBox = new wxComboBox( parent, ID_PROJECT_TEXT_FILE_TYPE, wxEmptyString, wxDefaultPosition, wxSize(120,-1), 0, NULL, wxCB_READONLY );
    textFileTypeBoxSizer->Add( textFileTypeComboBox, 0, wxGROW|wxALL, 5 );

#if 0
    tabBoxSizer->Add( 0, 0, 1, wxALL, 10 );

    wxBoxSizer *indentSizeBoxSizer = new wxBoxSizer(wxVERTICAL);
    tabBoxSizer->Add(indentSizeBoxSizer, 0, wxGROW, 5);

    wxStaticText* item24 = new wxStaticText( parent, ID_PROJECT_STATIC, _("&Indent size:"));
    indentSizeBoxSizer->Add( item24, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxSpinCtrl *indentSizeSpinCtrl = new wxSpinCtrl( parent, ID_PROJECT_INDENT_SIZE, wxEmptyString, wxDefaultPosition, wxSize(70,-1), wxSP_ARROW_KEYS, 0, 100, 4);
    indentSizeBoxSizer->Add( indentSizeSpinCtrl, 0, wxALL, 5 );

    wxCheckBox *useTabsCheckBox = new wxCheckBox( parent, ID_PROJECT_USE_TABS, _("&Use tabs"));
    tabBoxSizer->Add( useTabsCheckBox, 0, wxALL|wxALIGN_CENTRE_VERTICAL, 5 );
#endif

    // Add spacer
    item13->Add( 0, 0, 0, wxALL, 10 );

    wxButton* resetHistory = new wxButton( parent, ID_PROJECT_CLEAR_HISTORY, _("Clear &project history"));
    item13->Add( resetHistory, 0, wxALIGN_CENTER|wxALL, 5 );

    item12->Add( item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//////// END GENERATED CODE

    // Populate encoding control
    wxArrayString encodings;
    AnthemionUI::GetCharacterSetNames(encodings);
    encodings.Add(wxT("<System>"));

    sourceEncodingComboBox->Append(encodings);
    projectEncodingComboBox->Append(encodings);
    xrcEncodingComboBox->Append(encodings);

    // Set text file types
    textFileTypeComboBox->Append(wxT("Native"));
    textFileTypeComboBox->Append(wxT("Unix"));
    textFileTypeComboBox->Append(wxT("Windows"));

    wbDialogModuleClientData* clientData = GetProjectClientData();

#if wbUSE_PALETTE_MODULES_IN_UI
    if (clientData)
    {
        // Set combobox content
        m_ignoreUpdates = true;
        
        int currentIdx = 0;
        size_t i;
        for (i = 0; i < wxGetApp().GetElementDescriptions().GetToolkitModules().GetCount(); i++)
        {
            wbToolkit* toolkit = wxGetApp().GetElementDescriptions().GetToolkitModule(i);
            if (toolkit)
            {
                m_applicationKindCtrl->Append(toolkit->GetDisplayName());
                
                if (toolkit->GetAppKind() == clientData->GetAppKind())
                    currentIdx = i;
            }
        }
        
        SetApplicationKind(currentIdx);
        
        m_ignoreUpdates = false;
    }
#endif

    // Set validators

    // These are project-wide settings
    if (clientData)
    {
        FindWindow( ID_PROJECT_USER_NAME )->SetValidator(
            wxGenericValidator(& clientData->m_userName));

        wbSetHelpText(this, ID_PROJECT_USER_NAME,
            _("The name that will appear in generated code headers."));

        FindWindow( ID_PROJECT_COPYRIGHT )->SetValidator(
            wxGenericValidator(& clientData->m_copyright));

        wbSetHelpText(this, ID_PROJECT_COPYRIGHT,
            _("The copyright notice that will appear in generated code headers."));

        FindWindow( ID_PROJECT_SAVE_AS_XML )->SetValidator(
            wxGenericValidator(& m_saveAsXML));

        wbSetHelpText(this, ID_PROJECT_SAVE_AS_XML,
            _("If checked, DialogBlocks projects will be saved as XML. Binary is faster."));    

        FindWindow( ID_PROJECT_SOURCE_ENCODING )->SetValidator(
            wxGenericValidator(& clientData->m_sourceEncoding));

        wbSetHelpText(this, ID_PROJECT_SOURCE_ENCODING,
            _("Specifies the encoding for source files."));

        FindWindow( ID_PROJECT_XRC_ENCODING )->SetValidator(
            wxGenericValidator(& clientData->m_xrcEncoding));

        wbSetHelpText(this, ID_PROJECT_XRC_ENCODING,
            _("Specifies the encoding for XRC files."));

        FindWindow( ID_PROJECT_PROJECT_ENCODING )->SetValidator(
            wxGenericValidator(& clientData->m_projectEncoding));

        wbSetHelpText(this, ID_PROJECT_PROJECT_ENCODING,
            _("Specifies the encoding for project files."));

        FindWindow( ID_PROJECT_TEXT_FILE_TYPE )->SetValidator(
            wxGenericValidator(& clientData->m_textFileType));

        wbSetHelpText(this, ID_PROJECT_TEXT_FILE_TYPE,
            _("Specifies the line ending type for source files."));

#if wbUSE_PALETTE_MODULES_IN_UI
        wbSetHelpText(this, ID_PROJECT_APP_KIND,
            _("The kind of application, affecting the available controls."));
#endif

#if 0
        FindWindow( ID_PROJECT_INDENT_SIZE )->SetValidator(
            wxGenericValidator(& clientData->m_indentSize));

        wbSetHelpText(this, ID_PROJECT_INDENT_SIZE,
            _("Specifies the number of spaces for an indent."));

       FindWindow( ID_PROJECT_USE_TABS )->SetValidator(
            wxGenericValidator(& clientData->m_useTabs));

        wbSetHelpText(this, ID_PROJECT_USE_TABS,
            _("Check to use tabs instead of spaces in generated code."));
#endif
    }

    wbSetHelpText(this, ID_PROJECT_CLEAR_HISTORY,
            _("Click to clear the project file history on the File menu."));

    SetHelpText(_("This dialog allows you to set various project settings."));

    SetSizer(item0);
    SetAutoLayout( TRUE );
    item0->Fit(this);
}

// Sets the application kind
void wbProjectSettingsPage::SetApplicationKind(int i)
{
    m_ignoreUpdates = true;
    m_applicationKindCtrl->SetSelection(i);
    
    wbToolkit* toolkit = wxGetApp().GetElementDescriptions().GetToolkitModule(i);
    if (toolkit)
    {
        wbDialogModuleClientData* clientData = GetProjectClientData();
        if (clientData)
        {
            clientData->SetAppKind(toolkit->GetAppKind());
        }
    }
    m_ignoreUpdates = false;
}

void wbProjectSettingsPage::OnApplicationKind(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;
        
    SetApplicationKind(event.GetSelection());
}

void wbProjectSettingsPage::OnUpdateIfProjectPresent(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(selProject != NULL);
}

void wbProjectSettingsPage::OnClearHistory(wxCommandEvent& event)
{
    pmGetProjectManager().ClearFileHistory();
	pmGetProjectManager().SetConfigValue(wxT("Templates/RecentTemplates"), wxString(wxEmptyString));

    wxMessageBox(_("Project history cleared."), _("Project History"), wxOK, wbGetParentWindow(this));
}

wbDialogModuleClientData* wbProjectSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}

bool wbProjectSettingsPage::TransferDataFromWindow()
{
    if (!pmSettingsPage::TransferDataFromWindow())
        return false;

    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
    {
        project->SetModified(TRUE);

        project->SetFileFormat(m_saveAsXML ? pmPROJECT_TYPE_XML : pmPROJECT_TYPE_BINARY);
    }

    return true;
}

bool wbProjectSettingsPage::TransferDataToWindow()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
    {
        m_saveAsXML = (project->GetFileFormat() == pmPROJECT_TYPE_XML);
    }
    return pmSettingsPage::TransferDataToWindow();

}

// Code generation settings page.

IMPLEMENT_CLASS(wbCPPCodeGenerationSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(wbCPPCodeGenerationSettingsPage, pmSettingsPage)
    EVT_BUTTON(ID_CODE_SETTINGS_REASSIGN_IDS, wbCPPCodeGenerationSettingsPage::OnReassignIds)
    EVT_BUTTON(ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES_RELOAD, wbCPPCodeGenerationSettingsPage::OnReloadExternalSymbols)

    EVT_CHECKBOX(ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME, wbCPPCodeGenerationSettingsPage::OnUseMemberVariableForIdName)
    EVT_CHECKBOX(ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS, wbCPPCodeGenerationSettingsPage::OnCheckBoxModifyProject)
    EVT_CHECKBOX(ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY, wbCPPCodeGenerationSettingsPage::OnCheckBoxModifyProject)

    EVT_UPDATE_UI(ID_CODE_SETTINGS_TRANSLATE_STRINGS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_MAKE_UNICODE_STRINGS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_EXTRACT_STRINGS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_CONVERT_TO_XPM, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_INLINE_IMAGES, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_HELP_TEXT_FOR_TOOLTIPS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES_RELOAD, wbCPPCodeGenerationSettingsPage::OnUpdateReloadExternalSymbols)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_ALWAYS_GENERATE_XRC, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)

    EVT_UPDATE_UI(ID_CODE_SETTINGS_REASSIGN_IDS, wbCPPCodeGenerationSettingsPage::OnUpdateIfDialogPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_BASE_ID, wbCPPCodeGenerationSettingsPage::OnUpdateIfDialogPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_STATIC_DIALOG,  wbCPPCodeGenerationSettingsPage::OnUpdateIfDialogPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_STATIC_PROJECT,  wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_TWO_STEP_CONSTRUCTION, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_WX_VERSION, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_ID_PREFIX, wbCPPCodeGenerationSettingsPage::OnUpdateIdPrefix)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_ID_PREFIX, wbCPPCodeGenerationSettingsPage::OnUpdateUseIdPrefix)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_ID_SUFFIX, wbCPPCodeGenerationSettingsPage::OnUpdateIdSuffix)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_ID_SUFFIX, wbCPPCodeGenerationSettingsPage::OnUpdateUseIdSuffix)
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_ENUMS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)   
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)
    
    EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_ID_NAME_FOR_NAME, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)   
    //EVT_UPDATE_UI(ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)   
    EVT_UPDATE_UI(ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)   
    EVT_UPDATE_UI(ID_CODE_SETTINGS_IMAGE_OPTION, wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent)   
    
END_EVENT_TABLE()
    
wbCPPCodeGenerationSettingsPage::wbCPPCodeGenerationSettingsPage(wxWindow *parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
        long style):
        pmSettingsPage(parent, id, pos, size, style)
{
    CreateControls();
}

void wbCPPCodeGenerationSettingsPage::CreateControls()
{
    //wxConfigBase* c = pmGetProjectManager().GetConfig();

    wbDialogDocument* dialogDoc = GetSelectedDialogDocument();
    wxWindow* parent = this;

//////// BEGIN GENERATED CODE

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    /// PROJECT CODE GENERATION OPTIONS   

    wxStaticBox *item11 = new wxStaticBox( parent, -1, _("C++ code generation settings") );
    wxStaticBoxSizer *item12 = new wxStaticBoxSizer( item11, wxVERTICAL );

    wxStaticText* perProjectLabel = new wxStaticText( parent, wxID_STATIC, _("Per-project settings"));
    perProjectLabel->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    item12->Add( perProjectLabel, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, 5 );
    item12->AddSpacer(2);

    wxFlexGridSizer* flexGridSizer1 = new wxFlexGridSizer(2);
    flexGridSizer1->AddGrowableCol(0);
    flexGridSizer1->AddGrowableCol(1);
    item12->Add( flexGridSizer1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxBoxSizer *item13 = new wxBoxSizer( wxVERTICAL );

    wxCheckBox *item6 = new wxCheckBox( parent, ID_CODE_SETTINGS_TRANSLATE_STRINGS, _("&Translate strings"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item6, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *itemUnicodeStrings = new wxCheckBox( parent, ID_CODE_SETTINGS_MAKE_UNICODE_STRINGS, _("Make &Unicode strings source-friendly"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( itemUnicodeStrings, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item7 = new wxCheckBox( parent, ID_CODE_SETTINGS_EXTRACT_STRINGS, _("&Extract strings to separate include file"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

#if 0
    wxCheckBox *item10 = new wxCheckBox( parent, ID_CODE_SETTINGS_CONVERT_TO_XPM, _("Convert images to &XPM"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    wxCheckBox *item15 = new wxCheckBox( parent, ID_CODE_SETTINGS_INLINE_IMAGES, _("&Include images inline"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item15, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item16 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_HELP_TEXT_FOR_TOOLTIPS, _("Use help text for &tooltips"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item16, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item22 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_TWO_STEP_CONSTRUCTION, _("Use t&wo-step construction"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item22, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item23 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_ENUMS, _("Use enu&ms for identifiers"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( item23, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *itemVirtualEventHandlers = new wxCheckBox( parent, ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS, _("Generate virtual event &handlers"), wxDefaultPosition, wxDefaultSize, 0 );
    flexGridSizer1->Add( itemVirtualEventHandlers, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *vbox1 = new wxBoxSizer( wxVERTICAL );
    item12->Add( vbox1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );


    wxCheckBox *item24 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME, _("Use member &variable name for identifier name (global setting)"), wxDefaultPosition, wxDefaultSize, 0 );
    vbox1->Add( item24, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item25 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_ID_NAME_FOR_NAME, _("Use identifier &name for generated SetName"), wxDefaultPosition, wxDefaultSize, 0 );
    vbox1->Add( item25, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item26 = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY, _("Do not convert spacing in dialog units mode, for compatibility"), wxDefaultPosition, wxDefaultSize, 0 );
    vbox1->Add( item26, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );    

    vbox1->AddSpacer(5);

    // BEGIN WX VERSION

    wxBoxSizer* versionAndImageSizer = new wxBoxSizer(wxHORIZONTAL);
    vbox1->Add(versionAndImageSizer, 0, wxEXPAND, 0);

    wxBoxSizer* versionSizer = new wxBoxSizer(wxVERTICAL);
    versionAndImageSizer->Add(versionSizer, 0, wxEXPAND, 0);

    wxStaticText* versionStatic = new wxStaticText( parent, ID_CODE_SETTINGS_STATIC_PROJECT, _("Target &wxWidgets version:"));
    versionSizer->Add( versionStatic, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    
    wxArrayString versionStrings = wbToolDetector::GetWXVersions();
    versionStrings.Insert(wxT("<Any>"), 0);

    wxComboBox* versionCombo = new wxComboBox(parent, ID_CODE_SETTINGS_WX_VERSION, wxEmptyString, wxDefaultPosition,
        wxSize(140, -1), versionStrings);
    versionSizer->Add( versionCombo, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    // END WX VERSION

    wxBoxSizer* imageSizer = new wxBoxSizer(wxVERTICAL);
    versionAndImageSizer->Add(imageSizer, 0, wxEXPAND, 0);

    wxStaticText* imageStatic = new wxStaticText( parent, ID_CODE_SETTINGS_STATIC_PROJECT, _("Image &mode:"));
    imageSizer->Add( imageStatic, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxArrayString imageStrings;
    imageStrings.Add(_("Load image from file"));
    imageStrings.Add(_("If not XPM, convert to XPM"));
    imageStrings.Add(_("If not XPM, convert to C data"));

    wxComboBox* imageCombo = new wxComboBox(parent, ID_CODE_SETTINGS_IMAGE_OPTION, wxEmptyString, wxDefaultPosition,
        wxSize(-1, -1), imageStrings, wxCB_READONLY);
    imageSizer->Add( imageCombo, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    vbox1->AddSpacer(5);

    // BEGIN EXTERNAL SYMBOLS

    wxStaticText* externalSymbolsStatic = new wxStaticText( parent, ID_CODE_SETTINGS_STATIC_PROJECT, _("&External symbol filenames:"));
    vbox1->Add( externalSymbolsStatic, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxBoxSizer* externalSymbolsBox = new wxBoxSizer(wxHORIZONTAL);
    
    wxTextCtrl *externalSymbolsTextCtrl = new wxTextCtrl( parent, ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES, wxEmptyString, wxDefaultPosition, wxSize(230, -1), 0 );
    externalSymbolsBox->Add( externalSymbolsTextCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    wxButton *externalSymbolsReload = new wxButton( parent, ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES_RELOAD, _("Re&load"), wxDefaultPosition, wxSize(-1, -1), 0 );
    externalSymbolsBox->Add( externalSymbolsReload, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxRIGHT|wxBOTTOM, 5 );

    vbox1->Add(externalSymbolsBox, 0, wxGROW, 0);

    // END EXTERNAL SYMBOLS

    wxStaticText* perElementLabel = new wxStaticText( parent, wxID_STATIC, _("Per-element settings"));
    perElementLabel->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    item12->Add( perElementLabel, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, 5 );

    wxString captionText;
    if (dialogDoc)
    {
        wxString name(dialogDoc->GetName());
        captionText.Printf(_("&Base ID for %s:"), (const wxChar*) name);
    }
    else
        captionText.Printf(_("&Base ID:"));

    wxStaticText* item17 = new wxStaticText( parent, ID_CODE_SETTINGS_STATIC_DIALOG, captionText);
    item13->Add( item17, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxBoxSizer* baseIdBox = new wxBoxSizer(wxHORIZONTAL);
    
    wxTextCtrl *item20 = new wxTextCtrl( parent, ID_CODE_SETTINGS_BASE_ID, wxEmptyString, wxDefaultPosition, wxSize(230, -1), 0 );
    baseIdBox->Add( item20, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    wxButton *item21 = new wxButton( parent, ID_CODE_SETTINGS_REASSIGN_IDS, _("&Reassign IDs..."), wxDefaultPosition, wxSize(-1, -1), 0 );
    baseIdBox->Add( item21, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxRIGHT|wxBOTTOM, 5 );

    item13->Add(baseIdBox, 0, wxGROW, 0);

    // BEGIN ID PREFIX AND SUFFIX

    wxBoxSizer* prefixSuffixSizer = new wxBoxSizer(wxHORIZONTAL);
    item13->Add(prefixSuffixSizer, 1, wxGROW);

    wxBoxSizer* prefixSizer = new wxBoxSizer(wxVERTICAL);
    prefixSuffixSizer->Add(prefixSizer, 1, wxGROW);

    prefixSuffixSizer->AddSpacer(2);

    wxCheckBox *useIdPrefix = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_ID_PREFIX, _("Use identifier &prefix:"), wxDefaultPosition, wxDefaultSize, 0 );
    prefixSizer->Add( useIdPrefix, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *idPrefix = new wxTextCtrl( parent, ID_CODE_SETTINGS_ID_PREFIX, wxEmptyString, wxDefaultPosition, wxSize(-1, -1), 0 );
    prefixSizer->Add( idPrefix, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer* suffixSizer = new wxBoxSizer(wxVERTICAL);
    prefixSuffixSizer->Add(suffixSizer, 1, wxGROW);

    wxCheckBox *useIdSuffix = new wxCheckBox( parent, ID_CODE_SETTINGS_USE_ID_SUFFIX, _("Use identifier &suffix:"), wxDefaultPosition, wxDefaultSize, 0 );
    suffixSizer->Add( useIdSuffix, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *idSuffix = new wxTextCtrl( parent, ID_CODE_SETTINGS_ID_SUFFIX, wxEmptyString, wxDefaultPosition, wxSize(-1, -1), 0 );
    suffixSizer->Add( idSuffix, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    // END ID PREFIX AND SUFFIX

    item12->Add( item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//////// END GENERATED CODE

    // Set validators

    // These are global settings
    wxConfigBase* c = pmGetProjectManager().GetConfig();
    FindWindow( ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME )->SetValidator(
        wxConfigValidator(_T("CodeGeneration/UseMemberVariableForIdName"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME,
            _("If checked, the member variable name will be used to generate the identifier name."));
        
    // These are project-wide settings
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (clientData)
    {
        FindWindow( ID_CODE_SETTINGS_TRANSLATE_STRINGS )->SetValidator(
            wxGenericValidator(& clientData->m_translateStrings));
        
        wbSetHelpText(this, ID_CODE_SETTINGS_TRANSLATE_STRINGS,
            _("If checked, strings will be translated."));
        
        FindWindow( ID_CODE_SETTINGS_MAKE_UNICODE_STRINGS )->SetValidator(
            wxGenericValidator(& clientData->m_makeUnicodeStrings));
        
        wbSetHelpText(this, ID_CODE_SETTINGS_MAKE_UNICODE_STRINGS,
            _("If checked, Unicode strings will be emitted in hex if necessary."));
        
        FindWindow( ID_CODE_SETTINGS_EXTRACT_STRINGS )->SetValidator(
            wxGenericValidator(& clientData->m_extractStrings));
        
        wbSetHelpText(this, ID_CODE_SETTINGS_EXTRACT_STRINGS,
            _("If checked, strings will be placed in an external include file."));
#if 0        
        FindWindow( ID_CODE_SETTINGS_CONVERT_TO_XPM )->SetValidator(
            wxGenericValidator(& clientData->m_convertImagesToXPM));

        wbSetHelpText(this, ID_CODE_SETTINGS_CONVERT_TO_XPM,
            _("Check to convert all images in the project to inline XPM when generating C++."));
#endif
        FindWindow( ID_CODE_SETTINGS_IMAGE_OPTION )->SetValidator(
            wxGenericValidator(& clientData->m_imageMode));

        wbSetHelpText(this, ID_CODE_SETTINGS_IMAGE_OPTION,
            _("Choose how your image files will be converted and loaded."));

        FindWindow( ID_CODE_SETTINGS_INLINE_IMAGES )->SetValidator(
            wxGenericValidator(& clientData->m_inlineImages));

        wbSetHelpText(this, ID_CODE_SETTINGS_INLINE_IMAGES,
            _("Check to generate XPM images inline when generating C++; uncheck to #include them."));

        FindWindow( ID_CODE_SETTINGS_USE_HELP_TEXT_FOR_TOOLTIPS )->SetValidator(
            wxGenericValidator(& clientData->m_useHelpForTooltips));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_HELP_TEXT_FOR_TOOLTIPS,
            _("Check to use the context-sensitive help strings for tooltips as well."));

        FindWindow( ID_CODE_SETTINGS_USE_TWO_STEP_CONSTRUCTION )->SetValidator(
            wxGenericValidator(& clientData->m_useTwoStepConstruction));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_TWO_STEP_CONSTRUCTION,
            _("Check to generate code that uses two steps to create window objects."));

        FindWindow( ID_CODE_SETTINGS_USE_ENUMS )->SetValidator(
            wxGenericValidator(& clientData->m_useEnums));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_ENUMS,
            _("Check to generate code that uses enums for ids rather than #defines."));

        FindWindow( ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS )->SetValidator(
            wxGenericValidator(& clientData->m_generateVirtualEventHandlers));

        wbSetHelpText(this, ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS,
            _("Check to add 'virtual' keyword to event handler declarations."));

        FindWindow( ID_CODE_SETTINGS_USE_ID_NAME_FOR_NAME )->SetValidator(
            wxGenericValidator(& clientData->m_useIdNameForName));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_ID_NAME_FOR_NAME,
            _("Check to use Id name for Name if Name is not specified."));

        if (dialogDoc)
        {
            FindWindow( ID_CODE_SETTINGS_BASE_ID )->SetValidator(
                wxGenericValidator(& dialogDoc->m_baseId));
        }
        wbSetHelpText(this, ID_CODE_SETTINGS_BASE_ID,
            _("Specifies the number to use as a base for generating identifier values, for the selected element."));
        wbSetHelpText(this, ID_CODE_SETTINGS_REASSIGN_IDS,
            _("Shows a dialog to reassign all non-system identifier values/names for the selected element."));

        wbSetHelpText(this, ID_CODE_SETTINGS_WX_VERSION,
            _("Specifies the target wxWidgets version for code generation."));

        FindWindow( ID_CODE_SETTINGS_WX_VERSION )->SetValidator(
            wxGenericValidator(& clientData->m_targetVersion));

        if (dialogDoc)
        {
            FindWindow( ID_CODE_SETTINGS_USE_ID_PREFIX )->SetValidator(
                wxGenericValidator(& dialogDoc->m_useIdPrefix));
            FindWindow( ID_CODE_SETTINGS_ID_PREFIX )->SetValidator(
                wxGenericValidator(& dialogDoc->m_idPrefix));

            FindWindow( ID_CODE_SETTINGS_USE_ID_SUFFIX )->SetValidator(
                wxGenericValidator(& dialogDoc->m_useIdSuffix));
            FindWindow( ID_CODE_SETTINGS_ID_SUFFIX )->SetValidator(
                wxGenericValidator(& dialogDoc->m_idSuffix));
        }
        wbSetHelpText(this, ID_CODE_SETTINGS_USE_ID_PREFIX,
            _("Check to have DialogBlocks generate window id prefixes, for the selected element."));
        wbSetHelpText(this, ID_CODE_SETTINGS_ID_PREFIX,
            _("Specifies the id prefix, for the selected element."));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_ID_SUFFIX,
            _("Check to have DialogBlocks generate window id suffixes, for the selected element."));
        wbSetHelpText(this, ID_CODE_SETTINGS_ID_SUFFIX,
            _("Specifies the id suffix, for the selected element."));


        FindWindow( ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES )->SetValidator(
            wxGenericValidator(& clientData->m_externalSymbolFilenames));

        wbSetHelpText(this, ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES,
            _("Enter comma-separated filenames containing #define symbols."));

        wbSetHelpText(this, ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES_RELOAD,
            _("Click to reload symbol files."));


        FindWindow( ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY )->SetValidator(
            wxGenericValidator(& clientData->m_sizerPixelCompatibility));

        wbSetHelpText(this, ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY,
            _("Compatibility with older versions of Jutoh that did not convert sizer borders and spacing."));
    }

    SetHelpText(_("This dialog allows you to set C++ code generation settings."));

    SetSizer(item0);
    SetAutoLayout( TRUE );
    item0->Fit(this);
}

void wbCPPCodeGenerationSettingsPage::OnReassignIds(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        TransferDataFromWindow();
        int flags = wbALLOCATE_ID_VALUE| /*wbALLOCATE_GLOBALLY|*/ wbALLOCATE_RECURSE|wbALLOCATE_RESET_VALUES_FIRST;

        {
            wbReassignDialog dialog(this);
            int retCode = dialog.ShowModal();
            if (retCode == wxID_CANCEL)
                return;
            if (dialog.NamesAndValues())
                flags |= (wbALLOCATE_ID_NAME|wbALLOCATE_ALWAYS_RENAME);
            if (dialog.GetGloballyUnique())
                flags |= wbALLOCATE_GLOBALLY;
        }

        doc->GetProxy()->ReallocateNewWindowNamesAndIds(flags);
        doc->SetModified(TRUE);
        wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);
        if (view)
        {
            // Update the property editor view
            view->GetDialogContainerWindow()->GetPropertyEditor()->UpdateProxy();
        }
        
        wxMessageBox(_("Identifier values have been reallocated for this dialog."), _("Identifer value reallocation"), wxOK|wxICON_INFORMATION, wbGetParentWindow(this));
    }
}

void wbCPPCodeGenerationSettingsPage::OnUseMemberVariableForIdName(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        if (event.IsChecked())
        {
            if (wxYES == wxMessageBox(_("Rename identifier names now?\n\nNote that this is a global setting, but only the current element's identifier names will be renamed."), _("Identifer Name Reallocation"), wxYES_NO|wxICON_QUESTION, wbGetParentWindow(this)))
            {
                TransferDataFromWindow();

                int flags = wbALLOCATE_RECURSE|wbALLOCATE_ID_NAME;
                                
                doc->GetProxy()->ReallocateNewWindowNamesAndIds(flags);
                doc->SetModified(TRUE);
                wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);

                if (view)
                {
                    // Update the property editor view
                    view->GetDialogContainerWindow()->GetPropertyEditor()->UpdateProxy();
                }
                
                wxMessageBox(_("Identifier names have been reallocated for this dialog."), _("Identifer Name Reallocation"), wxOK|wxICON_INFORMATION, wbGetParentWindow(this));
            }
        }
    }
}

void wbCPPCodeGenerationSettingsPage::OnCheckBoxModifyProject(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        doc->SetModified(true);
    }
}

wbDialogDocument* wbCPPCodeGenerationSettingsPage::GetSelectedDialogDocument()
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    return doc;
}

void wbCPPCodeGenerationSettingsPage::OnUpdateIfProjectPresent(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(selProject != NULL);
}

void wbCPPCodeGenerationSettingsPage::OnUpdateIfDialogPresent(wxUpdateUIEvent& event)
{
    event.Enable( GetSelectedDialogDocument() != NULL );
}

void wbCPPCodeGenerationSettingsPage::OnUpdateUseIdPrefix(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = GetSelectedDialogDocument() ;
    event.Enable( doc != NULL );
}

void wbCPPCodeGenerationSettingsPage::OnUpdateIdPrefix(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = GetSelectedDialogDocument() ;
    wxCheckBox* checkBox = (wxCheckBox*) FindWindow( ID_CODE_SETTINGS_USE_ID_PREFIX );
    event.Enable( doc && checkBox->GetValue() );
}

void wbCPPCodeGenerationSettingsPage::OnUpdateUseIdSuffix(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = GetSelectedDialogDocument() ;
    event.Enable( doc != NULL );
}

void wbCPPCodeGenerationSettingsPage::OnUpdateIdSuffix(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = GetSelectedDialogDocument() ;
    wxCheckBox* checkBox = (wxCheckBox*) FindWindow( ID_CODE_SETTINGS_USE_ID_SUFFIX );
    event.Enable( doc && checkBox->GetValue() );
}

void wbCPPCodeGenerationSettingsPage::OnUpdateReloadExternalSymbols(wxUpdateUIEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES);
    event.Enable( selProject != NULL && !textCtrl->GetValue().IsEmpty() );
}

wbDialogModuleClientData* wbCPPCodeGenerationSettingsPage::GetProjectClientData()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        return wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    else
        return NULL;
}

bool wbCPPCodeGenerationSettingsPage::TransferDataFromWindow()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        project->SetModified(TRUE);

    return pmSettingsPage::TransferDataFromWindow();
}

void wbCPPCodeGenerationSettingsPage::OnReloadExternalSymbols(wxCommandEvent& event)
{
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData();
    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES);
    if (selProject != NULL && !textCtrl->GetValue().IsEmpty() )
    {
        if (clientData->m_externalSymbolFilenames != textCtrl->GetValue())
        {
            clientData->m_externalSymbolFilenames = textCtrl->GetValue();
            selProject->SetModified(true);
        }
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->ReadExternalSymbols(selProject);
    }
}

/*!
 * Configuration settings
 */

#if wbUSE_CONFIGURABLE_ACCELERATORS

/// Add initial accelerators
void wbAccelerators::Init()
{
}

/// Add or set accel
bool wbAccelerators::SetAccel(const wxString& name, const wxString& accel)
{
    int pos = m_names.Index(name);
    if (pos == wxNOT_FOUND)
    {
        m_names.Add(name);
        m_accels.Add(accel);
    }
    else
    {
        m_accels[pos] = accel;
    }
    return true;
}

/// Find accel
bool wbAccelerators::GetAccel(const wxString& name, wxString& accel)
{
    int pos = m_names.Index(name);
    if (pos != wxNOT_FOUND)
    {
        accel = m_accels[pos];
        return true;
    }
    return false;
}

/// Append accel to menu string, if name found
wxString wbAccelerators::AppendAccel(const wxString& menuLabel, const wxString& name)
{
    int pos = m_names.Index(name);
    if (pos != wxNOT_FOUND)
    {
        wxString accel = m_accels[pos];
        if (!accel.IsEmpty())
        {
            return menuLabel + wxT("\t") + accel;
        }
        else
            return menuLabel;
    }
    else
        return menuLabel;
}

/// Load accels
bool wbAccelerators::Load(const wxString& pathPrefix, wxConfigBase& config)
{
    wxString p = pathPrefix + wxT("/");
    return true;
}

bool wbAccelerators::Load(const wxString& pathPrefix, const wxString& filename)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return Load(pathPrefix, fileConfig);
}

/// Save accels
bool wbAccelerators::Save(const wxString& pathPrefix, wxConfigBase& config)
{
    wxString p = pathPrefix + wxT("/");
    return true;
}

bool wbAccelerators::Save(const wxString& pathPrefix, const wxString& filename)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return Save(pathPrefix, fileConfig);
}

#endif
