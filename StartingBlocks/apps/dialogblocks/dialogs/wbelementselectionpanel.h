/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselectionpanel.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 14:08:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTSELECTIONPANEL_H_
#define _WBELEMENTSELECTIONPANEL_H_

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma interface "wbelementselectionpanel.h"
#endif

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_WBELEMENTSELECTIONPANEL 10007
#define SYMBOL_WBELEMENTSELECTIONPANEL_STYLE 0
#define SYMBOL_WBELEMENTSELECTIONPANEL_TITLE _("Element Selection Panel")
#define SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME ID_WBELEMENTSELECTIONPANEL
#define SYMBOL_WBELEMENTSELECTIONPANEL_SIZE wxSize(400, 300)
#define SYMBOL_WBELEMENTSELECTIONPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbElementSelectionPanel class declaration
 */

class wbElementSelectionPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wbElementSelectionPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementSelectionPanel();
    wbElementSelectionPanel( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBELEMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTIONPANEL_SIZE, long style = SYMBOL_WBELEMENTSELECTIONPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBELEMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTIONPANEL_SIZE, long style = SYMBOL_WBELEMENTSELECTIONPANEL_STYLE );

    /// Destructor
    ~wbElementSelectionPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbElementSelectionPanel event handler declarations
////@end wbElementSelectionPanel event handler declarations

////@begin wbElementSelectionPanel member function declarations
    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbElementSelectionPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbElementSelectionPanel member variables
////@end wbElementSelectionPanel member variables
};

#endif
    // _WBELEMENTSELECTIONPANEL_H_
