/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedinitialpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:17:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDINITIALPAGE_H_
#define _WBGETTINGSTARTEDINITIALPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/wizard.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbGettingStartedWizardAuthorPage;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_WBGETTINGSTARTEDWIZARDAUTHORPAGE 13801
#define ID_GETTINGSTARTED_AUTHOR 13802
#define ID_GETTINGSTARTED_COPYRIGHT 13803
#define ID_GETTINGSTARTED_DEFAULT_PROJECT_FOLDER 13804
#define ID_GETTINGSTARTED_DEFAULT_PROJECT_BROWSE 13805
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbGettingStartedWizardAuthorPage class declaration
 */

class wbGettingStartedWizardAuthorPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizardAuthorPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizardAuthorPage();

    wbGettingStartedWizardAuthorPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbGettingStartedWizardAuthorPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbGettingStartedWizardAuthorPage event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GETTINGSTARTED_DEFAULT_PROJECT_BROWSE
    void OnGettingstartedDefaultProjectBrowseClick( wxCommandEvent& event );

////@end wbGettingStartedWizardAuthorPage event handler declarations

////@begin wbGettingStartedWizardAuthorPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizardAuthorPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizardAuthorPage member variables
    wxStaticText* m_initialMsg;
    wxStaticText* m_authorDetailsMsgCtrl;
    wxStaticText* m_defaultProjectsMsg;
    wxTextCtrl* m_defaultProjectFolder;
////@end wbGettingStartedWizardAuthorPage member variables
};

#endif
    // _WBGETTINGSTARTEDINITIALPAGE_H_
