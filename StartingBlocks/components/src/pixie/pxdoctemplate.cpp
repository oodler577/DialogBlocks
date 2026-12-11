/////////////////////////////////////////////////////////////////////////////
// Name:        pxdoctemplate.cpp
// Purpose:     Document template class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdoctemplate.cpp,v 1.2 2007/02/05 07:38:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/tokenzr.h>
#include <wx/config.h>
#include <wx/file.h>
#include <wx/wfstream.h>

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxdoctemplate.h"

IMPLEMENT_CLASS(pxDocumentTemplate, wxObject)

pxDocumentTemplate::pxDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible)
{
    m_docInfo = docInfo;
    m_viewInfo = viewInfo;
    m_displayNameCount = 1;
    m_displayNames[0] = displayName;
    m_typeName = typeName;
    m_defaultExtension = defaultExtension;
    m_visible = visible;
    m_useFileNameAsTitle = false;
    m_promptToSave = false;
    m_transient = false;
    m_hasUniqueTab = true;
    m_undockedRect.SetPosition(wxDefaultPosition);
    m_undockedRect.SetSize(wxDefaultSize);
    m_undockedWindowStatus = pxSHOW_STATUS_UNKNOWN;
}

// Create a document for the given file extension. If the extension is
// not relevant, return NULL.
// Default implementation uses GetDefaultExtension and m_docInfo to
// return the appropriate document.

pxDocument* pxDocumentTemplate::CreateDocumentForExtension(const wxString& ext)
{
    if (m_docInfo && m_defaultExtension.CmpNoCase(ext) == 0)
    {
        pxDocument* doc = (pxDocument*) m_docInfo->CreateObject();
        if (doc)
            doc->SetTemplate(this);
        return doc;
    }
    else
        return (pxDocument*) NULL;
}

// Creates the document from class info.
pxDocument* pxDocumentTemplate::CreateDocument()
{
    pxDocument *doc = (pxDocument*) m_docInfo->CreateObject();

    if (doc)
    {
        doc->SetTemplate(this);
        doc->SetTypeName(GetTypeName());
    }

    return doc;
}

bool pxDocumentTemplate::CanCreateAsChild(pxDocument* WXUNUSED(parentDoc), pxDocument* WXUNUSED(doc), const wxString& WXUNUSED(title), const wxString& WXUNUSED(displayName), wxString& WXUNUSED(errMsg))
{
    return true;
}

// Creates the document from class info, given the display name
// (there may be several configurations, differing by display name)
pxDocument* pxDocumentTemplate::CreateDocumentForName(const wxString& WXUNUSED(displayName))
{
    return CreateDocument();
}

// Creates the view from class info.
pxView* pxDocumentTemplate::CreateView()
{   
    if (m_viewInfo)
        return (pxView*) m_viewInfo->CreateObject();
    else
        return NULL;
}

// Create the menu that appears when the user right-clicks on the project tree.
// The default menu is fairly generic. This calls the document's
// CreateMenu to give flexibility in where we override it.

wxMenu* pxDocumentTemplate::CreateMenu(pxDocument* doc)
{
    return pxGetProjectManager().CreateDocumentContextMenu(doc);
}

wxString pxDocumentTemplate::GetDisplayName(int i) const
{
    wxASSERT( i < m_displayNameCount );
    if (i < m_displayNameCount)
        return m_displayNames[i];
    else
        return wxEmptyString;
}

void pxDocumentTemplate::SetDisplayName(const wxString& name, int i)
{
    if (i >= m_displayNameCount)
        m_displayNameCount = (i + 1);

    m_displayNames[i] = name;
}

/// Override to modify the document or view just after
/// creation.
void pxDocumentTemplate::OnNewDocument(pxDocument* parent, pxDocument* doc)
{
    pxView* view = doc->GetView();
    if (view)
    {
        view->SetFocus();
    }
}

// Return one of pxALWAYS_PROMPT_TO_SAVE, pxNEVER_PROMPT_TO_SAVE, pxDEFAULT_PROMPT_TO_SAVE.
// By default, tests ShouldSave and if true, returns pxDEFAULT_PROMPT_TO_SAVE.
int pxDocumentTemplate::GetPromptToSaveCapability(pxDocument* doc) const
{
    if (doc->ShouldSave())
        return pxDEFAULT_PROMPT_TO_SAVE;
    else
        return pxNEVER_PROMPT_TO_SAVE;
}

// Give the template the opportunity to initialise data before creating the document
pxDocument* pxDocumentTemplate::CreateNewDocument(pxProjectManager* projectManager, const wxString& title,
    pxDocument* parentDoc, pxDocument* insertBefore, pxMultiDocumentContainerWindow* multiDocContainer, const wxString& displayName,
    int flags)
{
    pxDocumentData* data = NULL;
    return projectManager->CreateNewDocument(title, this, parentDoc, insertBefore, multiDocContainer, displayName, flags, data);
}
