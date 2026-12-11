/////////////////////////////////////////////////////////////////////////////
// Name:        pmproject.cpp
// Purpose:     UI project classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmproject.cpp,v 1.19 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#define CFGVER wxT("1.0")

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/variant.h"
#include "wx/tokenzr.h"
#include "wx/filename.h"
#include "wx/xml/xml.h"

#include "guide/pmutils.h"
#include "guide/pmproject.h"
#include "guide/pmprojman.h"
#include "guide/pmroot.h"
#include "guide/pmtreectrl.h"
#include "guide/pmfolder.h"
#include "guide/pmtextfolder.h"
#include "guide/pmreportctrl.h"
#include "guide/pmframe.h"
#include "guide/pmmodule.h"
#include "guide/pmxmlconfig.h"
#include "guide/txtstrmex.h"

IMPLEMENT_CLASS(pmProject, wxObject)

pmProject::pmProject(bool addToManager)
{
    m_modified = FALSE;
    m_isClosing = FALSE;
    m_fileFormat = pmGetProjectManager().GetIOMethod() == pmFILE_IO_ASCII ? pmPROJECT_TYPE_XML : pmPROJECT_TYPE_BINARY;

    m_projectRootNode = CreateRootNode();
    m_projectRootNode->SetProject(this);

    m_dataRootNode = CreateDataRootNode();
    m_dataRootNode->SetProject(this);

    if (addToManager)
        pmGetProjectManager().AddProject(this);

    m_filename = pmGetProjectManager().GetNewProjectName();

    m_currentId = 0;
    m_htmlPath = wxEmptyString;
}

pmProject::~pmProject()
{
    // Give modules a chance to do something
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectDestroy(this);
    }

    wxASSERT_MSG( (m_addList.GetCount() == 0), _T("Add list must be empty in pmProject destructor."));
    wxASSERT_MSG( (m_deleteList.GetCount() == 0), _T("Delete list must be empty in pmProject destructor."));

    // Clipboard should have been emptied by virtue of closing a project
    wxASSERT_MSG( (pmGetProjectManager().GetClipboardProject() != this),
                   _T("Clipboard should not refer to this project in ~pmProject()") );

    SetClosing(TRUE);
    ClearAllViews();

    pmGetProjectManager().RemoveProject(this);
    if (m_projectRootNode)
        m_projectRootNode->DeleteDocument(pmDELETE_DOC_FORCE);
    
    if (m_dataRootNode)
        m_dataRootNode->DeleteDocument(pmDELETE_DOC_FORCE);
}

// Delete all tool views
void pmProject::ClearAllViews()
{
    SetClosing(TRUE);

    int i = 0;
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        wxObjectList::compatibility_iterator next = node->GetNext();
        pmView* view = (pmView*) node->GetData();

        if ((view->GetDocument() && view->GetDocument()->GetProject() == this) ||
            (m_projectRootNode == view->GetDocument()))
        {
            pmGetProjectManager().UndisplayDocument(view->GetDocument(), view->GetMultiDocumentContainerWindow(), FALSE);
            RemoveView(view);
            i ++;
        }

        node = next;
    }

    SetClosing(FALSE);
}

// Delete all documents
void pmProject::ClearAllDocuments()
{
    SetClosing(TRUE);

    pmDocument* topDoc = GetProjectRootNode();
    topDoc->DeleteChildren();

    SetClosing(FALSE);
}

// Clear all hidden project data
void pmProject::ClearAllData()
{
    pmDocument* topDoc = GetDataRootNode();
    topDoc->DeleteChildren();
}

bool pmProject::SaveIndex(const wxString& filename)
{
    bool success = false;

    while (!success)
    {
        {
            wxBusyCursor cursor;
            success = DoSaveIndex(filename);
        }
        
        if (!success)
        {
            pmSaveFailureHandlingType handlingType = pmGetProjectManager().OnProjectSaveFailure(this, filename);

            if (handlingType == pmSaveFailureContinue)
            {
                success = true;
            }
            else if (handlingType == pmSaveFailureRetry)
            {
                // Another time around the loop
            }
            else if (handlingType == pmSaveFailureCancel)
            {
                // fail
                return false;
            }
        }
    }

    pmGetProjectManager().ClearClipboardIfFromProject(this);
    RemoveDeletedFiles();
    ClearDeleteList();

    // We can forget about deleting any added files now.
    ClearAddList();

    SetModified(FALSE);
    
    pmGetProjectManager().GetFileHistory().AddFileToHistory(filename);
    
    return TRUE;
}

// Save the project index
bool pmProject::DoSaveIndex(const wxString& filename, bool suppressHandlers, bool forceNoBackup)
{
    // Give modules a chance to do something
    pmModuleList::Node *node;
    if (!suppressHandlers)
    {
        for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePre(this, filename))
                return FALSE;
        }
    }
    
    // Do some backing up first

    // This is the backup filename
    wxString backupFilename(filename);
    backupFilename += wxT(".bak");
    
    // This is the temporary copy of the backup
    wxString tempFilename;
    bool useSystemTempDir = false;
    if (pmGetProjectManager().GetConfig())
        pmGetProjectManager().GetConfigValue(wxT("General/UseSystemTempDir"), useSystemTempDir);

    if (useSystemTempDir)
    {
        // This will create the file in a local temporary directory,
        // which may be more efficient when saving across a network.
        tempFilename = pmCreateTempFileName(wxT("project"), filename);
    }
    else
    {
        tempFilename = filename;
        tempFilename += wxT(".tmp");
    }

    if (wxFileExists(tempFilename))
        wxRemoveFile(tempFilename);

    bool leaveBackup = true;
    if (pmGetProjectManager().GetConfig())
        pmGetProjectManager().GetConfigValue(wxT("General/LeaveProjectBackups"), leaveBackup);

    if (forceNoBackup)
        leaveBackup = false;

    bool success = FALSE;
    {
        if (GetFileFormat() == pmPROJECT_TYPE_XML)
        // if (pmGetProjectManager().GetIOMethod() & pmFILE_IO_ASCII)
        {
#if pmUSE_NEW_XML_IO
            success = SaveIndexXML(tempFilename);
#else
            wxConfigBase *cfg = CreatProjectConfig(tempFilename);
            
            if(!cfg)
                return FALSE;

            cfg->SetExpandEnvVars(false);
            
            // Save the file format version and application
            // creating this config file.
            cfg->Write(wxT("/Header/FileVersion"), CFGVER); // Note: This version string doesn't
            // indicate the Application version,
            // but rather the file format version.
            cfg->Write(wxT("/Header/AppName"), wxTheApp->GetAppName());
            cfg->Write(wxT("/Header/VendorName"), wxTheApp->GetVendorName());
            cfg->Write(wxT("/Header/FileType"), wxT("Project File"));
            
            // Save project information.
            success = SaveIndex(*cfg);
            delete cfg;
#endif
        }
        else
        {
            wxFileOutputStream* fileStream = NULL;
            
            if (!pmSafelyCreateFileOutputStream(& fileStream, tempFilename, pmGetProjectManager().GetMainFrame()))
                return false;

            {
                wxBufferedOutputStream stream(*fileStream);
                
                {
                    wxDataOutputStream dataStream(stream);
                    success = SaveIndex(stream, dataStream);
                }
            }
            
            delete fileStream;
        }
    }

    if (success)
    {
        // Remove old backup, copy existing file to backup, and finally copy tempFilename
        // to filename, prompting for retries if there was a problem.

        if (!pmSafelyCopyFile(tempFilename, filename, backupFilename, leaveBackup))
            return false;

#if 0
        // Remove the old .bak file
        if (wxFileExists(backupFilename))
        {
            wxRemoveFile(backupFilename);
        }
        
        // Copy the old file to the .bak

        if (leaveBackup)
        {
            if (wxFileExists(filename))
            {
                if (!wxRenameFile(filename, backupFilename))
                {
                    wxCopyFile(filename, backupFilename);
                    wxRemoveFile(filename);
                }
            }
        }
        else
        {
            wxRemoveFile(filename);
        }
        
        // Finally, copy the temporary file to the proper filename
        if (!wxRenameFile(tempFilename, filename))
        {
            wxCopyFile(tempFilename, filename);
            wxRemoveFile(tempFilename);
        }
#endif

    }
    else
        return FALSE;

    if (!suppressHandlers)
    {
        // Give modules a chance to do something
        for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePost(this, filename))
                return FALSE;
        }
    }

    return TRUE;
}

#if !pmUSE_NEW_XML_IO

bool pmProject::SaveIndex(pmDocument* doc, wxConfigBase &cfg, int& counter)
{
    cfg.SetPath(wxString::Format(_T("ID%06x"), counter));
    counter ++;

    pmVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)        
        pmSaveAttributeValue(attributes[i], cfg);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        
        SaveIndex(childDoc, cfg, counter);
        
        node = node->GetNext();
    }

    cfg.SetPath(wxT(".."));
    return TRUE;
}

bool pmProject::SaveIndex(wxConfigBase &cfg)
{
    cfg.SetPath(wxT("projtree"));
    
    pmVariantArray projectAttributes;
    EnumerateAttributes(projectAttributes);

    size_t p;
    for (p = 0; p < projectAttributes.GetCount(); p++)
        pmSaveAttributeValue(projectAttributes[p], cfg);

    int counter = 0;

    // Write the data
    if (GetDataRootNode())
        SaveIndex(GetDataRootNode(), cfg, counter);
 
    // Write the children
    SaveIndex(GetProjectRootNode(), cfg, counter);
 
    cfg.SetPath(wxT(".."));
    return TRUE;
}

#endif

// Binary alternative method of saving
bool pmProject::SaveIndex(pmDocument* doc, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    pmVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    // Id is only saved in binary mode
    attributes.Add(wxVariant((long) doc, wxT("id")));

    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
        pmWriteAttributeValue(attributes[i], dataStream);

    pmWriteAttributeEnd(dataStream);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        
        SaveIndex(childDoc, stream, dataStream);
        
        node = node->GetNext();
    }

    return TRUE;
}

bool pmProject::SaveIndex(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
#if wxUSE_UNICODE
    dataStream << wxString(wxT("guide-utf8"));
#else
    dataStream << wxString(wxT("guide"));
#endif

    pmVariantArray projectAttributes;
    EnumerateAttributes(projectAttributes);

    size_t p;
    for (p = 0; p < projectAttributes.GetCount(); p++)
    {
        pmWriteAttributeValue(projectAttributes[p], dataStream);
    }

/*
    pmWriteAttributeValue(wxVariant(m_currentId, wxT("name_counter")), dataStream);
    pmWriteAttributeValue(wxVariant(m_htmlPath, wxT("html_path")), dataStream);
    pmWriteAttributeValue(wxVariant(m_title, wxT("title")), dataStream);
    pmWriteAttributeValue(wxVariant(m_author, wxT("author")), dataStream);
    pmWriteAttributeValue(wxVariant(m_description, wxT("description")), dataStream);

    int docCount = GetCount();    
    
    pmWriteAttributeValue(wxVariant((long) docCount, wxT("doc_count")), dataStream);
*/
    
    pmWriteAttributeEnd(dataStream);

    // Write the data
    SaveIndex(GetDataRootNode(), stream, dataStream);
 
    // Write the children
    SaveIndex(GetProjectRootNode(), stream, dataStream);
 
    return TRUE;
}

