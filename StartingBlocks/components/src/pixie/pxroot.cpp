/////////////////////////////////////////////////////////////////////////////
// Name:        pxroot.cpp
// Purpose:     UI framework top-level node
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxroot.cpp,v 1.4 2007/12/02 16:42:52 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/notebook.h"

#include "pixie/pxprojman.h"
#include "pixie/pxroot.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxwelcome.h"

/*
 * pxRootDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxRootDocument, pxThumbnailFolderDocument)

pxRootDocument::pxRootDocument():
	pxThumbnailFolderDocument(_T("Root"))
{
    wxString projectsName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_PROJECTS);
    wxASSERT(!projectsName.IsEmpty());

    projectsName[0] = wxToupper(projectsName[0]);
    
    SetName(projectsName);
    SetIconName(_T("toplevel"));
}

pxRootDocument::~pxRootDocument()
{
}

// Creates a suitable view object for this document.
pxView* pxRootDocument::CreateViewObject() const
{
    return new pxRootView;
}

bool pxRootDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    return true;
}

/*
 * pxProjectRootNode
 */

IMPLEMENT_DYNAMIC_CLASS(pxProjectRootNode, pxRootDocument)

pxProjectRootNode::pxProjectRootNode():
	pxRootDocument()
{
    SetIconName(_T("project"));
    SetTypeName(_T("root-document"));

    SetLocked(true);
}

pxProjectRootNode::~pxProjectRootNode()
{
}

wxString pxProjectRootNode::GetName() const
{
    if (GetProject())
        return GetProject()->GetProjectName();
    else
        return m_name;
}

// Creates a suitable view object for this document.
pxView* pxProjectRootNode::CreateViewObject() const
{
    return new pxRootView;
}

bool pxProjectRootNode::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    return true;
}

/*
 * pxDataDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxDataDocument, pxDocument)

pxDataDocument::pxDataDocument(const wxString& name):
	pxDocument(name)
{
    SetTypeName(_T("data-document"));
}

pxDataDocument::~pxDataDocument()
{
}


/*
 * pxRootView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxRootView, pxThumbnailFolderView)

pxRootView::pxRootView(): pxThumbnailFolderView()
{
}

pxRootView::~pxRootView()
{
}
