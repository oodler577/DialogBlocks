/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojectmaintenancedialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     18/02/2010 13:26:42
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "uiutils/uiutils.h"
#include "pixie/pxprojectmaintenancedialog.h"
#include "pixie/pxstorage_sql.h"
#include "wxsqlite3/wxsqlite3.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * pxProjectMaintenanceDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxProjectMaintenanceDialog, wxDialog )


/*
 * pxProjectMaintenanceDialog event table definition
 */

BEGIN_EVENT_TABLE( pxProjectMaintenanceDialog, wxDialog )

////@begin pxProjectMaintenanceDialog event table entries
    EVT_TREE_SEL_CHANGED( ID_PROJECTMAINTENANCEDIALOG_TREECTRL, pxProjectMaintenanceDialog::OnProjectmaintenancedialogTreectrlSelChanged )
    EVT_BUTTON( ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT, pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteDocumentClick )
    EVT_UPDATE_UI( ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT, pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteDocumentUpdate )
    EVT_BUTTON( ID_PROJECTMAINTENANCEDIALOG_COMPACT, pxProjectMaintenanceDialog::OnProjectmaintenancedialogCompactClick )
    EVT_BUTTON( ID_PROJECTMAINTENANCEDIALOG_RESAVE, pxProjectMaintenanceDialog::OnProjectmaintenancedialogResaveClick )
    EVT_UPDATE_UI( ID_PROJECTMAINTENANCEDIALOG_RESAVE, pxProjectMaintenanceDialog::OnProjectmaintenancedialogResaveUpdate )
    EVT_LIST_COL_CLICK( ID_PROJECTMAINTENANCEDIALOG_LISTCTRL, pxProjectMaintenanceDialog::OnProjectmaintenancedialogListctrlColLeftClick )
    EVT_BUTTON( ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD, pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteRecordClick )
    EVT_UPDATE_UI( ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD, pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteRecordUpdate )
    EVT_BUTTON( ID_PROJECTMAINTENANCEDIALOG_DELETE_ORPHANS, pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteOrphansClick )
////@end pxProjectMaintenanceDialog event table entries

END_EVENT_TABLE()

pxProjectMaintenanceDialog* pxProjectMaintenanceDialog::sm_dialog = NULL;

/*
 * pxProjectMaintenanceDialog constructors
 */

pxProjectMaintenanceDialog::pxProjectMaintenanceDialog()
{
    Init();
}

pxProjectMaintenanceDialog::pxProjectMaintenanceDialog( pxProject* project, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(project, parent, id, caption, pos, size, style);
}


/*
 * pxProjectMaintenanceDialog creator
 */

bool pxProjectMaintenanceDialog::Create( pxProject* project, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    sm_dialog = this;

    m_project = project;

////@begin pxProjectMaintenanceDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxProjectMaintenanceDialog creation
    return true;
}


/*
 * pxProjectMaintenanceDialog destructor
 */

pxProjectMaintenanceDialog::~pxProjectMaintenanceDialog()
{
    ClearRecords();

    sm_dialog = NULL;

////@begin pxProjectMaintenanceDialog destruction
////@end pxProjectMaintenanceDialog destruction
}


/*
 * Member initialisation
 */

void pxProjectMaintenanceDialog::Init()
{
    m_selection = NULL;
    m_project = NULL;
    m_disableEvents = false;

////@begin pxProjectMaintenanceDialog member initialisation
    m_treeCtrl = NULL;
    m_htmlCtrl = NULL;
    m_listCtrl = NULL;
////@end pxProjectMaintenanceDialog member initialisation
}


/*
 * Control creation for pxProjectMaintenanceDialog
 */

void pxProjectMaintenanceDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin pxProjectMaintenanceDialog content construction
    pxProjectMaintenanceDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Project maintenance"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook5 = new wxNotebook( itemDialog1, ID_PROJECTMAINTENANCEDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel6 = new wxPanel( itemNotebook5, ID_PROJECTMAINTENANCEDIALOG_PROJECT_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemPanel6->SetSizer(itemBoxSizer7);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer8, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);
    wxStaticText* itemStaticText9 = new wxStaticText( itemPanel6, wxID_STATIC, _("&Documents:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer8->Add(itemBoxSizer10, 1, wxGROW, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);
    m_treeCtrl = new wxTreeCtrl( itemPanel6, ID_PROJECTMAINTENANCEDIALOG_TREECTRL, wxDefaultPosition, wxDLG_UNIT(itemPanel6, wxSize(253, 172)), wxTR_SINGLE|pxGetControlBorderStyle() );
    itemBoxSizer10->Add(m_treeCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer10->Add(itemBoxSizer12, 0, wxGROW, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);
    m_htmlCtrl = new wxHtmlWindow( itemPanel6, ID_PROJECTMAINTENANCEDIALOG_HTMLWINDOW, wxDefaultPosition, wxDLG_UNIT(itemPanel6, wxSize(133, 92)), wxHW_SCROLLBAR_AUTO|wxBORDER_THEME|wxHSCROLL|wxVSCROLL );
    itemBoxSizer12->Add(m_htmlCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer12->Add(itemBoxSizer14, 0, wxGROW, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);
    wxStaticText* itemStaticText15 = new wxStaticText( itemPanel6, wxID_STATIC, _("You can delete documents without first opening them."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText15->Wrap(wxDLG_UNIT(itemPanel6, wxSize(100, -1)).x);
    itemBoxSizer14->Add(itemStaticText15, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxButton* itemButton16 = new wxButton( itemPanel6, ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT, _("&Delete Document"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Deletes the document from the project."));
    if (pxProjectMaintenanceDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Deletes the document from the project."));
    itemBoxSizer14->Add(itemButton16, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer8->Add(itemBoxSizer17, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);
    wxButton* itemButton18 = new wxButton( itemPanel6, ID_PROJECTMAINTENANCEDIALOG_COMPACT, _("Compact &Project"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Compacts the project database."));
    if (pxProjectMaintenanceDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Compacts the project database."));
    itemBoxSizer17->Add(itemButton18, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    wxButton* itemButton19 = new wxButton( itemPanel6, ID_PROJECTMAINTENANCEDIALOG_RESAVE, _("&Resave All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Loads and saves all documents, then compacts the project."));
    if (pxProjectMaintenanceDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Loads and saves all documents, then compacts the project."));
    itemBoxSizer17->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel6, wxSize(3, -1)).x);

    itemNotebook5->AddPage(itemPanel6, _("Project"));

    wxPanel* itemPanel20 = new wxPanel( itemNotebook5, ID_PROJECTMAINTENANCEDIALOG_RECORDS_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemPanel20->SetSizer(itemBoxSizer21);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer21->Add(itemBoxSizer22, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);
    wxStaticText* itemStaticText23 = new wxStaticText( itemPanel20, wxID_STATIC, _("Records:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText23, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    m_listCtrl = new wxListCtrl( itemPanel20, ID_PROJECTMAINTENANCEDIALOG_LISTCTRL, wxDefaultPosition, wxDLG_UNIT(itemPanel20, wxSize(67, 62)), wxLC_REPORT|wxLC_SINGLE_SEL );
    itemBoxSizer22->Add(m_listCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer25, 0, wxGROW|wxRIGHT, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);
    wxStaticText* itemStaticText26 = new wxStaticText( itemPanel20, wxID_STATIC, _("Warning: delete records with great care since this can cause problems with the project."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText26->Wrap(wxDLG_UNIT(itemPanel20, wxSize(133, -1)).x);
    itemBoxSizer25->Add(itemStaticText26, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    wxButton* itemButton27 = new wxButton( itemPanel20, ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD, _("&Delete Record"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer25->Add(itemButton27, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    itemBoxSizer25->Add(wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel20, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    wxButton* itemButton29 = new wxButton( itemPanel20, ID_PROJECTMAINTENANCEDIALOG_DELETE_ORPHANS, _("Delete &Orphans"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer25->Add(itemButton29, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel20, wxSize(3, -1)).x);

    itemNotebook5->AddPage(itemPanel20, _("Records"));

    itemBoxSizer3->Add(itemNotebook5, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer30 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer30, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetDefault();
    itemStdDialogButtonSizer30->AddButton(itemButton31);

    itemStdDialogButtonSizer30->Realize();

////@end pxProjectMaintenanceDialog content construction

    //pxApplyCustomForegroundColour(m_treeCtrl);

    //m_treeCtrl->SetImageList(pxGetProjectManager().GetImageList() /* , wxIMAGE_LIST_SMALL */);
    pxGetProjectManager().GetImageStore().Populate(& m_namedImageList, pxGetProjectManager().GetImageStore().DetermineImageListSize(wxSize(16,16), this));
    m_treeCtrl->SetImageList(m_namedImageList.GetImageList());

    m_disableEvents = true;
    wxTreeItemId nullId;
    AddItem(nullId, m_project->GetProjectRootNode());
    m_disableEvents = false;

    m_treeCtrl->SelectItem(m_treeCtrl->GetRootItem());

    /// RECORDS

    m_listCtrl->InsertColumn(0, _("Title"), wxLIST_FORMAT_LEFT, HiDPI::Scale(120, this));
    m_listCtrl->InsertColumn(1, _("Status"), wxLIST_FORMAT_LEFT, HiDPI::Scale(70, this));
    m_listCtrl->InsertColumn(2, _("Id"), wxLIST_FORMAT_LEFT, HiDPI::Scale(60, this));
    m_listCtrl->InsertColumn(3, _("Parent Id"), wxLIST_FORMAT_LEFT, HiDPI::Scale(60, this));
    m_listCtrl->InsertColumn(4, _("Type"), wxLIST_FORMAT_LEFT, HiDPI::Scale(120, this));
    m_listCtrl->InsertColumn(5, _("Created"), wxLIST_FORMAT_LEFT, HiDPI::Scale(90, this));

    FillRecordsCtrl();
}


/*
 * Should we show tooltips?
 */

bool pxProjectMaintenanceDialog::ShowToolTips()
{
    return true;
}

#if 0
// Use DPI-appropriate size
wxSize pxProjectMaintenanceDialog::GetImageListSize() const
{
    return pxGetProjectManager().GetImageListManager().DetermineImageListSize(wxSize(16,16), this);
}
#endif

// Adds a child
void pxProjectMaintenanceDialog::AddItem(wxTreeItemId& parentId, pxDocument* doc)
{
    int image = m_namedImageList.FindIconIndex(doc->GetIconName());

    wxTreeItemId id;
    if (parentId.IsOk())
        id = m_treeCtrl->AppendItem(parentId, doc->GetName(), image, -1,
                                    new pxMaintenanceTreeData(doc));
    else
        id = m_treeCtrl->AddRoot(doc->GetName(), image, -1, new pxMaintenanceTreeData(doc));

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        AddItem(id, child);

        node = node->GetNext();
    }

    if (doc->GetChildren().GetCount() > 0)
        m_treeCtrl->Expand(id);
}

// Shows information for the given document
bool pxProjectMaintenanceDialog::ShowInformation(pxDocument* doc)
{
    if (doc)
    {
        wxArrayString propertyNames, propertyValues;

        propertyNames.Add(wxT("Name:"));
        propertyValues.Add(doc->GetName());

        propertyNames.Add(wxT("Id:"));
        propertyValues.Add(wxString::Format(wxT("%ld"), doc->GetId()));

        wxString html;
        html << wxT("<html><head></head><body bgcolor=\"#FFFFFF\" color=\"#000000\">\n");

        html << wxT("<font size=-1>\n");
        html << wxT("<table>\n");
        size_t i;
        for (i = 0; i < propertyNames.GetCount(); i++)
        {
            wxString propertyName(propertyNames[i]);
            wxString propertyValue(propertyValues[i]);

            html << wxT("<tr><td align=right>") << propertyName << wxT("</td><td align=left><b>") << propertyValue << wxT("</b></td></tr>\n");
        }

        html << wxT("</table>\n");
        html << wxT("</font>\n");
        html << wxT("</body></html>\n");
        
        m_htmlCtrl->SetPage(html);
    }
    else
    {
        m_htmlCtrl->SetPage(wxEmptyString);
    }

    return true;
}

/// Fills the records control with data objects from the SQL database
bool pxProjectMaintenanceDialog::FillRecordsCtrl()
{
    ClearRecords();
    m_listCtrl->DeleteAllItems();
    m_listCtrl->SetImageList(m_namedImageList.GetImageList(), wxIMAGE_LIST_SMALL);

    // TODO: store data to aid search; colour items according to status.
    // Possibly use icons either with note type or status.

    pxProjectSQLStorage* storage = wxDynamicCast(m_project->GetProjectStorage(), pxProjectSQLStorage);
    if (storage && storage->GetDB())
    {
        wxString selectQuery = wxT("SELECT Id, ParentId, DataType, Title FROM ProjectObjects;");
        wxSQLite3ResultSet resultSet = storage->GetDB()->ExecuteQuery(selectQuery);
        
        while (resultSet.NextRow())
        {                            
            wxString id = resultSet.GetString(wxT("Id"));
            wxString parentId = resultSet.GetString(wxT("ParentId"));
            wxString dataType = resultSet.GetString(wxT("DataType"));
            wxString title = resultSet.GetString(wxT("Title"));

            // Find the status - whether the record is orphaned
            wxString strStatus = wxT("OK");
            if (m_project->GetDeleteList().Index(id) != wxNOT_FOUND)
                strStatus = wxT("Deleting");
            else if (IsOrphan(id, parentId))
                strStatus = wxT("Orphan");

            wxString created = wxT("Unknown");
            wxDateTime dateCreated;
            pxDocument* doc = NULL;
            if (id.Find(wxT(" ")) == wxNOT_FOUND)
                doc = m_project->FindDocumentForId(wxAtol(id));
            if (doc && doc->GetCreationDate().IsValid())
            {
                created = doc->GetCreationDate().FormatDate();
                dateCreated = doc->GetCreationDate();
            }

            int imageIdx = -1;
            if (doc)
            {
                wxString iconName = doc->GetIconName();
                if (!iconName.IsEmpty())
                {
                    imageIdx = m_namedImageList.FindIconIndex(iconName);
                }
            }

            pxMaintenanceListData* data = new pxMaintenanceListData;
            data->m_created = dateCreated;
            data->m_dataType = dataType;
            data->m_id = id;
            data->m_parentId = id;
            data->m_status = strStatus;
            data->m_title = title;
            m_recordData.Add(data);

            int i = m_listCtrl->GetItemCount();
            
            wxListItem info;
            info.m_text = title;
            info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_DATA;
            info.m_itemId = i;

            if (imageIdx != -1)
            {
                 info.m_image = imageIdx;
                 info.m_mask |= wxLIST_MASK_IMAGE;
            }

            info.m_data = (long) data;

            /* long item = */ m_listCtrl->InsertItem(info);
            
            m_listCtrl->SetItem(i, 1, strStatus);
            m_listCtrl->SetItem(i, 2, id);
            m_listCtrl->SetItem(i, 3, parentId);
            m_listCtrl->SetItem(i, 4, dataType);
            m_listCtrl->SetItem(i, 5, created);
        }
    }

    return true;
}

// Is this id an orphan?
bool pxProjectMaintenanceDialog::IsOrphan(const wxString& id, const wxString& parentId)
{
    // TODO: a better way of determining whether there should
    // be a document associated with this id.

    if (id.Find(wxT(" ")) == wxNOT_FOUND)
    {
        long iId = wxAtol(id);
        if (!m_project->FindDocumentForId(iId))
            return true;
    }

    // Can't tell if it's an orphan if the parent id wasn't specified 
    if (parentId.IsEmpty() || wxAtol(parentId) <= 0)
        return false;

    if (!m_project->FindDocumentForId(wxAtol(parentId)))
        return true;

#if 0
    long iParentId = wxAtol(parentId);
    // Find if the parent is an orphan
    long i = iParentId;
    while ((i == 0) || (i == m_project->GetProjectRootNode()->GetId()))
    {
        pxDocument* doc = m_project->FindDocumentForId(i);
        if (!doc)
            return true;
        else
            i = doc->GetParent()->GetId();
    }
#endif
    return false;
}


/*
 * Get bitmap resources
 */

wxBitmap pxProjectMaintenanceDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxProjectMaintenanceDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxProjectMaintenanceDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxProjectMaintenanceDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxProjectMaintenanceDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxProjectMaintenanceDialog icon retrieval
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteDocumentClick( wxCommandEvent& event )
{
    wxTreeItemId id = m_treeCtrl->GetSelection();
    if (id.IsOk())
    {
        pxMaintenanceTreeData* data = (pxMaintenanceTreeData*) m_treeCtrl->GetItemData(id);
        if (data && data->GetDocument() != m_project->GetProjectRootNode())
        {
            wxString name = m_selection->GetName();
            int ans = wxMessageBox(wxString::Format(_("Delete document %s?"), name.c_str()), _("Document Deletion"), wxOK|wxCANCEL|wxICON_QUESTION, this);
            if (ans == wxOK)
            {
                if (pxGetProjectManager().DeleteDocument(data->GetDocument()))
                {
                    m_project->SetIndexModified(true);

                    m_treeCtrl->Delete(id);

                    FillRecordsCtrl();
                }
            }
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_DOCUMENT
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteDocumentUpdate( wxUpdateUIEvent& event )
{
    wxTreeItemId id = m_treeCtrl->GetSelection();
    if (id.IsOk())
    {
        pxMaintenanceTreeData* data = (pxMaintenanceTreeData*) m_treeCtrl->GetItemData(id);
        event.Enable(data->GetDocument() != m_project->GetProjectRootNode());
    }
    else
        event.Enable(false);
}


/*
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_TreeCtrl
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogTreectrlSelChanged( wxTreeEvent& WXUNUSED(event) )
{
    if (m_disableEvents)
        return;

    wxTreeItemId id = m_treeCtrl->GetSelection();
    if (id.IsOk())
    {
        m_selection = ((pxMaintenanceTreeData*) m_treeCtrl->GetItemData(id))->GetDocument();
        ShowInformation(m_selection);
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteRecordClick( wxCommandEvent& WXUNUSED(event) )
{
    long item = ListCtrlUtilities::GetSelection(* m_listCtrl);
    if (item != -1)
    {
        pxMaintenanceListData* data = (pxMaintenanceListData*) m_listCtrl->GetItemData(item);
        wxString id = data->m_id;
        wxString title = data->m_title;

        int ans = wxMessageBox(wxString::Format(_("Delete record %s, id %s?"), title.c_str(), id.c_str()), _("Record Deletion"), wxOK|wxCANCEL|wxICON_QUESTION, this);
        if (ans == wxOK)
        {
            pxProjectSQLStorage* storage = wxDynamicCast(m_project->GetProjectStorage(), pxProjectSQLStorage);
            if (storage && storage->GetDB())
            {
                bool success = storage->DeleteDocumentObject(wxT("ProjectObjects"), id);
                FillRecordsCtrl();
                if (!success)
                {
                    wxMessageBox(_("Sorry, failed to delete this record."), _("Record Deletion"), wxOK|wxICON_INFORMATION, this);
                }
            }
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_RECORD
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteRecordUpdate( wxUpdateUIEvent& event )
{
    long item = ListCtrlUtilities::GetSelection(* m_listCtrl);
    event.Enable(item != -1);
}


/*
 * wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_PROJECTMAINTENANCEDIALOG_LISTCTRL
 */

// Sort function
#ifndef CALLBACK
#define CALLBACK
#endif

int CALLBACK pxProjectRecordsSortFunc(long data1, long data2, long data)
{
    pxMaintenanceListData* searchData1 = (pxMaintenanceListData*) data1;
    pxMaintenanceListData* searchData2 = (pxMaintenanceListData*) data2;

    return pxProjectMaintenanceDialog::Get()->CompareItems(searchData1, searchData2, (int) data);
}

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogListctrlColLeftClick( wxListEvent& event )
{
    wxBusyCursor busy;

    m_listCtrl->SortItems((wxListCtrlCompare) pxProjectRecordsSortFunc, (long) event.m_col);
}

// Clear record data
void pxProjectMaintenanceDialog::ClearRecords()
{
    size_t i;
    for (i = 0; i < m_recordData.GetCount(); i++)
    {
        delete m_recordData[i];
    }
    m_recordData.Clear();
}

// Compare items
int pxProjectMaintenanceDialog::CompareItems(pxMaintenanceListData* searchData1, pxMaintenanceListData* searchData2, int col)
{
    if (!searchData1 || !searchData2)
        return 0;

    if (col == 0)
    {
        return wxStricmp(searchData1->m_title, searchData2->m_title);
    }
    else if (col == 1)
    {
        return wxStricmp(searchData1->m_status, searchData2->m_status);
    }
    else if (col == 2)
    {
        return wxStricmp(searchData1->m_id, searchData2->m_id);
    }
    else if (col == 3)
    {
        return wxStricmp(searchData1->m_parentId, searchData2->m_parentId);
    }
    else if (col == 4)
    {
        return wxStricmp(searchData1->m_dataType, searchData2->m_dataType);
    }
    else if (col == 5)
    {
        if (!searchData1->m_created.IsValid())
            return -1;
        else if (!searchData2->m_created.IsValid())
            return 1;
        else if (searchData1->m_created == searchData2->m_created)
            return 0;
        else if (searchData1->m_created < searchData2->m_created)
            return -1;
        else
            return 1;
    }

    return 0;
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_COMPACT
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogCompactClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_project)
    {
        wxULongLong beforeSize, afterSize;
        if (m_project->Compact(beforeSize, afterSize))
        {
            wxMessageBox(_("Project compacted."), _("Compact Project"), wxICON_INFORMATION|wxOK, this);
        }
        else
        {
            wxMessageBox(_("Sorry, the project could not be compacted."), _("Compact Project"), wxICON_INFORMATION|wxOK, this);
        }
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_DELETE_ORPHANS
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogDeleteOrphansClick( wxCommandEvent& WXUNUSED(event) )
{
    int ans = wxMessageBox(wxString::Format(_("Delete orphans?\n\nIt is recommended you back up your file before this operation.")), _("Orphan Deletion"), wxOK|wxCANCEL|wxICON_QUESTION, this);
    if (ans == wxOK)
    {
        pxProjectSQLStorage* storage = wxDynamicCast(m_project->GetProjectStorage(), pxProjectSQLStorage);
        if (storage && storage->GetDB())
        {
            wxBusyCursor busy;
            int i;
            for (i = 0; i < m_listCtrl->GetItemCount(); i++)
            {
                pxMaintenanceListData* data = (pxMaintenanceListData*) m_listCtrl->GetItemData(i);
                if (data->m_status == wxT("Orphan"))
                {
                    wxString id = data->m_id;
                    wxString title = data->m_title;
                    
                    bool success = storage->DeleteDocumentObject(wxT("ProjectObjects"), id);
                    if (!success)
                    {
                        wxMessageBox(wxString::Format(_("Sorry, failed to delete %s."), title.c_str()), _("Record Deletion"), wxOK|wxICON_INFORMATION, this);
                    }
                }
            }
            FillRecordsCtrl();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROJECTMAINTENANCEDIALOG_RESAVE
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogResaveClick( wxCommandEvent& event )
{
    if (m_project)
    {
        {
            wxBusyCursor busy;
            m_project->ResaveAll();
            wxULongLong beforeSize, afterSize;
            m_project->Compact(beforeSize, afterSize);
        }
        {
            wxMessageBox(_("Project resaved and compacted."), _("Resave Project"), wxICON_INFORMATION|wxOK, this);
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_PROJECTMAINTENANCEDIALOG_RESAVE
 */

void pxProjectMaintenanceDialog::OnProjectmaintenancedialogResaveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_project && !m_project->IsReadOnly());
}
