/////////////////////////////////////////////////////////////////////////////
// Name:        pxmultipledocselectiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     29/02/2008 10:36:33
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTIPLEDOCUMENTSELECTIONDIALOG_H_
#define _MULTIPLEDOCUMENTSELECTIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/scrollingdialog.h"
#include "uiutils/uicustomization.h"
#include "pixie/pxprintprojectselectionsdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class pxDocumentSelectionPanel;
class wxStdDialogButtonSizer;
////@end forward declarations

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_MULTIPLEDOCUMENTSELECTIONDIALOG 25000
#define ID_MULTIPLE_DOCUMENT_DIALOG_SELECTION_PANEL 25001
#define ID_MULTIPLE_DOCUMENT_SELECTION_CHECK_ALL 10000
#define ID_MULTIPLE_DOCUMENT_SELECTION_CLEAR_ALL 10001
#define ID_MULTIPLE_DOCUMENT_SELECTION_CREATE_AS_CHILDREN 10002
#define SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_TITLE _("Document Selection")
#define SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_IDNAME ID_MULTIPLEDOCUMENTSELECTIONDIALOG
#define SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * pxMultipleDocumentSelectionDialog class declaration
 */

class pxMultipleDocumentSelectionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( pxMultipleDocumentSelectionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxMultipleDocumentSelectionDialog();
    pxMultipleDocumentSelectionDialog( pxDocument* fromDoc, wxWindow* parent, wxWindowID id = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_SIZE, long style = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_STYLE );

    /// Creation
    bool Create( pxDocument* fromDoc, wxWindow* parent, wxWindowID id = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_SIZE, long style = SYMBOL_PXMULTIPLEDOCUMENTSELECTIONDIALOG_STYLE );

    /// Destructor
    ~pxMultipleDocumentSelectionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }
    static void SetUICustomization(wxUICustomization* c) { sm_uiCustomization = c; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    wxList& GetDocumentSelections() { return m_scrapSelectionPanel->GetDocumentSelections(); }
    wxArrayInt& GetIdSelections() { return m_scrapSelectionPanel->GetIdSelections(); }
    
    void ShowCreateAsChildren(bool show);

    /// If true, will check parents when child is checked
    void SetAutoCheckParents(bool b);
    
////@begin pxMultipleDocumentSelectionDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLE_DOCUMENT_SELECTION_CHECK_ALL
    void OnMultipleDocumentSelectionCheckAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLE_DOCUMENT_SELECTION_CLEAR_ALL
    void OnMultipleDocumentSelectionClearAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end pxMultipleDocumentSelectionDialog event handler declarations

////@begin pxMultipleDocumentSelectionDialog member function declarations

    bool GetCreateAsChildren() const { return m_createAsChildren ; }
    void SetCreateAsChildren(bool value) { m_createAsChildren = value ; }

    wxString GetLabel() const { return m_label ; }
    void SetLabel(wxString value) { m_label = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxMultipleDocumentSelectionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxMultipleDocumentSelectionDialog member variables
    wxBoxSizer* m_parentSizer;
    wxStaticText* m_labelCtrl;
    pxDocumentSelectionPanel* m_scrapSelectionPanel;
    wxBoxSizer* m_standardButtonSizer;
    wxCheckBox* m_createAsChildrenCtrl;
    wxStdDialogButtonSizer* m_actualStandardButtonSizer;
    wxButton* m_helpButton;
    bool m_createAsChildren;
    wxString m_label;
////@end pxMultipleDocumentSelectionDialog member variables

    pxDocument*     m_fromDocument;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

#undef wxStdDialogButtonSizer

#endif
    // _MULTIPLEDOCUMENTSELECTIONDIALOG_H_
