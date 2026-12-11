/////////////////////////////////////////////////////////////////////////////
// Name:        multihelpsearch.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/05/2013 16:46:36
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTIHELPSEARCH_H_
#define _MULTIHELPSEARCH_H_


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
#define ID_JOMULTIHELPCOMMANDDESCRIPTIONPANEL 10000
#define SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_STYLE wxTAB_TRAVERSAL
#define SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_TITLE _("joMultiHelpCommandDescriptionPanel")
#define SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_IDNAME ID_JOMULTIHELPCOMMANDDESCRIPTIONPANEL
#define SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_SIZE wxSize(400, 300)
#define SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * joMultiHelpCommandDescriptionPanel class declaration
 */

class joMultiHelpCommandDescriptionPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( joMultiHelpCommandDescriptionPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    joMultiHelpCommandDescriptionPanel();
    joMultiHelpCommandDescriptionPanel( wxWindow* parent, wxWindowID id = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_POSITION, const wxSize& size = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_SIZE, long style = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_POSITION, const wxSize& size = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_SIZE, long style = SYMBOL_JOMULTIHELPCOMMANDDESCRIPTIONPANEL_STYLE );

    /// Destructor
    ~joMultiHelpCommandDescriptionPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin joMultiHelpCommandDescriptionPanel event handler declarations
////@end joMultiHelpCommandDescriptionPanel event handler declarations

////@begin joMultiHelpCommandDescriptionPanel member function declarations
    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end joMultiHelpCommandDescriptionPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin joMultiHelpCommandDescriptionPanel member variables
////@end joMultiHelpCommandDescriptionPanel member variables
};

#endif
    // _MULTIHELPSEARCH_H_
