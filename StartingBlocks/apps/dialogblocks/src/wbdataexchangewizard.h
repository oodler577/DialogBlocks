/////////////////////////////////////////////////////////////////////////////
// Name:        wbdataexchangewizard.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     30/06/2007 11:01:33
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBDATAEXCHANGEWIZARD_H_
#define _WBDATAEXCHANGEWIZARD_H_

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
class wbDataExchangeWizardClassPage;
class wxBoxSizer;
class wbDataExchangeWizardClassLocationPage;
class wbDataExchangeWizardDataSourcePage;
class wbDataExchangeWizardFilenamePage;
class wbDataExchangeWizardFinishPage;
////@end forward declarations

class wbProxy;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_DATAEXCHANGEWIZARD 14100
#define ID_DATAEXCHANGEWIZARD_CLASS_PAGE 14101
#define ID_DATAEXCHANGEWIZARD_CLASS_NAME 14102
#define ID_DATAEXCHANGEWIZARD_BASE_CLASS_NAME 14103
#define ID_DATAEXCHANGE_WIZARD_CLASS_LOCATION_PAGE 14108
#define ID_DATAEXCHANGEWIZARD_CREATE_NEW_CLASS 14109
#define ID_DATAEXCHANGEWIZARD_USE_EXISTING_CLASS 14110
#define ID_DATAEXCHANGEWIZARD_WINDOW_CLASS 14112
#define ID_DATAEXCHANGEWIZARD_USE_EXTERNAL_CLASS 14111
#define ID_DATAEXCHANGEWIZARD_DATA_SOURCE_PAGE 14113
#define ID_DATAEXCHANGEWIZARD_DATA_SOURCE 14114
#define ID_DATAEXCHANGEWIZARD_FILENAME_PAGE 14104
#define ID_DATAEXCHANGEWIZARD_HEADER_FILENAME 14105
#define ID_DATAEXCHANGEWIZARD_IMPLEMENTATION_FILENAME 14106
#define ID_DATAEXCHANGEWIZARD_FINISH_PAGE 14107
#define SYMBOL_WBDATAEXCHANGEWIZARD_IDNAME ID_DATAEXCHANGEWIZARD
////@end control identifiers


/*!
 * wbDataExchangeWizard class declaration
 */

class wbDataExchangeWizard: public wxScrollingWizard
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizard )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizard();
    wbDataExchangeWizard( wxWindow* parent, wxWindowID id = SYMBOL_WBDATAEXCHANGEWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBDATAEXCHANGEWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );

    /// Destructor
    ~wbDataExchangeWizard();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Gets the single instance
    static wbDataExchangeWizard* GetDataExchangeWizard() { return sm_dataExchangeWizard; }

    /// Set/get relevant proxy
    wbProxy* GetProxy() const { return m_proxy; }
    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }

////@begin wbDataExchangeWizard event handler declarations

    /// wxEVT_WIZARD_HELP event handler for ID_DATAEXCHANGEWIZARD
    void OnDataexchangewizardHelp( wxWizardEvent& event );

////@end wbDataExchangeWizard event handler declarations

////@begin wbDataExchangeWizard member function declarations

    /// Runs the wizard
    bool Run();

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizard member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizard member variables
    wbDataExchangeWizardClassPage* m_classPage;
    wbDataExchangeWizardClassLocationPage* m_classLocationPage;
    wbDataExchangeWizardDataSourcePage* m_dataSourcePage;
    wbDataExchangeWizardFilenamePage* m_filenamePage;
    wbDataExchangeWizardFinishPage* m_finishPage;
////@end wbDataExchangeWizard member variables

    static wbDataExchangeWizard* sm_dataExchangeWizard;
    wbProxy* m_proxy;
};

/*!
 * wbDataExchangeWizardClassPage class declaration
 */

class wbDataExchangeWizardClassPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizardClassPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizardClassPage();

    wbDataExchangeWizardClassPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbDataExchangeWizardClassPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbDataExchangeWizardClassPage event handler declarations

////@end wbDataExchangeWizardClassPage event handler declarations

////@begin wbDataExchangeWizardClassPage member function declarations

    wxString GetBaseClass() const { return m_baseClassName ; }
    void SetBaseClass(wxString value) { m_baseClassName = value ; }

    wxString GetClassName() const { return m_className ; }
    void SetClassName(wxString value) { m_className = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizardClassPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizardClassPage member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_initalPageExtraMsgCtrl;
    wxTextCtrl* m_dataClassNameCtrl;
    wxTextCtrl* m_dataBaseClassNameCtrl;
    wxString m_baseClassName;
    wxString m_className;
////@end wbDataExchangeWizardClassPage member variables
};

