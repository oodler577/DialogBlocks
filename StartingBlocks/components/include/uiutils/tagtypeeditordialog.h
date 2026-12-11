/////////////////////////////////////////////////////////////////////////////
// Name:        tagtypeeditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2011 13:54:05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TAGTYPEEDITORDIALOG_H_
#define _TAGTYPEEDITORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/colourswatch.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_TAGTYPEEDITORDIALOG 10100
#define ID_TAGTYPEEDITORDIALOG_NAME 10101
#define ID_TAGTYPEEDITORDIALOG_COLOUR 10102
#define ID_TAGTYPEEDITORDIALOG_DESCRIPTION 10103
#define SYMBOL_WXTAGTYPEEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTAGTYPEEDITORDIALOG_TITLE _("Tag Type Editor")
#define SYMBOL_WXTAGTYPEEDITORDIALOG_IDNAME ID_TAGTYPEEDITORDIALOG
#define SYMBOL_WXTAGTYPEEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTAGTYPEEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxTagTypeEditorDialog class declaration
 */

class wxTagTypeEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTagTypeEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTagTypeEditorDialog();
    wxTagTypeEditorDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXTAGTYPEEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTAGTYPEEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTAGTYPEEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXTAGTYPEEDITORDIALOG_SIZE, long style = SYMBOL_WXTAGTYPEEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXTAGTYPEEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTAGTYPEEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTAGTYPEEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXTAGTYPEEDITORDIALOG_SIZE, long style = SYMBOL_WXTAGTYPEEDITORDIALOG_STYLE );

    /// Destructor
    ~wxTagTypeEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wxTagTypeEditorDialog event handler declarations

////@end wxTagTypeEditorDialog event handler declarations

////@begin wxTagTypeEditorDialog member function declarations

    wxColour GetColour() const { return m_colour ; }
    void SetColour(wxColour value) { m_colour = value ; }

    wxString GetDescription() const { return m_description ; }
    void SetDescription(wxString value) { m_description = value ; }

    wxString GetName() const { return m_name ; }
    void SetName(wxString value) { m_name = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTagTypeEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTagTypeEditorDialog member variables
    wxColour m_colour;
    wxString m_description;
    wxString m_name;
////@end wxTagTypeEditorDialog member variables
};

#endif
    // _TAGTYPEEDITORDIALOG_H_
