/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewprojectwizard.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     09/06/04 17:26:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBNEWPROJECTWIZARD_H_
#define _WBNEWPROJECTWIZARD_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/wizard.h"
#include "wx/valgen.h"
////@end includes

#include "uiutils/scrollingwizard.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbNewProjectInitialDetailsPage;
class wbNewProjectWizardXRCPage;
class wbNewProjectWizardAppPage;
class wbNewProjectWizardConfigsPage;
class wbNewProjectWizardAppKindPage;
class wbNewProjectWizardDetailsPage;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_WIZARD 3600
#define ID_NEWPROJECT_WIZARD_INITIAL_DETAILS 3601
#define ID_NEWPROJECT_WIZARD_PROJECT_NAME 3608
#define ID_NEWPROJECT_WIZARD_PROJECT_FILENAME 3604
#define ID_NEWPROJECT_WIZARD_PROJECT_BROWSE 3605
#define ID_NEWPROJECT_WIZARD_USE_TEMPLATE 3622
#define ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME 3620
#define ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE 3621
#define ID_NEWPROJECT_WIZARD_AUTHOR 3606
#define ID_NEWPROJECT_WIZARD_COPYRIGHT 3607
#define ID_NEWPROJECT_WIZARD_XRC_PAGE 3602
#define ID_NEWPROJECT_WIZARD_WORKING_MODE 3624
#define ID_NEWPROJECT_WIZARD_XRC_FILENAME 3609
#define ID_NEWPROJECT_WIZARD_APP_PAGE 3603
#define ID_NEWPROJECT_WIZARD_GENERATE_APP 3610
#define ID_NEWPROJECT_WIZARD_APPCLASS_NAME 3611
#define ID_NEWPROJECT_WIZARD_APPCLASS_HEADER 3612
#define ID_NEWPROJECT_WIZARD_APPCLASS_IMPLEMENTATION 3613
#define ID_NEWPROJECT_WIZARD_CONFIGS_PAGE 3614
#define ID_NEWPROJECT_WIZARD_CONFIGS_PANEL 3623
#define ID_NEWPROJECT_WIZARD_APP_KINDS_PAGE 3625
#define ID_NEWPROJECT_WIZARD_APP_KIND 3626
#define ID_NEWPROJECT_WIZARD_DETAILS_PAGE 3616
#define ID_NEWPROJECT_WIZARD_DETAILS_PAGE_LABEL 3619
#define ID_NEWPROJECT_DETAILS_PAGE_ENCODING_COMBO 3617
#define ID_NEWPROJECT_DETAILS_PAGE_XRC_ENCODING_COMBO 3615
#define ID_NEWPROJECT_DETAILS_PAGE_PROJECT_ENCODING_COMBOBOX 3618
#define SYMBOL_WBNEWPROJECTWIZARD_IDNAME ID_WIZARD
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
 * wbNewProjectWizard class declaration
 */

class wbNewProjectWizard: public wxScrollingWizard
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizard )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizard( );
    wbNewProjectWizard( wxWindow* parent, wxWindowID id = SYMBOL_WBNEWPROJECTWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );
    ~wbNewProjectWizard( );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBNEWPROJECTWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );

    /// Creates the controls and sizers
    void CreateControls();

    /// Apply or delete the configurations, according to whether project is NULL
    void ApplyOrDeleteConfigurations(pmProject* project);

////@begin wbNewProjectWizard event handler declarations

    /// wxEVT_WIZARD_HELP event handler for ID_WIZARD
    void OnWizardHelp( wxWizardEvent& event );

////@end wbNewProjectWizard event handler declarations

