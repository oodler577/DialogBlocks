/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselector.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/06/2006 10:44:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbelementselector.h"
#include "wbmodule.h"
#include "dialogblocks.h"

////@begin XPM images
////@end XPM images

/*!
 * wbElementSelector type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementSelector, wxDialog )

/*!
 * wbElementSelector event table definition
 */

BEGIN_EVENT_TABLE( wbElementSelector, wxDialog )

////@begin wbElementSelector event table entries
    EVT_TREE_SEL_CHANGED( ID_ELEMENTSELECTOR_TREE, wbElementSelector::OnElementselectorTreeSelChanged )
    EVT_TREE_ITEM_ACTIVATED( ID_ELEMENTSELECTOR_TREE, wbElementSelector::OnElementselectorTreeItemActivated )

    EVT_BUTTON( wxID_OK, wbElementSelector::OnOkClick )
    EVT_UPDATE_UI( wxID_OK, wbElementSelector::OnOkUpdate )

    EVT_BUTTON( wxID_HELP, wbElementSelector::OnHelpClick )

////@end wbElementSelector event table entries

END_EVENT_TABLE()

/*!
 * wbElementSelector constructors
 */

wbElementSelector::wbElementSelector( )
{
}

wbElementSelector::wbElementSelector( const wxString& toolkitModule, wxWindow* parent, wxWindowID id, const wxString& caption, int flags, const wxPoint& pos, const wxSize& size, long style )
{
    Create(toolkitModule, parent, id, caption, flags, pos, size, style);
}

/*!
 * ElementSelector creator
 */

bool wbElementSelector::Create( const wxString& toolkitModule, wxWindow* parent, wxWindowID id, const wxString& caption, int flags, const wxPoint& pos, const wxSize& size, long style )
{
    m_selectionFlags = flags;

////@begin wbElementSelector member initialisation
    m_elementsCtrl = NULL;
////@end wbElementSelector member initialisation

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();

    m_elementsCtrl->AddContent(toolkitModule);

    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();

    return true;
}

/*!
 * Control creation for ElementSelector
 */

void wbElementSelector::CreateControls()
{    
////@begin wbElementSelector content construction
    wbElementSelector* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please choose an element."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    m_elementsCtrl = new wbElementCtrl( itemDialog1, ID_ELEMENTSELECTOR_TREE, m_selectionFlags, wxDefaultPosition, wxSize(300, 280), wxTR_HIDE_ROOT|wxTR_SINGLE );
    m_elementsCtrl->SetHelpText(_("The available elements."));
    if (wbElementSelector::ShowToolTips())
        m_elementsCtrl->SetToolTip(_("The available elements."));
    itemBoxSizer3->Add(m_elementsCtrl, 1, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer7 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer7, 0, wxGROW|wxALL, 5);
    wxButton* itemButton8 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetDefault();
    itemButton8->SetHelpText(_("Click to choose the selected element."));
    if (wbElementSelector::ShowToolTips())
        itemButton8->SetToolTip(_("Click to choose the selected element."));
    itemStdDialogButtonSizer7->AddButton(itemButton8);

    wxButton* itemButton9 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Click to cancel this operation."));
    if (wbElementSelector::ShowToolTips())
        itemButton9->SetToolTip(_("Click to cancel this operation."));
    itemStdDialogButtonSizer7->AddButton(itemButton9);

    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click for more help on this dialog."));
    if (wbElementSelector::ShowToolTips())
        itemButton10->SetToolTip(_("Click for more help on this dialog."));
    itemStdDialogButtonSizer7->AddButton(itemButton10);

    itemStdDialogButtonSizer7->Realize();

////@end wbElementSelector content construction
}

/*!
 * Should we show tooltips?
 */

bool wbElementSelector::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbElementSelector::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbElementSelector bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbElementSelector bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbElementSelector::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbElementSelector icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbElementSelector icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbElementSelector::OnOkClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in ElementSelector.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in ElementSelector. 
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbElementSelector::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Element selector dialog"), this);
}


/*!
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENTSELECTOR_TREE
 */

void wbElementSelector::OnElementselectorTreeSelChanged( wxTreeEvent& event )
{
////@begin wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENTSELECTOR_TREE in ElementSelector.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENTSELECTOR_TREE in ElementSelector. 
}


/*!
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wbElementSelector::OnOkUpdate( wxUpdateUIEvent& event )
{
    event.Enable(HasValidSelection());
}

/// Gets the selected element name
wxString wbElementSelector::GetSelectedElementName()
{
    return m_elementsCtrl->GetSelectedElementName();
}

/// Gets the selected element name
int wbElementSelector::GetSelectedElementId()
{
    return m_elementsCtrl->GetSelectedElementId();
}

/// Is a valid element selected? (Might be intermediate node)
bool wbElementSelector::HasValidSelection()
{
    if (!m_elementsCtrl)
        return false;

    return m_elementsCtrl->HasValidSelection();
}

/// Find id for name
int wbElementSelector::FindIdForName(const wxString& elementName)
{
    if (!m_elementsCtrl)
        return -1;
        
    return m_elementsCtrl->FindIdForName(elementName);
}

/*!
 * wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_ELEMENTSELECTOR_TREE
 */

void wbElementSelector::OnElementselectorTreeItemActivated( wxTreeEvent& event )
{
    if (HasValidSelection())
        EndModal(wxID_OK);
    else
        event.Skip();
}
