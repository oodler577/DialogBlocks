/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojectmaintenancedialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     18/02/2010 13:26:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PXPROJECTMAINTENANCEDIALOG_H_
#define _PXPROJECTMAINTENANCEDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/treectrl.h"
#include "wx/html/htmlwin.h"
#include "wx/listctrl.h"
////@end includes

#include "pixie/pxdocview.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxTreeCtrl;
class wxHtmlWindow;
class wxListCtrl;
////@end forward declarations

class pxMaintenanceTreeData;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PROJECTMAINTENANCEDIALOG 12500
#define ID_PROJECTMAINTENANCEDIALOG_NOTEBOOK 12501
#define ID_PROJECTMAINTENANCEDIALOG_PROJECT_PAGE 12502
#define ID_PROJECTMAINTENANCEDIALOG_TREECTRL 12503
#define ID_PROJECTMAINTENANCEDIALOG_HTMLWINDOW 12504
#define ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT 12505
#define ID_PROJECTMAINTENANCEDIALOG_COMPACT 12506
#define ID_PROJECTMAINTENANCEDIALOG_RESAVE 12507
#define ID_PROJECTMAINTENANCEDIALOG_RECORDS_PAGE 12508
#define ID_PROJECTMAINTENANCEDIALOG_LISTCTRL 12509
#define ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD 12510
#define ID_PROJECTMAINTENANCEDIALOG_DELETE_ORPHANS 12511
#define SYMBOL_PXPROJECTMAINTENANCEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXPROJECTMAINTENANCEDIALOG_TITLE _("Project Maintenance")
#define SYMBOL_PXPROJECTMAINTENANCEDIALOG_IDNAME ID_PROJECTMAINTENANCEDIALOG
#define SYMBOL_PXPROJECTMAINTENANCEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXPROJECTMAINTENANCEDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
    @class pxMaintenanceListData

    A class for storing maintenance record data.
 */

class pxMaintenanceListData: public wxObject
{
public:
    pxMaintenanceListData() { Init(); }

    void Init() { }

    wxString    m_id;
    wxString    m_parentId;
    wxString    m_title;
    wxString    m_dataType;
    wxString    m_status;
    wxDateTime  m_created;
};

WX_DEFINE_ARRAY_PTR(pxMaintenanceListData*, pxMaintenanceListDataArray);

/*!
 * pxProjectMaintenanceDialog class declaration
 */

class pxProjectMaintenanceDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( pxProjectMaintenanceDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxProjectMaintenanceDialog();
    pxProjectMaintenanceDialog( pxProject* project, wxWindow* parent, wxWindowID id = SYMBOL_PXPROJECTMAINTENANCEDIALOG_IDNAME, const wxString& caption = SYMBOL_PXPROJECTMAINTENANCEDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXPROJECTMAINTENANCEDIALOG_POSITION, const wxSize& size = SYMBOL_PXPROJECTMAINTENANCEDIALOG_SIZE, long style = SYMBOL_PXPROJECTMAINTENANCEDIALOG_STYLE );

    /// Creation
    bool Create( pxProject* project, wxWindow* parent, wxWindowID id = SYMBOL_PXPROJECTMAINTENANCEDIALOG_IDNAME, const wxString& caption = SYMBOL_PXPROJECTMAINTENANCEDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXPROJECTMAINTENANCEDIALOG_POSITION, const wxSize& size = SYMBOL_PXPROJECTMAINTENANCEDIALOG_SIZE, long style = SYMBOL_PXPROJECTMAINTENANCEDIALOG_STYLE );

    /// Destructor
    ~pxProjectMaintenanceDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Adds a child
    void AddItem(wxTreeItemId& parentId, pxDocument* doc);

    /// Shows information for the given document
    bool ShowInformation(pxDocument* doc);

    /// Fills the records control with data objects from the SQL database
    bool FillRecordsCtrl();

    /// Is this id an orphan?
    bool IsOrphan(const wxString& id, const wxString& parentId);

    /// Clear record data
    void ClearRecords();

    /// Use DPI-appropriate size
    //wxSize GetImageListSize() const;

    /// Get the global pointer
    static pxProjectMaintenanceDialog* Get() { return sm_dialog; }

    /// Compare items for sorting
    int CompareItems(pxMaintenanceListData* searchData1, pxMaintenanceListData* searchData2, int col);

////@begin pxProjectMaintenanceDialog event handler declarations

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_PROJECTMAINTENANCEDIALOG_TREECTRL
    void OnProjectmaintenancedialogTreectrlSelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT
    void OnProjectmaintenancedialogDeleteDocumentClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT
    void OnProjectmaintenancedialogDeleteDocumentUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_COMPACT
    void OnProjectmaintenancedialogCompactClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_RESAVE
    void OnProjectmaintenancedialogResaveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_RESAVE
    void OnProjectmaintenancedialogResaveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_PROJECTMAINTENANCEDIALOG_LISTCTRL
    void OnProjectmaintenancedialogListctrlColLeftClick( wxListEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD
    void OnProjectmaintenancedialogDeleteRecordClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD
    void OnProjectmaintenancedialogDeleteRecordUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_ORPHANS
    void OnProjectmaintenancedialogDeleteOrphansClick( wxCommandEvent& event );

////@end pxProjectMaintenanceDialog event handler declarations

////@begin pxProjectMaintenanceDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxProjectMaintenanceDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxProjectMaintenanceDialog member variables
    wxTreeCtrl* m_treeCtrl;
    wxHtmlWindow* m_htmlCtrl;
    wxListCtrl* m_listCtrl;
////@end pxProjectMaintenanceDialog member variables

    pxDocument*                 m_selection;
    pxProject*                  m_project;
    bool                        m_disableEvents;
    wxNamedImageList            m_namedImageList;
    pxMaintenanceListDataArray  m_recordData;
    static pxProjectMaintenanceDialog* sm_dialog;
};

class pxMaintenanceTreeData: public wxTreeItemData
{
public:
    pxMaintenanceTreeData(pxDocument* doc) { m_document = doc; }

    pxDocument* GetDocument() const { return m_document; }

protected:
    pxDocument*             m_document;
};

#endif
    // _PXPROJECTMAINTENANCEDIALOG_H_
