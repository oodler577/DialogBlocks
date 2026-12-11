/////////////////////////////////////////////////////////////////////////////
// Name:        pmdialogs.h
// Purpose:     Miscellaneous UI management dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmdialogs.h,v 1.1 2005/12/01 06:50:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMDIALOGS_H_
#define _PM_PMDIALOGS_H_

#include "guide/pmprojman.h"

class pmDocumentTemplate;

/*!
 * New document dialog, displaying a list of document types.
 * It doesn't have to be used by an application, but it can be
 * convenient.
 */

class pmNewDocumentDialog: public wxDialog
{
DECLARE_CLASS(pmNewDocumentDialog)
public:
    /// Constructor.
    pmNewDocumentDialog(wxWindow* parent);

    /// Creates the controls (called by the constructor).
    void CreateControls();

    /// Handles the OK button event.
    void OnOK(wxCommandEvent& event);

    /// Handles the Help button event.
    void OnHelp(wxCommandEvent& event);

    /// Handles the create as child checkbox event.
    void OnCreateAsChild(wxCommandEvent& event);

    /// Creates an instance of the selected document type.
    pmDocument* CreateDocument(pmMultiDocumentContainerWindow* multiDocContainer);

    /// Finds the document that will be the parent of the new document.
    pmDocument* FindParentDocument();

    /// Writes a description of the selected document.
    void WriteDescription();

protected:

    pmDocumentTemplate*     m_docTypes[50];
    int                     m_noTypes;
    pmDocumentTemplate*     m_selDoc;

DECLARE_EVENT_TABLE()
};

#endif
    // _PM_PMDIALOGS_H_
