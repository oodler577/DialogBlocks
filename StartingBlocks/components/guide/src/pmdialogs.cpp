/////////////////////////////////////////////////////////////////////////////
// Name:        pmdialogs.cpp
// Purpose:     Implements UI dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmdialogs.cpp,v 1.6 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wxhtml.h"
#include "wx/tooltip.h"

#include "guide/pmproject.h"
#include "guide/pmtextnote.h"
#include "guide/pmfolder.h"
#include "guide/pmwelcome.h"
#include "guide/pmroot.h"
#include "guide/pmutils.h"
#include "guide/pmdoctemplate.h"
#include "guide/pmdialogs.h"
#include "guide/pmsymbols.h"

#include "uiutils/uiutils.h"

/* New document dialog
 */

IMPLEMENT_CLASS(pmNewDocumentDialog, wxDialog)

BEGIN_EVENT_TABLE(pmNewDocumentDialog, wxDialog)
    EVT_BUTTON(wxID_OK, pmNewDocumentDialog::OnOK)
    EVT_BUTTON(wxID_HELP, pmNewDocumentDialog::OnHelp)
    EVT_CHECKBOX(pmID_NEWDOC_CREATE_AS_CHILD, pmNewDocumentDialog::OnCreateAsChild)
END_EVENT_TABLE()

pmNewDocumentDialog::pmNewDocumentDialog(wxWindow* parent)
{
    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT, true);
    Create(parent, -1, _("New ") + docName, wxDefaultPosition, wxSize(400, 300));

    m_selDoc = (pmDocumentTemplate*) NULL;

    CreateControls();

    // Accelerators
    wxAcceleratorEntry entries[1];
    entries[0].Set(wxACCEL_CMD, WXK_RETURN, wxID_OK);
    wxAcceleratorTable accel(1, entries);
    SetAcceleratorTable(accel);

    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(pmID_NEWDOC_TITLE);
    wxASSERT( (titleCtrl != NULL) );

    wxListBox* listBox = (wxListBox*) FindWindow(pmID_NEWDOC_TYPE);
    wxASSERT( (listBox != NULL) );

    wxButton* okButton = (wxButton*) FindWindow(wxID_OK);
    wxASSERT( (okButton != NULL) );

    // Fill controls with data
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetDocumentTemplates().GetFirst();
    m_noTypes = 0;
    while (node)
    {
        pmDocumentTemplate* t = (pmDocumentTemplate*) node->GetData();

        int len = t->GetDisplayNameCount();
        int i;
        for (i = 0; i < len; i++)
        {
            wxString displayName = t->GetDisplayName(i);
            if (t->IsVisible())
            {
                m_docTypes[m_noTypes] = t;
                m_noTypes ++;
                
                listBox->Append(displayName);
            }
        }

        node = node->GetNext();
    }

    // TODO: some way of setting the preferred selection
    listBox->SetSelection(0);

    wxCheckBox* childCtrl = (wxCheckBox*) FindWindow(pmID_NEWDOC_CREATE_AS_CHILD);
    wxASSERT( (childCtrl != NULL) );

    pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
    if (selDoc)
    {
        // If a folder is selected, the default should be to create as a child of it.
        if (selDoc->IsKindOf(CLASSINFO(pmProjectRootNode)) ||
            selDoc->IsFolder())
            childCtrl->SetValue(TRUE);
        else
            childCtrl->SetValue(FALSE);
    }

    WriteDescription();

    titleCtrl->SetFocus();
    okButton->SetDefault();

    Centre();
}

void pmNewDocumentDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);

    wxWindow* parent = this;

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item2 = new wxStaticBox( parent, -1, _("New ") + docName );
    wxStaticBoxSizer *item1 = new wxStaticBoxSizer( item2, wxVERTICAL );

    wxStaticText *item3 = new wxStaticText( parent, wxID_STATIC, _("&Type of ") + docName, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item3, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxString *strs4 = (wxString*) NULL;
    wxListBox *item4 = new wxListBox( parent, pmID_NEWDOC_TYPE, wxDefaultPosition, wxSize(290,100), 0, strs4, wxLB_SINGLE|wxSUNKEN_BORDER );
    item1->Add( item4, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item5 = new wxStaticText( parent, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item5, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item6 = new wxTextCtrl( parent, pmID_NEWDOC_TITLE, wxEmptyString, wxDefaultPosition, wxSize(80,-1), 0 );
    item1->Add( item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item7 = new wxStaticText( parent, pmID_NEWDOC_INFO, wxT("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item7, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item8 = new wxCheckBox( parent, pmID_NEWDOC_CREATE_AS_CHILD, _("Create as child of &selected ") + docName, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item9 = new wxBoxSizer( wxHORIZONTAL );
#ifdef __WXMAC__
    wxButton *item12 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item12, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    item9->Add( 5, 5, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item11 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item10 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->SetDefault();
    item9->Add( item10, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );
#else
    wxButton *item10 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->SetDefault();
    item9->Add( item10, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item11 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item12 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item12, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );
#endif

    item1->Add( item9, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( item0 );
    item0->Fit( parent );
    item0->SetSizeHints( parent );
}

void pmNewDocumentDialog::OnOK(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(pmID_NEWDOC_TYPE);
    wxASSERT( (listBox != NULL) );

    m_selDoc = m_docTypes[listBox->GetSelection()];

    TransferDataFromWindow();
    EndModal(wxID_OK);
}

void pmNewDocumentDialog::OnHelp(wxCommandEvent& event)
{
    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);
    pmGetProjectManager().OnHelp(_("New ") + docName, this);
}

// Create an instance of the selected document type
pmDocument* pmNewDocumentDialog::CreateDocument(pmMultiDocumentContainerWindow* multiDocContainer)
{
    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);
    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(pmID_NEWDOC_TITLE);
    wxListBox* listBox = (wxListBox*) FindWindow(pmID_NEWDOC_TYPE);
    wxASSERT( (titleCtrl != NULL) );
    wxASSERT( (listBox != NULL) );

    wxString str(listBox->GetStringSelection());

    pmDocument* parentDoc = FindParentDocument();

    if (!parentDoc)
    {
        // TODO: make title of message box generic.
        wxMessageBox(wxString::Format(_("Please select a parent %s first."), (const wxChar*) docName), wxString::Format(_("New %s"), (const wxChar*) docName));
        return (pmDocument*) NULL;
    }

    wxString title = titleCtrl->GetValue();
    if (title.IsEmpty())
        title = _("Untitled");

    if (m_selDoc)
        return pmGetProjectManager().CreateNewDocument(title, m_selDoc->GetDocInfo(), parentDoc,
            multiDocContainer, str);
    else
        return (pmDocument*) NULL;

}

void pmNewDocumentDialog::OnCreateAsChild(wxCommandEvent& event)
{
    WriteDescription();
}

void pmNewDocumentDialog::WriteDescription()
{
    wxStaticText* msg = (wxStaticText*) FindWindow(pmID_NEWDOC_INFO);
    wxASSERT( (msg != NULL) );

    wxString msgStr;

    pmDocument* parentDoc = FindParentDocument();
    if (!parentDoc)
    {
        msgStr = _("Could not find a suitable parent.");
    }
    else
    {
        wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT);
        docName[0] = wxToupper(docName[0]);

        wxString name = parentDoc->GetEffectiveName();
        msgStr.Printf(_("%s will be created as a child of %s"), (const wxChar*) docName, (const wxChar*) name);
    }
    msg->SetLabel(msgStr);
}

// Find the document that will be the parent of this note
pmDocument* pmNewDocumentDialog::FindParentDocument()
{
    wxCheckBox* childCtrl = (wxCheckBox*) FindWindow(pmID_NEWDOC_CREATE_AS_CHILD);
    wxASSERT( (childCtrl != NULL) );

    bool createAsChild = childCtrl->GetValue();

    pmDocument* parentDoc = (pmDocument*) NULL;
    pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
    if (selDoc)
    {
        // Don't create as a child of a project root (doesn't make sense)
        if (createAsChild || selDoc->IsKindOf(CLASSINFO(pmProjectRootNode)))
            parentDoc = selDoc;
        else
            parentDoc = selDoc->GetParent();
    }
    if (!parentDoc && pmGetProjectManager().GetSelectedProject())
        parentDoc = pmGetProjectManager().GetSelectedProject()->GetProjectRootNode();
    return parentDoc;
}
