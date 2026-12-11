/////////////////////////////////////////////////////////////////////////////
// Name:        pmroot.h
// Purpose:     UI framework root classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmroot.h,v 1.2 2007/01/24 02:00:20 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMROOT_H_
#define _PM_PMROOT_H_

#include "guide/pmprojman.h"
#include "guide/pmhtmlfolder.h"

/*!
 * The root node with a welcome screen.
 */

#if 1
class pmRootDocument: public pmHTMLFolderDocument
#else
class pmRootDocument: public pmNodeDocument
#endif
{
DECLARE_DYNAMIC_CLASS(pmRootDocument)

public:
    pmRootDocument();
    ~pmRootDocument();

    virtual pmDocument* Clone()
    {
        pmRootDocument* doc = new pmRootDocument();
        doc->CopyObject(*this);
        return doc;
    }

    // A root node shouldn't use filename (if it already has one) as title.
    virtual bool UseFileNameAsTitle() { return FALSE; }

    pmView* CreateViewObject() const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);
};

/*!
 * A project root node.
 */

class pmProjectRootNode: public pmRootDocument
{
DECLARE_DYNAMIC_CLASS(pmProjectRootNode)

public:
    pmProjectRootNode();
    ~pmProjectRootNode();

    virtual pmDocument* Clone()
    {
        pmProjectRootNode* doc = new pmProjectRootNode();
        doc->CopyObject(*this);
        return doc;
    }

    pmView* CreateViewObject() const;

    bool GenerateHTMLBody(wxTextOutputStream& stream, bool localFile = FALSE);

    // Return the name of a suitable small GIF icon representing this document
    // in HTML output
    virtual wxString GetSmallHTMLIconName() const { return GetHTMLIconName(pmART_PROJECT_ICON_ID); }

};

/*!
 * A data document (never shown).
 */

class pmDataDocument: public pmDocument
{
DECLARE_DYNAMIC_CLASS(pmDataDocument)

public:
    pmDataDocument(const wxString& name = wxEmptyString);
    ~pmDataDocument();

    virtual pmDocument* Clone()
    {
        pmDataDocument* doc = new pmDataDocument();
        doc->CopyObject(*this);
        return doc;
    }

    pmView* CreateViewObject() const { return NULL; }
    bool GenerateHTMLBody(wxTextOutputStream& WXUNUSED(stream), bool WXUNUSED(localFile) = FALSE) { return FALSE; }
};


/*!
 * The view for a root node.
 */

#if 1
class pmRootView: public pmHTMLFolderView
{
DECLARE_DYNAMIC_CLASS(pmRootView)
public:
   pmRootView();
   ~pmRootView();
};

#else

class pmRootView: public pmView
{
DECLARE_DYNAMIC_CLASS(pmRootView)
public:
   pmRootView();
   ~pmRootView();

// Operations

    // Activate the view
    virtual bool Activate();

    // Deactivate the view
    virtual bool Deactivate(bool hideWindows) ;

    // Create the necessary windows for this view
    virtual bool CreateWindows(pmContainerWindow* container);

    // Destroy the windows for this view
    virtual bool DestroyWindows(pmContainerWindow* container);

    virtual bool SetFocus() { return TRUE; };

protected:
};
#endif

#endif
    // _PM_PMROOT_H_

