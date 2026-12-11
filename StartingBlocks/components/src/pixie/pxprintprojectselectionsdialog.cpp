/////////////////////////////////////////////////////////////////////////////
// Name:        printprojectselectionsdialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     29/02/2008 10:36:33
// RCS-ID:
// Copyright:   (c) Anthemion Software Ltd.
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

////@begin includes
////@end includes

#include "wx/imaglist.h"
#include "uiutils/scrollingdialog.h"
#include "pixie/pxprintprojectselectionsdialog.h"
#include "pixie/pxvalconfig.h"

#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*!
 * pxPrintProjectSelectionsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxPrintProjectSelectionsDialog, wxScrollingDialog )


/*!
 * pxPrintProjectSelectionsDialog event table definition
 */

BEGIN_EVENT_TABLE( pxPrintProjectSelectionsDialog, wxScrollingDialog )

////@begin pxPrintProjectSelectionsDialog event table entries
    EVT_BUTTON( ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CHECK_ALL, pxPrintProjectSelectionsDialog::OnPrintProjectScrapSelectionPanelCheckAllClick )
    EVT_BUTTON( ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CLEAR_ALL, pxPrintProjectSelectionsDialog::OnPrintProjectScrapSelectionPanelClearAllClick )
    EVT_BUTTON( wxID_HELP, pxPrintProjectSelectionsDialog::OnHelpClick )
////@end pxPrintProjectSelectionsDialog event table entries

END_EVENT_TABLE()

wxUICustomization* pxPrintProjectSelectionsDialog::sm_uiCustomization = NULL;
long pxPrintProjectSelectionsDialog::sm_helpId = -1;

/*!
 * pxPrintProjectSelectionsDialog constructors
 */

pxPrintProjectSelectionsDialog::pxPrintProjectSelectionsDialog()
{
    Init();
}

pxPrintProjectSelectionsDialog::pxPrintProjectSelectionsDialog( bool previewing, pxDocument* fromDoc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(previewing, fromDoc, parent, id, caption, pos, size, style);
}


/*!
 * joPrintSelectionsDialog creator
 */

bool pxPrintProjectSelectionsDialog::Create( bool previewing, pxDocument* fromDoc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_fromDocument = fromDoc;
    m_previewing = previewing;

    UIUtilities::SetStandardWindowVariant(this);

////@begin pxPrintProjectSelectionsDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxPrintProjectSelectionsDialog creation
    return true;
}


/*!
 * pxPrintProjectSelectionsDialog destructor
 */

pxPrintProjectSelectionsDialog::~pxPrintProjectSelectionsDialog()
{
////@begin pxPrintProjectSelectionsDialog destruction
////@end pxPrintProjectSelectionsDialog destruction
}


/*!
 * Member initialisation
 */

void pxPrintProjectSelectionsDialog::Init()
{
    m_fromDocument = NULL;
    m_previewing = false;
    m_showDialogNextTime = false;

////@begin pxPrintProjectSelectionsDialog member initialisation
    m_parentSizer = NULL;
    m_printProjectCtrl = NULL;
    m_choosePartsCtrl = NULL;
    m_scrapSelectionPanel = NULL;
    m_showNextTimeSizerParent = NULL;
    m_showNextTimeCtrl = NULL;
////@end pxPrintProjectSelectionsDialog member initialisation
}


/*!
 * Control creation for joPrintSelectionsDialog
 */

