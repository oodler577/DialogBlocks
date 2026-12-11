/////////////////////////////////////////////////////////////////////////////
// Name:        pmprint.cpp
// Purpose:     UI framework Printing functionality
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmprint.cpp,v 1.7 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/printdlg.h"
#include "wx/html/htmlwin.h"
#include "wx/html/htmprint.h"

#include "guide/pmutils.h"
#include "guide/pmroot.h"
#include "guide/pmprint.h"

bool pmProjectManager::Print()
{
    wxBusyCursor busyCursor;

    if (!CanPrint())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();

    // Assume we always want recursion for now, and think of a decent UI
    // later.
    return PrintOrPreviewDocument(doc, TRUE, TRUE);
}

bool pmProjectManager::CanPrint() const
{
/*
    pmProject* project = GetSelectedProject();
    if (project)
        return TRUE;
    else
        return FALSE;
*/
    pmDocument* doc = GetSelectedDocument();

    if (!doc)
        return FALSE;

    // If a project or the top-level document, check
    // that it has some documents in it.
    if (doc->IsKindOf(CLASSINFO(pmProjectRootNode)))
    {
        return (doc->GetChildren().GetCount() > 0) ;
    }

    if (doc->IsKindOf(CLASSINFO(pmRootDocument)))
    {
        return FALSE;
    }

    return TRUE;
}

bool pmProjectManager::PrintPreview()
{
    DeleteTemporaryFiles();

    wxBusyCursor busyCursor;

    if (!CanPrint())
        return FALSE;

    pmDocument* doc = GetSelectedDocument();

    // Assume we always want recursion for now, and think of a decent UI
    // later.
    return PrintOrPreviewDocument(doc, FALSE, TRUE);
}

bool pmProjectManager::PageSetup()
{
    wxHtmlEasyPrinting* printing = GetHTMLPrinting();

    if (printing)
    {
        printing->PageSetup();
        return TRUE;
    }
    else
    {
        wxMessageBox(_("No print controller found, unable to continue."), _("Page Setup"), wxOK | wxICON_EXCLAMATION);
        return FALSE;
    }
}

// Print/preview
bool pmProjectManager::PrintOrPreviewDocument(pmDocument* doc, bool doPrint, bool recurse, int flags, wxArrayInt* ids)
{
    wxHtmlEasyPrinting* printing = GetHTMLPrinting();
    wxASSERT(printing != NULL);

    wxString tempFilename = wxFileName::CreateTempFileName(GetAppTitle());

    wxFFileOutputStream* fstream = new wxFFileOutputStream(tempFilename);

    if (!fstream->Ok())
    {
        delete fstream;
        return FALSE;
    }

    SetExportFlags(flags);

    {
        wxTextOutputStream stream(*fstream);
        
        AddTemporaryFile(tempFilename);
        
        if (recurse)
        {
#if wxUSE_UNICODE
            wxString encoding = wxT("utf-8");
#else
            wxString encoding = wxT("iso-8859-1");
#endif
            
            stream << _T("<HTML><HEAD>\n");
            stream << wxT("<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=") << encoding << wxT("\">\n");
            stream << wxT("<TITLE>") << doc->GetProject()->GetProjectName() << _T("</TITLE></HEAD>\n");
            stream << _T("<BODY>\n");
            stream << _T("<FONT FACE=\"Arial, Lucida Sans, Helvetica\">\n");
        }
        else
        {
            doc->GenerateHTMLHeader(stream);
        }
        
        doc->GetProject()->SetCurrentHTMLFilename(tempFilename);
        
        if (!DoPrintOrPreviewDocument(doc, stream, recurse, ids))
        {
            wxMessageBox(_("Sorry, could not print or preview this document."), _("Printing Problem"), wxOK|wxICON_EXCLAMATION);
            return FALSE;
        }
        
        doc->GenerateHTMLFooter(stream);
    }

    delete fstream;

    wxString name(doc->GetProject()->GetProjectName());

    printing->SetHeader(name + _T(" (@PAGENUM@/@PAGESCNT@)<hr>"), wxPAGE_ALL);

    bool success = true;

    if (doPrint)
    {
        if (!printing->PrintFile(tempFilename))
        {
            wxMessageBox(_("Sorry, printing failed."), _("Printing Problem"), wxOK|wxICON_EXCLAMATION);
            success = false;
        }
    }
    else
    {
        if (!printing->PreviewFile(tempFilename))
        {
            wxMessageBox(_("Sorry, preview failed."), _("Printing Problem"), wxOK|wxICON_EXCLAMATION);
            success = false;
        }
    }

    SetExportFlags(0);

    return success;
}

bool pmProjectManager::DoPrintOrPreviewDocument(pmDocument* doc, wxTextOutputStream& stream, bool recurse, wxArrayInt* ids)
{
    // Don't bother generating any HTML for the project node itself, just
    // its descendants.

    if (!doc->IsKindOf(CLASSINFO(pmProjectRootNode)))
    {
        if (!ids || ids->Index(doc->GetId()) != wxNOT_FOUND)
        {
            doc->GenerateHTMLBody(stream, TRUE);
            stream << _T("<P>");
        }
    }

    if (recurse)
    {    
        wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
        while (node)
        {
            pmDocument* childDoc = (pmDocument*) node->GetData();

            if (!DoPrintOrPreviewDocument(childDoc, stream, recurse, ids))
                return FALSE;
            node = node->GetNext();
        }
    }
    return TRUE;
}