////@begin wbNewProjectWizard member function declarations

    /// Runs the wizard
    bool Run();

    wxString GetAppClassHeader() const { return m_appClassHeader ; }
    void SetAppClassHeader(wxString value) { m_appClassHeader = value ; }

    wxString GetAppClassImplementation() const { return m_appClassImplementation ; }
    void SetAppClassImplementation(wxString value) { m_appClassImplementation = value ; }

    wxString GetAppClassName() const { return m_appClassName ; }
    void SetAppClassName(wxString value) { m_appClassName = value ; }

    wxString GetPaletteModuleName() const { return m_appKindName ; }
    void SetPaletteModuleName(wxString value) { m_appKindName = value ; }

    wxString GetCopyright() const { return m_copyright ; }
    void SetCopyright(wxString value) { m_copyright = value ; }

    bool GetGenerateAppClass() const { return m_generateAppClass ; }
    void SetGenerateAppClass(bool value) { m_generateAppClass = value ; }

    wxString GetProjectEncoding() const { return m_projectEncoding ; }
    void SetProjectEncoding(wxString value) { m_projectEncoding = value ; }

    wxString GetProjectFilename() const { return m_projectFilename ; }
    void SetProjectFilename(wxString value) { m_projectFilename = value ; }

    wxString GetProjectFolder() const { return m_projectFolder ; }
    void SetProjectFolder(wxString value) { m_projectFolder = value ; }

    wxString GetSourceEncoding() const { return m_sourceEncoding ; }
    void SetSourceEncoding(wxString value) { m_sourceEncoding = value ; }

    wxString GetTemplateFilename() const { return m_templateFilename ; }
    void SetTemplateFilename(wxString value) { m_templateFilename = value ; }

    bool GetUseTemplate() const { return m_useTemplate ; }
    void SetUseTemplate(bool value) { m_useTemplate = value ; }

    wxString GetUserName() const { return m_userName ; }
    void SetUserName(wxString value) { m_userName = value ; }

    int GetWorkingMode() const { return m_workingMode ; }
    void SetWorkingMode(int value) { m_workingMode = value ; }

    wxString GetXrcEncoding() const { return m_xrcEncoding ; }
    void SetXrcEncoding(wxString value) { m_xrcEncoding = value ; }

    wxString GetXrcFilename() const { return m_xrcFilename ; }
    void SetXrcFilename(wxString value) { m_xrcFilename = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizard member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizard member variables
    wbNewProjectInitialDetailsPage* m_initialDetailsPage;
    wbNewProjectWizardXRCPage* m_xrcPage;
    wbNewProjectWizardAppPage* m_appPage;
    wbNewProjectWizardConfigsPage* m_configsPage;
#if defined(USE_PALETTE_MODULES)
    wbNewProjectWizardAppKindPage* m_appKindPage;
#endif
    wbNewProjectWizardDetailsPage* m_encodingsPage;
    wxString m_appClassHeader;
    wxString m_appClassImplementation;
    wxString m_appClassName;
    wxString m_appKindName;
    wxString m_copyright;
    bool m_generateAppClass;
    wxString m_projectEncoding;
    wxString m_projectFilename;
    wxString m_projectFolder;
    wxString m_sourceEncoding;
    wxString m_templateFilename;
    bool m_useTemplate;
    wxString m_userName;
    int m_workingMode;
    wxString m_xrcEncoding;
    wxString m_xrcFilename;
////@end wbNewProjectWizard member variables

    // wxList  m_configurations;

    pmProject*  m_tempProject;
};

/*!
 * wbNewProjectInitialDetailsPage class declaration
 */

class wbNewProjectInitialDetailsPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectInitialDetailsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectInitialDetailsPage( );

    wbNewProjectInitialDetailsPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

////@begin wbNewProjectInitialDetailsPage event handler declarations

    /// wxEVT_WIZARD_PAGE_CHANGING event handler for ID_NEWPROJECT_WIZARD_INITIAL_DETAILS
    void OnNewprojectWizardInitialDetailsPageChanging( wxWizardEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEWPROJECT_WIZARD_PROJECT_BROWSE
    void OnNewprojectWizardProjectBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_FILENAME
    void OnNewprojectWizardTemplateFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE
    void OnNewprojectWizardTemplateBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEWPROJECT_WIZARD_TEMPLATE_BROWSE
    void OnNewprojectWizardTemplateBrowseUpdate( wxUpdateUIEvent& event );

////@end wbNewProjectInitialDetailsPage event handler declarations

////@begin wbNewProjectInitialDetailsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectInitialDetailsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectInitialDetailsPage member variables
    wxStaticText* m_initialDetailsExtraMsg;
    wxTextCtrl* m_projectNameCtrl;
    wxComboBox* m_projectFolderCtrl;
    wxComboBox* m_projectTemplateCtrl;
    wxTextCtrl* m_userNameCtrl;
    wxTextCtrl* m_copyrightCtrl;
////@end wbNewProjectInitialDetailsPage member variables
};

