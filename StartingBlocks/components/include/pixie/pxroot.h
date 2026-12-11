/////////////////////////////////////////////////////////////////////////////
// Name:        pxroot.h
// Purpose:     UI framework root classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxroot.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMROOT_H_
#define _PM_PMROOT_H_

#include "pixie/pxprojman.h"
#include "pixie/pxthumbnailfolder.h"

/*!
 * The root node with a welcome screen.
 */

class pxRootDocument: public pxThumbnailFolderDocument
{
DECLARE_DYNAMIC_CLASS(pxRootDocument)

public:
    pxRootDocument();
    ~pxRootDocument();

    virtual pxDocument* Clone(pxProject* project)
    {
        pxRootDocument* doc = new pxRootDocument();
        doc->SetProject(project);
        doc->CopyObject(*this);
        doc->SetId(project->AllocateNewId());
        return doc;
    }

    // A root node shouldn't use filename (if it already has one) as title.
    virtual bool UseFileNameAsTitle() { return FALSE; }

    pxView* CreateViewObject() const;

    /// Should this document be saved and loaded?
    virtual bool ShouldSave() const { return false; }

    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);
};

/*!
 * A project root node.
 */

class pxProjectRootNode: public pxRootDocument
{
DECLARE_DYNAMIC_CLASS(pxProjectRootNode)

public:
    pxProjectRootNode();
    ~pxProjectRootNode();

    virtual wxString GetName() const;

    virtual pxDocument* Clone()
    {
        pxProjectRootNode* doc = new pxProjectRootNode();
        doc->CopyObject(*this);
        return doc;
    }

    pxView* CreateViewObject() const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile = FALSE);

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pxART_PROJECT_ICON_ID); }

};

/*!
 * A data document (never shown).
 */

class pxDataDocument: public pxDocument
{
DECLARE_DYNAMIC_CLASS(pxDataDocument)

public:
    pxDataDocument(const wxString& name = wxEmptyString);
    ~pxDataDocument();

    virtual pxDocument* Clone()
    {
        pxDataDocument* doc = new pxDataDocument();
        doc->CopyObject(*this);
        return doc;
    }

    pxView* CreateViewObject() const { return NULL; }
    bool GenerateHTMLBody(wxTextOutputStream& WXUNUSED(stream), wxRichTextStyleSheet* WXUNUSED(styleSheet), bool WXUNUSED(localFile) = FALSE) { return FALSE; }
};


/*!
 * The view for a root node.
 */

class pxRootView: public pxThumbnailFolderView
{
DECLARE_DYNAMIC_CLASS(pxRootView)
public:
   pxRootView();
   ~pxRootView();
};

#endif
    // _PM_PMROOT_H_

