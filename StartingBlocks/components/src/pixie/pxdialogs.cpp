/////////////////////////////////////////////////////////////////////////////
// Name:        pxdialogs.cpp
// Purpose:     Implements UI dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdialogs.cpp,v 1.6 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/wxhtml.h>
#include <wx/tooltip.h>

#include "pixie/pxproject.h"
#include "pixie/pxtextnote.h"
#include "pixie/pxfolder.h"
#include "pixie/pxwelcome.h"
#include "pixie/pxroot.h"
#include "pixie/pxutils.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxdialogs.h"
#include "pixie/pxsymbols.h"
#include "pixie/pxprojecttemplate.h"

#include "uiutils/uiutils.h"
#include "uiutils/buttonsizer.h"

/* New document dialog
 */

IMPLEMENT_CLASS(pxNewDocumentDialog, wxDialog)

BEGIN_EVENT_TABLE(pxNewDocumentDialog, wxDialog)
    EVT_BUTTON(wxID_OK, pxNewDocumentDialog::OnOK)
    EVT_BUTTON(wxID_HELP, pxNewDocumentDialog::OnHelp)
    EVT_CHECKBOX(pxID_NEWDOC_CREATE_AS_CHILD, pxNewDocumentDialog::OnCreateAsChild)
    EVT_LISTBOX(pxID_NEWDOC_TYPE, pxNewDocumentDialog::OnSelectItem)
END_EVENT_TABLE()

pxNewDocumentDialog::pxNewDocumentDialog(wxWindow* parent, pxProject* project)
{
    wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT, true);
    Create(parent, -1, _("New ") + docName, wxDefaultPosition, HiDPI::Scale(wxSize(400, 300), parent)
        , wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER
        );

    m_selDoc = (pxDocumentTemplate*) NULL;

    CreateControls();

    // Accelerators
    wxAcceleratorEntry entries[1];
    entries[0].Set(wxACCEL_CMD, WXK_RETURN, wxID_OK);
    wxAcceleratorTable accel(1, entries);
    SetAcceleratorTable(accel);

    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(pxID_NEWDOC_TITLE);
    wxASSERT( (titleCtrl != NULL) );

    wxListBox* listBox = (wxListBox*) FindWindow(pxID_NEWDOC_TYPE);
    wxASSERT( (listBox != NULL) );

    wxButton* okButton = (wxButton*) FindWindow(wxID_OK);
    wxASSERT( (okButton != NULL) );

    // Fill controls with data
    wxObjectList::compatibility_iterator node = project->GetTemplate()->GetDocumentTemplates().GetFirst();
    m_noTypes = 0;
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();

        int len = t->GetDisplayNameCount();
        int i;
        for (i = 0; i < len; i++)
        {
            wxString displayName = t->GetDisplayName(i);
            if (t->IsVisible())
            {
                m_docTypes[m_noTypes] = t;
                m_noTypes ++;
                
                listBox->Append(wxGetTranslation(displayName));
            }
        }

        node = node->GetNext();
    }

    // TODO: some way of setting the preferred selection
    listBox->SetSelection(0);

    wxCheckBox* childCtrl = (wxCheckBox*) FindWindow(pxID_NEWDOC_CREATE_AS_CHILD);
    wxASSERT( (childCtrl != NULL) );

    pxDocument* selDoc = pxGetProjectManager().GetSelectedDocument();
    if (selDoc)
    {
        // If a folder is selected, the default should be to create as a child of it.
        if (selDoc->IsKindOf(CLASSINFO(pxProjectRootNode)) ||
            selDoc->IsFolder())
            childCtrl->SetValue(TRUE);
        else
            childCtrl->SetValue(FALSE);
    }

    WriteDescription();

    okButton->SetDefault();
    titleCtrl->SetFocus();

    Centre();
}

// Transfer data
bool pxNewDocumentDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();

    // An attempt to get the control focused on Mac

    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(pxID_NEWDOC_TITLE);
    titleCtrl->SetFocus();
    return true;
}

void pxNewDocumentDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

    wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);

    wxWindow* parent = this;

    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
    topSizer->Add( item0, 1, wxEXPAND|wxALL, HiDPI::Scale(5, this) );

    // wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, _("New ") + docName );
    //wxStaticBoxSizer *item1 = new wxStaticBoxSizer( item2, wxVERTICAL );
    //item0->Add( item2, 0, wxLEFT|wxRIGHT|wxTOP, 5 );

    wxStaticText *item3 = new wxStaticText( parent, wxID_STATIC, _("&Type of ") + docName + wxT(":"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item3, 0, wxLEFT|wxRIGHT|wxTOP, HiDPI::Scale(5, this) );

    wxString *strs4 = (wxString*) NULL;
    wxListBox *item4 = new wxListBox( parent, pxID_NEWDOC_TYPE, wxDefaultPosition, HiDPI::Scale(wxSize(290,100), this), 0, strs4, wxLB_SINGLE );
    item0->Add( item4, 1, wxGROW|wxALL, HiDPI::Scale(5, this) );

    wxStaticText *item5 = new wxStaticText( parent, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item5, 0, wxLEFT|wxRIGHT|wxTOP, HiDPI::Scale(5, this) );

    wxTextCtrl *item6 = new wxTextCtrl( parent, pxID_NEWDOC_TITLE, wxEmptyString, wxDefaultPosition, HiDPI::Scale(wxSize(80,-1), this), 0 );
    item0->Add( item6, 0, wxGROW|wxALL, HiDPI::Scale(5, this) );

    wxStaticText *item7 = new wxStaticText( parent, pxID_NEWDOC_INFO, wxT("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item7, 0, wxGROW|wxALL, HiDPI::Scale(5, this) );

    wxCheckBox *item8 = new wxCheckBox( parent, pxID_NEWDOC_CREATE_AS_CHILD, _("Create as child of &selected ") + docName, wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item8, 0, wxALL, HiDPI::Scale(5, this) );

#if 1

    wxSizer *buttonSizer = wxStdDialogButtonSizerEx::CreateButtons(this, wxOK|wxCANCEL|wxHELP);
    item0->Add( buttonSizer, 0, wxGROW, 0 );

#else

    wxBoxSizer *item9 = new wxBoxSizer( wxHORIZONTAL );
#ifdef __WXMAC__
    wxButton *item12 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item12, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this) );

    item9->Add( HiDPI::Scale(5, this), HiDPI::Scale(5, this), 1, wxALIGN_CENTRE|wxALL, HiDPI::Scale(5, this) );

    wxButton *item11 = new wxButton( parent, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this) );

    wxButton *item10 = new wxButton( parent, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->SetDefault();
    item9->Add( item10, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxRIGHT|wxBOTTOM, HiDPI::Scale(5, this) );
#else
    wxButton *item10 = new wxButton( parent, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item10->SetDefault();
    item9->Add( item10, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this) );

    wxButton *item11 = new wxButton( parent, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this) );

    wxButton *item12 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item12, 0, wxALIGN_CENTRE|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this) );
#endif

    item0->Add( item9, 0, wxALIGN_CENTER, HiDPI::Scale(5, this) );
#endif

    parent->SetAutoLayout( TRUE );
    parent->SetSizer(topSizer);
    topSizer->Fit( parent );
    topSizer->SetSizeHints( parent );
}

void pxNewDocumentDialog::OnOK(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(pxID_NEWDOC_TYPE);
    wxASSERT( (listBox != NULL) );

    m_selDoc = m_docTypes[listBox->GetSelection()];

    TransferDataFromWindow();
    EndModal(wxID_OK);
}

void pxNewDocumentDialog::OnHelp(wxCommandEvent& event)
{
    wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);
    pxGetProjectManager().OnHelp(_("New ") + docName, this);
}

