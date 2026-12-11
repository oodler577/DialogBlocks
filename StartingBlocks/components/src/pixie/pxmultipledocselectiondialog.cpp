/////////////////////////////////////////////////////////////////////////////
// Name:        pxmultipledocselectiondialog.cpp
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
#include "pixie/pxmultipledocselectiondialog.h"
#include "pixie/pxvalconfig.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*!
 * pxMultipleDocumentSelectionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxMultipleDocumentSelectionDialog, wxScrollingDialog )


/*!
 * pxMultipleDocumentSelectionDialog event table definition
 */

BEGIN_EVENT_TABLE( pxMultipleDocumentSelectionDialog, wxScrollingDialog )

////@begin pxMultipleDocumentSelectionDialog event table entries
    EVT_BUTTON( ID_MULTIPLE_DOCUMENT_SELECTION_CHECK_ALL, pxMultipleDocumentSelectionDialog::OnMultipleDocumentSelectionCheckAllClick )
    EVT_BUTTON( ID_MULTIPLE_DOCUMENT_SELECTION_CLEAR_ALL, pxMultipleDocumentSelectionDialog::OnMultipleDocumentSelectionClearAllClick )
    EVT_BUTTON( wxID_HELP, pxMultipleDocumentSelectionDialog::OnHelpClick )
////@end pxMultipleDocumentSelectionDialog event table entries

END_EVENT_TABLE()

wxUICustomization* pxMultipleDocumentSelectionDialog::sm_uiCustomization = NULL;
long pxMultipleDocumentSelectionDialog::sm_helpId = -1;

/*!
 * pxMultipleDocumentSelectionDialog constructors
 */

pxMultipleDocumentSelectionDialog::pxMultipleDocumentSelectionDialog()
{
    Init();
}

pxMultipleDocumentSelectionDialog::pxMultipleDocumentSelectionDialog( pxDocument* fromDoc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(fromDoc, parent, id, caption, pos, size, style);
}


/*!
 * joPrintSelectionsDialog creator
 */

bool pxMultipleDocumentSelectionDialog::Create( pxDocument* fromDoc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_fromDocument = fromDoc;

    UIUtilities::SetStandardWindowVariant(this);

////@begin pxMultipleDocumentSelectionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxMultipleDocumentSelectionDialog creation
    return true;
}


/*!
 * pxMultipleDocumentSelectionDialog destructor
 */

pxMultipleDocumentSelectionDialog::~pxMultipleDocumentSelectionDialog()
{
////@begin pxMultipleDocumentSelectionDialog destruction
////@end pxMultipleDocumentSelectionDialog destruction
}


/*!
 * Member initialisation
 */

void pxMultipleDocumentSelectionDialog::Init()
{
    m_fromDocument = NULL;

////@begin pxMultipleDocumentSelectionDialog member initialisation
    m_createAsChildren = false;
    m_label = _("Select the documents you are interested in.");
    m_parentSizer = NULL;
    m_labelCtrl = NULL;
    m_scrapSelectionPanel = NULL;
    m_standardButtonSizer = NULL;
    m_createAsChildrenCtrl = NULL;
    m_actualStandardButtonSizer = NULL;
    m_helpButton = NULL;
////@end pxMultipleDocumentSelectionDialog member initialisation
}


/*!
 * Control creation for joPrintSelectionsDialog
 */