int pmProject::GetFileType(const wxString& filename, int* implementation)
{
    if (implementation)
        *implementation = pmPROJECT_IMPLEMENTATION_UNKNOWN;
    wxFile file;
    if (file.Open(filename))
    {
        size_t len = file.Length();
        if (len > 2)
        {
            char header[81];
            if (file.Read((void*) header, 80) > 0)
            {
                header[80] = 0;
                if (header[1u] == 0x00 && header[2u] == 0x00)
                {
                    return pmPROJECT_TYPE_BINARY;
                }
                else if (header[0u] == wxT('<') && header[1u] == wxT('?'))
                {
#if wxCHECK_VERSION(2,9,0)
                    wxString str = header;
#if 0
                    int idx = str.Find(wxT("<anthemion-project"));
                    wxMessageBox(str);
                    wxMessageBox(wxString::Format(wxT("Index: %d"), idx));
#endif
#else
                    wxString str = wxString::FromAscii(header);
#endif
                    if (str.Find(wxT("<anthemion-project")) != wxNOT_FOUND)
                    {
                        if (implementation)
                            *implementation = pmPROJECT_IMPLEMENTATION_XML_NEW;
                    }
                    else
                    {
                        if (implementation)
                            *implementation = pmPROJECT_IMPLEMENTATION_XML_OLD;
                    }
                    return pmPROJECT_TYPE_XML;
                }
                else
                    return pmPROJECT_TYPE_UNRECOGNISED;
            }
            else
                return pmPROJECT_TYPE_UNRECOGNISED;
        }
        else
            return pmPROJECT_TYPE_UNRECOGNISED;
    }
    return pmPROJECT_TYPE_NOFILE;
}

bool pmProject::OpenIndex(const wxString& filename)
{
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectCreate(this);
    }

    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPre(this, filename))
            return FALSE;
    }

    wxString projectName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECT);

    wxBusyCursor cursor;

    if (!wxFileExists(filename))
    {
        pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName), pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return FALSE;
    }
    if (pmIsReadOnly(filename))
    {
        int ans = pmGetProjectManager().MsgBox(wxString::Format(_("This %s file is read-only. Do you still want to open it?"), (const wxChar*) projectName),
            pmGetProjectManager().GetAppTitle(), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow());
        if (ans == wxNO)
            return FALSE;
    }

    int fileImplementation = 0;
    int fileType = GetFileType(filename, & fileImplementation);
    SetFileFormat(fileType);

    // if (pmGetProjectManager().GetIOMethod() & pmFILE_IO_ASCII)
    if (fileType == pmPROJECT_TYPE_XML)
    {
#if pmUSE_NEW_XML_IO
        if (fileImplementation == pmPROJECT_IMPLEMENTATION_XML_NEW)
        {
            if (OpenIndexXML(filename))
            {
                // Success
            }
            else
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("An error occurred loading the %s file."), (const wxChar*) projectName), pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
        }
#endif
        if (fileImplementation == pmPROJECT_IMPLEMENTATION_XML_OLD)
        {
            // Old-style XML format
            wxConfigBase *cfg = NULL;
            cfg = CreatProjectConfig(filename);
            
            if(!cfg)
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, don't know how to handle this %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return FALSE;
            }
            cfg->SetExpandEnvVars(false);
            
            wxString header;
            cfg->Read(wxT("/Header/AppName"), &header);
            
            // To-Do: Check File Version/Type as well, to see if this was created 
            //        with an other version than we know how to handle.
            
            if (header.IsEmpty())
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, this is not a valid %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                delete cfg;
                return FALSE;
            }
            
            // It seems this can happen spuriously, so switch off for now
#if 0
            if(wxTheApp->GetAppName() != header)
            {
                int answer = pmGetProjectManager().MsgBox(wxString::Format(_("The %s file was not generated by this application. Try to load anyway?"), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxYES_NO|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                if (answer != wxYES)
                {
                    delete cfg;
                    return FALSE;
                }
            }
#endif
            
            if (!OpenIndex(*cfg))
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("An error occurred loading the %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                delete cfg;
                return FALSE;
            }
            if (cfg)
                delete cfg;
        }
    }
    else if (fileType == pmPROJECT_TYPE_BINARY)
    {
        bool isUnicodeFile = false;
        // Use a block to provide scope
        {
            if (!wxFileExists(filename))
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return FALSE;
            }
            
            wxFileInputStream stream(filename);
            pmDataInputStream dataStream(stream);
            
            if (!stream.Ok())
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return FALSE;
            }
            
            // Read the header info
            wxString symbol;
            dataStream >> symbol;

            if (symbol == wxT("guide-utf8"))
                isUnicodeFile = true;
            else if (symbol == wxT("guide") || symbol == wxT("projtree"))
                isUnicodeFile = false;
            else
            {
                pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, this is not a valid %s file."), (const wxChar*) projectName),
                    pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return FALSE;
            }
        }
        
        wxFileInputStream fileStream(filename);
        wxBufferedInputStream stream(fileStream);
        pmDataInputStream dataStream(stream);
        
        if (!OpenIndex(stream, dataStream))
            return FALSE;
    }
    else
    {
        pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName), pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return FALSE;
    }
    
    SetProjectNamed(TRUE);
    SetFilename(filename);

    // Give modules a chance to do something before the project
    // has been displayed.
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPost(this, filename))
            return FALSE;
    }

    // Display the project in the tree
    DisplayProject();

    // Give modules a chance to do something after the project
    // has been displayed.
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPostDisplay(this, filename))
            return FALSE;
    }

    return TRUE;
}

bool pmProject::OpenIndex(wxInputStream& stream, pmDataInputStream& dataStream)
{
    // Read the header info
    wxString symbol;
//    double versionNumber;
    dataStream >> symbol;
//    dataStream >> versionNumber;

    bool isUnicodeFile = false;
    
    if (symbol == wxT("guide-utf8"))
        isUnicodeFile = true;
    else if (symbol == wxT("guide") || symbol == wxT("projtree"))
        isUnicodeFile = false;

    wxVariant projectAttr;

    long docCount = 0;

    pmVariantArray projectAttributes;

    // Get project properties
    while (pmReadAttributeValue(projectAttr, dataStream, isUnicodeFile))
    {
        wxString name(projectAttr.GetName());
        if (name == wxT("doc_count"))
            docCount = projectAttr.GetLong();
        projectAttributes.Add(projectAttr);
    }

    // Recognise the array of attributes
    size_t p;
    for (p = 0; p < projectAttributes.GetCount(); p++)
        RecogniseAttribute(projectAttributes[p]);

    // Read documents. We first read them in add
    // them to a list, making a hash table of
    // id -> object.
    // We store the ID temporarily in the m_parent
    // member of the doc, correcting it to point to
    // the actual object later.
    
    wxHashTable docHash(wxKEY_INTEGER);
    wxList docList;
    pmDocument* doc = NULL;

    size_t i;
    for (i = 0; i < (size_t) docCount; i++)
    {
        pmVariantArray attributes;
        wxVariant attr;
        wxString typeName, title, dateStr, filename;
        long id = 0;
        long parentId = 0;

        while (pmReadAttributeValue(attr, dataStream, isUnicodeFile))
        {
            wxString name(attr.GetName());
            if (name == wxT("title"))
                title = attr.GetString();
            else if (name == wxT("id"))
                id = attr.GetLong();
            else if (name == wxT("type"))
            {
                typeName = attr.GetString();
                // Compatibility
                if (typeName == wxT("folder-document"))
                {
                    typeName = wxT("html-folder-document");
                    attr = typeName;
                }
            }
            else if (name == wxT("filename"))
                filename = attr.GetString();
            else if (name == wxT("parent"))
                parentId = attr.GetLong();

            attributes.Add(attr);
        }

        // TODO: later, add the parent test
        if (/* title == wxT("Root") && */ parentId == 0)
        {
            // NB this makes it impossible for apps to override CreateDataRootNode.
            // So don't.
            if (typeName == wxT("data-document"))
                doc = GetDataRootNode();
            else
                doc = GetProjectRootNode();
            doc->SetName(title);
            docList.Append(doc);
            docHash.Put(id, doc);
        }
        else
        {
            pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(typeName);
            wxASSERT( docTempl != NULL );

            if (docTempl)
            {
                pmDocument* doc = docTempl->CreateDocument();
                wxASSERT (doc != NULL);
                if (doc)
                {
                    doc->SetProject(this);
                    doc->SetLoaded(FALSE);

                    size_t j;
                    for (j = 0; j < attributes.GetCount(); j++)
                        doc->RecogniseAttribute(attributes[j]);
                   
                    docList.Append(doc);
                    docHash.Put(id, doc);
                }
            }
        }
    }

    wxObjectList::compatibility_iterator node = docList.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        long parentId = doc->GetParentId();
        pmDocument* parent = NULL;
        if (parentId)
        {
            parent = (pmDocument*) docHash.Get(parentId);
        }
        if (parent)
            doc->SetParent(parent);
        else
            doc->SetParent(pmGetProjectManager().GetRootNode());

        if (parent)
        {
            parent->AddChild(doc);
        }

        node = node->GetNext();
    }

    return TRUE;
}


