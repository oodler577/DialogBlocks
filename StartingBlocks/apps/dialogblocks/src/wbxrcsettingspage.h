/////////////////////////////////////////////////////////////////////////////
// Name:        wbxrcsettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     17/02/2006 12:14:43
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBXRCSETTINGSPAGE_H_
#define _WBXRCSETTINGSPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_XRC_SETTINGS 3030
#define ID_XRC_SETTINGS_STATIC 3033
#define ID_CODE_SETTINGS_WORKING_MODE_PROJECT 3049
#define ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT_LABEL 3045
#define ID_CODE_SETTINGS_WORKING_MODE_THIS_ELEMENT 3032
#define ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC 3046
#define ID_CODE_SETTINGS_XRC_FILENAME 3034
#define ID_CODE_SETTINGS_XRC_BROWSE 3035
#define ID_CODE_SETTINGS_RESOURCE_PREFIX 3037
#define ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH 3036
#define ID_XRC_SETTINGS_GENERATE_ID 3031
#define ID_XRC_SETTINGS_USE_NAME_PROPERTY 3038
#define ID_XRC_SETTINGS_GENERATE_FOR_XRCED 3048
#define SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_TITLE _("XRC Settings Page")
#define SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_IDNAME ID_XRC_SETTINGS
#define SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbXRCCodeGenerationSettingsPage class declaration
 */

class wbXRCCodeGenerationSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbXRCCodeGenerationSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbXRCCodeGenerationSettingsPage( );
    wbXRCCodeGenerationSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_SIZE, long style = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_SIZE, long style = SYMBOL_WBXRCCODEGENERATIONSETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    void OnUpdateIfProjectPresent(wxUpdateUIEvent& event);
    void OnUpdateXrcThisElement(wxUpdateUIEvent& event);

    wbDialogModuleClientData* GetProjectClientData();
    wbDialogDocument* GetSelectedDialogDocument();

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

////@begin wbXRCCodeGenerationSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_STATIC
    void OnXrcSettingsStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_WORKING_MODE_PROJECT
    void OnCodeSettingsWorkingModeProjectUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_GENERATE_CPP_FOR_XRC_THIS_ELEMENT_LABEL
    void OnCodeSettingsGenerateCppForXrcThisElementLabelUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_WORKING_MODE_THIS_ELEMENT
    void OnCodeSettingsWorkingModeThisElementUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_ALWAYS_GENERATE_XRC
    void OnXrcSettingsAlwaysGenerateXrcUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_XRC_FILENAME
    void OnCodeSettingsXrcFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CODE_SETTINGS_XRC_BROWSE
    void OnCodeSettingsXrcBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_XRC_BROWSE
    void OnCodeSettingsXrcBrowseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CODE_SETTINGS_RESOURCE_PREFIX
    void OnCodeSettingsResourcePrefixUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_RETAIN_RELATIVE_PATH
    void OnXrcSettingsRetainRelativePathUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_GENERATE_ID
    void OnXrcSettingsGenerateIdUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_USE_NAME_PROPERTY
    void OnXrcSettingsUseNamePropertyUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_XRC_SETTINGS_GENERATE_FOR_XRCED
    void OnXrcSettingsGenerateForXrcedUpdate( wxUpdateUIEvent& event );

////@end wbXRCCodeGenerationSettingsPage event handler declarations

////@begin wbXRCCodeGenerationSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbXRCCodeGenerationSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbXRCCodeGenerationSettingsPage member variables
    wxBoxSizer* m_innerSizer;
    wxCheckBox* m_generateForXRCEd;
////@end wbXRCCodeGenerationSettingsPage member variables

    int m_projectWorkingMode;
    int m_elementWorkingMode;
};

#endif
    // _WBXRCSETTINGSPAGE_H_
