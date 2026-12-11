/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedlocationspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:18:45
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDLOCATIONSPAGE_H_
#define _WBGETTINGSTARTEDLOCATIONSPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/wizard.h"
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbGettingStartedWizardFrameworkLocationDetailsPage;
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GETTINGSTARTEDWIZARD_WXDETAILS 13806
#define ID_GETTINGSTARTED_SPECIFIC_LOCATION_RADIO 13807
#define ID_GETTINGSTARTED_WXWIN_LOCATION 13808
#define ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE 13809
#define ID_GETTINGSTARTED_WXCONFIG_LOCATION_RADIO 13810
#define ID_GETTINGSTARTED_WXCONFIG_LOCATION_CHECKBOX 13811
#define ID_GETTINGSTARTED_WXCONFIG_LOCATION 13812
#define ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE 13813
#define ID_GETTINGSTARTED_NO_LOCATION_RADIO 13814
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbGettingStartedWizardFrameworkLocationDetailsPage class declaration
 */

class wbGettingStartedWizardFrameworkLocationDetailsPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizardFrameworkLocationDetailsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizardFrameworkLocationDetailsPage();

    wbGettingStartedWizardFrameworkLocationDetailsPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbGettingStartedWizardFrameworkLocationDetailsPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

////@begin wbGettingStartedWizardFrameworkLocationDetailsPage event handler declarations

    /// wxEVT_WIZARD_PAGE_CHANGING event handler for ID_GETTINGSTARTEDWIZARD_WXDETAILS
    void OnGettingstartedwizardWxdetailsPageChanging( wxWizardEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXWIN_LOCATION
    void OnGettingstartedWxwinLocationUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE
    void OnGettingstartedWxwinLocationBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXWIN_LOCATION_BROWSE
    void OnGettingstartedWxwinLocationBrowseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_CHECKBOX
    void OnGettingstartedWxconfigLocationCheckboxUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION
    void OnGettingstartedWxconfigLocationUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE
    void OnGettingstartedWxconfigLocationBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_GETTINGSTARTED_WXCONFIG_LOCATION_BROWSE
    void OnGettingstartedWxconfigLocationBrowseUpdate( wxUpdateUIEvent& event );

////@end wbGettingStartedWizardFrameworkLocationDetailsPage event handler declarations

////@begin wbGettingStartedWizardFrameworkLocationDetailsPage member function declarations

    bool GetSpecificLocation() const { return m_specificLocation ; }
    void SetSpecificLocation(bool value) { m_specificLocation = value ; }

    bool GetUseNone() const { return m_useNone ; }
    void SetUseNone(bool value) { m_useNone = value ; }

    bool GetUseWxConfig() const { return m_useWxConfig ; }
    void SetUseWxConfig(bool value) { m_useWxConfig = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizardFrameworkLocationDetailsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizardFrameworkLocationDetailsPage member variables
    wxBoxSizer* m_parentSizer;
    wxStaticText* m_infoCtrl1;
    wxRadioButton* m_specificLocationRadio;
    wxBoxSizer* m_infoParentSizer2;
    wxStaticText* m_infoCtrl2;
    wxTextCtrl* m_toolkitRootTextCtrl;
    wxRadioButton* m_wxConfigRadio;
    wxBoxSizer* m_infoParentSizer3;
    wxStaticText* m_infoCtrl3;
    wxCheckBox* m_useSpecificConfigCheckBox;
    wxTextCtrl* m_wxConfigTextCtrl;
    wxRadioButton* m_noLocationRadio;
    bool m_specificLocation;
    bool m_useNone;
    bool m_useWxConfig;
////@end wbGettingStartedWizardFrameworkLocationDetailsPage member variables
};

#endif
    // _WBGETTINGSTARTEDLOCATIONSPAGE_H_
