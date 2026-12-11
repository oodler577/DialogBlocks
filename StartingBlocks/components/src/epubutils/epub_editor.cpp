/////////////////////////////////////////////////////////////////////////////
// Name:        epub_editor.cpp
// Purpose:     Editor classes for Epub books
// Author:      Julian Smart
// Modified by:
// Created:     2010-01-26
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/zipstrm.h"
#include "wx/textfile.h"
#include "wx/intl.h"
#include "wx/dir.h"
#include "wx/progdlg.h"

#include "variantutils/variantutils.h"
#include "fileutils/fileutils.h"
#include "epubutils/epub_editor.h"
#include "epubutils/epub_editorpanel.h"

IMPLEMENT_CLASS(ebEditorSectionTemplate, wxObject)

void ebEditorSectionTemplate::Init()
{
}

void ebEditorSectionTemplate::Copy(const ebEditorSectionTemplate& templ)
{
    m_name = templ.m_name;
}

IMPLEMENT_CLASS(ebEditorSection, wxObject)

void ebEditorSection::Init()
{
    m_template = NULL;
    m_modified = false;
    m_enabled = true;
    m_autogenerate  = false;
}

void ebEditorSection::Copy(const ebEditorSection& section)
{
    m_template = section.m_template;
    m_fileInfo = section.m_fileInfo;
    m_modified = section.m_modified;
    m_enabled = section.m_enabled;
    m_sectionType = section.m_sectionType;
    m_autogenerate = section.m_autogenerate;
    m_templateName = section.m_templateName;
    m_content = section.m_content;
}

// Load from a stream
bool ebEditorSection::Load(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant variant;
    while (helper.Read(variant))
    {
        LoadAttribute(variant, stream);

        variant.MakeNull();
    }

    return true;
}

// Load a single attribute
bool ebEditorSection::LoadAttribute(const wxVariant& attr, wxInputStream& WXUNUSED(stream))
{
    wxString name = attr.GetName();
    if (name == wxT("section-template-name"))
        SetTemplateName(attr.GetString());
    else if (name == wxT("section-type"))
        SetSectionType(attr.GetString());
    else if (name == wxT("section-content"))
        m_content = attr.GetString();
    else if (name == wxT("section-modified"))
        SetModified(attr.GetBool());
    else if (name == wxT("section-autogenerate"))
        m_autogenerate = attr.GetBool();
    else if (name == wxT("section-file-location"))
        m_fileInfo.m_fileLocation = attr.GetString();
    else if (name == wxT("section-anchor"))
        m_fileInfo.m_anchor = attr.GetString();
    else if (name == wxT("section-guide-type"))
        m_fileInfo.m_guideType = attr.GetString();
    else if (name == wxT("section-toc-title"))
        m_fileInfo.m_tocTitle = attr.GetString();
    else if (name == wxT("section-show-in-toc"))
        m_fileInfo.m_showInTOC = attr.GetBool();
    else if (name == wxT("section-show-in-nav-map"))
        m_fileInfo.m_showInNavMap = attr.GetBool();
    else if (name == wxT("section-level"))
        m_fileInfo.m_level = (int) attr.GetLong();
    else
        return false;

    return true;
}

// Save to a stream
bool ebEditorSection::Save(wxOutputStream& stream)
{
    SaveAttributes(stream);

    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.WriteEnd();

    return true;
}

// Save attributes
bool ebEditorSection::SaveAttributes(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxString templateName(GetTemplateName());
    if (templateName.IsEmpty() && GetTemplate())
        templateName = GetTemplate()->GetName();

    helper.Write(templateName,              wxT("section-template-name"));
    helper.Write(m_sectionType,             wxT("section-type"));
    if (!m_content.IsEmpty())
        helper.Write(m_content,             wxT("section-content"));

    helper.Write(m_modified,                wxT("section-modified"));
    helper.Write(m_autogenerate,            wxT("section-autogenerate"));
    helper.Write(m_fileInfo.m_fileLocation, wxT("section-file-location"));
    helper.Write(m_fileInfo.m_anchor,       wxT("section-anchor"));
    helper.Write(m_fileInfo.m_guideType,    wxT("section-guide-type"));
    helper.Write(m_fileInfo.m_tocTitle,     wxT("section-toc-title"));
    helper.Write(m_fileInfo.m_showInTOC,    wxT("section-show-in-toc"));
    helper.Write(m_fileInfo.m_showInNavMap, wxT("section-show-in-nav-map"));
    helper.Write(m_fileInfo.m_level,        wxT("section-level"));

    return true;
}

