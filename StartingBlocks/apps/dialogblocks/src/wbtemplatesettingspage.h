/////////////////////////////////////////////////////////////////////////////
// Name:        wbtemplatesettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     08/22/04 16:41:27
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBTEMPLATESETTINGSPAGE_H_
#define _WBTEMPLATESETTINGSPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

class wbDialogModuleClientData;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_TEMPLATE_SETTINGS 3200
#define ID_TEMPLATE_SETTINGS_STATIC 3201
#define ID_TEMPLATE_SETTINGS_CHOICE 3203
#define ID_TEMPLATE_SETTINGS_TEMPLATE 3204
#define ID_TEMPLATE_SETTINGS_KEYWORDS 3202
#define ID_TEMPLATE_SETTINGS_INSERT_KEYWORD 3205
#define SYMBOL_WBTEMPLATESETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBTEMPLATESETTINGSPAGE_TITLE _("Template Settings Page")
#define SYMBOL_WBTEMPLATESETTINGSPAGE_IDNAME ID_TEMPLATE_SETTINGS
#define SYMBOL_WBTEMPLATESETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBTEMPLATESETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
#ifndef wxFIXED_MINSIZE
#define wxFIXED_MINSIZE 0
#endif

/*!
 * wbTemplateSettingsPage class declaration
 */

class wbTemplateSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbTemplateSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbTemplateSettingsPage( );
    wbTemplateSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBTEMPLATESETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBTEMPLATESETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBTEMPLATESETTINGSPAGE_SIZE, long style = SYMBOL_WBTEMPLATESETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBTEMPLATESETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBTEMPLATESETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBTEMPLATESETTINGSPAGE_SIZE, long style = SYMBOL_WBTEMPLATESETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Sets the validators according to the current template setting
    void SetValidators();

    /// Data transfer
    bool TransferDataFromWindow();

    wbDialogModuleClientData* GetProjectClientData();

////@begin wbTemplateSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_STATIC
    void OnTemplateSettingsStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEMPLATE_SETTINGS_CHOICE
    void OnTemplateSettingsChoiceSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_CHOICE
    void OnTemplateSettingsChoiceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_TEMPLATE
    void OnTemplateSettingsTemplateUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_KEYWORDS
    void OnTemplateSettingsKeywordsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEMPLATE_SETTINGS_INSERT_KEYWORD
    void OnTemplateSettingsInsertKeywordClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEMPLATE_SETTINGS_INSERT_KEYWORD
    void OnTemplateSettingsInsertKeywordUpdate( wxUpdateUIEvent& event );

////@end wbTemplateSettingsPage event handler declarations

////@begin wbTemplateSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbTemplateSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbTemplateSettingsPage member variables
////@end wbTemplateSettingsPage member variables

    int m_currentTemplate;
};

#endif
    // _WBTEMPLATESETTINGSPAGE_H_
