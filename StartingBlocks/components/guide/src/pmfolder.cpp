/////////////////////////////////////////////////////////////////////////////
// Name:        pmfolder.cpp
// Purpose:     Folder document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmfolder.cpp,v 1.2 2006/06/25 23:38:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/txtstrm.h"
#include "guide/pmsymbols.h"
#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmfolder.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

/*
 * pmFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmFolderDocument, pmDocument)

pmFolderDocument::pmFolderDocument(const wxString& name):
	pmDocument(name)
{
    SetIconName(_T("folder"));
    SetTypeName(_T("folder-document"));
}

pmFolderDocument::~pmFolderDocument()
{
}

/// Clone the document.
pmDocument* pmFolderDocument::Clone()
{
    pmFolderDocument* newDoc = new pmFolderDocument(GetName());
    newDoc->pmDocument::CopyObject(*this);
    return newDoc;
}

// Init the document
bool pmFolderDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(TRUE);
    SetModified(TRUE);
    SetLoaded(TRUE);

    return TRUE;
}

/// Generates the heading using the note name
bool pmFolderDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
//    stream << _T("<TABLE BORDER=0 WIDTH=\"100%\"><TR><TD BGCOLOR=\"#C0C0C0\"><B>");
//    stream << GetName() << _T("</B></TD></TR></TABLE><P>\n");
    stream << wxT("<H2>");
    pmOutputTextAsHTML(stream, GetName());
    stream << wxT("</H2>\n");

    return true;
}

bool pmFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);

    return TRUE;
}

#if 0
/*
 * pmFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pmFolderView, pmTextNoteView)

BEGIN_EVENT_TABLE(pmFolderView, pmView)
END_EVENT_TABLE()

pmFolderView::pmFolderView():
  pmTextNoteView()
{
}

pmFolderView::~pmFolderView()
{
}

#endif