void pxPrintProjectSelectionsDialog::CreateControls()
{
////@begin pxPrintProjectSelectionsDialog content construction
    pxPrintProjectSelectionsDialog* itemScrollingDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrollingDialog1->SetSizer(itemBoxSizer2);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_parentSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_printProjectCtrl = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Print Project"), wxDefaultPosition, wxDefaultSize, 0 );
    m_printProjectCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_parentSizer->Add(m_printProjectCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_choosePartsCtrl = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Choose the parts of the project you wish to print."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(m_choosePartsCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_parentSizer->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Selections:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer8, 1, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_scrapSelectionPanel = new pxDocumentSelectionPanel( itemScrollingDialog1, ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(233, 185)), wxNO_BORDER|wxTAB_TRAVERSAL );
    itemBoxSizer8->Add(m_scrapSelectionPanel, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer10, 0, wxALIGN_TOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemScrollingDialog1, ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CHECK_ALL, _("C&heck All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton11, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemScrollingDialog1, ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CLEAR_ALL, _("Clear &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_parentSizer->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_showNextTimeSizerParent = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(m_showNextTimeSizerParent, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_showNextTimeCtrl = new wxCheckBox( itemScrollingDialog1, ID_PRINT_PROJECT_SHOW_NEXT_TIME, _("Show &next time"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showNextTimeCtrl->SetValue(false);
    m_showNextTimeCtrl->SetHelpText(_("Clear to avoid showing this dialog in future."));
    if (pxPrintProjectSelectionsDialog::ShowToolTips())
        m_showNextTimeCtrl->SetToolTip(_("Clear to avoid showing this dialog in future."));
    m_showNextTimeSizerParent->Add(m_showNextTimeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer16 = new wxStdDialogButtonSizer;

    m_showNextTimeSizerParent->Add(itemStdDialogButtonSizer16, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);
    wxButton* itemButton17 = new wxButton( itemScrollingDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetDefault();
    itemButton17->SetHelpText(_("Confirms your selections."));
    if (pxPrintProjectSelectionsDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Confirms your selections."));
    itemStdDialogButtonSizer16->AddButton(itemButton17);

    wxButton* itemButton18 = new wxButton( itemScrollingDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetHelpText(_("Cancels this operation."));
    if (pxPrintProjectSelectionsDialog::ShowToolTips())
        itemButton18->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer16->AddButton(itemButton18);

    wxButton* itemButton19 = new wxButton( itemScrollingDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Shows further help."));
    if (pxPrintProjectSelectionsDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Shows further help."));
    itemStdDialogButtonSizer16->AddButton(itemButton19);

    itemStdDialogButtonSizer16->Realize();

    // Set validators
    m_showNextTimeCtrl->SetValidator( wxGenericValidator(& m_showDialogNextTime) );
////@end pxPrintProjectSelectionsDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    // TODO: API to show checkbox
    m_showNextTimeSizerParent->Show(m_showNextTimeCtrl, false);

    m_scrapSelectionPanel->SetTopDocument(m_fromDocument);
    m_scrapSelectionPanel->SetProject(m_fromDocument->GetProject());
    m_scrapSelectionPanel->Populate();

    if (!m_customHeading.IsEmpty() && !m_customExplanation.IsEmpty())
    {
        m_printProjectCtrl->SetLabel(m_customHeading);
        m_choosePartsCtrl->SetLabel(m_customExplanation);
    }
    else if (m_previewing)
    {
        m_printProjectCtrl->SetLabel(_("Preview Project"));
        m_choosePartsCtrl->SetLabel(_("Choose the parts of the project you wish to preview."));
    }
    else
    {
        m_printProjectCtrl->SetLabel(_("Print Project"));
        m_choosePartsCtrl->SetLabel(_("Choose the parts of the project you wish to print."));
    }
}

/// Data transfer
bool pxPrintProjectSelectionsDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    m_scrapSelectionPanel->TransferDataFromWindow();

    return true;
}

bool pxPrintProjectSelectionsDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();

    m_scrapSelectionPanel->TransferDataToWindow();

    return true;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void pxPrintProjectSelectionsDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetUICustomization() && GetHelpId() != -1)
        GetUICustomization()->ShowHelp(GetHelpId(), this);
}


/*!
 * Should we show tooltips?
 */

bool pxPrintProjectSelectionsDialog::ShowToolTips()
{
    if (GetUICustomization())
        return GetUICustomization()->UseToolTips();
    else
        return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap pxPrintProjectSelectionsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxPrintProjectSelectionsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxPrintProjectSelectionsDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon pxPrintProjectSelectionsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxPrintProjectSelectionsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxPrintProjectSelectionsDialog icon retrieval
}


////@begin XPM images
////@end XPM images

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CHECK_ALL
 */

void pxPrintProjectSelectionsDialog::OnPrintProjectScrapSelectionPanelCheckAllClick( wxCommandEvent& event )
{
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckChildren(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), true);
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckItem(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PRINT_PROJECT_SCRAP_SELECTION_PANEL_CLEAR_ALL
 */

void pxPrintProjectSelectionsDialog::OnPrintProjectScrapSelectionPanelClearAllClick( wxCommandEvent& event )
{
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckChildren(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), false);
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckItem(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), false);
}

/*!
 * pxDocumentSelectionPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxDocumentSelectionPanel, wxPanel )


/*!
 * pxDocumentSelectionPanel event table definition
 */

BEGIN_EVENT_TABLE( pxDocumentSelectionPanel, wxPanel )

////@begin pxDocumentSelectionPanel event table entries
////@end pxDocumentSelectionPanel event table entries

    EVT_CHECKTREECTRL_TOGGLED(wxID_ANY, pxDocumentSelectionPanel::OnOptionToggled)

END_EVENT_TABLE()


/*!
 * pxDocumentSelectionPanel constructors
 */

pxDocumentSelectionPanel::pxDocumentSelectionPanel()
{
    Init();
}

pxDocumentSelectionPanel::pxDocumentSelectionPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * joScrapSelectionPanel creator
 */

bool pxDocumentSelectionPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();

    SetInitialSize(size);
    Layout();

    return true;
}


/*!
 * pxDocumentSelectionPanel destructor
 */

pxDocumentSelectionPanel::~pxDocumentSelectionPanel()
{
////@begin pxDocumentSelectionPanel destruction
////@end pxDocumentSelectionPanel destruction
}


/*!
 * Member initialisation
 */

void pxDocumentSelectionPanel::Init()
{
    m_project = NULL;
    m_topDocument = NULL;
    m_autoCheckParents = true;

////@begin pxDocumentSelectionPanel member initialisation
    m_checkTreeCtrl = NULL;
////@end pxDocumentSelectionPanel member initialisation
}


/*!
 * Control creation for joScrapSelectionPanel
 */

void pxDocumentSelectionPanel::CreateControls()
{    
////!!!@begin pxDocumentSelectionPanel content construction
    pxDocumentSelectionPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    m_checkTreeCtrl = new wxCheckTreeCtrl( itemPanel1, ID_DOCUMENT_SELECTION_PANEL_CHECKTREECTRL, wxDefaultPosition, wxSize(100, 200), wxTR_SINGLE|wxTR_HAS_BUTTONS );
    m_checkTreeCtrl->SetHelpText(_("Check the documents you wish to include."));
    if (pxDocumentSelectionPanel::ShowToolTips())
        m_checkTreeCtrl->SetToolTip(_("Check the documents you wish to include."));
    itemBoxSizer2->Add(m_checkTreeCtrl, 1, wxGROW /* |wxALL */, 5);

////!!!@end pxDocumentSelectionPanel content construction

    //pxApplyCustomForegroundColour(m_checkTreeCtrl);
}

/// Populate the tree
void pxDocumentSelectionPanel::Populate(bool selectAll)
{
    // TODO: check it's OK not to do this (now all scraps have ids in Pixie)
    //GetProject()->AssignUniqueIdentifiers();
    m_checkTreeCtrl->DeleteAllItems();

    wxTreeItemId id;
    
    pxDocument* rootNode = m_topDocument;
    if (!rootNode && GetProject())
        rootNode = GetProject()->GetProjectRootNode();
    
    AddItem(rootNode, id, selectAll);

    m_checkTreeCtrl->ExpandAll();
    m_checkTreeCtrl->SelectItem(m_checkTreeCtrl->GetRootItem());
    m_checkTreeCtrl->EnsureVisible(m_checkTreeCtrl->GetRootItem());

    FindSelections();
}

void pxDocumentSelectionPanel::AddItem(pmDocument* doc, wxTreeItemId& parentId, bool checked)
{
    pxDocumentSelectionTreeItemData* data = new pxDocumentSelectionTreeItemData(doc);

    wxTreeItemId itemId;

    if (!parentId.IsOk())
    {
        itemId = m_checkTreeCtrl->AddCheckedRoot(GetDocumentName(doc), GetDocumentName(doc), checked, data);
    }
    else
    {
        itemId = m_checkTreeCtrl->AddCheckedItem(parentId, GetDocumentName(doc), GetDocumentName(doc), checked, data);
    }

    wxList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        AddItem(child, itemId, checked);
        node = node->GetNext();
    }
}

/// Transfer data from the window
bool pxDocumentSelectionPanel::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    FindSelections();

    return true;
}

void pxDocumentSelectionPanel::FindSelections()
{
    m_selections.Clear();
    m_documentSelections.Clear();
    m_allDocuments.Clear();

    FindSelections(m_checkTreeCtrl->GetRootItem());
}

/// Find selections
void pxDocumentSelectionPanel::FindSelections(const wxTreeItemId& id)
{
    if (!id.IsOk())
        return;

    pxDocumentSelectionTreeItemData* data = NULL;
    if (id != m_checkTreeCtrl->GetRootItem())
        data = (pxDocumentSelectionTreeItemData*) m_checkTreeCtrl->GetItemData(id);
    if (data)
    {
        if (data->m_doc)
            m_allDocuments.Append(data->m_doc);

        if (data->GetChecked())
        {
            m_selections.Add(data->m_doc->GetId());
            m_documentSelections.Append(data->m_doc);
        }
    }
 
    wxTreeItemIdValue cookie;
    wxTreeItemId childId = m_checkTreeCtrl->GetFirstChild(id, cookie);
    while (childId.IsOk())
    {
        FindSelections(childId);
        childId = m_checkTreeCtrl->GetNextChild(id, cookie);
    }
}


/*!
 * Should we show tooltips?
 */

bool pxDocumentSelectionPanel::ShowToolTips()
{
    return false;
}

/*!
 * Get bitmap resources
 */

wxBitmap pxDocumentSelectionPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxDocumentSelectionPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxDocumentSelectionPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon pxDocumentSelectionPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxDocumentSelectionPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxDocumentSelectionPanel icon retrieval
}

void pxDocumentSelectionPanel::OnOptionToggled(wxCheckTreeEvent& event)
{
    wxTreeItemId id = event.GetTreeItemId();
    m_checkTreeCtrl->CheckChildren(id, event.IsChecked());
    if (event.IsChecked() && GetAutoCheckParents())
        m_checkTreeCtrl->CheckParents(id, true);

    FindSelections();
}

// Gets the name
wxString pxDocumentSelectionPanel::GetDocumentName(pxDocument* doc)
{
    return doc->GetName();
}

