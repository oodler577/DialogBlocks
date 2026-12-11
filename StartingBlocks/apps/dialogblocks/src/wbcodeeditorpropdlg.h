/////////////////////////////////////////////////////////////////////////////
// Name:        wbcodeditorpropdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/27/04 11:17:46
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBCODEDITORPROPDLG_H_
#define _WBCODEDITORPROPDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "codeeditor.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#if 0
_("Code Editor Properties")
#endif

////@begin control identifiers
#define ID_CODE_EDITOR_PROPERTIES_DIALOG 4400
#define ID_CODE_EDITOR_FILENAME 4401
#define ID_CODE_EDITOR_LANGUAGE 4402
#define ID_CODE_EDITOR_CURRENT_LINE 4403
#define ID_CODE_EDITOR_LINE_COUNT 4404
#define SYMBOL_WBCODEEDITORPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCODEEDITORPROPERTIESDIALOG_TITLE _("Code Editor Properties")
#define SYMBOL_WBCODEEDITORPROPERTIESDIALOG_IDNAME ID_CODE_EDITOR_PROPERTIES_DIALOG
#define SYMBOL_WBCODEEDITORPROPERTIESDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBCODEEDITORPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
#ifndef wxFIXED_MINSIZE
#define wxFIXED_MINSIZE 0
#endif

/*!
 * wbCodeEditorPropertiesDialog class declaration
 */

class wbCodeEditorPropertiesDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbCodeEditorPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCodeEditorPropertiesDialog( );
    wbCodeEditorPropertiesDialog( const wbCodeEditorData& data, wxWindow* parent, wxWindowID id = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_SIZE, long style = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( const wbCodeEditorData& data, wxWindow* parent, wxWindowID id = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_SIZE, long style = SYMBOL_WBCODEEDITORPROPERTIESDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill data
    void FillData();

    /// Get data
    wbCodeEditorData& GetData() { return m_data; }

////@begin wbCodeEditorPropertiesDialog event handler declarations

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CODE_EDITOR_LANGUAGE
    void OnCodeEditorLanguageSelected( wxCommandEvent& event );

////@end wbCodeEditorPropertiesDialog event handler declarations

////@begin wbCodeEditorPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCodeEditorPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCodeEditorPropertiesDialog member variables
////@end wbCodeEditorPropertiesDialog member variables

    wbCodeEditorData    m_data;
};

#endif
    // _WBCODEDITORPROPDLG_H_
