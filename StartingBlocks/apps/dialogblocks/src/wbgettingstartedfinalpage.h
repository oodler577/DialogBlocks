/////////////////////////////////////////////////////////////////////////////
// Name:        wbgettingstartedfinalpage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     23/03/2007 11:15:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBGETTINGSTARTEDFINALPAGE_H_
#define _WBGETTINGSTARTEDFINALPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/wizard.h"
#include "wx/html/htmlwin.h"
////@end includes

#include "wbutils.h"
#include "welcomedlg.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbGettingStartedWizardFinalPage;
class wbWelcomeHtmlWindow;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_GETTINGSTARTED_FINAL_PAGE 13842
#define ID_GETTINGSTARTED_FINAL_HTMLWINDOW 13843
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbGettingStartedWizardFinalPage class declaration
 */

class wbGettingStartedWizardFinalPage: public wxWizardPageSimple
{    
    DECLARE_DYNAMIC_CLASS( wbGettingStartedWizardFinalPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGettingStartedWizardFinalPage();

    wbGettingStartedWizardFinalPage( wxWizard* parent );

    /// Creation
    bool Create( wxWizard* parent );

    /// Destructor
    ~wbGettingStartedWizardFinalPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Get previous page
    virtual wxWizardPage* GetPrev() const;

////@begin wbGettingStartedWizardFinalPage event handler declarations

////@end wbGettingStartedWizardFinalPage event handler declarations

////@begin wbGettingStartedWizardFinalPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGettingStartedWizardFinalPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGettingStartedWizardFinalPage member variables
    wbWelcomeHtmlWindow* m_htmlWindow;
////@end wbGettingStartedWizardFinalPage member variables
};

#endif
    // _WBGETTINGSTARTEDFINALPAGE_H_
