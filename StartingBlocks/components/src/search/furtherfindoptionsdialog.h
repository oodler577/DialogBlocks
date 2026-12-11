/////////////////////////////////////////////////////////////////////////////
// Name:        furtherfindoptionsdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/01/2021 10:55:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _FURTHERFINDOPTIONSDIALOG_H_
#define _FURTHERFINDOPTIONSDIALOG_H_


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
#define SYMBOL_JOFURTHERFINDOPTIONSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_JOFURTHERFINDOPTIONSDIALOG_TITLE _("joFurtherFindOptionsDialog")
#define SYMBOL_JOFURTHERFINDOPTIONSDIALOG_IDNAME ID_JOFURTHERFINDOPTIONSDIALOG
#define SYMBOL_JOFURTHERFINDOPTIONSDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_JOFURTHERFINDOPTIONSDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * joFurtherFindOptionsDialog class declaration
 */

class joFurtherFindOptionsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( joFurtherFindOptionsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    joFurtherFindOptionsDialog();
    joFurtherFindOptionsDialog( wxWindow* parent, wxWindowID id = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_SIZE, long style = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_SIZE, long style = SYMBOL_JOFURTHERFINDOPTIONSDIALOG_STYLE );

    /// Destructor
    ~joFurtherFindOptionsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin joFurtherFindOptionsDialog event handler declarations
////@end joFurtherFindOptionsDialog event handler declarations

////@begin joFurtherFindOptionsDialog member function declarations
    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end joFurtherFindOptionsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin joFurtherFindOptionsDialog member variables
    /// Control identifiers
    enum {
        ID_JOFURTHERFINDOPTIONSDIALOG = 10000
    };
////@end joFurtherFindOptionsDialog member variables
};

#endif
    // _FURTHERFINDOPTIONSDIALOG_H_
