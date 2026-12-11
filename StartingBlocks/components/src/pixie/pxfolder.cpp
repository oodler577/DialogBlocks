/////////////////////////////////////////////////////////////////////////////
// Name:        pxfolder.cpp
// Purpose:     Folder document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxfolder.cpp,v 1.2 2006/06/25 23:38:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/txtstrm.h"
#include "pixie/pxsymbols.h"
#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxfolder.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

/*
 * pxFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxFolderDocument, pxDocument)

pxFolderDocument::pxFolderDocument(const wxString& name):
	pxDocument(name)
{
    SetIconName(_T("folder"));
    SetTypeName(_T("folder-document"));
}

pxFolderDocument::~pxFolderDocument()
{
}

/// Clone the document.
pxDocument* pxFolderDocument::Clone(pxProject* project)
{
    pxFolderDocument* newDoc = new pxFolderDocument(GetName());
    newDoc->pxDocument::CopyObject(*this);
    newDoc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        newDoc->SetId(GetId());
    else
        newDoc->SetId(project->AllocateNewId());
    return newDoc;
}

/// Generates the heading using the note name
bool pxFolderDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
//    stream << _T("<TABLE BORDER=0 WIDTH=\"100%\"><TR><TD BGCOLOR=\"#C0C0C0\"><B>");
//    stream << GetName() << _T("</B></TD></TR></TABLE><P>\n");
    stream << wxT("<H2>");
    pxOutputTextAsHTML(stream, GetName());
    stream << wxT("</H2>\n");

    return true;
}

bool pxFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    GenerateHTMLHeading(stream);

    return true;
}