bool pmProject::OpenIndex(wxConfigBase &cfg)
{
    cfg.SetPath(wxT("projtree"));

    wxVariant projectAttr;
    long docCount = 0;
    pmVariantArray projectAttributes;
    
    {
        // Get project properties
        pmLoadAttributeValues(projectAttributes, cfg);
        
        // Recognise the array of attributes
        size_t p;
        for (p = 0; p < projectAttributes.GetCount(); p++)
        {
            RecogniseAttribute(projectAttributes[p]);

            if (projectAttributes[p].GetName() == wxT("doc_count"))
                docCount = projectAttributes[p].GetLong();
        }
    }

    // FIXME:: Rewrite the next part, there is no need to first store the 
    //         hierarchical structure to a flat list and then later on convert 
    //         it again back to a hierarchy...

    // Read documents. We first read them in add
    // them to a list, making a hash table of
    // id -> object.
    // We store the ID temporarily in the m_parent
    // member of the doc, correcting it to point to
    // the actual object later.
    
    wxHashTable docHash(wxKEY_INTEGER);
    wxList docList;    
    wxString groupname;
    long index;
    
    bool bResult = cfg.GetFirstGroup(groupname, index);    
    while (bResult)
    {
        wxASSERT(!groupname.IsEmpty());
        cfg.SetPath(groupname);

        if (!OpenIndex(docList, docHash, cfg))
        {
            cfg.SetPath(wxT(".."));
            return FALSE;
        }

        cfg.SetPath(wxT(".."));
        bResult = cfg.GetNextGroup(groupname, index);
    }

    wxASSERT((size_t)docCount == docList.GetCount());

    wxObjectList::compatibility_iterator node = docList.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        long parentId = doc->GetParentId();
        pmDocument* parent = NULL;
        if (parentId)
        {
            parent = (pmDocument*) docHash.Get(parentId);
        }
        if (parent)
            doc->SetParent(parent);
        else
        {
            doc->SetParent(pmGetProjectManager().GetRootNode());
        }

        if (parent)
        {
            parent->AddChild(doc);
        }

        node = node->GetNext();
    }

/* OBSOLETE
    // Do post-load initialisation
    pmModuleList::Node *node2;
    for ( node2 = pmModule::GetModules().GetFirst(); node2; node2 = node2->GetNext() )
    {
        node2->GetData()->ProjectPostLoad(this);
    }
*/

    cfg.SetPath(wxT(".."));
    return TRUE;
}

bool pmProject::OpenIndex(wxList &docList, wxHashTable &docHash, wxConfigBase &cfg)
{
    pmDocument* doc = NULL;
    pmVariantArray attributes;
    wxString typeName, title, dateStr, filename;
    long id = 0;
    long parentId = 0;   
    
    if (!pmLoadAttributeValues(attributes, cfg))
        return FALSE;
    
    // Recognise the array of attributes
    size_t p;
    for (p = 0; p < attributes.GetCount(); p++)
    {
        const wxVariant &attr = attributes[p];
        
        wxString name(attr.GetName());
        if (name == wxT("title"))
            title = attr.GetString();
        else if (name == wxT("id"))
            id = attr.GetLong();
        else if (name == wxT("type"))
        {
            typeName = attr.GetString();

            // Compatibility
            if (typeName == wxT("folder-document"))
            {
                typeName = wxT("text-folder-document");
                attributes[p] = typeName;
            }
        }
        else if (name == wxT("filename"))
            filename = attr.GetString();
        else if (name == wxT("parent"))
            parentId = attr.GetLong();
    }
    
    if (/* title == wxT("Root") && */ parentId == 0)
    {
        // NB this makes it impossible for apps to override CreateDataRootNode.
        // So don't.
        if (typeName == wxT("data-document"))
            doc = GetDataRootNode();
        else
            doc = GetProjectRootNode();

        doc->SetName(title);
        docList.Append(doc);
        docHash.Put(id, doc);
    }
    else
    {
        pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(typeName);
        wxASSERT( docTempl != NULL );
        
        if (docTempl)
        {
            pmDocument* doc = docTempl->CreateDocument();
            wxASSERT (doc != NULL);
            if (doc)
            {
                doc->SetProject(this);
//                doc->SetLoaded(FALSE);
                
                size_t j;
                for (j = 0; j < attributes.GetCount(); j++)
                    doc->RecogniseAttribute(attributes[j]);
                
                docList.Append(doc);
                docHash.Put(id, doc);
            }
        }
    }

    // Recursive load the sub-documents...
    wxString groupname;
    long index;

    bool bResult = cfg.GetFirstGroup(groupname, index);    
    while (bResult)
    {
        wxASSERT(!groupname.IsEmpty());
        cfg.SetPath(groupname);

        if (!OpenIndex(docList, docHash, cfg))
            return FALSE;

        cfg.SetPath(wxT(".."));
        bResult = cfg.GetNextGroup(groupname, index);
    }

    return TRUE;
}


bool pmProject::SaveModified(bool prompt)
{
    if (IsModified())
    {
        if (!prompt)
        {
            return Save();
        }

        wxString filename(GetFilename());
        wxString prompt;
        prompt.Printf(_("Do you want to save changes to %s?"),
                  (const wxChar *)filename);
        int res = pmGetProjectManager().MsgBox(prompt, pmGetProjectManager().GetAppTitle(),
                           wxYES_NO|wxCANCEL|wxICON_QUESTION,
                           wxTheApp->GetTopWindow());
        if (res == wxNO)
        {
            SetModified(FALSE);

            // Trashing the project, so remove related clipboard data
            pmGetProjectManager().ClearClipboardIfFromProject(this);

            RemoveAddedFiles();
            ClearAddList();

            // Forget about deleting the files for the notes we have removed
            // since last saving
            ClearDeleteList();

            return TRUE;
        }
        else if (res == wxYES)
            return Save();
        else if (res == wxCANCEL)
            return FALSE;
        return FALSE;
    }
    else
        return TRUE;
}

bool pmProject::Save()
{
    if (IsProjectNamed())
        return SaveIndex(GetFilename());
    else
    {
        wxString projectName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECT);
        wxString projectNameUpper = projectName;
        projectNameUpper[0] = wxToupper(projectName[0]);
        
        wxString wildcard = wxT("*.") + pmGetProjectManager().GetProjectExtension();
        wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save ") + projectNameUpper, wxPathOnly(GetFilename()), wxFileNameFromPath(GetFilename()),
            wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            if (SaveIndex(dialog.GetPath()))
            {
                SetFilename(dialog.GetPath());
                return TRUE;
            }
            else
                return FALSE;
        }
        return FALSE;
    }
}

bool pmProject::SaveAs()
{
    wxString wildcard = wxT("*.") + pmGetProjectManager().GetProjectExtension();
    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save As"), wxPathOnly(GetFilename()), wxFileNameFromPath(GetFilename()),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    wxString oldFolder(GetProjectFolder());

    if (dialog.ShowModal() == wxID_OK)
    {
        bool success = FALSE;
        success = SaveIndex(dialog.GetPath());
        if (success)
        {
            SetFilename(dialog.GetPath());
            wxString newFolder = GetProjectFolder();

            success = SaveDocumentsAs(this->GetProjectRootNode(), oldFolder, newFolder);
        }
        RefreshProjectTitle();
        if (!success)
        {
            wxString projectName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECT);
            pmGetProjectManager().MsgBox(wxString::Format(_("Sorry, there was a problem saving the %s to this location."), (const wxChar*) projectName),
                _("Save As"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return FALSE;
        }
        else
        {
            pmGetProjectManager().GetFileHistory().AddFileToHistory(dialog.GetPath());
            return TRUE;
        }
    }
    return FALSE;
}

// Returns FALSE only if the user vetoed the close.
bool pmProject::Close()
{
    // Give modules a chance to do something
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectClosePre(this))
            return FALSE;
    }

    if (!SaveDocuments())
        return FALSE;

    if (SaveModified())
    {
        ClearAllViews();
        ClearAllDocuments();
        ClearAllData();
        
        m_projectRootNode->DeleteDocument(pmDELETE_DOC_FORCE);
        m_projectRootNode = (pmRootDocument*) NULL;

        m_dataRootNode->DeleteDocument(pmDELETE_DOC_FORCE);
        m_dataRootNode = (pmDataDocument*) NULL;

        SetProjectNamed(FALSE);

        // Give modules a chance to do something
        for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectClosePost(this))
                return FALSE;
        }
        delete this;

        return TRUE;
    }
    else
        return FALSE;
}

// Save document content. If force, save unmodified documents,
// otherwise just save any modified documents.
bool pmProject::SaveDocuments(bool force)
{
    return SaveDocuments(GetProjectRootNode(), force);
}

bool pmProject::SaveDocuments(pmDocument* doc, bool force)
{
    if (doc->IsModified() || force)
    {
        if (!doc->Save())
            return FALSE;

        doc->SetModified(FALSE);
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        if (!SaveDocuments(child, force))
            return FALSE;

        node = node->GetNext();
    }

    return TRUE;
}

bool pmProject::SaveDocumentsAs(pmDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
    if (!doc->SaveAs(oldFolder, newFolder))
        return FALSE;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        if (!SaveDocumentsAs(child, oldFolder, newFolder))
            return FALSE;

        node = node->GetNext();
    }

    return TRUE;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
bool pmProject::EnumerateAttributes(pmVariantArray& attributes)
{
    attributes.Add(wxVariant(m_currentId, wxT("name_counter")));
    attributes.Add(wxVariant(m_htmlPath, wxT("html_path")));
    attributes.Add(wxVariant(m_title, wxT("title")));
    attributes.Add(wxVariant(m_author, wxT("author")));
    attributes.Add(wxVariant(m_description, wxT("description")));
    attributes.Add(wxVariant((long) GetCount(), wxT("doc_count")));

    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->ProjectEnumerateAttributes(this, attributes);
    }

    return TRUE;
}

/// Recognise an attribute read from the index file.
bool pmProject::RecogniseAttribute(const wxVariant& attribute)
{
    wxString name(attribute.GetName());
    if (name == wxT("doc_count"))
    {
        // Not stored; recognised in the calling function.
        return TRUE;
    }
    else if (name == wxT("name_counter"))
    {
        m_currentId = attribute.GetLong();
        return TRUE;
    }
    else if (name == wxT("html_path"))
    {
        m_htmlPath = attribute.GetString();
        return TRUE;
    }
    else if (name == wxT("title"))
    {
        m_title = attribute.GetString();
        return TRUE;
    }
    else if (name == wxT("author"))
    {
        m_author = attribute.GetString();
        return TRUE;
    }
    else if (name == wxT("description"))
    {
        m_description = attribute.GetString();
        return TRUE;
    }
    else
    {
        // If any of the modules recognises the attribute,
        // return TRUE
        pmModuleList::Node *node;
        for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (node->GetData()->ProjectRecogniseAttribute(this, attribute))
                return TRUE;
        }
    }

    return FALSE;
}

/// Called to display the project in the tree when first
/// loaded.
bool pmProject::DisplayProject()
{
    // Don't display if not added in the project manager, since we might
    // be opening a project silently to e.g. copy some of its contents.
    if (pmGetProjectManager().ProjectExists(this))
    {
        // Add items to the tree
        pmGetProjectManager().AssociateDocument(GetProjectRootNode(), pmGetProjectManager().GetRootNode());
        
        wxFrame* frame = pmGetProjectManager().GetMainFrame();
        if (frame && pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame))
        {
            pmGetProjectManager().DisplayDocument(GetProjectRootNode(), pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame));
            pmGetProjectManager().GetTreeCtrl()->Expand(GetProjectRootNode()->GetTreeItem());
        }
    }
    
    return TRUE;
}


