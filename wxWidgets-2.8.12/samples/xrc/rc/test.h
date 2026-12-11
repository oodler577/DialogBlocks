/////////////////////////////////////////////////////////////////////////////
// Name:        test.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/17/2016 11:33:35 PM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TEST_H_
#define _TEST_H_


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
#define non_derived_dialog 10000
#define message_textctrl 10001
#define SYMBOL_IMPORTEDDIALOG_STYLE 0
#define SYMBOL_IMPORTEDDIALOG_TITLE _("Non-Derived Dialog Example")
#define SYMBOL_IMPORTEDDIALOG_IDNAME non_derived_dialog
#define SYMBOL_IMPORTEDDIALOG_SIZE wxDefaultSize
#define SYMBOL_IMPORTEDDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * ImportedDialog class declaration
 */

class ImportedDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( ImportedDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    ImportedDialog();
    ImportedDialog( wxWindow* parent, wxWindowID id = SYMBOL_IMPORTEDDIALOG_IDNAME, const wxString& caption = SYMBOL_IMPORTEDDIALOG_TITLE, const wxPoint& pos = SYMBOL_IMPORTEDDIALOG_POSITION, const wxSize& size = SYMBOL_IMPORTEDDIALOG_SIZE, long style = SYMBOL_IMPORTEDDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_IMPORTEDDIALOG_IDNAME, const wxString& caption = SYMBOL_IMPORTEDDIALOG_TITLE, const wxPoint& pos = SYMBOL_IMPORTEDDIALOG_POSITION, const wxSize& size = SYMBOL_IMPORTEDDIALOG_SIZE, long style = SYMBOL_IMPORTEDDIALOG_STYLE );

    /// Destructor
    ~ImportedDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin ImportedDialog event handler declarations
////@end ImportedDialog event handler declarations

////@begin ImportedDialog member function declarations
    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end ImportedDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin ImportedDialog member variables
////@end ImportedDialog member variables
};

#endif
    // _TEST_H_