IMPLEMENT_CLASS(ebEditorData, wxObject)

void ebEditorData::Init()
{
    m_modified = false;
}

ebEditorData::~ebEditorData()
{
    ClearSections();
}

// Clear sections
void ebEditorData::ClearSections()
{
    size_t i;
    for (i = 0; i < m_sections.GetCount(); i++)
    {
        ebEditorSection* section = m_sections[i];
        delete section;
    }
    m_sections.Clear();
}

void ebEditorData::Copy(const ebEditorData& data)
{
    ClearSections();
    size_t i;
    for (i = 0; i < data.m_sections.GetCount(); i++)
    {
        ebEditorSection* section = data.m_sections[i]->Clone();
        m_sections.Add(section);
    }

    m_name = data.m_name;
    m_modified = data.m_modified;
}

// Load from a stream
bool ebEditorData::Load(ebEditorManager& manager, wxInputStream& stream)
{
    ClearSections();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant sectionCountVar;
    helper.Read(sectionCountVar);

    int count = (int) sectionCountVar.GetLong();

    int i;
    for (i = 0; i < count; i++)
    {
        wxVariant templateNameVar, sectionTypeVar;
        helper.Read(templateNameVar);
        helper.Read(sectionTypeVar);

        wxString templateName = templateNameVar.GetString();
        wxString sectionTypeName = sectionTypeVar.GetString();

        ebEditorSectionTemplate* templ = manager.FindTemplate(templateName);
        bool readSection = false;
        if (templ)
        {
            ebEditorSection* section = templ->CreateEditorSection(sectionTypeName);
            if (section)
            {
                section->Load(stream);
                m_sections.Add(section);
                readSection = true;
            }
        }
        if (!readSection)
        {
            wxVariant tempVar;
            while (helper.Read(tempVar))
            {
                tempVar.MakeNull();
            }
        }
    }

    return true;
}

// Save to a stream
bool ebEditorData::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    size_t count = GetSections().GetCount();
    helper.Write((int) count, wxT("section-count"));

    size_t i;
    for (i = 0; i < count; i++)
    {
        ebEditorSection* section = GetSections()[i];

        section->Save(stream);
    }

    return true;
}

// Find section by section type name
ebEditorSection* ebEditorData::FindSectionBySectionTypeName(const wxString& typeName)
{
    size_t i;
    for (i = 0; i < GetSections().GetCount(); i++)
    {
        if (GetSections()[i]->GetSectionType() == typeName)
            return GetSections()[i];
    }
    return NULL;
}

IMPLEMENT_CLASS(ebEditorSectionView, wxObject)

void ebEditorSectionView::Init()
{
    m_section = NULL;
    m_window = NULL;
    m_viewManager = NULL;
}

ebEditorSectionView::~ebEditorSectionView()
{
    // For some reason we get a Clean() link error
    // if we call this from a ebEditorSectionView function.
    // Can call it from elsewhere though.
    //Clean();
}

IMPLEMENT_CLASS(ebEditorManager, wxObject)

void ebEditorManager::Init()
{
}

void ebEditorManager::ClearTemplates()
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        delete m_templates[i];
    }
    m_templates.Clear();
}

void ebEditorManager::Copy(const ebEditorManager& manager)
{
    ClearTemplates();
    size_t i;
    for (i = 0; i < manager.m_templates.GetCount(); i++)
    {
        m_templates.Add(manager.m_templates[i]->Clone());
    }
}

void ebEditorManager::AddTemplate(ebEditorSectionTemplate* templ)
{
    m_templates.Add(templ);
}

bool ebEditorManager::RemoveTemplate(size_t i)
{
    ebEditorSectionTemplate* templ = m_templates[i];
    m_templates.RemoveAt(i);
    delete templ;
    return true;
}

ebEditorSectionTemplate* ebEditorManager::FindTemplate(const wxString& name)
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        if (m_templates[i]->GetName() == name)
            return m_templates[i];
    }
    return NULL;
}

