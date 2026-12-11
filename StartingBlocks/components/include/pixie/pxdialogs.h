/////////////////////////////////////////////////////////////////////////////
// Name:        pxdialogs.h
// Purpose:     Miscellaneous UI management dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdialogs.h,v 1.1 2005/12/01 06:50:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMDIALOGS_H_
#define _PM_PMDIALOGS_H_

#include "pixie/pxprojman.h"

class pxDocumentTemplate;

/*!
 * New document dialog, displaying a list of document types.
 * It doesn't have to be used by an application, but it can be
 * convenient.
 */

class pxNewDocumentDialog: public wxDialog
{
DECLARE_CLASS(pxNewDocumentDialog)
public:
    /// Constructor.
    pxNewDocumentDialog(wxWindow* parent, pxProject* project);

    /// Creates the controls (called by the constructor).
    void CreateControls();

    /// Handles the OK button event.
    void OnOK(wxCommandEvent& event);

    /// Handles the Help button event.
    void OnHelp(wxCommandEvent& event);

    /// Handles the create as child checkbox event.
    void OnCreateAsChild(wxCommandEvent& event);

	/// Handle item selection
	void OnSelectItem(wxCommandEvent& event);

    /// Creates an instance of the selected document type.
    pxDocument* CreateDocument(pxMultiDocumentContainerWindow* multiDocContainer, int flags = pxNEW_DOCUMENT_NORMAL);

    /// Finds the document that will be the parent of the new document.
    pxDocument* FindParentDocument(bool forceParentCreation, wxString& docName);

    /// Writes a description of the selected document.
    void WriteDescription();

    /// Transfer data
    virtual bool TransferDataToWindow();

protected:

    pxDocumentTemplate*     m_docTypes[50];
    int                     m_noTypes;
    pxDocumentTemplate*     m_selDoc;

DECLARE_EVENT_TABLE()
};

#endif
    // _PM_PMDIALOGS_H_
