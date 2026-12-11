/////////////////////////////////////////////////////////////////////////////
// Name:        wbclassmanager.cpp
// Purpose:     Class manipulation
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-29
// RCS-ID:      $Id: wbclassmanager.cpp,v 1.6 2007/10/17 09:04:36 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbutils.h"
#include "wbclassmanager.h"
#include "wbmodule.h"
#include "wbproxy.h"
#include "wbdocview.h"
#include "sourcefile.h"

/*!
 * wbClassManager
 */

/// Constructors and destructors
wbClassManager::wbClassManager(const wxString& className, const wxString& baseClassName, pmProject* project,
    const wxString& implementationFilename, const wxString& headerFilename)
{
    Init();

    m_className = className;
    m_baseClassName = baseClassName;
    m_project = project;
    m_implementationFilename = implementationFilename;
    m_headerFilename = headerFilename;
}

wbClassManager::~wbClassManager()
{
}

/// Initialisation
void wbClassManager::Init()
{
    m_codeStyle = 0;
    m_project = NULL;
}

/// Does the implementation file exist?
bool wbClassManager::ImplementationExists() const
{
    return !m_implementationFilename.IsEmpty() && wxFileExists(m_implementationFilename);
}

/// Does the header file exist?
bool wbClassManager::HeaderExists() const
{
    return !m_headerFilename.IsEmpty() && wxFileExists(m_headerFilename);
}

/// Add source files to Sources if necessary
bool wbClassManager::CheckAddToSources()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = dialogModule->GetClientData(m_project);
    pmDocument* rootNode = clientData->GetSourcesRootNode();
    if (!rootNode)
        return false;

    if (!m_implementationFilenameRelative.IsEmpty() && !dialogModule->FindDocumentByFilename(m_project, m_implementationFilenameRelative, rootNode))
        dialogModule->AddSourceFile(m_project, m_implementationFilename, rootNode, false /* don't display */, false /* always add */);

    if (!m_headerFilenameRelative.IsEmpty() && !dialogModule->FindDocumentByFilename(m_project, m_headerFilenameRelative, rootNode))
        dialogModule->AddSourceFile(m_project, m_headerFilename, rootNode, false /* don't display */, false /* always add */);

    return true;
}

/// Delete the files and source after prompting
bool wbClassManager::DeleteFiles(wxWindow* parent, bool prompt)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = dialogModule->GetClientData(m_project);
    pmDocument* rootNode = clientData->GetSourcesRootNode();
    if (!rootNode)
        return false;

    if (prompt)
    {
        if (wxNO == wxMessageBox(wxString::Format(_("Delete files for %s from disk and from the Sources folder?"), m_className.c_str()), _("Delete Class Data Files"), wxYES_NO|wxICON_QUESTION, parent))
            return false;
    }

    if (!m_implementationFilenameRelative.IsEmpty())
    {
        pmDocument* doc = dialogModule->FindDocumentByFilename(m_project, m_implementationFilenameRelative, rootNode);
        if (doc)
        {
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
        }

        if (wxFileExists(m_implementationFilename))
            wxRemoveFile(m_implementationFilename);
    }

    if (!m_headerFilenameRelative.IsEmpty())
    {
        pmDocument* doc = dialogModule->FindDocumentByFilename(m_project, m_headerFilenameRelative, rootNode);
        if (doc)
        {
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
        }

        if (wxFileExists(m_headerFilename))
            wxRemoveFile(m_headerFilename);
    }

    return true;
}

/*!
 * wbElementClassManager
 */

/// Constructors and destructors
wbElementClassManager::wbElementClassManager(wbProxy* proxy)
{
    Init();

    m_proxy = proxy;
    m_project = proxy->GetDocument()->GetProject();
    m_className = proxy->GetPropertyString(wxT("Class"));
    m_baseClassName = proxy->GetPropertyString(wxT("Base class"));
    
    m_implementationFilenameRelative = proxy->GetImplementationFilename(true);
    m_headerFilenameRelative = proxy->GetHeaderFilename(true);

    m_implementationFilename = proxy->GetImplementationFilename(false);
    m_headerFilename = proxy->GetHeaderFilename(false);
}

wbElementClassManager::~wbElementClassManager()
{
}

/// Initialisation
void wbElementClassManager::Init()
{
    m_proxy = NULL;
}

/// Initialise and read the source file object
bool wbElementClassManager::ReadSourceFile(wbSourceFile& sourceFile, const wxString& filename)
{
    wbDialogModuleClientData* clientData = m_proxy->GetClientData();

    if (!filename.IsEmpty() && wxFileExists(filename))
    {
        sourceFile.SetProject(m_project);
        sourceFile.SetFilename(filename);
        sourceFile.SetEncoding(clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);
        
        if (sourceFile.Read())
            return true;
    }
    return false;
}