/*!
 * wbNewProjectWizardXRCPage class declaration
 */

class wbNewProjectWizardXRCPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizardXRCPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizardXRCPage( );

    wbNewProjectWizardXRCPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

    /// Get next page
    virtual wxWizardPage* GetNext() const;
    
////@begin wbNewProjectWizardXRCPage event handler declarations

////@end wbNewProjectWizardXRCPage event handler declarations

////@begin wbNewProjectWizardXRCPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizardXRCPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizardXRCPage member variables
////@end wbNewProjectWizardXRCPage member variables
};

/*!
 * wbNewProjectWizardAppPage class declaration
 */

class wbNewProjectWizardAppPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizardAppPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizardAppPage( );

    wbNewProjectWizardAppPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

////@begin wbNewProjectWizardAppPage event handler declarations

    /// wxEVT_WIZARD_PAGE_CHANGING event handler for ID_NEWPROJECT_WIZARD_APP_PAGE
    void OnNewprojectWizardAppPagePageChanging( wxWizardEvent& event );

////@end wbNewProjectWizardAppPage event handler declarations

////@begin wbNewProjectWizardAppPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizardAppPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizardAppPage member variables
    wxStaticText* m_appExtraMsgCtrl;
////@end wbNewProjectWizardAppPage member variables
};

/*!
 * wbNewProjectWizardConfigsPage class declaration
 */

class wbNewProjectWizardConfigsPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizardConfigsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizardConfigsPage( );

    wbNewProjectWizardConfigsPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

    /// Get previous page
    virtual wxWizardPage* GetPrev() const;
    
////@begin wbNewProjectWizardConfigsPage event handler declarations

////@end wbNewProjectWizardConfigsPage event handler declarations

////@begin wbNewProjectWizardConfigsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizardConfigsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizardConfigsPage member variables
////@end wbNewProjectWizardConfigsPage member variables
};

/*!
 * wbNewProjectWizardDetailsPage class declaration
 */

class wbNewProjectWizardDetailsPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizardDetailsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizardDetailsPage( );

    wbNewProjectWizardDetailsPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

////@begin wbNewProjectWizardDetailsPage event handler declarations

////@end wbNewProjectWizardDetailsPage event handler declarations

////@begin wbNewProjectWizardDetailsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizardDetailsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizardDetailsPage member variables
    wxComboBox* m_sourceEncodingCombo;
    wxComboBox* m_xrcEncodingCombo;
    wxComboBox* m_projectEncodingCombo;
////@end wbNewProjectWizardDetailsPage member variables
};

#if wbUSE_PALETTE_MODULES

/*!
 * wbNewProjectWizardAppKindPage class declaration
 */

class wbNewProjectWizardAppKindPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbNewProjectWizardAppKindPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbNewProjectWizardAppKindPage();

    wbNewProjectWizardAppKindPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbNewProjectWizardAppKindPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Sets the palette set
    void SetAppKind(int i);

    /// Gets the wizard
    wbNewProjectWizard* GetWizard() { return (wbNewProjectWizard*) GetParent(); }

////@begin wbNewProjectWizardAppKindPage event handler declarations

#if defined(USE_PALETTE_MODULES)
    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_NEWPROJECT_WIZARD_APP_KIND
    void OnNewprojectWizardAppKindSelected( wxCommandEvent& event );

#endif
////@end wbNewProjectWizardAppKindPage event handler declarations

////@begin wbNewProjectWizardAppKindPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbNewProjectWizardAppKindPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbNewProjectWizardAppKindPage member variables
#if defined(USE_PALETTE_MODULES)
    wxComboBox* m_appKindCtrl;
#endif
#if defined(USE_PALETTE_MODULES)
    wxStaticText* m_appKindDescription;
#endif
////@end wbNewProjectWizardAppKindPage member variables

    bool m_ignoreUpdates;
};

#endif
    // wbUSE_PALETTE_MODULES

#endif
    // _WBNEWPROJECTWIZARD_H_
