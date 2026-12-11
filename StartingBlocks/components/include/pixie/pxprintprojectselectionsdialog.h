/////////////////////////////////////////////////////////////////////////////
// Name:        printprojectselectionsdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     29/02/2008 10:36:33
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PRINTPROJECTSELECTIONSDIALOG_H_
#define _PRINTPROJECTSELECTIONSDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/scrollingdialog.h"
#include "uiutils/uicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class pxDocumentSelectionPanel;
////@end forward declarations

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PRINTPROJECTSELECTIONSDIALOG 25000
#define ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL 25001
#define ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CHECK_ALL 10000
#define ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CLEAR_ALL 10001
#define ID_PRINT_PROJECT_SHOW_NEXT_TIME 25002
#define SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_TITLE _("Print Project")
#define SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_IDNAME ID_PRINTPROJECTSELECTIONSDIALOG
#define SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * pxPrintProjectSelectionsDialog class declaration
 */

class pxPrintProjectSelectionsDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( pxPrintProjectSelectionsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxPrintProjectSelectionsDialog();
    pxPrintProjectSelectionsDialog( bool previewing, pxDocument* fromDoc, wxWindow* parent, wxWindowID id = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_SIZE, long style = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_STYLE );

    /// Creation
    bool Create( bool previewing, pxDocument* fromDoc, wxWindow* parent, wxWindowID id = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_SIZE, long style = SYMBOL_PXPRINTPROJECTSELECTIONSDIALOG_STYLE );

    /// Destructor
    ~pxPrintProjectSelectionsDialog();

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
    
    /// Show dialog next time
    void SetShowDialog(bool showDialog) { m_showDialogNextTime = showDialog; }
    bool GetShowDialog() const { return m_showDialogNextTime; }

    const wxString& GetCustomHeading() const { return m_customHeading; }
    void SetCustomHeading(const wxString& heading) { m_customHeading = heading; }

    const wxString& GetCustomExplanation() const { return m_customExplanation; }
    void SetCustomExplanation(const wxString& expl) { m_customExplanation = expl; }

////@begin pxPrintProjectSelectionsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CHECK_ALL
    void OnPrintProjectScrapSelectionPanelCheckAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CLEAR_ALL
    void OnPrintProjectScrapSelectionPanelClearAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end pxPrintProjectSelectionsDialog event handler declarations

////@begin pxPrintProjectSelectionsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxPrintProjectSelectionsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxPrintProjectSelectionsDialog member variables
    wxBoxSizer* m_parentSizer;
    wxStaticText* m_printProjectCtrl;
    wxStaticText* m_choosePartsCtrl;
    pxDocumentSelectionPanel* m_scrapSelectionPanel;
    wxBoxSizer* m_showNextTimeSizerParent;
    wxCheckBox* m_showNextTimeCtrl;
////@end pxPrintProjectSelectionsDialog member variables

    pxDocument*     m_fromDocument;
    bool            m_previewing;
    bool            m_showDialogNextTime;
    wxString        m_customHeading;
    wxString        m_customExplanation;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

#include "uiutils/checktreectrl.h"

class pmDocument;
class pxDocumentSelectionTreeItemData;

#define SYMBOL_PXDOCUMENTSELECTIONPANEL_STYLE wxTAB_TRAVERSAL
#define SYMBOL_PXDOCUMENTSELECTIONPANEL_TITLE wxEmptyString
#define SYMBOL_PXDOCUMENTSELECTIONPANEL_IDNAME ID_PXDOCUMENTSELECTIONPANEL
#define SYMBOL_PXDOCUMENTSELECTIONPANEL_SIZE wxSize(400, 300)
#define SYMBOL_PXDOCUMENTSELECTIONPANEL_POSITION wxDefaultPosition

/*!
 * pxDocumentSelectionPanel class declaration
 */

class pxDocumentSelectionPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( pxDocumentSelectionPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxDocumentSelectionPanel();
    pxDocumentSelectionPanel( wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXDOCUMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTSELECTIONPANEL_SIZE, long style = SYMBOL_PXDOCUMENTSELECTIONPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_PXDOCUMENTSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTSELECTIONPANEL_SIZE, long style = SYMBOL_PXDOCUMENTSELECTIONPANEL_STYLE );

    /// Destructor
    ~pxDocumentSelectionPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Populate the tree
    void Populate(bool checkAll = true);

    /// Transfer data from the window
    virtual bool TransferDataFromWindow();

    /// Add an item and its children
    void AddItem(pmDocument* doc, wxTreeItemId& parentId, bool checked);

    /// Find selections
    void FindSelections();
    void FindSelections(const wxTreeItemId& id);

    /// Set/get project
    void SetProject(pmProject* project) { m_project = project; }
    pmProject* GetProject() const { return m_project; }
    
    pmDocument* GetTopDocument() const { return m_topDocument; }
    void SetTopDocument(pmDocument* doc) { m_topDocument = doc; }

    void OnOptionToggled(wxCheckTreeEvent& event);
    
    wxList& GetDocumentSelections() { return m_documentSelections; }
    wxList& GetAllDocuments() { return m_allDocuments; }
    wxArrayInt& GetIdSelections() { return m_selections; }

    /// If true, will check parents when child is checked
    void SetAutoCheckParents(bool b) { m_autoCheckParents = b; }
    bool GetAutoCheckParents() const { return m_autoCheckParents; }

    /// Gets the name
    virtual wxString GetDocumentName(pxDocument* doc);

////@begin pxDocumentSelectionPanel event handler declarations

////@end pxDocumentSelectionPanel event handler declarations

////@begin pxDocumentSelectionPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxDocumentSelectionPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxDocumentSelectionPanel member variables
    wxCheckTreeCtrl* m_checkTreeCtrl;
    /// Control identifiers
    enum {
        ID_PXDOCUMENTSELECTIONPANEL = 24808,
        ID_DOCUMENT_SELECTION_PANEL_CHECKTREECTRL = 24809
    };
////@end pxDocumentSelectionPanel member variables

    pmProject*      m_project;
    pmDocument*     m_topDocument;
    wxArrayInt      m_selections;
    wxList          m_documentSelections;
    wxList          m_allDocuments;
    bool            m_autoCheckParents;
};

/*!
 * pxDocumentSelectionTreeItemData
 * Holds the data for each tree item.
 */

class pxDocumentSelectionTreeItemData: public wxCheckTreeItemData
{
public:
    pxDocumentSelectionTreeItemData(pmDocument* doc) { m_doc  = doc; }

    pmDocument* m_doc;
};


#endif
    // _PRINTPROJECTSELECTIONSDIALOG_H_
