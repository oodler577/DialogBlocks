/////////////////////////////////////////////////////////////////////////////
// Name:        snippets.cpp
// Purpose:     Snippet management classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-28
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_SNIPPETS

#include "wx/dir.h"
#include "wx/xml/xml.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"

#include "xmlutils/xmlparser.h"

#include "snippets.h"
#include "wbutils.h"

/*!
 * wbSnippet
 * Holds information about an element (window or sizer)
 */

wbSnippet::wbSnippet(const wxString& name, const wxString& categories,
                     const wxString& description, const wxString& codeTemplate)
{
    Init();
    
    m_categories = categories;
    m_name = name;
    m_description = description;
    m_codeTemplate = codeTemplate;
}

void wbSnippet::Init()
{
}

void wbSnippet::Copy(const wbSnippet& snippet)
{
    m_name = snippet.m_name;
    m_categories = snippet.m_categories;
    m_properties = snippet.m_properties;
    m_description = snippet.m_description;
    m_codeTemplate = snippet.m_codeTemplate;
    m_includeFile = snippet.m_includeFile;
}

bool wbSnippet::operator== (const wbSnippet& snippet) const
{
    return (
        m_name == snippet.m_name &&
        m_categories == snippet.m_categories &&
        m_description == snippet.m_description &&
        m_codeTemplate == snippet.m_codeTemplate &&
        m_includeFile == snippet.m_includeFile
        );
}

/// Get full HTML description
wxString wbSnippet::GetHTMLDescription(int fontSize) const
{
    wxString html(wxString::Format(wxT("<html><body><font size=%d>"), fontSize));
    //html += wxT("<p>");
    
    // TODO: Translation
    
    wxString description;
    
    description = m_description;
    
    if (!description.IsEmpty())
        html += description + wxT("<p>");
    
    html += wxT("</font></body></html>");

    return html;
}

// Returns true if the snippet matches the match string.
bool wbSnippet::Matches(const wxString& str) const
{
    if (str.IsEmpty() || str == wxT("*"))
        return true;

    wxArrayString targets;
    
    targets.Add(m_name);
    targets.Add(m_description);

    size_t i;
    for (i = 0; i < targets.GetCount(); i++)
    {
        wxString target(targets[i]);
        if (heMatchString(target, str, false))
            return true;
    }
    return false;
}

// Apply parameters to code
wxString wbSnippet::ApplyParametersToCode(const wbProperties& properties)
{
    wxString code = GetCodeTemplate();

    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wbProperty* property = properties.GetProperty(i);
        wxString paramName = wxT("%") + property->GetName() + wxT("%");
        wxString paramValue = property->GetValue();

        code.Replace(paramName, paramValue);
    }

    code.Replace(wxT("\\t"), wxT("\t"));
    code.Replace(wxT("\\n"), wxT("\n"));

    return code;
}

/*!
 * wbSnippets
 */

wbSnippets::wbSnippets()
{
}

void wbSnippets::Clear()
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        delete m_snippets[i];
    }
    m_snippets.Clear();
}

wbSnippet* wbSnippets::FindSnippet(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_snippets[i]->GetName() == name)
            return m_snippets[i];
    }
    return NULL;
}

void wbSnippets::Copy(const wbSnippets& snippets)
{
    Clear();

    size_t i;
    for (i = 0; i < snippets.GetCount(); i++)
    {
        AddSnippet(new wbSnippet(* snippets.GetSnippet(i)));
    }
}

bool wbSnippets::operator== (const wbSnippets& snippets)
{
    if (GetCount() != snippets.GetCount())
        return false;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!((* (GetSnippet(i))) == (* (snippets.GetSnippet(i)))))
            return false;
    }
    return true;
}

wbSnippet& wbSnippets::AddSnippet(wbSnippet* snippet)
{
    m_snippets.Add(snippet);
    return * snippet;
}

// Adds a snippet
wbSnippet& wbSnippets::AddSnippet(const wxString& name, const wxString& categories,
                                  const wxString& descr, const wxString& codeTemplate)
{
    wbSnippet* snippet = new wbSnippet(name, categories, descr, codeTemplate);

    return AddSnippet(snippet);
}