/// Insert the given function into the class declaration
bool wbElementClassManager::InsertMemberFunctionIntoDeclaration(wbSourceFile& headerFile, const wbFunctionInfo& functionInfo)
{
    wxString windowClassName = m_proxy->GetPropertyString(wxT("Class"));

    if (!m_proxy)
        return false;

    int line = -1;
    if (headerFile.FindMemberFunctionInDeclaration(windowClassName, functionInfo.GetReturnType(), functionInfo.GetFunctionName(), line))
    {
        return true;
    }

    int sectionStart = -1, sectionEnd = -1;
    if (headerFile.FindSection(windowClassName + wxT(" event handler declarations"), sectionStart, sectionEnd))
    {
        if (sectionStart > 0)
        {
            wxString functionDeclaration = functionInfo.CreateDeclaration();

            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wxString str;
            if (!functionInfo.GetComment().IsEmpty())
                str << m_proxy->InstantiateFunctionDeclTemplate(functionInfo.GetComment(), dialogModule);
            str << wxT("\t") << functionDeclaration << wxT("\n\n");

            wxASSERT(headerFile.HasStyle(wbSOURCEFILE_REPLACE_TABS) && headerFile.GetProject());

            return headerFile.AppendAsLines(str, sectionStart);
        }
        else
            return false;
    }
    else
        return false;
}

bool wbElementClassManager::InsertMemberFunctionIntoDeclaration(const wbFunctionInfo& functionInfo)
{
    wbSourceFile headerFile;
    if (!m_headerFilename.IsEmpty() && wxFileExists(m_headerFilename))
    {
        if (!ReadSourceFile(headerFile, m_headerFilename))
            return false;

        return InsertMemberFunctionIntoDeclaration(headerFile, functionInfo);
    }
    return false;
}

/// Insert the given function into the class implementation
bool wbElementClassManager::InsertMemberFunctionIntoImplementation(wbSourceFile& sourceFile, const wbFunctionInfo& functionInfo)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxString functionTypeWhiteSpace(m_proxy->GetFunctionReturnTypeWhitespace());    
    wxString windowClassName = m_proxy->GetPropertyString(wxT("Class"));    
    wxString matchSignature = functionInfo.GetReturnType() + wxT("*") + windowClassName + wxT("*::") + functionInfo.GetFunctionName() + wxT("(*)*");

    int line = 0;

    if (!sourceFile.FindTextInSource(matchSignature, line))
    {
        wxString str;
        if (!functionInfo.GetComment().IsEmpty())
            str << m_proxy->InstantiateFunctionImplTemplate(functionInfo.GetComment(), dialogModule);

        wxString body = functionInfo.CreateImplementation(windowClassName);

        str << body;
        
        if (!body.IsEmpty() && body.Last() != wxT('\n'))
            str << wxT("\n");

        wxASSERT(sourceFile.HasStyle(wbSOURCEFILE_REPLACE_TABS) && sourceFile.GetProject());

        sourceFile.AppendAsLines(str);
        return true;
    }
    else
        return false;
}

bool wbElementClassManager::InsertMemberFunctionIntoImplementation(const wbFunctionInfo& functionInfo)
{
    wbSourceFile sourceFile;
    if (!m_headerFilename.IsEmpty() && wxFileExists(m_implementationFilename))
    {
        if (!ReadSourceFile(sourceFile, m_implementationFilename))
            return false;

        return InsertMemberFunctionIntoImplementation(sourceFile, functionInfo);
    }
    return false;
}

/// Insert the given function into the class and implementation
bool wbElementClassManager::InsertFunction(const wbFunctionInfo& info)
{
    wbSourceFile sourceFileHeader;
    if (ReadSourceFile(sourceFileHeader, m_headerFilename))
    {
        InsertMemberFunctionIntoDeclaration(sourceFileHeader, info);
        
        {
            wxLogNull logNull;
            while (!sourceFileHeader.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), m_headerFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    break;
            }
        }
    }

    wbSourceFile sourceFileImplementation;
    if (ReadSourceFile(sourceFileImplementation, m_implementationFilename))
    {
        InsertMemberFunctionIntoImplementation(sourceFileImplementation, info);
        
        {
            wxLogNull logNull;
            while (!sourceFileImplementation.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), m_implementationFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    break;
            }
        }
    }

    return true;
}

