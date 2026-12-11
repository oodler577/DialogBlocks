/////////////////////////////////////////////////////////////////////////////
// Name:        pxdocumentbehaviourdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/01/2010 19:15:47
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

////@begin includes
////@end includes

#include "pixie/pxdocumentbehaviourdialog.h"

#include "pixie/pxprojecttemplate.h"
#include "pixie/pxdoctemplate.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * pxDocumentBehaviourDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxDocumentBehaviourDialog, wxDialog )


/*
 * pxDocumentBehaviourDialog event table definition
 */

BEGIN_EVENT_TABLE( pxDocumentBehaviourDialog, wxDialog )

////@begin pxDocumentBehaviourDialog event table entries
    EVT_LISTBOX( ID_DOCTYPESLISTBOX, pxDocumentBehaviourDialog::OnDoctypeslistboxSelected )
    EVT_UPDATE_UI( ID_ALWAYSCREATETAB, pxDocumentBehaviourDialog::OnAlwayscreatetabUpdate )
    EVT_UPDATE_UI( ID_ALWAYSPROMPTTOSAVE, pxDocumentBehaviourDialog::OnAlwaysprompttosaveUpdate )
////@end pxDocumentBehaviourDialog event table entries

END_EVENT_TABLE()


/*
 * pxDocumentBehaviourDialog constructors
 */

pxDocumentBehaviourDialog::pxDocumentBehaviourDialog()
{
    Init();
}

pxDocumentBehaviourDialog::pxDocumentBehaviourDialog( pxProjectTemplate* projectTemplate, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(projectTemplate, parent, id, caption, pos, size, style);
}


/*
 * pxDocumentBehaviourDialog creator
 */

bool pxDocumentBehaviourDialog::Create( pxProjectTemplate* projectTemplate, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_projectTemplate = projectTemplate;
    
////@begin pxDocumentBehaviourDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxDocumentBehaviourDialog creation
    return true;
}


/*
 * pxDocumentBehaviourDialog destructor
 */

pxDocumentBehaviourDialog::~pxDocumentBehaviourDialog()
{
////@begin pxDocumentBehaviourDialog destruction
////@end pxDocumentBehaviourDialog destruction
}


/*
 * Member initialisation
 */

void pxDocumentBehaviourDialog::Init()
{
////@begin pxDocumentBehaviourDialog member initialisation
    m_documentTemplateListBox = NULL;
    m_createNewTabCtrl = NULL;
    m_alwaysPromptCtrl = NULL;
////@end pxDocumentBehaviourDialog member initialisation
}


/*
 * Control creation for pxDocumentBehaviourDialog
 */

void pxDocumentBehaviourDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin pxDocumentBehaviourDialog content construction
    pxDocumentBehaviourDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Document &types:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_documentTemplateListBoxStrings;
    m_documentTemplateListBox = new wxListBox( itemDialog1, ID_DOCTYPESLISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(167, 86)), m_documentTemplateListBoxStrings, wxLB_SINGLE );
    itemBoxSizer3->Add(m_documentTemplateListBox, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_createNewTabCtrl = new wxCheckBox( itemDialog1, ID_ALWAYSCREATETAB, _("Create a new &tab for each document"), wxDefaultPosition, wxDefaultSize, 0 );
    m_createNewTabCtrl->SetValue(false);
    itemBoxSizer3->Add(m_createNewTabCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_alwaysPromptCtrl = new wxCheckBox( itemDialog1, ID_ALWAYSPROMPTTOSAVE, _("&Always prompt to save this type of document"), wxDefaultPosition, wxDefaultSize, 0 );
    m_alwaysPromptCtrl->SetValue(false);
    itemBoxSizer3->Add(m_alwaysPromptCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer10 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer10, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_OK, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetDefault();
    itemStdDialogButtonSizer10->AddButton(itemButton11);

    itemStdDialogButtonSizer10->Realize();

////@end pxDocumentBehaviourDialog content construction

    FillDocumentTemplateList();
    if (m_documentTemplates.GetCount() > 0)
    {
        m_documentTemplateListBox->SetSelection(0);
        ShowDocumentTemplate(0);
    }
}


/*
 * Should we show tooltips?
 */

bool pxDocumentBehaviourDialog::ShowToolTips()
{
    return true;
}

// Fills the listbox with document template names
void pxDocumentBehaviourDialog::FillDocumentTemplateList()
{
    m_documentTemplates.Clear();
    m_documentTemplateListBox->Clear();
    
    wxObjectList::compatibility_iterator node = m_projectTemplate->GetDocumentTemplates().GetFirst();
    while (node)
    {
        pxDocumentTemplate* templ = (pxDocumentTemplate*) node->GetData();
        if (templ->IsVisible() && !templ->IsTransient())
        {
            m_documentTemplates.Append(templ);
            m_documentTemplateListBox->Append(wxGetTranslation(templ->GetDisplayName()));
        }
        node = node->GetNext();
    }
}
    
// Shows the given document template
void pxDocumentBehaviourDialog::ShowDocumentTemplate(int sel)
{
    TransferDataFromWindow();
    
    if (sel != -1)
    {
        pxDocumentTemplate* templ = (pxDocumentTemplate*) m_documentTemplates.Item(sel)->GetData();
        m_createNewTabCtrl->SetValidator(wxGenericValidator(& templ->m_hasUniqueTab));
        m_alwaysPromptCtrl->SetValidator(wxGenericValidator(& templ->m_promptToSave));
    }
    else
    {
        m_createNewTabCtrl->SetValidator(wxDefaultValidator);
        m_alwaysPromptCtrl->SetValidator(wxDefaultValidator);
    }

    TransferDataToWindow();
}
    

/*
 * Get bitmap resources
 */

wxBitmap pxDocumentBehaviourDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxDocumentBehaviourDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxDocumentBehaviourDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxDocumentBehaviourDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxDocumentBehaviourDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxDocumentBehaviourDialog icon retrieval
}


/*
 * wxEVT_UPDATE_UI event handler for ID_ALWAYSCREATETAB
 */

void pxDocumentBehaviourDialog::OnAlwayscreatetabUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_documentTemplateListBox->GetSelection() != wxNOT_FOUND);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_ALWAYSPROMPTTOSAVE
 */

void pxDocumentBehaviourDialog::OnAlwaysprompttosaveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_documentTemplateListBox->GetSelection() != wxNOT_FOUND);
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_DOCTYPESLISTBOX
 */

void pxDocumentBehaviourDialog::OnDoctypeslistboxSelected( wxCommandEvent& event )
{
    ShowDocumentTemplate(event.GetSelection());
}

