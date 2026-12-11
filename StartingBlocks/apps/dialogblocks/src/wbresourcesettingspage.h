/////////////////////////////////////////////////////////////////////////////
// Name:        wbresourcesettingspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/03/04 12:33:08
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBRESOURCESETTINGSPAGE_H_
#define _WBRESOURCESETTINGSPAGE_H_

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

class wbDialogModuleClientData;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_RESOURCE_SETTINGS 3300
#define ID_RESOURCE_SETTINGS_STATIC 3303
#define ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME 3304
#define ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME 3302
#define ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME 3305
#define ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES 3038
#define ID_RESOURCE_SETTINGS_CREATE_ARCHIVE 3039
#define ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME 3040
#define ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE 3041
#define ID_RESOURCE_SETTINGS_CREATE_CPP 3042
#define ID_RESOURCE_SETTINGS_CPP_FILENAME 3043
#define ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE 3044
#define ID_RESOURCE_SETTINGS_ADD_ALL_IMAGES 3047
#define SYMBOL_WBRESOURCESETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBRESOURCESETTINGSPAGE_TITLE _("Resource Settings Page")
#define SYMBOL_WBRESOURCESETTINGSPAGE_IDNAME ID_RESOURCE_SETTINGS
#define SYMBOL_WBRESOURCESETTINGSPAGE_SIZE wxSize(400, 300)
#define SYMBOL_WBRESOURCESETTINGSPAGE_POSITION wxDefaultPosition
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
 * wbResourceSettingsPage class declaration
 */

class wbResourceSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbResourceSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbResourceSettingsPage( );
    wbResourceSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBRESOURCESETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBRESOURCESETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBRESOURCESETTINGSPAGE_SIZE, long style = SYMBOL_WBRESOURCESETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBRESOURCESETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBRESOURCESETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBRESOURCESETTINGSPAGE_SIZE, long style = SYMBOL_WBRESOURCESETTINGSPAGE_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    wbDialogModuleClientData* GetProjectClientData();

    void OnUpdateIfProjectPresent(wxUpdateUIEvent& event);

////@begin wbResourceSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_STATIC
    void OnResourceSettingsStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_CLASSNAME
    void OnResourceSettingsResourceClassnameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_HEADER_FILENAME
    void OnResourceSettingsResourceHeaderFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_RESOURCE_IMPLEMENTATION_FILENAME
    void OnResourceSettingsResourceImplementationFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_SEPARATE_RESOURCE_FILES
    void OnResourceSettingsSeparateResourceFilesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CREATE_ARCHIVE
    void OnResourceSettingsCreateArchiveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ARCHIVE_FILENAME
    void OnResourceSettingsArchiveFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE
    void OnResourceSettingsArchiveBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ARCHIVE_BROWSE
    void OnResourceSettingsArchiveBrowseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CREATE_CPP
    void OnResourceSettingsCreateCppUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME
    void OnResourceSettingsCppFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE
    void OnResourceSettingsCppFilenameBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_CPP_FILENAME_BROWSE
    void OnResourceSettingsCppFilenameBrowseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RESOURCE_SETTINGS_ADD_ALL_IMAGES
    void OnResourceSettingsAddAllImagesUpdate( wxUpdateUIEvent& event );

////@end wbResourceSettingsPage event handler declarations

////@begin wbResourceSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbResourceSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbResourceSettingsPage member variables
    wxBoxSizer* m_archiveSizer;
    wxBoxSizer* m_CPPXRCSizer;
    wxCheckBox* m_addAllImagesCtrl;
////@end wbResourceSettingsPage member variables

    bool m_separateXRCFiles;
};

#endif
    // _WBRESOURCESETTINGSPAGE_H_