/// Called to initialize a new project and display
/// it. Calls OnNewProject.
bool pmProject::InitNewProject(const wxString& filename)
{
    SetFilename(filename);
    SetProjectNamed(TRUE);

    if (wxFileExists(filename))
        wxRemoveFile(filename);

    if (!wxDirExists(GetProjectFolder()))
        wxMkdir(GetProjectFolder());

    SetModified(TRUE);

    // Give the modules a chance to do special
    // processing, or veto the project.
    pmModuleList::Node *node;
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectNewPre(this, filename))
            return FALSE;
    }
    
    // Give a chance for special processing
    OnNewProject();

    // Create special documents
    // DEPRECATED - use modules for this.
    CreateSpecialDocuments();

    // Add items to the tree
    pmGetProjectManager().AssociateDocument(GetProjectRootNode(), pmGetProjectManager().GetRootNode());

    wxFrame* frame = pmGetProjectManager().GetMainFrame();
    if (frame && pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame))
        pmGetProjectManager().DisplayDocument(GetProjectRootNode(), pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame));

    if (GetProjectRootNode()->GetChildren().GetCount() > 0)
        pmGetProjectManager().ExpandDocument(pmGetProjectManager().GetTreeCtrl(), GetProjectRootNode());

    // Give the modules a chance to do special
    // processing, or veto the project.
    for ( node = pmModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectNewPost(this, filename))
            return FALSE;
    }
    
    return TRUE;
}

// Override to create an object derived from pmProjectRootNode.
pmDocument* pmProject::CreateRootNode()
{
    return new pmProjectRootNode();
}

// Override to create an object derived from pmDataRootNode.
pmDocument* pmProject::CreateDataRootNode()
{
    return new pmDataDocument();
}

// The full folder path in which documents
// can be placed
wxString pmProject::GetProjectFolder() const
{
    wxString filename = GetFilename();
    wxASSERT_MSG( filename != wxEmptyString, _T("Filename should not be empty in GetProjectFolder"));

    if (pmGetProjectManager().GetSeparateDataFolder())
    {
        pmStripExtension(filename);
        filename += wxT(".dat");
    }
    else
    {
        filename = wxPathOnly(filename);
    }

    return filename;
}

// The full path of a note filename, with folder path prepended
wxString pmProject::GetFullPath(const wxString& filename) const
{
    if (wxIsAbsolutePath(filename))
        return filename;

    wxString path(GetProjectFolder());

    path += wxFILE_SEP_PATH;

    path += filename;

    // Normalize it
    wxFileName fn(path);
    fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_TILDE);
    return fn.GetFullPath();
}

// Generate a suitable filename for a document
wxString pmProject::GenerateDocumentId()
{
    m_currentId ++;
    wxString num;
    num.Printf(_T("%ld"), m_currentId);

    int len = num.Len();

    if (len < 4)
        num.Pad(4 - len, _T('0'), FALSE); // Pad from left

    return num;
}

// Generate id strings e.g. "0001"
wxString pmProject::GenerateHTMLId()
{
    m_currentHTMLId ++;
    wxString num;
    num.Printf(_T("%ld"), m_currentHTMLId);

    int len = num.Len();

    if (len < 4)
        num.Pad(4 - len, _T('0'), FALSE); // Pad from left

    return num;
}

// Generate a suitable filename for a document
wxString pmProject::GenerateDocumentFilename(const wxString& root, const wxString& ext)
{
    wxString str;
    wxString num;

    do
    {
        num = GenerateDocumentId();
        str = GetProjectFolder();
        str += wxFILE_SEP_PATH;
        str += root;
        str += num;
        str += _T(".");
        str += ext;
    }
    while (wxFileExists(str)) ;

    return wxFileNameFromPath(str);
}

// Generate a suitable HTML filename for a file
wxString pmProject::GenerateHTMLFilename(const wxString& root, const wxString& ext)
{
    return root + GenerateHTMLId() + wxString(_T(".")) + ext;
}

// Get name (at present by stripping extension and path from the filename)
wxString pmProject::GetProjectName() const
{
    if (!m_title.IsEmpty())
        return m_title;
    else
    {
        wxString title = GetFilename();
        title = wxFileNameFromPath(title);
        pmStripExtension(title);
        return title;
    }
}

// Add to add/delete lists
void pmProject::AppendToAddList(const wxString& filename)
{
    m_addList.Add(filename);
}

void pmProject::AppendToDeleteList(const wxString& filename)
{
#ifdef __WXMSW__
    // Case insensitivity
    m_deleteList.Add(filename.Lower());
#else
    m_deleteList.Add(filename);
#endif
}

/// Remove from the list, e.g. because we explicitly
/// added the same file as we deleted previously.
void pmProject::RemoveFromDeleteList(const wxString& filename)
{
#ifdef __WXMSW__
    // Case insensitivity
    m_deleteList.Delete(filename.Lower());
#else
    m_deleteList.Delete(filename);
#endif
}

void pmProject::ClearAddList()
{
    m_addList.Clear();
}

void pmProject::ClearDeleteList()
{
    m_deleteList.Clear();
}

// Remove files added in this session (called if closed without
// saving the project file)
void pmProject::RemoveAddedFiles()
{
    int i;
    int n = m_addList.GetCount();
    for (i = 0; i < n; i++)
    {
        if (wxFileExists(m_addList[i]))
            wxRemoveFile(m_addList[i]);
    }
    m_addList.Clear();
}

void pmProject::RemoveDeletedFiles()
{
    int i;
    int n = m_deleteList.GetCount();
    for (i = 0; i < n; i++)
    {
        if (wxFileExists(m_deleteList[i]))
            wxRemoveFile(m_deleteList[i]);
    }
    m_deleteList.Clear();
}

void pmProject::AddView(pmView* view)
{
    pmGetProjectManager().AddView(view);
}

void pmProject::RemoveView(pmView* view)
{
    pmGetProjectManager().RemoveView(view);
}

// Clean the project (delete unnecessary files)
bool pmProject::Clean(const wxArrayString& exceptionExtensions, wxWindow* parent)
{
    wxString projectTerm = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECT);
    wxString projectFolder(GetProjectFolder());
    wxString spec = projectFolder + wxFILE_SEP_PATH /* + GetProjectName() */ + wxT("*.*");

    wxString str(wxFindFirstFile(spec));

    wxArrayString filesToCleanUp;

    wxString filesStr(wxEmptyString);

    while (!str.IsEmpty())
    {
        wxString filename = wxFileNameFromPath(str);

        wxString file, dir, ext;
        wxFileName::SplitPath(filename, & file, & dir, & ext);
        ext.LowerCase();

        if (!FindDocumentForFilename(filename) &&
            !ToBeDeleted(filename) &&
            filename.Find(wxT(".prv.jpg")) == wxNOT_FOUND &&
            exceptionExtensions.Index(ext) == wxNOT_FOUND)
        {
            filesToCleanUp.Add(filename);
            filesStr += filename;
            filesStr += _T(" "); // "\n";
        }

        str = wxFindNextFile();
    }

    wxString title(pmGetProjectManager().GetAppTitle());
    title += wxT(" ");
    title += _("Maintenance");

    wxString projectName = GetProjectName();

    if (filesToCleanUp.GetCount() == 0)
    {
        wxString msg(wxString::Format(_("There were no files to clean up in %s."), projectName.c_str()));
        pmGetProjectManager().MsgBox(msg, title, wxOK|wxICON_INFORMATION, parent);
    }
    else
    {
        wxString msg(wxString::Format(_("Orphan files were found in project %s:"), projectName.c_str()));
        msg += _T("\n\n");
        msg += filesStr;
        msg += wxT("\n\n");
        msg += _("Delete these files (Yes), add to project (No), or do nothing (Cancel)?\nYou will be prompted for which files to delete or add, with a chance to cancel.");
        int ans = pmGetProjectManager().MsgBox(msg, title, wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);

        wxArrayString chosenFiles;

        if (ans != wxCANCEL)
        {
            wxString msg;
            if (ans == wxYES)
                msg = _("Which files do you wish to remove?");
            else
                msg = _("Which files do you wish to recover?");

            wxArrayInt selections;
            size_t i;
            for (i = 0; i < filesToCleanUp.GetCount(); i++)
                selections.Add(i);

            wxMultiChoiceDialog dialog(parent, msg, _("Project Cleanup"), filesToCleanUp);
            if (ans == wxNO)
                dialog.SetSelections(selections);
            if (dialog.ShowModal() == wxID_OK)
            {
                size_t i;
                for (i = 0; i < dialog.GetSelections().GetCount(); i++)
                {
                    chosenFiles.Add(filesToCleanUp[dialog.GetSelections()[i]]);
                }
                
                if (chosenFiles.GetCount() > 0)
                {
                    wxBusyCursor busy;
                    if (ans == wxYES)
                    {
                        int i;
                        for (i = 0; i < (int) chosenFiles.GetCount(); i++)
                        {
                            wxString file(chosenFiles[i]);
                            file = projectFolder + wxString(_T("/")) + file;
                            
                            wxRemoveFile(file);
                        }
                    }
                    else if (ans == wxNO)
                    {
                        if (RecoverFiles(chosenFiles))
                        {
                            pmGetProjectManager().MsgBox(_("See the folder 'Recovered Files' for the recovered files."), title, wxOK|wxICON_INFORMATION, parent);
                            return TRUE;
                        }
                    }
                }
            }
        }
    }

    return TRUE;
}

bool pmProject::Clean(wxWindow* parent)
{
    wxArrayString exceptions;
    return Clean(exceptions, parent);
}

// Find the document for the given filename
pmDocument* pmProject::FindDocumentForFilename(const wxString& filename)
{
    if (m_projectRootNode)
        return FindDocumentForFilename(m_projectRootNode, filename);
    else
        return (pmDocument*) NULL;
}

pmDocument* pmProject::FindDocumentForFilename(pmDocument* doc, const wxString& filename)
{
    if (doc->GetFilename().CmpNoCase(filename) == 0)
        return doc;
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmDocument* found = FindDocumentForFilename(child, filename);
        if (found)
            return found;
        node = node->GetNext();
    }
    return (pmDocument*) NULL;
}

bool pmProject::ToBeDeleted(const wxString& filename) const
{
    int i;
    int n = m_deleteList.GetCount();
    for (i = 0; i < n; i++)
    {
        wxString file(m_deleteList[i]);
        file = wxFileNameFromPath(file);

        if (filename.CmpNoCase(file) == 0)
            return TRUE;
    }

    if (pmGetProjectManager().GetClipboardProject() == this)
    {
        pmDocument* clipDoc = pmGetProjectManager().GetTreeClipboard();
        if (clipDoc && (filename.CmpNoCase(clipDoc->GetFilename()) == 0))
            return TRUE;
    }

    return FALSE;
}

