/////////////////////////////////////////////////////////////////////////////
// Name:        pxprojecttemplate.cpp
// Purpose:     Project template class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-21
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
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

#include "pixie/pxproject.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxprojecttemplate.h"

IMPLEMENT_CLASS(pxProjectTemplate, wxObject)

pxProjectTemplate::pxProjectTemplate(wxClassInfo* projectInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible,
        pxDocumentTemplate* defaultDocumentTemplate)
{
    Init();

    m_projectInfo = projectInfo;
    m_displayNameCount = 1;
    m_displayNames[0] = displayName;
    m_typeName = typeName;
    m_defaultExtension = defaultExtension;
    m_extensions.Add(m_defaultExtension);
    m_visible = visible;
    m_defaultDocumentTemplate = defaultDocumentTemplate;
}

// Destructor.
pxProjectTemplate::~pxProjectTemplate()
{
    ClearTemplates();
}

void pxProjectTemplate::Init()
{
    m_projectInfo = NULL;
    m_displayNameCount = 1;
    m_visible = false;
    m_defaultDocumentTemplate = NULL;
}

// Create a project for the given file extension. If the extension is
// not relevant, return NULL.
// Default implementation uses GetDefaultExtension and m_projectInfo to
// return the appropriate project.

pxProject* pxProjectTemplate::CreateProjectForExtension(const wxString& ext)
{
    if (m_projectInfo && m_extensions.Index(ext.Lower()) != wxNOT_FOUND)
    {
        return (pxProject*) m_projectInfo->CreateObject();
    }
    else
        return (pxProject*) NULL;
}

// Creates the project from class info.
pxProject* pxProjectTemplate::CreateProject()
{
    pxProject *project = (pxProject*) m_projectInfo->CreateObject();

#if 0
    if (doc)
    {
        doc->SetTypeName(GetTypeName());
    }
#endif
    return project;
}

// Creates the project from class info, given the display name
// (there may be several configurations, differing by display name)
pxProject* pxProjectTemplate::CreateProjectForName(const wxString& WXUNUSED(displayName))
{
    return CreateProject();
}

wxString pxProjectTemplate::GetDisplayName(int i) const
{
    wxASSERT( i < m_displayNameCount );
    if (i < m_displayNameCount)
        return m_displayNames[i];
    else
        return wxEmptyString;
}

void pxProjectTemplate::SetDisplayName(const wxString& name, int i)
{
    if (i >= m_displayNameCount)
        m_displayNameCount = (i + 1);

    m_displayNames[i] = name;
}

// Gets a filter for passing to file dialogs
wxString pxProjectTemplate::GetFilter() const
{
    wxString projectName = GetDisplayName();
    wxString projectNameUpper = projectName;
    projectNameUpper[0] = wxToupper(projectName[0]);
        
    wxString wildcard = projectName + wxT(" ") + _("files") + wxT(" (");
    size_t i;
    for (i = 0; i < m_extensions.GetCount(); i++)
    {
        wxString ext = m_extensions[i];
        if (i != 0)
            wildcard += wxT(";");
        wildcard += wxT("*.");
        wildcard += ext;
    }
    wildcard += wxT(")|");
    for (i = 0; i < m_extensions.GetCount(); i++)
    {
        wxString ext = m_extensions[i];
        if (i != 0)
            wildcard += wxT(";");
        wildcard += wxT("*.");
        wildcard += ext;
    }
    
    return wildcard;
}

//// Document template operations
void pxProjectTemplate::AddTemplate(pxDocumentTemplate* docTemplate)
{
    m_documentTemplates.Append(docTemplate);
}

pxDocumentTemplate* pxProjectTemplate::FindTemplateByInfo(wxClassInfo* docInfo)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();
        if (t->GetDocInfo() == docInfo)
            return t;
        node = node->GetNext();
    }
    return (pxDocumentTemplate*) NULL;
}

pxDocumentTemplate* pxProjectTemplate::FindTemplateByType(const wxString& typeName)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();
        if (t->GetTypeName() == typeName)
            return t;
        node = node->GetNext();
    }
    return (pxDocumentTemplate*) NULL;
}

pxDocumentTemplate* pxProjectTemplate::FindTemplateByExtension(const wxString& ext)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();
        if (t->GetDefaultExtension() == ext)
            return t;
        node = node->GetNext();
    }
    return (pxDocumentTemplate*) NULL;
}

pxDocumentTemplate* pxProjectTemplate::FindTemplateByDisplayName(const wxString& displayName)
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();
        if (t->GetDisplayName() == displayName)
            return t;
        node = node->GetNext();
    }
    return (pxDocumentTemplate*) NULL;
}

void pxProjectTemplate::ClearTemplates()
{
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();
        delete t;
        node = node->GetNext();
    }
    m_documentTemplates.Clear();
    m_defaultDocumentTemplate = NULL;
}

// Finds the first document in the project that matches the default
// template. So, the primary document in a single-document project.
pxDocument* pxProjectTemplate::FindPrimaryDocument(pxProject* project) const
{
    if (!m_defaultDocumentTemplate)
        return NULL;

    pxDocument* root = project->GetProjectRootNode();
    pxDocument* doc = root;
    
    while (doc)
    {
        if (doc->GetClassInfo() == m_defaultDocumentTemplate->GetDocInfo())
        {
            return doc;
        }
        
        doc = pxGetProjectManager().FindNextDocument(doc, root);
    }

    return NULL;
}

// Saves template information for all document templates belonging to this project template.
bool pxProjectTemplate::SaveConfig(wxConfigBase& config)
{
    wxString keyBase = wxT("DocumentTemplateSettings/") + GetDisplayName() + wxT("/");
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();

        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UniqueTabs"), t->HasUniqueTab());
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/PromptToSave"), t->GetPromptToSave());
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedX"), t->GetUndockedRect().x);
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedY"), t->GetUndockedRect().y);
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedWidth"), t->GetUndockedRect().width);
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedHeight"), t->GetUndockedRect().height);
        config.Write(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedWindowStatus"), t->GetUndockedWindowStatus());

        node = node->GetNext();
    }

    return true;
}

// Loads template information for all document templates belonging to this project template.
bool pxProjectTemplate::LoadConfig(wxConfigBase& config)
{
    wxString keyBase = wxT("DocumentTemplateSettings/") + GetDisplayName() + wxT("/");
    wxObjectList::compatibility_iterator node = m_documentTemplates.GetFirst();
    while (node)
    {
        pxDocumentTemplate* t = (pxDocumentTemplate*) node->GetData();

        bool uniqueTab = t->HasUniqueTab();
        bool promptToSave = t->GetPromptToSave();
        int x = -1, y = -1, width = -1, height = -1;
        int status = pxSHOW_STATUS_UNKNOWN;

        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UniqueTabs"), & uniqueTab);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/PromptToSave"), & promptToSave);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedX"), & x);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedY"), & y);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedWidth"), & width);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedHeight"), & height);
        config.Read(keyBase + wxT("/") + t->GetDisplayName() + wxT("/UndockedWindowStatus"), & status);

        t->SetUniqueTab(uniqueTab);
        t->SetPromptToSave(promptToSave);
        t->SetUndockedRect(wxRect(x, y, width, height));
        t->SetUndockedWindowStatus(status);

        node = node->GetNext();
    }

    return true;
}

