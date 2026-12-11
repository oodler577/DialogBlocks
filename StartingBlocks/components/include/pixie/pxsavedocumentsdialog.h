/////////////////////////////////////////////////////////////////////////////
// Name:        pxsavedocumentsdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     15/10/2009 09:02:23
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PXSAVEDOCUMENTSDIALOG_H_
#define _PXSAVEDOCUMENTSDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "pixie/pxdocview.h"

/*!
 * Forward declarations
 */
 
class pxProject;

////@begin forward declarations
class wxBoxSizer;
class wxCheckListBoxEx;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define pxID_SAVEDOCS_CHECK_ALL 10000
#define pxID_SAVEDOCS_CLEAR_ALL 10001
#define SYMBOL_PXSAVEDOCUMENTSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXSAVEDOCUMENTSDIALOG_TITLE _("Save Documents")
#define SYMBOL_PXSAVEDOCUMENTSDIALOG_IDNAME wxID_ANY
#define SYMBOL_PXSAVEDOCUMENTSDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXSAVEDOCUMENTSDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * pxSaveDocumentsDialog class declaration
 */

class pxSaveDocumentsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( pxSaveDocumentsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxSaveDocumentsDialog();
    pxSaveDocumentsDialog( pxProject* project, const pxDocumentPtrArray& documents, wxWindow* parent, wxWindowID id = SYMBOL_PXSAVEDOCUMENTSDIALOG_IDNAME, const wxString& caption = SYMBOL_PXSAVEDOCUMENTSDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXSAVEDOCUMENTSDIALOG_POSITION, const wxSize& size = SYMBOL_PXSAVEDOCUMENTSDIALOG_SIZE, long style = SYMBOL_PXSAVEDOCUMENTSDIALOG_STYLE );

    /// Creation
    bool Create( pxProject* project, const pxDocumentPtrArray& documents, wxWindow* parent, wxWindowID id = SYMBOL_PXSAVEDOCUMENTSDIALOG_IDNAME, const wxString& caption = SYMBOL_PXSAVEDOCUMENTSDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXSAVEDOCUMENTSDIALOG_POSITION, const wxSize& size = SYMBOL_PXSAVEDOCUMENTSDIALOG_SIZE, long style = SYMBOL_PXSAVEDOCUMENTSDIALOG_STYLE );

    /// Destructor
    ~pxSaveDocumentsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Get the documents that are checked
    bool GetDocumentsToSave(pxDocumentPtrArray& docs);

    /// Get the documents that are not checked
    bool GetDocumentsToDiscard(pxDocumentPtrArray& docs);

    /// Returns true if the user wanted to avoid prompting in future.
    bool AvoidPromptingForTheseClasses() const;

    /// Indicate whether the dialog should have a control for avoiding future prompting.
    /// Not relevant when we're prompting anyway before closing.
    bool GetShowAvoidPromptingControl() const { return m_showAvoidPromptingControl; }
    void SetShowAvoidPromptingControl(bool b) { m_showAvoidPromptingControl = b; }

////@begin pxSaveDocumentsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for pxID_SAVEDOCS_CHECK_ALL
    void OnCheckAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for pxID_SAVEDOCS_CLEAR_ALL
    void OnClearAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
    void OnNoClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

////@end pxSaveDocumentsDialog event handler declarations

////@begin pxSaveDocumentsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxSaveDocumentsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxSaveDocumentsDialog member variables
    wxBoxSizer* m_topSizer;
    wxStaticText* m_documentNameCtrl;
    wxCheckBox* m_alwaysSaveCtrl;
    wxCheckListBoxEx* m_changedDocumentsCtrl;
    wxButton* m_saveChangesButton;
////@end pxSaveDocumentsDialog member variables
    
    pxProject*          m_project;
    pxDocumentPtrArray  m_documents;
    bool                m_showAvoidPromptingControl;
};

#endif
    // _PXSAVEDOCUMENTSDIALOG_H_
