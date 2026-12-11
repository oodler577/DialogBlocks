/////////////////////////////////////////////////////////////////////////////
// Name:        pmdoctemplate.cpp
// Purpose:     Document template class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmdoctemplate.cpp,v 1.2 2007/02/05 07:38:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/tokenzr.h"
#include "wx/config.h"
#include "wx/file.h"
#include "wx/wfstream.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmdoctemplate.h"

IMPLEMENT_CLASS(pmDocumentTemplate, wxObject)

pmDocumentTemplate::pmDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible)
{
    m_docInfo = docInfo;
    m_viewInfo = viewInfo;
    m_displayNameCount = 1;
    m_displayNames[0] = displayName;
    m_typeName = typeName;
    m_defaultExtension = defaultExtension;
    m_visible = visible;
    m_useFileNameAsTitle = FALSE;
}

// Create a document for the given file extension. If the extension is
// not relevant, return NULL.
// Default implementation uses GetDefaultExtension and m_docInfo to
// return the appropriate document.

pmDocument* pmDocumentTemplate::CreateDocumentForExtension(const wxString& ext)
{
    if (m_docInfo && m_defaultExtension.CmpNoCase(ext) == 0)
    {
        return (pmDocument*) m_docInfo->CreateObject();
    }
    else
        return (pmDocument*) NULL;
}

// Creates the document from class info.
pmDocument* pmDocumentTemplate::CreateDocument()
{
    pmDocument *doc = (pmDocument*) m_docInfo->CreateObject();

    if (doc)
    {
        doc->SetTypeName(GetTypeName());
    }

    return doc;
}

bool pmDocumentTemplate::CanCreateAsChild(pmDocument* WXUNUSED(parentDoc), pmDocument* WXUNUSED(doc), const wxString& WXUNUSED(title), const wxString& WXUNUSED(displayName), wxString& WXUNUSED(errMsg))
{
    return true;
}

// Creates the document from class info, given the display name
// (there may be several configurations, differing by display name)
pmDocument* pmDocumentTemplate::CreateDocumentForName(const wxString& WXUNUSED(displayName))
{
    return CreateDocument();
}

// Creates the view from class info.
pmView* pmDocumentTemplate::CreateView()
{   
    if (m_viewInfo)
        return (pmView*) m_viewInfo->CreateObject();
    else
        return NULL;
}

// Create the menu that appears when the user right-clicks on the project tree.
// The default menu is fairly generic. This calls the document's
// CreateMenu to give flexibility in where we override it.

wxMenu* pmDocumentTemplate::CreateMenu(pmDocument* doc)
{
    return pmGetProjectManager().CreateDocumentContextMenu(doc);
}

wxString pmDocumentTemplate::GetDisplayName(int i) const
{
    wxASSERT( i < m_displayNameCount );
    if (i < m_displayNameCount)
        return m_displayNames[i];
    else
        return wxEmptyString;
}

void pmDocumentTemplate::SetDisplayName(const wxString& name, int i)
{
    if (i >= m_displayNameCount)
        m_displayNameCount = (i + 1);

    m_displayNames[i] = name;
}

/// Override to modify the document or view just after
/// creation.
void pmDocumentTemplate::OnNewDocument(pmDocument* parent, pmDocument* doc)
{
    pmView* view = doc->GetView();
    if (view && view->GetWindow())
    {
        view->GetWindow()->SetFocus();
    }
}