// Find the document with the given title
pmDocument* pmProject::FindDocumentForTitle(const wxString& title, bool recurse)
{
    if (m_projectRootNode)
        return FindDocumentForTitle(0, m_projectRootNode, title, recurse);
    else
        return (pmDocument*) NULL;
}

pmDocument* pmProject::FindDocumentForTitle(int level, pmDocument* doc, const wxString& title, bool recurse)
{
    if (doc->GetName().CmpNoCase(title) == 0)
        return doc;

    if (!recurse && (level == 1))
        return (pmDocument*) NULL;

    int level1 = level + 1;
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmDocument* found = FindDocumentForTitle(level1, child, title, recurse);
        if (found)
            return found;
        node = node->GetNext();
    }
    return (pmDocument*) NULL;
}

// Add the files as children of the given document, creating new notes as
// appropriate.
bool pmProject::AddFilesToDocument(pmDocument* doc, const wxArrayString& files)
{
    wxString projectFolder(GetProjectFolder());
    int n = files.GetCount();
    int i;
    for (i = 0; i < n; i++)
    {
        wxString file(files[i]);
        wxString path(projectFolder + wxFILE_SEP_PATH + file);

        wxString path1, name, ext;
        wxFileName::SplitPath(file, & path1, & name, & ext);

        pmDocument* newDoc = (pmDocument*) NULL;

        // Find document templates that recognises the extension.
        pmDocumentTemplate *docTempl = pmGetProjectManager().FindTemplateByExtension(ext);
        if (docTempl)
            newDoc = docTempl->CreateDocumentForExtension(ext);

        if (newDoc)
        {
            if (newDoc->GetName().IsEmpty())
                newDoc->SetName(wxT("Untitled"));

            newDoc->SetFilename(file);
            doc->AddChild(newDoc);
            newDoc->SetProject(this);
            newDoc->GetCreationDate() = wxDateTime::Now(); // Set creation date to now
            pmGetProjectManager().AssociateDocument(
                pmGetProjectManager().GetTreeCtrl(), newDoc, doc);
        }
    }

    return TRUE;
}

// Recover these files as documents
bool pmProject::RecoverFiles(const wxArrayString& files)
{
    SetModified(TRUE);

    wxASSERT_MSG( (m_projectRootNode != NULL), _T("Project root node must be non-NULL."));
    pmDocument* parent = FindDocumentForTitle(_("Recovered Files"), FALSE);

    if (!parent)
    {
        pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(wxT("text-folder-document"));
        if (docTempl)
        {
            parent = new pmTextFolderDocument(_("Recovered Files"));
            m_projectRootNode->AddChild(parent);
            parent->SetProject(this);
            parent->CreateNewDocument();
        }
        else
            parent = m_projectRootNode;

        pmGetProjectManager().AssociateDocument(pmGetProjectManager().GetTreeCtrl(), parent, m_projectRootNode);
    }

    bool success = AddFilesToDocument(parent, files);
    SetModified(true);
    pmGetProjectManager().GetTreeCtrl()->Expand(parent->GetTreeItem());

    return success;
}

bool pmProject::ExportHTML()
{
    ResetHTMLId();

    if (m_htmlPath == wxEmptyString)
    {
        SetModified(TRUE);
        m_htmlPath = GetProjectFolder();
    }

    // TODO: don't prompt for HTML output path again if
    // HTML options say not to
    wxDirDialog dialog(wxTheApp->GetTopWindow(), _("Please choose an HTML output folder"),
        m_htmlPath);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString path(dialog.GetPath());
        if (path.IsEmpty())
            return FALSE;

        if (m_htmlPath != path)
        {
            SetModified(TRUE);
            m_htmlPath = path;
        }

        if (!wxDirExists(path))
        {
            if (!wxMkdir(path))
            {
                pmGetProjectManager().MsgBox(_("Sorry, could not create this folder."), _("HTML Export Problem"),
                    wxOK|wxICON_EXCLAMATION);
                return FALSE;
            }
        }

        wxBusyCursor busy;

        this->SaveDocuments(); // Save any modified documents

        wxString indexFilename(path + wxFILE_SEP_PATH + _T("index.htm"));
        wxString toolbarFilename(path + wxFILE_SEP_PATH + _T("toolbar.htm"));
        wxString frontFilename(path + wxFILE_SEP_PATH + _T("front.htm"));

        ExportHTMLOutputIndex(indexFilename);
        ExportHTMLOutputFrontPage(frontFilename);

        wxFileOutputStream toolbarStreamF(toolbarFilename);
        wxTextOutputStream toolbarStream(toolbarStreamF);

        ExportHTMLOutputToolbarHeader(toolbarStream);

        ExportHTMLGenerateNotes(m_projectRootNode, toolbarStream, path);
     
        ExportHTMLOutputToolbarFooter(toolbarStream);

        // TODO: this should be implemented by the
        // client app, not here
#if 0
        // Copy the required GIFs to the target directory
        wxString projectIcon(pmGetApp().GetFullAppPath("project.gif"));
        wxString projectIcon2(path + "/project.gif");

        wxString urlIcon(pmGetApp().GetFullAppPath("url.gif"));
        wxString urlIcon2(path + "/url.gif");

        wxString textIcon(pmGetApp().GetFullAppPath("text.gif"));
        wxString textIcon2(path + "/text.gif");

        wxString imageIcon(pmGetApp().GetFullAppPath("image.gif"));
        wxString imageIcon2(path + "/image.gif");

        wxString folderIcon(pmGetApp().GetFullAppPath("folder.gif"));
        wxString folderIcon2(path + "/folder.gif");

        wxString logoIcon(pmGetApp().GetFullAppPath("logo.jpg"));
        wxString logoIcon2(path + "/logo.jpg");

        wxString tbBackground(pmGetApp().GetFullAppPath("tbbkgrnd.gif"));
        wxString tbBackground2(path + "/tbbkgrnd.gif");

        wxCopyFile(projectIcon, projectIcon2);
        wxCopyFile(urlIcon, urlIcon2);
        wxCopyFile(textIcon, textIcon2);
        wxCopyFile(imageIcon, imageIcon2);
        wxCopyFile(folderIcon, folderIcon2);
        wxCopyFile(logoIcon, logoIcon2);
        wxCopyFile(tbBackground, tbBackground2);
#endif

        pmViewHTMLFile(indexFilename);

        return TRUE;
    }
    else
        return FALSE;
}

bool pmProject::ExportHTMLOutputIndex(const wxString& filename)
{
#if wxUSE_UNICODE
    wxString encoding = wxT("utf-8");
#else
    wxString encoding = wxT("iso-8859-1");
#endif

    wxFileOutputStream fstream(filename);
    wxTextOutputStream stream(fstream);

    stream << _T("<HTML>\n");
    stream << _T("<HEAD>\n");
            
    stream << wxT("<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=") << encoding << wxT("\">\n");
    stream << _T("<TITLE>");
    stream << GetProjectName() << _T("</TITLE></HEAD>\n");
    stream << _T("<FRAMESET COLS=\"300,*\">\n");
    stream << _T("<FRAME SRC=\"toolbar.htm\" NAME=\"toolbar\">\n");
    stream << _T("<FRAME SRC=\"front.htm\" NAME=\"mainwindow\">\n");
    stream << _T("</FRAMESET>\n");
    stream << _T("<NOFRAMES>\n");
    stream << _T("<BODY>\n");
    stream << _T("Sorry, you need a browser that supports frames.<P>\n");
    stream << _T("Please click <a href=\"toolbar.htm\">here</a> to view the project index.\n");
    stream << _T("</BODY>\n");
    stream << _T("</NOFRAMES>\n");
    stream << _T("</HTML>\n");
    return TRUE;
}

bool pmProject::ExportHTMLOutputToolbarHeader(wxTextOutputStream& stream)
{
#if wxUSE_UNICODE
    wxString encoding = wxT("utf-8");
#else
    wxString encoding = wxT("iso-8859-1");
#endif
    stream << _T("<HTML>\n");
    stream << _T("<HEAD>\n");
            
    stream << wxT("<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=") << encoding << wxT("\">\n");
    stream << _T("<TITLE>");
    stream << GetProjectName() << _T("</TITLE></HEAD>\n");
    stream << _T("<BODY BACKGROUND=\"tbbkgrnd.gif\" LINK=\"#000000\" VLINK=\"#000000\" ALINK=\"#000000\">\n");
    stream << _T("<TABLE>\n");

    stream << _T("<FONT FACE=\"Arial, Lucida Sans, Helvetica\" SIZE=+1>\n");
    stream << _T("<B><A HREF=\"front.htm\" TARGET=\"mainwindow\" STYLE=\"text-decoration:none;\">")
        << _T("<img src=\"project.gif\" border=0> ")
        << GetProjectName() << _T("</A></B>\n");
    stream << _T("<HR NOSHADE COLOR=\"#000000\">\n");
    stream << _T("</FONT>\n");

    stream << _T("<TR>\n");
    stream << _T("<TD NOWRAP>\n");
    stream << _T("<FONT FACE=\"Arial, Lucida Sans, Helvetica\" SIZE=-2>\n");

    return TRUE;
}

bool pmProject::ExportHTMLOutputToolbarFooter(wxTextOutputStream& stream)
{
    stream << _T("</FONT>\n");
    stream << _T("</TD>\n");
    stream << _T("</TR>\n");
    stream << _T("</TABLE>\n");
    stream << _T("</BODY>\n");
    stream << _T("</HTML>\n");
    return TRUE;
}

bool pmProject::ExportHTMLOutputFrontPage(const wxString& filename)
{
    wxFileOutputStream fstream(filename);
    wxTextOutputStream stream(fstream);

#if wxUSE_UNICODE
    wxString encoding = wxT("utf-8");
#else
    wxString encoding = wxT("iso-8859-1");
#endif
    stream << _T("<HTML>\n");
    stream << _T("<HEAD>\n");
            
    stream << wxT("<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=") << encoding << wxT("\">\n");
    stream << _T("<TITLE>");
    stream << GetProjectName() << _T("</TITLE></HEAD>\n");

    stream << _T("<BODY>\n");
    stream << _T("<FONT FACE=\"Arial, Lucida Sans, Helvetica\">\n");
    stream << _T("<IMG SRC=\"logo.jpg\" ALIGN=RIGHT>\n");
    stream << _T("<H3>") << GetProjectName() << _T("</H3>\n\n");

    stream << _("Generated by ") << pmGetProjectManager().GetAppTitle() << _T(", ") << wxString(wxNow()) << _T("<p>\n");
    stream << _T("<a href=\"") << pmGetProjectManager().GetAppURL() << _T("\" target=_new>") << pmGetProjectManager().GetAppURL() << _T("</a><P>\n\n");
//    stream << _T("<HR NOSHADE COLOR=\"#000000\">\n");

    stream << _T("</FONT></BODY></HTML>\n");

    return TRUE;
}