void pxMultipleDocumentSelectionDialog::CreateControls()
{
////@begin pxMultipleDocumentSelectionDialog content construction
    pxMultipleDocumentSelectionDialog* itemScrollingDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrollingDialog1->SetSizer(itemBoxSizer2);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_parentSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Select the documents you are interested in."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(m_labelCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_scrapSelectionPanel = new pxDocumentSelectionPanel( itemScrollingDialog1, ID_MULTIPLE_DOCUMENT_DIALOG_SELECTION_PANEL, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(233, 185)), wxNO_BORDER|wxTAB_TRAVERSAL );
    itemBoxSizer5->Add(m_scrapSelectionPanel, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxALIGN_TOP, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemScrollingDialog1, ID_MULTIPLE_DOCUMENT_SELECTION_CHECK_ALL, _("C&heck All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton8, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemScrollingDialog1, ID_MULTIPLE_DOCUMENT_SELECTION_CLEAR_ALL, _("Clear &All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton9, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_parentSizer->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_standardButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(m_standardButtonSizer, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_createAsChildrenCtrl = new wxCheckBox( itemScrollingDialog1, ID_MULTIPLE_DOCUMENT_SELECTION_CREATE_AS_CHILDREN, _("C&reate as children"), wxDefaultPosition, wxDefaultSize, 0 );
    m_createAsChildrenCtrl->SetValue(false);
    m_createAsChildrenCtrl->SetHelpText(_("Check to create the selections as children."));
    if (pxMultipleDocumentSelectionDialog::ShowToolTips())
        m_createAsChildrenCtrl->SetToolTip(_("Check to create the selections as children."));
    m_standardButtonSizer->Add(m_createAsChildrenCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_actualStandardButtonSizer = new wxStdDialogButtonSizer;

    m_standardButtonSizer->Add(m_actualStandardButtonSizer, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);
    wxButton* itemButton14 = new wxButton( itemScrollingDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemButton14->SetHelpText(_("Confirms your selections."));
    if (pxMultipleDocumentSelectionDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Confirms your selections."));
    m_actualStandardButtonSizer->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemScrollingDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Cancels this operation."));
    if (pxMultipleDocumentSelectionDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Cancels this operation."));
    m_actualStandardButtonSizer->AddButton(itemButton15);

    m_helpButton = new wxButton( itemScrollingDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    m_helpButton->SetHelpText(_("Shows further help."));
    if (pxMultipleDocumentSelectionDialog::ShowToolTips())
        m_helpButton->SetToolTip(_("Shows further help."));
    m_actualStandardButtonSizer->AddButton(m_helpButton);

    m_actualStandardButtonSizer->Realize();

    // Set validators
    m_labelCtrl->SetValidator( wxGenericValidator(& m_label) );
    m_createAsChildrenCtrl->SetValidator( wxGenericValidator(& m_createAsChildren) );
////@end pxMultipleDocumentSelectionDialog content construction

    m_scrapSelectionPanel->SetTopDocument(m_fromDocument);
    //m_scrapSelectionPanel->SetProject(m_fromDocument->GetProject());
    m_scrapSelectionPanel->Populate(false);

    if (!GetUICustomization() || GetHelpId() == -1)
    {
        m_actualStandardButtonSizer->Show(m_helpButton, false);
    }
    
#if 0
    if (m_previewing)
    {
        m_printProjectCtrl->SetLabel(_("Preview Project"));
        m_choosePartsCtrl->SetLabel(_("Choose the parts of the project you wish to preview."));
    }
    else
    {
        m_printProjectCtrl->SetLabel(_("Print Project"));
        m_choosePartsCtrl->SetLabel(_("Choose the parts of the project you wish to print."));
    }
#endif
}

/// Data transfer
bool pxMultipleDocumentSelectionDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    m_scrapSelectionPanel->TransferDataFromWindow();

    return true;
}

bool pxMultipleDocumentSelectionDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();

    m_scrapSelectionPanel->TransferDataToWindow();

    return true;
}

void pxMultipleDocumentSelectionDialog::ShowCreateAsChildren(bool show)
{
    m_standardButtonSizer->Show(m_createAsChildrenCtrl, show);
}

// If true, will check parents when child is checked
void pxMultipleDocumentSelectionDialog::SetAutoCheckParents(bool b)
{
    if (m_scrapSelectionPanel)
        m_scrapSelectionPanel->SetAutoCheckParents(b);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void pxMultipleDocumentSelectionDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetUICustomization() && GetHelpId() != -1)
        GetUICustomization()->ShowHelp(GetHelpId(), this);
}


/*!
 * Should we show tooltips?
 */

bool pxMultipleDocumentSelectionDialog::ShowToolTips()
{
    if (GetUICustomization())
        return GetUICustomization()->UseToolTips();
    else
        return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap pxMultipleDocumentSelectionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxMultipleDocumentSelectionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxMultipleDocumentSelectionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon pxMultipleDocumentSelectionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxMultipleDocumentSelectionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxMultipleDocumentSelectionDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLE_DOCUMENT_SELECTION_CHECK_ALL
 */

void pxMultipleDocumentSelectionDialog::OnMultipleDocumentSelectionCheckAllClick( wxCommandEvent& event )
{
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckChildren(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), true);
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckItem(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLE_DOCUMENT_SELECTION_CLEAR_ALL
 */

void pxMultipleDocumentSelectionDialog::OnMultipleDocumentSelectionClearAllClick( wxCommandEvent& event )
{
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckChildren(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), false);
    m_scrapSelectionPanel->m_checkTreeCtrl->CheckItem(m_scrapSelectionPanel->m_checkTreeCtrl->GetRootItem(), false);
}