// Add all known elements
void wbSnippets::Initialize()
{
    Clear();

    wbSnippet& openFile = AddSnippet(_("wxFileDialog: open a file"), _("Common dialogs"), _("Shows the open file dialog."),
        wxT("\twxString wildcard(%Wildcard%);\n\twxFileDialog dialog(this);"));
    wbProperty* property = new wbProperty(wxT("Wildcard"), wxString(wxT("_(\"All files (*.*)|*.*\")")));
    openFile.GetProperties().AddProperty(property);


    AddSnippet(_("wxFileDialog: save a file"), _("Common dialogs"), _("Shows the save file dialog."), wxT("\twxFileDialog dialog(this);"));
}

// Load from XML
bool wbSnippets::LoadXML(const wxString& filename)
{
    Clear();

    wxFileInputStream stream(filename);
    
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    bool success = false;
    if (xmlDoc->Load(stream))
    {
        wxXMLParser parser;

        wxXmlNode* topNode = xmlDoc->GetRoot();
        if (topNode)
        {
            wxXmlNode* snippetChild = topNode->GetChildren();
            while (snippetChild)
            {
                if (snippetChild->GetName() == wxT("snippet"))
                {
                    wxString name = parser.GetText(snippetChild, wxT("name"));
                    name.Trim(true); name.Trim(false);

                    wxString description = parser.GetText(snippetChild, wxT("description"));
                    description.Trim(true); name.Trim(false);

                    wxString category = parser.GetText(snippetChild, wxT("category"));
                    category.Trim(true); category.Trim(false);

                    wxString includeFile = parser.GetText(snippetChild, wxT("include"));
                    includeFile.Trim(true); includeFile.Trim(false);

                    wxString code = parser.GetText(snippetChild, wxT("code"));

                    wbSnippet* snippet = new wbSnippet(name, category, description, code);
                    snippet->SetIncludeFile(includeFile);

                    wxXmlNode* node = snippetChild->GetChildren();
                    while (node)
                    {
                        if (node->GetName() == wxT("parameters"))
                        {
                            wxXmlNode* pnode = node->GetChildren();
                            while (pnode)
                            {
                                if (pnode->GetName() == wxT("parameter"))
                                {
                                    wxString paramName = pnode->GetAttribute(wxT("name"), wxEmptyString);
                                    wxString paramDescription = pnode->GetAttribute(wxT("description"), wxEmptyString);
                                    wxString paramValue = parser.GetText(pnode, wxEmptyString);
                                    paramValue.Trim(true); name.Trim(false);

                                    wbProperty* property = new wbProperty(paramName, paramValue);
                                    property->SetDescription(paramDescription);

                                    snippet->GetProperties().AddProperty(property);
                                }
                                pnode = pnode->GetNext();
                            }
                        }
                        node = node->GetNext();
                    }

                    AddSnippet(snippet);
                }
                snippetChild = snippetChild->GetNext();
            }
        }
    }
    else
        success = false;
    delete xmlDoc;

    return success;
}

#if 0
// Load current snippets file, if empty
bool wbSnippets::LoadCurrentSnippets()
{
    if (GetCount() == 0 && !m_currentSnippetFile.IsEmpty())
    {
        wxString filename = m_currentSnippetFile;
        if (wxFileExists(filename))
        {
            return LoadXML(filename);
        }
        else
            return false;
    }
    else
        return true;
}
#endif

// Find available snippet files
bool wbSnippets::FindSnippetFiles()
{
    m_snippetFiles.Clear();
    wxDir dir(wbGetUserAppDataDirectory());
    if (dir.IsOpened())
    {
        wxString filename;
        bool cont = dir.GetFirst(& filename, wxT("*.snippets"), wxDIR_FILES);
        
        while (cont)
        {
            wxString f(wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + filename);
            m_snippetFiles.Add(f);
            
            cont = dir.GetNext(& filename);
        }
    }
    wxString standardSnippetFilename = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("Standard.snippets");
    if (m_snippetFiles.Index(standardSnippetFilename) != wxNOT_FOUND)
        m_currentSnippetFile = standardSnippetFilename;
    else if (m_snippetFiles.GetCount() > 0)
        m_currentSnippetFile = m_snippetFiles[0];
    return true;
}


#endif
    // wbUSE_SNIPPETS