void pmProject::ExportHTMLGenerateNotes(pmDocument* doc, wxTextOutputStream& toolbarStream,
                                        const wxString& path)
{
    if (!doc->IsKindOf(CLASSINFO(pmProjectRootNode)))
    {
        wxString filename(GenerateHTMLFilename(_T("note"), _T("htm")));
        wxString fullPath(path + wxString(_T("/")) + filename);
        
        wxFileOutputStream* fstream = new wxFileOutputStream(fullPath);
        m_currentHTMLNoteFilename = fullPath;

        {
            wxTextOutputStream stream(*fstream);
            
            doc->GenerateHTMLHeader(stream);
            doc->GenerateHTMLBody(stream);
            doc->GenerateHTMLFooter(stream);
        }
        delete fstream;
/*        
        if (doc->GetParent())
        {
            toolbarStream << _T("<li>");
        }
*/
        wxString iconName = doc->GetSmallHTMLIconName();

        toolbarStream << _T("<a href=\"") << filename << _T("\") target=\"mainwindow\"  STYLE=\"text-decoration:none;\" TITLE=\"") << doc->GetName() << _T("\">");
        toolbarStream << _T("<img src=\"") << iconName << _T("\" border=0> ");
        toolbarStream << doc->GetName() << _T("</a><BR>\n");
    }

    if (doc->GetChildren().GetCount() > 0)
    {
        toolbarStream << _T("<dl>\n");
        wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
        while (node)
        {
            pmDocument* childDoc = (pmDocument*) node->GetData();

            ExportHTMLGenerateNotes(childDoc, toolbarStream, path);

            node = node->GetNext();
        }
        toolbarStream << _T("</dl>\n");
    }
}

// Count the number of documents in this project
int pmProject::GetCount()
{
    int count = 0;
    CountDocuments(GetDataRootNode(), count);
    CountDocuments(GetProjectRootNode(), count);

    return count;
}

void pmProject::CountDocuments(pmDocument* doc, int& count)
{
    count ++;
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        
        CountDocuments(childDoc, count);
        
        node = node->GetNext();
    }
}

// Add special initialisation when project is first created
bool pmProject::CreateSpecialDocuments()
{
    return TRUE;
}

/// Refresh the project title shown in the tree.
void pmProject::RefreshProjectTitle()
{
    pmDocument* rootDoc = GetProjectRootNode();

    wxString title(rootDoc->GetEffectiveName());

    // Will be done by RefreshHeader
    pmGetProjectManager().GetTreeCtrl()->SetItemText(rootDoc->GetTreeItem(), GetProjectName());

    if (rootDoc->GetListItem() > -1)
    {
        wxListItem info;
        info.m_text = title;
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
        info.m_itemId = rootDoc->GetListItem();
        info.m_col = 0;
        info.m_image = pmGetProjectManager().FindIconIndex(rootDoc->GetIconName());
        info.m_data = (long) 0;
        
        pmGetProjectManager().GetListCtrl()->SetItem(info);
    }
    if (rootDoc->GetView())
    {
        rootDoc->GetView()->RefreshHeader();
        if (!rootDoc->GetView()->GetDocked())
        {
            if (pmGetProjectManager().GetAutoSetFrameTitle())
                rootDoc->GetView()->GetUndockedFrame()->SetTitle(pmGetProjectManager().GetFrameTitle(rootDoc));
        }
        else
        {
            if (pmGetProjectManager().GetAutoSetFrameTitle())
                ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(pmGetProjectManager().GetFrameTitle(rootDoc));
        }
    }
}

void pmProject::AssignUniqueIdentifiers()
{
    int id = 0;
    AssignUniqueIdentifiers(GetProjectRootNode(), id);
}

/// Generate unique identifiers for all documents
void pmProject::AssignUniqueIdentifiers(pmDocument* doc, int& id)
{
    if (!doc)
        doc = GetProjectRootNode();

    doc->SetId(id);
    id ++;

    wxNode* node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        AssignUniqueIdentifiers(child, id);
        node = node->GetNext();
    }
}

wxConfigBase *pmProject::CreatProjectConfig(const wxString& filename)
{
    return new pmXMLConfig(wxTheApp->GetAppName(), wxTheApp->GetVendorName(), filename);
}

#if pmSUPPORT_OLD_FORMAT // Convert methoded.

#include "wx/arrimpl.cpp"
WX_DECLARE_OBJARRAY(pmVariantArray, pmVariantArrayArray);
WX_DECLARE_OBJARRAY(long, pmLongArray);
WX_DEFINE_OBJARRAY(pmVariantArrayArray);
WX_DEFINE_OBJARRAY(pmLongArray);

bool pmProject::ConvertOldProjectFile(const wxString& oldfilename, const wxString& newfilename)
{
    if (!wxFileExists(oldfilename))
        return FALSE;

    wxFileInputStream stream(oldfilename);
    pmDataInputStream dataStream(stream);
    
    if (!stream.Ok())
        return FALSE;

    wxConfigBase *cfg = CreatProjectConfig(newfilename);

    if (!cfg)
        return FALSE;
    
    cfg->SetExpandEnvVars(false);
    
    // Save the header info
    cfg->Write(wxT("/Header/FileVersion"), CFGVER);
    cfg->Write(wxT("/Header/AppName"), wxTheApp->GetAppName());
    cfg->Write(wxT("/Header/VendorName"), wxTheApp->GetVendorName());
    cfg->Write(wxT("/Header/FileType"), wxT("Project File"));

    // Read the header info
    wxString symbol;
    dataStream >> symbol;

    // Set our self in the symbol section.
    cfg->SetPath(symbol);
    
    wxVariant projectAttr;
    long docCount = 0;

    bool isUnicodeFile = false;

    // Get project properties and save.
    while (pmReadAttributeValue(projectAttr, dataStream, isUnicodeFile))
    {
        pmSaveAttributeValue(projectAttr, *cfg);

        wxString name(projectAttr.GetName());
        if (name == wxT("doc_count"))
            docCount = projectAttr.GetLong();
    }

    // Put all project files in a flat array
    pmVariantArrayArray fullattributes;
    pmLongArray parents;
    pmLongArray ids;

    size_t i;
    for (i = 0; i < (size_t) docCount; i++)
    {  
        long parent = 0;
        long id = 0;
        wxVariant attr;
        pmVariantArray attributes;

        while (pmReadAttributeValue(attr, dataStream, isUnicodeFile))
        {           
            wxString name(attr.GetName());
            if (name == wxT("parent"))
                parent = attr.GetLong();
            if (name == wxT("id"))
                id = attr.GetLong();

            attributes.Add(attr);
        }

        fullattributes.Add(attributes);
        parents.Add(parent);
        ids.Add(id);
    }

    // Transform the flat attrib. array into a hierarchical structure...
    for (i = 0; i < (size_t)docCount; i++)
    {  
        const pmVariantArray &attributes = fullattributes[i];
        size_t level = 0;
        size_t t = i;

        while (parents[t] != 0)
        {
            level++;
            long parent = parents[t];

            for (t = 0; t < (size_t)docCount; t++)
            {
                if(ids[t] == parent)
                    break;
            }
        
            cfg->SetPath(wxString::Format(_T("ID%06x"), t));
        }

        level++;
        cfg->SetPath(wxString::Format(_T("ID%06x"), i));
        
        size_t p;
        for (p = 0; p < attributes.GetCount(); p++)
            pmSaveAttributeValue(attributes[p], *cfg);

        for (/* */; level > 0; level--)
            cfg->SetPath(wxT(".."));
    }

    cfg->SetPath(wxT(".."));
    delete cfg;
    return TRUE;
}
#endif

/*!
 * A store for all a project's client data
 */

/// Clear all the data
void pmProjectClientDataStore::Clear()
{
    m_projectClientData.DeleteContents(TRUE);
    m_projectClientData.Clear();
    m_projectClientData.DeleteContents(FALSE);
}

/// Get the data for the class info, if any
wxObject* pmProjectClientDataStore::GetClientData(wxClassInfo* info) const
{
    pmProjectClientData* data = GetClientDataInternal(info);
    if (data)
        return data->GetClientData();
    else
        return NULL;
}

/// Get the data for the class info, if any
pmProjectClientData* pmProjectClientDataStore::GetClientDataInternal(wxClassInfo* info) const
{
    wxObjectList::compatibility_iterator node = m_projectClientData.GetFirst();
    while (node)
    {
        pmProjectClientData* data = (pmProjectClientData*) node->GetData();
        if (data->GetClientClass() == info)
            return data;

        node = node->GetNext();
    }
    return NULL;
}

/// Set the data for the class info
void pmProjectClientDataStore::SetClientData(wxClassInfo* info, wxObject* clientData)
{
    pmProjectClientData* data = GetClientDataInternal(info);
    if (data)
    {
        if (data->GetClientData() != clientData)
            delete data->GetClientData();
        data->SetClientData(clientData);
    }
    else
    {
        m_projectClientData.Append(new pmProjectClientData(clientData, info));
    }
}

/// Destroy the data for the class info
void pmProjectClientDataStore::DestroyClientData(wxClassInfo* info)
{
    pmProjectClientData* data = GetClientDataInternal(info);
    if (data)
    {
        m_projectClientData.DeleteObject(data);
        delete data;
    }
}

#if pmUSE_NEW_XML_IO

///////////////////////// New XML implementation

//-----------------------------------------------------------------------------
//  xml support routines
//-----------------------------------------------------------------------------

bool pmProject::HasParam(wxXmlNode* node, const wxString& param)
{
    return (GetParamNode(node, param) != NULL);
}

wxXmlNode *pmProject::GetParamNode(wxXmlNode* node, const wxString& param)
{
    wxCHECK_MSG(node, NULL, wxT("You can't access node data before it was initialized!"));

    wxXmlNode *n = node->GetChildren();

    while (n)
    {
        if (n->GetType() == wxXML_ELEMENT_NODE && n->GetName() == param)
            return n;
        n = n->GetNext();
    }
    return NULL;
}


wxString pmProject::GetNodeContent(wxXmlNode *node)
{
    wxXmlNode *n = node;
    if (n == NULL) return wxEmptyString;
    n = n->GetChildren();

    while (n)
    {
        if (n->GetType() == wxXML_TEXT_NODE ||
            n->GetType() == wxXML_CDATA_SECTION_NODE)
            return n->GetContent();
        n = n->GetNext();
    }
    return wxEmptyString;
}


