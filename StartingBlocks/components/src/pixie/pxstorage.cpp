/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage.cpp
// Purpose:     Storage base class
// Author:      Julian Smart
// Modified by:
// Created:     2010-01-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/filename.h"

#include "pixie/pxutils.h"
#include "pixie/pxproject.h"
#include "pixie/pxprojman.h"
#include "pixie/pxstorage.h"

IMPLEMENT_CLASS(pxProjectStorage, wxObject)
IMPLEMENT_CLASS(pxProjectStorageHandler, wxObject)

// Returns true if this handler knows how to handle the given project.
// Default implementation checks extension.
bool pxProjectStorageHandler::HandlesProject(const wxString& filename)
{
    wxString ext = wxFileName(filename).GetExt().Lower();
    return (m_extensions.Index(ext) != wxNOT_FOUND);
}

// Prompts for new data for the document, depending on the flags.
bool pxProjectStorage::NewDocumentPrompt(pxProjectManager* manager, pxProject* project, pxDocument* doc, wxWindow* parent, int flags, pxDocumentData* WXUNUSED(data))
{
    wxString title = doc->GetName();
    if (flags & pxNEW_DOCUMENT_PROMPT_TITLE)
    {
        wxString ans = wxGetTextFromUser(_("Please enter a title for this document."), _("New Document"),
            title, parent);
        if (ans.IsEmpty())
            return false;

        if (!ans.IsEmpty() && title != ans)
        {
            title = ans;
            doc->SetName(title);
        }
    }
    return true;    
}

