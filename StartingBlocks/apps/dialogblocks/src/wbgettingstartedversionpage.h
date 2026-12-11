/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedversionpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/03/2007 17:19:23
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDVERSIONPAGE_H_
#define _WBGETTINGSTARTEDVERSIONPAGE_H_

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
class wbGettingStartedWizardFrameworkVersionPage;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GETTINGSTARTEDWIZARD_WXVERSION 13815
#define ID_GETTINGSTARTED_WX_VERSION_COMBO 13816
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbGettingStartedWizardFrameworkVersionPage class declaration
 */

class wbGettingStartedWizardFrameworkVersionPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizardFrameworkVersionPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizardFrameworkVersionPage();

    wbGettingStartedWizardFrameworkVersionPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbGettingStartedWizardFrameworkVersionPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    /// Get next page
    virtual wxWizardPage* GetNext() const;

////@begin wbGettingStartedWizardFrameworkVersionPage event handler declarations

////@end wbGettingStartedWizardFrameworkVersionPage event handler declarations

////@begin wbGettingStartedWizardFrameworkVersionPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizardFrameworkVersionPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizardFrameworkVersionPage member variables
    wxComboBox* m_wxVersionCtrl;
////@end wbGettingStartedWizardFrameworkVersionPage member variables
};

#endif
    // _WBGETTINGSTARTEDVERSIONPAGE_H_