wxString pmProject::GetParamValue(wxXmlNode *node, const wxString& param)
{
    if (param.empty())
        return GetNodeContent(node);
    else
        return GetNodeContent(GetParamNode(node, param));
}

wxString pmProject::GetText(wxXmlNode *node, const wxString& param, bool WXUNUSED(translate))
{
    wxXmlNode *parNode = GetParamNode(node, param);
    if (!parNode)
        parNode = node;
    wxString str1(GetNodeContent(parNode));
    return str1;
}

// For use with earlier versions of wxWidgets
#ifndef WXUNUSED_IN_UNICODE
#if wxUSE_UNICODE
#define WXUNUSED_IN_UNICODE(x) WXUNUSED(x)
#else
#define WXUNUSED_IN_UNICODE(x) x
#endif
#endif

#define pmNEWLINE wxT("\n")

// write string to output:
inline static void OutputString(wxOutputStream& stream, const wxString& str,
                                wxMBConv *WXUNUSED_IN_UNICODE(convMem) = NULL, wxMBConv *convFile = NULL)
{
    if (str.empty()) return;

    wxString str1;

#if defined(__WXMSW__)
    if (str.Find(wxT('\n')) != wxNOT_FOUND)
    {
        wxString out;
        size_t len = str.Length();
        out.reserve(len);
        
        for ( size_t i = 0; i < len; i++ )
        {
            const wxChar c = str[i];
            if ( c == wxT('\n') )
            {
#ifdef __WXMSW__
                out << _T("\r\n");
#endif
                // don't treat '\n' specially
            }
            else
                out << c;
        }

        str1 = out;
    }
    else
#endif
        str1 = str;
        
#if wxUSE_UNICODE
    if (convFile)
    {
        const wxWX2MBbuf buf(str1.mb_str(*convFile));
        if (buf)
            stream.Write((const char*)buf, strlen((const char*)buf));
        else
            wxLogError(_("Problem converting string, please check encoding settings."));
    }
    else
    {
        const wxWX2MBbuf buf(str1.mb_str(wxConvUTF8));
        if (buf)
            stream.Write((const char*)buf, strlen((const char*)buf));
        else
            wxLogError(_("Problem converting string, please check encoding settings."));
    }
#else
    if ( convFile == NULL )
        stream.Write(str1.mb_str(), str1.Len());
    else
    {
        wxString str2(str1.wc_str(*convMem), *convFile);
        stream.Write(str2.mb_str(), str2.Len());
    }
#endif
}

// Same as above, but create entities first.
// Translates '<' to "&lt;", '>' to "&gt;" and '&' to "&amp;"
static void OutputStringEnt(wxOutputStream& stream, const wxString& str,
                            wxMBConv *convMem = NULL, wxMBConv *convFile = NULL)
{
    size_t i, last, len;
    wxChar c;

    len = str.Len();
    last = 0;
    for (i = 0; i < len; i++)
    {
        c = str.GetChar(i);

        // Original code excluded "&amp;" but we _do_ want to convert
        // the ampersand beginning &amp; because otherwise when read in,
        // the original "&amp;" becomes "&".

        if (c == wxT('<') || c == wxT('>') || c == wxT('"') ||
            (c == wxT('&') /* && (str.Mid(i+1, 4) != wxT("amp;")) */ ))
        {
            OutputString(stream, str.Mid(last, i - last), convMem, convFile);
            switch (c)
            {
            case wxT('<'):
                OutputString(stream, wxT("&lt;"), NULL, NULL);
                break;
            case wxT('>'):
                OutputString(stream, wxT("&gt;"), NULL, NULL);
                break;
            case wxT('&'):
                OutputString(stream, wxT("&amp;"), NULL, NULL);
                break;
            case wxT('"'):
                OutputString(stream, wxT("&quot;"), NULL, NULL);
                break;
            default: break;
            }
            last = i + 1;
        }
    }
    OutputString(stream, str.Mid(last, i - last), convMem, convFile);
}

inline static void OutputIndentation(wxOutputStream& stream, int indent)
{
    wxString str = wxT("\n");
    for (int i = 0; i < indent; i++)
        str << wxT(' ') << wxT(' ');
    OutputString(stream, str, NULL, NULL);
}

#define IMPROVE_XML_EFFICIENCY 0

#if IMPROVE_XML_EFFICIENCY
inline static void OutputIndentation(wxString& str, int indent)
{
    str += wxT("\n");
    for (int i = 0; i < indent; i++)
        str << wxT(' ') << wxT(' ');
}

// Translates '<' to "&lt;", '>' to "&gt;" and '&' to "&amp;"
static void TranslateStringEnt(wxString& str)
{
    wxString buf;
    size_t i, last, len;
    wxChar c;
    bool changed = false;

    len = str.Len();
    last = 0;
    for (i = 0; i < len; i++)
    {
        c = str.GetChar(i);

        // Original code excluded "&amp;" but we _do_ want to convert
        // the ampersand beginning &amp; because otherwise when read in,
        // the original "&amp;" becomes "&".

        if (c == wxT('<') || c == wxT('>') || c == wxT('"') ||
            (c == wxT('&') /* && (str.Mid(i+1, 4) != wxT("amp;")) */ ))
        {
            buf += str.Mid(last, i - last);
            switch (c)
            {
            case wxT('<'):
                buf += wxT("&lt;");
                changed = true;
                break;
            case wxT('>'):
                buf += wxT("&gt;");
                changed = true;
                break;
            case wxT('&'):
                buf += wxT("&amp;");
                changed = true;
                break;
            case wxT('"'):
                buf += wxT("&quot;");
                changed = true;
                break;
            default: break;
            }
            last = i + 1;
        }
    }

    if (changed)
    {
        buf += str.Mid(last, i - last);
        str = buf;
    }
}
#endif

bool pmProject::SaveIndexXML(const wxString& filename)
{
    wxFileOutputStream fileStream(filename);

    if (!fileStream.IsOk())
        return false;

    wxBufferedOutputStream stream(fileStream);

    wxString version(wxT("1.0") ) ;

    bool deleteConvFile = false;
    wxString fileEncoding;
    wxMBConv* convFile = NULL;

#if wxUSE_UNICODE
    fileEncoding = wxT("UTF-8");
    convFile = & wxConvUTF8;
#else
    fileEncoding = wxT("ISO-8859-1");
    convFile = & wxConvISO8859_1;
#endif

    if (!m_xmlEncoding.IsEmpty() && m_xmlEncoding.Lower() != fileEncoding.Lower())
    {
        if (m_xmlEncoding == wxT("<System>"))
        {
#if wxUSE_UNICODE
            fileEncoding = wxT("UTF-8");
#else
            fileEncoding = wxLocale::GetSystemEncodingName();
#endif
        }
        else
        {
            fileEncoding = m_xmlEncoding;
        }

        // GetSystemEncodingName may not have returned a name
        if (fileEncoding.IsEmpty())
#if wxUSE_UNICODE
            fileEncoding = wxT("UTF-8");
#else
            fileEncoding = wxT("ISO-8859-1");
#endif
        convFile = new wxCSConv(fileEncoding);
        deleteConvFile = true;
    }

#if !wxUSE_UNICODE
    wxMBConv* convMem = wxConvCurrent;
#else
    wxMBConv* convMem = NULL;
#endif

    wxString s ;
    s.Printf(wxT("<?xml version=\"%s\" encoding=\"%s\"?>%s"),
        version.c_str(), fileEncoding.c_str(), pmNEWLINE);
    OutputString(stream, s, NULL, NULL);
    OutputString(stream, wxT("<anthemion-project version=\"1.0.0.0\" xmlns=\"http://www.anthemion.co.uk\">") , NULL, NULL);

    int level = 1;
    WriteXMLProjectAttributes(stream, convMem, convFile, level);

    // Write data (documents, but not visible to the user)

    OutputIndentation(stream, level);
    OutputString(stream, wxT("<data>"), convMem, convFile);
    
    WriteXMLDocuments(stream, convMem, convFile, GetDataRootNode(), level+1);

    OutputIndentation(stream, level);
    OutputString(stream, wxT("</data>"), convMem, convFile);
    OutputString(stream, pmNEWLINE, NULL, NULL);
    
    // Write documents

    OutputIndentation(stream, level);
    OutputString(stream, wxT("<documents>"), convMem, convFile);
    
    WriteXMLDocuments(stream, convMem, convFile, GetProjectRootNode(), level+1);

    OutputIndentation(stream, level);
    OutputString(stream, wxT("</documents>"), convMem, convFile);
    OutputString(stream, pmNEWLINE, NULL, NULL);
    
    OutputString(stream, pmNEWLINE, NULL, NULL);
    OutputString(stream, wxT("</anthemion-project>") , NULL, NULL);
    OutputString(stream, pmNEWLINE, NULL, NULL);

    if (deleteConvFile)
        delete convFile;

#if defined(__WXMAC__) && !wxCHECK_VERSION(2,9,0)
    wxFileName fn(filename) ;
    fn.MacSetDefaultTypeAndCreator() ;
#endif

    return true;
}

bool pmProject::WriteXMLProjectAttributes(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, int level)
{
    OutputIndentation(stream, level);
    OutputString(stream, wxT("<header>"), convMem, convFile);
    
    pmVariantArray projectAttributes;
    EnumerateAttributes(projectAttributes);

    projectAttributes.Sort(pmCompareVariants);

    // We don't need doc_count when writing XML
    size_t i;
    for (i = 0; i < projectAttributes.GetCount(); i++)
    {
        if (projectAttributes[i].GetName() == wxT("doc_count"))
        {
            projectAttributes.RemoveAt(i);
            break;
        }
    }

    size_t p;
    for (p = 0; p < projectAttributes.GetCount(); p++)
    {
        WriteXMLAttribute(stream, convMem, convFile, projectAttributes[p], level+1);
    }

    OutputIndentation(stream, level);
    OutputString(stream, wxT("</header>"), convMem, convFile);
    
    return true;
}

