/////////////////////////////////////////////////////////////////////////////
// Name:        richtextproject.cpp
// Purpose:     Rich-text gunctionality common to Pixie-based projects.
// Author:      Julian Smart
// Modified by:
// Created:     2012-02-01
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/richtext/richtextbuffer.h"

#include "pixie/pxprojman.h"
#include "richtextutils/richtextproject.h"
#include "richtextutils/richtextdocument.h"

IMPLEMENT_CLASS(pxRichTextProject, pxProject)

pxRichTextProject::pxRichTextProject()
{
}

pxRichTextProject::~pxRichTextProject()
{
}

void pxRichTextProject::Init()
{
}

// Gets a list of rich text documents in the given project (or all, if project is NULL).
bool pxRichTextProject::GetRichTextDocuments(wxList& list, pxProject* project)
{
    return GetDocuments(list, project, CLASSINFO(pxRichTextDocument));
}

// Gets a list of documents of the given kind in the given project (or all, if project is NULL).
bool pxRichTextProject::GetDocuments(wxList& list, pxProject* project, wxClassInfo* info)
{
    wxList::compatibility_iterator projectNode = pxGetProjectManager().GetProjects().GetFirst();
    while (projectNode)
    {
        pxProject* p = (pxProject*) projectNode->GetData();
        if (!project || (p == project))
        {
            pxDocument* root = p->GetProjectRootNode();
            pxDocument* doc = root;
            
            while (doc)
            {
                if (!info || doc->IsKindOf(info))
                {
                    list.Append(doc);
                }

                doc = pxGetProjectManager().FindNextDocument(doc, root);
            }            
        }

        projectNode = projectNode->GetNext();
    }

    return true;
}

// Notify the rest of the app about style sheet changes. Call when the dialog
// has been hidden.
bool pxRichTextProject::NotifyStyleSheetChanges(const wxArrayString& sheetNames, bool force)
{
    MergeShortcuts();

    // go through all known text and section scraps
    
    wxList scraps;
    GetRichTextDocuments(scraps, this);

    // If there are no sheets, then we assume that the stylesheet that each scrap
    // uses may have been switched
    if (sheetNames.GetCount() == 0)
    {
        size_t i;
        for (i = 0; i < scraps.GetCount(); i++)
        {
            pxRichTextDocument* scrap = wxDynamicCast(scraps[i], pxRichTextDocument);
            if (scrap && scrap->GetCacheBufferValid())
                scrap->InvalidateCacheBuffer();

            if (force || (scrap->GetSourceStyleSheet() && (scrap->GetCurrentStyleSheetName() != scrap->GetSourceStyleSheet()->GetName())))
            {
                pxRichTextDocumentView* view = wxDynamicCast(scrap->GetView(), pxRichTextDocumentView);
                if (view)
                {
                    view->DoSourceStyleSheetChanged(scrap->GetSourceStyleSheet());
                }
            }
        }
    }
    else
    {
        wxList stylesheets;
        GetAllStyleSheets(stylesheets);

        size_t i;
        for (i = 0; i < stylesheets.GetCount(); i++)
        {
            wxRichTextStyleSheet* sheet = (wxRichTextStyleSheet*) stylesheets.Item(i)->GetData();
            wxString styleSheetName = sheet->GetName();
            if (sheetNames.Index(styleSheetName) != wxNOT_FOUND)
            {
                size_t j;
                for (j = 0; j < scraps.GetCount(); j++)
                {
                    pxRichTextDocument* scrap = wxDynamicCast(scraps[j], pxRichTextDocument);
                    if (scrap && scrap->GetCacheBufferValid())
                        scrap->InvalidateCacheBuffer();

                    if ((scrap->GetSourceStyleSheet() == sheet) && (force || (scrap->GetCurrentStyleSheetName() != styleSheetName)))
                    {
                        pxRichTextDocumentView* view = wxDynamicCast(scrap->GetView(), pxRichTextDocumentView);
                        if (view)
                        {
                            view->DoSourceStyleSheetChanged(sheet);                       
                        }
                    }
                }
            }
        }
    }

    return true;
}
