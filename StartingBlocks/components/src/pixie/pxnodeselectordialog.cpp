/////////////////////////////////////////////////////////////////////////////
// Name:        pxnodeselectordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/01/2010 20:12:03
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "pixie/pxprojman.h"
#include "pixie/pxnodeselectordialog.h"
#include "uiutils/uiutils.h"
#include "uiutils/namedimagelist.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * pxDocumentSelectorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxDocumentSelectorDialog, wxDialog )


/*
 * pxDocumentSelectorDialog event table definition
 */

BEGIN_EVENT_TABLE( pxDocumentSelectorDialog, wxDialog )

////@begin pxDocumentSelectorDialog event table entries
    EVT_TREE_SEL_CHANGED( wxID_ANY, pxDocumentSelectorDialog::OnAnySelChanged )
    EVT_TREE_ITEM_ACTIVATED( wxID_ANY, pxDocumentSelectorDialog::OnAnyItemActivated )
////@end pxDocumentSelectorDialog event table entries

END_EVENT_TABLE()


/*
 * pxDocumentSelectorDialog constructors
 */

pxDocumentSelectorDialog::pxDocumentSelectorDialog()
{
    Init();
}

pxDocumentSelectorDialog::pxDocumentSelectorDialog( pxDocument* root, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(root, parent, id, caption, pos, size, style);
}


/*
 * pxNodeSelectorDialog creator
 */

bool pxDocumentSelectorDialog::Create( pxDocument* root, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_rootDoc = root;
    
////@begin pxDocumentSelectorDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxDocumentSelectorDialog creation
    return true;
}


/*
 * pxDocumentSelectorDialog destructor
 */

pxDocumentSelectorDialog::~pxDocumentSelectorDialog()
{
////@begin pxDocumentSelectorDialog destruction
////@end pxDocumentSelectorDialog destruction
}

/*
 * Member initialisation
 */

void pxDocumentSelectorDialog::Init()
{
    m_rootDoc = NULL;
    m_selection = NULL;
    m_treeData = NULL;
    
////@begin pxDocumentSelectorDialog member initialisation
    m_treeCtrl = NULL;
////@end pxDocumentSelectorDialog member initialisation
}


/*
 * Control creation for pxNodeSelectorDialog
 */

void pxDocumentSelectorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin pxDocumentSelectorDialog content construction
    pxDocumentSelectorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please select a document."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_treeCtrl = new wxTreeCtrl( itemDialog1, wxID_ANY, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(213, 172)), wxTR_SINGLE|wxSUNKEN_BORDER );
    itemBoxSizer3->Add(m_treeCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer7 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Confirms your selections."));
    if (pxDocumentSelectorDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Confirms your selections."));
    itemStdDialogButtonSizer7->AddButton(itemButton8);

    wxButton* itemButton9 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Cancels this operation."));
    if (pxDocumentSelectorDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer7->AddButton(itemButton9);

    itemStdDialogButtonSizer7->Realize();

////@end pxDocumentSelectorDialog content construction

    //pxApplyCustomForegroundColour(m_treeCtrl);

    //pxGetProjectManager().GetImageListManager().CreateImageList(GetImageListSize());
    //m_treeCtrl->SetImageList(pxGetProjectManager().GetImageList(GetImageListSize()));

    pxGetProjectManager().GetImageStore().Populate(& m_namedImageList, pxGetProjectManager().GetImageStore().DetermineImageListSize(wxSize(16,16), this));
    m_treeCtrl->SetImageList(m_namedImageList.GetImageList());

    wxTreeItemId nullId;
    AddItem(nullId, m_rootDoc);
}

#if 0
// Use DPI-appropriate size
wxSize pxDocumentSelectorDialog::GetImageListSize() const
{
    return pxGetProjectManager().GetImageListManager().DetermineImageListSize(wxSize(16,16), this);
}
#endif

/*
 * Should we show tooltips?
 */

bool pxDocumentSelectorDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap pxDocumentSelectorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxDocumentSelectorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxDocumentSelectorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxDocumentSelectorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxDocumentSelectorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxDocumentSelectorDialog icon retrieval
}

// Adds a child
void pxDocumentSelectorDialog::AddItem(wxTreeItemId& parentId, pxDocument* doc)
{
    int image = GetNamedImageList().FindIconIndex(doc->GetIconName());

    wxTreeItemId id;

    pxDocumentSelectorTreeData* item = new pxDocumentSelectorTreeData(& m_treeData, doc);

    if (parentId.IsOk())
        id = m_treeCtrl->AppendItem(parentId, doc->GetName(), image, -1,
                                    item);
    else
        id = m_treeCtrl->AddRoot(doc->GetName(), image, -1, item);

    item->SetTreeItemId(id);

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

// Sets the initial selection
void pxDocumentSelectorDialog::SetSelection(pxDocument* doc)
{
    pxDocumentSelectorTreeData* p = m_treeData;

    while (p)
    {
        if (p->GetDocument() == doc)
        {
            m_treeCtrl->SelectItem(p->GetTreeItemId());
            return;
        }
        p = p->GetNext();
    }
}    

/*
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for wxID_ANY
 */

void pxDocumentSelectorDialog::OnAnySelChanged( wxTreeEvent& event )
{
    wxTreeItemId id = m_treeCtrl->GetSelection();
    if (id.IsOk())
    {
        m_selection = ((pxDocumentSelectorTreeData*) m_treeCtrl->GetItemData(id))->GetDocument();
    }
}


/*
 * wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for wxID_ANY
 */

void pxDocumentSelectorDialog::OnAnyItemActivated( wxTreeEvent& event )
{
    EndModal(wxID_OK);
}

pxDocumentSelectorTreeData::pxDocumentSelectorTreeData(pxDocumentSelectorTreeData** previous, pxDocument* doc)
{
    m_document = doc;
    m_next = *previous;
    *previous = this;
}