IMPLEMENT_CLASS(ebEditorViewManager, wxObject)

void ebEditorViewManager::Init()
{
    m_manager = NULL;
    m_data = NULL;
    m_editorPanel = NULL;
    m_currentSection = NULL;
    m_currentView = NULL;    
}

void ebEditorViewManager::ClearViews()
{
    size_t i;
    for (i = 0; i < m_views.GetCount(); i++)
    {
        m_views[i]->Clean();
        delete m_views[i];
    }
    m_views.Clear();
    m_currentView = NULL;    
}

/// Adds a view
void ebEditorViewManager::AddView(ebEditorSectionView* view)
{
    m_views.Add(view);
}

/// Removes a view
bool ebEditorViewManager::RemoveView(size_t i)
{
    ebEditorSectionView* view = m_views[i];
    m_views.RemoveAt(i);
    delete view;
    if (m_currentView == view)
        m_currentView = NULL;

    return true;
}

// Find the view for the given section
ebEditorSectionView* ebEditorViewManager::FindView(ebEditorSection* section) const
{
    size_t i;
    for (i = 0; i < m_views.GetCount(); i++)
    {
        if (m_views[i]->GetSection() == section)
            return m_views[i];
    }
    return NULL;
}

// Find a view that would do for this section
ebEditorSectionView* ebEditorViewManager::FindViewForSectionType(const wxString& sectionType) const
{
    size_t i;
    for (i = 0; i < m_views.GetCount(); i++)
    {
        if (m_views[i]->GetSectionType() == sectionType)
            return m_views[i];
    }
    return NULL;
}

/// Shows a section
bool ebEditorViewManager::ShowSection(ebEditorSection* section)
{
    if (m_currentSection == section)
        return true;

    if (m_currentSection)
    {
        ebEditorSectionView* view = FindView(m_currentSection);
        if (view)
        {
            if (!view->Deactivate())
                return false;
        }
    }

    m_currentSection = section;
    m_currentView = NULL;

    if (section)
    {
        ebEditorSectionView* view = FindViewForSectionType(section->GetSectionType());
        if (!view)
        {
            wxASSERT(section->GetTemplate() != NULL);
            if (section->GetTemplate())
            {
                view = section->GetTemplate()->CreateEditorView(section->GetSectionType());
                wxASSERT(view != NULL);
                
                if (view)
                {
                    view->SetViewManager(this);
                    AddView(view);
                }
            }
        }
        if (view)
        {
            view->SetSection(section);
            view->SetSectionType(section->GetSectionType());

            m_currentView = view;
            
            return view->Activate(section);
        }

        return false;
    }
    else
        return true;
}

// Finish editing (save current edits, if any)
bool ebEditorViewManager::FinishEditing()
{
    m_editorPanel->ShowHtmlFile(-1);
    return true;
}