/// Recursively export an object
bool pmProject::WriteXMLDocuments(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, pmDocument* doc, int indent)
{
    OutputIndentation(stream, indent);
    OutputString(stream, wxT("<document>"), convMem, convFile);
    
#if IMPROVE_XML_EFFICIENCY
    static wxString str;
    static bool init = false;
    if (!init)
    {
        init = true;
        str.Alloc(2000);
    }
    str.Empty();

    pmVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    // Remove "parent" tag: should not be used when saving XML.
    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
    {
        if (attributes[i].GetName() != wxT("parent"))
        {
            OutputIndentation(str, indent+1);
            const wxVariant& variant = attributes[i];

            const wxString& attributeName = variant.GetName();
            wxString value = variant.GetString(); // converts to string automatically
            const wxString& typeName = variant.GetType();

            str << wxT("<") << typeName << wxT(" name=\"") << attributeName << wxT("\">");

            // Always quote strings, because they may contain whitespace or quotation marks
            if (typeName == wxT("string"))
            {
                str << wxT("\"");
                TranslateStringEnt(value);
                str << value;
                str << wxT("\"");
            }
            else
            {
                TranslateStringEnt(value);
                str << value;
            }

            str << wxString(wxT("</")) << typeName << wxT(">");
        }
    }

    OutputString(stream, str, convMem, convFile);

#else
    pmVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    // Remove "parent" tag: should not be used when saving XML.
    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
    {
        if (attributes[i].GetName() != wxT("parent"))
            WriteXMLAttribute(stream, convMem, convFile, attributes[i], indent+1);
    }
#endif

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        
        WriteXMLDocuments(stream, convMem, convFile, childDoc, indent+1);
        
        node = node->GetNext();
    }

    OutputIndentation(stream, indent);
    OutputString(stream, wxT("</document>"), convMem, convFile);

    return true;
}

static inline bool IsWhiteSpace(wxChar ch)
{
    return ch == wxT(' ') || ch == wxT('\n') || ch == wxT('\r') || ch == wxT('\t');
}

bool pmProject::WriteXMLAttribute(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, const wxVariant& variant, int level)
{
#if IMPROVE_XML_EFFICIENCY
    wxString str;
    str.Alloc(120);

    OutputIndentation(str, level);

    const wxString& attributeName = variant.GetName();
    wxString value = variant.GetString(); // converts to string automatically
    const wxString& typeName = variant.GetType();

    str << wxT("<") << typeName << wxT(" name=\"") << attributeName << wxT("\">");

    // Always quote strings, because they may contain whitespace or quotation marks
    if (typeName == wxT("string"))
    {
        str << wxT("\"");
        TranslateStringEnt(value);
        str << value;
        str << wxT("\"");
    }
    else
    {
        TranslateStringEnt(value);
        str << value;
    }

    str << wxString(wxT("</")) << typeName << wxT(">");
    OutputString(stream, str, convMem, convFile);
#else
    OutputIndentation(stream, level);

    wxString attributeName = variant.GetName();
    wxString value = variant.GetString(); // converts to string automatically
    wxString typeName = variant.GetType();

    OutputString(stream, wxString(wxT("<")) << typeName << wxT(" name=\"") << attributeName << wxT("\">"), convMem, convFile);

    // Always quote strings, because they may contain whitespace or quotation marks
    if (typeName == wxT("string"))
    {
        OutputString(stream, wxT("\""), convMem, convFile);
        OutputStringEnt(stream, value, convMem, convFile);
        OutputString(stream, wxT("\""), convMem, convFile);
    }
    else
        OutputStringEnt(stream, value, convMem, convFile);

    OutputString(stream, wxString(wxT("</")) << typeName << wxT(">"), convMem, convFile);
#endif
    return true;    
}

bool pmProject::OpenIndexXML(const wxString& filename)
{
    wxFFileInputStream fileStream(filename);
    if (!fileStream.IsOk())
        return false;

    wxBufferedInputStream stream(fileStream);

    wxXmlDocument* xmlDoc = new wxXmlDocument;
    bool success = true;

    // This is the encoding to convert to (memory encoding rather than file encoding)
    wxString encoding(wxT("UTF-8"));

#if !wxUSE_UNICODE && wxUSE_INTL
    encoding = wxLocale::GetSystemEncodingName();
#endif

    if (!xmlDoc->Load(stream, encoding))
    {
        success = false;
    }
    else
    {
        if (xmlDoc->GetRoot() && xmlDoc->GetRoot()->GetType() == wxXML_ELEMENT_NODE && xmlDoc->GetRoot()->GetName() == wxT("anthemion-project"))
        {
            wxXmlNode* child = xmlDoc->GetRoot()->GetChildren();
            while (child)
            {
                if (child->GetType() == wxXML_ELEMENT_NODE)
                {
                    wxString name = child->GetName();
                    if (name == wxT("header"))
                    {
                        // Import project attributes
                        ReadXMLProjectAttributes(child);
                    }
                    else if (name == wxT("data"))
                    {
                        // Import data
                        // Should be one child, which is the root
                        wxXmlNode* rootNode = child->GetChildren();
                        if (rootNode)
                        {
                            success = ReadXMLDocuments(rootNode, NULL, true);
                        }
                    }
                    else if (name == wxT("documents"))
                    {
                        // Import documents
                        // Should be one child, which is the root
                        wxXmlNode* rootNode = child->GetChildren();
                        if (rootNode)
                        {
                            success = ReadXMLDocuments(rootNode, NULL, false);
                        }
                    }
                }

                child = child->GetNext();
            }
        }
        else
        {
            success = false;
        }
    }

    delete xmlDoc;

    return success;
}

bool pmProject::ReadXMLProjectAttributes(wxXmlNode* node)
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxVariant variant;
        if (ReadXMLAttribute(child, variant))
        {
            RecogniseAttribute(variant);
        }

        child = child->GetNext();
    }

    return true;
}

bool pmProject::ReadXMLDocuments(wxXmlNode* node, pmDocument* parent, bool isData)
{
    wxString typeName, title, dateStr, filename;
    pmVariantArray attributes;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (child->GetName() != wxT("document"))
        {
            wxVariant variant;
            if (ReadXMLAttribute(child, variant))
            {
                if (variant.GetName() == wxT("title"))
                    title = variant.GetString();
                else if (variant.GetName() == wxT("type"))
                {
                    typeName = variant.GetString();
                    
                    // Compatibility
                    if (typeName == wxT("folder-document"))
                    {
                        typeName = wxT("text-folder-document");
                        variant = typeName;
                    }
                }
                else if (variant.GetName() == wxT("filename"))
                {
                    filename = variant.GetString();
                }

                attributes.Add(variant);
            }
        }
        
        child = child->GetNext();
    }

    if (!typeName.IsEmpty())
    {
        // Create the document
        pmDocument* doc = NULL;

        if (!parent)
        {
            // We don't want to create an object for the top-level data or document node
            // since it's already in the project
            if (isData)
                doc = GetDataRootNode();
            else
                doc = GetProjectRootNode();
            doc->SetName(title);
        }
        else
        {
            pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(typeName);
            wxASSERT( docTempl != NULL );
            
            if (docTempl)
            {
                doc = docTempl->CreateDocument();
                wxASSERT (doc != NULL);
                if (doc)
                {
                    doc->SetProject(this);
                    
                    size_t j;
                    for (j = 0; j < attributes.GetCount(); j++)
                        doc->RecogniseAttribute(attributes[j]);

                    parent->GetChildren().Append(doc);
                    doc->SetParent(parent);
                }
            }
        }

        if (doc)
        {
            
            // Now parse all children
            child = node->GetChildren();
            while (child)
            {
                if (child->GetName() == wxT("document"))
                {
                    ReadXMLDocuments(child, doc, isData);
                }
                
                child = child->GetNext();
            }
        }
    }

    return true;
}

bool pmProject::ReadXMLAttribute(wxXmlNode* node, wxVariant& variant)
{
    wxString name = node->GetName();
    wxString attrName = node->GetAttribute(wxT("name"), wxEmptyString);
    wxString text;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if (child->GetType() == wxXML_TEXT_NODE ||
            child->GetType() == wxXML_CDATA_SECTION_NODE)
        {
            wxString text2 = child->GetContent();
            
            // Strip whitespace from end
            if (text2.Length() > 0 && text2[text2.Length()-1] == wxT('\n'))
                text2 = text2.Mid(0, text2.Length()-1);
            
            if (text2.Length() > 0 && text2[0] == wxT('"'))
                text2 = text2.Mid(1);
            if (text2.Length() > 0 && text2[text2.Length()-1] == wxT('"'))
                text2 = text2.Mid(0, text2.Length() - 1);
#if 0            
            // TODO: further entity translation
            text2.Replace(wxT("&lt;"), wxT("<"));
            text2.Replace(wxT("&gt;"), wxT(">"));
            text2.Replace(wxT("&amp;"), wxT("&"));
            text2.Replace(wxT("&quot;"), wxT("\""));
#endif
            text += text2;
        }
        child = child->GetNext();
    }
    
    if (name == wxT("string"))
    {
        variant = wxVariant(text, attrName);
    }
    else if (name == wxT("bool"))
    {
        variant = wxVariant(wxAtoi(text) != 0, attrName);
    }
    else if (name == wxT("double"))
    {
        variant = wxVariant((double) wxAtof(text), attrName);
    }
    else if (name == wxT("long"))
    {
        variant = wxVariant(wxAtol(text), attrName);
    }
    else
    {
        wxFAIL_MSG(wxT("Unrecognised type."));
        return false;
    }

    return true;
}

#endif
    // pmUSE_NEW_XML_IO

static void InvalidateAllIds(pmDocument* doc)
{
    doc->SetTreeItem(wxTreeItemId());
    wxList children;
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        InvalidateAllIds(child);
        node = node->GetNext();
    }
}

/// Sort by title
bool pmProject::SortByTitle(pmDocument* parentDoc, bool includeFolders)
{
    if (parentDoc->GetChildren().GetCount() == 0)
        return false;

    wxList children;
    wxObjectList::compatibility_iterator node = parentDoc->GetChildren().GetFirst();
    while (node)
    {
        wxObjectList::compatibility_iterator next = node->GetNext();
        pmDocument* child = (pmDocument*) node->GetData();

        if (includeFolders || !child->IsFolder())
        {
            children.Append(child);
            parentDoc->GetChildren().DeleteObject(child);

            if (child->GetTreeItem().IsOk())
            {
                pmGetProjectManager().GetTreeCtrl()->Delete(child->GetTreeItem());

                InvalidateAllIds(child);
            }
        }

        node = next;
    }

    node = children.GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wxString title(child->GetName());
        bool inserted = false;
    
        wxObjectList::compatibility_iterator node2 = parentDoc->GetChildren().GetFirst();
        while (node2)
        {
            pmDocument* childDoc = (pmDocument*) node2->GetData();
            wxString childName = childDoc->GetName();
            if (title < childName)
            {
                parentDoc->GetChildren().Insert(node2, child);
                inserted = true;
                break;
            }
            else
                node2 = node2->GetNext();
        }

        if (!inserted)
            parentDoc->GetChildren().Append(child);

        node = node->GetNext();
    }

    pmGetProjectManager().AssociateDocument(parentDoc, parentDoc->GetParent());

    if (children.GetCount() > 0)
        SetModified(true);

    return true;
}
