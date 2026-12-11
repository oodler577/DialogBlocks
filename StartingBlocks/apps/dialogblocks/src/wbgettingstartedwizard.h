/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedwizard.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:20:27
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDWIZARD_H_
#define _WBGETTINGSTARTEDWIZARD_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/wizard.h"
////@end includes

#include "uiutils/scrollingwizard.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbGettingStartedWizardAuthorPage;
class wbGettingStartedWizardFrameworkLocationDetailsPage;
class wxBoxSizer;
class wbGettingStartedWizardFrameworkVersionPage;
class wbGettingStartedWizardCompilerPage;
class wbGettingStartedWizardFinalPage;
class wbWelcomeHtmlWindow;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GETTINGSTARTEDWIZARD 13800
#define SYMBOL_WBGETTINGSTARTEDWIZARD_IDNAME ID_GETTINGSTARTEDWIZARD
////@end control identifiers

/*!
 * wbGettingStartedWizard class declaration
 */

class wbGettingStartedWizard: public wxScrollingWizard
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizard )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizard();
    wbGettingStartedWizard( wxWindow* parent, wxWindowID id = SYMBOL_WBGETTINGSTARTEDWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBGETTINGSTARTEDWIZARD_IDNAME, const wxPoint& pos = wxDefaultPosition );

    /// Destructor
    ~wbGettingStartedWizard();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Get a pointer to the wizard
    static wbGettingStartedWizard* Get() { return sm_wizard; }

////@begin wbGettingStartedWizard event handler declarations

    /// wxEVT_WIZARD_HELP event handler for ID_GETTINGSTARTEDWIZARD
    void OnGettingstartedwizardHelp( wxWizardEvent& event );

////@end wbGettingStartedWizard event handler declarations

////@begin wbGettingStartedWizard member function declarations

    /// Runs the wizard
    bool Run();

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizard member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizard member variables
    wbGettingStartedWizardAuthorPage* m_startPage;
    wbGettingStartedWizardFrameworkLocationDetailsPage* m_locationDetailsPage;
    wbGettingStartedWizardFrameworkVersionPage* m_versionPage;
#if defined(__WXMSW__)
    wbGettingStartedWizardCompilerPage* m_compilerPage;
#endif
    wbGettingStartedWizardFinalPage* m_finalPage;
////@end wbGettingStartedWizard member variables

    static wbGettingStartedWizard* sm_wizard;
};

#endif
    // _WBGETTINGSTARTEDWIZARD_H_
