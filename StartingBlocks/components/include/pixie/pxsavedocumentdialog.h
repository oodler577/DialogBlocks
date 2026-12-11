/////////////////////////////////////////////////////////////////////////////
// Name:        pxsavedocumentdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     14/10/2009 15:43:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PXSAVEDOCUMENTDIALOG_H_
#define _PXSAVEDOCUMENTDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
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
#define SYMBOL_PXSAVEDOCUMENTDIALOG_STYLE wxCAPTION|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXSAVEDOCUMENTDIALOG_TITLE _("Save Document")
#define SYMBOL_PXSAVEDOCUMENTDIALOG_IDNAME wxID_ANY
#define SYMBOL_PXSAVEDOCUMENTDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXSAVEDOCUMENTDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * pxSaveDocumentDialog class declaration
 */

class pxSaveDocumentDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( pxSaveDocumentDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxSaveDocumentDialog();
    pxSaveDocumentDialog( const wxString& docTitle, wxWindow* parent, wxWindowID id = SYMBOL_PXSAVEDOCUMENTDIALOG_IDNAME, const wxString& caption = SYMBOL_PXSAVEDOCUMENTDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXSAVEDOCUMENTDIALOG_POSITION, const wxSize& size = SYMBOL_PXSAVEDOCUMENTDIALOG_SIZE, long style = SYMBOL_PXSAVEDOCUMENTDIALOG_STYLE );

    /// Creation
    bool Create( const wxString& docTitle, wxWindow* parent, wxWindowID id = SYMBOL_PXSAVEDOCUMENTDIALOG_IDNAME, const wxString& caption = SYMBOL_PXSAVEDOCUMENTDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXSAVEDOCUMENTDIALOG_POSITION, const wxSize& size = SYMBOL_PXSAVEDOCUMENTDIALOG_SIZE, long style = SYMBOL_PXSAVEDOCUMENTDIALOG_STYLE );

    /// Destructor
    ~pxSaveDocumentDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Returns true if the user wanted to avoid prompting in future.
    bool AvoidPromptingForThisClass() const;

////@begin pxSaveDocumentDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
    void OnNoClick( wxCommandEvent& event );

#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_SAVEAS
    void OnSaveasClick( wxCommandEvent& event );

#endif
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

////@end pxSaveDocumentDialog event handler declarations

////@begin pxSaveDocumentDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxSaveDocumentDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxSaveDocumentDialog member variables
    wxStaticText* m_documentNameCtrl;
    wxCheckBox* m_alwaysSaveCtrl;
    wxButton* m_saveChangesButton;
////@end pxSaveDocumentDialog member variables

    wxString    m_documentTitle;
};

#endif
    // _PXSAVEDOCUMENTDIALOG_H_
