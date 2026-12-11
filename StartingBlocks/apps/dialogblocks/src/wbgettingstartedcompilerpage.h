/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedcompilerpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:19:58
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDCOMPILERPAGE_H_
#define _WBGETTINGSTARTEDCOMPILERPAGE_H_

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
class wbGettingStartedWizardCompilerPage;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GETTINGSTARTEDWIZARD_COMPILER 13817
#define ID_GETTINGSTARTED_VC 13818
#define ID_GETTINGSTARTED_VC_DIR 13819
#define ID_GETTINGSTARTED_VC_BROWSE 13820
#define ID_GETTINGSTARTED_VC_COMPILER_VERSION 13821
#define ID_GETTINGSTARTED_PLATFORM_DIR 13822
#define ID_GETTINGSTARTED_PLATFORM_BROWSE 13823
#define ID_GETTINGSTARTED_MSBUILD_DIR 13844
#define ID_GETTINGSTARTED_MSBUILD_BROWSE 13845
#define ID_GETTINGSTARTED_FULL_VC_VERSION 13846
#define ID_GETTINGSTARTED_FULL_SDK_VERSION 13847
#define ID_GETTINGSTARTED_BC 13824
#define ID_GETTINGSTARTED_BC_DIR 13825
#define ID_GETTINGSTARTED_BC_BROWSE 13826
#define ID_GETTINGSTARTED_DM 13827
#define ID_GETTINGSTARTED_DM_DIR 13828
#define ID_GETTINGSTARTED_DM_BROWSE 13829
#define ID_GETTINGSTARTED_WATCOM 13830
#define ID_GETTINGSTARTED_WATCOM_DIR 13831
#define ID_GETTINGSTARTED_WATCOM_BROWSE 13832
#define ID_GETTINGSTARTED_MINGW 13833
#define ID_GETTINGSTARTED_MINGW_DIR 13834
#define ID_GETTINGSTARTED_MINGW_BROWSE 13835
#define ID_GETTINGSTARTED_MYS_DIR 13836
#define ID_GETTINGSTARTED_MSYS_BROWSE 13837
#define ID_GETTINGSTARTED_CYGWIN 13838
#define ID_GETTINGSTARTED_CYGWIN_DIR 13839
#define ID_GETTINGSTARTED_CYGWIN_BROWSE 13840
#define ID_GETTINGSTARTED_GCC 13841
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbGettingStartedWizardCompilerPage class declaration
 */

class wbGettingStartedWizardCompilerPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizardCompilerPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizardCompilerPage();

    wbGettingStartedWizardCompilerPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbGettingStartedWizardCompilerPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    /// Convert integer VS compiler version to string.
    wxString VersionIntToString(int compilerVersion);

    /// Version combo index to 60, 70 etc.
    int ComboIndexToVersion(int idx) const;

    /// Version number to the string used in configurations
    wxString VersionToConfigPropertyValue(int idx) const;

    /// Set deduced full VC++ and SDK versions
    void SetFullVersions();

////@begin wbGettingStartedWizardCompilerPage event handler declarations

#if defined(__WXMSW__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_VC_BROWSE
    void OnGettingStartedCompilerBrowseClick( wxCommandEvent& event );

#endif
#if defined(__WXMSW__)
    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_GETTINGSTARTED_VC_COMPILER_VERSION
    void OnGettingstartedVcCompilerVersionSelected( wxCommandEvent& event );

#endif
#if defined(__WXMSW__)
    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_GETTINGSTARTED_PLATFORM_DIR
    void OnGettingstartedPlatformDirSelected( wxCommandEvent& event );

#endif
#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_DM_BROWSE
    void OnGettingStartedCompilerBrowseClick( wxCommandEvent& event );

#endif
////@end wbGettingStartedWizardCompilerPage event handler declarations

////@begin wbGettingStartedWizardCompilerPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizardCompilerPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizardCompilerPage member variables
#if defined(__WXMSW__)
    wxTextCtrl* m_vcTextCtrl;
#endif
#if defined(__WXMSW__)
    wxComboBox* m_vcVersionCtrl;
#endif
#if defined(__WXMSW__)
    wxComboBox* m_platformTextCtrl;
#endif
#if defined(__WXMSW__)
    wxTextCtrl* m_msBuildTextCtrl;
#endif
#if defined(__WXMSW__)
    wxComboBox* m_fullVCVersionCtrl;
#endif
#if defined(__WXMSW__)
    wxComboBox* m_fullSDKVersionCtrl;
#endif
#if defined(__WXMSW__)
    wxTextCtrl* m_bccTextCtrl;
#endif
#if defined(__NONE__)
    wxTextCtrl* m_dmTextCtrl;
#endif
#if defined(__NONE__)
    wxTextCtrl* m_watcomTextCtrl;
#endif
#if defined(__WXMSW__)
    wxTextCtrl* m_mingwTextCtrl;
#endif
#if defined(__WXMSW__)
    wxTextCtrl* m_msysTextCtrl;
#endif
#if defined(__WXMSW__)
    wxTextCtrl* m_cygwinTextCtrl;
#endif
////@end wbGettingStartedWizardCompilerPage member variables

    wxArrayInt      m_vsVersions;
    wxArrayString   m_vsPathNames;
    wxArrayString   m_vsFolders;

    wxString        m_oldFullVCVersion;
    wxString        m_oldFullSDKVersion;
    
    bool            m_disableEvents;
};

#endif
    // _WBGETTINGSTARTEDCOMPILERPAGE_H_
