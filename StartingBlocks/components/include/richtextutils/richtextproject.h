/////////////////////////////////////////////////////////////////////////////
// Name:        richtextproject.h
// Purpose:     Rich-text gunctionality common to Pixie-based projects.
// Author:      Julian Smart
// Modified by:
// Created:     2012-02-01
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTPROJECT_H_
#define _ANTHEMION_RICHTEXTPROJECT_H_

#include "pixie/pxproject.h"

/*!
    @class pxRichTextProject
    A class with functionality common to projects that deal with rich text documents.
 */

class pxRichTextProject: public pxProject
{
    DECLARE_CLASS(pxRichTextProject)
public:
    pxRichTextProject();
    ~pxRichTextProject();

    /// Initialise
    void Init();

    /// Override to do application-specific merging of shortcut data from this project.
    virtual bool MergeShortcuts() = 0;

    /// Override to notify all the documents in this project of changes to the given
    /// style sheets.
    virtual bool NotifyStyleSheetChanges(const wxArrayString& sheetNames, bool force = true);

    /// Override to supply all the user-visible style sheet supported by this project at this moment.
    virtual bool GetAllStyleSheets(wxList& sheets) = 0;

    /// Gets a list of rich text documents in the given project (or all, if project is NULL).
    static bool GetRichTextDocuments(wxList& list, pxProject* project = NULL);

    /// Gets a list of documents of the given kind in the given project (or all, if project is NULL).
    static bool GetDocuments(wxList& list, pxProject* project, wxClassInfo* info);

};

#endif
    // _ANTHEMION_RICHTEXTPROJECT_H_

