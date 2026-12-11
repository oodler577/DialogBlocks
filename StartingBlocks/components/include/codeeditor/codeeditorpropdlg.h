/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditorpropdlg.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2014 12:09:37
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CODEEDITORPROPDLG_H_
#define _CODEEDITORPROPDLG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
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
#define ID_CODE_EDITOR_PROPERTIES_DIALOG 4400
#define ID_CODE_EDITOR_FILENAME 4401
#define ID_CODE_EDITOR_LANGUAGE 4402
#define ID_CODE_EDITOR_CURRENT_LINE 4403
#define ID_CODE_EDITOR_LINE_COUNT 4404
#define SYMBOL_WXCODEEDITORPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCODEEDITORPROPERTIESDIALOG_TITLE _("Code Editor Properties")
#define SYMBOL_WXCODEEDITORPROPERTIESDIALOG_IDNAME ID_CODE_EDITOR_PROPERTIES_DIALOG
#define SYMBOL_WXCODEEDITORPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXCODEEDITORPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxCodeEditorPropertiesDialog class declaration
 */

class wxCodeEditorPropertiesDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxCodeEditorPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxCodeEditorPropertiesDialog();
    wxCodeEditorPropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXCODEEDITORPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxCodeEditorPropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wxCodeEditorPropertiesDialog event handler declarations

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE
    void OnCodeEditorLanguageSelected( wxCommandEvent& event );

////@end wxCodeEditorPropertiesDialog event handler declarations

////@begin wxCodeEditorPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxCodeEditorPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxCodeEditorPropertiesDialog member variables
////@end wxCodeEditorPropertiesDialog member variables
};

#endif
    // _CODEEDITORPROPDLG_H_