// Adds a new section and shows it in the editor
bool ebEditorViewManager::AddSection(wxWindow* parentWindow)
{
    // First get all visible templates
    ebEditorSectionTemplateArray templates;
    wxArrayString sectionTypeNames;
    wxArrayString sectionTypeDisplayNames;

    size_t i;
    for (i = 0; i < GetManager()->GetTemplateCount(); i++)
    {
        ebEditorSectionTemplate* templ = GetManager()->GetTemplate(i);
        wxArrayString types = templ->GetEditorSectionTypes();
        size_t j;
        for (j = 0; j < types.GetCount(); j++)
        {
            wxString sectionTypeName = types[j];
            int maxCount = templ->GetMaxSectionCount(sectionTypeName);
            bool canAdd = true;
            if (maxCount != -1)
            {
                int sectionCount = 0;
                if (GetEditorData())
                {
                    size_t k;
                    for (k = 0; k < GetEditorData()->GetSections().GetCount(); k++)
                    {
                        if (GetEditorData()->GetSections()[k]->GetSectionType() == sectionTypeName)
                            sectionCount ++;
                    }
                    if (sectionCount >= maxCount)
                        canAdd = false;
                }
            }
            if (canAdd && templ->IsVisible(sectionTypeName))
            {
                wxString sectionTypeDisplayName = templ->GetDisplayName(sectionTypeName);
                sectionTypeNames.Add(sectionTypeName);
                sectionTypeDisplayNames.Add(sectionTypeDisplayName);
                templates.Add(templ);
            }
        }
    }

    if (templates.GetCount() == 0)
        return false;

    int templateIdx = -1;

    if (templates.GetCount() == 1)
        templateIdx = 0;
    else
    {
        wxSingleChoiceDialog dlg(parentWindow, _("Please choose a document type."),
            _("New Document"), sectionTypeDisplayNames);
        if (dlg.ShowModal() == wxID_OK)
        {
            templateIdx = dlg.GetSelection();
        }
        else
            return false;
    }

    if (templateIdx != -1 && GetEditorData())
    {
        ebEditorSectionTemplate* templ = templates[templateIdx];
        wxString sectionName = sectionTypeNames[templateIdx];

        ebEditorSection* section = templ->CreateEditorSection(sectionName);
        if (section)
        {
            section->SetSectionType(sectionName);
            section->SetTemplate(templ);
            
            if (section->SupportsQueryForTitle())
            {
                // TODO: could call template API at this point to determine
                // the name of the section, filename, etc.
                wxString sectionTitle = wxGetTextFromUser(_("Section title: "), _("New Section"),
                    wxEmptyString, parentWindow);
                if (!sectionTitle.IsEmpty())
                {
                    section->GetFileInfo().m_tocTitle = sectionTitle;
                }
                else
                {
                    delete section;
                    return false;
                }
            }
            
            GetEditorData()->GetSections().Add(section);
            
            m_editorPanel->AddSectionToList(section);
            m_editorPanel->ShowHtmlFile(GetEditorData()->GetSections().GetCount()-1, true);
            
            GetEditorData()->SetModified(true);
            
            return true;
        }
    }

    return false;
}

// Deletes a section
bool ebEditorViewManager::DeleteSection(ebEditorSection* section, wxWindow* parentWindow)
{
    wxString sectionTitle = section->GetFileInfo().m_tocTitle;
    if (wxNO == wxMessageBox(wxString::Format(_("Delete %s?"), sectionTitle.c_str()),
        _("Delete File"), wxYES_NO|wxICON_QUESTION, parentWindow))
    {
        return false;
    }

    m_editorPanel->ShowPage(-1);
    int idx = FindIndex(section);
    m_data->GetSections().RemoveAt(idx);
    m_editorPanel->PopulateHtmlFiles();

    GetEditorData()->SetModified(true);

    return false;
}

// Find position of the section
int ebEditorViewManager::FindIndex(ebEditorSection* section)
{
    if (m_data)
        return m_data->GetSections().Index(section);
    else
        return -1;
}

/// Can we move this section up?
bool ebEditorViewManager::CanMoveUp(ebEditorSection* section)
{
    if (m_data && section)
    {
        int sectionCount = m_data->GetSections().GetCount();
        int idx = FindIndex(section);
        return sectionCount > 0 && idx > 0;
    }
    else
        return false;
}

/// Can we move this section down?
bool ebEditorViewManager::CanMoveDown(ebEditorSection* section)
{
    if (m_data && section)
    {
        int sectionCount = m_data->GetSections().GetCount();
        int idx = FindIndex(section);
        return sectionCount > 0 && idx < (sectionCount-1);
    }
    else
        return false;
}

/// Move up
bool ebEditorViewManager::MoveUp(ebEditorSection* section)
{
    if (CanMoveUp(section))
    {
        int idx = FindIndex(section);
        int newIdx = idx-1;
        m_data->GetSections().RemoveAt(idx);
        m_data->GetSections().Insert(section, newIdx);

        m_editorPanel->PopulateHtmlFiles(newIdx);
        GetEditorData()->SetModified(true);

        return true;
    }
    else
        return false;
}

/// Move down
bool ebEditorViewManager::MoveDown(ebEditorSection* section)
{
    if (CanMoveDown(section))
    {
        int sectionCount = m_data->GetSections().GetCount();
        int idx = FindIndex(section);
        int newIdx = idx+1;
        m_data->GetSections().RemoveAt(idx);
        if (newIdx >= sectionCount)
            m_data->GetSections().Add(section);
        else
            m_data->GetSections().Insert(section, newIdx);

        m_editorPanel->PopulateHtmlFiles(newIdx);
        GetEditorData()->SetModified(true);

        return true;
    }
    else
        return false;
}