/*!
 * wbDataExchangeWizardFilenamePage class declaration
 */

class wbDataExchangeWizardFilenamePage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizardFilenamePage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizardFilenamePage();

    wbDataExchangeWizardFilenamePage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbDataExchangeWizardFilenamePage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Transfer data to window
    virtual bool TransferDataToWindow();

////@begin wbDataExchangeWizardFilenamePage event handler declarations

////@end wbDataExchangeWizardFilenamePage event handler declarations

////@begin wbDataExchangeWizardFilenamePage member function declarations

    wxString GetHeaderFilename() const { return m_headerFilename ; }
    void SetHeaderFilename(wxString value) { m_headerFilename = value ; }

    wxString GetImplementationFilename() const { return m_implementationFilename ; }
    void SetImplementationFilename(wxString value) { m_implementationFilename = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizardFilenamePage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizardFilenamePage member variables
    wxTextCtrl* m_headerFilenameCtrl;
    wxTextCtrl* m_implementationFilenameCtrl;
    wxString m_headerFilename;
    wxString m_implementationFilename;
////@end wbDataExchangeWizardFilenamePage member variables
};

/*!
 * wbDataExchangeWizardFinishPage class declaration
 */

class wbDataExchangeWizardFinishPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizardFinishPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizardFinishPage();

    wbDataExchangeWizardFinishPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbDataExchangeWizardFinishPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Page order
    virtual wxWizardPage* GetPrev() const;

////@begin wbDataExchangeWizardFinishPage event handler declarations

////@end wbDataExchangeWizardFinishPage event handler declarations

////@begin wbDataExchangeWizardFinishPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizardFinishPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizardFinishPage member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_finishPageExtraMsgCtrl;
////@end wbDataExchangeWizardFinishPage member variables
};

/*!
 * wbDataExchangeWizardClassLocationPage class declaration
 */

class wbDataExchangeWizardClassLocationPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizardClassLocationPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizardClassLocationPage();

    wbDataExchangeWizardClassLocationPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbDataExchangeWizardClassLocationPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data to window
    virtual bool TransferDataToWindow();

////@begin wbDataExchangeWizardClassLocationPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_DATAEXCHANGEWIZARD_WINDOW_CLASS
    void OnDataexchangewizardWindowClassUpdate( wxUpdateUIEvent& event );

////@end wbDataExchangeWizardClassLocationPage event handler declarations

////@begin wbDataExchangeWizardClassLocationPage member function declarations

    bool GetCreateNewClass() const { return m_createNewClass ; }
    void SetCreateNewClass(bool value) { m_createNewClass = value ; }

    bool GetUseExistingClass() const { return m_useExistingClass ; }
    void SetUseExistingClass(bool value) { m_useExistingClass = value ; }

    bool GetUseExternalClass() const { return m_useExternalClass ; }
    void SetUseExternalClass(bool value) { m_useExternalClass = value ; }

    wxString GetWindowClass() const { return m_windowClass ; }
    void SetWindowClass(wxString value) { m_windowClass = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizardClassLocationPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizardClassLocationPage member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_dataClassLocationMsg;
    wxRadioButton* m_createNewClassCtrl;
    wxRadioButton* m_useExistingClassCtrl;
    wxComboBox* m_windowClassCtrl;
    wxRadioButton* m_useExternalClassCtrl;
    wxBoxSizer* m_externalDataClassMsgSizer;
    bool m_createNewClass;
    bool m_useExistingClass;
    bool m_useExternalClass;
    wxString m_windowClass;
////@end wbDataExchangeWizardClassLocationPage member variables
};

/*!
 * wbDataExchangeWizardDataSourcePage class declaration
 */

class wbDataExchangeWizardDataSourcePage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbDataExchangeWizardDataSourcePage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbDataExchangeWizardDataSourcePage();

    wbDataExchangeWizardDataSourcePage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbDataExchangeWizardDataSourcePage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data to window
    virtual bool TransferDataToWindow();

    /// Page order
    virtual wxWizardPage* GetNext() const;

////@begin wbDataExchangeWizardDataSourcePage event handler declarations

////@end wbDataExchangeWizardDataSourcePage event handler declarations

////@begin wbDataExchangeWizardDataSourcePage member function declarations

    wxString GetDataSource() const { return m_dataSource ; }
    void SetDataSource(wxString value) { m_dataSource = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbDataExchangeWizardDataSourcePage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbDataExchangeWizardDataSourcePage member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_dataSourceExtraMsg;
    wxTextCtrl* m_dataSourceCtrl;
    wxString m_dataSource;
////@end wbDataExchangeWizardDataSourcePage member variables
};

#endif
    // _WBDATAEXCHANGEWIZARD_H_