// Create an instance of the selected document type
pxDocument* pxNewDocumentDialog::CreateDocument(pxMultiDocumentContainerWindow* multiDocContainer, int flags)
{
    wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);
    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(pxID_NEWDOC_TITLE);
    wxListBox* listBox = (wxListBox*) FindWindow(pxID_NEWDOC_TYPE);
    wxASSERT( (titleCtrl != NULL) );
    wxASSERT( (listBox != NULL) );

    wxString str(listBox->GetStringSelection());

	wxString customParentDocName;
    pxDocument* parentDoc = FindParentDocument(true, customParentDocName);

    if (!parentDoc)
    {
        // TODO: make title of message box generic.
        wxMessageBox(wxString::Format(_("Please select a parent %s first."), docName.c_str()), wxString::Format(_("New %s"), docName.c_str()));
        return (pxDocument*) NULL;
    }

    wxString title = titleCtrl->GetValue();
    if (title.IsEmpty())
        title = _("Untitled");

    if (m_selDoc)
    {
        pxDocumentTemplate* templ = pxGetProjectManager().FindTemplateByInfo(m_selDoc->GetDocInfo(), parentDoc->GetProject());
        if (templ)
        {
            pxDocument* selDoc = pxGetProjectManager().GetContextOrSelectedDocument(parentDoc->GetProject());

            pxDocument* insertBefore = NULL;

            if (selDoc)
            {
                if (selDoc->GetClassInfo() == CLASSINFO(pxProjectRootNode))
                {
                }
                else if (selDoc->IsFolder())
                {
                }
                else
                {
                    // Create as a sibling of the selected document
                    insertBefore = selDoc->FindNextSibling();
                }
            }

            return templ->CreateNewDocument(& pxGetProjectManager(), title, parentDoc, insertBefore, multiDocContainer, str, flags);
        }
        else
        {
            return pxGetProjectManager().CreateNewDocument(title, m_selDoc->GetDocInfo(), parentDoc,
                multiDocContainer, str, flags);
        }
    }
    else
        return (pxDocument*) NULL;
}

void pxNewDocumentDialog::OnCreateAsChild(wxCommandEvent& event)
{
    WriteDescription();
}

void pxNewDocumentDialog::OnSelectItem(wxCommandEvent& WXUNUSED(event))
{
    WriteDescription();
}

void pxNewDocumentDialog::WriteDescription()
{
    wxStaticText* msg = (wxStaticText*) FindWindow(pxID_NEWDOC_INFO);
    wxASSERT( (msg != NULL) );

    wxString msgStr;

	wxString customDocName;
    pxDocument* parentDoc = FindParentDocument(false, customDocName);
    if (!parentDoc && customDocName.IsEmpty())
    {
        msgStr = _("Could not find a suitable parent.");
    }
    else
    {
        wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT);
        docName[0] = wxToupper(docName[0]);

        wxString name;
		if (parentDoc)
			name = parentDoc->GetEffectiveName();
		else
			name = customDocName;
        
		msgStr.Printf(_("%s will be created as a child of %s"), docName.c_str(), name.c_str());
    }
    msg->SetLabel(msgStr);
}

// Find the document that will be the parent of this note
pxDocument* pxNewDocumentDialog::FindParentDocument(bool forceParentCreation, wxString& docName)
{
    wxCheckBox* childCtrl = (wxCheckBox*) FindWindow(pxID_NEWDOC_CREATE_AS_CHILD);
    wxASSERT( (childCtrl != NULL) );
    wxListBox* listBox = (wxListBox*) FindWindow(pxID_NEWDOC_TYPE);
    wxASSERT( (listBox != NULL) );

	if (listBox->GetSelection() == wxNOT_FOUND)
		return NULL;

    bool createAsChild = childCtrl->GetValue();

	wxClassInfo* info = m_docTypes[listBox->GetSelection()]->GetDocInfo();
	pxDocument* parentDoc = pxGetProjectManager().GetNewDocumentParent(info, createAsChild, forceParentCreation, docName);
    return parentDoc;
}
